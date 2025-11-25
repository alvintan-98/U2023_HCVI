/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "hcviDriver.h"
#include "hcviProperties.h"
#include "hcviCommonSupport.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "vi/support/hcvi/idriver/hcviChannelSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include "BaseObjSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

namespace {
  using ChannelConfigMap = std::map<int, int>;
  constexpr unsigned HCVI_WF_ARBITRARY_SAMPLES_MAX(4096); // 4k memory per channel
  constexpr unsigned HCVI_WF_SINE_TABLE_SIZE(1024); // sine lookup table size is 1k

  class WaveformMemoryManager {
    public:
    enum { Invalid = -1, InitNumBlocks = 128 };
    using BlockId = unsigned;
    struct Block {
      Block() : begin(0), size(0) {}
      Block(unsigned size) : begin(0), size(size) {}

      unsigned begin;
      unsigned size;
    };

    WaveformMemoryManager(unsigned totalSize) : freeBlockIds(), usedBlockIds(), releasedIds(), storage(InitNumBlocks, Block()), numUsedId(0) {
      BlockId id(acquireBlock());
      Block &block(storage[id]);
      block.begin = 0;
      block.size = totalSize;
      freeBlockIds += id;
    }

    bool checkAvailableMemory(unsigned size) const {
      for (auto freeId : freeBlockIds) {
        if (storage[freeId].size >= size)
          return true;
      }
      return false;
    }

    BlockId allocate(unsigned size) {
      for (auto freeId : freeBlockIds) {
        const unsigned freeBlockSize(storage[freeId].size);
        if (freeBlockSize > size) {
          BlockId usedId(acquireBlock());
          Block &freeBlock(storage[freeId]);
          Block &usedBlock(storage[usedId]);
          usedBlock.begin = freeBlock.begin;
          usedBlock.size = size;
          freeBlock.begin += size;
          freeBlock.size -= size;
          usedBlockIds += usedId;
          return usedId;
        }
        if (freeBlockSize == size) {
          BlockId usedId(freeId);
          usedBlockIds += usedId;
          freeBlockIds -= freeId;
          return usedId;
        }
      }
      return Invalid;
    }

    void release(BlockId id) {
      if (usedBlockIds[id]) {
        if (mergeWithNeighbors(id)) {
          releasedIds += id;
        }
        else {
          freeBlockIds += id;
        }
        usedBlockIds -= id;
      }
    }

    const Block &getBlock(const BlockId &id) {
      return storage[id];
    }

  private:
    Cosmos::BitMask freeBlockIds;
    Cosmos::BitMask usedBlockIds;
    Cosmos::BitMask releasedIds;
    std::vector<Block> storage;
    unsigned numUsedId;

    BlockId acquireBlock() {
      if (!releasedIds.empty()) { // reuse released ids first
        BlockId id(releasedIds.first());
        releasedIds -= id;
        return id;
      }

      if (numUsedId < storage.size()) { // increase the used id
        return numUsedId++;
      }

      storage.insert(storage.end(), InitNumBlocks, Block());
      return acquireBlock();
    }

    bool mergeWithNeighbors(BlockId id) {
      const Block &currentBlock(storage[id]);
      const unsigned lowerPosition(currentBlock.begin);
      const unsigned upperPosition(currentBlock.begin + currentBlock.size);
      for (auto freeId : freeBlockIds) {
        Block &freeBlock(storage[freeId]);
        if (freeBlock.begin + freeBlock.size == lowerPosition) { // merge with lower neighbor
          freeBlock.size += currentBlock.size;
          return true;
        }
        else if (freeBlock.begin == upperPosition) { // merge with upper neighbor
          freeBlock.begin = lowerPosition;
          freeBlock.size += currentBlock.size;
          return true;
        }
      }
      return false;
    }
  };

  class WaveformMemMgrTable : public N_BasicTableDerivative::AbsChnIdTable<WaveformMemoryManager> {
  public:
    WaveformMemMgrTable() : AbsChnIdTable(WaveformMemoryManager(HCVI_WF_ARBITRARY_SAMPLES_MAX)) {}
  } wfMemMgrTable;

  class WaveformManager {
  public:
    struct WaveformInfo {
      WaveformInfo() : wfObj(nullptr), isDangling(false) {}
      WaveformInfo(const UTL_DSP_WAVEFORM *wfObj, const Core::Resource &rsrc) :
        wfObj(wfObj),
        wfName(wfObj->GetName()),
        definedRsrc(rsrc),
        isDangling(false) {}

      bool checkDangling() const {
        if (!isDangling) {
          isDangling = ((void *)wfObj != (void *)UTL_WAVEFORM_MANAGER::GetVIInstance()->FindWaveform(wfName.c_str()));
        }
        return isDangling;
      }

      WaveformMemoryManager::BlockId findBlockId(const Core::ResourceItem &rItem) const {
        for (const auto &blockPair : activeBlockMap) {
          const WaveformMemoryManager::BlockId blockId(blockPair.first);
          const Core::SitelessHwResource &blockRsrc(blockPair.second);
          if (blockRsrc.contains(rItem))
            return blockId;
        }
        return WaveformMemoryManager::Invalid;
      }

      const UTL_DSP_WAVEFORM *wfObj;
      std::string wfName; //Cache the name. Avoid using wfObj->GetName() directly because the wfObj lifecycle is managed externally by Unison UTL_WAVEFORM_MANAGER
      Core::SitelessHwResource definedRsrc;
      std::unordered_map<int, Core::SitelessHwResource> activeBlockMap; // <blockId, rsrc>
      FloatM1D wfData;
      FloatM wfRangeM;              // track if there is any changes for arbitrary range between load and prepare
      ChannelConfigMap loadGangMap; // enabled if extended validation: gang multiplier when wf loaded
    private:
      mutable bool isDangling;
    };

    static WaveformManager& getInstance() {
      static WaveformManager instance;
      return instance;
    }

    void load(const Core::Resource &rsrc, const UTL_DSP_WAVEFORM *waveform) {
      WaveformInfo wfInfo = WaveformInfo(waveform, rsrc);
      
      //Stores the ganged resource when extended validation is enabled
      if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
        if (wfInfo.loadGangMap.size() > 0) {
          wfInfo.loadGangMap.clear();
        }
        Cosmos::BitMask usedChannel; //use bitmask directly instead of UsedChannelRecord because we need to have reference to channel value
        for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
          const Core::ResourceItem &rsrcItem(rItr->getFirstResourceItem());
          const int instance = rsrcItem2Instance[rsrcItem];
          const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_HCVI);
          if (!usedChannel[channelIndex]) {
            usedChannel += channelIndex;
            const int gangMultiplier = ChannelGangMgr::getReference().getGangMultiplier(rsrcItem);
            wfInfo.loadGangMap[channelIndex] = gangMultiplier;
          }
        }
      }

      loadedWfMap.insert_or_assign(waveform, wfInfo);
    }

    void writeToMemory(const UTL_DSP_WAVEFORM *waveform, const FloatM &rangeM, const FloatM1D &dataM1D) {
      WaveformInfo &wfInfo(loadedWfMap[waveform]);
      auto &activeBlockMap(wfInfo.activeBlockMap);
      if (!activeBlockMap.empty()) {
        for (auto &blockPair : activeBlockMap) {
          const WaveformMemoryManager::BlockId blockId(blockPair.first);
          Core::SitelessHwResource &blockRsrc(blockPair.second);
          for (Core::RsrcItemIter rItr(blockRsrc); !rItr.atEnd(); ++rItr) {
            wfMemMgrTable[rItr.getFirstResourceItem()].release(blockId);
          }
        }
        activeBlockMap.clear();
      }

      wfInfo.wfData = dataM1D;
      wfInfo.wfRangeM = rangeM;
      const bool isForceV(waveform->GetForceType() == VI_FORCE_V);
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register  &reg(hwc.getRegister());
      auto writeDataToAwg = [&](const Core::ResourceItem &rItem, const FloatS1D &dataS1D, const double range) {
        const unsigned dataSize(dataS1D.GetSize());
        WaveformMemoryManager &chMemMgr(wfMemMgrTable[rItem]);
        WaveformMemoryManager::BlockId blockId(chMemMgr.allocate(dataSize));
        const WaveformMemoryManager::Block &block(chMemMgr.getBlock(blockId));
        activeBlockMap[blockId] += rItem;

        reg.setResource(rItem);
        reg.write(AWG_RAMDAT_P, block.begin);
        const RangeInfo &rangeInfo(isForceV ? getHwRange(range, rangesFV) : getHwRange(range, rangesFI));
        const HCVICalData &calData(HCVICalData::reference(rItem.getInstrInfo(), Core::InstrCal::READONLY_CAL));
        const Core::InstrCal::DArray &coeff(isForceV ? calData.dac.fv : calData.dac.fi);
        const Cosmos::ConstArrayOfDouble &calCoeff(calData.useDefaults[isForceV ? HCVICalData::HCVI_FV : HCVICalData::HCVI_FI] ? coeff.getDefault() : coeff.getElement()[rangeInfo.calIdx][rsrcItem2RelativeChannel(rItem)].getDArray());
        for (unsigned dataIdx(0); dataIdx < dataSize; ++dataIdx) {
          reg.write(AWG_RAMDAT, AWG_RAMDAT_VAL & (d2uFDAC(dataS1D[dataIdx], calCoeff, rangeInfo.lsb) << AWG_RAMDAT_VAL_OFFSET));
        }
      };

      UsedChannelRecord usedChannelRecord;
      for (Core::RsrcItemIter rItr(wfInfo.definedRsrc); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem &rItem(rItr.getFirstResourceItem());
        if (!usedChannelRecord.insert(rItem)) continue;

        const SITE site(static_cast<SITE>(rItem.getSiteId() == 0 ? utl_Sites::GetFirstActiveSite() : rItem.getSiteId()));
        const FloatS1D &dataS1D(dataM1D[site]);
        if (ChannelGangMgr::getReference().isGanged(rItem) && !isForceV) {
          Core::Resource gangedRsrc;
          ChannelGangMgr::getReference().expandRsrc(gangedRsrc, rItem);
          const int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(rItem);
          const FloatS1D dataS1DPerChannel = dataS1D / gangFactor;
          for (Core::RsrcItemIter rsrcItr(gangedRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
            writeDataToAwg(rsrcItr.getFirstResourceItem(), dataS1DPerChannel, getActualRange(rangeM[site], gangFactor, isForceV ? rangesFV : rangesFI));
          }
        }
        else {
          writeDataToAwg(rItem, dataS1D, rangeM[site]);
        }
      }
    }

    Core::Resource getPreparedRsrc(const UTL_DSP_WAVEFORM *waveform) const {
      Core::Resource rsrc;
      auto loadedWfItr(loadedWfMap.find(waveform));
      if (loadedWfItr != loadedWfMap.end()) {
        for (Core::RsrcItemIter rItr(loadedWfItr->second.definedRsrc); !rItr.atEnd(); ++rItr) {
          const Core::ResourceItem &rItem(rItr.getFirstResourceItem());
          if (preparedWfTable[rItem] == &loadedWfItr->second) {
            rsrc += rItem;
          }
        }
      }
      return rsrc;
    }

    const WaveformInfo* getPreparedWfInfo(const Core::ResourceItem &rItem, bool &isDangling) const {
      isDangling = false;
      auto preparedWf(preparedWfTable[rItem]);
      if (preparedWf) {
        isDangling = preparedWf->checkDangling();
      }
      return preparedWf;
    }

    void prepare(const Core::Resource &rsrc, const UTL_DSP_WAVEFORM *waveform) {
      auto loadedWfItr(loadedWfMap.find(waveform));
      if (loadedWfItr != loadedWfMap.end()) {
        WaveformInfo &wfInfo(loadedWfItr->second);
        for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
          preparedWfTable[rItr.getFirstResourceItem()] = &wfInfo;
        }
      }
    }

    // used in VI.Initialize()
    void abandonPrepare(const Core::ResourceItem &rItem) {
      preparedWfTable[rItem] = nullptr;
    }

    void deleteWaveform(const UTL_DSP_WAVEFORM *waveform) {
      auto loadedWfItr(loadedWfMap.find(waveform));
      if (loadedWfItr == loadedWfMap.end())
        return;

      for (Core::RsrcItemIter rItr(loadedWfItr->second.definedRsrc); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem &rItem(rItr.getFirstResourceItem());
        if (preparedWfTable[rItem] == &loadedWfItr->second) {
          preparedWfTable[rItem] = nullptr;
        }
      }

      auto &activeBlockMap(loadedWfItr->second.activeBlockMap);
      if (!activeBlockMap.empty()) {
        for (auto &blockPair : activeBlockMap) {
          const WaveformMemoryManager::BlockId blockId(blockPair.first);
          Core::SitelessHwResource &blockRsrc(blockPair.second);
          for (Core::RsrcItemIter rItr(blockRsrc); !rItr.atEnd(); ++rItr) {
            wfMemMgrTable[rItr.getFirstResourceItem()].release(blockId);
          }
        }
        activeBlockMap.clear();
      }
      loadedWfMap.erase(loadedWfItr);
    }

    const WaveformInfo* getWfInfo(const UTL_DSP_WAVEFORM *wf) const {
      if (!wf) {
        return nullptr;
      }
      auto iteF = loadedWfMap.find(wf);
      return iteF == loadedWfMap.end() ? nullptr : &iteF->second;
    }

  private:
    WaveformManager() = default;
    ~WaveformManager() = default;
    WaveformManager(const WaveformManager&) = delete;
    WaveformManager& operator=(const WaveformManager&) = delete;

    std::map<const UTL_DSP_WAVEFORM*, WaveformInfo> loadedWfMap;
    N_BasicTableDerivative::AbsChnIdTable<const WaveformInfo*> preparedWfTable;
  } const *pDummyWaveformManager = &WaveformManager::getInstance(); //just be used to instantiate the singleton object. Before the initialization process of BasicTable objects, all the objects should be constructed.;

  //FIXME: This is a workaround. Once VI_PR_WAVEFORM_SELECT exists, it will be removed.
  //  A resource item might connect to multiple waveform by multiple VI.SelectWaveform().
  //  The caller should determine which one should be used and pass it as the 2nd argument to select().
  //  The return vector keeps the order of waveform pointers as the way of itetrating them.
  std::vector<std::pair<UTL_DSP_WAVEFORM*, Core::Resource>> genSelectInfoFromUtlWaveformMgr() {
    // Iterate through selected waveforms
    UTL_CONST_WAVEFORM_ITERATOR wItr;
    // no need to check for nil mgr since already used in generic driver
    UTL_WAVEFORM_MANAGER *waveformMgr = UTL_WAVEFORM_MANAGER::GetVIInstance();
    UTL_DSP_WAVEFORM *wf = dynamic_cast<UTL_DSP_WAVEFORM *> (waveformMgr->GetFirstSelectedWaveform(wItr));
    std::vector<std::pair<UTL_DSP_WAVEFORM*, Core::Resource>> ret;
    ret.reserve(waveformMgr->GetSelectedWaveformCount());
    while (wf) {
      const PinML& selectedPins = wf->GetSelectedPins();
      utl_IPinML wpins(UTL_GetInternalPinML(selectedPins));
      wpins.DisableInvalidPins();
      utl_HWAttr hwTypes;
      hwTypes.Add(HCVI_DRIVER::GetHardwareType());
      wpins.SetFilter(hwTypes);
      if (!wpins.Begin().End()) { // any HCVI pins for this waveform
        const Core::Resource& wRsrcs = wpins.GetFilteredTesterBusResource();
        ret.push_back(std::make_pair(wf, wRsrcs));
      }
      wf = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
    }

    return ret;
  }

  unsigned int encodeAwgVal(const Core::ResourceItem &rItem, double val, double lsb, unsigned int mask, int offset, double range, bool isForceV)
  {
    const RangeInfo &rangeInfo(isForceV ? getHwRange(range, rangesFV) : getHwRange(range, rangesFI));
    const HCVICalData &calData(HCVICalData::reference(rItem.getInstrInfo(), Core::InstrCal::READONLY_CAL));
    const Core::InstrCal::DArray &coeff(isForceV ? calData.dac.fv : calData.dac.fi);
    const Cosmos::ConstArrayOfDouble &calCoeff(calData.useDefaults[isForceV ? HCVICalData::HCVI_FV : HCVICalData::HCVI_FI] ? coeff.getDefault() : coeff.getElement()[rangeInfo.calIdx][rsrcItem2RelativeChannel(rItem)].getDArray());
    return d2uFDAC(val, calCoeff, lsb);
  }

  //AWG_START, and AWG_END LSB is same as FI and FV range's LSB (refer to HCVI-93)
  double getWaveformLSB(const VI_FORCE_TYPE forceType, const double range) {
    const RangeInfo &rangeInfo(forceType == VI_FORCE_V ? getHwRange(range, rangesFV) : getHwRange(range, rangesFI));
    return rangeInfo.lsb;
  }

  //AWG_STEP is equal to AWG_START/END / 2^16
  double getWaveformStepLSB(const VI_FORCE_TYPE forceType, const double range) {
    return getWaveformLSB(forceType, range) / std::pow(2, 16);
  }

  void getSiteMinAndMaxSample(const UTL_DSP_WAVEFORM* waveform, const SITE &site, const FloatM1D &wfData, double &minSample, double &maxSample, double &absMaxSample) {
    if (waveform->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY) {
      if (wfData.GetSize() != 0) {
        const FloatS1D &wfDataS1D(wfData[site]);
        const int numData(wfDataS1D.GetSize());
        minSample = maxSample = wfDataS1D[0];
        
        for (int i(1); i < numData; ++i) {
          const double val = wfDataS1D[i];
          if (val < minSample) minSample = val;
          else if (val > maxSample) maxSample = val;
        }
      }
    }
    else if (waveform->GetType() == UTL_WAVEFORM_TYPE_RAMP) {
      FloatS startLevel(UTL_VOID), endLevel(UTL_VOID);
      const UTL_DSP_RAMP_WAVEFORM *rampWave(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *> (waveform));
      startLevel = rampWave->GetStartLevel()[site]; //there is already a check for UTL_VOID in Load::validate, and that guarantee thi
      endLevel   = rampWave->GetStopLevel()[site];
      minSample  = std::min(startLevel, endLevel);
      maxSample  = std::max(startLevel, endLevel);
    }
    else if (waveform->GetType() == UTL_WAVEFORM_TYPE_TRIANGLE) {
      FloatS startLevel(UTL_VOID), endLevel(UTL_VOID);
      const UTL_DSP_TRIANGLE_WAVEFORM *triangleWave(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const *> (waveform));
      startLevel = (triangleWave->GetStartLevel() == UTL_VOID) ? UTL_VOID : triangleWave->GetStartLevel()[site];
      endLevel = (triangleWave->GetPeakLevel() == UTL_VOID) ? UTL_VOID : triangleWave->GetPeakLevel()[site];
      minSample = std::min(startLevel, endLevel);
      maxSample = std::max(startLevel, endLevel);
    }
    else { //sine
      const UTL_DSP_SINE_WAVEFORM *sine(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *> (waveform));
      const double wfOffset = sine->GetOffset()[site];
      const double wfAmplitude = sine->GetAmplitude()[site];
      maxSample = (wfOffset + fabs(wfAmplitude));
      minSample = (wfOffset - fabs(wfAmplitude));
      absMaxSample = std::max(fabs(minSample), fabs(maxSample));
    }

    absMaxSample = std::max(fabs(minSample), fabs(maxSample));
  }
}

