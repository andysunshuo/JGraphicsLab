#define VK_USE_PLATFORM_WIN32_KHR
#include <vulkan/vulkan.h>
#include "Renderer/VulkanPresenter.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
void Check(VkResult result, const char *operation)
{
    if (result != VK_SUCCESS)
        throw std::runtime_error(std::string(operation) + " 失败 (VkResult " + std::to_string(result) + ")");
}
void DisableBrokenObsLayer()
{
    // This computer's third-party OBS hook crashes inside vkCreateInstance.
    // Keep the workaround local to this process and preserve other layer settings.
    const char *current = std::getenv("VK_LOADER_LAYERS_DISABLE");
    std::string disabled = current ? current : "";
    if (disabled.find("VK_LAYER_OBS_HOOK") == std::string::npos &&
        disabled.find("~implicit~") == std::string::npos && disabled.find("~all~") == std::string::npos)
    {
        if (!disabled.empty()) disabled += ',';
        disabled += "VK_LAYER_OBS_HOOK";
        _putenv_s("VK_LOADER_LAYERS_DISABLE", disabled.c_str());
    }
}
std::vector<char> ReadShader(const char *name)
{
    const auto path = std::filesystem::path(JRENDERLAB_SHADER_DIR) / name;
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) throw std::runtime_error("找不到 Vulkan 着色器：" + path.string());
    const auto size = file.tellg();
    if (size <= 0 || size % 4 != 0) throw std::runtime_error("SPIR-V 文件无效");
    std::vector<char> bytes(static_cast<std::size_t>(size));
    file.seekg(0);
    file.read(bytes.data(), size);
    return bytes;
}
struct GpuVertex { float position[3]; float color[3]; };
}

struct VulkanPresenter::Impl
{
    HWND window = nullptr;
    HINSTANCE application = nullptr;
    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkPhysicalDevice physical = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkQueue queue = VK_NULL_HANDLE;
    std::uint32_t queueFamily = 0;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkFormat format = VK_FORMAT_UNDEFINED;
    VkExtent2D extent{};
    std::vector<VkImage> swapImages;
    std::vector<VkImageView> swapViews;
    std::vector<VkFramebuffer> framebuffers;
    VkRenderPass renderPass = VK_NULL_HANDLE;
    VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
    VkPipeline pipeline = VK_NULL_HANDLE;
    VkImage depthImage = VK_NULL_HANDLE;
    VkDeviceMemory depthMemory = VK_NULL_HANDLE;
    VkImageView depthView = VK_NULL_HANDLE;
    VkCommandPool commandPool = VK_NULL_HANDLE;
    VkCommandBuffer command = VK_NULL_HANDLE;
    VkSemaphore acquired = VK_NULL_HANDLE;
    VkSemaphore finished = VK_NULL_HANDLE;
    VkBuffer uploadBuffer = VK_NULL_HANDLE;
    VkDeviceMemory uploadMemory = VK_NULL_HANDLE;
    VkDeviceSize uploadCapacity = 0;
    VkImage uploadImage = VK_NULL_HANDLE;
    VkDeviceMemory uploadImageMemory = VK_NULL_HANDLE;
    VkImageLayout uploadLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    int uploadWidth = 0, uploadHeight = 0;
    VkBuffer vertexBuffer = VK_NULL_HANDLE;
    VkDeviceMemory vertexMemory = VK_NULL_HANDLE;
    const Mesh *loadedMesh = nullptr;
    std::uint32_t vertexCount = 0;
    char deviceName[VK_MAX_PHYSICAL_DEVICE_NAME_SIZE]{};

    Impl(HWND hwnd, HINSTANCE hinstance) : window(hwnd), application(hinstance)
    {
        DisableBrokenObsLayer();
        try { CreateInstance(); PickDevice(); CreateDevice(); CreateCommands(); CreateSwapchain(); }
        catch (...) { Destroy(); throw; }
    }
    ~Impl() { Destroy(); }

