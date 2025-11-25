/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "hcviCommonSupport.h"
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "vi/support/hcvi/idriver/hcviChannelSupport.h"
#include "testerbus/resource/ResourceItem.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "testerbus/manager/InstrumentTable.h"
#include "hcviDriver.h"
#include "/vobs/src/include/UTLErrorHandlerSA.hxx"

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

extern bool LtxUnitTestProgram;  // true for all UT (EUT, SUT, HUT, etc) Note for HUT doesn't get set to true until after UTL_DRIVER_EVENT_PROGRAM_START occurs

namespace {
  double   constexpr EPSILON(1e-12);
}

namespace LTXC {
  namespace PHX_HCVI {
    
    //---------------------------------------------
    // BasicTableInfo member functions
    //---------------------------------------------
    void BasicTableInfo::initialize(const Core::Resource& allHcviRsrcs) {
      const Cosmos::BitMask& rsrcMask = allHcviRsrcs.constructMask(false);

      //update the maxYYYs
      maxUniqNdx = rsrcMask.numBits() - 1;  //0-based index
      maxRsrcNum = rsrcMask.last();
      maxInstance = [&allHcviRsrcs]() -> int {
        int v = 0;
        for (Core::RsrcItemIter rItr(allHcviRsrcs); !rItr.atEnd(); ++rItr) {
          const utl_PinSRec &pinSRec = utl_PinSRec::Lookup(rItr->getFirstResourceItem());
          int instance(pinSRec.GetInstance());
          v = std::max(instance, v);
        }
        return v;
      }();
      maxSlotNum = [&allHcviRsrcs, this]() -> int {
        int v = 0;
        for (LTXC::Core::SlotRsrcIter slotItr(allHcviRsrcs); !slotItr.atEnd(); ++slotItr) {
          int slotId = slotItr.getSlotId();
          v = std::max(slotId, v);
        }
        return v;
      }();
      maxSegUid = [&allHcviRsrcs, this]() -> int {
        int v = 0;
        for (LTXC::Core::SegmentRsrcIter segItr(allHcviRsrcs); !segItr.atEnd(); ++segItr) {
          int segUid = segItr.getRegisterBus().getUid();
          v = std::max(segUid, v);
        }
        return v;
      }();

      maxAbsChannelId = maxSlotNum * PHX_HCVI::NUM_CHANNELS_PER_BOARD_HCVI;
      maxAbsSegId     = maxAbsChannelId / PHX_HCVI::NUM_CHANNELS_PER_SEGMENT_HCVI;

      //fill-in allSegUid, allSlotId, segUid2Ndx, and slotId2Ndx arrays
      allSlotId.clear();
      allSegUid.clear();
      slotId2Ndx = std::vector<int>(maxSlotNum + 1, -1);
      segUid2Ndx = std::vector<int>(maxSegUid + 1, -1);
      for (LTXC::Core::SlotRsrcIter slotItr(allHcviRsrcs); !slotItr.atEnd(); ++slotItr) {
        int slotId = slotItr.getSlotId();
        allSlotId.push_back(slotId);
        slotId2Ndx[slotId] = allSlotId.size() - 1; //last index
        for (LTXC::Core::SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr) {
          int segUid = segItr.getRegisterBus().getUid();
          allSegUid.push_back(segUid);
          segUid2Ndx[segUid] = allSegUid.size() - 1; //last index
        }
      }

      //resize tableXXXs to the correct length
      //constexpr int maxNumRsrcsPerBoard = LTXC::PHX_HCVI::NUM_CHANNELS_PER_BOARD_HCVI * LTXC::PHX_HCVI::NUM_RESOURCES_PER_CHANNEL_HCVI;
      vR2N = std::vector<int>(maxRsrcNum  + 1, -1);
      vN2R = vN2I = vN2C = std::vector<int>(maxUniqNdx  + 1, -1);
      vI2N = std::vector<int>(maxInstance + 1, -1);
      vC2N = std::vector<int>((maxSlotNum  + 1) * PHX_HCVI::NUM_CHANNELS_PER_BOARD_HCVI, -1);
      vN2RsrcItemPtr = std::vector<const Core::ResourceItem*>(maxUniqNdx + 1, nullptr);

      // printf("@@:maxInstance: %d\n", maxInstance );
      // printf("@@:maxRsrcNum : %d\n", maxRsrcNum  );
      // printf("@@:maxUniqNdx : %d\n", maxUniqNdx  );
      // printf("@@:maxSlotNum : %d\n", maxSlotNum  );
      // printf("@@:maxSegUid  : %d\n", maxSegUid   );

      //update the content of tableXXXs
      int uniqNdx = 0;
      std::set<int> usedAbsChnId;
#ifdef SELF_TESTING
      int priorRsrcNum = -1;
      std::cout << "enable BasicTableInfo SELF_TESTING" << std::endl;
#endif
      for(Core::RsrcItemIter rItr(allHcviRsrcs); !rItr.atEnd(); ++rItr, ++uniqNdx) {
        const Core::ResourceItem& rsrcItem = rItr.getResourceItem();
        const utl_PinSRec &pinSRec = utl_PinSRec::Lookup(rsrcItem);
        const int instance(pinSRec.GetInstance());
        const int rsrcNum = rItr.getResourceItem().getRsrcNum();
        const int relChnId = rsrcItem2RelativeChannel(rsrcItem);
        const int absChnId = PHX_HCVI::NUM_CHANNELS_PER_BOARD_HCVI * rItr.getSlotId() + relChnId;

        // std::cout << "BasicTable:"
        //           << rsrcItem << " "
        //           << instance << " "
        //           << relChnId << " "
        //           << absChnId << std::endl;
          
        vR2N[rsrcNum]  = uniqNdx;
        vN2R[uniqNdx]  = rsrcNum;
        vN2I[uniqNdx]  = instance;
        vI2N[instance] = uniqNdx;
        vN2C[uniqNdx]  = absChnId;
        if (usedAbsChnId.insert(absChnId).second == true) {
          vC2N[absChnId] = uniqNdx; //portA
#ifdef SELF_TESTING
          if (rsrcNum % 2)
            std::cout << "[BasicTableInfo: SELF_TESTING failed]rsrcNum of PortA is not even..." << std::endl;
#endif
        }
        vN2RsrcItemPtr[uniqNdx] = &rsrcItem;

#ifdef SELF_TESTING
        if (priorRsrcNum != -1 && priorRsrcNum >= rsrcNum)
          std::cout << "[BasicTableInfo: SELF_TESTING failed]rsrcNum should grow in rsrcItemIter..." << std::endl;
        priorRsrcNum = rsrcNum;

        if (relChnId < 0 || relChnId > 3) 
          std::cout << "[[BasicTableInfo: SELF_TESTING failed]]incorrect relChnId: " << relChnId << std::endl;
#endif
      }

      //resize the external tables
      for (auto v: externalInstanceTables)
        v->resize(maxInstance + 1);
      for (auto v: externalRsrcNumTables)
        v->resize(maxUniqNdx + 1);
      for (auto v: externalAbsChnIdTables)
        v->resize((maxUniqNdx + 1)/NUM_RESOURCES_PER_CHANNEL_HCVI);  //portA and portB are same channel
      for (auto v: externalSegUidTables)
        v->resize(allSegUid.size());
            
      //init the external tables
      for(Core::RsrcItemIter rItr(allHcviRsrcs); !rItr.atEnd(); ++rItr, ++uniqNdx) {
        const Core::ResourceItem& rsrcItem = rItr.getResourceItem();
        const utl_PinSRec &pinSRec = utl_PinSRec::Lookup(rsrcItem);

        for (auto v: externalInstanceTables)
          v->initElem(pinSRec);
        for (auto v: externalRsrcNumTables)
          v->initElem(rsrcItem);
        for (auto v: externalAbsChnIdTables)
          v->initElem(rsrcItem);
        //the elements of externalSegUidTables have no InitElem()
      }

      m_bInit = true;
    }
    