HCVI_PR_WAVEFORM_DELETE::HCVI_PR_WAVEFORM_DELETE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description), prMgr(nullptr)
{
  // Intentionally left blank
}

void HCVI_PR_WAVEFORM_DELETE::setProperties(UTL_PROPERTY_MANAGER const *lprMgr)
{
  prMgr = lprMgr;
}

bool HCVI_PR_WAVEFORM_DELETE::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  Profiler profiler("HCVI_PR_WAVEFORM_DELETE::Validate");
  ExitState retState;

  UTL_VI_WAVEFORM_DELETE_STRUCT const &val(static_cast<UTL_VI_WAVEFORM_DELETE_STRUCT const &>(value));
  if (UTL_VI_WAVEFORM_DELETE_TASK != val.Task) {
    // should never reach here: vi.cpp only uses UTL_VI_WAVEFORM_DELETE_TASK
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported task (HCVI_PR_WAVEFORM_DELETE)", NO_SITES, IntS(val.Task), __FILE__, __LINE__);
    return false;
  }

  if (!ChannelGangMgr::getReference().isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to delete waveform with non-master pin.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    retState += false;
  }

  Core::Resource concernedRsrc(WaveformManager::getInstance().getPreparedRsrc(val.Waveform));
  if (concernedRsrc.any()) {
    Core::Resource busyRsrcs = detectAllAwgBusyRsrcs(concernedRsrc);

    if (busyRsrcs.any()) {
      unsigned numError(0);
      StringS pinStr;
      for (Core::RsrcItemIter rItr(busyRsrcs); !rItr.atEnd(); ++rItr) {
        if (numError) {
          pinStr += ", "; // separate existing message
        }

        pinStr += rItr.getFirstResourceItem().getName().c_str();
        ++numError;
      }

      if (numError) {
        retState += false;
        UTL_ReportError(UTL_ERR_GENERIC_WARNING,
          "Cannot delete a waveform that is an active waveform.",
          *prMgr->GetCurrentPins(),
          NO_SITES,
           "Active pin resources", pinStr,
          __FILE__, __LINE__);
      }
    }
  }

  return retState.isNoError();
}

void HCVI_PR_WAVEFORM_DELETE::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Profiler profiler("HCVI_PR_WAVEFORM_DELETE::Write");
  UTL_VI_WAVEFORM_DELETE_STRUCT const &val(static_cast<UTL_VI_WAVEFORM_DELETE_STRUCT const &>(value));
  WaveformManager::getInstance().deleteWaveform(val.Waveform);
}

void HCVI_PR_WAVEFORM_DELETE::abortSourcing(Core::HWContext &hwc)
{
  DO_PROFILE(Profiler profiler("HCVI_PR_WAVEFORM_DELETE::abortSourcing"));
  // This method is going to abort the waveform by resetting the registers to default values.
  //
  // list of registers
  //   AWG_CSR
  //     - RUN
  //     - TR_SRC

  auto reportAwgBusy = [](const char* errMsg, UTL_PROPERTY_MANAGER const *prMgr, const Core::Resource &awgBsyRsrcs, const char* file, int line) {
    // This helper should only be called in situations when awgBsyRsrcs.empty() is false
    if (awgBsyRsrcs.empty()) {
      UTL_ReportError (changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                        "HCVI Driver SW Error: reportAwgBusy() was called with empty awgBsyRsrcs!",
                        NO_SITES, UTL_VOID, file, line);
    }
    else {
      StringS pinStr;
      unsigned numBusyRsrc(0);
      for ( Core::RsrcItemIter rItr(awgBsyRsrcs); !rItr.atEnd(); ++rItr ) {
        const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
        if ( numBusyRsrc ) {
          pinStr += ", "; // add separator to existing message
        }
        pinStr += rsrcItem.getName().c_str();
        ++numBusyRsrc;
      }
      UTL_ErrorValueList errors;
      errors.push_back(UTL_ErrorValueInfo("Active pin resources", pinStr));

      UTL_ReportError (changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                      errMsg,
                      *prMgr->GetCurrentPins(),
                      NO_SITES,
                      errors,
                      file, line);
    }
  };

  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());
  
  static const unsigned regWfAbort = (AWG_CSR_RUN_WE    | AWG_CSR_RUN_RESET    << AWG_CSR_RUN_OFFSET    |
                                      AWG_CSR_TR_SRC_WE | AWG_CSR_TR_SRC_RESET << AWG_CSR_TR_SRC_OFFSET ); // stop the AWG (abort waveforms)

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Resource segRsrc(*segItr);
    reg.setResource(segRsrc);
    reg.write(AWG_CSR, regWfAbort);
  }

  Core::Resource awgBusyRsrcs = detectAllAwgBusyRsrcs(rsrc);
  if (!awgBusyRsrcs.empty()) {
    reportAwgBusy("HCVI_PR_WAVEFORM_DELETE::abortSourcing failed waveform abort.", prMgr, awgBusyRsrcs,  __FILE__, __LINE__);
  }
}

HCVI_PR_WAVEFORM_SETUP_READ::HCVI_PR_WAVEFORM_SETUP_READ(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), prMgr(nullptr), prWfSrate(nullptr), prWfRange(nullptr)
{
  // Intentionally left blank
}

bool HCVI_PR_WAVEFORM_SETUP_READ::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  Profiler profiler("HCVI_PR_WAVEFORM_SETUP_READ::Validate");
  const UTL_VI_WAVEFORM_SETUP_READ_STRUCT& st = (const UTL_VI_WAVEFORM_SETUP_READ_STRUCT&) value;
  ExitState retState;
  switch (st.Task) {
  case UTL_VI_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK:
  case UTL_VI_WAVEFORM_SETUP_READ_RANGE_TASK:
    retState += checkNoSlave(pins, "Slave pin is illegal (HCVI/VI_PR_WAVEFORM_SETUP_READ)");
    if (UTL_DRIVER_MANAGER::IsExtendedValidation())
      checkIsOnlyOnePortOfChannel(pins, "VI_PR_WAVEFORM_SETUP_READ", false);
    break;

  default: //Should never reach here: vi.cpp only uses the 2 tasks above
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported task (HCVI_PR_WAVEFORM_SETUP_READ)", NO_SITES, IntS(st.Task), __FILE__, __LINE__);
    retState += false;
    break;
  }

  return retState.isNoError();
}

void HCVI_PR_WAVEFORM_SETUP_READ::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Profiler profiler("HCVI_PR_WAVEFORM_SETUP_READ::Write");
  const UTL_VI_WAVEFORM_SETUP_READ_STRUCT& st = (const UTL_VI_WAVEFORM_SETUP_READ_STRUCT&) value;

  switch (st.Task) {
  case UTL_VI_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK: {
      if (0 == pins.GetNumPins()) { // if pins is UTL_VOID, return UTL_VOID
        st.SampleRate = UTL_VOID;
        break;
      }

      // get sample rate from waveform
      UTL_DSP_WAVEFORM const* wf(st.Waveform);
      FloatM const sampleRateM = wf->GetSampleRate();

      // loop pins and data
      utl_IPinMLIter pinItr;
      utl_IRWFloatM1DIter sampleRateIter(st.SampleRate, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const SITE site(pinItr->GetSite());
        bool isPrepared = UTL_WAVEFORM_STATUS::UTL_WAVEFORM_STATUS_PREPARED == wf->GetStatus(pinItr->GetPgid(), site);
        if (isPrepared) {
          *sampleRateIter = prWfSrate->GetCache(pinItr->GetInstance());
        }
        else if (UTL_VOID == sampleRateM) {
          *sampleRateIter = prWfSrate->GetInitValue();
        }
        else {
          FloatS value = sampleRateM[site];
          *sampleRateIter = ((UTL_VOID == value) ? prWfSrate->GetCache(pinItr->GetInstance()) :
                             (0.0      == value) ? prWfSrate->GetInitValue() : static_cast<double>(value));
        }
      }
    break;
    }
  case UTL_VI_WAVEFORM_SETUP_READ_RANGE_TASK: {
      // WAVEFORM_LOAD will stuff non-promoted Vrange/IRange into the waveform object.
      // Need to return promoted Vrange/IRange depending on WaveformForceType.
      if (0 == pins.GetNumPins()) { // if pins is UTL_VOID, return UTL_VOID
        st.Range = UTL_VOID;
        break;
      }

      UTL_DSP_WAVEFORM const* wf(st.Waveform);
      const FloatM rangeM = wf->GetRange();
      const VIForceTypeS wfForceType = wf->GetForceType();

      utl_IPinMLIter pinItr;
      utl_IRWFloatM1DIter rangeIter(st.Range, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const SITE site(pinItr->GetSite());
        bool isPrepared = UTL_WAVEFORM_STATUS::UTL_WAVEFORM_STATUS_PREPARED == wf->GetStatus(pinItr->GetPgid(), site);
        if (isPrepared) {
          *rangeIter = prWfRange->GetCache(pinItr->GetInstance());
        }
        else if (UTL_VOID == rangeM) {
          *rangeIter = prWfRange->getInitValue(wfForceType);
        }
        else {
          double wfRange = rangeM[site];
          if (VI_FORCE_I == wfForceType) {
            const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();
            const int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(rsrcItem);
            const HwIRangeInfo irangeInfo(wfRange, gangFactor);
            (*rangeIter) = irangeInfo.getGangRange();
          }
          else {
            const HwFVRangeInfo vrangeInfo(wfRange);
            (*rangeIter) = vrangeInfo.getRange();
          }
        }
      }
    break;
    }
  default: //ubreachable: Validate fails first
    break;
  }
}

void HCVI_PR_WAVEFORM_SETUP_READ::setProperties(UTL_PROPERTY_MANAGER const *lprMgr, HCVI_PR_FLOAT_MUX_PM1D *lprWfSrate, HCVI_PR_WAVEFORM_RANGE *lprWfRange)
{
  prMgr = lprMgr;
  prWfSrate = lprWfSrate;
  prWfRange = lprWfRange;
}

HCVI_PR_WAVEFORM_LOAD::HCVI_PR_WAVEFORM_LOAD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description)
{
    // Intentionally left blank
}

