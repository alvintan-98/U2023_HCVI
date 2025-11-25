#pragma once

#include <vector>
#include <string>
#include <array>
#include <utility>
#include <tuple>

namespace stgcore { namespace Licensing { namespace details {

    #if __cplusplus < 201703L
    // Replacement for std::make_index_sequence / std::index_sequence on older compilers
    template <size_t... Ints>
    struct index_sequence
    {
        using type       = index_sequence;
        using value_type = size_t;
        static constexpr std::size_t size() noexcept { return sizeof...(Ints); }
    };

    // --------------------------------------------------------------

    template <class Sequence1, class Sequence2>
    struct _merge_and_renumber;

    template <size_t... I1, size_t... I2>
    struct _merge_and_renumber<index_sequence<I1...>, index_sequence<I2...>>
        : index_sequence<I1..., (sizeof...(I1) + I2)...>
    {
    };

    // --------------------------------------------------------------

    template <size_t N>
    struct make_index_sequence
        : _merge_and_renumber<typename make_index_sequence<N / 2>::type,
                              typename make_index_sequence<N - N / 2>::type>
    {
    };

    template <>
    struct make_index_sequence<0> : index_sequence<>
    {
    };
    template <>
    struct make_index_sequence<1> : index_sequence<0>
    {
    };
    #else
    using std::index_sequence;
    using std::make_index_sequence;
    #endif

    // Simple XOR+position based obfuscation
    constexpr char obfuscate_char(char c, size_t it)
    {
        return c ^ (0x1A74F47B + it) % 255;
    }

    // Deobfuscate
    inline std::string deobfuscate(std::string const& str)
    {
        std::string ret;
        ret.reserve(str.size());
        for (size_t it = 0; it < str.size(); ++it)
            ret.push_back(obfuscate_char(str[it], it));
        return ret;
    }

    // Deobfuscate
    template <size_t N>
    std::string deobfuscate(std::array<char, N> const& str)
    {
        std::string ret;
        ret.reserve(N);
        for (size_t it = 0; it < str.size(); ++it)
            ret.push_back(obfuscate_char(str[it], it));
        return ret;
    }

    // Converts a compile time string into a std::array of obfuscated bytes
    template <class IndexSequence>
    struct obfuscate_to_array_impl;
    template <size_t... Index>
    struct obfuscate_to_array_impl<index_sequence<Index...>>
    {
        const std::array<char, sizeof...(Index)> obfuscated;
        constexpr obfuscate_to_array_impl(const char* const str)
            : obfuscated {obfuscate_char(str[Index], Index)...}
        {
        }

        operator std::string() const
        {
            return deobfuscate(obfuscated);
        }

        std::string deobfuscatedStr() const
        {
            return deobfuscate(obfuscated);
        }

        std::string str() const
        {
            return std::string(obfuscated.begin(), obfuscated.end());
        }
    };

    // Helper around the above struct
    template <size_t N>
    constexpr auto make_obfuscated(const char (&str)[N])
    {
        // -1 for the null byte
        #if __cplusplus < 201703L
        typedef typename make_index_sequence<N - 1>::type sequence;
        #else
        using sequence = make_index_sequence<N - 1>;
        #endif
        return obfuscate_to_array_impl<sequence>(str).obfuscated;
    }

    template <size_t N>
    constexpr auto obfuscate(const char (&str)[N])
    {
        // -1 for the null byte
        #if __cplusplus < 201703L
        typedef typename make_index_sequence<N - 1>::type sequence;
        #else
        using sequence = make_index_sequence<N - 1>;
        #endif
        return obfuscate_to_array_impl<sequence>(str);
    }

    // Turns a list of compile time strings into a tuple of std::array's of obfuscated bytes
    template <size_t... Sizes>
    constexpr auto make_obfuscated_tuple(const char (&... rest)[Sizes])
    {
        return std::make_tuple(make_obfuscated(rest)...);
    }

    // Converts an array of obfuscated bytes into a std::string
    template <size_t N>
    auto arr_to_string(std::array<char, N> const& arr)
    {
        return std::string(arr.begin(), arr.end());
    }

    // Helper for tuple_to_vector
    template <typename tuple_type, size_t... index>
    auto tuple_to_vector_impl(const tuple_type& t, index_sequence<index...>)
    {
        return std::vector<std::string> {arr_to_string(std::get<index>(t))...};
    }

    // Converts a tuple of arrays of obfuscated bytes into a vector of strings
    template <class T, class... Rest>
    auto tuple_to_vector(std::tuple<T, Rest...> const& t)
    {
        using tuple_type = typename std::remove_reference<decltype(t)>::type;
        return tuple_to_vector_impl<tuple_type>(t, make_index_sequence<1 + sizeof...(Rest)> {});
    }

    // Constexpr/compile time string to hash
    constexpr unsigned lhash(char const* input)
    {
        return (*input ? static_cast<unsigned int>(*input) + 33 * lhash(input + 1) : 5381);
    }

}}}
