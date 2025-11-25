#pragma once
#include <string>
#include <vector>

/*
 * This header defines some functions under LTXC:: that are useful for hiding constant strings
 * from the strings table of the file/library.
 * There are Obfuscation APIs: Obfuscate(string), ObfuscateVector(string, string, string), and Deobfuscate(string)
 * There are alternative versions of these APIs that accept an encryption key other than the default as well.
 *
 * And there are Hasing functions based on DJB2 which support compile time hashing on GCC versions supporting constexpr
 * (ie. not GCC4.4.6 on CentOS 6): Hash(string), Hash(string, string, string, ...). These both return a uint32_t.
 *
 * Obfuscate and Deobfuscate accept this as their last, defaulted, argument.
 * ObfuscateVector accepts it as the first argument, or not passed in at all, due to how it supports variable length arguments.
 *
 * There is no DeobfuscateVector - just use a for loop and call Deobfuscate on the values.
 *
 * Obfuscate and Deobfuscate can be called like so:
 *     std::string val = Obfuscate("Hello World");
 *     std::string originalVal = Deobfuscate(val);
 *
 *     // With the encryption key 12345
 *     std::string val2 = Obfuscate("Hello World", 12345);
 *     std::string originalVal2 = Deobfuscate(val2, 12345);
 *
 *
 *     // With encryption key 12345
 *     std::vector<std::string> vals = ObfuscateVector(12345, "Hello", "World");
 *     for(std::string && val : vals)
 *         std::string originalVal = Deobfuscate(val, 12345);
 */


namespace LTXC
{
    const static int DefaultObfuscateXORKey = 0x34598375;
    // Turns a single string into a std::string without adding it to the strings table.
    // ie. it constructs the std::string character by character
    // We also do a simple XOR for 'encryption'
    template <size_t N>
    inline std::string Obfuscate(const char (&str)[N], int key = DefaultObfuscateXORKey)
    {
        std::string ret;
        // N-1 to ignore the \0 at the end
        ret.reserve(N-1);
        for(size_t it = 0; it < N-1; ++it)
            ret += str[it] ^ (key + it) % 255;
        return ret;
    }
    
    // This does the opposite of the above, including unencrypting
    // Just make sure to use the same key
    inline std::string Deobfuscate(std::string const & str, int key = DefaultObfuscateXORKey)
    {
        std::string ret;
        auto size = str.size();
        ret.reserve(size);
        for(size_t it = 0; it < size; ++it)
            ret += str[it] ^ (key + it) % 255;
        return ret;
    }

    // Turns a list of strings into a vector without adding any of the inputs to the strings table.
    // ie. it constructs the std::string's character by character
    template<typename... T>
    inline std::vector<std::string> ObfuscateVector(int key, T&&... args);

    // Determine if we support constexpr (ie. later than 4.4.6):
    #define HASH_CHECK_GCC_VERSION (__GNUC__ * 10000 \
                        + __GNUC_MINOR__ * 100 \
                        + __GNUC_PATCHLEVEL__)
    #if (HASH_CHECK_GCC_VERSION > 40600) || defined __clang__
    #define CONSTEXPR constexpr
    #else
    #define CONSTEXPR
    #endif
    #undef HASH_CHECK_GCC_VERSION

    template<typename T>
    CONSTEXPR uint32_t Hash(T && arg);

    template<typename T, typename... Rest>
    CONSTEXPR uint32_t Hash(T && arg, Rest&&... rest);

    // Implementation of the above ObfuscateVector follows
    namespace Impl
    {
        // Process the variadic arguments, obfuscate them and add them to the return vector.
        // We use an argument for the 'return value' here as we're modifying it instead
        // of replacing it.
        template<typename T>
        void ObfuscateVectorImpl(int key, std::vector<std::string> & ret, T && arg)
        {
            ret.push_back(std::move(Obfuscate(arg, key)));
        }
        template<typename T, typename... Rest>
        void ObfuscateVectorImpl(int key, std::vector<std::string> & ret, T && arg, Rest&&... rest)
        {
            ObfuscateVectorImpl(key, ret, arg);
            ObfuscateVectorImpl(key, ret, rest...);
        }            
    }        

    // For processing variadic templates, we'll make use of ObfuscateVectorImpl above to go through
    // the arguments recursively, one at a time. Very much like Lisp with car/cdr.

    template<typename... T>
    std::vector<std::string> ObfuscateVector(int key, T&&... args)
    {
        std::vector<std::string> ret;
        ret.reserve(sizeof...(T));
        
        Impl::ObfuscateVectorImpl(key, ret, args...);
        return ret;
    }


    // Implementation of Hash above
    namespace Impl
    {
        template<size_t N>
        CONSTEXPR uint32_t HashImpl(const char (&str)[N], size_t IT, uint32_t prev)
        {
            return IT == N-1 ? prev : HashImpl(str, IT+1, prev * 33 ^ str[IT]);
        }

        template<size_t N>
        CONSTEXPR uint32_t HashImpl(const char (&str)[N])
        {
            return HashImpl(str, 0, 5381);
        }


        template<typename T>
        CONSTEXPR uint32_t HashArrayImpl(uint32_t prev, T && arg)
        {
            return HashImpl(arg, 0, prev);
        }

        template<typename T, typename... Rest>
        CONSTEXPR uint32_t HashArrayImpl(uint32_t prev, T && arg, Rest&&... rest)
        {
            return HashArrayImpl(HashImpl(arg, 0, prev) * 33 ^ ' ', rest...);
        }

    }

    template<typename T>
    CONSTEXPR uint32_t Hash(T && arg)
    {
        return Impl::HashImpl(arg);
    }


    template<typename T, typename... Rest>
    CONSTEXPR uint32_t Hash(T && arg, Rest&&... rest)
    {
        return Impl::HashArrayImpl(Impl::HashImpl(arg) * 33 ^ ' ', rest...);
    }
    #undef CONSTEXPR
}