bool HCVI_PR_WAVEFORM_LOAD::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  Profiler p ("HCVI_PR_WAVEFORM_LOAD::Validate");

  const UTL_VI_WAVEFORM_LOAD_STRUCT& st = (const UTL_VI_WAVEFORM_LOAD_STRUCT&) value;

  // validate the following:
  // waveformType
  // sampleRate
  // loopCount
  // numPoints
  // HW range Constraints.

  ExitState retState;

  retState += checkNoSlave(pins, "Slave pin is illegal (HCVI/VI_PR_WAVEFORM_LOAD)");
  if (UTL_DRIVER_MANAGER::IsExtendedValidation())
    checkIsOnlyOnePortOfChannel(pins, "VI_PR_WAVEFORM_LOAD", false);

  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Core::Resource busyRsrcs = detectAllAwgBusyRsrcs(rsrc);

  UTL_DSP_WAVEFORM const* waveform(st.Waveform);
  const UTL_WAVEFORM_TYPE wfType = waveform->GetType();
  const FloatM1D &wfData(st.Data);
  const bool isRangeSetByUser = waveform->GetIsRangeSetByUser();
  const VI_FORCE_TYPE waveformForceType = UTL_VOID == waveform->GetForceType() ? VI_FORCE_V : static_cast<VI_FORCE_TYPE>(waveform->GetForceType());

  //for constraint
  double minRange(0.0), maxRange(0.0), minSampleRate(0.0), maxSampleRate(0.0), minGangCurrent(0.0), maxGangCurrent(0.0), minVoltage (0.0), maxVoltage(0.0);
  unsigned minLoopCount(0), maxLoopCount(0), minPoint(0), maxPoint(0);

  //for default value
  double defForceRange(0.0);

  //for error
  unsigned numGlitchError(0);

  prForceVRange->GetConstraints(minVoltage, maxVoltage);
  prForceIRange->GetConstraints(minGangCurrent, maxGangCurrent);
  prWfSrate->GetConstraints(minSampleRate, maxSampleRate);
  prWfLoop->GetConstraints(minLoopCount, maxLoopCount);
  prWfSpoint->GetConstraints(minPoint, maxPoint);
  prWfRange->getConstraints(waveformForceType, minRange, maxRange);

  FloatM1D ncMins(pins.GetNumPins()), ncMaxs(pins.GetNumPins()); // V or I non-constant constraints based on the waveform force type
  if (VI_FORCE_I == waveformForceType) {
    prForceIRange->GetConstraints(pins, ncMins, ncMaxs);
    defForceRange = prForceIRange->GetInitValue();
  }
  else {
    prForceVRange->GetConstraints(pins, ncMins, ncMaxs);
    defForceRange = prForceVRange->GetInitValue();
  }

  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter ncMinIter(ncMins, pinItr);
  utl_IRFloatM1DIter ncMaxIter(ncMaxs, pinItr);
  StringS glitchPinStr;

  bool isSameDACDataForAllChannels(waveform->GetIsSameDataForAllSites());
  double tmp_rangeinfo(0);

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();
    const int instance = pinItr->GetInstance();
    const SITE site = static_cast<SITE>(pinItr->GetSite());
    const double sampleRate   ((UTL_VOID == waveform->GetSampleRate())       ? prWfSrate->GetInitValue()                : // use the default value
                               (0.0      == waveform->GetSampleRate()[site]) ? prWfSrate->GetInitValue()                : // use the default value
                                                                               (double)waveform->GetSampleRate()[site]) ; // use the value from WFObj
    const unsigned loopCnt    ((UTL_VOID == waveform->GetLoopCount())        ? prWfLoop->GetInitValue()                 : // use the default value
                                                                               (unsigned)waveform->GetLoopCount()[site]); // use the value from WFObj
    const double waveformRange((UTL_VOID == waveform->GetRange())            ? defForceRange                            : // use the default value
                                                                               (double)waveform->GetRange()[site])      ; // use the value from WFObj
    // no default value, if points == UTL_VOID, an error will be reported
    const FloatS points       ((wfType   == UTL_WAVEFORM_TYPE_ARBITRARY)     ? FloatS(wfData.GetSize())                 : // use wf Data size for arbitrary
                                                                               FloatS(waveform->GetPoints()[site]))     ; // use wf points

    double minSample(0.0), maxSample(0.0), absMaxSample(0.0);
    bool isLevelValueValid(true);

    if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType) {
      if (points < minPoint || points > HCVI_WF_ARBITRARY_SAMPLES_MAX) {
        UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                        "Arbitrary waveform number of samples is invalid.",
                        *pinItr,
                        "Number of samples"        , FloatS(points),
                        "Minimum Number of samples", FloatS(minPoint),
                        "Maximum Number of samples", FloatS(HCVI_WF_ARBITRARY_SAMPLES_MAX),
                        __FILE__, __LINE__);
        retState += false;
      }

      if (!wfMemMgrTable[rsrcItem].checkAvailableMemory(points)) {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                          "Memory is not enough to load the arbitrary waveform. Please delete unused waveforms to free memory.",
                          *pinItr,
                          UTL_VOID,
                          __FILE__, __LINE__);
        retState += false;
      }
    }
    else if (UTL_WAVEFORM_TYPE_RAMP == wfType || UTL_WAVEFORM_TYPE_TRIANGLE == wfType) {
      FloatS startLevel(UTL_VOID), endLevel(UTL_VOID);

      if (UTL_WAVEFORM_TYPE_RAMP == wfType) {
        const UTL_DSP_RAMP_WAVEFORM *rampWave(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *> (waveform));
        startLevel = (rampWave->GetStartLevel() == UTL_VOID) ? UTL_VOID : rampWave->GetStartLevel()[site];
        endLevel = (rampWave->GetStopLevel() == UTL_VOID) ? UTL_VOID : rampWave->GetStopLevel()[site];
      }
      else { // triangle
        const UTL_DSP_TRIANGLE_WAVEFORM *triangleWave(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const *> (waveform));
        startLevel = (triangleWave->GetStartLevel() == UTL_VOID) ? UTL_VOID : triangleWave->GetStartLevel()[site];
        endLevel = (triangleWave->GetPeakLevel() == UTL_VOID) ? UTL_VOID : triangleWave->GetPeakLevel()[site];
      }
      isLevelValueValid = UTL_VOID != startLevel && UTL_VOID != endLevel;

      // validate start and end levels valid or not
      if (!isLevelValueValid) {
        UTL_ReportError (changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                        "Invalid start or end level value.",
                        *pinItr,
                        "Start level",        addUnitForVIvalue(startLevel, waveformForceType == VI_FORCE_I ? "A" : "V"),
                        "Stop or peak level", addUnitForVIvalue(endLevel  , waveformForceType == VI_FORCE_I ? "A" : "V"),
                        __FILE__, __LINE__);
        retState += false;
      }

      // validate start and end levels
      if (isLevelValueValid && startLevel == endLevel) {
        UTL_ReportError (changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                        "Start and end levels cannot be the same.",
                        *pinItr,
                        "Start level",        addUnitForVIvalue(startLevel, waveformForceType == VI_FORCE_I ? "A" : "V"),
                        "Stop or peak level", addUnitForVIvalue(endLevel  , waveformForceType == VI_FORCE_I ? "A" : "V"),
                        __FILE__, __LINE__);
        retState += false;
      }
    }
    else if (UTL_WAVEFORM_TYPE_SINE == wfType) {
      const UTL_DSP_SINE_WAVEFORM *sine(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *> (waveform));
      const double wfFrequency = sine->GetFrequency()[site];
      const double calcSampleRate = points * wfFrequency;
      double minSampleRate(0), maxSampleRate(0);
      prWfSrate->GetConstraints(minSampleRate, maxSampleRate);
      if (calcSampleRate < minSampleRate || calcSampleRate > maxSampleRate) {
        std::ostringstream stm;
        stm << "Sine Waveform SampleRate (" << calcSampleRate << " = Frequency * Samples) is invalid.";

        UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                        stm.str().c_str(),
                        *pinItr,
                        "Frequency"         , FloatS(wfFrequency),
                        "Samples"           , FloatS(points),
                        "Minimum SampleRate", FloatS(minSampleRate),
                        "Maximum SampleRate", FloatS(maxSampleRate),
                        __FILE__, __LINE__);
        retState += false;
      }
    }
    else {
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                      "Unsupported Waveform type (HCVI/HCVI_PR_WAVEFORM_LOAD)",
                      NO_SITES,
                      IntS(wfType),
                      __FILE__, __LINE__);
      retState += false;
    }

    // glitch protection on the selected waveforms associated with the pins
    if (busyRsrcs.hasIntersect(rsrcItem)) {
      if (numGlitchError) {
        glitchPinStr += ", ";   // separate existing message
      }
      glitchPinStr += rsrcItem.getName().c_str();
      ++numGlitchError;
    }

    if (waveformForceType == VI_FORCE_I) {
      const int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(rsrcItem);
      minRange *= gangFactor;
      maxRange *= gangFactor;
    }

    // validate waveform range
    if (isLevelValueValid) {
      getSiteMinAndMaxSample(waveform,site, wfData, minSample, maxSample, absMaxSample); //only calculate min, max and absMax when level is valid

      if (true == isRangeSetByUser) {
        if ((waveformRange < minRange) || (waveformRange > maxRange)) {
          UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                          "User specified waveform range exceeds hardware capability.",
                          *pinItr,
                          "Waveform range", addUnitForVIvalue(waveformRange, waveformForceType == VI_FORCE_I ? "A" : "V"),
                          "Min constraint", addUnitForVIvalue(minRange,      waveformForceType == VI_FORCE_I ? "A" : "V"),
                          "Max constraint", addUnitForVIvalue(maxRange,      waveformForceType == VI_FORCE_I ? "A" : "V"),
                          __FILE__, __LINE__);
          retState += false;
        }
        // the magnitude of waveform range should equal to or greater than start/end levels
        if (VI_FORCE_I == waveformForceType) {
          const HwIRangeInfo irange(waveformRange, ChannelGangMgr::getReference().getGangMultiplier(rsrcItem));
          if (irange.getGangRange() < absMaxSample) {
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                            "The magnitude of the waveform data is out of Waveform current range.",
                            *pinItr,
                            "Minimum waveform value", addUnitForVIvalue(minSample,  "A"),
                            "Maximum waveform value", addUnitForVIvalue(maxSample,  "A"),
                            "Waveform current range", addUnitForVIvalue(irange.getGangRange(),  "A"),
                            __FILE__, __LINE__);
          }
        }
        else {
          const HwFVRangeInfo vrange(waveformRange);
          if ((vrange.getRange() + EPSILON) < absMaxSample) {
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                            "The magnitude of the waveform data is out of Waveform voltage range.",
                            *pinItr,
                            "Minimum waveform value", addUnitForVIvalue(minSample,  "V"),
                            "Maximum waveform value", addUnitForVIvalue(maxSample,  "V"),
                            "Waveform voltage range", addUnitForVIvalue(vrange.getRange(),  "V"),
                            __FILE__, __LINE__);
          }
        }
      }
      else {
        // Range determined by min/max start and end levels
        if ((minSample < minRange) || (maxSample > maxRange)) {
          UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                          "Defined waveform range exceeds hardware capability.",
                          *pinItr,
                          "Waveform Min sample", addUnitForVIvalue(minSample,     waveformForceType == VI_FORCE_I ? "A" : "V"),
                          "Waveform Max sample", addUnitForVIvalue(maxSample,     waveformForceType == VI_FORCE_I ? "A" : "V"),
                          "Min constraint",      addUnitForVIvalue(minRange,      waveformForceType == VI_FORCE_I ? "A" : "V"),
                          "Max constraint",      addUnitForVIvalue(maxRange,      waveformForceType == VI_FORCE_I ? "A" : "V"),
                          __FILE__, __LINE__);
        }
      }
    }
    // validate waveform attributes
    if (UTL_WAVEFORM_TYPE_SINE != wfType // already validated sine waveform sampleRate above
      && (sampleRate < minSampleRate || sampleRate >  maxSampleRate)) { //validate sampleRate
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                      "Waveform SampleRate is invalid.",
                      *pinItr,
                      "SampleRate"        , FloatS(sampleRate),
                      "Minimum SampleRate", FloatS(minSampleRate),
                      "Maximum SampleRate", FloatS(maxSampleRate),
                      __FILE__, __LINE__);
      retState += false;
    }
    if (loopCnt >  maxLoopCount) { // loopCnt is unsigned value
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                      "Waveform loop count is invalid.",
                      *pinItr,
                      "Loop count"        , FloatS(loopCnt),
                      "Minimum Loop count", FloatS(minLoopCount),
                      "Maximum Loop count", FloatS(maxLoopCount),
                      __FILE__, __LINE__);
      retState += false;
    }
    if (UTL_VOID == points || (UTL_WAVEFORM_TYPE_ARBITRARY != wfType && (points <  minPoint || points > maxPoint))) { // arbitrary is validated above
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                      "Waveform number of samples is invalid.",
                      *pinItr,
                      "Number of samples"        , FloatS(points),
                      "Minimum Number of samples", FloatS(minPoint),
                      "Maximum Number of samples", FloatS(maxPoint),
                      __FILE__, __LINE__);
      retState += false;
    }

    // validate pinType constraints
    if (isLevelValueValid) {
      if (VI_FORCE_I == waveformForceType) {
        const double gangMultiplier(ChannelGangMgr::getReference().getGangMultiplier(rsrcItem));
        const double iMin = minGangCurrent * gangMultiplier;
        const double iMax = maxGangCurrent * gangMultiplier;
        if (minSample < iMin || maxSample > iMax) {
          UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                          "Waveform data is out of pin type constraints range.",
                          *pinItr,
                          "Minimum waveform value", addUnitForVIvalue(minSample, "A"),
                          "Maximum waveform value", addUnitForVIvalue(maxSample, "A"),
                          "Minimum constraint"    , addUnitForVIvalue(iMin     , "A"),
                          "Maximum constraint"    , addUnitForVIvalue(iMax     , "A"),
                          __FILE__, __LINE__);
          retState += false;
        }

        //validate non-constant constraints
        if ((*ncMinIter < iMax) || (*ncMaxIter > iMin)) { // prevent report duplicate errors
          if ((minSample < *ncMinIter) || (maxSample > *ncMaxIter)) {
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                            "Waveform data is out of config range.",
                            *pinItr,
                            "Minimum waveform value", addUnitForVIvalue(minSample , "A"),
                            "Maximum waveform value", addUnitForVIvalue(maxSample , "A"),
                            "Minimum constraint"    , addUnitForVIvalue(*ncMinIter, "A"),
                            "Maximum constraint"    , addUnitForVIvalue(*ncMaxIter, "A"),
                            __FILE__, __LINE__);
            retState += false;
          }
        }

        //check if all the same force range for all channels
        if (isSameDACDataForAllChannels) {
          const HwIRangeInfo irange(prForceIRange->GetCache(instance), gangMultiplier);
          if (tmp_rangeinfo == 0)
            tmp_rangeinfo = irange.getGangRange();
          else if (tmp_rangeinfo != irange.getGangRange())
            isSameDACDataForAllChannels = false;
        }
      }
      else { // VI_FORCE_V == waveformForceType
        if (minSample < minVoltage || maxSample > maxVoltage) {
          UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                          "Waveform data is out of pin type constraints range.",
                          *pinItr,
                          "Minimum waveform value", addUnitForVIvalue(minSample , "V"),
                          "Maximum waveform value", addUnitForVIvalue(maxSample , "V"),
                          "Minimum constraint"    , addUnitForVIvalue(minVoltage, "V"),
                          "Maximum constraint"    , addUnitForVIvalue(maxVoltage, "V"),
                          __FILE__, __LINE__);
          retState += false;
        }

        //validate non-constant constraints
        if ((*ncMinIter < maxVoltage) || (*ncMaxIter > minVoltage)) { // prevent report duplicate errors
          if ((minSample < *ncMinIter) || (maxSample > *ncMaxIter)) {
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                            "Waveform data is out of config range.",
                            *pinItr,
                            "Minimum waveform value", addUnitForVIvalue(minSample , "V"),
                            "Maximum waveform value", addUnitForVIvalue(maxSample , "V"),
                            "Minimum constraint"    , addUnitForVIvalue(*ncMinIter, "V"),
                            "Maximum constraint"    , addUnitForVIvalue(*ncMaxIter, "V"),
                            __FILE__, __LINE__);
            retState += false;
          }
        }

        //check if all the same force range for all channels
        if (isSameDACDataForAllChannels) {
          const HwFVRangeInfo vrange(prForceVRange->GetCache(instance));
          if (tmp_rangeinfo == 0)
            tmp_rangeinfo = vrange.getRange();
          else if (tmp_rangeinfo != vrange.getRange())
            isSameDACDataForAllChannels = false;
        }
      }
    }
  } // end of pins loop

  // collect all the busy or armed pins and report an error
  if (retState.isNoError() && numGlitchError) {
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                      "Cannot load waveform while the waveform is armed or busy.",
                      *prMgr->GetCurrentPins(),
                      NO_SITES,
                      "Busy pin resources", glitchPinStr,
                      __FILE__, __LINE__);
      retState += false;
  }

  // If memory is full, release allocated memory
  if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType && !retState.isNoError()) {
    WaveformManager::getInstance().deleteWaveform(waveform);
  }

  return retState.isNoError();
}