    // Common Helper Functions
    FloatS addUnitForVIvalue(double value, const StringS& unit)
    {
      FloatS valueS(value);
      valueS.SetUnitsIfUndefined(unit);
      return valueS;
    }

    int getInstanceFromRsrcItem(const Core::ResourceItem &rsrcItem)
    {
      // TODO: may need to make improvements while doing benchmark
      utl_PinSRec pin_srec = utl_PinSRec::Lookup(rsrcItem);
      if (pin_srec != utl_PinSRec::NullPinSRec()) {
        return pin_srec.GetInstance();
      }
      else {
        std::ostringstream outputss;
        outputss << rsrcItem.getName() << ": Unknown resource, lookup failed";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, outputss.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }
      return -1;
    }

    // -------------------------------------------------------------------------------
    // If running Diags then replace the UTL_ERR_CODE with UTL_ERR_GENERIC_WARNING (non-blocking generic)
    // for blocking error codes.
    // Do not want diags to stop waiting for an error response. Let diags run without user intervention.
    // -------------------------------------------------------------------------------
    UTL_ERR_CODE changeErrorCodeForDiags(const UTL_ERR_CODE &currentErrCode)
    {
      UTL_ERR_CODE returnCode(currentErrCode);
      if  (UTL_DRIVER_MANAGER::IsUDSProgram()) {
        // look for blocking errors and return non-blocking
        // Cannot get here EUT. Verified by running DCV.
        if (currentErrCode == UTL_ERR_GENERIC_CRITICAL) {
          returnCode = UTL_ERR_GENERIC_WARNING;
        }
      }
      return returnCode;
    }

