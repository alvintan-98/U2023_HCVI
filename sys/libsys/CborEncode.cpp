#include "CborEncode.h"

using namespace std;
using namespace LTXC;


void CborEncode::write(float value)
{
    uint32_t ivalue = *reinterpret_cast<uint32_t *>(&value);

    // Zero or -zero? This will fit into a half-float

    if ((ivalue & 0x7ffffff) == 0)
        writeHalfFloat(ivalue >> 16);

    // Inf, sNaN or qNan? These can all be represended by a half float too

    else if ((ivalue & 0x7f800000) == 0x7f800000)
    {
        uint16_t halfFloat = (ivalue >> 16) & 0xfc00;   // sign+exp
        halfFloat         |= (ivalue >> 13) & 0x03ff;   // significand

        writeHalfFloat(halfFloat);
    }

    // Now rangle check the float to see if it will fit into a smaller type

    else
    {
        short exp = ((ivalue >> 23) & 0xff) - 127;

        // Is the exponent small enough for a half-float and are
        // the trailing 23-10=13 bits of the significand zero?

        if ((exp >= -14) && (exp <= 15) && ((ivalue & 0x1fff) == 0))
        {
            uint16_t halfFloat = (ivalue >> 16) & 0x8000;   // sign
            halfFloat         |= (exp+15) << 10;            // exp
            halfFloat         |= (ivalue >> 13) & 0x03ff;   // significand

            writeHalfFloat(halfFloat);
        }

        // If everything else fails, then we can't compress the float

        else
            writeFloat(ivalue);
    }
}


void CborEncode::write(double value)
{
    uint64_t ivalue = *reinterpret_cast<uint64_t *>(&value);

    // Zero or -zero? This will fit into a half-float

    if ((ivalue & 0x7ffffffffffffff) == 0)
        writeHalfFloat(ivalue >> 48);

    // Inf, sNaN or qNan? These can all be represended by a half float too

    else if ((ivalue & 0x7ff0000000000000) == 0x7ff0000000000000)
    {
        uint16_t halfFloat = (ivalue >> 48) & 0xfc00;   // sign+exp
        halfFloat         |= (ivalue >> 42) & 0x03ff;   // significand

        writeHalfFloat(halfFloat);
    }

    // Now range check the double to see if it will fit into a smaller type
    // Note, this does not converting into a subnormal for the smaller type

    else
    {
        short exp = ((ivalue >> 52) & 0x7ff) - 1023;

        // Is the exponent small enough for a half-float and are
        // the trailing 52-10=42 bits of the significand zero?

        if ((exp >= -14) && (exp <= 15) && ((ivalue & 0x3ffffffffff) == 0))
        {
            uint16_t halfFloat = (ivalue >> 48) & 0x8000;   // sign
            halfFloat         |= (exp+15) << 10;            // exp
            halfFloat         |= (ivalue >> 42) & 0x03ff;   // significand

            writeHalfFloat(halfFloat);
        }

        // Is the exponent small enough for a float and are
        // the trailing 52-23=29 bits of the significand zero?

        else if ((exp >= -126) && (exp <= 127) && ((ivalue & 0x1fffffff) == 0))
        {
            uint32_t fFloat = (ivalue >> 32) & 0x80000000;  // sign
            fFloat         |= (exp+127) << 23;              // exp
            fFloat         |= (ivalue >> 29) & 0x007fffff;  // significand

            writeFloat(fFloat);
        }

        // If everything else fails, then we can't compress the double

        else
            writeDouble(ivalue);
    }
}


void CborEncode::write(const uint8_t *bytes, size_t length)
{
    writeBytes(MajorType::ByteString, bytes, length);
}


void CborEncode::write(const char *str, size_t length)
{
    writeBytes(MajorType::TextString, reinterpret_cast<const uint8_t *>(str), length);
}


void CborEncode::write(const CborEncode &rhs)
{
    buffer.insert(buffer.end(),
                  rhs.buffer.data(), rhs.buffer.data()+rhs.buffer.size());
}


void CborEncode::startArray()
{
    buffer.push_back(MajorType::Array+31);
}


void CborEncode::endArray()
{
    buffer.push_back(MajorType::Break);
}


void CborEncode::startMap()
{
    buffer.push_back(MajorType::Map+31);
}

void CborEncode::endMap()
{
    buffer.push_back(MajorType::Break);
}


//-----------------------------------------------------------------------------
//
// This function writes a string of bytes.
//
//-----------------------------------------------------------------------------

void CborEncode::writeBytes(uint8_t majorType, const uint8_t *string, size_t length)
{
    writeUInt64(majorType, length);
    buffer.insert(buffer.end(), string, string+length);
}

