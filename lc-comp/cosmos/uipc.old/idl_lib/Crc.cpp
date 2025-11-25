//-----------------------------------------------------------------------------
//
// Calculates the CRC32 standard checksum.
//
//-----------------------------------------------------------------------------

#include <stdint.h>
#include <string>
#include <array>

using namespace std;

namespace {
    const size_t   Width  = 8 * sizeof(uint32_t);
    const uint32_t Topbit = (1u << (Width - 1));
}

//-----------------------------------------------------------------------------
//
// Reflect the bits in a word.
//
//-----------------------------------------------------------------------------

static uint32_t reflect(uint32_t data, int width)
{
    uint32_t reflection = 0;

    for (int bit = 0; bit < width; ++bit)
    {
        reflection <<= 1;

        if (data & 0x1)
            reflection |= 0x1;

        data >>= 1;
    }

    return reflection;
}


//-----------------------------------------------------------------------------
//
// Initialize the CRC lookup table.
//
//-----------------------------------------------------------------------------

static std::array<uint32_t, 256> initCrcTable()
{
    std::array<uint32_t, 256> table;
    uint32_t                  remainder;

    // Compute the remainder of each possible dividend.

    for (uint32_t dividend = 0; dividend < 256; ++dividend)
    {
        // Start with the dividend followed by zeros.

        remainder = dividend << (Width - 8);

        // Perform modulo-2 division, a bit at a time.

        for (int bit = 8; bit > 0; --bit)
        {
            // Try to divide the current data bit.

            if (remainder & Topbit)
                remainder = (remainder << 1) ^ 0x04C11DB7;
            else
                remainder = (remainder << 1);
        }

        // Store the result into the table.

        table[dividend] = remainder;
    }
    return table;
}


//-----------------------------------------------------------------------------
//
// Computes the CRC32 of a string.
//
//-----------------------------------------------------------------------------

uint32_t calcCrc(const string& message)
{
    static const std::array<uint32_t, 256> table = initCrcTable();

    const char* text      = message.c_str();
    size_t      length    = message.length();
    uint32_t    remainder = 0xFFFFFFFF;

    // Divide the message by the polynomial, a byte at a time.

    for (size_t i = 0; i < length; ++i)
    {
        uint8_t data = reflect(static_cast<uint32_t>(text[i]), 8) & 0xFF;
        data ^= uint8_t(remainder >> (Width - 8));
        remainder = table[data] ^ (remainder << 8);
    }

    // The final remainder is the CRC.

    return (reflect(remainder, Width) ^ 0xFFFFFFFF);
}


//#define TEST_CASE 1

#ifdef TEST_CASE
#include <iostream>


int main()
{
    // Test the crc calculation.

    const uint32_t expected = 0xCBF43926;
    std::string    test     = "123456789";

    uint32_t result = calcCrc(test);

    cout << hex;
    cout << "The crc of " << test << " is 0x" << result << endl;

    cout << "The expected value is   0x" << expected << endl;

    if (result == expected)
        cout << "Passed" << endl;
    else
        cout << "Failed" << endl;

    // Print some useful values.

    cout << "crc(hostname) = " << calcCrc("hostname") << endl;
    cout << "crc(ipAddr)   = " << calcCrc("ipAddr") << endl;
    cout << "crc(port)     = " << calcCrc("port") << endl;
    cout << "crc(pid)      = " << calcCrc("pid") << endl;
    cout << "crc(classId)  = " << calcCrc("classId") << endl;
    cout << "crc(objectId) = " << calcCrc("objectId") << endl;
    cout << "crc(what)     = " << calcCrc("what") << endl;
    cout << "crc(uipcGetInterfaceMethods)     = " << calcCrc("uipcGetInterfaceMethods") << endl;
}
#endif // TEST_CASE