    bool checkNoSlave(const utl_IPinML& pins, const char* errMsg)
    {
      Profiler profiler("CheckNoSlave");

      if (ChannelGangMgr::getReference().isNotGangedAtAll())
        return true;

      bool ret = true;
      for (auto piter = pins.Begin(); !piter.End(); ++piter) {
        // TODO: need to check if !isMaster() is correct
        if (!ChannelGangMgr::getReference().isMaster(piter->GetTesterBusResourceItem())) {
          ret = false;
          UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_PIN),
                          errMsg,
                          *piter,
                          UTL_VOID,
                          __FILE__, __LINE__);
        }
      }
      return ret;
    }

    //PortA <-> PortB, PortAB no change
    int getAnotherPortInstance(int instance) {
      unsigned mod(instance % NUM_RESOURCES_PER_CHANNEL_HCVI);
      return mod ? ((mod == 2) ? instance : (instance - 1)) : (instance + 1);
    }

    void getRelativePortsInstance(int instance, int &portAInstance, int &portBInstance, int &portABInstance) {
      switch (instance % NUM_RESOURCES_PER_CHANNEL_HCVI) {
        case 0: // instance = portA
          portAInstance = instance;
          portBInstance = instance + 1;
          portABInstance = instance + 2;
          break;
        case 1: // instance = portB
          portAInstance = instance - 1;
          portBInstance = instance;
          portABInstance = instance + 1;
          break;
        case 2: // instance = portAB
          portAInstance = instance - 2;
          portBInstance = instance - 1;
          portABInstance = instance;
          break;
      }
    }

    bool checkPortsHaveTheSameValue(const utl_IPinML& pins, const std::vector<M1dPortABBase*> dataList, const bool isReportError)
    {
      std::map<unsigned int, const utl_PinSRec*> pinItrMap;
      bool bRet = true;
      for (utl_IPinMLIter pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
        const unsigned int instance = getAnotherPortInstance(pinItr->GetInstance());
        auto it = pinItrMap.find(instance);
        if (it != pinItrMap.end()) {
          const utl_PinSRec* anotherPort = it->second;
          const int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(pinItr->GetTesterBusResourceItem());
          for (unsigned int i = 0; i < dataList.size(); ++i) {
            const SITE thisSite     = pinItr->GetSite();
            const SITE anotherSite  = anotherPort->GetSite();
            const int thisPinIdx    = pinItr->GetPinIndex();
            const int anotherPinIdx = anotherPort->GetPinIndex();

            if (!dataList[i]->isScalar() && !dataList[i]->isPortABValueSame(thisSite, thisPinIdx, anotherSite, anotherPinIdx, gangFactor))
            {
              bRet = false;
              if (isReportError) {
                dataList[i]->reportError(pinItr, anotherPort->GetPinName(), thisSite, thisPinIdx, anotherSite, anotherPinIdx);
              }
              else {
                dataList[i]->reportWarning(pinItr, anotherPort->GetPinName(), thisSite, thisPinIdx, anotherSite, anotherPinIdx);
              }
            }
          }
        }
        else {
          pinItrMap[instance] = pinItr;
        }
      }

      return bRet;
    }

    bool checkIsOnlyOnePortOfChannel(const utl_IPinML& pins, const std::string property, const bool isReportError)
    {
      std::set<int> chUsedSet; // instance: even -> portA, odd -> portB
      bool ret = true;
      utl_IPinMLIter pinItr(pins.Begin());
      for(; !pinItr.End(); ++pinItr) {
        const int instance      = pinItr->GetInstance();
        const int otherInstance = getAnotherPortInstance(instance); // instance of another port
        chUsedSet.insert(instance);
        auto it = chUsedSet.find(otherInstance);
        if (it != chUsedSet.end()) {
          const Core::ResourceItem &rsrcItem = pinItr->GetTesterBusResourceItem();
          const uint32_t chId = rsrcItem2RelativeChannel(rsrcItem);
          const uint32_t slot = rsrcItem.getSlotId();

          ret = false;
          std::ostringstream stm;
          if (isReportError) {
            stm << "Channel #" << chId << " of slot #" << slot
                << " can not process multiple ports at the same time (HCVI/" << property << ").";
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_CONTEXT),
                            stm.str().c_str(),
                            *pinItr,
                            UTL_VOID,
                            __FILE__, __LINE__);
          } else {
            stm << "Slot " << slot << " Channel " << chId << " has multiple ports being used."
                << " This reduces test program efficiency (HCVI/" << property << ").";
                UTL_ReportExtValidationWarning(stm.str().c_str());
          }
        }
      }
      return ret;
    }

    //The return may NOT be a subset of the input rsrcs.
    //The return is composed of all busy resources from the concerned segments containing any input rsrcs.
    Core::Resource detectAllAwgBusyRsrcs(const Core::Resource& rsrcs)
    {
      Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register  &reg(hwc.getRegister());
      Phoenix::CpiStatusPooler awgBusyPooler(hwc, "AWG_BUSY");
      Core::Resource const &concernedRsrc = awgBusyPooler.appendWaitAndCheckTimeout(rsrcs, 0.0); //no timeout is needed to check AWG busy
      Core::Resource busyRsrcs;
      if (concernedRsrc.any()) {
        for (Core::RsrcItemIter rItr(concernedRsrc); !rItr.atEnd(); ++rItr) {
          const Core::ResourceItem& rsrcItem(rItr.getFirstResourceItem());
          reg.setResource(rsrcItem);
          if (reg.read(AWG_CSR) & AWG_CSR_BUSY) {
              busyRsrcs += rsrcItem; //waveform is arm or running, add to busy resource
          }
        }
      }
      return busyRsrcs;
    }

    //format: Pin resource Slot#.VI_#_#. For example: Pin resource Slot3.VI_16_B
    std::string rsrcItem2ErrStr(const Core::ResourceItem& rsrcItem) {
      std::stringstream ss;
      ss << "Pin resource Slot" << rsrcItem.getSlotId()
         << ".VI_" << getchannelId(rsrcItem.getInstrRelativeId())
         << "_" << getPortStr(rsrcItem);
      return ss.str();
    }

    //format: <UserPin>.SITE_#. For example: PinFreddy.SITE_2
    std::string iPinMLIter2ErrStr(const utl_IPinMLIter& pinItr) {
      std::stringstream ss;
      ss << pinItr->GetPinName() << ".SITE_" << pinItr->GetSite();
      return ss.str();
    }

    //Format: each line has 4 PinSRec at most.
    //Pin(s) : PinFirst.SITE_1 PinSecond.SITE_2 PinThird.SITE_1 PinThird.SITE_2
    //         PinFirst.SITE_2 PinSecond.SITE_1 PinThird.SITE_3 PinThird.SITE_4
    //         ....
    void iPinML2ErrSS(const utl_IPinML& pins, std::stringstream& ss) {
      static const char *strNewLineAndPadding = "\n        ";
      enum {NumItemsPerLine = 5}; //title and padding are items as well.
      ss << "Pin(s) :";
      int count = 1; //the title was printed.
      for (auto pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        if ((count % NumItemsPerLine) == 0) {
          ss << strNewLineAndPadding;
          ++count;
        }
        ss << " " << iPinMLIter2ErrStr(pinItr);
        ++count;
      }
    }

    // -------------------------------------------------------------------------------
    // To get flow information for extended validation message
    // - return false means flow info is not available
    // - return true means at least some flow info was able to be obtained
    // -------------------------------------------------------------------------------
    bool getFlowInfo(std::ostringstream &stm, bool prependNL)
    {
      // add relevant execution context to the report (for end user style test programs)
      // - the equivalent context is not available for DCV or Unit Tests (EUT, SUT, HUT)
      if ( UTL_DRIVER_MANAGER::IsUDSProgram() || LtxUnitTestProgram )
        return(false);

      const FlowNode &activeFlowNode = RunTime.GetActiveFlowNode();
      const StringS &FlowNodeName = activeFlowNode.GetName();
      const StringS &TestBlockName = RunTime.GetActiveTestBlockName();

      const UTL_ErrorInfoBase errInfo;
      const std::string &SubFlowTestGroupName = (!strcmp("", errInfo.GetProgramContext())) ? "SubFlowInstance: N/A, TestGroup: N/A" : errInfo.GetProgramContext();
      const std::string &StatementName = (!strcmp("", errInfo.GetStatementName())) ? "N/A" : errInfo.GetStatementName();
      const std::string &ApplicationLibraryName = (!strcmp("", errInfo.GetApplicationLibraryName())) ? "N/A" : errInfo.GetApplicationLibraryName();
      const std::string &FileName = (!strcmp("", errInfo.GetFileName())) ? "N/A" : errInfo.GetFileName();
      const std::string &LineNum = (0 < errInfo.GetLineNumber()) ? std::to_string(errInfo.GetLineNumber()) : "N/A";

      bool flowInfoAvailable(activeFlowNode.Valid());

      //std::cout << "DEBUG Info: flowInfoAvailable = " << (flowInfoAvailable ? "True" : "False") << ", FlowNodeName = \"" << FlowNodeName << "\"" << std::endl;

      if ( flowInfoAvailable ) {
        if ( (FlowNodeName == "") &&
            (TestBlockName == "") &&
            (!strcmp("", errInfo.GetProgramContext())) &&
            (!strcmp("", errInfo.GetStatementName())) &&
            (!strcmp("", errInfo.GetApplicationLibraryName())) &&
            (!strcmp("", errInfo.GetFileName())) &&
            (errInfo.GetLineNumber() <= 0) ) {
          flowInfoAvailable = false;
        }
      }

      if ( prependNL )
        stm << "\n";

      if ( flowInfoAvailable ) {
        stm << "FlowNode: " << FlowNodeName << ", " << SubFlowTestGroupName << ", Block: " << TestBlockName
            << ", TestMethod: " << StatementName << ", Library: " << ApplicationLibraryName << ", File: " << FileName << ", Line#: " << LineNum;
      }

      return(flowInfoAvailable);
    }

    // last entry is default RangeInfo
    std::vector<RangeInfo> const rangesFI = {
      //calIdx          dval    fullScale   lsb                                uval
      { FI_RANGE_5UA  ,   5e-6, 5.63040e-6, 5.63040e-6 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (0 << CH_FMODE_I_RANGE_OFFSET)))},
      { FI_RANGE_50UA ,  50e-6, 56.3092e-6, 56.3092e-6 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (1 << CH_FMODE_I_RANGE_OFFSET)))},
      { FI_RANGE_500UA, 500e-6, 563.645e-6, 563.645e-6 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (2 << CH_FMODE_I_RANGE_OFFSET)))},
      { FI_RANGE_5MA  ,   5e-3, 5.69236e-3, 5.69236e-3 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (3 << CH_FMODE_I_RANGE_OFFSET)))},
      { FI_RANGE_50MA ,  50e-3, 56.8779e-3, 56.8779e-3 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (4 << CH_FMODE_I_RANGE_OFFSET)))},
      { FI_RANGE_500MA, 500e-3, 569.287e-3, 569.287e-3 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (5 << CH_FMODE_I_RANGE_OFFSET)))},
      { FI_RANGE_5A   ,   5.0 , 5.69287   , 5.69287    * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (6 << CH_FMODE_I_RANGE_OFFSET)))},
      { FI_RANGE_30A  ,  30.0 , 34.1572   , 34.1572    * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (7 << CH_FMODE_I_RANGE_OFFSET)))}, // TODO need to be checked
    };
    // TODO: Waiting for FW documentation to be finalized.
    // last entry is default RangeInfo
    std::vector<RangeInfo> const rangesFV {
      //calIdx         dval  fullScale lsb                            uval
      { FV_RANGE_2P5V,  2.5,    2.56 ,  2.56  * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (1 << CH_FMODE_F_RANGE_OFFSET))},
      { FV_RANGE_5V,    5.0,    5.20 ,  5.2   * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (2 << CH_FMODE_F_RANGE_OFFSET))},
      { FV_RANGE_10V,  10.0,   10.502, 10.502 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (3 << CH_FMODE_F_RANGE_OFFSET))},
      { FV_RANGE_25V,  25.0,   25.60 , 25.60  * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (4 << CH_FMODE_F_RANGE_OFFSET))},
      { FV_RANGE_60V,  60.0,   61.44 , 61.44  * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (5 << CH_FMODE_F_RANGE_OFFSET))},
    };

    std::vector<RangeCalInfo> const rangesCI {
      // idx               dval   fullScale              lsb                  calOffset   calGain                                uval
      { FI_RANGE_5UA,      5e-6,  6.5283e-6,    6.5283e-6 / CH_CDAC_C_DATA,     61.3e-9,   1.0225,   CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (0 << CH_FMODE_I_RANGE_OFFSET))},
      { FI_RANGE_50UA,    50e-6,  65.284e-6,    65.284e-6 / CH_CDAC_C_DATA,    613.0e-9,   1.0225,   CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (1 << CH_FMODE_I_RANGE_OFFSET))},
      { FI_RANGE_500UA,  500e-6,  652.89e-6,    652.89e-6 / CH_CDAC_C_DATA,      6.1e-6,   1.0225,   CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (2 << CH_FMODE_I_RANGE_OFFSET))},
      { FI_RANGE_5MA,      5e-3,  6.5348e-3,    6.5348e-3 / CH_CDAC_C_DATA,     61.3e-6,   1.0225,   CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (3 << CH_FMODE_I_RANGE_OFFSET))},
      { FI_RANGE_50MA,    50e-3,  65.936e-3,    65.936e-3 / CH_CDAC_C_DATA,    613.0e-6,   1.0225,   CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (4 << CH_FMODE_I_RANGE_OFFSET))},
      { FI_RANGE_500MA,  500e-3,  659.36e-3,    659.36e-3 / CH_CDAC_C_DATA,      6.1e-3,   1.0225,   CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (5 << CH_FMODE_I_RANGE_OFFSET))},
      { FI_RANGE_5A,        5.0,  6.5935744,    6.5935744 / CH_CDAC_C_DATA,     61.3e-3,   1.0225,   CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (6 << CH_FMODE_I_RANGE_OFFSET))},
      { FI_RANGE_30A,      30.0,  39.482481,    39.482481 / CH_CDAC_C_DATA,    613.0e-3,   1.0225,   CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (7 << CH_FMODE_I_RANGE_OFFSET))},
    };

    //                             calIdx        dval   fullScale            lsb                  calOffset  calGain  uval
    RangeCalInfo const rangeC60V { FV_RANGE_60V, 60.0,  77.115176,  77.115176 / CH_CDAC_C_DATA,     0.456,   1.015,   0/*NA*/};

    // used for CH_FDAC_F_DATA and AWG_RAMDAT_VAL
    unsigned d2uFDAC(double fval, Cosmos::ConstArrayOfDouble const &calCoeff, double fullLsb) {
      const double halfLsb = fullLsb / 2.0;
      double fact(fval);
      double val(calCoeff[Core::InstrCal::COEFF_C0] + calCoeff[Core::InstrCal::COEFF_C1] * fact);
      // TODO: need review
      // fact *= fval;
      // if (calCoeff[Core::InstrCal::COEFF_C2]) {
      //   val += calCoeff[Core::InstrCal::COEFF_C2] * fact;
      // }
      // fact *= fval;
      // if (calCoeff[Core::InstrCal::COEFF_C3]) {
      //   val += calCoeff[Core::InstrCal::COEFF_C3] * fact;
      // }
      val = (val + halfLsb) / fullLsb;
      return static_cast<unsigned>(static_cast<int>(val + CH_FDAC_F_DATA_ZERO));
    }

    unsigned d2uCDAC(double fval, RangeCalInfo const &range) {
      fval *= range.gain;
      fval += range.offset;
      if (fval < 0.0)
        fval = 0.0;
      if (fval > range.fullScale)
        fval = range.fullScale;

      // +0.5 is needed to make sure the double to int convert at midpoint
      return CH_CDAC_C_DATA & (static_cast<unsigned>(static_cast<int>((fval / range.lsb) + 0.5)) << CH_CDAC_C_DATA_OFFSET);
    }

    // cannot be called from Validate because there is no protection against out of range (TTR)
    double getActualRange(double userRange, double multiplier, std::vector<RangeInfo> const &ranges) { 
      // TODO not taking into account lsb (see padps1 getHwRangeI() as example)
      double actualGangedRange(0.0);
      for (RangeInfo const &range : ranges) {
        actualGangedRange = range.dval * multiplier; // TODO working on ganged values are slower (*mult per pin)
        if (userRange >= -actualGangedRange && userRange <= actualGangedRange) // TODO faster than fabs?
          break;
      }
      return actualGangedRange;
    }

    bool check30AmodeAvailable(const utl_IPinMLIter &pinItr, const HCVI_PR_CONNECT_SETUP *prConnectSetup, const HCVI_PR_RAILS_MODE *prRailsMode, bool considerCalbusOnly) {
      const int instance(pinItr->GetInstance());
      const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();
      const int slot = rsrcItem.getSlotId();

      auto checkCalbusHFLFOpen = [&pinItr](int slot) -> bool {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        using namespace SEG0::CPIN;
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if (!instr) {
          std::stringstream detail; detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
          COSMOS_THROW(Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());
        }
        Core::RegisterBus &regBus = instr->getRegisterBusByIndex(0); // seg0
        reg.setRegisterBus(regBus);
        unsigned calbusRlyState(reg.read(CALBUS));
        if ((calbusRlyState & CALBUS_HF) || (calbusRlyState & CALBUS_LF)) {
          UTL_ReportError (UTL_ERR_INVALID_SETUP, 
                          "30A mode setup is invalid, either connect portAB and set rails to HighCurrent or disconnect DUT and open calHF and calLF",
                          *pinItr,
                          UTL_VOID,
                          __FILE__, __LINE__);
          return false;
        }
        return true;
      };

      if (considerCalbusOnly) {
        return checkCalbusHFLFOpen(slot);
      }

      // 30A available conditions:
      //   1. the rail mode is VI_RAILS_HIGH_CURRENT, DUT disconnected and open both calHF and calLF
      //   2. the rail mode is VI_RAILS_HIGH_CURRENT and portAB connected
      if (!prRailsMode) {
        UTL_ReportError(UTL_ERR_INTERNAL, "Invald Address Access detected");
        return false;
      }
      else if (prRailsMode->GetCache(instance) != VI_RAILS_HIGH_CURRENT) {
        UTL_ReportError (UTL_ERR_INVALID_SETUP, 
                        "30A mode setup is invalid, HighCurrent Rail is required",
                        *pinItr,
                        UTL_VOID,
                        __FILE__, __LINE__);
        return false;
      }

      if (!prConnectSetup) {
        UTL_ReportError(UTL_ERR_INTERNAL, "Invald Address Access detected");
        return false;
      }
      // for all ports disconnected, requires calHF and calLF both open, check below
      if (prConnectSetup->isAllPortsDisconnected(instance)) {
        return checkCalbusHFLFOpen(slot);
      }
      // portA, portB, or portAB is connected

      // for force/measure, make sure portAB is connected
      else if (prConnectSetup->isPortABConnected(instance)) {
        return true;
      }
      // allow only portAB connected, report error for portA or portB connected
      UTL_ReportError (UTL_ERR_INVALID_SETUP, 
                      "30A mode setup is invalid, portAB must be connected or all ports must be disconnected",
                      *pinItr,
                      UTL_VOID,
                      __FILE__, __LINE__);
      return false;
    }

    // This function is providing all HCVI resources through HWAttr.
    // It should be only invoked after HCVI_DRIVER::Initialize() is complete.
    const Core::Resource &getAllHcviInstanceRsrcs()
    {
      static bool buildResource = true;

      static LTXC::Core::Resource hcviRsrc;
      if (buildResource == true) {
        buildResource = false;
        utl_HWAttr hwTypes;
        hwTypes.Add(HCVI_DRIVER::GetHardwareType());
        hcviRsrc = hwTypes.getTesterBusResource();
      }
      return hcviRsrc;
    }
  }
}

