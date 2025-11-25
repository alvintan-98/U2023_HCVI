//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

#include <cstdint>
#include <vector>
#include <string>
#include <string.h>
#include <boost/utility/string_view.hpp> // replace with std::string_view when available

namespace LTXC
{
class CborEncode
{
public:
    void clear() { buffer.clear(); }

    inline void write(int8_t  value);
    inline void write(int16_t value);
    inline void write(int32_t value);
    inline void write(int64_t value);
    void write(uint8_t  value) {writeUInt8(MajorType::UnsignedInteger, value);}
    void write(uint16_t value) {writeUInt16(MajorType::UnsignedInteger, value);}
    void write(uint32_t value) {writeUInt32(MajorType::UnsignedInteger, value);}
    void write(uint64_t value) {writeUInt64(MajorType::UnsignedInteger, value);}

    inline void write(bool value);
    void write(float  value);
    void write(double value);

    void write(const uint8_t *bytes, size_t length);    // Byte string
    void write(const char *str, size_t length);         // Text string
    void write(const char *str) { write(str, strlen(str)); }
    void write(const std::string &str) { write(str.data(), str.length()); }
    void write(const boost::string_view &str) { write(str.data(), str.length()); }

    void write(const CborEncode &rhs);

    void writeNull() { buffer.push_back(MajorType::Null); }
    void writeTag(uint64_t tag) { writeUInt64(MajorType::Tag, tag); }

    void startArray();
    void endArray();
    void startMap();
    void endMap();

    const uint8_t * data() const { return buffer.data(); }
    size_t size() const { return buffer.size(); }

private:
    enum MajorType
    {
        UnsignedInteger = 0x00,
        NegativeInteger = 0x20,
        ByteString      = 0x40,
        TextString      = 0x60,
        Array           = 0x80,
        Map             = 0xa0,
        Tag             = 0xc0,
        Boolean         = 0xf4, // LSB encodes true or false.
        Null            = 0xf6,
        HalfFloat       = 0xf9,
        Float           = 0xfa,
        Double          = 0xfb,
        Break           = 0xff
    };

    inline void writeUInt8 (uint8_t majorType, uint8_t  value);
    inline void writeUInt16(uint8_t majorType, uint16_t value);
    inline void writeUInt32(uint8_t majorType, uint32_t value);
    inline void writeUInt64(uint8_t majorType, uint64_t value);
    inline void writeHalfFloat(uint16_t value);
    inline void writeFloat(uint32_t value);
    inline void writeDouble(uint64_t value);

    void writeBytes(uint8_t majorType, const uint8_t *string, size_t length);

    // Our only data member

    std::vector<uint8_t> buffer;
};


//-----------------------------------------------------------------------------
//
// These methods have been carefully written for performance.
//
//-----------------------------------------------------------------------------

void CborEncode::write(int8_t value)
{
    if (value >= 0)
        writeUInt8(MajorType::UnsignedInteger, value);
    else
        writeUInt8(MajorType::NegativeInteger, -1-value);
}


void CborEncode::write(int16_t value)
{
    if (value >= 0)
        writeUInt16(MajorType::UnsignedInteger, value);
    else
        writeUInt16(MajorType::NegativeInteger, -1-value);
}


void CborEncode::write(int32_t value)
{
    if (value >= 0)
        writeUInt32(MajorType::UnsignedInteger, value);
    else
        writeUInt32(MajorType::NegativeInteger, -1-value);
}


void CborEncode::write(int64_t value)
{
    if (value >= 0)
        writeUInt64(MajorType::UnsignedInteger, value);
    else
        writeUInt64(MajorType::NegativeInteger, -1-value);
}


void CborEncode::writeUInt8(uint8_t majorType, uint8_t value)
{
    if (value <= 23)
        buffer.push_back(majorType+value);
    else
    {
        buffer.push_back(majorType+24);
        buffer.push_back(value);
    }
}


void CborEncode::writeUInt16(uint8_t majorType, uint16_t value)
{
    uint8_t *ptr8 = reinterpret_cast<uint8_t *>(&value);

    if (value <= 23)
        buffer.push_back(majorType+ptr8[0]);
    else if (value <= 0xff)
    {
        buffer.push_back(majorType+24);
        buffer.push_back(ptr8[0]);
    }
    else
    {
        buffer.push_back(majorType+25);
        buffer.push_back(ptr8[1]);
        buffer.push_back(ptr8[0]);
    }
}


void CborEncode::writeUInt32(uint8_t majorType, uint32_t value)
{
    uint8_t *ptr8 = reinterpret_cast<uint8_t *>(&value);

    if (value <= 23)
        buffer.push_back(majorType+ptr8[0]);
    else if (value <= 0xff)
    {
        buffer.push_back(majorType+24);
        buffer.push_back(ptr8[0]);
    }
    else if (value <= 0xffff)
    {
        buffer.push_back(majorType+25);
        buffer.push_back(ptr8[1]);
        buffer.push_back(ptr8[0]);
    }
    else
    {
        // Its quicker to call resize instead of lots of push_backs

        size_t s = buffer.size();
        buffer.resize(s+5);

        buffer[s] = majorType+26;
        *(uint32_t*)&buffer[s+1] = htobe32(value);
    }
}


void CborEncode::writeUInt64(uint8_t majorType, uint64_t value)
{
    uint8_t *ptr8 = reinterpret_cast<uint8_t *>(&value);

    if (value <= 23)
        buffer.push_back(majorType+ptr8[0]);
    else if (value <= 0xff)
    {
        buffer.push_back(majorType+24);
        buffer.push_back(ptr8[0]);
    }
    else if (value <= 0xffff)
    {
        buffer.push_back(majorType+25);
        buffer.push_back(ptr8[1]);
        buffer.push_back(ptr8[0]);
    }
    else if (value <= 0xffffffff)
    {
        // Its quicker to call resize instead of lots of push_backs

        size_t s = buffer.size();
        buffer.resize(s+5);

        buffer[s] = majorType+26;
        *(uint32_t*)&buffer[s+1] = htobe32(value);
    }
    else
    {
        // Its quicker to call resize instead of lots of push_backs

        size_t s = buffer.size();
        buffer.resize(s+9);

        buffer[s] = majorType+27;
        *(uint64_t*)&buffer[s+1] = htobe64(value);
    }
}


void CborEncode::write(bool value)
{
    buffer.push_back(MajorType::Boolean + (value?1:0));
}


void CborEncode::writeHalfFloat(uint16_t value)
{
    buffer.push_back(MajorType::HalfFloat);
    buffer.push_back((value >> 8) & 0xff);
    buffer.push_back((value >> 0) & 0xff);
};


void CborEncode::writeFloat(uint32_t value)
{
    size_t s = buffer.size();
    buffer.resize(s+5);

    buffer[s] = MajorType::Float;
    *(uint32_t*)&buffer[s+1] = htobe32(value);
};


void CborEncode::writeDouble(uint64_t value)
{
    size_t s = buffer.size();
    buffer.resize(s+9);

    buffer[s] = MajorType::Double;
    *(uint64_t*)&buffer[s+1] = htobe64(value);
};
}
