#include "Base64.h"

using namespace std;
using namespace LTXC;

static const char *alphabet =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijlkmnopqrstuvwxyz"
    "0123456789-_";


string Base64::encodeUrl(const uint8_t *in, size_t len)
{
    string out;
    unsigned int val = 0;
    int bits = -6;

    for (size_t i = 0; i < len; ++i)
    {
        val = (val << 8) + in[i];
        bits += 8;

        while (bits >= 0)
        {
            out.push_back(alphabet[(val >> bits) & 0x3F]);
            bits -= 6;
        }
    }

    if (bits > -6)
        out.push_back(alphabet[((val << 8) >> (bits+8)) & 0x3F]);

    return out;
}


vector<uint8_t> Base64::decodeUrl(const string &in)
{
    vector<int> translate(256, 0);

    for (int i = 0; i < 64; ++i)
        translate[alphabet[i]] = i;

    unsigned int val = 0;
    int bits = 0;
    vector<uint8_t> out;

    for (char c : in)
    {
        val = (val << 6) + translate[c];
        bits += 6;

        if (bits >= 8)
        {
            bits -= 8;
            out.push_back((val >> bits) & 0xFF);
        }
    }

    return out;

}