// LbPresentChecker
LbPresentChecker::LbPresentChecker() : 
  prGateState(nullptr), prConnectSetup(nullptr)
{
}

LbPresentChecker& LbPresentChecker::getInstance() 
{
  static LbPresentChecker instance;
  return instance;
}

void LbPresentChecker::setProperties(HCVI_PR_GATE_STATE *lprGateState, HCVI_PR_CONNECT_SETUP *lprConnectSetup)
{
  prGateState = lprGateState;
  prConnectSetup = lprConnectSetup;
}

unsigned LbPresentChecker::checkLbPresent(Core::HWContext &hwc)
{
  if (Core::TesterBus::TesterItf::isSimMode()) return 0;

  unsigned checkResult(0);
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(segItr->getFirstResourceItem());
    if (reg.getStatusItem("LB_PRESENT")->isClear()) {
      checkResult |= STATUS_LB_NOT_PRESENT;
    }
    if (reg.getStatusItem("LB_PRESENT_ERR")->isSet()) {
      checkResult |= STATUS_LB_PRESENT_ERR;
      // When LB_PRESENT_ERR is raised, the firmware will go to GATE_OFF_LOZ, DISCONNECTED, and stop the AWG.
      for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
        int instance(getInstanceFromRsrcItem(rItr.getFirstResourceItem()));
        prGateState->SetCache(instance, VI_GATE_OFF_LOZ);
        prConnectSetup->loadboardErrorHandle(instance);
      }
    }
  }
  return checkResult;
}

