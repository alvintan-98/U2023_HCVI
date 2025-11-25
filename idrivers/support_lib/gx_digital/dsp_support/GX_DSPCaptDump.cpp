#include <iostream>
#include "GX_DSPCaptDev.h"

#include <string>

using namespace std;

namespace GX_DSPCAPT
{

void Capture::dump()
{
    INDENT(2);

    dprintf("Capture: %s\n", mName.c_str());
    dprintf("{\n");
    dprintf("  Type:              ");
    switch (mLayout)
    {
        case PARALLEL:
            printf("Parallel\n");
            break;
        case MSBFIRST:
            printf("MSB-first\n");
            break;
        case LSBFIRST:
            printf("LSB-first\n");
            break;
    }
    dprintf("  Number of Words: %d\n", mNumWords);
    dprintf("  Number of Bits : %d\n", mNumBits);


    dprintf("}\n");
}

////////////////////////////////////////////////////////////////////////////////
void Device::dump()
{
}

////////////////////////////////////////////////////////////////////////////////
void Devices::dump()
{
    INDENT(2);
    dprintf("DriverSet:\n");
    dprintf("{\n");
    for (iterator it = begin(); it != end(); it++)
    {
        it->second->dump();
    }
    dprintf("}\n");
}

void Captures::dump()
{
    INDENT(2);
    dprintf("Captures\n");
    dprintf("{\n");
    for (iterator it = begin(); it != end(); it++)
    {
        Capture* captureInfo = it->second;
        captureInfo->dump();
    }
    dprintf("}\n");
}

void CaptMgr::dump()
{
    dprintf("CaptMgr");
    dprintf("{\n");
    Namespace::dump();
    mCaptures.dump();
    dprintf("}\n");
}

///////////////////////////////////////////////////////////////////////////
void ParallelCapture::Bee::dump()
{

    INDENT(2);

    dprintf("SegmentNo %d,  version : parallel.v1,  mask %LX\n", mSegmentNo, (unsigned long long) mMask);
    dprintf("{\n");
    dprintf("  %6s %18s => (%6s,%6s,%10s)\n", "Pin", "", "Site", "Word", "Value");

    for (int i = 0; i < 64; i++)
    {
        SiteNo siteNo = mSwizzleTable[i].mSiteNo;
        uint32_t wordNo = mSwizzleTable[i].mWordNo;
        uint32_t value = mSwizzleTable[i].mValue;

        if (mSwizzleTable[i].mValue)
        {
            dprintf("  %6d (%16LX) => (%6d,%6d,  %08X)\n", i, 1ULL << i, siteNo, wordNo, value);
        }
#if 0
        else
        {
            dprintf("  %6d (%16LX) => (%6s,%6s,  %8s)\n", i, 1L<<i,"-", "-", "-");
        }
#endif
    }
    dprintf("}\n");

}


}

