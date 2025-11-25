#include <cstdlib>

#include <iostream>
#include <iomanip>
#include <fstream>
#include <array>

#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>
#include <boost/range/algorithm.hpp>
#include <boost/utility/string_view.hpp>

namespace fs = boost::filesystem;

// CMAC bits we need here:
namespace
{
    constexpr static const size_t MAC_BlockSize = 16;
    using MAC_Block                             = std::array<unsigned char, MAC_BlockSize>;

    // Type that can convert between 128 bit ints and 16 unsigned bytes
    union MAC_Block128 {
        MAC_Block block;
        __int128  i128;
    };

    // The below algorithm is an adaptation of https://github.com/openssl/openssl/blob/master/crypto/cmac/cmac.c
    // using the pieces from the MIT licensed github: https://github.com/flexibity-team/AES-CMAC-RFC.git
    // And the RFC: https://tools.ietf.org/html/rfc4493
    // We are not directly using openssl so as to make it easier to inline it all in a single source file
    // and not expose any symbols, or cause conflicts if someone needs to link to openssl

    // AES encryption function
    void AES_128_CBC_ENC(MAC_Block key, MAC_Block& state)
    {
        // foreward sbox
        constexpr const std::array<unsigned char, 256> sbox = {
            // 0     1     2     3     4     5     6     7     8     9     A     B    C      D     E     F
            0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,  //0
            0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,  //1
            0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,  //2
            0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,  //3
            0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,  //4
            0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,  //5
            0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,  //6
            0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,  //7
            0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,  //8
            0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,  //9
            0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,  //A
            0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,  //B
            0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,  //C
            0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,  //D
            0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,  //E
            0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16}; //F

        // round constant
        constexpr const std::array<unsigned char, 10> Rcon = {
            0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36};

        // multiply by 2 in the galois field
        static const auto galois_mul2 = [](unsigned char value) {
            if (value >> 7)
                return ((value << 1) ^ 0x1b);
            else
                return (value << 1);
        };

        unsigned char buf1, buf2, buf3, buf4, round, i;

        for (round = 0; round < 10; round++)
        {
            for (i = 0; i < 16; i++)
                state[i] = sbox[state[i] ^ key[i]];

            buf1      = state[1];
            state[1]  = state[5];
            state[5]  = state[9];
            state[9]  = state[13];
            state[13] = buf1;

            buf1      = state[2];
            buf2      = state[6];
            state[2]  = state[10];
            state[6]  = state[14];
            state[10] = buf1;
            state[14] = buf2;

            buf1      = state[15];
            state[15] = state[11];
            state[11] = state[7];
            state[7]  = state[3];
            state[3]  = buf1;

            if ((round < 9))
            {
                for (i = 0; i < 4; i++)
                {
                    buf4            = (i << 2);
                    buf1            = state[buf4] ^ state[buf4 + 1] ^ state[buf4 + 2] ^ state[buf4 + 3];
                    buf2            = state[buf4];
                    buf3            = state[buf4] ^ state[buf4 + 1];
                    buf3            = galois_mul2(buf3);
                    state[buf4]     = state[buf4] ^ buf3 ^ buf1;
                    buf3            = state[buf4 + 1] ^ state[buf4 + 2];
                    buf3            = galois_mul2(buf3);
                    state[buf4 + 1] = state[buf4 + 1] ^ buf3 ^ buf1;
                    buf3            = state[buf4 + 2] ^ state[buf4 + 3];
                    buf3            = galois_mul2(buf3);
                    state[buf4 + 2] = state[buf4 + 2] ^ buf3 ^ buf1;
                    buf3            = state[buf4 + 3] ^ buf2;
                    buf3            = galois_mul2(buf3);
                    state[buf4 + 3] = state[buf4 + 3] ^ buf3 ^ buf1;
                }
            }

            key[0] = sbox[key[13]] ^ key[0] ^ Rcon[round];
            key[1] = sbox[key[14]] ^ key[1];
            key[2] = sbox[key[15]] ^ key[2];
            key[3] = sbox[key[12]] ^ key[3];
            for (i = 4; i < 16; i++)
            {
                key[i] = key[i] ^ key[i - 4];
            }
        }

        for (i = 0; i < 16; i++)
            state[i] = state[i] ^ key[i];
    }

    // Helper for the above (Copies msg into cipher then encrypts it)
    void AES_128_CBC_ENC(MAC_Block const& key, MAC_Block const& msg, MAC_Block& cipher)
    {
        cipher = msg;
        AES_128_CBC_ENC(key, cipher);
    }

    void GenerateSubKeys(MAC_Block const& key, MAC_Block128& K1, MAC_Block128& K2)
    {
        MAC_Block    L {};
        MAC_Block128 tmp;

        static const MAC_Block128 rb {MAC_Block {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x87}};

        static const auto LeftShift_OneBit = [](MAC_Block const& input) -> MAC_Block {
            MAC_Block     output;
            unsigned char overflow = 0;

            for (int i = input.size() - 1; i >= 0; i--)
            {
                output[i] = input[i] << 1;
                output[i] |= overflow;
                overflow = (input[i] & 0x80) ? 1 : 0;
            }
            return output;
        };

        AES_128_CBC_ENC(key, L);

        if ((L[0] & 0x80) == 0)
        { /* If MSB(L) = 0, then K1 = L << 1 */
            K1.block = LeftShift_OneBit(L);
        }
        else
        { /* Else K1 = ( L << 1 ) (+) Rb */

            tmp.block = LeftShift_OneBit(L);
            K1.i128   = tmp.i128 ^ rb.i128;
        }

        if ((K1.block[0] & 0x80) == 0)
        {
            K2.block = LeftShift_OneBit(K1.block);
        }
        else
        {
            tmp.block = LeftShift_OneBit(K1.block);
            K2.i128   = tmp.i128 ^ rb.i128;
        }
    }
    // Useful for debugging
    template <class T>
    void print(T const& c, boost::string_view n)
    {
        std::cout << n << '[' << c.size() << ']' << ": ";
        for (auto& v : c)
        {
            std::cout << "0x" << std::hex << std::setw(2) << std::setfill('0') << unsigned(v) << ", ";
        }
        std::cout << std::dec << '\n';
    }
}

struct ReplacePair
{
    boost::string_view name;
    std::array<uint8_t, 16> search, replace;
};

int main(int argc, char* argv[])
{
    if (argc != 2)
        return 1;

    fs::path binFile = argv[1];
    std::ifstream bin(binFile.string(), std::ios::binary|std::ios::ate);
    if (!bin)
    {
        std::cerr << binFile << " does not exist\n";
        return 1;
    }

    auto fileSize = bin.tellg();
    bin.seekg(0, std::ios::beg);

    if (fileSize != 16)
    {
        std::cerr << binFile << ": expected " << MAC_BlockSize << " bytes, got " << fileSize << '\n';
        return 1;
    }

    MAC_Block NewKey {};

    bin.read(reinterpret_cast<char*>(NewKey.data()), NewKey.size());

    MAC_Block128 NewK1, NewK2;
    GenerateSubKeys(NewKey, NewK1, NewK2);

    print(NewKey, "Key");
    print(NewK1.block, "K1");
    print(NewK2.block, "K2");

    std::cout << "\n\nUpdate the MAC.cpp file to use these new K1 and K2 values.\n";

    return 0;
}