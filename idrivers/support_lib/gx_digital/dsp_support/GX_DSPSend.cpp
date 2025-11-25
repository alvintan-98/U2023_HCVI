#include <set>
#include <stdio.h>
#include <sstream>
#include <algorithm>
#include <iostream>

#include <config/phx_gx1/GX1Globals.h>

#include "GX_DSPSend.h"

////////////////////////////////////////////////////////////////////////////////
using namespace LTXC;
using namespace Core;
using namespace Cosmos;
using namespace XDB;
using namespace PHX_GX1;

using namespace std;
using namespace GX_DSP;

namespace GX_DSPSEND
{
const uint32_t DSPG_SOT_LOAD_MODULO = 64;        // 64 words to match PCPV 8 vector memory block boundry
const uint32_t DSPG_PATTERN_LOAD_MODULO = 64;    // 64 words to match PCPV 8 vector memory block boundry

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
static bool hasUseqPat()
{
    bool result = false;

    UTLDigitalSetupSupport digSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    if (digSupport.Valid())
    {
        int numPatterns = digSupport.GetNumPatterns();
        for (int patIndex = 0; patIndex < numPatterns; ++patIndex)
        {
            UTLPatternSupport patSupport = digSupport.GetPattern(patIndex);
            if (patSupport.Valid())
            {
                UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
                for (dsIter.Begin(); !dsIter.End(); ++dsIter)
                {
                    UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(*dsIter);

                    if (srcPatSupport.Valid())
                    {
                        UTLPatternType srcPatType = srcPatSupport.GetPatternType();
                        if (srcPatType.GetPatternContent() == UTL_USEQ_PAT)
                        {
                            result = true;
                            break;
                        }
                    }
                }
            }
        }
    }
    return result;
}

// Use 8 dspg 8 channels per dspg and on to one mux map
static bool forceDriectMapping()
{
    return hasUseqPat();
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void clearDstBits(vector<uint32_t>& dst, size_t dstSize, uint32_t bitNo, int numBits)
{
    uint32_t beginingOffset = (bitNo + 0) / 32;
    uint32_t endingOffset = (bitNo + numBits) / 32;
    int32_t overrideCount = (int) (endingOffset - beginingOffset - 1);

    uint32_t mask1 = (uint32_t(1 << ((bitNo + 0) % 32)) - 1);
    uint32_t mask2 = ~(uint32_t(1 << ((bitNo + numBits) % 32)) - 1);
    uint32_t mask = mask1 | mask2;

    size_t previousSize = dst.size();
    if (previousSize < dstSize)
    {
        dst.resize(dstSize);
        memset(dst.data() + previousSize, 0x0, (dstSize - previousSize) * sizeof(uint32_t));
    }

    if (beginingOffset == endingOffset)
    {
        dst[beginingOffset] &= mask;
    }
    else
    {
        dst[beginingOffset] &= mask1;
        if (mask2 != 0xFFFFFFFF) dst[endingOffset] &= mask2;
    }

    if (overrideCount > 0)
        memset(dst.data() + beginingOffset + 1, 0x0, overrideCount * sizeof(uint32_t));
}

////////////////////////////////////////////////////////////////////////////////
void serializeLsbFirstLayout(vector<uint32_t>& dst, const uint32_t* src, uint32_t nColumns, uint32_t maxRows, uint32_t offset, uint32_t nRows)
{
    uint32_t numWordsInRow = CEIL2N(nColumns, 32) / 32;
    uint32_t dstSize = CEIL2N(nColumns*maxRows, 32) / 32;

    clearDstBits(dst, dstSize, offset, nRows * nColumns);

    uint32_t* dstPtr = dst.data();
    uint32_t bitNo = offset;

    for (uint32_t rowNo = 0; rowNo < nRows; rowNo++)
    {
        for (uint32_t columnNo = 0; columnNo < nColumns; columnNo++)
        {
            if (src[columnNo / 32] & (1 << (columnNo % 32)))
            {
                dstPtr[bitNo / 32] |= (1 << (bitNo % 32));
            }
            bitNo++;
        }
        src += numWordsInRow;
    }
}

////////////////////////////////////////////////////////////////////////////////
void serializeMsbFirstLayout(vector<uint32_t>& dst, const uint32_t* src, uint32_t nColumns, uint32_t maxRows, uint32_t offset, uint32_t nRows)
{
    uint32_t numWordsInRow = CEIL2N(nColumns, 32) / 32;
    uint32_t dstSize = CEIL2N(nColumns*maxRows, 32) / 32;

    clearDstBits(dst, dstSize, offset, nRows * nColumns);
    uint32_t* dstPtr = dst.data();

    uint32_t bitNo = offset;

    for (uint32_t rowNo = 0; rowNo < nRows; rowNo++)
    {
        for (uint32_t i = 0; i < nColumns; i++)
        {
            uint32_t columnNo = nColumns - i - 1;
            if (src[columnNo / 32] & (1 << (columnNo % 32)))
            {
                dstPtr[bitNo / 32] |= (1 << (bitNo % 32));
            }
            bitNo++;
        }
        src += numWordsInRow;
    }
}

////////////////////////////////////////////////////////////////////////////////
void serializeParallelLayout(vector<uint32_t>& dst, const uint32_t* src, uint32_t nColumns, uint32_t maxRows, uint32_t offset, uint32_t nRows, uint32_t columnNo)
{
    uint32_t columnMask = 1 << (columnNo % 32);
    uint32_t numWordsInRow = CEIL2N(nColumns, 32) / 32;
    uint32_t dstSize = CEIL2N(maxRows, 32) / 32;

    clearDstBits(dst, dstSize, offset, nRows);

    uint32_t* dstPtr = dst.data();
    src += columnNo / 32;

    for (uint32_t rowNo = offset; rowNo < nRows + offset; rowNo++)
    {
        if (*src & columnMask)
        {
            dstPtr[rowNo / 32] |= 1 << (rowNo % 32);
        }
        src += numWordsInRow;
    }
}

////////////////////////////////////////////////////////////////////////////////

void dump(vector<uint32_t> array, int from, int num)
{
    int numWords = num;

    printf("%8s %32s\n", "  ", "33222222222211111111110000000000");
    printf("%8s %32s\n", "No", "10987654321098765432109876543210");
    printf("%8s %32s\n", "--", "--------------------------------");
    for (int wordNo = 0; wordNo < numWords; wordNo++)
    {
        printf("%8d ", wordNo);
        for (int bitNo = 0; bitNo < 32; bitNo++)
        {
            char bit = ((array[wordNo + from] >> (31 - bitNo)) & 1) + '0';
            printf("%c", bit);
        }
        printf("\n");
    }
    printf("\n");
}

////////////////////////////////////////////////////////////////////////////////
void createPatMemImage(std::vector<uint32_t>& dst, GroupInfo* group, SegmentNo segmentNo, uint32_t firstBlock, uint32_t numBlocks)
{

    uint32_t numChannels = 1 << group->mSegmentInfo[segmentNo].mModeNo;
    uint32_t numModules = group->mSegmentInfo[segmentNo].mNumModules;

    uint32_t numWordsPerBlock = 16 / numChannels;              // 16 words == 512 bit
    uint32_t blockSize = numModules * 16;                      // 16 words == 512 bit
    uint32_t numBitsPerBlock = numWordsPerBlock * 32;           // 32 bits per word

    uint32_t imageSize = numBlocks * blockSize;

    uint32_t patternOffset = firstBlock * numWordsPerBlock;
//    printf("firstBlock = %d;  numBlocks = %d;  imageSize = %d\n", firstBlock,numBlocks, imageSize);

    dst.resize(imageSize);

    uint32_t* dstPtr = dst.data();
    memset(dstPtr, 0xFF, imageSize * sizeof(uint32_t));

    ChannelsMap pinToChannel = group->mSegmentInfo[segmentNo].mPinToChannel;

    for (ChannelsMap::iterator it = pinToChannel.begin(); it != pinToChannel.end(); it++)
    {
        PinNo pinNo = (*it).mPinNo;
        ChannelNo channelNo = (*it).mChannelNo;

        vector<uint32_t>& pattern = group->mSegmentVectors[segmentNo][pinNo];
        uint32_t* patternPtr = pattern.data() + patternOffset;
        uint32_t patternLength = min(numBlocks * numWordsPerBlock, (uint32_t) pattern.size() - patternOffset);

        dstPtr = dst.data() + channelNo * numWordsPerBlock;

        while (patternLength)
        {
            uint32_t nWords = min(numWordsPerBlock, patternLength);

            memcpy(dstPtr, patternPtr, nWords * 4);

            patternPtr += nWords;
            patternLength -= nWords;
            dstPtr += blockSize;

        }
    }
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
BitSet options;

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
class LoadWaveformBee: public SegmentBee
{
public:
    SegmentNo mSegmentNo;
    GroupInfo *mGroupInfo;
    SendInfo&  mSendInfo;
    const UnsignedM1D&  mData;
    const UnsignedM&  mOffset;
    const UnsignedM&  mWordCount;


public:
    LoadWaveformBee(SegmentNo segmentNo, GroupInfo * group, SendInfo& sendInfo, const UnsignedM1D& data,const UnsignedM&  offset, const UnsignedM&  wordCount);

protected:
    ~LoadWaveformBee();

public:
    virtual void UserCode();

};


////////////////////////////////////////////////////////////////////////////////
LoadWaveformBee::LoadWaveformBee(SegmentNo segmentNo, GroupInfo * group, SendInfo& sendInfo, const UnsignedM1D& data, const UnsignedM&  offset, const UnsignedM&  wordCount):
       SegmentBee(), mSegmentNo(segmentNo), mGroupInfo(group), mSendInfo( sendInfo), mData(data),  mOffset(offset), mWordCount(wordCount)
{
}


////////////////////////////////////////////////////////////////////////////////
LoadWaveformBee::~LoadWaveformBee()
{
}


////////////////////////////////////////////////////////////////////////////////
void LoadWaveformBee::UserCode()
{
    bool dataChanged;
    ////////////////////////////////////////////////////////////////////////////
    PinMap& pinMap = mSendInfo.mPinMap;
    SegmentInfo& segmentInfo = mGroupInfo->mSegmentInfo[mSegmentNo];
    PinVectors& pinVectors = mGroupInfo->mSegmentVectors[mSegmentNo];

    const uint32_t* startPtr;
    const uint32_t* endPtr;

    uint32_t minOffset = 0xFFFFFFFF;
    uint32_t maxOffset = 0;

    for (PinMap::const_iterator it = pinMap.begin(); it != pinMap.end(); ++it)
    {
        SegmentNo segmentNo = it->mSegmentNo;
        if (segmentNo == mSegmentNo)
        {
            SiteNo siteNo = it->mSiteNo;
            BitNo bitNo = it->mBitNo;
            PinNo pinNo = it->mPinNo;


            mData[(SITE) siteNo].GetPointers(startPtr, endPtr);
            uint32_t maxWords = mSendInfo.mNumWords;
            uint32_t numWords = min(mSendInfo.mNumWords, uint32_t(endPtr - startPtr));

            uint32_t offset = (uint32_t) mOffset[siteNo];
            uint32_t wordCount = (uint32_t) mWordCount[siteNo];

            numWords = min(numWords, wordCount);


            if (startPtr)
            {
                switch (mGroupInfo->mDataLayoutType)
                {
                    case LAYOUT_PARALLEL:

                        minOffset = min(minOffset, offset);
                        maxOffset = max(maxOffset, offset + wordCount);

                        serializeParallelLayout(pinVectors[pinNo], startPtr, mSendInfo.mNumBits, maxWords, offset, numWords, bitNo);
                        break;

                    case LAYOUT_MSBFIRST:
                        minOffset = min(minOffset, offset * mSendInfo.mNumBits);
                        maxOffset = max(maxOffset, (offset + wordCount) * mSendInfo.mNumBits);

                        serializeMsbFirstLayout(pinVectors[pinNo], startPtr, mSendInfo.mNumBits, maxWords, offset * mSendInfo.mNumBits, numWords);
                        break;

                    case LAYOUT_LSBFIRST:
                        minOffset = min(minOffset, offset * mSendInfo.mNumBits);
                        maxOffset = max(maxOffset, (offset + wordCount) * mSendInfo.mNumBits);

                        serializeLsbFirstLayout(pinVectors[pinNo], startPtr, mSendInfo.mNumBits, maxWords, offset * mSendInfo.mNumBits, numWords);
                        break;
                }
            }
            segmentInfo.flags.set(DATA_CHANGED);
        }
    }

    if (segmentInfo.flags.isSet(DATA_CHANGED))
    {
        if (mGroupInfo->mReferenceType == UTL_PAT_REF_DSPSend)
        {
            vector<uint32_t> image;

            uint32_t numChannels = 1 << segmentInfo.mModeNo;
            uint32_t numModules = segmentInfo.mNumModules;
            uint32_t numWordsPerBlock = 16 / numChannels;              // 16 words == 512 bit
            uint32_t blockSize = numModules * 16;               // 16 words == 512 bit
            uint32_t numBitsPerBlock = numWordsPerBlock * 32;           // 32 bits per word

            uint32_t firstBlock = minOffset / numBitsPerBlock;
            uint32_t lastBlock = (maxOffset-1) / numBitsPerBlock;
            uint32_t numBlocks = lastBlock - firstBlock + 1;

            uint32_t memOffset = segmentInfo.mMemOffset;
            uint32_t imageOffset = firstBlock * blockSize;
            uint32_t imageSize = numBlocks * blockSize;

            createPatMemImage(image, mGroupInfo, mSegmentNo, firstBlock, numBlocks);

            ////////////////////////////////////////////////////////////////////////
            if (segmentInfo.mMemId != 0)
            {
                Devices::getInstance()->at(mSegmentNo)->loadPatMem(memOffset + imageOffset, image.data(), image.size());
            }
        }

        if (mGroupInfo->mReferenceType == UTL_PAT_REF_RegSend)
        {
            uint32_t patternLength = CEIL2N(mGroupInfo->mPatternLength[mSegmentNo], 32) / 32;
            uint32_t loadOffset = segmentInfo.mMemOffset / 4;

            uint32_t patternOffset = minOffset / 32;
            patternLength = min(patternLength, (maxOffset + 31) / 32 - patternOffset);

            if (segmentInfo.mMemId != 0)
            {
                PinVectors& pinVectors = mGroupInfo->mSegmentVectors[mSegmentNo];

                for (PinVectors::iterator it = pinVectors.begin(); it != pinVectors.end(); it++)
                {
                    PinNo pinNo = it->first;
                    vector<uint32_t>& pattern = it->second;
                    Devices::getInstance()->at(mSegmentNo)->loadRspPattern(pinNo, loadOffset, pattern, patternOffset, patternLength);
                }
            }
        }

    }
    segmentInfo.flags.reset(DATA_CHANGED);
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
class LoadWaveformHive: public SegmentBeeHive
{
public:
    LoadWaveformHive();
    bool init(GroupInfo * group, SendInfo& sendInfo, const UnsignedM1D& data, const UnsignedM& offset, const UnsignedM& wordCount);
};

////////////////////////////////////////////////////////////////////////////////
LoadWaveformHive::LoadWaveformHive() :
        SegmentBeeHive()
{
    if (options.isSet(USE_MULTI_THREADING)) flags.set(USE_MULTI_THREADING);
    else flags.reset(USE_MULTI_THREADING);
}

////////////////////////////////////////////////////////////////////////////////
bool LoadWaveformHive::init(GroupInfo * group, SendInfo& sendInfo, const UnsignedM1D& data, const UnsignedM& offset, const UnsignedM& wordCount)
{
    ////////////////////////////////////////////////////////////////////////////
    for (map<SegmentNo, SegmentInfo>::iterator it = group->mSegmentInfo.begin(); it != group->mSegmentInfo.end(); it++)
    {
        SegmentNo segmentNo = it->first;
        // mSegmentVectors is a map. map modifications: insert/erase are not thread safe.
        // The next line inserts, if necessary,  new elements into the map before for use in LoadWaveformBee::UserCode(), which runs in multiple concurrent threads.
        PinVectors& pinVectors = group->mSegmentVectors[segmentNo];
        insert(segmentNo, new LoadWaveformBee(segmentNo, group, sendInfo, data, offset, wordCount));
    }

    return true;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
SendInfo::~SendInfo()
{
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
SegmentInfo::SegmentInfo()
{
    mSegmentNo = 0;
    mMemId = 0;
    mMemSize = 0;
    mMemOffset = 0;
    mNumPins = 0;
    mNumModules = 0;
    mModeNo = 0;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
GroupInfo::GroupInfo()
{
    mDataLayoutType = LAYOUT_UNDEFINED;
    mReferenceType = UTL_PAT_REF_Invalid;
    flags.set(GROUP_CHANGED);
}

////////////////////////////////////////////////////////////////////////////////
GroupInfo::~GroupInfo()
{
}

////////////////////////////////////////////////////////////////////////////////
SendInfo* GroupInfo::addSend(const UTL::PinML& pinML, const std::string& name, DataLayout dataLayoutType, ReferenceType referenceType, uint32_t numWords, uint32_t numBits)
{
    SendInfo* sendInfo = 0;
    uint32_t patternLength = 0;

    if (mDataLayoutType == dataLayoutType && mReferenceType == referenceType)
    {
        flags.set(GROUP_CHANGED);

        switch (mDataLayoutType)
        {
            case LAYOUT_PARALLEL:
                patternLength = numWords;
                break;
            case LAYOUT_MSBFIRST:
                patternLength = numBits * numWords;
                break;
            case LAYOUT_LSBFIRST:
                patternLength = numBits * numWords;
                break;
            default:
                break;
        }

        sendInfo = new SendInfo;

        sendInfo->mGroup = this;
        sendInfo->mName = name;
        sendInfo->mNumBits = numBits;
        sendInfo->mNumWords = numWords;
        sendInfo->mPatternLength = patternLength;
        sendInfo->mPinML = pinML;
        sendInfo->mPinMap.add(pinML, SendMgr::mHwAttr);

        mSends[name] = sendInfo;
        mPatternLength.clear();

        for (Sends::iterator it = mSends.begin(); it != mSends.end(); it++)
        {
            SendInfo* sendInfo = it->second;
            SegmentSet& segments = sendInfo->mPinMap.mSegmentSet;
            for (SegmentSet::iterator it = segments.begin(); it != segments.end(); it++)
            {
                SegmentNo segmentNo = *it;
                mPatternLength[segmentNo] = max(mPatternLength[segmentNo], sendInfo->mPatternLength);
            }
        }

    }

    return sendInfo;
}

////////////////////////////////////////////////////////////////////////////////
void GroupInfo::start()
{
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
uint32_t DspGroupInfo::calculateMemSize(uint32_t numModules, uint32_t numChannels, uint32_t patternLength)
{
    patternLength = CEIL2N(patternLength, 64) / 64 * 2;    // in words
    uint32_t numWordsPerBlock = 16 / numChannels;
    uint32_t blockSize = numModules * 16;
    uint32_t memSize = CEILM(patternLength,numWordsPerBlock) / numWordsPerBlock * blockSize;

    return memSize;
}

////////////////////////////////////////////////////////////////////////////////
void DspGroupInfo::allocMem()
{
    for (std::map<SegmentNo, SegmentInfo>::iterator it = mSegmentInfo.begin(); it != mSegmentInfo.end(); it++)
    {
        SegmentNo segmentNo = it->first;
        SegmentInfo &segmentInfo = it->second;
        Device* device = Devices::getInstance()->at(segmentNo);
        uint32_t memSize = calculateMemSize(segmentInfo.mNumModules, 1 << segmentInfo.mModeNo, mPatternLength[segmentNo]);
        uint32_t memId = device->allocPatMem(memSize, DSPG_PATTERN_LOAD_MODULO);
        uint32_t memAddr = device->getPatMemOffset(memId);
        if (memId == 0)
        {
            UTL_ReportError(UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY, (string("LoadDspSend(): Unable to load the Dsp Send waveform for digital type GX. Pattern allocation failed due to \'") + device->getPatMemErrorString() + "\'.").c_str(), NO_SITES,
                            StringS(mName.c_str()),
                            __FILE__, __LINE__);
        }
        segmentInfo.mMemId = memId;
        segmentInfo.mMemOffset = memAddr;
        segmentInfo.mMemSize = memSize;
    }
}

////////////////////////////////////////////////////////////////////////////////
void RegGroupInfo::allocMem()
{
    for (std::map<SegmentNo, SegmentInfo>::iterator it = mSegmentInfo.begin(); it != mSegmentInfo.end(); it++)
    {
        SegmentNo segmentNo = it->first;
        SegmentInfo &segmentInfo = it->second;
        Device* device = Devices::getInstance()->at(segmentNo);

        uint32_t memSize = mPatternLength[segmentNo];
        uint32_t memId = 0xAAAAAAAA;
        uint32_t memAddr = 0;
        if (options.isSet(ENABLE_MEMMGR))
        {
            memAddr = device->mRspMem.alloc(mPatternLength[segmentNo]);
        }
        if (memAddr == (uint32_t) -1)
        {
            memAddr = 0;
            memId = 0;
        }
        if (memId == 0)
        {
            UTL_ReportError(UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY, "There is no enough  memory to load send", NO_SITES, StringS(mName.c_str()), __FILE__, __LINE__);
        }
        segmentInfo.mMemId = memId;
        segmentInfo.mMemOffset = memAddr;
        segmentInfo.mMemSize = memSize;
    }
}

////////////////////////////////////////////////////////////////////////////////
void RegGroupInfo::freeMem()
{
    for (std::map<SegmentNo, SegmentInfo>::iterator it = mSegmentInfo.begin(); it != mSegmentInfo.end(); it++)
    {
        SegmentNo segmentNo = it->first;
        SegmentInfo &segmentInfo = it->second;
        Device* device = Devices::getInstance()->at(segmentNo);
        if (options.isSet(ENABLE_MEMMGR))
        {
            device->mRspMem.free(segmentInfo.mMemOffset);
        }
        segmentInfo.mMemId = 0;
        segmentInfo.mMemOffset = 0;
        segmentInfo.mMemSize = 0;
    }
}

////////////////////////////////////////////////////////////////////////////////
void RegGroupInfo::start()
{

    Devices* devices = Devices::getInstance();
    uint32_t numPins = 64;

    for (std::map<SegmentNo, SegmentInfo>::iterator it = mSegmentInfo.begin(); it != mSegmentInfo.end(); it++)
    {
        SegmentNo segmentNo = it->first;
        MuxConfig muxConfig;

        for (PinNo pinNo = 0; pinNo < numPins; pinNo++)
        {
            muxConfig[pinNo].mModuleNo = pinNo / 8;
            muxConfig[pinNo].mChannelNo = pinNo % 8;
        }

        devices->at(segmentNo)->loadRspgMux(muxConfig);
        devices->at(segmentNo)->armRspg(mSegmentInfo[segmentNo].mMemOffset, mPatternLength[segmentNo]);
    }
}

////////////////////////////////////////////////////////////////////////////////
void DspGroupInfo::freeMem()
{
    for (std::map<SegmentNo, SegmentInfo>::iterator it = mSegmentInfo.begin(); it != mSegmentInfo.end(); it++)
    {
        SegmentNo segmentNo = it->first;
        SegmentInfo& entry = it->second;

        if (entry.mMemId)
        {
            if (mReferenceType == UTL_PAT_REF_DSPSend)
            {
                Devices::getInstance()->at(segmentNo)->freePatMem(entry.mMemId);
            }

            entry.mMemId = 0;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
DspGroupInfo::DspGroupInfo()
{
}

////////////////////////////////////////////////////////////////////////////////
DspGroupInfo::~DspGroupInfo()
{
    freeMem();
}

////////////////////////////////////////////////////////////////////////////////
void DspGroupInfo::loadSend(const UTL::UnsignedM1D& data, SendInfo& sendInfo, const UnsignedM& offset, const UnsignedM& wordCount)
{
    // Group considered to be changed only if a new waveform was added to group
    if (flags.isSet(GROUP_CHANGED))
    {
        freeMem();
        mSegmentInfo.clear();

        // Iterate thru all waveforms in group to calculate:
        // 1. total number of channels (maxBits in context) will be used per site
        // 2. number of sites per each hardware segment  "segmentInfo.mSiteSet.insert(siteNo)"
        // 3. number of channels per segment "segmentInfo.mNumPins++"

        uint32_t maxBits = 0;

        for (Sends::iterator it = mSends.begin(); it != mSends.end(); it++)
        {
            SendInfo* sendInfo = it->second;
            if (mDataLayoutType == LAYOUT_PARALLEL) maxBits += sendInfo->mNumBits;
            else maxBits += 1;

            PinMap& pinMap = sendInfo->mPinMap;

            for (PinMap::const_iterator it = pinMap.begin(); it != pinMap.end(); it++)
            {
                const PinInfo& pinInfo = *it;

                SiteNo siteNo = pinInfo.mSiteNo;
                SegmentNo segmentNo = pinInfo.mSegmentNo;
                SegmentInfo& segmentInfo = mSegmentInfo[segmentNo];

                segmentInfo.mPinSets[siteNo].push_back(pinInfo.mPinNo);
                segmentInfo.mSiteSet.insert(siteNo);
                segmentInfo.mNumPins++;
            }
        }

        // Iterate per each segment to calculate:
        // 1. maximal number of sites used "maxSites"
        // 2. maximal number of channels used "maxPins"
        uint32_t maxSites = 0;
        uint32_t maxPins = 0;

        for (std::map<SegmentNo, SegmentInfo>::iterator it = mSegmentInfo.begin(); it != mSegmentInfo.end(); it++)
        {
            SegmentNo segmentNo = it->first;
            SegmentInfo& segmentInfo = it->second;
            segmentInfo.mSegmentNo = segmentNo;

            maxSites = max(maxSites, (uint32_t) segmentInfo.mSiteSet.size());
            maxPins = max(maxPins, segmentInfo.mNumPins);
        }

        // Calculate number of DSPG needed to play under MSPG control
        uint32_t numModules = CEILM(maxBits,8) / 8 * maxSites;

        if (forceDriectMapping()) flags.set(FORCE_DIRECT_MAPPING);
        else flags.reset(FORCE_DIRECT_MAPPING);

        // Per Segment
        for (std::map<SegmentNo, SegmentInfo>::iterator it = mSegmentInfo.begin(); it != mSegmentInfo.end(); it++)
        {
            SegmentNo segmentNo = it->first;
            SegmentInfo& segmentInfo = it->second;

            if (flags.isSet(FORCE_DIRECT_MAPPING))
            {
                segmentInfo.mNumModules = 8;
                segmentInfo.mModeNo = 3;
            }
            else
            {
                segmentInfo.mNumModules = Device::getNumModules(segmentInfo.mNumPins);
                segmentInfo.mModeNo = Device::getModeNo(segmentInfo.mNumPins);
            }
        }

        // Per Segment
        for (std::map<SegmentNo, SegmentInfo>::iterator it = mSegmentInfo.begin(); it != mSegmentInfo.end(); it++)
        {
            SegmentNo segmentNo = it->first;
            SegmentInfo& segmentInfo = it->second;
            uint32_t numChannels = 1 << segmentInfo.mModeNo;
            uint32_t moduleNo = 0;
            uint32_t moduleChannelNo = 0;
            uint32_t channelNo = 0;

            map<SiteNo, vector<PinNo> >& pinSets = segmentInfo.mPinSets;
            for (map<SiteNo, vector<PinNo> >::iterator it = pinSets.begin(); it != pinSets.end(); it++)
            {
                SiteNo siteNo = it->first;
                vector<PinNo>& pinSet = it->second;

                for (vector<PinNo>::iterator it = pinSet.begin(); it != pinSet.end(); it++)
                {
                    ChannelInfo channelInfo;
                    channelInfo.mPinNo = *it;

                    channelInfo.mChannelNo = channelNo;
                    channelInfo.mModuleChannelNo = (8 / numChannels) * (channelNo % numChannels);
                    channelInfo.mModuleNo = channelNo / numChannels;

                    if (flags.isSet(FORCE_DIRECT_MAPPING))
                    {
                        channelInfo.mModuleNo = channelInfo.mPinNo / 8;
                        channelInfo.mModuleChannelNo = channelInfo.mPinNo % 8;
                        channelInfo.mChannelNo = channelInfo.mPinNo;
                    }

                    segmentInfo.mPinToChannel.push_back(channelInfo);

                    channelNo++;
                }
            }
        }

        allocMem();

        flags.reset(GROUP_CHANGED);
    }



    ////////////////////////////////////////////////////////////////////////////
    LoadWaveformHive hive;

    hive.init(this, sendInfo, data, offset, wordCount);
    hive.doJob();
}

////////////////////////////////////////////////////////////////////////////////
RegGroupInfo::RegGroupInfo()
{
}

////////////////////////////////////////////////////////////////////////////////
RegGroupInfo::~RegGroupInfo()
{
    freeMem();
}

////////////////////////////////////////////////////////////////////////////////
void RegGroupInfo::loadSend(const UTL::UnsignedM1D& data, SendInfo& sendInfo, const UnsignedM& offset, const UnsignedM& wordCount)
{
    if (flags.isSet(GROUP_CHANGED))
    {
        freeMem();

        mSegmentInfo.clear();

        // Per Waveform
        for (Sends::iterator it = mSends.begin(); it != mSends.end(); it++)
        {
            SendInfo* sendInfo = it->second;
            SegmentSet& mSegmentSet = sendInfo->mPinMap.mSegmentSet;
            for (SegmentSet::const_iterator it = mSegmentSet.begin(); it != mSegmentSet.end(); it++)
            {
                SegmentNo segmentNo = *it;
                SegmentInfo& segmentInfo = mSegmentInfo[segmentNo];
                segmentInfo.mSegmentNo = segmentNo;
            }
        }

        allocMem();

        flags.reset(GROUP_CHANGED);
    }


    ////////////////////////////////////////////////////////////////////////////
    LoadWaveformHive hive;
    hive.init(this, sendInfo, data, offset, wordCount);
    hive.doJob();
}

////////////////////////////////////////////////////////////////////////////////
void Groups::erase(iterator it)
{
    GroupInfo* groupInfo = it->second;
    if (groupInfo) delete groupInfo;
    std::map<std::string, GroupInfo*>::erase(it);
}

////////////////////////////////////////////////////////////////////////////////
void Groups::erase(std::string name)
{
    iterator it = find(name);
    if (it != end())
    {
        erase(it);
    }
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
Setup::Setup()
{
    mDomainNo = 0;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
SendMgr::SendMgr()
{
    options.clear();

    options.set(ENABLE_MEMMGR);        // setenv GX_DSPSEND "8 0" to disable
    options.set(USE_MULTI_THREADING);  // setenv GX_DSPSEND "1 0" to disable
    options.set(USE_DUMP);

    mLastBurstId = 0;

    char* str = getenv("GX_DSPSEND");

    if (str)
    {
        options.reset(strtol(str, &str, 16));
    }

    if (str)
    {
        options.set(strtol(str, &str, 16));
    }

    for (SegmentSet::iterator it = mSegmentSet.begin(); it != mSegmentSet.end(); it++)
    {
        SegmentNo segmentNo = *it;
        Devices::getInstance()->add(segmentNo);
    }
}

////////////////////////////////////////////////////////////////////////////////
SendMgr::~SendMgr()
{
    removeAllSends();
}

////////////////////////////////////////////////////////////////////////////////
void SendMgr::addParallelSend(const UTL::PinML& pinML, const UTL::StringS& sendName, const UTL::StringS &refName, UTL_ReferenceType utlDspRefType, const UTL::StringS &groupName, uint32_t numWords)
{
    addSend(pinML, (string) sendName, (string) refName, (string) groupName, LAYOUT_PARALLEL, utlDspRefType, numWords, pinML.GetNumPins());
}

////////////////////////////////////////////////////////////////////////////////
void SendMgr::addSerialSend(const UTL::PinML& pinML, const UTL::StringS& sendName, const UTL::StringS &refName, UTL_ReferenceType utlDspRefType, const UTL::StringS &groupName, uint32_t numWords, uint32_t numBits,
                            WordOrientationS wordOrientation)
{
    if (wordOrientation == WORD_MSB_FIRST) addSend(pinML, (string) sendName, (string) refName, (string) groupName, LAYOUT_MSBFIRST, utlDspRefType, numWords, numBits);
    else addSend(pinML, (string) sendName, (string) refName, (string) groupName, LAYOUT_LSBFIRST, utlDspRefType, numWords, numBits);
}

////////////////////////////////////////////////////////////////////////////////
void SendMgr::addSend(const UTL::PinML& pinML, std::string sendName, std::string sendRef, std::string groupName, DataLayout dataLayoutType, ReferenceType reerencefType, uint32_t numWords, uint32_t numBits)
{
    removeSend(sendName);

    if (groupName.empty())
    {
        groupName = string("#") + (string) sendName;
    }

    GroupInfo* groupInfo = mGroups[groupName];

    if (groupInfo == 0)
    {
        if (reerencefType == UTL_PAT_REF_DSPSend)
        {
            groupInfo = new DspGroupInfo();
        }
        else
        {
            groupInfo = new RegGroupInfo();
        }
        mGroups[groupName] = groupInfo;
    }

    if (groupInfo->mSends.empty())
    {
        groupInfo->mName = groupName;
        groupInfo->mDataLayoutType = dataLayoutType;
        groupInfo->mReferenceType = reerencefType;
    }

    SendInfo* sendInfo = groupInfo->addSend(pinML, (string) sendName, dataLayoutType, reerencefType, numWords, numBits);

    if (sendInfo)
    {
        mSends[sendName] = sendInfo;
    }

    if (groupInfo->mSends.empty())
    {
        removeGroup(groupName);
    }
}

////////////////////////////////////////////////////////////////////////////////
void SendMgr::removeAllSends()
{
    std::vector<string> names;

    for (Sends::iterator it = mSends.begin(); it != mSends.end(); it++)
    {
        names.push_back(it->first);
    }

    for (std::vector<string>::iterator it = names.begin(); it != names.end(); it++)
    {
        removeSend(*it);
    }
}

////////////////////////////////////////////////////////////////////////////////
bool SendMgr::removeSend(const UTL::StringS& sendName)
{
    return removeSend((string) sendName);
}

////////////////////////////////////////////////////////////////////////////////
void SendMgr::removeGroup(std::string name)
{
    vector<string> setupsIds;

    for (Setups::iterator it = mSetups.begin(); it != mSetups.end(); it++)
    {
        string setupId = it->first;
        Setup& setup = it->second;
        GroupOrderTable groupOrderTable = setup.mGroupOrderTable;
        for (GroupOrderTable::iterator it = groupOrderTable.begin(); it != groupOrderTable.end(); it++)
        {
            if (name == *it)
            {
                setupsIds.push_back(setupId);
            }
        }
    }
    for (vector<string>::iterator it = setupsIds.begin(); it != setupsIds.end(); it++)
    {
        mSetups.erase(*it);
    }
    mGroups.erase(name);
}

////////////////////////////////////////////////////////////////////////////////
bool SendMgr::removeSend(std::string sendName)
{
    uint32_t errNo = 0;

    Sends::iterator it = mSends.find(sendName);

    if (it != mSends.end())
    {
        GroupInfo* groupInfo = it->second->mGroup;
        if (groupInfo)
        {
            Sends::iterator it = groupInfo->mSends.find(sendName);

            if (it != groupInfo->mSends.end())
            {
                delete it->second;
                groupInfo->mSends.erase(it);
            }

            if (groupInfo->mSends.empty())
            {
                removeGroup(groupInfo->mName);
            }
        }
        mSends.erase(it);
    }
    else
    {
        errNo = -1;
    }

    return !errNo;
}

////////////////////////////////////////////////////////////////////////////////
bool SendMgr::checkLoadDataForSharedPins(const UnsignedM1D &data, SendInfo& send)
{
    bool hasSharedPins(false);
    std::map<int, LTXC::Cosmos::BitMask> mapRsrcToSites; // map<ResourceId, sites> > sites that share same resource
    std::map<int, LTXC::Cosmos::BitMask>::iterator iterMap; 

    int numPins = send.mPinML.GetNumPins();
    const utl_IPinML ipins = UTL_GetInternalPinML(send.mPinML);

    SiteIter siteItr = LoadedSites.Begin();
    for (; !siteItr.End(); ++siteItr) {
        for (int pinIdx = 0; pinIdx < numPins; pinIdx++) {
            utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
            int rscId = pinRec.GetResource(); 
            iterMap = mapRsrcToSites.find(rscId);
            if (iterMap != mapRsrcToSites.end()) {
                (iterMap->second) += siteItr.GetValue();
                hasSharedPins = true;
            }
            else {
                LTXC::Cosmos::BitMask siteMask;
                siteMask += siteItr.GetValue();
                mapRsrcToSites.insert(std::pair<int, LTXC::Cosmos::BitMask>(rscId, siteMask));
            }
        }
    }

    if (! hasSharedPins) {
        return true;
    }
  
    if ( (send.mGroup->mDataLayoutType == LAYOUT_MSBFIRST) || (send.mGroup->mDataLayoutType == LAYOUT_LSBFIRST) ) { 

        // Generic layer guarantees there is only one pin in SERIAL send
        if (numPins > 1) {
            UTL_ReportError(UTL_ERR_INTERNAL, "SendMgr::checkLoadDataForSharedPins() - More than one pin in Serial Send", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        LTXC::Cosmos::BitMask checkedSites;
        SiteIter siteItr = LoadedSites.Begin();
        for (; !siteItr.End(); ++siteItr) {
            if (checkedSites[siteItr.GetValue()]) {
                continue;
            }

            utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, 0);
            int rscId = pinRec.GetResource(); 
            iterMap = mapRsrcToSites.find(rscId);

            if (iterMap != mapRsrcToSites.end() && iterMap->second.isMulti()) {
                LTXC::Cosmos::BitMask::iterator bitMaskIter = iterMap->second.begin(); 
                unsigned int firstSite = ( *bitMaskIter );
                UnsignedS1D firstSiteData = data[ (UTL::SITE) firstSite ];
                ++bitMaskIter;
                for (; bitMaskIter != iterMap->second.end(); ++bitMaskIter)
                {
                    UnsignedS1D siteData = data[(UTL::SITE) *bitMaskIter];
                    if ( (siteData.Equal(firstSiteData)).AnyEqual(false) ) {
                        stringstream ss;
                        ss << "The pin \"" << (send.mPinML) << "\" shares the same resource for Site " << firstSite << " and Site " 
                           << (*bitMaskIter) << ", however, the supplied data for waveform \"" << send.mName 
                           << "\" is not the same for these sites.";
                        UTL_ReportExtValidationWarning(ss.str().c_str());
                        return false;
                    }
                    checkedSites += (*bitMaskIter);                                       
                }
            }
            checkedSites += (siteItr.GetValue());
        } // siteItr
    }
    else if (send.mGroup->mDataLayoutType == LAYOUT_PARALLEL) {
        int Mask[MAX_PINS_PER_WORD];
        int DataOffset[MAX_PINS_PER_WORD];

        // data for 35 bit send is expected to be packed in this format by user regardless of the orientation (MSB/LSB)
        //          data[0] = Bit31-Bit0            
        //          data[1] = Bit34-Bit32  

        // The Mask array defines the mask value for each bit in a data word to retrieve that bit.  
        // DataOffset array defines the offset into data for that bit
        int numDataPass = (send.mNumBits + DSP_WORD_SIZE - 1) / DSP_WORD_SIZE;
        for (int pass = 1; pass <= numDataPass; ++pass) 
        {
            int start = DSP_WORD_SIZE * (pass - 1);
            int end = (start + DSP_WORD_SIZE) > send.mNumBits ? (send.mNumBits - 1) : (start + DSP_WORD_SIZE - 1);  
            for (int bit = start; bit <= end; ++bit) 
            {            
                DataOffset[bit] = pass - 1;
                Mask[bit] = (1 << (bit % DSP_WORD_SIZE));    
            }
        }

        if (numDataPass > 1) {
            int bit=0;
            for (int pinIdx = numPins-1; pinIdx>=0; --pinIdx, ++bit) {

                LTXC::Cosmos::BitMask checkedSites;

                SiteIter siteItr = LoadedSites.Begin();
                for (; !siteItr.End(); ++siteItr) {
                    if (checkedSites[siteItr.GetValue()]) {
                        continue;
                    }

                    utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
                    int rscId = pinRec.GetResource(); 
                    iterMap = mapRsrcToSites.find(rscId);

                    if (iterMap != mapRsrcToSites.end() && iterMap->second.isMulti()) {
                        LTXC::Cosmos::BitMask::iterator bitMaskIter = iterMap->second.begin(); 
                        unsigned int firstSite = ( *bitMaskIter );
                        ++bitMaskIter;
                        for (; bitMaskIter != iterMap->second.end(); ++bitMaskIter)
                        {
                            for (int wordCount = 0; wordCount < send.mNumWords; ++wordCount)
                            {
                                unsigned int firstSiteData = data[(UTL::SITE) firstSite][(wordCount * numDataPass) + DataOffset[bit]] & Mask[bit];
                                unsigned int siteData = data[(UTL::SITE) *bitMaskIter][(wordCount * numDataPass) + DataOffset[bit]] & Mask[bit];

                                if ( firstSiteData != siteData ) {
                                    stringstream ss;
                                    ss << "The pin \"" << (send.mPinML) << "\" shares the same resource for Site " << firstSite << " and Site " 
                                       << (*bitMaskIter) << ", however, the supplied data for waveform \"" << send.mName 
                                       << "\" is not the same for these sites.";
                                    UTL_ReportExtValidationWarning(ss.str().c_str());
                                    return false;
                                }
                            }
                            checkedSites += (*bitMaskIter);                                       
                        }
                    }
                    checkedSites += (siteItr.GetValue());
                } // siteItr
            } // pinIdx
        } // numDataPass 
        else {
            int bit=0;
            for (int pinIdx = numPins-1; pinIdx>=0; --pinIdx, ++bit) {

                std::map<int, LTXC::Cosmos::BitMask>::iterator iterMap; 
                LTXC::Cosmos::BitMask checkedSites;

                SiteIter siteItr = LoadedSites.Begin();
                for (; !siteItr.End(); ++siteItr) {
                    if (checkedSites[siteItr.GetValue()]) {
                        continue;
                    }

                    utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
                    int rscId = pinRec.GetResource(); 
                    iterMap = mapRsrcToSites.find(rscId);

                    if (iterMap != mapRsrcToSites.end() && iterMap->second.isMulti()) {
                        LTXC::Cosmos::BitMask::iterator bitMaskIter = iterMap->second.begin(); 
                        unsigned int firstSite = ( *bitMaskIter );
                        UnsignedS1D firstSiteData = data[ (UTL::SITE) firstSite ];

                        ++bitMaskIter;
                        for (; bitMaskIter != iterMap->second.end(); ++bitMaskIter)
                        {
                            UnsignedS1D siteData = data[(UTL::SITE) *bitMaskIter];
                            siteData &= Mask[bit];  // Apply mask for the bit

                            if ( (siteData.Equal(firstSiteData)).AnyEqual(false) ) {
                                if ( firstSiteData != siteData ) {
                                    stringstream ss;
                                    ss << "The pin \"" << (send.mPinML) << "\" shares the same resource for Site " << firstSite << " and Site " 
                                       << (*bitMaskIter) << ", however, the supplied data for waveform \"" << send.mName 
                                       << "\" is not the same for these sites.";
                                    UTL_ReportExtValidationWarning(ss.str().c_str());
                                    return false;
                                }
                            }
                            checkedSites += (*bitMaskIter);                                       
                        }
                    }
                    checkedSites += (siteItr.GetValue());
                } // siteItr
            } // pinIdx
        } // numDataPass
    } // type
    return true;
}


////////////////////////////////////////////////////////////////////////////////
bool SendMgr::loadSend(const StringS& sendName, const UnsignedM1D &data)
{
    Sends::iterator it = mSends.find((string) sendName);

    if (it != mSends.end())
    {
        SendInfo& send = *it->second;

        int const arraySize = data.GetSize(1);
        uint32_t definedSize = send.mNumWords * ((send.mNumBits + 31) / 32);

        if (arraySize > definedSize)
        {
            stringstream s;

            s << "Failed to load DSP Send \"" << send.mName << "\" defined in Namespace \"" << mName << "\" for pins " << send.mPinML << "." << endl;
            s << "The load data array size must be smaller or equal to the WordCount used to define the DSP Send waveform." << endl;
            s << "The supplied array size is " << arraySize << ", whereas the DSP Send waveform WordCount is " << definedSize << "." << endl;

            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }

        if ( UTL_DRIVER_MANAGER::IsExtendedValidation() && (! checkLoadDataForSharedPins(data, send) ) ) {
            return false;
        }

        GroupInfo* groupInfo = send.mGroup;
        uint32_t numWords = min((uint32_t) send.mNumWords, (uint32_t) arraySize);
        groupInfo->loadSend(data, send, 0, numWords);
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
bool SendMgr::loadSend(const StringS& sendName, const UnsignedM1D &data, const UnsignedM& offset, const UnsignedM& wordCount)
{
    Sends::iterator it = mSends.find((string) sendName);
    if (it != mSends.end())
    {
        SendInfo& send = *it->second;
#if 1
        int const arraySize = data.GetSize(1);
        uint32_t definedSize = send.mNumWords * ((send.mNumBits + 31) / 32);

        for (SiteIter siteIt = LoadedSites.Begin(); !siteIt.End(); ++siteIt)
        {
            SITE siteNo = siteIt.GetValue();

            if (offset[siteNo] + wordCount[siteNo] > definedSize)
            {
                stringstream s;
                s << "Failed to load DSP Send \"" << send.mName << "\" defined in Namespace \"" << mName << "\" for pins " << send.mPinML << "." << endl;
                s << "The sum of Offset and WordCount must be within the DSP Send waveform size." << endl;
                s << "For site SITE_" << siteNo << " the supplied offset is " << offset[siteNo] << ", WordCount is " << wordCount[siteNo] << ". The DSP Send waveform is defined with WordCount of " << definedSize << "." << endl;

                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return false;
            }

            if (arraySize < wordCount[siteNo] * ((send.mNumBits + 31) / 32))
            {
                stringstream s;
                s << "Failed to load DSP Send \"" << send.mName << "\" defined in Namespace \"" << mName << "\" for pins " << send.mPinML << "." << endl;
                s << "The supplied array size (" << arraySize << ") is less than specified WordCount (" << wordCount[siteNo] << ")  for site SITE_" << siteNo << endl;
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return false;
            }
        }
#endif

        if ( UTL_DRIVER_MANAGER::IsExtendedValidation() && (! checkLoadDataForSharedPins(data, send) ) ) {
            return false;
        }

        GroupInfo* groupInfo = send.mGroup;
        groupInfo->loadSend(data, send, offset, wordCount);
    }

    return true;
}

////////////////////////////////////////////////////////////////////////////////
void SendMgr::startSend(const std::vector<UTL::StringS>& startNames, const std::vector<uint32_t>& startIndexes)
{
    uint32_t numEntries = startNames.size();
    GroupOrderTable groupOrderTable;
    string name = "";
    DomainNo domainNo = 0;

    for (uint32_t entryNo = 0; entryNo < numEntries; entryNo++)
    {
        Sends::iterator it = mSends.find((string) startNames[entryNo]);

        if (it->second->mGroup->mReferenceType == UTL_PAT_REF_RegSend)
        {
            it->second->mGroup->start();
        }
        else
        {
            while (groupOrderTable.size() <= startIndexes[entryNo])
            {
                groupOrderTable.push_back("");
            }

            domainNo = mSegmentToDomain[*it->second->mPinMap.mSegmentSet.begin()];
            groupOrderTable[startIndexes[entryNo]] = it->second->mGroup->mName;
            name += it->second->mGroup->mName;

            if (entryNo < numEntries - 1)
            {
                name += " + ";
            }
        }
    }

    if (name.length())
    {
        Setups::iterator it = mSetups.find(name);

        if (it == mSetups.end())
        {
            Setup& setup = mSetups[name];

            setup.mDomainNo = domainNo;
            setup.mName = name;
            setup.mGroupOrderTable = groupOrderTable;
            computeDspgSegmentOrderTable(setup);
            computeDspgMuxMap(setup);

            for (SegmentSet::iterator it = mDomainToSegments[setup.mDomainNo].begin(); it != mDomainToSegments[setup.mDomainNo].end(); it++)
            {
                SegmentNo segmentNo = *it;
                Device* device = Devices::getInstance()->at(segmentNo);
                device->loadDspgSegmentOrderTable(setup.mSegmentOrderTables[segmentNo]);
            }
        }
        mArmedSetups[domainNo] = name;
    }
}

bool SendMgr::initHardwareBegin(uint32_t burstId, int scanConfigId)
{
    bool isAnyArmed = mArmedSetups.size() != 0;
    Devices *devices = Devices::getInstance();

    if (scanConfigId >= 0)
    {
        for (SegmentSet::iterator it = mSegmentSet.begin(); it != mSegmentSet.end(); it++)
        {
            SegmentNo segmentNo = *it;
            devices->at(segmentNo)->mDspgMuxCache.clear();
        }
    }

    if (scanConfigId < 0)
    {
        mLastBurstId = burstId;
        if (isAnyArmed)
        {
            for (std::map<DomainNo, std::string>::iterator it = mArmedSetups.begin(); it != mArmedSetups.end(); it++)
            {
                DomainNo domainNo = it->first;
                std::string& name = it->second;
                Setup& setup = mSetups[name];
                setup.mBurstSet.insert(burstId);
            }
        }
    }

    return (scanConfigId < 0) && isAnyArmed;
}

void SendMgr::initHardwareSegment(SegmentNo segmentNo, int scanConfigId)
{
    if (scanConfigId < 0)
    {
        std::map<SegmentNo, DomainNo>::iterator it = mSegmentToDomain.find(segmentNo);
        if (it != mSegmentToDomain.end())
        {
            DomainNo domainNo = it->second;
            Device *device = Devices::getInstance()->at(segmentNo);
            std::map<DomainNo, std::string>::iterator it = mArmedSetups.find(domainNo);
            if (it != mArmedSetups.end())
            {
                std::string& name = it->second;
                Setup& setup = mSetups[name];

                // Due to multi-threading call of this method, its possible to get called for a segment, which does not contain any current DSP setup
                // Under such condition we do NOT want to add new entries in mSegmentOrderTables and mMuxesConfig under multi-thread call
                if (setup.mSegmentOrderTables.find(segmentNo) != setup.mSegmentOrderTables.end())
                {
                    device->armDspg(setup.mSegmentOrderTables[segmentNo]);
                }
                if (setup.mMuxesConfig.find(segmentNo) != setup.mMuxesConfig.end())
                {
                    device->loadDspgMux(setup.mMuxesConfig[segmentNo]);
                }
            }
            else
            {
                device->disarmDspg();
            }
        }
    }
}

bool SendMgr::initHardwareEnd(int scanConfigId)
{
    bool isAnyArmed = mArmedSetups.size() != 0;
    if (scanConfigId < 0)
    {
        mLastSetups = mArmedSetups;
        mArmedSetups.clear();
    }
    return (scanConfigId < 0) && isAnyArmed;
}

////////////////////////////////////////////////////////////////////////////////
void SendMgr::computeDspgSegmentOrderTable(Setup& setup)
{
    uint32_t numEntries = setup.mGroupOrderTable.size();

    for (uint32_t entryNo = 0; entryNo < numEntries; entryNo++)
    {
        std::string& groupName = setup.mGroupOrderTable[entryNo];

        Groups::iterator it = mGroups.find(groupName);

        if (it != mGroups.end())
        {
            GroupInfo* groupInfo = it->second;

            for (std::map<SegmentNo, SegmentInfo>::iterator it = groupInfo->mSegmentInfo.begin(); it != groupInfo->mSegmentInfo.end(); it++)
            {
                SegmentNo segmentNo = it->first;
                SegmentInfo& segmentInfo = it->second;

                SegmentOrderTable& segmentOrderTable = setup.mSegmentOrderTables[segmentNo];

                segmentOrderTable.mSegmentNo = segmentNo;
                SegmentOrderTableEntry segmentOrderTableEntry;

                while (segmentOrderTable.size() < entryNo)
                {
                    segmentOrderTable.push_back(segmentOrderTableEntry);
                }

                segmentOrderTableEntry.mGroupName = groupInfo->mName;
                segmentOrderTableEntry.mMemOffset = segmentInfo.mMemOffset;
                segmentOrderTableEntry.mNumPins = segmentInfo.mNumPins;
                segmentOrderTableEntry.mNumModules = segmentInfo.mNumModules;
                segmentOrderTableEntry.mModeNo = segmentInfo.mModeNo;
                segmentOrderTableEntry.mPatternLength = groupInfo->mPatternLength[segmentNo];

                segmentOrderTable.push_back(segmentOrderTableEntry);
            }
        }
    }

    for (std::map<SegmentNo, SegmentOrderTable>::iterator it = setup.mSegmentOrderTables.begin(); it != setup.mSegmentOrderTables.end(); it++)
    {
        SegmentNo segmentNo = it->first;
        SegmentOrderTable& segmentOrderTable = it->second;
        Device* device = Devices::getInstance()->at(segmentNo);

        if (segmentOrderTable.mMemId == 0)
        {

            uint32_t numEntries = segmentOrderTable.size();
            if (numEntries)
            {
                uint32_t memSize = numEntries * 4;    //4 words per entry
                uint32_t memId = device->allocPatMem(memSize, DSPG_SOT_LOAD_MODULO);
                uint32_t memAddr = device->getPatMemOffset(memId);

                if (memId == 0)
                {
                    UTL_ReportError(UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY, (string("StartSend(): Unable to start Dsp Send waveforms for digital type GX. Failed to allocate Dsp Send sequencer due to \'") + device->getPatMemErrorString() + "\'.").c_str(),
                                    NO_SITES,
                                    StringS(mName.c_str()), __FILE__, __LINE__);
                }

                segmentOrderTable.mMemId = memId;
                segmentOrderTable.mMemOffset = memAddr;
                segmentOrderTable.mMemSize = memSize;
            }
        }

    }
}

////////////////////////////////////////////////////////////////////////////////
void SendMgr::computeDspgMuxMap(Setup& setup)
{
    Devices* devices = Devices::getInstance();

    GroupOrderTable& groupOrderTable = setup.mGroupOrderTable;
    int maxErrorMessages = 1;

    for (GroupOrderTable::iterator groupIt = groupOrderTable.begin(); groupIt != groupOrderTable.end(); ++groupIt)
    {
        std::string& groupName = *groupIt;

        Groups::iterator it = mGroups.find(groupName);

        if (it != mGroups.end())
        {
            GroupInfo* groupInfo = it->second;
            for (std::map<SegmentNo, SegmentInfo>::iterator it = groupInfo->mSegmentInfo.begin(); it != groupInfo->mSegmentInfo.end(); it++)
            {
                SegmentNo segmentNo = it->first;
                SegmentInfo& segmentInfo = it->second;
                setup.mMuxesConfig[segmentNo].mSegmentNo = segmentNo;

                for (ChannelsMap::const_iterator it = segmentInfo.mPinToChannel.begin(); it != segmentInfo.mPinToChannel.end(); it++)
                {
                    PinNo pinNo = (*it).mPinNo;
                    ChannelNo channelNo = (*it).mChannelNo;
                    bool isNewEntry = setup.mMuxesConfig[segmentNo].find(pinNo) == setup.mMuxesConfig[segmentNo].end();
                    MuxMapEntry& muxMapEntry = setup.mMuxesConfig[segmentNo][pinNo];

                    if (!isNewEntry)
                    {
                        if (muxMapEntry.mModuleNo != (*it).mModuleNo || muxMapEntry.mChannelNo != (*it).mModuleChannelNo)
                        {
                            if (maxErrorMessages-- > 0)
                            {
                                // Give an error message
                                GroupInfo* conflictingGroupInfo1 = muxMapEntry.mGroupInfo;
                                GroupInfo* conflictingGroupInfo2 = groupInfo;

                                stringstream error;
                                stringstream sendNamesInGroup1;
                                stringstream sendNamesInGroup2;

                                uint32_t sendNo = 1;
                                for (Sends::iterator it1 = conflictingGroupInfo1->mSends.begin(); it1 != conflictingGroupInfo1->mSends.end(); ++it1)
                                {
                                    sendNamesInGroup1 << "\"";
                                    sendNamesInGroup1 << it1->first;
                                    sendNamesInGroup1 << "\"";
                                    sendNamesInGroup1 << " : " << it1->second->mPinML;
                                    if (sendNo++ < conflictingGroupInfo1->mSends.size())
                                        sendNamesInGroup1 << ", ";
                                }

                                sendNo = 1;
                                for (Sends::iterator it2 = conflictingGroupInfo2->mSends.begin(); it2 != conflictingGroupInfo2->mSends.end(); ++it2)
                                {
                                    sendNamesInGroup2 << "\"";
                                    sendNamesInGroup2 << it2->first;
                                    sendNamesInGroup2 << "\"";
                                    sendNamesInGroup2 << " : " << it2->second->mPinML;
                                    if (sendNo++ < conflictingGroupInfo2->mSends.size())
                                        sendNamesInGroup2 << ", ";
                                }

                                error << "For GX instruments all sends referenced in DIGITAL.StartSend API must not overlap any pins or" << endl;
                                error << "share all pins, using ones in the same order in DIGITAL.DefineSend API." << endl;
                                error << "This rule is violated by" << endl;
                                error << sendNamesInGroup2.str() << " and" << endl;
                                error << sendNamesInGroup1.str() << endl;
                                //error << "There are more similar violations ..." << endl;

                                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, error.str().c_str());
                            }
                        }
                    }

                    muxMapEntry.mGroupInfo = groupInfo;
                    muxMapEntry.mModuleNo = (*it).mModuleNo;
                    muxMapEntry.mChannelNo = (*it).mModuleChannelNo;
                }
            }

        }
    }
}

////////////////////////////////////////////////////////////////////////////////
}///////////////////////////////////////////////////////////////////////////////