    void CreateInstance()
    {
        const char *extensions[] = {VK_KHR_SURFACE_EXTENSION_NAME, VK_KHR_WIN32_SURFACE_EXTENSION_NAME};
        VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
        app.pApplicationName = "JGraphicsLab";
        app.apiVersion = VK_API_VERSION_1_0;
        VkInstanceCreateInfo info{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
        info.pApplicationInfo = &app;
        info.enabledExtensionCount = 2;
        info.ppEnabledExtensionNames = extensions;
        Check(vkCreateInstance(&info, nullptr, &instance), "vkCreateInstance");
        VkWin32SurfaceCreateInfoKHR win{VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR};
        win.hinstance = application;
        win.hwnd = window;
        Check(vkCreateWin32SurfaceKHR(instance, &win, nullptr, &surface), "vkCreateWin32SurfaceKHR");
    }
    void PickDevice()
    {
        std::uint32_t count = 0;
        Check(vkEnumeratePhysicalDevices(instance, &count, nullptr), "枚举 Vulkan GPU");
        if (!count) throw std::runtime_error("未找到 Vulkan GPU");
        std::vector<VkPhysicalDevice> devices(count);
        Check(vkEnumeratePhysicalDevices(instance, &count, devices.data()), "枚举 Vulkan GPU");
        int bestScore = -1;
        for (VkPhysicalDevice candidate : devices)
        {
            VkPhysicalDeviceProperties properties{};
            vkGetPhysicalDeviceProperties(candidate, &properties);
            std::uint32_t familyCount = 0;
            vkGetPhysicalDeviceQueueFamilyProperties(candidate, &familyCount, nullptr);
            std::vector<VkQueueFamilyProperties> families(familyCount);
            vkGetPhysicalDeviceQueueFamilyProperties(candidate, &familyCount, families.data());
            std::uint32_t extensionCount = 0;
            vkEnumerateDeviceExtensionProperties(candidate, nullptr, &extensionCount, nullptr);
            std::vector<VkExtensionProperties> extensions(extensionCount);
            vkEnumerateDeviceExtensionProperties(candidate, nullptr, &extensionCount, extensions.data());
            const bool swapchainExtension = std::any_of(extensions.begin(), extensions.end(), [](const auto &e) {
                return std::strcmp(e.extensionName, VK_KHR_SWAPCHAIN_EXTENSION_NAME) == 0;
            });
            if (!swapchainExtension) continue;
            for (std::uint32_t i = 0; i < familyCount; ++i)
            {
                VkBool32 present = VK_FALSE;
                vkGetPhysicalDeviceSurfaceSupportKHR(candidate, i, surface, &present);
                if (!(families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) || !present) continue;
                const int score = properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? 2 : 1;
                if (score > bestScore)
                {
                    bestScore = score;
                    physical = candidate;
                    queueFamily = i;
                    std::strncpy(deviceName, properties.deviceName, sizeof(deviceName) - 1);
                }
            }
        }
        if (!physical) throw std::runtime_error("找不到支持窗口呈现的 Vulkan GPU");
    }
    void CreateDevice()
    {
        const float priority = 1.0f;
        VkDeviceQueueCreateInfo queueInfo{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
        queueInfo.queueFamilyIndex = queueFamily;
        queueInfo.queueCount = 1;
        queueInfo.pQueuePriorities = &priority;
        const char *extensions[] = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
        VkDeviceCreateInfo info{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
        info.queueCreateInfoCount = 1;
        info.pQueueCreateInfos = &queueInfo;
        info.enabledExtensionCount = 1;
        info.ppEnabledExtensionNames = extensions;
        Check(vkCreateDevice(physical, &info, nullptr, &device), "vkCreateDevice");
        vkGetDeviceQueue(device, queueFamily, 0, &queue);
    }
    std::uint32_t MemoryType(std::uint32_t bits, VkMemoryPropertyFlags properties) const
    {
        VkPhysicalDeviceMemoryProperties memory{};
        vkGetPhysicalDeviceMemoryProperties(physical, &memory);
        for (std::uint32_t i = 0; i < memory.memoryTypeCount; ++i)
            if ((bits & (1u << i)) && (memory.memoryTypes[i].propertyFlags & properties) == properties)
                return i;
        throw std::runtime_error("Vulkan 找不到所需的显存类型");
    }
    void CreateBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkBuffer &buffer, VkDeviceMemory &memory)
    {
        VkBufferCreateInfo info{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
        info.size = size;
        info.usage = usage;
        info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        Check(vkCreateBuffer(device, &info, nullptr, &buffer), "vkCreateBuffer");
        VkMemoryRequirements required{};
        vkGetBufferMemoryRequirements(device, buffer, &required);
        VkMemoryAllocateInfo allocation{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        allocation.allocationSize = required.size;
        allocation.memoryTypeIndex = MemoryType(required.memoryTypeBits,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        Check(vkAllocateMemory(device, &allocation, nullptr, &memory), "vkAllocateMemory(buffer)");
        Check(vkBindBufferMemory(device, buffer, memory, 0), "vkBindBufferMemory");
    }
    void CreateImage(int width, int height, VkFormat imageFormat, VkImageUsageFlags usage,
                     VkImage &image, VkDeviceMemory &memory)
    {
        VkImageCreateInfo info{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        info.imageType = VK_IMAGE_TYPE_2D;
        info.extent = {static_cast<std::uint32_t>(width), static_cast<std::uint32_t>(height), 1};
        info.mipLevels = 1;
        info.arrayLayers = 1;
        info.format = imageFormat;
        info.tiling = VK_IMAGE_TILING_OPTIMAL;
        info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        info.usage = usage;
        info.samples = VK_SAMPLE_COUNT_1_BIT;
        info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        Check(vkCreateImage(device, &info, nullptr, &image), "vkCreateImage");
        VkMemoryRequirements required{};
        vkGetImageMemoryRequirements(device, image, &required);
        VkMemoryAllocateInfo allocation{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        allocation.allocationSize = required.size;
        allocation.memoryTypeIndex = MemoryType(required.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        Check(vkAllocateMemory(device, &allocation, nullptr, &memory), "vkAllocateMemory(image)");
        Check(vkBindImageMemory(device, image, memory, 0), "vkBindImageMemory");
    }
    VkImageView ImageView(VkImage image, VkFormat imageFormat, VkImageAspectFlags aspect)
    {
        VkImageViewCreateInfo info{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        info.image = image;
        info.viewType = VK_IMAGE_VIEW_TYPE_2D;
        info.format = imageFormat;
        info.subresourceRange.aspectMask = aspect;
        info.subresourceRange.levelCount = 1;
        info.subresourceRange.layerCount = 1;
        VkImageView view = VK_NULL_HANDLE;
        Check(vkCreateImageView(device, &info, nullptr, &view), "vkCreateImageView");
        return view;
    }
    void CreateCommands()
    {
        VkCommandPoolCreateInfo pool{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
        pool.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        pool.queueFamilyIndex = queueFamily;
        Check(vkCreateCommandPool(device, &pool, nullptr, &commandPool), "vkCreateCommandPool");
        VkCommandBufferAllocateInfo allocate{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
        allocate.commandPool = commandPool;
        allocate.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocate.commandBufferCount = 1;
        Check(vkAllocateCommandBuffers(device, &allocate, &command), "vkAllocateCommandBuffers");
        VkSemaphoreCreateInfo semaphore{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
        Check(vkCreateSemaphore(device, &semaphore, nullptr, &acquired), "vkCreateSemaphore(acquire)");
        Check(vkCreateSemaphore(device, &semaphore, nullptr, &finished), "vkCreateSemaphore(render)");
    }
