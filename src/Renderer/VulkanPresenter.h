#pragma once

#include "Geometry/Mesh.h"
#include "Renderer/Framebuffer.h"
#include "Core/Math.h"
#include <windows.h>

// Vulkan owns the window swapchain. Homework images are uploaded for display;
// model demos submit their triangles to the Vulkan graphics pipeline.
class VulkanPresenter
{
public:
    VulkanPresenter(HWND window, HINSTANCE instance);
    ~VulkanPresenter();
    VulkanPresenter(const VulkanPresenter &) = delete;
    VulkanPresenter &operator=(const VulkanPresenter &) = delete;

    void Resize();
    void PresentPixels(const Raster::Color *pixels, int width, int height);
    void PresentMesh(const Mesh &mesh, const Mat4 &mvp);
    const char *DeviceName() const;

private:
    struct Impl;
    Impl *impl_;
};
