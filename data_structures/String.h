#pragma once

#include <cstddef>
#include <stdexcept>
#include <string_view>

#include "Vector.h"

namespace jgl::ds
{
    // 练习用的字节字符串。长度由 Vector 保存，存储区没有隐含的 '\0'。
    class String
    {
    public:
        using SizeType = std::size_t;

        String() = default;

        String(const char* text)
        {
            for (; *text != '\0'; ++text)
            {
                m_chars.push_back(*text);
            }
        }

        String(SizeType count, char value) : m_chars(count, value) {}

        [[nodiscard]] SizeType size() const noexcept { return m_chars.size(); }
        [[nodiscard]] bool empty() const noexcept { return m_chars.empty(); }

        char& operator[](SizeType index) noexcept { return m_chars[index]; }
        const char& operator[](SizeType index) const noexcept { return m_chars[index]; }
        char& front() { return m_chars.front(); }
        const char& front() const { return m_chars.front(); }
        char& back() { return m_chars.back(); }
        const char& back() const { return m_chars.back(); }

        char* begin() noexcept { return m_chars.begin(); }
        const char* begin() const noexcept { return m_chars.begin(); }
        char* end() noexcept { return m_chars.end(); }
        const char* end() const noexcept { return m_chars.end(); }

        void pop_back() { m_chars.pop_back(); }
        void clear() noexcept { m_chars.clear(); }

        String& operator+=(char letter)
        {
            m_chars.push_back(letter);
            return *this;
        }

        String& operator+=(const String& suffix)
        {
            // 先记录旧长度。s += s 时只读取原来的字符。
            const SizeType count = suffix.size();
            for (SizeType i = 0; i < count; ++i)
            {
                const char letter = suffix[i];
                m_chars.push_back(letter);
            }
            return *this;
        }

        [[nodiscard]] String slice(SizeType first, SizeType count) const
        {
            if (first > size())
            {
                throw std::out_of_range("String slice starts after the end");
            }
            const SizeType available = size() - first;
            const SizeType length = count < available ? count : available;
            String result;
            result.m_chars.reserve(length);
            for (SizeType i = 0; i < length; ++i)
            {
                result += m_chars[first + i];
            }
            return result;
        }

        [[nodiscard]] bool matchesAt(SizeType first, const String& expected) const noexcept
        {
            if (first > size() || expected.size() > size() - first)
            {
                return false;
            }
            for (SizeType i = 0; i < expected.size(); ++i)
            {
                if (m_chars[first + i] != expected[i])
                {
                    return false;
                }
            }
            return true;
        }

        [[nodiscard]] bool operator==(const String& other) const noexcept
        {
            return size() == other.size() && matchesAt(0, other);
        }

        // 只为接入已有 Trie 接口。视图借用字符，生命周期由 String 管理。
        [[nodiscard]] std::string_view view() const noexcept
        {
            return empty() ? std::string_view{} : std::string_view(m_chars.data(), size());
        }

        friend String operator+(String prefix, const String& suffix)
        {
            prefix += suffix;
            return prefix;
        }

        friend String operator+(String prefix, char letter)
        {
            prefix += letter;
            return prefix;
        }

    private:
        Vector<char> m_chars;
    };

    struct StringHash
    {
        [[nodiscard]] std::size_t operator()(const String& text) const noexcept
        {
            // 逐字节异或、乘质数。无符号溢出对哈希是有意的。
            unsigned int hash = 2166136261u;
            for (unsigned char letter : text)
            {
                hash ^= letter;
                hash *= 16777619u;
            }
            return hash;
        }
    };
}