void HCVI_PR_WAVEFORM_LOAD::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_VI_WAVEFORM_LOAD_STRUCT const &val(static_cast<UTL_VI_WAVEFORM_LOAD_STRUCT const &>(value));
  UTL_DSP_WAVEFORM *waveform(val.Waveform);
  const UTL_WAVEFORM_TYPE wfType(waveform->GetType());
  const bool isRangeSetByUser(waveform->GetIsRangeSetByUser());
  const Core::Resource &rsrc(pins.GetFilteredTesterBusResource());
  WaveformManager::getInstance().load(rsrc, waveform);

  if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType) {
    const FloatM1D &wfData(val.Data);
    FloatM wfRangeM(waveform->GetRange());
    if (!isRangeSetByUser) {
      bool isSameDataForAllSites(waveform->GetIsSameDataForAllSites());
      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        const SITE site(siteItr.GetValue());
        const FloatS1D &wfDataS1D(wfData[site]);
        const int dataSize(wfDataS1D.GetSize());
        double absMax(0.0);
        for (int i(0); i < dataSize; ++i) {
          double val(fabs(wfDataS1D[i]));
          absMax = std::max(absMax, val);
        }

        if (isSameDataForAllSites) {
          wfRangeM = absMax;
          break;
        }
        wfRangeM[site] = absMax;
      }
      waveform->SetRange(wfRangeM);
    }
    WaveformManager::getInstance().writeToMemory(waveform, wfRangeM, wfData);
    waveform->SetPoints(wfData.GetSize());
  }
  else if (UTL_WAVEFORM_TYPE_RAMP == wfType) {
    FloatM wfRangeM(waveform->GetRange());
    if (!isRangeSetByUser) {
      const UTL_DSP_RAMP_WAVEFORM *rampWave(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *> (waveform));
      FloatM startLevelM = rampWave->GetStartLevel();
      FloatM endLevelM   = rampWave->GetStopLevel();
      double startLevel(0.0), endLevel(0.0), absMax(0.0);
      const bool isScalarMode(SV_SCALAR_S == startLevelM.GetDataConfig() && SV_SCALAR_S == endLevelM.GetDataConfig());

      if (isScalarMode) {
        startLevel = startLevelM.GetScalarValue();
        endLevel   = endLevelM.GetScalarValue();
        absMax     = std::max(fabs(startLevel), fabs(endLevel));
        wfRangeM   = absMax;
      }
      else {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
          const SITE site(siteItr.GetValue());
          startLevel     = startLevelM[site];
          endLevel       = endLevelM[site];
          absMax         = std::max(fabs(startLevel), fabs(endLevel));
          wfRangeM[site] = absMax;
        }
      }
      waveform->SetRange(wfRangeM);
    }
  }
  else if (UTL_WAVEFORM_TYPE_TRIANGLE == wfType) {
    FloatM wfRangeM(waveform->GetRange());
    if (!isRangeSetByUser) {
      const UTL_DSP_TRIANGLE_WAVEFORM *triangleWave(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const *> (waveform));
      FloatM startLevelM = triangleWave->GetStartLevel();
      FloatM peakLevelM  = triangleWave->GetPeakLevel();
      double startLevel(0.0), peakLevel(0.0), absMax(0.0);
      const bool isScalarMode(SV_SCALAR_S == startLevelM.GetDataConfig() && SV_SCALAR_S == peakLevelM.GetDataConfig());

      if (isScalarMode) {
        startLevel = startLevelM.GetScalarValue();
        peakLevel  = peakLevelM.GetScalarValue();
        absMax     = std::max(fabs(startLevel), fabs(peakLevel));
        wfRangeM   = absMax;
      }
      else {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
          const SITE site(siteItr.GetValue());
          startLevel     = startLevelM[site];
          peakLevel      = peakLevelM[site];
          absMax         = std::max(fabs(startLevel), fabs(peakLevel));
          wfRangeM[site] = absMax;
        }
      }
      waveform->SetRange(wfRangeM);
    }
  }
  else if (UTL_WAVEFORM_TYPE_SINE == wfType) {
    FloatM wfRangeM(waveform->GetRange());
    const UTL_DSP_SINE_WAVEFORM *sine(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *> (waveform));
    const FloatM wfOffsetM(sine->GetOffset());
    if (!isRangeSetByUser) {
      const FloatM wfAmplitudeM(sine->GetAmplitude());
      const bool isScalarMode(SV_SCALAR_S == wfOffsetM.GetDataConfig() && SV_SCALAR_S == wfAmplitudeM.GetDataConfig());
      double startLevel(0.0), endLevel(0.0);

      if (isScalarMode) {
        startLevel = wfOffsetM.GetScalarValue() + wfAmplitudeM.GetScalarValue();
        endLevel = wfOffsetM.GetScalarValue() - wfAmplitudeM.GetScalarValue();
        wfRangeM = std::max(fabs(startLevel), fabs(endLevel));
      }
      else {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
          const SITE site(siteItr.GetValue());
          startLevel = wfOffsetM[site] + wfAmplitudeM[site];
          endLevel = wfOffsetM[site] - wfAmplitudeM[site];
          wfRangeM[site] = std::max(fabs(startLevel), fabs(endLevel));
        }
      }
      waveform->SetRange(wfRangeM);
    }

    constexpr unsigned sineTableSizeMin(4); // the minimum size for using the lookup table
    const UnsignedM wfPointsM(waveform->GetPoints());
    bool useTable(true);
    if (SV_SCALAR_S == wfPointsM.GetDataConfig()) {
      const unsigned wfPoints(wfPointsM.GetScalarValue());
      useTable = (wfPoints >= sineTableSizeMin && wfPoints <= HCVI_WF_SINE_TABLE_SIZE && HCVI_WF_SINE_TABLE_SIZE % wfPoints == 0);
    }
    else {
      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        const SITE site(siteItr.GetValue());
        const unsigned wfPoints(wfPointsM[site]);
        useTable &= (wfPoints >= sineTableSizeMin && wfPoints <= HCVI_WF_SINE_TABLE_SIZE && HCVI_WF_SINE_TABLE_SIZE % wfPoints == 0);
      }
    }
    // if has DC offset, or cannot generate wf by parameters, handle sine wf as arbitrary wf
    if ((wfOffsetM != 0.0) || (!useTable)) {
      WaveformManager::getInstance().writeToMemory(waveform, wfRangeM, val.Data);
    }
  }

  for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const SITE site = static_cast<SITE>(pinItr->GetSite());
    waveform->SetStatus(pinItr->GetPgid(), site, UTL_WAVEFORM_STATUS::UTL_WAVEFORM_STATUS_LOADED);
  }
}

void HCVI_PR_WAVEFORM_LOAD::setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                                          HCVI_PR_FLOAT_MUX_PM1D *lprForceI,
                                          HCVI_PR_FLOAT_MUX_PM1D *lprForceV,
                                          HCVI_PR_FLOAT_MUX_PM1D *lprForceVRange,
                                          HCVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                                          HCVI_PR_UNSIGNED_MUX_PM1D *lprWfLoop,
                                          HCVI_PR_UNSIGNED_MUX_PM1D *lprWfSpoint,
                                          HCVI_PR_FLOAT_MUX_PM1D *lprWfSrate,
                                          HCVI_PR_WAVEFORM_RANGE *lprWfRange)
{
  prMgr = lprMgr;
  prForceI = lprForceI;
  prForceV = lprForceV;
  prForceVRange = lprForceVRange;
  prForceIRange = lprForceIRange;
  prWfLoop = lprWfLoop;
  prWfSpoint = lprWfSpoint;
  prWfSrate = lprWfSrate;
  prWfRange = lprWfRange;
}

HCVI_PR_WAVEFORM_PREPARE::HCVI_PR_WAVEFORM_PREPARE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_INT_PINML(propertyId, description),
  prMgr(nullptr),
  prWfLoop(nullptr),
  prWfSrate(nullptr),
  prWfRange(nullptr),
  prConnectSetup(nullptr),
  prRailsMode(nullptr)
{
    // Intentionally left blank
}

void HCVI_PR_WAVEFORM_PREPARE::init(Core::HWContext &hwc, std::vector<int> &updateInstances)
{
  // This method is going to reset the registers and caches related to waveform
  //
  // List of the cached properties to be reset: TBC
  //   prWfLoop
  //   prWfSrate
  //   prWfPoints
  //
  // List of the registers to be reset: TBC
  //   AWG_CSR
  //     - TR_ERR
  //     - NUM_LOOPS_EN
  //     - TR
  //     - TYPE
  //     - ARM
  //   AWG_TRG_TIMER
  //   AWG_START
  //   AWG_END
  //   AWG_STEP_SZ
  //   AWG_NUM_POINTS
  //   AWG_NUM_LOOPS
  //   AWG_AMPL
  //
  //   Update WaveformManager
  //

  Profiler profiler("HCVI_PR_WAVEFORM_PREPARE::init");
  Cosmos::BitMask usedChannels;
  Core::Register &reg(hwc.getRegister());

  constexpr unsigned AWGTrClear = 3; //errors are cleared by writing 3 to TR_ERR
  constexpr unsigned regAwgCsrVal = ((AWG_CSR_TR_ERR & (AWGTrClear << AWG_CSR_TR_ERR_OFFSET)) | //clear TR_ERR
                                      AWG_CSR_NUM_LOOPS_EN_WE  | AWG_CSR_NUM_LOOPS_EN_RESET << AWG_CSR_NUM_LOOPS_EN_OFFSET |       //set NUM_LOOPS_EN to default
                                      AWG_CSR_TR_WE            | AWG_CSR_TR_RESET           << AWG_CSR_TR_OFFSET           |       //set TR to default
                                      AWG_CSR_TYPE_WE          | AWG_CSR_TYPE_RESET         << AWG_CSR_TYPE_OFFSET         |       //set TYPE to default
                                      AWG_CSR_ARM_WE           | AWG_CSR_ARM_RESET          << AWG_CSR_ARM_OFFSET          );      //set ARM to default
  constexpr unsigned regAwgTrgTimerVal  = AWG_TRG_TIMER_VAL_WE | AWG_TRG_TIMER_VAL_RESET    << AWG_TRG_TIMER_VAL_OFFSET;           //set AWG_TRG_TIMER to default
  constexpr unsigned regAwgStartVal     = AWG_START_VAL_RESET   << AWG_START_VAL_OFFSET;                                           //set AWG_START to default
  constexpr unsigned regAwgEndVal       = AWG_END_VAL_RESET     << AWG_END_VAL_OFFSET;                                             //set AWG_END to default
  constexpr unsigned regAwgStepSzVal    = AWG_STEP_SZ_VAL_RESET << AWG_STEP_SZ_VAL_OFFSET;                                         //set AWG_STEP_SZ to default
  constexpr unsigned regAwgNumPointsVal = AWG_NUM_POINTS_POINTS_WE  | AWG_NUM_POINTS_POINTS_RESET << AWG_NUM_POINTS_POINTS_OFFSET; //set AWG_NUM_POINTS to default
  constexpr unsigned regAwgNumLoopsVal  = AWG_NUM_LOOPS_LOOPS_WE    | AWG_NUM_LOOPS_LOOPS_RESET   << AWG_NUM_LOOPS_LOOPS_OFFSET;   //set AWG_NUM_LOOPS to default
  constexpr unsigned regAwgAmplVal      = AWG_AMPL_VAL_RESET << AWG_AMPL_VAL_OFFSET;         //set AWG_AMPL to default

  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    Core::Resource segRsrc(*segItr);
    reg.setResource(segRsrc);
    reg.write(AWG_CSR, regAwgCsrVal);
    reg.write(AWG_TRG_TIMER, regAwgTrgTimerVal);
    reg.write(AWG_START, regAwgStartVal);
    reg.write(AWG_END, regAwgEndVal);
    reg.write(AWG_STEP_SZ, regAwgStepSzVal);
    reg.write(AWG_NUM_POINTS, regAwgNumPointsVal);
    reg.write(AWG_NUM_LOOPS, regAwgNumLoopsVal);
    reg.write(AWG_AMPL, regAwgAmplVal);
  }
  
  std::vector<std::string> trackWaveforms;
  // Restore the cached properties
  for (const int instance : updateInstances) {

    const int channelIdx(instance / NUM_RESOURCES_PER_CHANNEL_HCVI);
    if (!usedChannels[channelIdx]) {
      usedChannels += channelIdx;
      prWfLoop->SetCache(instance, prWfLoop->GetInitValue());
      prWfSrate->SetCache(instance, prWfSrate->GetInitValue());
      prWfSpoint->SetCache(instance, prWfSpoint->GetInitValue());
      prWfRange->SetCache(instance, prWfRange->getInitValue(VI_FORCE_V));
    }

    const Core::ResourceItem& rItem(*instance2RsrcItemPtr[instance]);
    bool isDangling(false);
    auto wfInfo(WaveformManager::getInstance().getPreparedWfInfo(rItem, isDangling));
    if (wfInfo != nullptr && !isDangling) {
      std::string wfName = wfInfo->wfName;
      // Check if this waveform name has been processed, if yes, skip to the next iteration
      if (std::find(trackWaveforms.begin(), trackWaveforms.end(), wfName) != trackWaveforms.end())
        continue; // skip

      // Add this waveform name to the processed list
      trackWaveforms.push_back(wfName);

      auto waveform = (UTL_DSP_WAVEFORM *)UTL_WAVEFORM_MANAGER::GetVIInstance()->FindWaveform(wfName.c_str());
      if (waveform != nullptr) {
        PinML pinml = waveform->GetSelectedPins();
        const utl_IPinML ipinml = UTL_GetInternalPinML(pinml);
        utl_IPinMLIter pinItr;
        
        for (pinItr = ipinml.Begin(); !pinItr.End(); ++pinItr) {
          int wfInst = pinItr->GetInstance();
          // Check if this instance is in the updateInstances list
          if (std::find(updateInstances.begin(), updateInstances.end(), wfInst) != updateInstances.end()) {
            const int pgid = pinItr->GetPgid();
            const SITE site = static_cast<SITE>(pinItr->GetSite());
            // Update the waveform status to LOADED
            if (waveform->GetStatus(pgid, site) == UTL_WAVEFORM_STATUS::UTL_WAVEFORM_STATUS_PREPARED) {
              waveform->SetStatus(pgid, site, UTL_WAVEFORM_STATUS::UTL_WAVEFORM_STATUS_LOADED);
            }
          }
        }
      }
    }
    // Update WaveformManager
    WaveformManager::getInstance().abandonPrepare(rItem);
  }
}

