#pragma once

////////////////////////////////////////////////////////////////////////////////
#include "GX_DSPCommon.h"

#include <iostream>
using namespace GX_DSP;
namespace GX_DSPSEND {
// NAMESPACE ///////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

typedef uint32_t ChannelNo;
////////////////////////////////////////////////////////////////////////////////
class SegmentOrderTableEntry
{
public:
    std::string mGroupName;
    uint32_t mNumPins;
    uint32_t mNumModules;
    uint32_t mModeNo;          // modes 0,1,2,3  x1 x2 x4 x8
    uint32_t mPatternLength;
    uint32_t mMemOffset;

public:
    SegmentOrderTableEntry();
};

////////////////////////////////////////////////////////////////////////////////
class SegmentOrderTable: public std::vector<SegmentOrderTableEntry>
{
public:
    uint32_t mSegmentNo;
    uint32_t mMemId;
    uint32_t mMemOffset;
    uint32_t mMemSize;

public:
    SegmentOrderTable();
    ~SegmentOrderTable();

    void dump();
};

////////////////////////////////////////////////////////////////////////////////
class GroupInfo;
class MuxMapEntry
{
public:
    GroupInfo* mGroupInfo; // to give error message only.
    uint32_t mModuleNo;
    uint32_t mChannelNo;

public:
    MuxMapEntry();

    void dump();
};

////////////////////////////////////////////////////////////////////////////////
class MuxConfig: public std::map<GX_DSP::PinNo, MuxMapEntry>
{
public:
    uint32_t mSegmentNo;
    uint32_t mNumModules;
    uint32_t mModeNo;
    std::map<uint32_t, uint32_t> mDspgNoToMspgNo;

public:
    MuxConfig();

    void dump();
};

////////////////////////////////////////////////////////////////////////////////
}// NAMESPACE //////////////////////////////////////////////////////////////////

#include "GX_DSPMem.h"

namespace GX_DSPSEND {
// NAMESPACE ///////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class Device
{
public:
    BitSet flags;
    SegmentNo mSegmentNo;
    MuxConfig mDspgMuxCache;
    MuxConfig mRspgMuxCache;
    RspMem mRspMem;
    LTXC::Core::RegisterBus* mRegisterBus;

public:
    Device(SegmentNo segmentNo);
    virtual ~Device();

public:

    ////////////////////////////////////////////////////////////////////////////
    virtual uint32_t allocPatMem(uint32_t memSize, uint32_t modulo);
    virtual uint32_t getPatMemOffset(uint32_t memId);
    virtual void freePatMem(uint32_t memId);
    virtual const char* getPatMemErrorString();

    ////////////////////////////////////////////////////////////////////////////
    virtual void loadPatMem(uint32_t memOffset, void* bufferPtr, uint32_t bufferSize);
    virtual void loadRspPattern(PinNo pinNo, uint32_t baseOffset, std::vector<uint32_t>& pattern, uint32_t patternOffset, uint32_t patternLength);

    ////////////////////////////////////////////////////////////////////////////
    virtual void loadDspgMux(MuxConfig& muxConfig);
    virtual void loadRspgMux(MuxConfig& muxConfig);

    ////////////////////////////////////////////////////////////////////////////
    virtual void loadDspgSegmentOrderTable(SegmentOrderTable& segmentOrderTable);
    virtual void armDspg(SegmentOrderTable& segmentOrderTable);
    virtual void disarmDspg();

    virtual void armRspg(uint32_t patternOffset, uint32_t patternLengh);

#ifdef INCLUDE_UNUSED_CODE //QQQ INCLUDE_UNUSED_CODE
    virtual void disarmRspg();
#endif

    ////////////////////////////////////////////////////////////////////////////
    static uint32_t getNumModules(uint32_t numPins);
    static uint32_t getModeNo(uint32_t numPins);

    ////////////////////////////////////////////////////////////////////////////
    virtual void dump();
};

////////////////////////////////////////////////////////////////////////////////

class Devices: public std::map<SegmentNo, Device*>
{
    Devices();
    static Devices* mInstance;

public:

    static Devices* getInstance();
    ~Devices();

    void add(SegmentNo segmentNo);
    void dump();

};

////////////////////////////////////////////////////////////////////////////////
}// NAMESPACE //////////////////////////////////////////////////////////////////

