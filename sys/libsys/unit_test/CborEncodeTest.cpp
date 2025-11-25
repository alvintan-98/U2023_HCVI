#include <unit_test/LtxSutMacros.h>
#include "CborEncode.h"
#include <limits>
#include <math.h>

using namespace std;
using namespace LTXC;


static bool checkBuffer(const char *message, CborEncode &ce, vector<uint8_t> &expected)
{
    bool result = true;

    if (ce.size() != expected.size())
        result = false;

    for (size_t i = 0; ((i < ce.size()) && (i < expected.size())); ++i)
    {
        if (ce.data()[i] != expected[i])
            result = false;
    }

    cout << "\n" << message << ": " << (result ? "passed" : "failed") << endl;

    cout << "Expected: " << hex;
    for (size_t i = 0; i < expected.size(); ++i)
    {
        cout << (unsigned int)expected[i] << " ";
    }
    cout << endl;

    cout << "Actual:   ";
    for (size_t i = 0; i < ce.size(); ++i)
    {
        cout << (unsigned int)ce.data()[i] << " ";
    }
    cout << dec << endl;

    return result;
}


TEST(Array)
{
    CborEncode ce;

    ce.startArray();
    ce.write(1);
    ce.startArray();
    ce.write(2);
    ce.write(3);
    ce.endArray();
    ce.startArray();
    ce.write(4);
    ce.write(5);
    ce.endArray();
    ce.endArray();

    vector<uint8_t> expected =
    {
        0x9f, 0x01, 0x9f, 0x02, 0x03, 0xff, 0x9f, 0x04, 0x05, 0xff, 0xff
    };

    CHECK(checkBuffer("Nested arrays with ints", ce, expected));
}


TEST(Map)
{
    CborEncode ce;

    ce.startMap();
    ce.write("Fun");
    ce.write(true);
    ce.write("Amt");
    ce.write(-2);
    ce.endMap();

    vector<uint8_t> expected =
    {
        0xbf, 0x63, 'F', 'u', 'n', 0xf5, 0x63, 'A', 'm', 't', 0x21, 0xff
    };

    CHECK(checkBuffer("Map", ce, expected));
}


TEST(UnsignedInts)
{
    CborEncode ce;

    ce.write(uint8_t (1));      // These should all be encoded in place
    ce.write(uint16_t(1));
    ce.write(uint32_t(1));
    ce.write(uint64_t(1));
    ce.write(uint8_t (0x20));   // These should all map to one byte
    ce.write(uint16_t(0x20));
    ce.write(uint32_t(0x20));
    ce.write(uint64_t(0x20));
    ce.write(uint16_t(0x3000)); // These should map to two bytes
    ce.write(uint32_t(0x3000));
    ce.write(uint64_t(0x3000));
    ce.write(uint32_t(0x40000000)); // 4 bytes
    ce.write(uint64_t(0x40000000));
    ce.write(uint64_t(0x5000000000));   // 8 bytes

    vector<uint8_t> expected =
    {
        0x1, 0x1, 0x1, 0x1,
        0x18, 0x20, 0x18, 0x20, 0x18, 0x20, 0x18, 0x20,
        0x19, 0x30, 0x00, 0x19, 0x30, 0x00, 0x19, 0x30, 0x00,
        0x1a, 0x40, 0x00, 0x00, 0x00, 0x1a, 0x40, 0x00, 0x00, 0x00,
        0x1b, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00
    };

    CHECK(checkBuffer("Single and multi-byte unsigned ints", ce, expected));
}


TEST(Zero)
{
    CborEncode ce;

    ce.write(float(0.0));   // These should all map to a half-float
    ce.write(double(0.0));
    ce.write(float(-0.0));
    ce.write(double(-0.0));

    vector<uint8_t> expected =
    {
        0xf9, 0x00, 0x00,
        0xf9, 0x00, 0x00,
        0xf9, 0x80, 0x00,
        0xf9, 0x80, 0x00
    };

    CHECK(checkBuffer("Floating point zeros", ce, expected));
}


TEST(Infinity)
{
    CborEncode ce;

    // These should all map to a half-float

    ce.write(float(numeric_limits<float>::infinity()));
    ce.write(double(numeric_limits<double>::infinity()));
    ce.write(float(-numeric_limits<float>::infinity()));
    ce.write(double(-numeric_limits<double>::infinity()));

    vector<uint8_t> expected =
    {
        0xf9, 0x7c, 0x00,
        0xf9, 0x7c, 0x00,
        0xf9, 0xfc, 0x00,
        0xf9, 0xfc, 0x00
    };

    CHECK(checkBuffer("Floating point infinities", ce, expected));
}


TEST(NaN)
{
    CborEncode ce;

    // These should all map to a half-float

    ce.write(float(numeric_limits<float>::quiet_NaN()));
    ce.write(double(numeric_limits<double>::quiet_NaN()));
    ce.write(float(numeric_limits<float>::signaling_NaN()));
    ce.write(double(numeric_limits<double>::signaling_NaN()));

    vector<uint8_t> expected =
    {
        0xf9, 0x7e, 0x00,
        0xf9, 0x7e, 0x00,
        0xf9, 0x7d, 0x00,
        0xf9, 0x7d, 0x00
    };

    CHECK(checkBuffer("Floating point NaNs", ce, expected));
}