bool HCVI_PR_WAVEFORM_PREPARE::Validate(utl_IPinML const &pins, int const &value) const
{
  Profiler p ("HCVI_PR_WAVEFORM_PREPARE::Validate");

  ExitState retState;

  retState += checkNoSlave(pins, "Slave pin is illegal (HCVI/VI_PR_WAVEFORM_PREPARE)");
  if (UTL_DRIVER_MANAGER::IsExtendedValidation())
    checkIsOnlyOnePortOfChannel(pins, "VI_PR_WAVEFORM_PREPARE", false);

  // fill instWFMap
  // no last win for now...
  instWFMap.clear();
  isPrepareWaveformScalar = true;
  auto wfVector = genSelectInfoFromUtlWaveformMgr();
  UsedChannelRecord usedChannelRecord;
  Core::Resource remainRsrcs(pins.GetFilteredTesterBusResource());
  for (int i = wfVector.size() - 1; i >= 0; --i) {
    Core::Resource rsrcs = wfVector[i].second;
    rsrcs &= remainRsrcs;        // filter processed resources
    if (rsrcs.empty()) continue; // all resources are processed by other waveforms

    for (Core::RsrcItemIter rItr(rsrcs); !rItr.atEnd(); ++rItr) {
      const int instance = rsrcItem2Instance[rItr->getFirstResourceItem()];
      instWFMap[instance] = wfVector[i].first;
    }
    remainRsrcs -= rsrcs;
  }

  utl_IPinMLIter pinItr;
  bool isFirstChangedPiter(true);

  //for constraint
  double minSampleRate(0.0), maxSampleRate(0.0);
  unsigned minLoopCount(0), maxLoopCount(0);

  //for error
  unsigned numGlitchError(0);
  StringS glitchPinStr;

  prWfSrate->GetConstraints(minSampleRate, maxSampleRate);
  prWfLoop->GetConstraints(minLoopCount, maxLoopCount);

  Core::Resource busyRsrcs = detectAllAwgBusyRsrcs(pins.GetFilteredTesterBusResource());

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const int instance = pinItr->GetInstance();
    auto mapItr = instWFMap.find(instance);
    if (mapItr == instWFMap.end()) continue;

    if (!usedChannelRecord.insert(instance)) continue;

    const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();
    const SITE site = static_cast<SITE>(pinItr->GetSite());
    const UTL_DSP_WAVEFORM* waveform = mapItr->second;
    double sampleRate((UTL_VOID == waveform->GetSampleRate())       ? prWfSrate->GetCache(instance)             : // keep the last prepared value, if not prepared, use default
                      (0.0      == waveform->GetSampleRate()[site]) ? prWfSrate->GetInitValue()                 : // use the default value
                                                                      (double)waveform->GetSampleRate()[site])  ; // use the value from WFObj
    const unsigned loopCnt((UTL_VOID == waveform->GetLoopCount())   ? prWfLoop->GetCache(instance)              : // keep the last prepared value, if not prepared, use default
                                                                      (unsigned)waveform->GetLoopCount()[site]) ; // use the value from WFObj
    unsigned points   = waveform->GetPoints()[site];
    const UTL_WAVEFORM_TYPE wfType = waveform->GetType();
    const VI_FORCE_TYPE waveformForceType = UTL_VOID == waveform->GetForceType() ? VI_FORCE_V : static_cast<VI_FORCE_TYPE>(waveform->GetForceType());
    const bool isRangeSetByUser = waveform->GetIsRangeSetByUser();
    const double waveformRange = UTL_VOID   != waveform->GetRange() ? (double)waveform->GetRange()[site] :
                                 VI_FORCE_I == waveformForceType    ? prForceIRange->GetInitValue()      : prForceVRange->GetInitValue();
    const double gangMultiplier(ChannelGangMgr::getReference().getGangMultiplier(rsrcItem));
    double startLevel(0.0), endLevel(0.0), stepSize(0.0), amplitude(0.0);
    bool isSameForceType(true);
    bool isExpandedSineWaveform(false);
    unsigned int hwWFTypeVal(AWG_CSR_TR_ERR);
    if (UTL_WAVEFORM_TYPE_RAMP == wfType) {
      const UTL_DSP_RAMP_WAVEFORM *rampWave(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *> (waveform));
      startLevel = rampWave->GetStartLevel()[site];
      endLevel = rampWave->GetStopLevel()[site];
      hwWFTypeVal = 0;
      if (VI_FORCE_V == waveformForceType)
        stepSize = (endLevel - startLevel) / (points - 1);
      else
        stepSize = ((endLevel / gangMultiplier) - (startLevel / gangMultiplier)) / (points - 1);
    }
    else if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType) {
      WaveformMemoryManager &chMemMgr(wfMemMgrTable[rsrcItem]);
      const WaveformManager::WaveformInfo* wfInfo = WaveformManager::getInstance().getWfInfo(waveform);
      const WaveformMemoryManager::BlockId blockId = wfInfo->findBlockId(rsrcItem);
      const WaveformMemoryManager::Block &block(chMemMgr.getBlock(blockId));

      // For arbitrary waveform, startLevel = start memory address (integer), endLevel = end memory address
      if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType && waveform->GetIsSelectionUsed()) {
        if (waveform->GetSelectionStartOffset()[site] + waveform->GetSelectionCount()[site] > block.size) {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                          "Waveform Select Start Offset + Select Count is larger than the Waveform Data Size.",
                          *pinItr,
                          "Waveform Select Start Offset", waveform->GetSelectionStartOffset()[site],
                          "Waveform Select Count"       , waveform->GetSelectionCount()[site],
                          "Waveform Data Size"          , IntS(block.size),
                          __FILE__, __LINE__);
          retState += false;
          startLevel = block.begin;
          endLevel = startLevel + block.size - 1;
        }
        else {
          startLevel = block.begin + waveform->GetSelectionStartOffset()[site];
          endLevel = startLevel + waveform->GetSelectionCount()[site] - 1;
          points = waveform->GetSelectionCount()[site];
        }
      }
      else {
        startLevel = block.begin;
        endLevel = startLevel + block.size - 1;
      }

      hwWFTypeVal = 2;
      stepSize = 1;
    }
    else if (UTL_WAVEFORM_TYPE_TRIANGLE == wfType) {
      const UTL_DSP_TRIANGLE_WAVEFORM *triangleWave(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const *> (waveform));
      startLevel = triangleWave->GetStartLevel()[site];
      endLevel = triangleWave->GetPeakLevel()[site];
      hwWFTypeVal = 3;
      if (VI_FORCE_V == waveformForceType)
        stepSize = (endLevel - startLevel) / (points >> 1);
      else
        stepSize = ((endLevel / gangMultiplier) - (startLevel / gangMultiplier)) / (points >> 1);
    }
    else if (UTL_WAVEFORM_TYPE_SINE == wfType) {
      const UTL_DSP_SINE_WAVEFORM *sine(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *> (waveform));
      const WaveformManager::WaveformInfo* wfInfo(WaveformManager::getInstance().getWfInfo(waveform));
      const double phase(static_cast<double>(sine->GetPhase()[site]));
      const double frequency(static_cast<double>(sine->GetFrequency()[site]));
      const double calcSampleRate(static_cast<double>(points) * frequency);
      if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
        if (sampleRate != calcSampleRate) {
          std::ostringstream stm;
          stm << "HCVI Extended Validation Warning:\n"
          << "SampleRate from VI.SetWaveformSampleRate is not the same as calculated sine waveform sample rate, the sine waveform sample rate is calculated by samples * frequency" 
          << "Pin: " << pinItr->GetPinName() << "\n" 
          << "Waveform: " << wfInfo->wfName << "\n" 
          << "Frequency: " << frequency << "\n" 
          << "Samples: " << points << "\n" 
          << "Calcluated SampleRate: " << calcSampleRate << "\n" 
          << "SampleRate: " << sampleRate << "\n";
          getFlowInfo(stm);
          UTL_ReportWarning(stm.str().c_str());
        }
      }
      sampleRate = calcSampleRate;
      isExpandedSineWaveform = wfInfo ? !wfInfo->activeBlockMap.empty() : false;
      if (isExpandedSineWaveform) {
        const WaveformMemoryManager::BlockId id(wfInfo->findBlockId(rsrcItem));
        const WaveformMemoryManager::Block &block(wfMemMgrTable[rsrcItem].getBlock(id));
        startLevel = block.begin;
        endLevel = startLevel + block.size - 1;
        stepSize = 1;
        hwWFTypeVal = 2; // treat as arbitrary waveform
      }
      else {
        startLevel = static_cast<unsigned>(static_cast<int>(phase * HCVI_WF_SINE_TABLE_SIZE / (2 * M_PI)));
        endLevel = HCVI_WF_SINE_TABLE_SIZE - 1; // the index is zero based
        stepSize = HCVI_WF_SINE_TABLE_SIZE / points;
        amplitude = static_cast<double>(sine->GetAmplitude()[site]);
        hwWFTypeVal = 1;
      }
    }
    else {
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), "Unsupported Waveform type (HCVI/HCVI_PR_WAVEFORM_PREPARE)",
                  NO_SITES, IntS(wfType), __FILE__, __LINE__);
      retState += false;
    }

    if (isFirstChangedPiter) {
      scalarPrepareWfSampleRate = sampleRate;
      scalarPrepareWfLoopCnt = loopCnt;
      scalarPrepareWfPoints = points;
      scalarPrepareWfForceType = waveformForceType;
      scalarPrepareWfIsRangeSetByUser = isRangeSetByUser;
      scalarExpandedSineWaveform = isExpandedSineWaveform;
      scalarPrepareWfRange = waveformRange;
      scalarPrepareWfStartLevel = startLevel;
      scalarPrepareWfEndLevel = endLevel;
      scalarPrepareWfStepSize = stepSize;
      scalarPrepareWfAmplitude = amplitude;
      scalarPrepareWfHwWFTypeVal = hwWFTypeVal;
      isFirstChangedPiter = !isFirstChangedPiter;
    }
    else if (isPrepareWaveformScalar) {
      if (  // Check most likely things to be different before things least likely to be different
        (startLevel != scalarPrepareWfStartLevel) ||
        (endLevel != scalarPrepareWfEndLevel) ||
        (points != scalarPrepareWfPoints) ||
        (stepSize != scalarPrepareWfStepSize) ||
        (sampleRate != scalarPrepareWfSampleRate) ||
        (amplitude != scalarPrepareWfAmplitude) ||
        (loopCnt != scalarPrepareWfLoopCnt) ||
        (waveformForceType != scalarPrepareWfForceType) ||
        (hwWFTypeVal != scalarPrepareWfHwWFTypeVal) ||
        (isRangeSetByUser != scalarPrepareWfIsRangeSetByUser) ||
        (isExpandedSineWaveform != scalarExpandedSineWaveform) ||
        (waveformRange != scalarPrepareWfRange)) {
        isPrepareWaveformScalar = false;
      }
    }

    // check the waveform status to make sure it has been loaded before start
    if (waveform->GetStatus(pinItr->GetPgid(), pinItr->GetSite()) < UTL_WAVEFORM_STATUS_LOADED) {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "To prepare a waveform, it must be loaded first.",
              pinItr->GetSite(), UTL_VOID, __FILE__, __LINE__);
      retState += false;
      continue;
    }

    // glitch protection on the selected waveforms associated with the pins
    if (busyRsrcs.hasIntersect(rsrcItem)) {
      if (numGlitchError) {
        glitchPinStr += ", ";   // separate existing message
      }
      glitchPinStr += rsrcItem.getName().c_str();
      ++numGlitchError;
    }

    // validate forceType
    if (prForceType->GetCache(instance) != waveformForceType) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Waveform force type is different from the pin force type.",
                      *pinItr,
                      "Waveform force type", VIForceTypeS(waveformForceType),
                      "Pin force type"     , VIForceTypeS(prForceType->GetCache(instance)),
                      __FILE__, __LINE__);
      retState += false;
      isSameForceType = false;
    }
    // validate range
    if (isSameForceType && (UTL_WAVEFORM_TYPE_RAMP == wfType || UTL_WAVEFORM_TYPE_TRIANGLE == wfType)) { // no need to check the range if the pin force type and waveform force type are different
      const double minSample = std::min(startLevel, endLevel);
      const double maxSample = std::max(startLevel, endLevel);
      const double absMaxSample = std::max(fabs(startLevel), fabs(endLevel));

      if (VI_FORCE_I == waveformForceType) {
        const HwIRangeInfo irange(prForceIRange->GetCache(instance), gangMultiplier);
        const HwIRangeInfo wfIrange(waveformRange, gangMultiplier);
        if (isRangeSetByUser && wfIrange.getGangRange() != irange.getGangRange()) {
          UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                          "Waveform range is different from the force current range.",
                          *pinItr,
                          "Waveform range", addUnitForVIvalue(wfIrange.getGangRange(),  "A"),
                          "Force range"   , addUnitForVIvalue(irange.getGangRange()  ,  "A"),
                          __FILE__, __LINE__);
          retState += false;
        }
        if (absMaxSample > irange.getGangRange() ) {
          UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                          "The magnitude of the waveform data is out of force current range.",
                          *pinItr,
                          "Minimum waveform value", addUnitForVIvalue(minSample,  "A"),
                          "Maximum waveform value", addUnitForVIvalue(maxSample,  "A"),
                          "Force current range"   , addUnitForVIvalue(irange.getGangRange(), "A"),
                          __FILE__, __LINE__);
          retState += false;
        }
      }
      else {
        const HwFVRangeInfo vrange(prForceVRange->GetCache(instance));
        const HwMVRangeInfo mvrange(prMeasureVRange->GetCache(instance));
        const HwFVRangeInfo wfVrange(waveformRange);
        if (isRangeSetByUser && wfVrange.getRange() != vrange.getRange()) {
          UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                          "Waveform range is different from the force voltage range.",
                          *pinItr,
                          "Waveform range", addUnitForVIvalue(wfVrange.getRange(),  "V"),
                          "Force range",    addUnitForVIvalue(vrange.getRange()  ,  "V"),
                          __FILE__, __LINE__);
          retState += false;
        }
        if (absMaxSample > vrange.getRange() ) {
          UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                          "The magnitude of the waveform data is out of force voltage range.",
                          *pinItr,
                          "Minimum waveform value", addUnitForVIvalue(minSample,  "V"),
                          "Maximum waveform value", addUnitForVIvalue(maxSample,  "V"),
                          "Force voltage range"   , addUnitForVIvalue(vrange.getRange(),  "V"),
                          __FILE__, __LINE__);
          retState += false;
        }
      }
    }
    else if (isSameForceType && UTL_WAVEFORM_TYPE_ARBITRARY == wfType) {
      const WaveformManager::WaveformInfo* wfInfo = WaveformManager::getInstance().getWfInfo(waveform);
      if (wfInfo->wfRangeM[site] != waveform->GetRange()[site]) {
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
                          "Cannot prepare the waveform because the waveform range has changed since being loaded",
                          *pinItr,
                          "Current Range", waveform->GetRange()[site],
                          "Loaded Range", wfInfo->wfRangeM[site],
                          __FILE__, __LINE__);
          retState += false;
        }
    }

    // validate waveform attributes
    if ((UTL_WAVEFORM_TYPE_SINE != wfType) && (sampleRate < minSampleRate || sampleRate >  maxSampleRate)) { // the sample rate of sine waveform is always calculated from frequency and points even it's provided by user
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                      "Waveform SampleRate out of range.",
                      *pinItr,
                      "SampleRate"        , FloatS(sampleRate),
                      "Minimum SampleRate", FloatS(minSampleRate),
                      "Maximum SampleRate", FloatS(maxSampleRate),
                      __FILE__, __LINE__);
      retState += false;
    }
    if (loopCnt >  maxLoopCount) { // loopCnt is unsigned value
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                      "Waveform loop count out of range.",
                      *pinItr,
                      "Loop count"        , FloatS(loopCnt),
                      "Minimum Loop count", FloatS(minLoopCount),
                      "Maximum Loop count", FloatS(maxLoopCount),
                      __FILE__, __LINE__);
      retState += false;
    }

    if (UTL_WAVEFORM_TYPE_RAMP == wfType || UTL_WAVEFORM_TYPE_TRIANGLE == wfType) {
      const double minSample = std::min(startLevel, endLevel);
      const double maxSample = std::max(startLevel, endLevel);
      double absMaxSample = std::max(fabs(minSample), fabs(maxSample));
      // validate the max step size
      if (isSameForceType) {
        const double stepLSB = getWaveformStepLSB(waveformForceType,
                                                  VI_FORCE_I == waveformForceType ? prForceIRange->GetCache(instance) / gangMultiplier : prForceVRange->GetCache(instance));
        const long steps = lround(stepSize / gangMultiplier / stepLSB);
        if (steps > INT_MAX || steps < INT_MIN) { // 32bits AWG_STEP_SZ
          UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                          "Defined waveform step size exceeds hardware capability.",
                          *pinItr,
                          "User step size"   , FloatS(stepSize),
                          "Maximum step size", FloatS(INT_MAX * stepLSB),
                          "Minimum step size", FloatS(INT_MIN * stepLSB),
                          __FILE__, __LINE__);
          retState += false;
        }
        // validate the difference between start and stop level cannot be less than 1 lsb
        if (VI_FORCE_I == waveformForceType) {
          const double startEndLSB   = getWaveformLSB(waveformForceType, prForceIRange->GetCache(instance)); //START and END has same LSB
          const unsigned startRegVal = encodeAwgVal(rsrcItem,
                                                    startLevel / gangMultiplier,
                                                    startEndLSB,
                                                    AWG_START_VAL,
                                                    AWG_START_VAL_OFFSET,
                                                    prForceIRange->GetCache(instance),
                                                    false);
          const unsigned endRegVal   = encodeAwgVal(rsrcItem,
                                                    endLevel / gangMultiplier,
                                                    startEndLSB,
                                                    AWG_END_VAL,
                                                    AWG_END_VAL_OFFSET,
                                                    prForceIRange->GetCache(instance),
                                                    false);

          const HwIRangeInfo irange (prForceIRange->GetCache(instance), gangMultiplier);
          if (absMaxSample <= irange.getGangRange() && // skip this validate if max sample greater than irange, because the hwVal of startLevel and endLevel may be overflow of the register bit field
              startRegVal == endRegVal) {
              UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                              "The difference between start level and stop(or peak) level cannot be less than 1 lsb.",
                              *pinItr,
                              "Start level",        addUnitForVIvalue(startLevel, "A"),
                              "Stop or peak level", addUnitForVIvalue(endLevel,   "A"),
                              "Lsb value",          FloatS(startEndLSB),
                              __FILE__, __LINE__);
              retState += false;
          }
        }
        else { //VI_FORCE_V == waveformForceType
          const double startEndLSB   = getWaveformLSB(waveformForceType, prForceVRange->GetCache(instance)); //START and END has same LSB
          const unsigned startRegVal = encodeAwgVal(rsrcItem,
                                                    startLevel,
                                                    startEndLSB,
                                                    AWG_START_VAL,
                                                    AWG_START_VAL_OFFSET,
                                                    prForceVRange->GetCache(instance),
                                                    true);
          const unsigned endRegVal   = encodeAwgVal(rsrcItem,
                                                    endLevel,
                                                    startEndLSB,
                                                    AWG_END_VAL,
                                                    AWG_END_VAL_OFFSET,
                                                    prForceVRange->GetCache(instance),
                                                    true);

          const HwFVRangeInfo vrange (prForceVRange->GetCache(instance));
          if (absMaxSample <= vrange.getRange() && // skip this validate if max sample greater than vrange, because the hwVal of startLevel and endLevel may be overflow of the register bit field
            startRegVal == endRegVal) {
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                            "The difference between start level and stop(or peak) level cannot be less than 1 lsb.",
                            *pinItr,
                            "Start level",        addUnitForVIvalue(startLevel, "V"),
                            "Stop or peak level", addUnitForVIvalue(endLevel  , "V"),
                            "Lsb value",          FloatS(startEndLSB),
                            __FILE__, __LINE__);
            retState += false;
          }
        }
      }

      // validate start/end level with range
      const double iMin = -waveformRange * gangMultiplier; // the gangMultiplier will be 1 in VI_FORCE_V type
      const double iMax =  waveformRange * gangMultiplier;
      if (minSample < iMin || maxSample > iMax) {
       const StringS unit(VI_FORCE_I == waveformForceType ? "A" : "V");
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Waveform data is out of range",
                        *pinItr,
                        "Minimum waveform value", addUnitForVIvalue(minSample,  unit),
                        "Maximum waveform value", addUnitForVIvalue(maxSample,  unit),
                        "Minimum constraint"    , addUnitForVIvalue(iMin,       unit),
                        "Maximum constraint"    , addUnitForVIvalue(iMax,       unit),
                        __FILE__, __LINE__);
        retState += false;
      }                         
    }


    //validate rails
    const WaveformManager::WaveformInfo* wfInfo = WaveformManager::getInstance().getWfInfo(waveform);
    double minSample(0.0), maxSample(0.0), absMaxSample(0.0);
    getSiteMinAndMaxSample(waveform,site, wfInfo->wfData, minSample, maxSample, absMaxSample);

    if (!prRailsAutoEnabled->GetCache(instance)) { //manual rails
      const double vRailMin = prVrailMin->GetCache(instance);
      const double vRailMax = prVrailMax->GetCache(instance);

      if (waveformForceType == VI_FORCE_V) {
        if ((minSample < vRailMin) || (maxSample > vRailMax)) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Waveform data is out of rails range.",
                        *pinItr,
                        "Minimum waveform value", addUnitForVIvalue(minSample, "V"),
                        "Maximum waveform value", addUnitForVIvalue(maxSample, "V"),
                        "Minimum rail", addUnitForVIvalue(vRailMin, "V"),
                        "Maximum rail", addUnitForVIvalue(vRailMax, "V"),
                        __FILE__, __LINE__);
          retState += false;
        }
      }
      else { //waveformForceType == VI_FORCE_I
        if (absMaxSample > rangesFI[FI_RANGE_5A].dval * gangMultiplier) { //check for 30A rails
          retState += check30AmodeAvailable(pinItr, prConnectSetup, prRailsMode);
        }

        //clampV rail range check is already handled in setVClamps
      }
    }
    else { //auto rails - validate against future rails here
      double minRailBal, maxRailBal;
      double minRailPos, maxRailPos;
      double minRailNeg, maxRailNeg;
      prRailsVBal->GetConstraints(minRailBal, maxRailBal);
      prRailsVPos->GetConstraints(minRailPos, maxRailPos);
      prRailsVNeg->GetConstraints(minRailNeg, maxRailNeg);

      if (waveformForceType == VI_FORCE_V) {
        if (!(minSample >= minRailBal && maxSample <= maxRailBal) &&
            !(minSample >= minRailPos && maxSample <= maxRailPos) &&
            !(minSample >= minRailNeg && maxSample <= maxRailNeg)) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "Waveform data is out of all valid rails ranges, the waveform data should be within one of the rails ranges",
                          *pinItr,
                          {{"Minimum waveform value", addUnitForVIvalue(minSample, "V")},
                           {"Maximum waveform value", addUnitForVIvalue(maxSample, "V")},
                           {"Positive rails range", StringS(std::string(std::to_string(minRailPos) + "V to " + std::to_string(maxRailPos) + "V").c_str())},
                           {"Balance rails range", StringS(std::string(std::to_string(minRailBal) + "V to " + std::to_string(maxRailBal) + "V").c_str())},
                           {"Negative rails range", StringS(std::string(std::to_string(minRailNeg) + "V to " + std::to_string(maxRailNeg) + "V").c_str())}},
                          __FILE__, __LINE__);
          retState += false;
        }
      }
      else { //Auto-rails and VI_FORCE_I
        //Current behaviour: User need to explicitly set the mode to HighCurrent Mode
        //TODO: Check in future if HighCurrent Mode can be part of auto-rails
        if (absMaxSample > rangesFI[FI_RANGE_5A].dval * gangMultiplier) {
           UTL_ReportError (UTL_ERR_INVALID_SETUP, 
                        "Waveform data required HighCurrent Rail",
                        *pinItr,
                        "Minimum waveform value", addUnitForVIvalue(minSample, "A"),
                        "Maximum waveform value", addUnitForVIvalue(maxSample, "A"),
                        __FILE__, __LINE__);
          retState += false;
        }

        //clampV rail range check is already handled in setVClamps
      }
    }

    //check ganging configuration must be same between load and prepare if extended 
    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
      auto getConfigValue = [] (const ChannelConfigMap &configMap, int channelIndex) -> int {
        ChannelConfigMap::const_iterator configItr = configMap.find(channelIndex);

        return (configItr != configMap.end()) ? configItr->second : 0; // 0 means the configMap in waveform load is not created or messed up.
      };

      const WaveformManager::WaveformInfo* wfInfo = WaveformManager::getInstance().getWfInfo(waveform);
      const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_HCVI);
      const int loadGang = getConfigValue(wfInfo->loadGangMap, channelIndex);
      const int prepareGang = ChannelGangMgr::getReference().getGangMultiplier(rsrcItem);

      if (loadGang != prepareGang) {
        const utl_PinSRec& pinSRec(*pinItr);
        std::ostringstream stm;
        stm << "PHX_HCVI: VI.PrepareWaveform(), the ganging configuration are not consistent between VI.LoadWaveform() and VI.PrepareWaveform(), the ganging configuration shall be the same:\n"
          "Pin:" << pinItr->GetPinName() << ", Site:" << pinSRec.GetSite() << ", Resource:" << pinSRec.GetResourceName() << "\n"
          "load {Gang}, {" << loadGang << " }" << "\n"
          "prepare {Gang}, {" << prepareGang << " }" ;
        UTL_ReportExtValidationWarning(stm.str().c_str());
      }
    }
  } // end of pins loop

  // collect all the busy or armed pins and report an error
  if (numGlitchError) {
    UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                    "Cannot prepare a waveform while the waveform is armed or busy.",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Busy pin resources", glitchPinStr,
                    __FILE__, __LINE__);
    retState += false;
  }

  return retState.isNoError();
}

