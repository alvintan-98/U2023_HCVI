#include <stdio.h>
#include <stdarg.h>

#include "UnisonDriver.h"
#include "support_lib/gx_digital/dsp_support/GX_DSPCommon.h"
#include "GX_DSPDebug.h"
#include <iostream>

////////////////////////////////////////////////////////////////////////////////
using namespace std;

namespace GX_DSP
{
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void dump(const void* pMem, int nBytes, int uFormat, int uBase)
{
    int uOffset;
    int uColumn;
    int nColumns;
    int uLineOffset;
    int nTimes = 1;

    switch (nBytes)
    {
        case 0:
            nBytes = 64;
            break;
    }

    switch (uFormat)
    {
        default:
            uFormat = 1;
            nColumns = 16;
            break;
        case 1:
            nColumns = 16;
            break;
        case 2:
            nColumns = 8;
            break;
        case 3:
            case 4:
            nColumns = 8;
            break;
        case 8:
            nColumns = 4;
            break;
    }

    switch (nTimes)
    {
        case 0:
            nTimes = 1;
            break;
    }

    while (nTimes--)
    {
        for (uOffset = 0; uOffset < nBytes;)
        {
            uLineOffset = uOffset;
            printf("          ");
            printf("%08X", (unsigned int) (uOffset) + uBase);
            printf(":  ");

            for (uColumn = 0; uColumn < nColumns; uColumn++)
            {
                printf(" ");

                if (uOffset < nBytes)
                {
                    switch (uFormat)
                    {
                        case 1:
                            printf("%02X", (unsigned int) *(unsigned char*) ((char*) pMem + uOffset));
                            break;
                        case 2:
                            printf("%04X", (unsigned int) *(unsigned short*) ((char*) pMem + uOffset));
                            break;
                        case 4:
                            printf("%08X", (unsigned int) *(unsigned int*) ((char*) pMem + uOffset));
                            break;
                        case 8:
                            printf("%016llX", (unsigned long long) *(unsigned long long*) ((char*) pMem + uOffset));
                            break;
                    }
                }
                else
                {
                    switch (uFormat)
                    {
                        case 1:
                            printf("  ");
                            break;
                        case 2:
                            printf("    ");
                            break;
                        case 4:
                            printf("        ");
                            break;
                    }
                }

                if (((uColumn + 1) % 2) == 0) printf(" ");
                if (((uColumn + 1) % 4) == 0) printf(" ");
                if (((uColumn + 1) % 8) == 0) printf(" ");

                uOffset += uFormat;
            }
            printf("*");
            for (; uLineOffset < uOffset; uLineOffset++)
            {
                if (uLineOffset < nBytes)
                {
                    int uSymbol = *(unsigned char*) ((char*) pMem + uLineOffset);
                    if (!isprint(uSymbol)) uSymbol = '.';
                    printf("%c", uSymbol);
                }
            }
            printf("*\n");
        }
        pMem = (char*) pMem + nBytes;
    }
    printf("\n");
}

////////////////////////////////////////////////////////////////////////////////
void dump(const void* pMem, int nWords, int nTimes)
{
    INDENT(2);

    int uWord;
    int uTime;

    switch (nWords)
    {
        case 0:
            nWords = 1;
            break;
    }

    switch (nTimes)
    {
        case 0:
            nTimes = 1;
            break;
    }

    dprintf("      ");

    for (uWord = 0; uWord < nWords; uWord++)
    {
        printf("   %02d    ", nWords - uWord - 1);
    }

    printf("\n");

    for (uTime = 0; uTime < nTimes; uTime++)
    {
        dprintf("%3d | ", uTime);

        for (uWord = 0; uWord < nWords; uWord++)
        {
            printf("%08X ", (unsigned int) *(unsigned int*) ((int*) pMem + nWords - uWord - 1));
        }
        pMem = (int*) pMem + nWords;
        printf("| \n");
    }
    dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
void dump(std::vector<uint32_t>& pattern, int uFormat)
{
    if (pattern.size())
    {
        dump(pattern.data(), pattern.size() * 4, uFormat, 0);

    }
}
////////////////////////////////////////////////////////////////////////////////
void dump(UTL::UnsignedM1D& data, uint32_t numBits, uint32_t numWords)
{
    //if (opts.isSet(DUMP::DATA))
    {
        INDENT(2);
        uint32_t wordSize = (numBits + 31) / 32;
        unsigned* startPtr;
        unsigned* endPtr;

        dprintf("unsigned M1D : size = %d\n", data.GetSize());
        dprintf("{\n");

        if (data.GetSize())
        {
            for (UTL::SiteIter siteIter = UTL::ActiveSites.Begin(); !siteIter.End(); ++siteIter)
            {
                SiteNo siteNo = siteIter.GetValue();
                data[siteNo].GetPointers(startPtr, endPtr);
                size_t size = endPtr - startPtr;

                if (size)
                {
                    INDENT(2);
                    dprintf("Site %d\n", siteNo);
                    dprintf("{\n");
                    uint32_t maxSize = std::min(numWords * wordSize, (uint32_t) size);

                    if (maxSize == 0) maxSize = size;

                    if (maxSize)
                    {
                        dump(startPtr, wordSize, maxSize / wordSize);
                    }
                    dprintf("}\n");
                }

            }
        }

        dprintf("}\n");
    }
}


////////////////////////////////////////////////////////////////////////////////
void SegmentSet::dump()
{
    dprintf("Segments  : {");
    for (const_iterator it = begin(); it != end(); it++)
    {
        printf("%2d ", (uint32_t) *it);
    }
    printf("}\n");
}

////////////////////////////////////////////////////////////////////////////////
void SiteSet::dump()
{
    dprintf("Sites     : {");

    for (const_iterator it = begin(); it != end(); it++)
    {
        ::printf("%2d ", (uint32_t) *it);
    }
    ::printf("}\n");
}

////////////////////////////////////////////////////////////////////////////////
void PinMap::dump()
{

    INDENT(2);

    mSiteSet.dump();
    mSegmentSet.dump();
    dprintf("PinMap\n");
    dprintf("{\n");
    for (uint32_t i = 0; i < size(); i++)
    {
        dprintf("%4d:  (%3d, %3d) <-> (%3d, %2d)\n", i, at(i).mSiteNo, at(i).mBitNo, at(i).mSegmentNo, at(i).mPinNo);
    }
    dprintf("}\n");
}


////////////////////////////////////////////////////////////////////////////////
void SegmentBee::dump()
{
}

////////////////////////////////////////////////////////////////////////////////
void SegmentBeeHive::dump()
{
}

////////////////////////////////////////////////////////////////////////////////
void Namespace::dump()
{
    INDENT(2);
    dprintf("Namespace %s\n", mName.c_str());
    dprintf("{\n");
    {
        INDENT(2);
        mSegmentSet.dump();

        for (std::map<SegmentNo, DomainNo>::iterator it = mSegmentToDomain.begin(); it != mSegmentToDomain.end(); it++)
        {
            dprintf("SegmentNo %d, DomainNo %d \n", it->first, it->second);
        }
        for (std::map<SegmentNo, SliceNo>::iterator it = mSegmentToSlice.begin(); it != mSegmentToSlice.end(); it++)
        {
            dprintf("SegmentNo %d, SliceNo %d \n", it->first, it->second);
        }
        for (std::map<SliceNo, DomainNo>::iterator it = mSliceToDomain.begin(); it != mSliceToDomain.end(); it++)
        {
            dprintf("SliceNo %d, DomainNo %d \n", it->first, it->second);
        }
        for (std::map<SliceNo, std::set<SegmentNo> >::iterator it = mSliceToSegments.begin(); it != mSliceToSegments.end(); it++)
        {
            dprintf("SliceNo %d,  Segments:", it->first);
            std::set<SegmentNo> segments = it->second;
            for (std::set<SegmentNo>::iterator it = segments.begin(); it != segments.end(); it++)
            {
                dprintf("%d ", *it);
            }
            dprintf("\n");
        }
        for (std::map<DomainNo, std::set<SegmentNo> >::iterator it = mDomainToSegments.begin(); it != mDomainToSegments.end(); it++)
        {
            dprintf("DomainNo %d,  Segments:", it->first);
            std::set<SegmentNo> segments = it->second;
            for (std::set<SegmentNo>::iterator it = segments.begin(); it != segments.end(); it++)
            {
                dprintf("%d ", *it);
            }
            dprintf("\n");
        }

        for (std::map<DomainNo, std::set<SliceNo> >::iterator it = mDomainToSlices.begin(); it != mDomainToSlices.end(); it++)
        {
            dprintf("DomainNo %d,  Slices:", it->first);
            std::set<SliceNo> slices = it->second;
            for (std::set<SliceNo>::iterator it = slices.begin(); it != slices.end(); it++)
            {
                dprintf("%d ", *it);
            }

            dprintf("\n");
        }

        for (std::map<DomainNo, std::string>::iterator it = mDomainNoToDomainName.begin(); it != mDomainNoToDomainName.end(); it++)
        {
            dprintf("DomainNo %d, Name = %s \n", it->first, it->second.c_str());
        }
    }
    dprintf("}\n");
}
////////////////////////////////////////////////////////////////////////////////
}///////////////////////////////////////////////////////////////////////////////