bool ExitState::isNoError() const
{
  return errCount == 0;
}

ExitState::operator bool () const
{
  return lastIsFail;
}

ExitState& ExitState::operator += (bool bV)
{
  lastIsFail = !bV;
  if (lastIsFail) ++errCount;
  return *this;
}

namespace {
  namespace N_RangeInfo {
    struct {
      const int regVal;
      const double rangeVal;
    } constexpr //following are constant arrays and arranged by rangeVal ascending order 
      arrIRange[] = {
        {0,   5e-6},
        {1,  50e-6},
        {2, 500e-6},
        {3,   5e-3},
        {4,  50e-3},
        {5, 500e-3},
        {6,    5.0},
        {7,   30.0},
      },
      arrFVRange[] = {
        {1,  2.5},
        {2,  5.0},
        {3, 10.0},
        {4, 25.0},
        {5, 60.0},
      },
       arrMVRange[] = {
        {5, 100e-3},
        {6,  1.0},
        {7,  2.5},
        {3,  5.0},
        {2, 10.0},
        {1, 25.0},
        {0, 60.0},
      };

    namespace N_SelfUnitTesting {
      template <typename T, size_t LEN>
      constexpr bool ascendingCheck(const T (&arr)[LEN])
      {
        for (size_t i = 1; i < LEN; ++i)
          if (arr[i-1].rangeVal >= arr[i].rangeVal)
            return false;
        return true;
      }
      static_assert(ascendingCheck(arrIRange) , "");
      static_assert(ascendingCheck(arrFVRange), "");
      static_assert(ascendingCheck(arrMVRange), "");
    }
  }
}