void HCVI_PR_WAVEFORM_PREPARE::Write(utl_IPinML const &pins, int const &value)
{
  Profiler p ("HCVI_PR_WAVEFORM_PREPARE::Write");

  Cosmos::BitMask usedChannels;
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  std::vector<UTL_DSP_WAVEFORM*> scannedMap;
  utl_IPinMLIter pinItr;
  unsigned int hwWFTypeVal(AWG_CSR_TR_ERR);
  double sampleRate(prWfSrate->GetInitValue());
  unsigned loopCnt(prWfLoop->GetInitValue());
  unsigned points(prWfSpoint->GetInitValue());
  VIForceTypeS waveformForceType(VI_FORCE_V);
  bool isForceV(false);
  bool isRangeSetByUser(false);
  bool isExpandedSineWaveform(false);
  double waveformRange(0.0);
  double startLevel(0.0);
  double endLevel(0.0);
  double stepSize(0.0);
  double amplitude(0.0);

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const int instance = pinItr->GetInstance();
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_HCVI);
    auto mapItr = instWFMap.find(instance);
    if (mapItr == instWFMap.end()) continue;
    const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();
    const int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(rsrcItem);
    const SITE site = static_cast<SITE>(pinItr->GetSite());
    UTL_DSP_WAVEFORM* waveform = mapItr->second;
    UTL_WAVEFORM_TYPE wfType = waveform->GetType();
    if (!usedChannels[channelIndex]) {
      usedChannels += channelIndex;
    }
    else {
      // update the waveform status to the prepared state for all the instances for the same channel too
      waveform->SetStatus(pinItr->GetPgid(), site, UTL_WAVEFORM_STATUS::UTL_WAVEFORM_STATUS_PREPARED);
      continue; // skip 
    }

    if (isPrepareWaveformScalar) {
      sampleRate = scalarPrepareWfSampleRate;
      loopCnt = scalarPrepareWfLoopCnt;
      points = scalarPrepareWfPoints;
      waveformForceType = scalarPrepareWfForceType;
      isForceV = (VI_FORCE_V == waveformForceType);
      isRangeSetByUser = scalarPrepareWfIsRangeSetByUser;
      isExpandedSineWaveform = scalarExpandedSineWaveform;
      waveformRange = scalarPrepareWfRange;
      startLevel = scalarPrepareWfStartLevel;
      endLevel = scalarPrepareWfEndLevel;
      stepSize = scalarPrepareWfStepSize;
      amplitude = scalarPrepareWfAmplitude;
      hwWFTypeVal = scalarPrepareWfHwWFTypeVal;
    } else {
      sampleRate = 0.0 == waveform->GetSampleRate()[site] ? prWfSrate->GetInitValue() : static_cast<double>(waveform->GetSampleRate()[site]);
      loopCnt = waveform->GetLoopCount()[site];
      points = waveform->GetPoints()[site];
      waveformForceType = waveform->GetForceType();
      isForceV = (VI_FORCE_V == waveformForceType);
      isRangeSetByUser = waveform->GetIsRangeSetByUser();
      waveformRange = UTL_VOID != waveform->GetRange()[site] ? static_cast<double>(waveform->GetRange()[site]) :
                      !isForceV                              ? prForceIRange->GetInitValue()      : prForceVRange->GetInitValue();
      if (UTL_WAVEFORM_TYPE_RAMP == wfType) {
        const UTL_DSP_RAMP_WAVEFORM *rampWave(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *> (waveform));
        startLevel = rampWave->GetStartLevel()[site];
        endLevel = rampWave->GetStopLevel()[site];
        hwWFTypeVal = 0;
        if (isForceV)
          stepSize = (endLevel - startLevel) / (points - 1);
        else
          stepSize = ((endLevel / gangFactor) - (startLevel / gangFactor)) / (points - 1);
      }
      else if (UTL_WAVEFORM_TYPE_TRIANGLE == wfType) {
        const UTL_DSP_TRIANGLE_WAVEFORM *triangleWave(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const *> (waveform));
        startLevel = triangleWave->GetStartLevel()[site];
        endLevel = triangleWave->GetPeakLevel()[site];
        if (isForceV) {
          stepSize = (endLevel - startLevel) / (points >> 1);
        }
        else {
          stepSize = ((endLevel / gangFactor) - (startLevel / gangFactor)) / (points >> 1);
        }
        hwWFTypeVal = 3;
      }
      else if (UTL_WAVEFORM_TYPE_SINE == wfType) {
        const UTL_DSP_SINE_WAVEFORM *sine(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *> (waveform));
        const double offset(static_cast<double>(sine->GetOffset()[site]));
        const WaveformManager::WaveformInfo* wfData(WaveformManager::getInstance().getWfInfo(waveform));
        isExpandedSineWaveform = wfData ? !wfData->activeBlockMap.empty() : false;
        if (offset != 0.0 || isExpandedSineWaveform) {
          const WaveformMemoryManager::BlockId id(wfData->findBlockId(rsrcItem));
          const WaveformMemoryManager::Block &block(wfMemMgrTable[rsrcItem].getBlock(id));
          startLevel = block.begin;
          endLevel = startLevel + block.size - 1;
          stepSize = 1;
          hwWFTypeVal = 2; // treat as arbitrary waveform
        }
        else {
          const double phase(static_cast<double>(sine->GetPhase()[site]));
          const double frequency(static_cast<double>(sine->GetFrequency()[site]));
          sampleRate = frequency * points;
          amplitude = static_cast<double>(sine->GetAmplitude()[site]);
          startLevel = static_cast<unsigned>(static_cast<int>(phase * HCVI_WF_SINE_TABLE_SIZE / (2 * M_PI)));
          endLevel = HCVI_WF_SINE_TABLE_SIZE - 1; // the index is zero based
          stepSize = HCVI_WF_SINE_TABLE_SIZE / points;
          hwWFTypeVal = 1;
        }
      }
      else if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType) {
        // startLevel = memory block start, endLevel = memory block end
        WaveformMemoryManager &chMemMgr(wfMemMgrTable[rsrcItem]);
        const WaveformManager::WaveformInfo* wfInfo = WaveformManager::getInstance().getWfInfo(waveform);
        const WaveformMemoryManager::BlockId blockId = wfInfo->findBlockId(rsrcItem);
        const WaveformMemoryManager::Block &block(chMemMgr.getBlock(blockId));

        if (waveform->GetIsSelectionUsed()) {
          startLevel = block.begin + waveform->GetSelectionStartOffset()[site];
          endLevel = startLevel + waveform->GetSelectionCount()[site] - 1;
          points = waveform->GetSelectionCount()[site];
        }
        else {
          startLevel = block.begin;
          endLevel = startLevel + block.size - 1;
        }
        hwWFTypeVal = 2;
        stepSize = 1;
      }
    }

    //TODO: update max/min level if the selection offset/count is used for GDT

    const bool startTrig (CONNECT_ON == prSourceTriggerStatusStart->GetCache(instance));
    const bool stepTrig  (CONNECT_ON == prSourceTriggerStatusStep->GetCache(instance));
    const int disconnectedSyncLine = prSourceTrigSyncrefLineStart->GetInitValue();

    const int syncRefLine(startTrig ? prSourceTrigSyncrefLineStart->GetCache(instance) :
                          stepTrig  ? prSourceTrigSyncrefLineStep->GetCache(instance)  : disconnectedSyncLine);
    const bool cpuTrig   (syncRefLine == disconnectedSyncLine);

    // Update rails if auto-rails is enabled and the waveform is VI_FORCE_V.
    // For VI_FORCE_I waveform, the rails depend on the clamp values, which are modified by setVClamps or ForceI calls.
    if (prRailsAutoEnabled->GetCache(instance) && waveformForceType == VI_FORCE_V) {
      const WaveformManager::WaveformInfo* wfInfo = WaveformManager::getInstance().getWfInfo(waveform);
      double minSample(0.0), maxSample(0.0), absMaxSample(0.0);
      getSiteMinAndMaxSample(waveform,site, wfInfo->wfData, minSample, maxSample, absMaxSample);
      prRailsVSetup->setPowerRails(rsrcItem, minSample, maxSample);
    }
    // write register
    // AWG_START
    // AWG_END
    // AWG_STEP_SZ
    // AWG_AMPL
    // AWG_NUM_POINTS
    // AWG_NUM_LOOPS
    // AWG_TRG_TIMER
    // AWG_CSR
    unsigned int awgStartReg(0);
    unsigned int awgEndReg(0);
    unsigned int awgStepSizeReg(0);
    unsigned int awgAmplReg(0);
    unsigned int awgNumPointsReg(0);
    unsigned int awgNumLoopsReg(0);
    unsigned int awgTrgTimerReg(0);
    unsigned int awgCsrReg(0);
    if (UTL_WAVEFORM_TYPE_RAMP == wfType || UTL_WAVEFORM_TYPE_TRIANGLE == wfType) {
      const double startEndLSB = getWaveformLSB(waveformForceType,
                                                !isForceV ? prForceIRange->GetCache(instance) / gangFactor : prForceVRange->GetCache(instance));
      const double stepLSB = getWaveformStepLSB(waveformForceType,
                                                !isForceV ? prForceIRange->GetCache(instance) / gangFactor : prForceVRange->GetCache(instance));
      // AWG_START --------------------------------------------------
      awgStartReg = encodeAwgVal(rsrcItem,
                          !isForceV ? startLevel / gangFactor : startLevel,
                          startEndLSB,
                          AWG_START_VAL,
                          AWG_START_VAL_OFFSET,
                          !isForceV ? prForceIRange->GetCache(instance) / gangFactor : prForceVRange->GetCache(instance),
                          isForceV );

      // AWG_END ----------------------------------------------------
      awgEndReg = encodeAwgVal(rsrcItem,
                          !isForceV ? endLevel / gangFactor : endLevel,
                          startEndLSB,
                          AWG_END_VAL,
                          AWG_END_VAL_OFFSET,
                          !isForceV ? prForceIRange->GetCache(instance) / gangFactor : prForceVRange->GetCache(instance),
                          isForceV );

      // AWG_STEP_SZ --------------------------------------------------
      awgStepSizeReg = encodeAwgVal(rsrcItem,
                          stepSize,
                          stepLSB,
                          AWG_STEP_SZ_VAL,
                          AWG_STEP_SZ_VAL_OFFSET,
                          !isForceV ? prForceIRange->GetCache(instance) / gangFactor : prForceVRange->GetCache(instance),
                          isForceV );

      // AWG_NUM_POINTS --------------------------------------------------
      awgNumPointsReg = AWG_NUM_POINTS_POINTS_WE | ( (UTL_WAVEFORM_TYPE_TRIANGLE == wfType ? points / 2 : points) << AWG_NUM_POINTS_POINTS_OFFSET);
    }
    else if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType || (UTL_WAVEFORM_TYPE_SINE == wfType)) {
      // AWG_START --------------------------------------------------
      awgStartReg = static_cast<unsigned>(startLevel);

      // AWG_END ----------------------------------------------------
      awgEndReg = static_cast<unsigned>(endLevel);

      // AWG_STEP_SZ
      awgStepSizeReg = static_cast<unsigned>(stepSize);

      // AWG_NUM_POINTS is ignored for arbitrary waveforms.
      if (UTL_WAVEFORM_TYPE_SINE == wfType) {
        awgNumPointsReg = AWG_NUM_POINTS_POINTS_WE | (points << AWG_NUM_POINTS_POINTS_OFFSET);
      }

      if (UTL_WAVEFORM_TYPE_SINE == wfType && !isExpandedSineWaveform) {
        // AWG_AMPL --------------------------------------------------
        constexpr unsigned fullBitFieldOfAmpl((1 + AWG_AMPL_VAL));
        const RangeInfo &rangeInfo(isForceV ? getHwRange(waveformRange, rangesFV) : getHwRange(waveformRange / gangFactor, rangesFI));
        const HCVICalData &calData(HCVICalData::reference(rsrcItem.getInstrInfo(), Core::InstrCal::READONLY_CAL));
        const Core::InstrCal::DArray &coeff(isForceV ? calData.dac.fv : calData.dac.fi);
        const Cosmos::ConstArrayOfDouble &calCoeff(calData.useDefaults[isForceV ? HCVICalData::HCVI_FV : HCVICalData::HCVI_FI] ? coeff.getDefault() : coeff.getElement()[rangeInfo.calIdx][rsrcItem2RelativeChannel(rsrcItem)].getDArray());
        const double calAmplitude(calCoeff[Core::InstrCal::COEFF_C0] + calCoeff[Core::InstrCal::COEFF_C1] * amplitude);
        const double scaledAmplitude = [&] () {
          const int multiplier(isForceV ? 1 : gangFactor);
          return (calAmplitude / multiplier / rangeInfo.fullScale * fullBitFieldOfAmpl);
        } ();
        awgAmplReg = scaledAmplitude < 1 ? 1 : // there is no zero amplitude, minimum is 1
                     scaledAmplitude > AWG_AMPL_VAL ? 0 : // 0 means full scall
                     static_cast<unsigned>(static_cast<int>(scaledAmplitude));
        awgAmplReg = (awgAmplReg & AWG_AMPL_VAL) << AWG_AMPL_VAL_OFFSET;
      }
    }

    // AWG_NUM_LOOPS --------------------------------------------------
    if (loopCnt) { // ignore AWG_NUM_LOOPS if AWG_CSR.NUM_LOOPS_EN = 0
      awgNumLoopsReg = AWG_NUM_LOOPS_LOOPS_WE | (loopCnt << AWG_NUM_LOOPS_LOOPS_OFFSET);
    }

    // AWG_TRG_TIMER ----------------------------------------------
    // formula: hwVal = round(((1 / sampleRate) - 4us) / 10e-9)
    if (!stepTrig) { // external step trigger does not use internal timer
      awgTrgTimerReg = AWG_TRG_TIMER_VAL_WE | ((unsigned int)round(((1 / sampleRate) - AWG_TRG_TIMER_VAL_MIN) / AWG_TRG_TIMER_VAL_LSB) << AWG_TRG_TIMER_VAL_OFFSET);
    }

    // AWG_CSR ----------------------------------------------------
    // AWG_CSR.TR_ERR errors are cleared by writing 3
    constexpr unsigned AwgTrClr = 3;
    awgCsrReg = AwgTrClr << AWG_CSR_TR_ERR_OFFSET;
    // AWG_CSR.NUM_LOOPS_EN
    awgCsrReg += AWG_CSR_NUM_LOOPS_EN_WE | ((loopCnt ? 1 : 0) << AWG_CSR_NUM_LOOPS_EN_OFFSET);
    // AWG_CSR.TYPE
    awgCsrReg += AWG_CSR_TYPE_WE | (hwWFTypeVal << AWG_CSR_TYPE_OFFSET);
    // AWG_CSR.TR_SRC
    awgCsrReg += AWG_CSR_TR_SRC_WE | ((cpuTrig   ? AWG_CSR_TR_SRC_RESET : // cpu trigger
                                    startTrig ? 1                    : // start
                                                2                    ) // step
                                  << AWG_CSR_TR_SRC_OFFSET          );
    // AWG_CSR.TR
    awgCsrReg += AWG_CSR_TR_WE | ((cpuTrig ? AWG_CSR_TR_RESET : syncRefLine) << AWG_CSR_TR_OFFSET);

    Core::Resource rsrc(rsrcItem);
    if (ChannelGangMgr::getReference().isGanged(rsrcItem) && !isForceV) {
      ChannelGangMgr::getReference().expandRsrc(rsrc, rsrcItem);
    }
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      reg.setResource(rItr.getFirstResourceItem());
      reg.write(AWG_START, awgStartReg);
      reg.write(AWG_END, awgEndReg);
      reg.write(AWG_STEP_SZ, awgStepSizeReg);
      reg.write(AWG_NUM_POINTS, awgNumPointsReg);
      reg.write(AWG_AMPL, awgAmplReg);
      reg.write(AWG_NUM_LOOPS, awgNumLoopsReg);
      reg.write(AWG_TRG_TIMER, awgTrgTimerReg);
      reg.write(AWG_CSR, awgCsrReg);
    }

    // update caches
    if (isRangeSetByUser) {
      if (VI_FORCE_I == waveformForceType) {
        const HwIRangeInfo irangeInfo(waveformRange, gangFactor);
        prWfRange->SetCache(instance, irangeInfo.getGangRange());
      }
      else {
        const HwFVRangeInfo vrangeInfo(waveformRange);
        prWfRange->SetCache(instance, vrangeInfo.getRange());
      }
    }
    else {
      prWfRange->SetCache(instance, VI_FORCE_I == waveformForceType ? prForceIRange->GetCache(instance): prForceVRange->GetCache(instance));
    }
    prWfLoop->SetCache(instance, loopCnt);
    prWfSpoint->SetCache(instance, points);
    prWfSrate->SetCache(instance, sampleRate);
    // update the waveform status to the prepared state
    waveform->SetStatus(pinItr->GetPgid(), site, UTL_WAVEFORM_STATUS::UTL_WAVEFORM_STATUS_PREPARED);
    // this method needs to set the cache prPreparedSourceTriggerType and prPreparedSourceTriggerSyncLine so WAVEFORM_START can validate
    // prSourceTriggerStatusStart or prSourceTriggerStatusStep and prSourceTrigSyncrefLineStart or prSourceTrigSyncrefLineStep have not changed since being prepared.
    prPreparedSourceTriggerType->SetCache(instance, cpuTrig   ? prPreparedSourceTriggerType->GetInitValue() :
                                                    startTrig ? VI_TRIGGER_START                            : VI_TRIGGER_STEP   );
    prPreparedSourceTriggerSyncLine->SetCache(instance, syncRefLine);

    //Cache the current rails locally to detect any changes after preparation
    prWaveformVrailMin->SetCache(instance, prVrailMin->GetCache(instance));
    prWaveformVrailMax->SetCache(instance, prVrailMax->GetCache(instance));

    // record the prepared waveforms associated with the pins
    WaveformManager::getInstance().prepare(rsrcItem, waveform);
  } // end of pins loop
}

