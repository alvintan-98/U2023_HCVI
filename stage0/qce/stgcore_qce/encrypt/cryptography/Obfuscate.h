#pragma once
#define RAPIDJSON_HAS_STDSTRING 1
#include "rapidjson/document.h"

#include <array>
#include <utility>
namespace stgcore { namespace Cryptography { namespace details {

    constexpr const int ObfuscateDefaultVal = 0xfa64a3f4;
    // Mechanism to obfuscate strings at compile time so they don't show in the strings table
    // When available, use std::index_sequence instead
    template <typename C, size_t N, size_t... I>
    constexpr std::array<C, N> ObfuscateImpl(const C (&str)[N], int XOR, std::index_sequence<I...>)
    {
        return std::array<C, N> {C(int(str[I]) ^ (XOR + I) % 255)...};
    }

    template <typename C, size_t N>
    constexpr inline std::array<C, N> Obfuscate(const C (&str)[N], int XOR = ObfuscateDefaultVal)
    {
        // When available, use std::make_index_sequence instead
        return ObfuscateImpl(str, XOR, std::make_index_sequence<N> {});
    }

    // Mechanism to obfuscate arrays at compile time so they don't show in the strings table
    // When available, use std::index_sequence instead
    template <typename C, size_t N, size_t... I>
    constexpr std::array<uint8_t, N> ObfuscateImpl(std::array<C, N> const& arr, int XOR, std::index_sequence<I...>)
    {
        return std::array<C, N> {C(int(arr[I]) ^ (XOR + I) % 255)...};
    }

    template <typename C, size_t N>
    constexpr inline std::array<C, N> Obfuscate(std::array<C, N> const& arr, int XOR = ObfuscateDefaultVal)
    {
        // When available, use std::make_index_sequence instead
        return ObfuscateImpl(arr, XOR, std::make_index_sequence<N> {});
    }

    template <size_t N>
    rapidjson::Value ObfuscatedJsonString(std::array<char, N> const& arr)
    {
        return rapidjson::Value(arr.data(), arr.size());
    }

    template <size_t N>
    rapidjson::Value ObfuscatedJsonString(const char (&str)[N])
    {
        return ObfsucatedJsonString(Obfuscate<char>(str));
    }

    // We want to avoid adding obvious things (like 'Encryption error') to the strings table.
    // The following code allows us to write something like: std::cout << NoStringTable("Encryption error:");
    // and have it not get added to the string table.
    // It obfuscates the string at compile time and deobfuscates it at runtime.
    template <size_t N>
    struct NoStringTableArr
    {
        char                 arr[N];
        friend std::ostream& operator<<(std::ostream& strm, NoStringTableArr const& ot)
        {
            strm << ot.operator std::string();
            return strm;
        }

        operator std::string() const
        {
            std::string str(arr, arr + (N - 1));
            for (size_t it = 0; it < str.size(); ++it)
                str[it] = char(int(str[it]) ^ (0xa1d820fb + it) % 255);
            return str;
        }

        std::array<char, N> array() const
        {
            std::array<char, N> ret;
            for (size_t it = 0; it < ret.size(); ++it)
                ret[it] = char(int(arr[it]) ^ (0xa1d820fb + it) % 255);
            return ret;
        }
    };

    template <size_t N, size_t... I>
    constexpr NoStringTableArr<N> NoStringTable(const char (&str)[N], std::index_sequence<I...>)
    {
        return NoStringTableArr<N> {char(int(str[I]) ^ (0xa1d820fb + I) % 255)...};
    }

    template <size_t N>
    constexpr inline NoStringTableArr<N> NoStringTable(const char (&str)[N])
    {
        return NoStringTable(str, std::make_index_sequence<N> {});
    }

    // Holds a N sized array of bytes in an obfuscated way (XOR'd with the specified XOR value)
    template <size_t N, int XOR>
    struct Holder
    {
        using type = std::array<uint8_t, N>;
        constexpr Holder() { }

        constexpr Holder(type const& arr)
            : bytes(Obfuscate(arr, XOR))
        {
        }

        constexpr Holder(Holder const& ot)
            : bytes(ot.bytes)
        {
        }

        template <size_t XOR2>
        constexpr Holder(Holder const& ot)
            : bytes(Obfuscate(ot(), XOR))
        {
        }

        type operator()() const
        {
            return Obfuscate(bytes, XOR);
        }

        Holder& operator=(Holder const& ot)
        {
            bytes = ot.bytes;
            return *this;
        }

        template <int XOR2>
        Holder& operator=(Holder<N, XOR2> const& ot)
        {
            bytes = Obfuscate(ot(), XOR);
            return *this;
        }

        type bytes;
    };

}}}