template <typename T, size_t LEN>
constexpr int getArrLen(const T (&arr)[LEN])
{
  static_assert(sizeof(arr) == LEN * sizeof(T), "");
  return LEN;
}

//--------------------------
HwIRangeInfo::HwIRangeInfo(double userValue, unsigned gangFactor)
  : arrNdx(0)
  , gangFactor(gangFactor)
{

  static const auto& arrRange = N_RangeInfo::arrIRange;
  static constexpr int arrSZ = getArrLen(arrRange);

  for (int i = 0; i < arrSZ; ++i) {
    if (std::fabs(userValue) <= arrRange[i].rangeVal * gangFactor + EPSILON) {
      arrNdx = i;
      return;
    }
  }

  // passed range greater than max range, use max range
  arrNdx = arrSZ - 1;
}

double HwIRangeInfo::getGangRange() const
{
  return gangFactor * N_RangeInfo::arrIRange[arrNdx].rangeVal;
}

double HwIRangeInfo::getRange() const
{
  return N_RangeInfo::arrIRange[arrNdx].rangeVal;
}

unsigned HwIRangeInfo::getRegVal() const
{
  return N_RangeInfo::arrIRange[arrNdx].regVal;
}

//--------------------------
HwMVRangeInfo::HwMVRangeInfo(double userValue)
  : arrNdx(0)
{
  static const auto& arrRange = N_RangeInfo::arrMVRange;
  static constexpr int arrSZ = getArrLen(arrRange);

  for (int i = 0; i < arrSZ; ++i) {
    if (std::fabs(userValue) <= arrRange[i].rangeVal + EPSILON) {
      arrNdx = i;
      return;
    }
  }

  // passed range greater than max range, use max range
  arrNdx = arrSZ - 1;
}
unsigned HwMVRangeInfo::getRegVal() const
{
  return N_RangeInfo::arrMVRange[arrNdx].regVal;
}
double HwMVRangeInfo::getRange() const
{
  return N_RangeInfo::arrMVRange[arrNdx].rangeVal;
}

//--------------------------
HwFVRangeInfo::HwFVRangeInfo(double userValue)
  : arrNdx(0)
{
  static const auto& arrRange = N_RangeInfo::arrFVRange;
  static constexpr int arrSZ = getArrLen(arrRange);

  for (int i = 0; i < arrSZ; ++i) {
    if (std::fabs(userValue) <= arrRange[i].rangeVal + EPSILON) {
      arrNdx = i;
      break;
    }
  }
}
double HwFVRangeInfo::getRange() const
{
  return N_RangeInfo::arrFVRange[arrNdx].rangeVal;
}
unsigned HwFVRangeInfo::getRegVal() const
{
  return N_RangeInfo::arrFVRange[arrNdx].regVal;
}
//--------------------------

M1dPortABBase::M1dPortABBase(const BasicVar& m1d, const std::string str, const PROMOTE_TYPE type) :
  m1dVal(m1d), dataStr(str), promoteType(type)
{
  // Intentionally left blank
}