void HCVI_PR_WAVEFORM_PREPARE::setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                                             HCVI_PR_FLOAT_MUX_PM1D const *lprForceIRange,
                                             HCVI_PR_FLOAT_MUX_PM1D const *lprForceVRange,
                                             HCVI_PR_FLOAT_MUX_PM1D const *lprMeasureVRange,
                                             HCVI_PR_FORCE_TYPE const *lprForceType,
                                             HCVI_PR_UNSIGNED_MUX_PM1D *lprWfLoop,
                                             HCVI_PR_UNSIGNED_MUX_PM1D *lprWfSpoint,
                                             HCVI_PR_FLOAT_MUX_PM1D *lprWfSrate,
                                             HCVI_PR_WAVEFORM_RANGE *lprWfRange,
                                             HCVI_PR_TRIGGER_STATUS const *lprSourceTriggerStatusStart,
                                             HCVI_PR_TRIGGER_STATUS const *lprSourceTriggerStatusStep,
                                             UTL_PROPERTY_STRING_MUX_PM1D const *lprSourceTriggerSyncrefStart,
                                             UTL_PROPERTY_STRING_MUX_PM1D const *lprSourceTriggerSyncrefStep,
                                             UTL_PROPERTY_INT_MUX_PM1D const *lprSourceTrigSyncrefLineStart,
                                             UTL_PROPERTY_INT_MUX_PM1D const *lprSourceTrigSyncrefLineStep,
                                             UTL_PROPERTY_ENUM_MUX_PM1D<VI_TRIGGER_TYPE> *lprPreparedSourceTriggerType,
                                             UTL_PROPERTY_INT_MUX_PM1D *lprPreparedSourceTriggerSyncLine,
                                             HCVI_PR_CONNECT_SETUP const *lprConnectSetup,
                                             HCVI_PR_RAILS_MODE const *lprRailsMode,
                                             UTL_PROPERTY_BOOL_MUX_PM1D const *lprRailsAutoEnabled,
                                             HCVI_PR_FLOAT_MUX_PM1D const *lprVrailMin,
                                             HCVI_PR_FLOAT_MUX_PM1D const *lprVrailMax,
                                             HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVBal,
                                             HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVPos,
                                             HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVNeg,
                                             HCVI_PR_RAILSV_SETUP *lprRailsVSetup,
                                             HCVI_PR_FLOAT_MUX_PM1D *lprWaveformVrailMin,
                                             HCVI_PR_FLOAT_MUX_PM1D *lprWaveformVrailMax)
{
  prMgr = lprMgr;
  prForceIRange = lprForceIRange;
  prForceVRange = lprForceVRange;
  prMeasureVRange = lprMeasureVRange;
  prForceType = lprForceType;
  prWfLoop = lprWfLoop;
  prWfSpoint = lprWfSpoint;
  prWfSrate = lprWfSrate;
  prWfRange = lprWfRange;
  prSourceTriggerStatusStart = lprSourceTriggerStatusStart;
  prSourceTriggerStatusStep = lprSourceTriggerStatusStep;
  prSourceTriggerSyncrefStart = lprSourceTriggerSyncrefStart;
  prSourceTriggerSyncrefStep = lprSourceTriggerSyncrefStep;
  prSourceTrigSyncrefLineStart = lprSourceTrigSyncrefLineStart;
  prSourceTrigSyncrefLineStep = lprSourceTrigSyncrefLineStep;
  prPreparedSourceTriggerType = lprPreparedSourceTriggerType;
  prPreparedSourceTriggerSyncLine = lprPreparedSourceTriggerSyncLine;
  prConnectSetup = lprConnectSetup;
  prRailsMode = lprRailsMode;
  prRailsAutoEnabled = lprRailsAutoEnabled;
  prVrailMin = lprVrailMin;
  prVrailMax = lprVrailMax;
  prRailsVBal = lprRailsVBal;
  prRailsVPos = lprRailsVPos;
  prRailsVNeg = lprRailsVNeg;
  prRailsVSetup = lprRailsVSetup;
  prWaveformVrailMin = lprWaveformVrailMin;
  prWaveformVrailMax = lprWaveformVrailMax;
}

HCVI_PR_WAVEFORM_START::HCVI_PR_WAVEFORM_START(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_INT_PINML(propertyId, description)
{
    // Intentionally left blank
}

void HCVI_PR_WAVEFORM_START::setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                                           HCVI_PR_FORCE_TYPE const* lprForceType,
                                           HCVI_PR_WAVEFORM_RANGE const *lprWfRange,
                                           HCVI_PR_FLOAT_MUX_PM1D const *lprForceVRange,
                                           HCVI_PR_FLOAT_MUX_PM1D const *lprForceIRange,
                                           UTL_PROPERTY_ENUM_MUX_PM1D<VI_TRIGGER_TYPE> const *lprPreparedSourceTriggerType,
                                           UTL_PROPERTY_INT_MUX_PM1D const *lprPreparedSourceSyncLine,
                                           HCVI_PR_TRIGGER_STATUS const *lprSourceTriggerStatusStart,
                                           HCVI_PR_TRIGGER_STATUS const *lprSourceTriggerStatusStep,
                                           UTL_PROPERTY_INT_MUX_PM1D const *lprSourceTriggerSyncrefLineStart,
                                           UTL_PROPERTY_INT_MUX_PM1D const *lprSourceTriggerSyncrefLineStep,
                                           HCVI_PR_GATE_STATE const *lprGateState,
                                           HCVI_PR_HS_CONNECT_MODE const *lprHSConnectMode,
                                           HCVI_PR_FLOAT_MUX_PM1D *lprForceI,
                                           HCVI_PR_FLOAT_MUX_PM1D *lprForceV,
                                           HCVI_PR_FLOAT_MUX_PM1D const *lprVrailMin,
                                           HCVI_PR_FLOAT_MUX_PM1D const *lprVrailMax,
                                           HCVI_PR_FLOAT_MUX_PM1D const *lprWaveformVrailMin,
                                           HCVI_PR_FLOAT_MUX_PM1D const *lprWaveformVrailMax)
{
  prMgr = lprMgr;
  prForceType = lprForceType;
  prWfRange = lprWfRange;
  prForceVRange = lprForceVRange;
  prForceIRange = lprForceIRange;
  prPreparedSourceTriggerType = lprPreparedSourceTriggerType;
  prPreparedSourceSyncLine = lprPreparedSourceSyncLine;
  prSourceTriggerStatusStart = lprSourceTriggerStatusStart;
  prSourceTriggerStatusStep = lprSourceTriggerStatusStep;
  prSourceTriggerSyncrefLineStart = lprSourceTriggerSyncrefLineStart;
  prSourceTriggerSyncrefLineStep = lprSourceTriggerSyncrefLineStep;
  prGateState = lprGateState;
  prHSConnectMode = lprHSConnectMode;
  prForceI = lprForceI;
  prForceV = lprForceV;
  prVrailMin = lprVrailMin;
  prVrailMax = lprVrailMax;
  prWaveformVrailMin = lprWaveformVrailMin;
  prWaveformVrailMax = lprWaveformVrailMax;
}

