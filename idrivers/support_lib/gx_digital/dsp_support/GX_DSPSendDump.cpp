#include <iostream>
#include "GX_DSPDump.h"
#include "GX_DSPSend.h"
#include "support_lib/gx_digital/dsp_support/GX_DSPDebug.h"
#include <map>

////////////////////////////////////////////////////////////////////////////////
using namespace std;
using namespace GX_DSPSEND;

////////////////////////////////////////////////////////////////////////////////
namespace GX_DSPSEND
{
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
const char* getSendTypeName(DataLayout dataLayout)
{
    switch (dataLayout)
    {
        case LAYOUT_PARALLEL:
            return "PARALLEL";
        case LAYOUT_MSBFIRST:
            return "MSB FIRST";
        case LAYOUT_LSBFIRST:
            return "LSB FIRST";
    }
    return "UNDEFINED";
}

////////////////////////////////////////////////////////////////////////////////
const char* getReferenceTypeName(ReferenceType type)
{
    switch (type)
    {
        case UTL_PAT_REF_DSPSend:
            return "DSP";
        case UTL_PAT_REF_RegSend:
            return "REG";
    }
    return "NONE";
}

////////////////////////////////////////////////////////////////////////////////
void SegmentOrderTable::dump()
{
    uint32_t numEntries = size();
    if (numEntries)
    {

        dprintf("Segment Order Table\n");
        dprintf("{\n");
        {
            INDENT(2);

            dprintf("SegmentNo  = %4d\n", mSegmentNo);
            dprintf("mMemId     = %08X\n", mMemId);
            dprintf("mMemOffset = %08X (x4 :%08X)\n", mMemOffset, mMemOffset * 4);
            dprintf("mMemSize   = %d (x4 : %d)\n", mMemSize, mMemSize * 4);

            dprintf("\n");
            dprintf("%8s%20s%16s%16s%16s%16s%16s\n", "No", "mName", "mNumWords", "mNumPins", "mNumDspg", "mMode xN", "mMemOffset");
            dprintf("%8s%20s%16s%16s%16s%16s%16s\n", "----", "------------------", "-------------", "---------------", "---------------", "---------------", "---------------");

            for (uint32_t entry = 0; entry < numEntries; entry++)
            {
                dprintf("%8d%20s%16d%16d%16d%16d      0x%08x\n", entry, at(entry).mGroupName.c_str(), at(entry).mPatternLength, at(entry).mNumPins, at(entry).mNumModules, 1 << at(entry).mModeNo,
                        at(entry).mMemOffset);
            }

            dprintf("\n");
        }
        dprintf("}\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
void MuxConfig::dump()
{
    uint32_t numEntries = size();
    if (numEntries)
    {
        dprintf("Multiplexer\n");
        dprintf("{\n");
        {
            INDENT(2);
            dprintf("mSegmentNo    :    %d\n", mSegmentNo);
            dprintf("\n");
            dprintf("%16s%16s%16s\n", "mModuleNo", "mChannelNo", "mPinNo");
            dprintf("%16s%16s%16s\n", "---------", "----------", "------");

            for (iterator it = begin(); it != end(); it++)
            {
                PinNo pinNo = it->first;
                uint32_t channelNo = it->second.mChannelNo;
                uint32_t moduleNo = it->second.mModuleNo;
                dprintf("%16d%16d%16d\n", moduleNo, channelNo, pinNo);
            }
        }
        dprintf("}\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
void Device::dump()
{
}

////////////////////////////////////////////////////////////////////////////////
void Devices::dump()
{
}

////////////////////////////////////////////////////////////////////////////////
void SendInfo::dump()
{
    dprintf("Send\n");
    dprintf("{\n");
    {
        INDENT(2);
        dprintf("mName     : %s\n", mName.c_str());
        dprintf("mNumWords : %d\n", mNumWords);
        dprintf("mNumBits  : %d  (Number of Pins if LAYOUT PARALLEL)\n", mNumBits);

        mPinMap.dump();
    }
    dprintf("}\n");
}

////////////////////////////////////////////////////////////////////////////////
void SegmentInfo::dump()
{
    dprintf("Segment Info\n");
    dprintf("{\n");
    {
        INDENT(2);

        dprintf("mSegmentNo : %10d\n", mSegmentNo);
        dprintf("mMemId     : 0x%08X\n", mMemId);
        dprintf("mMemAddr   : 0x%08X (0x%08X)\n", mMemOffset, mMemOffset * 4);
        dprintf("mMemSize   : 0x%08X (0x%08X)\n", mMemSize, mMemSize * 4);
        dprintf("mNumPins   : %10u  (not calculated for register send)\n", mNumPins);
    }
    dprintf("}\n");
}

////////////////////////////////////////////////////////////////////////////////
void GroupInfo::dump()
{
    dprintf("Group\n");
    dprintf("{\n");
    {
        INDENT(2);

        dprintf("mName            :    %s\n", mName.c_str());
        dprintf("mDataLayoutType  :    %s\n", getSendTypeName(mDataLayoutType));
        dprintf("mReferenceType   :    %s\n", getReferenceTypeName(mReferenceType));
        dprintf("mPatternLengths  :    ");

        for (map<SegmentNo, uint32_t>::iterator it = mPatternLength.begin(); it != mPatternLength.end(); it++)
        {
            printf("(%u,%u) ", it->first, it->second);
        }
        dprintf("\n");
        dprintf("\n");

        for (Sends::iterator it = mSends.begin(); it != mSends.end(); it++)
        {
            it->second->dump();
        }

        dprintf("\n");

        for (std::map<SegmentNo, SegmentInfo>::iterator it = mSegmentInfo.begin(); it != mSegmentInfo.end(); it++)
        {
            it->second.dump();
        }
    }
    dprintf("}\n");
}

////////////////////////////////////////////////////////////////////////////////
void Groups::dump()
{
    for (iterator it = begin(); it != end(); it++)
    {
        it->second->dump();
    }
}

////////////////////////////////////////////////////////////////////////////////
void SegmentOrderTables::dump()
{
    if (size())
    {
        for (iterator it = begin(); it != end(); it++)
        {
            it->second.dump();
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void MuxesConfig::dump()
{
    if (size())
    {
        for (iterator it = begin(); it != end(); it++)
        {
            it->second.dump();
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void Setup::dump()
{
    dprintf("Setup\n");
    dprintf("{\n");
    {
        INDENT(2);
        dprintf("mName   :   \"%s\"\n", mName.c_str());
        dprintf("\n");
        mGroupOrderTable.dump();
        mSegmentOrderTables.dump();
        mMuxesConfig.dump();
    }
    dprintf("}\n");
}

////////////////////////////////////////////////////////////////////////////////
void Setups::dump()
{
    if (size())
    {
        for (iterator it = begin(); it != end(); it++)
        {
            it->second.dump();
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void GroupOrderTable::dump()
{

    dprintf("Group Order Table\n");
    dprintf("{\n");
    {
        INDENT(2);
        dprintf("%6s%20s\n", "mNo", "mGroup");
        dprintf("%6s%20s\n", "------", "-------------------");
        for (uint32_t no = 0; no < size(); no++)
        {
            dprintf("%6d%20s\n", no, at(no).c_str());
        }
    }
    dprintf("}\n");
}

////////////////////////////////////////////////////////////////////////////////
void SendMgr::dump()
{
    if (options.isSet(USE_DUMP))
    {
        mGroups.dump();
        mSetups.dump();
    }
}

////////////////////////////////////////////////////////////////////////////////
void PinVectors::dump()
{
    INDENT(2);

    cinfo << "PinVectors" << endl;

    dprintf("{\n");
    {
        INDENT(2);

        for (PinVectors::iterator it = begin(); it != end(); it++)
        {
            PinNo pinNo = it->first;
            vector<uint32_t>& pinData = it->second;
            if (pinData.size())
            {
                dprintf("PinNo %d\n", pinNo);
                GX_DSP::dump(pinData.data(), pinData.size() * 4, 4, 0);
            }
        }
    }
    dprintf("}\n");
}

////////////////////////////////////////////////////////////////////////////////
void SegmentVectors::dump()
{
    INDENT(2);

    cinfo << "SegmentVectors" << endl;

    dprintf("{\n");
    {
        INDENT(2);
        for (SegmentVectors::iterator it = begin(); it != end(); it++)
        {
            SegmentNo segmentNo = it->first;
            PinVectors& pinVectors = it->second;

            dprintf("SegmentNo %d\n", segmentNo);
            pinVectors.dump();
        }
    }
    dprintf("}\n");
}

////////////////////////////////////////////////////////////////////////////////
void ChannelsMap::dump()
{
    if (options.isSet(USE_DUMP))
    {

        INDENT(2);

        cinfo << "PinToChannelMap" << endl;

        dprintf("{\n");
        {
            INDENT(2);
            dprintf("%10s%10s\n", "mPinNo", "mChannelNo");
            for (ChannelsMap::iterator it = begin(); it != end(); it++)
            {
                dprintf("%10u%10i\n", (*it).mPinNo, (*it).mChannelNo);
            }
        }
        dprintf("}\n");
    }
}
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
}