TEST(HalfFloat)
{
    CborEncode ce;

    // These should all map to a half-float. Refer to
    // https://en.wikipedia.org/wiki/Half-precision_floating-point_format
    // to see why these numbers were chosen.

    ce.write(float(1));                 // Various versions of 1
    ce.write(double(1));
    ce.write(-float(1));
    ce.write(-double(1));
    ce.write(float(1 + powf(2, -10)));  // Next smallest half-float after 1
    ce.write(double(1 + pow(2, -10)));
    ce.write(-float(1 + powf(2, -10)));
    ce.write(-double(1 + pow(2, -10)));
    ce.write(float(2));
    ce.write(double(2));
    ce.write(-float(2));
    ce.write(-double(2));
    ce.write(float(65504));             // Max half-float
    ce.write(double(65504));
    ce.write(-float(65504));
    ce.write(-double(65504));
    ce.write(float(powf(2, -14)));      // Minimum normal
    ce.write(double(pow(2, -14)));
    ce.write(-float(powf(2, -14)));
    ce.write(-double(pow(2, -14)));
    ce.write(float(0.333251953125));    // Closest reprentation to 1/3
    ce.write(double(0.333251953125));
    ce.write(-float(0.333251953125));
    ce.write(-double(0.333251953125));

    vector<uint8_t> expected =
    {
        0xf9, 0x3c, 0x00,
        0xf9, 0x3c, 0x00,
        0xf9, 0xbc, 0x00,
        0xf9, 0xbc, 0x00,
        0xf9, 0x3c, 0x01,
        0xf9, 0x3c, 0x01,
        0xf9, 0xbc, 0x01,
        0xf9, 0xbc, 0x01,
        0xf9, 0x40, 0x00,
        0xf9, 0x40, 0x00,
        0xf9, 0xc0, 0x00,
        0xf9, 0xc0, 0x00,
        0xf9, 0x7b, 0xff,
        0xf9, 0x7b, 0xff,
        0xf9, 0xfb, 0xff,
        0xf9, 0xfb, 0xff,
        0xf9, 0x04, 0x00,
        0xf9, 0x04, 0x00,
        0xf9, 0x84, 0x00,
        0xf9, 0x84, 0x00,
        0xf9, 0x35, 0x55,
        0xf9, 0x35, 0x55,
        0xf9, 0xb5, 0x55,
        0xf9, 0xb5, 0x55
    };

    CHECK(checkBuffer("Half-float", ce, expected));
}


TEST(Float)
{
    CborEncode ce;

    // These should all map to a single-precision float. Refer to
    // https://en.wikipedia.org/wiki/Single-precision_floating-point_format
    // to see why these numbers were chosen.

    ce.write(float(powf(2, -126)));   // Mininum normal
    ce.write(double(pow(2, -126)));
    ce.write(-float(powf(2, -126)));
    ce.write(-double(pow(2, -126)));
    ce.write(float((1.0 - pow(2, -24)) * pow(2, 128))); // Maximum
    ce.write(double((1.0 - pow(2, -24)) * pow(2, 128)));
    ce.write(-float((1.0 - pow(2, -24)) * pow(2, 128)));
    ce.write(-double((1.0 - pow(2, -24)) * pow(2, 128)));
    ce.write(float(3.1415927410));      // Almost pi
    ce.write(double(float(3.1415927410)));
    ce.write(-float(3.1415927410));
    ce.write(-double(float(3.1415927410)));

    vector<uint8_t> expected =
    {
        0xfa, 0x00, 0x80, 0x00, 0x00,
        0xfa, 0x00, 0x80, 0x00, 0x00,
        0xfa, 0x80, 0x80, 0x00, 0x00,
        0xfa, 0x80, 0x80, 0x00, 0x00,
        0xfa, 0x7f, 0x7f, 0xff, 0xff,
        0xfa, 0x7f, 0x7f, 0xff, 0xff,
        0xfa, 0xff, 0x7f, 0xff, 0xff,
        0xfa, 0xff, 0x7f, 0xff, 0xff,
        0xfa, 0x40, 0x49, 0x0f, 0xdb,
        0xfa, 0x40, 0x49, 0x0f, 0xdb,
        0xfa, 0xc0, 0x49, 0x0f, 0xdb,
        0xfa, 0xc0, 0x49, 0x0f, 0xdb
    };

    CHECK(checkBuffer("Single-precision float", ce, expected));
}


TEST(Double)
{
    CborEncode ce;

    // These should all map to a double-precision float.

    ce.write(double(1.1));          // Too many significant digits for a float
    ce.write(-double(1.1));
    ce.write(double(pow(2,130)));   // Too large exponent for a float
    ce.write(-double(pow(2,130)));  // Too large exponent for a float
    ce.write(double(pow(2,-130)));  // Too small exponent for a float
    ce.write(-double(pow(2,-130))); // Too small exponent for a float

    vector<uint8_t> expected =
    {
        0xfb, 0x3f, 0xf1, 0x99, 0x99, 0x99, 0x99, 0x99, 0x9a,
        0xfb, 0xbf, 0xf1, 0x99, 0x99, 0x99, 0x99, 0x99, 0x9a,
        0xfb, 0x48, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xfb, 0xc8, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xfb, 0x37, 0xd0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xfb, 0xb7, 0xd0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };

    CHECK(checkBuffer("Double-precision float", ce, expected));
}


SIMPLE_RUN_ALL()