bool HCVI_PR_WAVEFORM_START::Validate(utl_IPinML const &pins, int const &value) const
{
  ExitState retState;

  if (UTL_DRIVER_MANAGER::IsExtendedValidation())
    checkIsOnlyOnePortOfChannel(pins, "VI_PR_WAVEFORM_START", false);

  bool hasSlavePin(false), hasPrepareError(false), hasDangleError(false), hasForceTypeError(false), hasWfRangeError(false), hasTrigStatusError(false), hasTrigSyncLineError(false), hasGateError(false), hasConnectError(false), hasGlitchError(false), hasRailsError(false);
  StringS slavePinStr, prepareErrorPinStr, dangleErrorPinStr, forceTypeErrorPinStr, wfRangeErrorPinStr, trigStatusErrorPinStr, trigSyncLineErrorPinStr, gateErrorPinStr, connectErrorPinStr, glitchErrorPinStr, wfRailsErrorPinStr;
  const Core::Resource &busyRsrc(detectAllAwgBusyRsrcs(pins.GetFilteredTesterBusResource()));
  for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {
    const int instance(pinItr->GetInstance());
    const Core::ResourceItem &rItem(pinItr->GetTesterBusResourceItem());
    if (!ChannelGangMgr::getReference().isMaster(rItem)) {
      if (hasSlavePin) {
        slavePinStr += ", "; // separate existing message
      }
      slavePinStr += rItem.getName().c_str();
      hasSlavePin = true;
      continue; // If a slave pin don't bother checking the rest for this pin.
    }

    bool isDangling(false);
    auto wfInfo(WaveformManager::getInstance().getPreparedWfInfo(rItem, isDangling));
    if (wfInfo == nullptr) {
      if (hasPrepareError) {
        prepareErrorPinStr += ", "; // separate existing message
      }
      prepareErrorPinStr += rItem.getName().c_str();
      hasPrepareError = true;
      continue; // If the waveform isn't prepared don't bother checking the rest for this pin.
    }

    if (UTL_DRIVER_MANAGER::IsExtendedValidation() && isDangling) {
      if (hasDangleError) {
        dangleErrorPinStr += ", "; // separate existing message
      }
      dangleErrorPinStr += rItem.getName().c_str();
      hasDangleError = true;
      continue; // If the waveform got deleted don't bother checking the rest for this pin.
    }

    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
      // Validate that values haven't changed since being prepared
      const VIForceTypeS waveformForceType = wfInfo->wfObj->GetForceType();
      const VI_FORCE_TYPE forceType = prForceType->GetCache(instance);
      if (waveformForceType != forceType) {
        if (hasForceTypeError) {
            forceTypeErrorPinStr += ", ";    // separate existing message
        }
        forceTypeErrorPinStr += rItem.getName().c_str();
        hasForceTypeError = true;
        continue; // If the waveform force type not the same as pin force type don't bother checking the rest for this pin.
      }
      else {
        const double waveformRange = prWfRange->GetCache(instance);
        if (VI_FORCE_I == waveformForceType) {
          const int gangMultiplier = ChannelGangMgr::getReference().getGangMultiplier(rItem);
          const HwIRangeInfo irangeInfo(prForceIRange->GetCache(instance), gangMultiplier);  // not cached as promoted value
          const HwIRangeInfo irangeInfoWF(waveformRange, gangMultiplier);
          const double forceRange = irangeInfo.getGangRange();
          const double wfIrange = irangeInfoWF.getGangRange();
          if (wfIrange != forceRange) {
            if (hasWfRangeError) {
              wfRangeErrorPinStr += ", ";      // separate existing message
            }
            wfRangeErrorPinStr += rItem.getName().c_str();
            hasWfRangeError = true;
          }
        }
        else if (VI_FORCE_V == waveformForceType) {
          const double forceRange = prForceVRange->GetCache(instance);  // cached as promoted value.
          const double wfVrange = HwFVRangeInfo(waveformRange).getRange();
          if (wfVrange != forceRange) {
            if (hasWfRangeError) {
              wfRangeErrorPinStr += ", ";      // separate existing message
            }
            wfRangeErrorPinStr += rItem.getName().c_str();
            hasWfRangeError = true;
          }
        }
      }

      VI_TRIGGER_TYPE preparedSourceTriggerType(prPreparedSourceTriggerType->GetCache(instance));
      int preparedSourceSyncLine(prPreparedSourceSyncLine->GetCache(instance));
      if (preparedSourceTriggerType != prPreparedSourceTriggerType->GetInitValue()) {
        CONNECT_STATE sourceTriggerStatus(preparedSourceTriggerType == VI_TRIGGER_START ? prSourceTriggerStatusStart->GetCache(instance) : prSourceTriggerStatusStep->GetCache(instance));
        int sourceSyncLine(preparedSourceTriggerType == VI_TRIGGER_START ? prSourceTriggerSyncrefLineStart->GetCache(instance) : prSourceTriggerSyncrefLineStep->GetCache(instance));
        if (CONNECT_ON != sourceTriggerStatus) {
          if (hasTrigStatusError) {
              trigStatusErrorPinStr += ", ";
          }
          trigStatusErrorPinStr += rItem.getName().c_str();
          hasTrigStatusError = true;
        }
        else if (preparedSourceSyncLine != sourceSyncLine) {
          if (hasTrigSyncLineError) {
              trigSyncLineErrorPinStr += ", ";
          }
          trigSyncLineErrorPinStr += rItem.getName().c_str();
          hasTrigSyncLineError = true;
        }
      }
      else {  // no trigger type so make sure sync line is default (cpu trigger)
        CONNECT_STATE sourceTriggerStatusStart(prSourceTriggerStatusStart->GetCache(instance));
        CONNECT_STATE sourceTriggerStatusStep(prSourceTriggerStatusStep->GetCache(instance));
        if ((CONNECT_ON == sourceTriggerStatusStart) || (CONNECT_ON == sourceTriggerStatusStep)) {
          if (hasTrigStatusError) {
            trigStatusErrorPinStr += ", ";
          }
          trigStatusErrorPinStr += rItem.getName().c_str();
          hasTrigStatusError = true;
        }
      }

      //validate rails has not been changed since prepare
      if(prVrailMin->GetCache(instance) != prWaveformVrailMin->GetCache(instance) ||
         prVrailMax->GetCache(instance) != prWaveformVrailMax->GetCache(instance)) {
        if (hasRailsError) {
          wfRailsErrorPinStr += ", ";
        }
        wfRailsErrorPinStr += rItem.getName().c_str();
        hasRailsError = true;
      }
    }

    VI_GATE_STATE gateState(prGateState->GetCache(instance));
    if (VI_GATE_ON != gateState) {
      if (hasGateError) {
        gateErrorPinStr += ", "; // separate existing message
      }
      gateErrorPinStr += rItem.getName().c_str();
      hasGateError = true;
    }

    VI_CONNECT_MODE connectMode(prHSConnectMode->GetCache(instance));
    if (VI_MODE_VM == connectMode) {
      if (hasConnectError) {
        connectErrorPinStr += ", "; // separate existing message
      }
      connectErrorPinStr += rItem.getName().c_str();
      hasConnectError = true;
    }

    if (busyRsrc.hasIntersect(rItem)) {
      if (hasGlitchError) {
        glitchErrorPinStr += ", "; // separate existing message
      }
      glitchErrorPinStr += rItem.getName().c_str();
      hasGlitchError = true;
    }
  }

  if (hasSlavePin) {
    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    "Cannot start waveform on a non-master pin.",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Non-master pins", slavePinStr,
                    __FILE__, __LINE__);
    retState += false;
  }

  if (hasPrepareError) {
    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    "Cannot start waveform that is not prepared.",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Pins without prepared waveform", prepareErrorPinStr,
                    __FILE__, __LINE__);
    retState += false;
  }

  if (hasDangleError) {
    std::ostringstream stm;
    stm << "Cannot start waveform that has been deleted.\n";
    stm << *prMgr->GetCurrentPins() << std::endl;
    stm << "Pins with deleted waveform: " << dangleErrorPinStr << std::endl;
    UTL_ReportExtValidationError(stm.str().c_str());
    retState += false;
  }

  if (hasForceTypeError) {
    std::ostringstream stm;
    stm << "Cannot start waveform when the force type has changed since prepare.\n";
    stm << *prMgr->GetCurrentPins() << std::endl;
    stm << "Pins with force type mismatch: " << forceTypeErrorPinStr << std::endl;
    UTL_ReportExtValidationError(stm.str().c_str());
    retState += false;
  }

  if (hasWfRangeError) {
    std::ostringstream stm;
    stm << "Cannot start waveform when the waveform range has changed since prepare.\n";
    stm << *prMgr->GetCurrentPins() << std::endl;
    stm << "Pins with waveform range mismatch: " << wfRangeErrorPinStr << std::endl;
    UTL_ReportExtValidationError(stm.str().c_str());
    retState += false;
  }

  if (hasTrigStatusError) {
    std::ostringstream stm;
    stm << "Cannot start waveform when the source trigger status has changed since prepare.\n";
    stm << *prMgr->GetCurrentPins() << std::endl;
    stm << "Pins with source trigger status mismatch: " << trigStatusErrorPinStr << std::endl;
    UTL_ReportExtValidationError(stm.str().c_str());
    retState += false;
  }

  if (hasTrigSyncLineError) {
    std::ostringstream stm;
    stm << "Cannot start waveform when the source trigger sync line has changed since prepare.\n";
    stm << *prMgr->GetCurrentPins() << std::endl;
    stm << "Pins with source trigger sync line mismatch: " << trigSyncLineErrorPinStr << std::endl;
    UTL_ReportExtValidationError(stm.str().c_str());
    retState += false;
  }

  if (hasRailsError) {
    std::ostringstream stm;
    stm << "Cannot start waveform when the rails has changed since prepare.\n";
    stm << *prMgr->GetCurrentPins() << std::endl;
    stm << "Pins with rails mismatch: " << wfRailsErrorPinStr << std::endl;
    UTL_ReportExtValidationError(stm.str().c_str());
    retState += false;
  }

  if (hasGateError) {
    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    "Cannot start waveform when the gate is off.",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Pins with gate off", gateErrorPinStr,
                    __FILE__, __LINE__);
    retState += false;
  }

  if (hasConnectError) {
    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    "Cannot start waveform when the pin is in VM mode.",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Pins in VM mode", connectErrorPinStr,
                    __FILE__, __LINE__);
    retState += false;
  }

  if (hasGlitchError) {
    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    "Cannot start waveform while the waveform is armed or busy.",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Busy pin resources", glitchErrorPinStr,
                    __FILE__, __LINE__);
    retState += false;
  }

  return retState.isNoError();
}

void HCVI_PR_WAVEFORM_START::Write(utl_IPinML const &pins, int const &value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  UsedChannelRecord usedChannelRecord;
  Core::Resource tagRsrc; //Create a tag to validate awg received ARM or ARM-RUN request
  for (utl_IPinMLIter pinItr(pins.RBegin()); !pinItr.End(); --pinItr) {
    const int instance(pinItr->GetInstance());
    if (!usedChannelRecord.insert(instance)) continue;

    const Core::ResourceItem &rItem(pinItr->GetTesterBusResourceItem());
    const VI_TRIGGER_TYPE preparedSourceTrigType(prPreparedSourceTriggerType->GetCache(instance));
    constexpr unsigned startTrig(1), stepTrig(2);
    unsigned regAwgCsrArm(0);
    if (preparedSourceTrigType == VI_TRIGGER_START) {
      regAwgCsrArm |= AWG_CSR_ARM_WE | AWG_CSR_ARM | AWG_CSR_TR_SRC_WE | (startTrig << AWG_CSR_TR_SRC_OFFSET);
    }
    else if (preparedSourceTrigType == VI_TRIGGER_STEP) {
      regAwgCsrArm |= AWG_CSR_ARM_WE | AWG_CSR_ARM | AWG_CSR_TR_SRC_WE | (stepTrig << AWG_CSR_TR_SRC_OFFSET);
    }
    else { // CPU trigger
      regAwgCsrArm |= AWG_CSR_ARM_WE | AWG_CSR_ARM | AWG_CSR_TR_SRC_WE | AWG_CSR_RUN_WE | AWG_CSR_RUN;
    }

    VI_FORCE_TYPE forceType(prForceType->GetCache(instance));
    Core::Resource rsrc(rItem);
    if (ChannelGangMgr::getReference().isGanged(rItem)) {
      ChannelGangMgr::getReference().expandRsrc(rsrc, rItem);
    }

    tagRsrc |= rsrc;

    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      reg.setResource(rItr.getFirstResourceItem());
      reg.write(AWG_CSR, regAwgCsrArm);
    }

    if (forceType == VI_FORCE_I) {
      prForceI->SetCacheDirty(instance);
    }
    else {
      prForceV->SetCacheDirty(instance);
    }
  }

  reg.setResource(tagRsrc);
  Core::HwStatus::TagPtr tag(reg.getTag(0));   // Create a tag to validate awg received ARM or ARM-RUN request
  reg.waitForTag(tag);                         // FW requires 4us between arm and trigger and this guarantees that
}

HCVI_PR_WAVEFORM_STOP::HCVI_PR_WAVEFORM_STOP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_INT_PINML(propertyId, description)
{
    // Intentionally left blank
}

void HCVI_PR_WAVEFORM_STOP::Write(utl_IPinML const &pins, int const &value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  UsedChannelRecord usedChannelRecord;
  for (utl_IPinMLIter pinItr(pins.RBegin()); !pinItr.End(); --pinItr) {
    const int instance(pinItr->GetInstance());
    if (!usedChannelRecord.insert(instance)) continue;

    const Core::ResourceItem &rItem(pinItr->GetTesterBusResourceItem());
    Core::Resource rsrc(rItem);
    if (ChannelGangMgr::getReference().isGanged(rItem)) {
      ChannelGangMgr::getReference().expandRsrc(rsrc, rItem);
    }
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      reg.setResource(rItr.getFirstResourceItem());
      reg.write(AWG_CSR, AWG_CSR_TR_SRC_WE | AWG_CSR_RUN_WE);
    }
  }
}

HCVI_PR_WAVEFORM_RANGE::HCVI_PR_WAVEFORM_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, unsigned numRsrcPerChannel, TFund vmin, TFund vmax, TFund vdef, TFund imin, TFund imax, TFund idef):
  UTL_PROPERTY_FLOAT_MUX_PM1D(propertyId, description, numRsrcPerBucket, UTL_VOID_VALUE, numRsrcPerChannel),
  vmin(vmin),
  vmax(vmax),
  vdef(vdef),
  imin(imin),
  imax(imax),
  idef(idef)
{
    // Intentionally left blank
}

double HCVI_PR_WAVEFORM_RANGE::getInitValue(const VI_FORCE_TYPE wfForceType) const
{
  return (VI_FORCE_I == wfForceType) ? idef : vdef;
}

void HCVI_PR_WAVEFORM_RANGE::getConstraints(const VI_FORCE_TYPE wfForceType, double& minVal, double& maxVal) const
{
  // This method is intended to be used by HCVI_PR_WAVEFORM_LOAD to determine if the user specified waveform range or waveform min,max values are within the constraints of the instrument;
  // - not dependent on the pinType constraints, ganging nor the channel force type. That is handled by HCVI_PR_WAVEFORM_PREPARE.
  // - This allows the order of execution of the load waveform operation, which is often at program load time, to be independent of ganging and channel setup.
  switch (wfForceType) {
  case VI_FORCE_V: minVal = vmin; maxVal = vmax; break;
  case VI_FORCE_I: minVal = imin; maxVal = imax; break;
  default:
    UTL_ReportError(UTL_ERR_INTERNAL, "HCVI_PR_WAVEFORM_RANGE::getConstraints() unsupported Waveform ForceType"); // should never reach here
    break;
  }
}
