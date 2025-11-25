///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2013-2015 by LTX-Credence, Milpitas, California.         //
//                                                                       //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of         //
//                   The United States.                                  //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author     : Ming Fu
// Module     : MPT_VrfPattern.cpp
// Created    : 01/08.2013
// Description: PE Functional Tests for MP1.
//
// History    : 01/08/2013  -mfu- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "MPT_Verify_TestID_Registry.h"  // MPT_vrf_Registry
#include "MPT_PatternSupport.h"          // MPT class definition.
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"
#include "include/user/UnisonDiagnosticDrivers.h"
#include "include/dev/UTLDriver.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"
#include "core/corelib/caldata/CalData.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "dcvFindLib.h" 

using namespace std;
using namespace UDS;
using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_MP1::SEG0::CPIN;
using namespace LTXC::PHX_MP1::SEG1::CPIN;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {
    int _DC;
    int _FC;
    int _SR;
    int _IGNF;
    int verbose;
    int vectLoadAddr = 0x0;
    int vectDataSize = 0;
    int *testPatData[72];
    bool isLbBrdCorrect;
    unsigned long long testVectCnt = 0;
    std::vector<int> opcodeData;
    std::vector<int> operandData;
    std::vector<int> perPinData;
    std::vector<int *> testPatList;

    // return true is on simulator
    bool isSim() {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

  // Helper class to set mode to Parallel40 and restore when going out of scope
  class SetRestoreModeParallel40 {
  public:
    SetRestoreModeParallel40(Core::HWContext &hwc, bool isParallel40 = false) {
      if (!isParallel40)
        return; // Parallel72

      Core::Register &reg(hwc.getRegister());
      for (Core::SegmentRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        reg.write(MPAT_CSR,  MPAT_CSR_HS_RC_WE | ((1 << MPAT_CSR_HS_RC_OFFSET) & MPAT_CSR_HS_RC));
        reg.write(CLC_CSR, CLC_CSR_HS_RC_WE | ((1 << CLC_CSR_HS_RC_OFFSET) & CLC_CSR_HS_RC));

        // store register value in format ready for write at restore (with proper WE bits)
        Core::ResourceId const &resId(sItr.getFirstResourceItem());
        store.push_back(new RegValByRsrc(resId, MPAT_CSR, MPAT_CSR_HS_RC_WE));
        store.push_back(new RegValByRsrc(resId, CLC_CSR, CLC_CSR_HS_RC_WE));
      }
    }
    ~SetRestoreModeParallel40() { // restore to default Parallel72 Mode
      Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
      Core::Register &reg(hwc.getRegister());
      for (RegValByRsrcList::const_iterator itr(store.begin()), iEnd(store.end()); itr != iEnd; ++itr) {
        RegValByRsrcList::value_type const &entry(*itr);
        reg.setResource(entry->resId);
        reg.write(entry->regAdr, entry->regVal);
      }
      store.clear();
    }
  private:
    struct RegValByRsrc {
      Core::ResourceId const &resId; // storing resId guarantees restoring for exact same resId
      unsigned int regAdr;
      unsigned int regVal;
      RegValByRsrc(Core::ResourceId const &resId, unsigned int regAdr, unsigned int regVal) :
        resId(resId), regAdr(regAdr), regVal(regVal), refCount(0) {
      }

      void incRefCount() { ++refCount; }
      void destroy()     { if (--refCount <= 0) delete this; }

    private:
      int refCount;
      ~RegValByRsrc() {}
    };
    typedef Cosmos::ManagedObjectVector<RegValByRsrc> RegValByRsrcList;
    RegValByRsrcList store;
  };
}


/************************************************************************
 * Parse the diag pattern file:
 ************************************************************************/
static void Parse(char const *fileName, bool NoLB, int direction)
{
  using namespace LTXC::MP1DiagPatPsr;

  testPatList.clear();

  MP1DiagPatternParser *mp1Parser(MP1DiagPatternParser::currentParser());
  mp1Parser->setStoreVecDatum(true);
  mp1Parser->parse(fileName, true);
  mp1Parser->setStoreVecDatum(false);

  if (verbose) {
    std::cout << *mp1Parser << std::endl;
  }

  //-----------------------------------------------------------------
  // Sequence Map;
  //-----------------------------------------------------------------
  for (SequenceMap::const_iterator str(mp1Parser->sequences.begin()),
       sEnd(mp1Parser->sequences.end()); str != sEnd; ++str)
  {
    Sequence const *const seq(str->second);

    // Main parallel segment order tables
    Playlist const &mainPlaylist(seq->getPlaylist(seq->mainPlaylistName));
    Cosmos::ArrayOfInt data;
    mainPlaylist.getIArray(data);
    int segSize   = data.size();
    int segAddr   = mainPlaylist.loadAddress;
    int attrFlags = mainPlaylist.attributesFlags;
    _DC   = (attrFlags >> 1) & 0x1;
    _FC   = (attrFlags >> 0) & 0x1;
    _SR   = (attrFlags >> 3) & 0x1;
    _IGNF = (attrFlags >> 2) & 0x1;

    if (verbose) {
      printf("**** Parallel Segment Order Table in SODIMM ****\n");
      printf("attrFlags = 0x%x\n", attrFlags);
      printf("DC        = %d\n", _DC);
      printf("FC        = %d\n", _FC);
      printf("SR        = %d\n", _SR);
      printf("IGNF      = %d\n", _IGNF);
      printf("SegAddr   = 0x%x\n", segAddr);
      printf("SegSize   = %d\n", segSize);
      for (int i=0; i<segSize; i++) {
        printf("SegData[%d]: 0x%x\n", i, data[i]);
      }
    }

    // Scan segment order tables
    if (!seq->scanPlaylistName.empty()) {
      Playlist const &scanPlaylist(seq->getPlaylist(seq->scanPlaylistName));
      Cosmos::ArrayOfInt data;
      scanPlaylist.getIArray(data);
      int scanAddr = scanPlaylist.loadAddress;

      if (verbose) {
        printf("ScanAddr = 0x%x\n", scanAddr);
      }
    }
  } //SequenceMap

  //-----------------------------------------------------------------
  // IOSet lookup table
  //-----------------------------------------------------------------
  Cosmos::ArrayOfInt data;
  mp1Parser->iosCurrent->getIArray(data);
  int iosSize = data.size();

  if (verbose) {
    printf("\n**** IOSet Lookup Table in IOS Memory ****\n");
    printf("IosSize = %d\n", iosSize);
    for (int i=0; i<iosSize; i++) {
      printf("IosData[%2d]: 0x%x\n", i, data[i]);
    }
  }

  //-----------------------------------------------------------------
  // Vector pattern:
  //-----------------------------------------------------------------
  //int NumOfPatBlocks = mp1Parser->patterns.size();
  //printf("NumOfPatBlock = %d\n", NumOfPatBlocks);
  int  fileVectSize = 0;
  int *filePatData[72];

  int patBlockIndx=0;
  for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
       sEnd(mp1Parser->patterns.end()); patItr != sEnd; ++patItr, ++patBlockIndx)
  {
    LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
    Cosmos::ArrayOfInt data;
    pat->getIArray(data);
    vectLoadAddr = pat->loadAddress;
    vectDataSize = data.size();
    fileVectSize = pat->vecDatums.size();

    VectorList vectors = pat->vectors;
    int /*userData,*/ opcode, operand;
    int totalCycleCnt =0;

    opcodeData.clear();
    operandData.clear();

    // iterate for each vector
    int currentCycle(0);
    for (VectorList::const_iterator vecItr(vectors.begin()), sEnd(vectors.end());
         vecItr != sEnd; ++vecItr)
    {
      int numUserVectors = (**vecItr).numUserVectors;
      //cout << "numUserVectors = " << numUserVectors << endl;
      totalCycleCnt = numUserVectors;

      int *vectorDataImage = (**vecItr).data;  // one set of 32 user vectors plus 8 opcodes and IO Sets
      int *channelData = vectorDataImage;

      // TODO:  Get rid of nested loop, and make this more efficient.
      for (int ch=0; ch<72; ++ch) {
        for (int v=0; v<numUserVectors; ++v) {
          int addr   = Vector::Datum[0];
          int offset = Vector::Datum[1];
          int mask   = Vector::Datum[2];
          // TODO:  account for channel number.
          //userData = ((channelData[ch]) >> (offset+v)) & mask;
          addr   = Vector::Opcode[0];
          offset = Vector::Opcode[1];
          mask   = Vector::Opcode[2];
          opcode = ((*(vectorDataImage+(addr+(v/8)))) >> (offset)) & mask;
          opcodeData.push_back(opcode);
          addr   = Vector::Operand[0];
          offset = Vector::Operand[1];
          mask   = Vector::Operand[2];
          operand = ((*(vectorDataImage+(addr+(v/8)))) >> (offset)) & mask;
          operandData.push_back(operand);
          if ((opcode == Vector::RPT) && (ch==0)) {
            int repeat_count = operand+1;
            for (int rpt=0; rpt<repeat_count; ++rpt) {
              ++totalCycleCnt;
              //userData.push_back(userData);
              opcodeData.push_back(opcode);
              operandData.push_back(1);
              ++currentCycle;
            }
          }
          //if (ch==0) {
          //  printf("ch[%2d][%2d]: userData=0x%08x, opcode=%d, operand=%d\n",
          //          ch, v, userData, opcode, operand);
          //}
        }
      }
      ++currentCycle;
    }
    //printf("totalCycleCnt = %d\n", totalCycleCnt);

    //-------------------------------------------
    // Vector pattern data information
    //-------------------------------------------
    if (verbose) {
      printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
      printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
      printf("vectDataSize = %d\n", vectDataSize);
      printf("fileVectSize = %d\n", fileVectSize);

      int vecIdx = 0;
      for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
           vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
           vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
      {
        std::string const &vecDatum(*vecDatumItr);
        printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
      }
      printf("\n");
    }

    for (int i=0; i<MAX_MEM_CH; i++) {
      filePatData[i] = new int[fileVectSize];
    }

    int vecIdx = 0;
    for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
         vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
         vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
    {
      std::string const &vecDatum(*vecDatumItr);

      // No Loadboard
      if (NoLB) {
        for (int ch=0; ch<MAX_MEM_CH; ++ch) {
          switch (vecDatum[ch]) {
            case '0': filePatData[71-ch][vecIdx] = 0; break;
            case '1': filePatData[71-ch][vecIdx] = 1; break;
            case 'L': filePatData[71-ch][vecIdx] = 0; break;
            case 'H': filePatData[71-ch][vecIdx] = 1; break;
          }
        }
      }

      // With Loadboard
      else {
        for (int ch=0; ch<MAX_MEM_CH; ++ch) {
          switch (vecDatum[ch]) {
            // 0 and 1 cover the possible values for drive pins.
            case '0': filePatData[71-ch][vecIdx] = 0; break;
            case '1': filePatData[71-ch][vecIdx] = 1; break;
            // H, L, and X are "don't care" for our purposes.
            default : filePatData[71-ch][vecIdx] = 2; break;
          }
        }
      }
    }

    //-------------------------------------------
    //Change pattern data
    //-------------------------------------------
    testVectCnt = fileVectSize;

    for (int i=0; i<MAX_MEM_CH; i++) {
      testPatData[i] = new int[testVectCnt];
      testPatList.push_back(testPatData[i]);
    }

    for (int v=0; v<testVectCnt; ++v)
    {
      for (int ch=0; ch<MAX_MEM_CH; ch++)
      {
        testPatData[ch][v] = filePatData[ch][v];
      }
    }

    for (int i=0; i<MAX_MEM_CH; i++) {
      delete[] filePatData[i];
    }

  } //PatternMap

  //-------------------------------------------
  // Print pattern data
  //-------------------------------------------
  if (verbose) {
    PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                  testVectCnt, testPatData, direction);
  }

}


/************************************************************************
 * Verify the capture count
 ************************************************************************/
static bool VerifyCount(const utl_IPinML& iPins,
                        const unsigned long long testVectCnt,
                        bool dlog, int verbose,
                        const int captureType)     // data or fail capture
{
  bool status=true;
  int expPinFailCnt    = 0;
  int expGlobalFailCnt = 0;
  int expCapFailCnt    = 0;
  unsigned long long  expCycleCntA = testVectCnt/4;

  status &= CheckFailPinCnt(iPins, expPinFailCnt, dlog);
  status &= CheckGlobalFailCnt(iPins, expGlobalFailCnt, dlog, verbose);
  status &= CheckCaptureFailCnt(iPins, expCapFailCnt, dlog, verbose);
  status &= CheckCycleCnt(iPins, expCycleCntA, dlog, verbose);
  status &= CheckTxVectorCnt(iPins, dlog, testVectCnt, verbose);
  status &= CheckRxVectorCnt(iPins, dlog, testVectCnt, verbose, captureType);

  return status;
}


/************************************************************************
 * Verify captured data
 ************************************************************************/
static bool VerifyData(const utl_IPinML& iPins,
                       const unsigned long long testVectCnt,
                       int direction, int verbose, int captureType)
{
  bool status=true;
  char strMsg[256];
  int  regAddr, wrData;
  using namespace LTXC::MP1DiagPatPsr;

  //-------------------------------------------------------
  // Force sequencer to a HALT state, and flush csc to dram
  //-------------------------------------------------------
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    regAddr = VGEN_CSR;
    wrData  = VGEN_CSR_CPU_HALT;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "VGEN_CSR_CPU_HALT", strMsg);

    regAddr = CSC_CSR;
    wrData  = CSC_CSR_FLUSH_NOW;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "CSC_CSR_FLUSH_NOW", strMsg);

    regAddr = CLC_CSR;
    wrData  = CLC_CSR_FLUSH_NOW;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "CLC_CSR_FLUSH_NOW", strMsg);
  }

  //-------------------------------------------------------
  // Check for busy
  //-------------------------------------------------------
  if (!(CheckCapBusy(iPins, verbose))) {
    return false;
  }

  //-------------------------------------------------------
  // Verify memory data
  //-------------------------------------------------------

  // Loop on all slots
  Resource txDutRsrc, rxDutRsrc;
  PinGroupFilter filtGrpByPin(iPins, 1);
  SlotIPinMLMap slotPinGrpByPinMap(filtGrpByPin.SlotPinMLGroupMap());
  SlotIPinMLMap::iterator slotPinItr;

  for (slotPinItr = slotPinGrpByPinMap.begin();
       slotPinItr!= slotPinGrpByPinMap.end(); slotPinItr++ )
  {
    utl_IPinML ThisSlotPinMl =((*slotPinItr).second);
    Core::Resource slotRsrc(ThisSlotPinMl.GetFilteredTesterBusResource());
    SlotRsrcIter slotItr(slotRsrc);
    HWContext::ResourcePusher slotPush(hwc, *slotItr);
    reg.setResource(hwc.getResource());
    int slot = slotItr.getSlotId();

    // Read raw data from xpat sodimm memory
    if (verbose) {
      int *rawData;
      rawData = new int[testVectCnt];
      status &= GetRxMemRawData(slot, reg, 0x0, testVectCnt, rawData, verbose, captureType);
      if (rawData) delete[] rawData;
    }

    // Read pattern data from xpat sodimm memory
    int *readPatData[MAX_MEM_CH];
    for (int i=0; i<MAX_MEM_CH; i++) {
      readPatData[i] = new int[testVectCnt];
    }
    status &= GetRxMemVectPattern(slot, reg, 0x0, testVectCnt, direction, 2,
                                  testPatData, readPatData, verbose, false,
                                  captureType);

    //----------------------------------------------
    // Debug print
    //----------------------------------------------
    if (verbose) {
      std::ostringstream ossTx[1024];
      std::ostringstream ossRx[1024];
      string strTx[1024];
      string strRx[1024];

      for (int vect=0; vect<testVectCnt; vect++)
      {
        for (int ch=71; ch>=0; ch--)
        {
          if ((testPatData[ch][vect] != 0) && (testPatData[ch][vect] != 1)){
            ossTx[vect] << strTx[vect] << ".";
            ossRx[vect] << strRx[vect] << readPatData[ch][vect];
          } else {
            ossTx[vect] << strTx[vect] << testPatData[ch][vect];
            ossRx[vect] << strRx[vect] << ".";
          }

        }
      }

      bool *err;
      bool dataFailed = false;
      err = new bool[testVectCnt];
      for (int vect=0; vect<testVectCnt; vect++) {
        err[vect] = false;
      }

      for (utl_IPinMLIter pIter=ThisSlotPinMl.Begin(); !pIter.End(); ++pIter)
      {
        int txDutPin = (*pIter).GetBoardChannel();
        int txMemCh  = GetMemCh(txDutPin);
        if (txMemCh == 99) {
          continue; // Skip unused pins
        }

        //int txMemCh  = ConvertDutPinToMemCh(txDutPin);
        //if (txMemCh == -1) {
        //  continue; // Skip unused pins
        //}

        // Skip compare pins (check the first vector)
        if (testPatData[txMemCh][0] == 2) {
          continue;
        }

        for (int vect=0; vect<testVectCnt; vect++)
        {
          int rxMemCh = GetRxMemCh(txMemCh);
          if (rxMemCh == 99) {
            continue;
          }

          if (testPatData[txMemCh][vect] != readPatData[rxMemCh][vect])
          {
            err[vect] = true;
            dataFailed = true;
          }
        }
      }

      if (dataFailed) {
        printf("-----------------------------------------------------------"
               "------------------------------\n");
        printf("                 PE6        PE5        PE4       PE3       "
               "PE2       PE1       PE0       \n");
        printf("-----------------------------------------------------------"
               "------------------------------\n");
      }

      for (int vect=0; vect<testVectCnt; vect++)
      {
        if (err[vect] == true) {
          printf("V%-4d: FAIL: Tx: %s\n", vect, ossTx[vect].str().c_str());
          printf("             Rx: %s\n\n", ossRx[vect].str().c_str());
        }
      }
      printf("\n");

      delete[] err;
    }

    // dlog
    for (utl_IPinMLIter pIter=ThisSlotPinMl.Begin(); !pIter.End(); ++pIter)
    {
      int failCnt  = 0;
      int txDutPin = (*pIter).GetBoardChannel();
      int rxDutPin = GetRxDutPin(txDutPin);

      int txMemCh  = GetMemCh(txDutPin);
      if (txMemCh == 99) {
        continue;
      }

      int rxMemCh = GetRxMemCh(txMemCh);
      if (rxMemCh == 99) {
        continue;
      }

      // Skip compare pins (check the first vector)
      if (testPatData[txMemCh][0] == 2) {
        continue;
      }

      string txDutPinName = GetDutPinName(txDutPin);
      string rxDutPinName = GetDutPinName(rxDutPin);

      int logVectCnt=0;
      for (int vect=0; vect<testVectCnt; vect++)
      {
        if (testPatData[txMemCh][vect] != readPatData[rxMemCh][vect]) {
          failCnt++;
        }

        logVectCnt++;
      }
      //printf("logVectCnt = %d\n", logVectCnt);

      int passCnt = logVectCnt - failCnt;
      snprintf(strMsg,sizeof(strMsg),"Num of vectors passed (%s->%s) "
              "(%2d->%2d)", txDutPinName.c_str(), rxDutPinName.c_str(),
              txDutPin, rxDutPin);
      status &= GenericDlog::DLog(-1, slot, rxDutPin, passCnt, logVectCnt,
                           logVectCnt, logVectCnt, DCV::DLOG_SCALE_NONE,
                           DCV::DLOG_UNIT_INT, strMsg);
    }

    // Deallocate the array
    for (int i=0; i<MAX_MEM_CH; i++) {
      delete[] readPatData[i];
    }
  }

#if 0
  // Deallocate the array
  for (int i=0; i<MAX_MEM_CH; i++) {
    delete[] testPatData[i];
  }
#endif

  return status;
}

/************************************************************************
 * Verify captured data
 ************************************************************************/
static bool VerifyDataNoLB(const utl_IPinML& iPins,
                           const unsigned long long testVectCnt,
                           int direction, int verbose, int captureType)
{
  bool status=true;
  char strMsg[256];
  int  regAddr, wrData;
  using namespace LTXC::MP1DiagPatPsr;

  //-------------------------------------------------------
  // Force sequencer to a HALT state, and flush csc to dram
  //-------------------------------------------------------
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    regAddr = VGEN_CSR;
    wrData  = VGEN_CSR_CPU_HALT;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "VGEN_CSR_CPU_HALT", strMsg);

    regAddr = CSC_CSR;
    wrData  = CSC_CSR_FLUSH_NOW;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "CSC_CSR_FLUSH_NOW", strMsg);

    regAddr = CLC_CSR;
    wrData  = CLC_CSR_FLUSH_NOW;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "CLC_CSR_FLUSH_NOW", strMsg);
  }

  //-------------------------------------------------------
  // Check for busy
  //-------------------------------------------------------
  if (!(CheckCapBusy(iPins, verbose))) {
    return false;
  }

  //-------------------------------------------------------
  // Verify memory data
  //-------------------------------------------------------

  // Loop on all slots
  PinGroupFilter filtGrpByPin(iPins, 1);
  SlotIPinMLMap slotPinGrpByPinMap(filtGrpByPin.SlotPinMLGroupMap());
  SlotIPinMLMap::iterator slotPinItr;

  for (slotPinItr = slotPinGrpByPinMap.begin();
       slotPinItr!= slotPinGrpByPinMap.end(); slotPinItr++ )
  {
    utl_IPinML ThisSlotPinMl =((*slotPinItr).second);
    Core::Resource slotRsrc(ThisSlotPinMl.GetFilteredTesterBusResource());
    SlotRsrcIter slotItr(slotRsrc);
    HWContext::ResourcePusher slotPush(hwc, *slotItr);
    reg.setResource(hwc.getResource());
    int slot = slotItr.getSlotId();

    // Read raw data from xpat sodimm memory
    if (verbose) {
      int *rawData;
      rawData = new int[testVectCnt];
      status &= GetRxMemRawData(slot, reg, 0x0, testVectCnt, rawData, verbose, captureType);
      if (rawData) delete[] rawData;
    }

    // Read pattern data from xpat sodimm memory
    int *readPatData[MAX_MEM_CH];
    for (int i=0; i<MAX_MEM_CH; i++) {
      readPatData[i] = new int[testVectCnt];
    }
    status &= GetRxMemVectPattern(slot, reg, 0x0, testVectCnt, direction, 2,
                                  testPatData, readPatData, verbose, true,
                                  captureType);

    //----------------------------------------------
    // Debug print
    //----------------------------------------------
    if (verbose) {
      std::ostringstream ossTx[1024];
      std::ostringstream ossRx[1024];
      string strTx[1024];
      string strRx[1024];

      for (int vect=0; vect<testVectCnt; vect++)
      {
        for (int ch=71; ch>=0; ch--)
        {
          if ((testPatData[ch][vect] != 0) && (testPatData[ch][vect] != 1)){
            ossTx[vect] << strTx[vect] << ".";
            ossRx[vect] << strRx[vect] << readPatData[ch][vect];
          } else {
            ossTx[vect] << strTx[vect] << testPatData[ch][vect];
            ossRx[vect] << strRx[vect] << ".";
          }

        }
      }

      bool *err;
      bool dataFailed = false;
      err = new bool[testVectCnt];
      for (int vect=0; vect<testVectCnt; vect++) {
        err[vect] = false;
      }

      for (utl_IPinMLIter pIter=ThisSlotPinMl.Begin(); !pIter.End(); ++pIter)
      {
        int txDutPin = (*pIter).GetBoardChannel();
        int txMemCh  = GetMemCh(txDutPin);
        if (txMemCh == 99) {
          continue;
        }
        //printf("txDutPin = %d, txMemCh = %d\n", txDutPin, txMemCh);

        for (int vect=0; vect<testVectCnt; vect++)
        {
          if (testPatData[txMemCh][vect] != readPatData[txMemCh][vect])
          {
            err[vect] = true;
            dataFailed = true;
          }
        }
      }

      if (dataFailed) {
        printf("-----------------------------------------------------------"
               "------------------------------\n");
        printf("                 PE6        PE5        PE4       PE3       "
               "PE2       PE1       PE0       \n");
        printf("-----------------------------------------------------------"
               "------------------------------\n");
      }

      for (int vect=0; vect<testVectCnt; vect++)
      {
        if (err[vect] == true) {
          printf("V%-4d: FAIL: Tx: %s\n", vect, ossTx[vect].str().c_str());
          printf("             Rx: %s\n\n", ossRx[vect].str().c_str());
        }
      }
      printf("\n");

      delete[] err;
    }

    // dlog
    for (utl_IPinMLIter pIter=ThisSlotPinMl.Begin(); !pIter.End(); ++pIter)
    {
      int failCnt  = 0;
      int txDutPin = (*pIter).GetBoardChannel();
      int txMemCh  = GetMemCh(txDutPin);
      if (txMemCh == 99) {
        continue;
      }

      string txDutPinName = GetDutPinName(txDutPin);

      int logVectCnt=0;
      for (int vect=0; vect<testVectCnt; vect++)
      {
        if (testPatData[txMemCh][vect] != readPatData[txMemCh][vect]) {
          failCnt++;
        }

        logVectCnt++;
      }
      //printf("logVectCnt = %d\n", logVectCnt);

      int passCnt = logVectCnt - failCnt;
      snprintf(strMsg,sizeof(strMsg),"Num of vectors passed (%s)",
               txDutPinName.c_str());
      status &= GenericDlog::DLog(-1, slot, txDutPin, passCnt, logVectCnt,
                           logVectCnt, logVectCnt, DCV::DLOG_SCALE_NONE,
                           DCV::DLOG_UNIT_INT, strMsg);
    }

    // Deallocate the array
    for (int i=0; i<MAX_MEM_CH; i++) {
      delete[] readPatData[i];
    }
  }

  return status;
}

/************************************************************************
 * Verify the captured count and data
 ************************************************************************/
static bool Verify(const utl_IPinML& iPins, bool NoLB, int direction,
                   bool checkCnt, int verbose, int captureType)
{
  bool status=true;

  // Verify pattern count:
  status &= VerifyCount(iPins, testVectCnt, checkCnt, verbose, captureType);

  // Verify pattern data:
  if (NoLB) {
    status &= VerifyDataNoLB(iPins, testVectCnt, direction, verbose, captureType);
  } else {
    status &= VerifyData(iPins, testVectCnt, direction, verbose, captureType);
  }

  return status;
}


/************************************************************************
 * StartPatternTest()
 ************************************************************************/
static bool StartPatternTest(const utl_IPinML& iPins, char const *fileName,
                      char const *seqName, double timeout, int direction,
                      bool checkCnt, bool NoLB, int captureType)
{
  // Parse data from pattern file:
  Parse(fileName, NoLB, direction);

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, NoLB, testVectCnt, _DC, verbose)) {
    return false;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName, verbose)) {
    return false;
  }

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return false;
    }
  }

  // Start pattern sequencer:
  if (!Start(iPins, seqName, timeout, true, true, verbose)) {
    return false;
  }

  // Verify pattern counters and data:
  if (!Verify(iPins, NoLB, direction, checkCnt, verbose, captureType)) {
    return false;
  }

  return true;
}


///////////////////////////////////////////////////////////////////////////
/////////////////// PE FUNC SETUP           ///////////////////////////////
///////////////////////////////////////////////////////////////////////////
// Setup is intended for initializing hardware.
// It is called before Execute() and once per task execution.
DCVAPI::DiagStatus MPT_PatLB_Setup::Execute(const utl_IPinML& iPins)
{
  bool status=true;

  // Get task parameters
  GenericDlog::useRegistry(MPT_vrf_Registry);
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  PAT_DIAG_DEBUG(verbose, "PatLB: Setup", "");

  // Check load board
  //status &= CheckLoadBoard(iPins, verbose);
  if (status) {
    isLbBrdCorrect = true;
  } else {
    isLbBrdCorrect = false;
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Setup
  SaveOrigRegVal(iPins, verbose);      // Save original register values
  FullReset(iPins, verbose);           // Reset drivers
  SerdesReset(iPins, verbose);         // Reset serdes
  PatternTrainingInit(iPins);          // Training init
  DcvPatternSetup(iPins, verbose);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


///////////////////////////////////////////////////////////////////////////
/////////////////// PE FUNC CLEANUP         ///////////////////////////////
///////////////////////////////////////////////////////////////////////////
// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute().
DCVAPI::DiagStatus MPT_PatLB_Cleanup::Execute(const utl_IPinML& iPins)
{
  bool status=true;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  Unload(iPins);                         // Abort and unload the pattern file
  DcvPatternCleanup(iPins);              // Disconnect and Cleanup
  FullReset(iPins, verbose);             // Reset drivers
  RestoreOrigRegVal(iPins, verbose);     // Restore original regiser values

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


///////////////////////////////////////////////////////////////////////////
/////////// PATTERN ALL 1 TEST     ////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
DCVAPI::DiagStatus MPT_PatLB_All1::Execute(const utl_IPinML& iPins)
{
  int  direction;
  bool status=true;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("PatLB: All 1");
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Direction", direction);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  //-------------------------------------------------------------
  // Direction: PE0 -> PE1
  //            PE2 -> PE3
  //            PE4 -> PE5,6
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 1)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_All_1_Dir1.pat");

    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  //-------------------------------------------------------------
  // Direction: PE1 -> PE0
  //            PE3 -> PE2
  //            PE6 -> PE4,5
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 2)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_All_1_Dir2.pat");

    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

#if 0
  //-------------------------------------------------------------
  // Direction: PE5 -> PE4,6
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 3)) {
    fileName = GetPatternFilePath("dcv", Pattern_All_1_Dir3.pat);
    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }
#endif

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


///////////////////////////////////////////////////////////////////////////
/////////// PATTERN ALL 0 TEST             ////////////////////////////////
///////////////////////////////////////////////////////////////////////////
DCVAPI::DiagStatus MPT_PatLB_All0::Execute(const utl_IPinML& iPins)
{
  int  direction;
  bool status=true;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("PatLB: All 0");
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Direction", direction);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  //-------------------------------------------------------------
  // Direction: PE0 -> PE1
  //            PE2 -> PE3
  //            PE4 -> PE5,6
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 1)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_All_0_Dir1.pat");

    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  //-------------------------------------------------------------
  // Direction: PE1 -> PE0
  //            PE3 -> PE2
  //            PE6 -> PE4,5
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 2)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_All_0_Dir2.pat");

    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


///////////////////////////////////////////////////////////////////////////
/////////// WALKING 0 PATTERN TEST         ////////////////////////////////
///////////////////////////////////////////////////////////////////////////
DCVAPI::DiagStatus MPT_PatLB_Walk0::Execute(const utl_IPinML& iPins)
{
  int  direction;
  bool status=true;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("PatLB: Walking 0");
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Direction", direction);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  //-------------------------------------------------------------
  // Direction: PE0 -> PE1
  //            PE2 -> PE3
  //            PE4 -> PE5,6
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 1)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_Walking_0_Dir1.pat");

    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  //-------------------------------------------------------------
  // Direction: PE1 -> PE0
  //            PE3 -> PE2
  //            PE6 -> PE4,5
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 2)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_Walking_0_Dir2.pat");

    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

///////////////////////////////////////////////////////////////////////////
/////////// WALKING 1 PATTERN TEST         ////////////////////////////////
///////////////////////////////////////////////////////////////////////////
DCVAPI::DiagStatus MPT_PatLB_Walk1::Execute(const utl_IPinML& iPins)
{
  int  direction;
  bool status=true;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("PatLB: Walking 1");
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Direction", direction);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  //-------------------------------------------------------------
  // Direction: PE0 -> PE1
  //            PE2 -> PE3
  //            PE4 -> PE5,6
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 1)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_Walking_1_Dir1.pat");
    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  //-------------------------------------------------------------
  // Direction: PE1 -> PE0
  //            PE3 -> PE2
  //            PE6 -> PE4,5
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 2)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_Walking_1_Dir2.pat");

    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

///////////////////////////////////////////////////////////////////////////
/////////// WALKING 1/0 SHORT PATTERN TEST ////////////////////////////////
///////////////////////////////////////////////////////////////////////////
DCVAPI::DiagStatus MPT_PatLB_Walk10Short::Execute(const utl_IPinML& iPins)
{
  int  direction;
  bool status=true;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("PatLB: Walking 10 Short");
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Direction", direction);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  //-------------------------------------------------------------
  // Direction: PE0 -> PE1
  //            PE2 -> PE3
  //            PE4 -> PE5,6
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 1)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_Walking_01_Short_Dir1.pat");

    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  //-------------------------------------------------------------
  // Direction: PE1 -> PE0
  //            PE3 -> PE2
  //            PE6 -> PE4,5
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 2)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_Walking_01_Short_Dir2.pat");

    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

///////////////////////////////////////////////////////////////////////////
/////////// WALKING 1/0 LONG PATTERN TEST /////////////////////////////////
///////////////////////////////////////////////////////////////////////////
DCVAPI::DiagStatus MPT_PatLB_Walk10Long::Execute(const utl_IPinML& iPins)
{
  int  direction;
  bool status=true;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("PatLB: Walking 10 Long");
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Direction", direction);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  //-------------------------------------------------------------
  // Direction: PE0 -> PE1
  //            PE2 -> PE3
  //            PE4 -> PE5,6
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 1)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_Walking_01_Long_Dir1.pat");

    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  //-------------------------------------------------------------
  // Direction: PE1 -> PE0
  //            PE3 -> PE2
  //            PE6 -> PE4,5
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 2)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_Walking_01_Long_Dir2.pat");
    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


///////////////////////////////////////////////////////////////////////////
/////////// TOGGLE PATTERN TEST ///////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
DCVAPI::DiagStatus MPT_PatLB_Toggle::Execute(const utl_IPinML& iPins)
{
  int  direction;
  bool status=true;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("PatLB: Toggle");
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Direction", direction);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  //-------------------------------------------------------------
  // Direction: PE0 -> PE1
  //            PE2 -> PE3
  //            PE4 -> PE5,6
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 1)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_Toggle_Dir1.pat");

    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  //-------------------------------------------------------------
  // Direction: PE1 -> PE0
  //            PE3 -> PE2
  //            PE6 -> PE4,5
  //-------------------------------------------------------------
  if ((direction == 0) || (direction == 2)) {
    std::string fileName = GetPatternFilePath("mpt", "Pattern_Toggle_Dir2.pat");

    status &= StartPatternTest(iPins, fileName.c_str(), "mySeq1", 1.0, direction,
                               false, false, DCV::DataCapture);
    Unload(iPins);
  }

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


///////////////////////////////////////////////////////////////////////////
/////////////////// PE FUNC SETUP (No LB)   ///////////////////////////////
///////////////////////////////////////////////////////////////////////////
// Setup is intended for initializing hardware.
// It is called before Execute() and once per task execution.
DCVAPI::DiagStatus MPT_PatNoLB_Setup::Execute(const utl_IPinML& iPins)
{
  bool status=true;

  // Get task parameters
  GenericDlog::useRegistry(MPT_vrf_Registry);
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  PAT_DIAG_DEBUG(verbose, "PatNoLB: Setup", "");

  SaveOrigRegVal(iPins, verbose);       // Save original register values
  FullReset(iPins, verbose);            // Reset drivers
  SerdesReset(iPins, verbose);          // Reset serdes
  PatternTrainingInit(iPins);           // Training init
  DcvPatternSetup(iPins, verbose);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


///////////////////////////////////////////////////////////////////////////
/////////////////// PE FUNC CLEANUP (No LB) ///////////////////////////////
///////////////////////////////////////////////////////////////////////////
// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute().
DCVAPI::DiagStatus MPT_PatNoLB_Cleanup::Execute(const utl_IPinML& iPins)
{
  bool status=true;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  PAT_DIAG_DEBUG(verbose, "PatNoLB: Cleanup", "");

  Unload(iPins);                         // Abort and unload the pattern file
  DcvPatternCleanup(iPins);              // Disconnect and Cleanup
  FullReset(iPins, verbose);             // Reset drivers
  RestoreOrigRegVal(iPins, verbose);     // Restore original regiser values

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

namespace {

//NOTE: Should consider putting these two functions into a
//helper class so other tasks can use them.

// Setup capture memory to capture all cycles (data, not fails),
// and to use default pin / channel packing.
// This code adapted from MPT_PatternSupport.cpp
// Args
//   hwc - current testerbus hardware context
//   startAddr - starting location in capture memory
//   length    - number of entries (cycles) to dump
void setupCaptureMemory(Core::HWContext &hwc,
	unsigned const capStartAddr, unsigned const length)
{
  unsigned const captureType = 1;   // corresponds with reg CLC_PTR bit 29 (DATA_MD)
  // TODO:  Clear capture memory ?

  //----------------------------------------------------
  // Sequencer setup
  //----------------------------------------------------
  Core::Resource rsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(*sItr);

    reg.write(CSC_DATA_PTR, capStartAddr);
    reg.write(CGEN_DATA_LEN, length);  // limit how many vectors to capture

    //Clear BUSY bit in CSC_CSR
    //reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);
    reg.write(CSC_CSR, CSC_CSR_CSC_RST);

    //Setup triggers/arms to trig always for DC, not FC
    if (captureType == 1) {
      reg.write(CGEN_INPUT_FILT_CSR,
                CGEN_INPUT_FILT_CSR_QUAL_WE                |
                0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // disable FC
                1 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC always
                CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
                2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
                1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always

    //Setup triggers/arms to trig always for FC, not DC
    } else {
      reg.write(CGEN_INPUT_FILT_CSR,
                CGEN_INPUT_FILT_CSR_QUAL_WE                |
                1 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // FC always
                0 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // disable DC
                CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
                2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
                1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always
    }
  }

  return;
}

// Display capture memory contents, for debug purposes.
// This code adapted from MPT_PatternSupport.cpp
// It assumes capture is set up to capture all cycles (data),
// and all channels mapped 1:1 (packed 0-71 in capture memory).
// Args
//   hwc - current testerbus hardware context
//   startAddr - starting location in capture memory
//   length    - number of entries (cycles) to dump
void dumpCaptureMemory(Core::HWContext &hwc,
	unsigned const startAddr,
	unsigned const length)
{
  char dlogMsg[256];
	Core::Register &reg(hwc.getRegister());
  unsigned const DataCapture = 1;   // corresponds with reg CLC_PTR bit 29 (DATA_MD)
  unsigned const verbose = 1;
  unsigned const wordn = 2;   // use default 72-bit capture memory packing

  if (startAddr > CLC_PTR_ADR) {
    snprintf(dlogMsg, sizeof(dlogMsg), "dumpCaptureMemory() "
            ": startAddr = 0x%x, max = 0x%x", startAddr, CLC_PTR_ADR);
		COSMOS_THROW(Cosmos::OutOfBounds, "", dlogMsg);
  }

	for (Core::SegmentRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr)
	{
		int slot = (*sItr).getSlotId();
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(*sItr);

		cout << "CGEN_INPUT_FILT_CSR = 0x" << hex << reg.read(CGEN_INPUT_FILT_CSR) << endl;
		// Write the start address
		unsigned data = ((startAddr & CLC_PTR_ADR) << CLC_PTR_ADR_OFFSET) |
										((DataCapture) << CLC_PTR_DATA_MD_OFFSET) ;
		reg.write(CLC_PTR, data);
		snprintf(dlogMsg, sizeof(dlogMsg), "Slot %-2d: reg=0x%04x, wrData=0x%08x",
						slot, CLC_PTR, startAddr & CLC_PTR_ADR);
		std::cout <<  "Capture memory start address " << dlogMsg << std::endl;

		// Read memory data
		int *vectAddr = new int[length];
		int *cycleCnt = new int[length];
		int *pinData0 = new int[length];
		int *pinData1 = new int[length];
		int *pinData2 = new int[length];
		int *pinData3 = new int[length];
		memset(vectAddr, 0, length*sizeof(int));
		memset(cycleCnt, 0, length*sizeof(int));
		memset(pinData0, 0, length*sizeof(int));
		memset(pinData1, 0, length*sizeof(int));
		memset(pinData2, 0, length*sizeof(int));
		memset(pinData3, 0, length*sizeof(int));

		// The number of words to read from capture memory varies depending on the
		// setup of DCM_MAP_P.WORDN.
		// 1 word for 32 bit map
		if (wordn == 0) {
			for (int i=0; i<length; i++)
			{
				vectAddr[i] = reg.read(CLC_DAT_0); //Vector addr
				cycleCnt[i] = reg.read(CLC_DAT_0); //Cycle count
				pinData0[i] = reg.read(CLC_DAT_0); //Vector ch31-0
			}
		}
		// 2 word for 64 bit map
		else if (wordn == 1) {
			for (int i=0; i<length; i++)
			{
				vectAddr[i] = reg.read(CLC_DAT_0); //Vector addr
				cycleCnt[i] = reg.read(CLC_DAT_0); //Cycle count
				pinData0[i] = reg.read(CLC_DAT_0); //Vector ch31-0
				pinData1[i] = reg.read(CLC_DAT_0); //Vector ch63-32
			}
		}
		// 3 word for 96 bit map
		else if (wordn == 2) {
			for (int i=0; i<length; i++)
			{
				vectAddr[i] = reg.read(CLC_DAT_0); //Vector addr
				cycleCnt[i] = reg.read(CLC_DAT_0); //Cycle count
				pinData0[i] = reg.read(CLC_DAT_0); //Vector ch31-0
				pinData1[i] = reg.read(CLC_DAT_0); //Vector ch63-32
				pinData2[i] = reg.read(CLC_DAT_0); //Vector ch71-64
			}
		}
		// 4 word for 128 bit map
		else if (wordn == 3) {
			for (int i=0; i<length; i++)
			{
				vectAddr[i] = reg.read(CLC_DAT_0); //Vector addr
				cycleCnt[i] = reg.read(CLC_DAT_0); //Cycle count
				pinData0[i] = reg.read(CLC_DAT_0); //Vector ch31-0
				pinData1[i] = reg.read(CLC_DAT_0); //Vector ch63-32
				pinData2[i] = reg.read(CLC_DAT_0); //Vector ch71-64
				pinData3[i] = reg.read(CLC_DAT_0); //Vector ch127-72
			}
		}

		// Print vector address and cycle count
		if (verbose) {
				printf("\n=============================================================================================\n");
				printf("SLOT %d: XPAT (CLC_DAT_0)\n", slot);
				printf("    Vect Address, Cycle Count,     Data0,      Data1,     Data2\n");
				printf("=============================================================================================\n");

				for (int i=0; i<length; i++)
				{
					printf(" %-3d:  0x%08x, 0x%08x, 0x%08x, 0x%08x, "
								 "0x%08x", i, vectAddr[i], cycleCnt[i],
								 pinData0[i], pinData1[i], pinData2[i]);
					// Also print the port-representative pins (including 69 and 81),
					// separated by spaces.  It's the same data as already printed, but
					// easier to read.
					printf("  %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
						((pinData0[i] >>  0) & 0x1),
						((pinData0[i] >>  9) & 0x1),
						((pinData0[i] >> 10) & 0x1),
						((pinData0[i] >> 19) & 0x1),
						((pinData0[i] >> 20) & 0x1),
						((pinData0[i] >> 29) & 0x1),
						((pinData0[i] >> 30) & 0x1),
						((pinData1[i] >> (39-32)) & 0x1),
						((pinData1[i] >> (40-32)) & 0x1),
						((pinData1[i] >> (49-32)) & 0x1),
						((pinData1[i] >> (50-32)) & 0x1),
						((pinData1[i] >> (59-32)) & 0x1),
						((pinData1[i] >> (60-32)) & 0x1),
						((pinData1[i] >> (61-32)) & 0x1),
						((pinData2[i] >> (70-64)) & 0x1),
						((pinData2[i] >> (71-64)) & 0x1)
					);
				}
		}

		// deallocate the array
		delete[] vectAddr;
		delete[] cycleCnt;
		delete[] pinData0;
		delete[] pinData1;
		delete[] pinData2;
		delete[] pinData3;
	}  // for sItr

  return ;
}

};


//*************************************************************************
// Run a user-specified pattern via the Diagnostic Pattern Loader
//*************************************************************************
DCVAPI::DiagStatus MPT_PatNoLB_UserPat::Execute(const utl_IPinML& iPins)
{
	const char *fileName(0);
	const char *sequenceName(0);
	bool status=true;
	double Vil = 0.0;
	double Vih = 3.0;
	double Voh = 1.5;
	double Vtt = 1.5;
	double dutPeriod = 1.875e-09;
	unsigned repDecRate = 1;
	unsigned int capMemAddr  = 0;
	unsigned int capMemDepth = 32;
	int DA_FD_vern = -1;
	int EN_FD_vern = -1;
	int CMP_FD_vern = -1;
	int pin_state_cmp_en = -1;
	int parallel40(0);

	GenericDlog::useRegistry(MPT_vrf_Registry);
	GenericDlog::DLogTestTitle("PatNoLB: User-specified Diagnostic Pattern Vrf");
	DiagSupportLib::GetCharParameter("Verbose", verbose);
	DiagSupportLib::GetCharParameter("Vil", Vil);
	DiagSupportLib::GetCharParameter("Vih", Vih);
	DiagSupportLib::GetCharParameter("Voh", Voh);
	DiagSupportLib::GetCharParameter("Vtt", Vtt);
	DiagSupportLib::GetCharParameter("DUT_Period", dutPeriod);
	DiagSupportLib::GetCharParameter("RepDec_Rate", repDecRate);
	DiagSupportLib::GetCharParameter("Capture_Memory_Addr",   capMemAddr);
	DiagSupportLib::GetCharParameter("Capture_Memory_Length", capMemDepth);  // # of SEQ cycles
	DiagSupportLib::GetCharParameter("DA_FD_Vernier",  DA_FD_vern);
	DiagSupportLib::GetCharParameter("EN_FD_Vernier",  EN_FD_vern);
	DiagSupportLib::GetCharParameter("CMP_FD_Vernier", CMP_FD_vern);
	DiagSupportLib::GetCharParameter("Parallel40", parallel40);
	DiagSupportLib::GetCharParameter("Pattern_File_Name", fileName);
    std::string fileName2 = GetPatternFilePath("mpt", fileName);
	bool const isParallel40(!!parallel40);
	DiagSupportLib::GetCharParameter("Sequence_Name", sequenceName);
	char sequenceName2[1024];
	strncpy(sequenceName2, sequenceName, sizeof(sequenceName2));
	cout << "Working with pattern file:  " << fileName2.c_str() ;
	cout << " and sequence name:  " << sequenceName2 << endl;
	// Value to be applied in register PIN_STATE to all selected pins:
	// 0=disable, 1=enable, -1=do not change.
	DiagSupportLib::GetCharParameter("PIN_STATE_CMP_EN", pin_state_cmp_en);

	Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrc);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(rsrc);

	SetRestoreModeParallel40 parallelMode(hwc, isParallel40);

	MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());
	if (dutPeriod >= 0.0) {
		loader-> setPeriod(hwc, dutPeriod, repDecRate);
		cout << "DUT period from char parameter = " << dutPeriod << ", freq = " << (1.0/dutPeriod)
			<< ", RepDec rate = " << repDecRate << endl;
	}

	loader->load(fileName2.c_str(), hwc, true, isParallel40);

	// Set user-specified levels
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	DIGITAL.SetVih (pins, Vih);  //Drive high
	DIGITAL.SetVil (pins, Vil);  //Drive low
	DIGITAL.SetVoh (pins, Voh);  //Compare
	DIGITAL.SetVref (pins, Vtt);  //Vtt / Vref
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	{
		for (Core::SegmentRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr)
		{
			reg.setResource(*sItr);

		// Program the verniers with the user-specified values.
		if (DA_FD_vern >= 0)
			reg.write(PE_CH_DA_DLY,
				(PE_CH_DA_DLY_D_FD_WE   | ((DA_FD_vern  << PE_CH_DA_DLY_D_FD_OFFSET)  & PE_CH_DA_DLY_D_FD)));
		if (EN_FD_vern >= 0)
			reg.write(PE_CH_EN_DLY,
				(PE_CH_EN_DLY_EN_FD_WE  | ((EN_FD_vern  << PE_CH_EN_DLY_EN_FD_OFFSET) & PE_CH_EN_DLY_EN_FD)));
		if (CMP_FD_vern >= 0)
			reg.write(PE_CH_CMP_DLY,
				(PE_CH_CMP_DLY_CA_FD_WE | ((CMP_FD_vern << PE_CH_CMP_DLY_CA_FD_OFFSET)& PE_CH_CMP_DLY_CA_FD)));
		// Enable or disable pin fail counters for all selected pins, as requested
		// via char param.
		if (pin_state_cmp_en >= 0) {
			reg.write(PIN_STATE,
				(PIN_STATE_CMP_EN_WE | ((pin_state_cmp_en << PIN_STATE_CMP_EN_OFFSET) & PIN_STATE_CMP_EN)));
		}
		}  // for sItr
	}

	try {
		// Dlog to create a breakpoint.
		GenericDlog::DLogPassMessage(-1 /*slot*/, TR_NO_INT /*chan*/,
				333 /*test ID*/,
				"Pipe Alignment completed", "");

		loader->load(fileName2.c_str(), hwc, true, isParallel40);
		reg.setResource(rsrc);
		if (capMemDepth > 0) {
			setupCaptureMemory(hwc, capMemAddr, capMemDepth);
		}
		// Start pattern execution, without the usual checking and verbose data
		// dumps provided by "Start."
		loader->start(sequenceName2, hwc, 0.0, true);
		Cosmos::MicroSecDelay::wait(10000);
		//loader->abort(hwc);
		reg.setResource(rsrc);

		// Display Cycle counter, fail counter, and capture memory.
		DisplayCounters(iPins);
		if (capMemDepth > 0) {
			dumpCaptureMemory(hwc, capMemAddr, capMemDepth);
		}

		// Datalog a message indicating pattern exec done.  This makes the diag
		// summary behave correctly (i.e. it will show a pass), and it allows the
		// use of DCV breakpoints.
		char dlogMsg[256];
		snprintf(dlogMsg, sizeof(dlogMsg), "User pattern %s", fileName2.c_str());
		int previousSlot = -1;
		int slot;
		for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
			slot = (*pIter).GetBoardSlot();
			if (slot == previousSlot) {
				continue;
			}
			previousSlot = slot;
			status &= GenericDlog::DLog(100, slot, 0,
				0, 0, 0, 0,   // actual, expect, lower, upper
				DCV::DLOG_SCALE_NONE,
				DCV::DLOG_UNIT_INT, dlogMsg);
		}
	}
	catch (...) {
		loader->abort(hwc);
		DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
		throw;
	}
	loader->abort(hwc);
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

	loader->unload(hwc);

	return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// Run a user-specified pattern via the Diagnostic Pattern Loader
// The pattern file must have a timing block, because this task does not call
// SetPeriod.
//*************************************************************************
DCVAPI::DiagStatus MPT_PatNoLB_UserPatTimingBlock::Execute(const utl_IPinML& iPins)
{
	const char *fileName(0);
	const char *sequenceName(0);
	bool status=true;
	double Vil = 0.0;
	double Vih = 3.0;
	double Voh = 1.5;
	double Vtt = 1.5;
	unsigned repDecRate = 1;
	unsigned int capMemAddr  = 0;
	unsigned int capMemDepth = 32;
	int DA_FD_vern = -1;
	int EN_FD_vern = -1;
	int CMP_FD_vern = -1;
	int pin_state_cmp_en = -1;
	int parallel40(0);

	GenericDlog::useRegistry(MPT_vrf_Registry);
	GenericDlog::DLogTestTitle("PatNoLB: User-spec Pattern with Timing Block Vrf");
	DiagSupportLib::GetCharParameter("Verbose", verbose);
	DiagSupportLib::GetCharParameter("Vil", Vil);
	DiagSupportLib::GetCharParameter("Vih", Vih);
	DiagSupportLib::GetCharParameter("Voh", Voh);
	DiagSupportLib::GetCharParameter("Vtt", Vtt);
	DiagSupportLib::GetCharParameter("RepDec_Rate", repDecRate);
	DiagSupportLib::GetCharParameter("Capture_Memory_Addr",   capMemAddr);
	DiagSupportLib::GetCharParameter("Capture_Memory_Length", capMemDepth);  // # of SEQ cycles
	DiagSupportLib::GetCharParameter("DA_FD_Vernier",  DA_FD_vern);
	DiagSupportLib::GetCharParameter("EN_FD_Vernier",  EN_FD_vern);
	DiagSupportLib::GetCharParameter("CMP_FD_Vernier", CMP_FD_vern);
	DiagSupportLib::GetCharParameter("Parallel40", parallel40);
	DiagSupportLib::GetCharParameter("Pattern_File_Name", fileName);
    std::string fileName2 = GetPatternFilePath("mpt", fileName);
	bool const isParallel40(!!parallel40);
	DiagSupportLib::GetCharParameter("Sequence_Name", sequenceName);
	char sequenceName2[1024];
	strncpy(sequenceName2, sequenceName, sizeof(sequenceName2));
	cout << "Working with pattern file:  " << fileName2 ;
	cout << " and sequence name:  " << sequenceName2 << endl;
	// Value to be applied in register PIN_STATE to all selected pins:
	// 0=disable, 1=enable, -1=do not change.
	DiagSupportLib::GetCharParameter("PIN_STATE_CMP_EN", pin_state_cmp_en);

	Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrc);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(rsrc);

	SetRestoreModeParallel40 parallelMode(hwc, isParallel40);

	MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());
	loader->load(fileName2.c_str(), hwc, true, isParallel40);

	// Set user-specified levels
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	DIGITAL.SetVih (pins, Vih);  //Drive high
	DIGITAL.SetVil (pins, Vil);  //Drive low
	DIGITAL.SetVoh (pins, Voh);  //Compare
	DIGITAL.SetVref (pins, Vtt);  //Vtt / Vref
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	{
		for (Core::SegmentRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr)
		{
			Core::HWContext::ResourcePusher pushit(hwc, *sItr);
			reg.setResource(*sItr);

		// Program the verniers with the user-specified values.
		if (DA_FD_vern >= 0)
			reg.write(PE_CH_DA_DLY,
				(PE_CH_DA_DLY_D_FD_WE   | ((DA_FD_vern  << PE_CH_DA_DLY_D_FD_OFFSET)  & PE_CH_DA_DLY_D_FD)));
		if (EN_FD_vern >= 0)
			reg.write(PE_CH_EN_DLY,
				(PE_CH_EN_DLY_EN_FD_WE  | ((EN_FD_vern  << PE_CH_EN_DLY_EN_FD_OFFSET) & PE_CH_EN_DLY_EN_FD)));
		if (CMP_FD_vern >= 0)
			reg.write(PE_CH_CMP_DLY,
				(PE_CH_CMP_DLY_CA_FD_WE | ((CMP_FD_vern << PE_CH_CMP_DLY_CA_FD_OFFSET)& PE_CH_CMP_DLY_CA_FD)));
		// Enable or disable pin fail counters for all selected pins, as requested
		// via char param.
		if (pin_state_cmp_en >= 0) {
			reg.write(PIN_STATE,
				(PIN_STATE_CMP_EN_WE | ((pin_state_cmp_en << PIN_STATE_CMP_EN_OFFSET) & PIN_STATE_CMP_EN)));
		}
		}  // for sItr
	}

	try {
		// Dlog to create a breakpoint.
		GenericDlog::DLogPassMessage(-1 /*slot*/, TR_NO_INT /*chan*/,
				333 /*test ID*/,
				"Pipe Alignment completed", "");

		//loader->load(fileName2.c_str(), hwc, true, isParallel40);
		reg.setResource(rsrc);
		if (capMemDepth > 0) {
			setupCaptureMemory(hwc, capMemAddr, capMemDepth);
		}
		// Start pattern execution, without the usual checking and verbose data
		// dumps provided by "Start."
		loader->start(sequenceName2, hwc, 0.0, true);
		Cosmos::MicroSecDelay::wait(10000);
		//loader->abort(hwc);
		reg.setResource(rsrc);

		// Display Cycle counter, fail counter, and capture memory.
		DisplayCounters(iPins);
		if (capMemDepth > 0) {
			dumpCaptureMemory(hwc, capMemAddr, capMemDepth);
		}

		// Datalog a message indicating pattern exec done.  This makes the diag
		// summary behave correctly (i.e. it will show a pass), and it allows the
		// use of DCV breakpoints.
		char dlogMsg[256];
		snprintf(dlogMsg, sizeof(dlogMsg), "User pattern %s", fileName2.c_str());
		int previousSlot = -1;
		int slot;
		for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
			slot = (*pIter).GetBoardSlot();
			if (slot == previousSlot) {
				continue;
			}
			previousSlot = slot;
			status &= GenericDlog::DLog(100, slot, 0,
				0, 0, 0, 0,   // actual, expect, lower, upper
				DCV::DLOG_SCALE_NONE,
				DCV::DLOG_UNIT_INT, dlogMsg);
		}
	}
	catch (...) {
		loader->abort(hwc);
		DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
		throw;
	}
	loader->abort(hwc);
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

	loader->unload(hwc);

	return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//*************************************************************************
// Run a user-specified pattern via the Diagnostic Pattern Loader
// The pattern file must have a timing block, because this task does not call
// SetPeriod.
//*************************************************************************
DCVAPI::DiagStatus PSM5_MP1_PatternVrf::Execute(const utl_IPinML& iPins)
{
	const char *fileName(0);
	const char *sequenceName(0);
	bool status=true;
	double Vil = 0.0;
	double Vih = 3.0;
	double Voh = 1.5;
	double Vtt = 1.5;
	unsigned repDecRate = 1;
	unsigned int capMemAddr  = 0;
	unsigned int capMemDepth = 32;
	int DA_FD_vern = -1;
	int EN_FD_vern = -1;
	int CMP_FD_vern = -1;
	int pin_state_cmp_en = -1;
	int parallel40(0);

	GenericDlog::useRegistry(MPT_vrf_Registry);
	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName()); 
	DiagSupportLib::GetCharParameter("Verbose", verbose);
	DiagSupportLib::GetCharParameter("Vil", Vil);
	DiagSupportLib::GetCharParameter("Vih", Vih);
	DiagSupportLib::GetCharParameter("Voh", Voh);
	DiagSupportLib::GetCharParameter("Vtt", Vtt);
	DiagSupportLib::GetCharParameter("RepDec_Rate", repDecRate);
	DiagSupportLib::GetCharParameter("Capture_Memory_Addr",   capMemAddr);
	DiagSupportLib::GetCharParameter("Capture_Memory_Length", capMemDepth);  // # of SEQ cycles
	DiagSupportLib::GetCharParameter("DA_FD_Vernier",  DA_FD_vern);
	DiagSupportLib::GetCharParameter("EN_FD_Vernier",  EN_FD_vern);
	DiagSupportLib::GetCharParameter("CMP_FD_Vernier", CMP_FD_vern);
	DiagSupportLib::GetCharParameter("Parallel40", parallel40);
	DiagSupportLib::GetCharParameter("Pattern_File_Name", fileName);
    std::string fileName2 = GetPatternFilePath("mpt", fileName);
	bool const isParallel40(!!parallel40);
	DiagSupportLib::GetCharParameter("Sequence_Name", sequenceName);
	char sequenceName2[1024];
	strncpy(sequenceName2, sequenceName, sizeof(sequenceName2));
	cout << "Working with pattern file:  " << fileName2 ;
	cout << " and sequence name:  " << sequenceName2 << endl;
	// Value to be applied in register PIN_STATE to all selected pins:
	// 0=disable, 1=enable, -1=do not change.
	DiagSupportLib::GetCharParameter("PIN_STATE_CMP_EN", pin_state_cmp_en);

	Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrc);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(rsrc);

	SetRestoreModeParallel40 parallelMode(hwc, isParallel40);

	MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());
	loader->load(fileName2.c_str(), hwc, true, isParallel40);

	// Set user-specified levels
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	DIGITAL.SetVih (pins, Vih);  //Drive high
	DIGITAL.SetVil (pins, Vil);  //Drive low
	DIGITAL.SetVoh (pins, Voh);  //Compare
	DIGITAL.SetVref (pins, Vtt);  //Vtt / Vref
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	{
		for (Core::SegmentRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr)
		{
			Core::HWContext::ResourcePusher pushit(hwc, *sItr);
			reg.setResource(*sItr);

		// Program the verniers with the user-specified values.
		if (DA_FD_vern >= 0)
			reg.write(PE_CH_DA_DLY,
				(PE_CH_DA_DLY_D_FD_WE   | ((DA_FD_vern  << PE_CH_DA_DLY_D_FD_OFFSET)  & PE_CH_DA_DLY_D_FD)));
		if (EN_FD_vern >= 0)
			reg.write(PE_CH_EN_DLY,
				(PE_CH_EN_DLY_EN_FD_WE  | ((EN_FD_vern  << PE_CH_EN_DLY_EN_FD_OFFSET) & PE_CH_EN_DLY_EN_FD)));
		if (CMP_FD_vern >= 0)
			reg.write(PE_CH_CMP_DLY,
				(PE_CH_CMP_DLY_CA_FD_WE | ((CMP_FD_vern << PE_CH_CMP_DLY_CA_FD_OFFSET)& PE_CH_CMP_DLY_CA_FD)));
		// Enable or disable pin fail counters for all selected pins, as requested
		// via char param.
		if (pin_state_cmp_en >= 0) {
			reg.write(PIN_STATE,
				(PIN_STATE_CMP_EN_WE | ((pin_state_cmp_en << PIN_STATE_CMP_EN_OFFSET) & PIN_STATE_CMP_EN)));
		}
		}  // for sItr
	}

	try {
		// Dlog to create a breakpoint.
		GenericDlog::DLogPassMessage(-1 /*slot*/, TR_NO_INT /*chan*/,
				333 /*test ID*/,
				"Pipe Alignment completed", "");

		//loader->load(fileName2.c_str(), hwc, true, isParallel40);
		reg.setResource(rsrc);
		if (capMemDepth > 0) {
			setupCaptureMemory(hwc, capMemAddr, capMemDepth);
		}
		// Start pattern execution, without the usual checking and verbose data
		// dumps provided by "Start."
		loader->start(sequenceName2, hwc, 0.0, true);
		Cosmos::MicroSecDelay::wait(10000);
		//loader->abort(hwc);
		reg.setResource(rsrc);

		// Display Cycle counter, fail counter, and capture memory.
		DisplayCounters(iPins);
		if (capMemDepth > 0) {
			dumpCaptureMemory(hwc, capMemAddr, capMemDepth);
		}

		// Datalog a message indicating pattern exec done.  This makes the diag
		// summary behave correctly (i.e. it will show a pass), and it allows the
		// use of DCV breakpoints.
		char dlogMsg[256];
		snprintf(dlogMsg, sizeof(dlogMsg), "User pattern %s", fileName2.c_str());
		int previousSlot = -1;
		int slot;
		for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
			slot = (*pIter).GetBoardSlot();
			if (slot == previousSlot) {
				continue;
			}
			previousSlot = slot;
			status &= GenericDlog::DLog(100, slot, 0,
				0, 0, 0, 0,   // actual, expect, lower, upper
				DCV::DLOG_SCALE_NONE,
				DCV::DLOG_UNIT_INT, dlogMsg);
		}
	}
	catch (...) {
		loader->abort(hwc);
		DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
		throw;
	}
	loader->abort(hwc);
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

	loader->unload(hwc);

	return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

namespace {
	class UserPatCleanup {
		private:
			const PinML& m_pins;
		public:
			UserPatCleanup(const PinML& p) : m_pins(p) {};
			~UserPatCleanup() {
				Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
				MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());
				loader->abort(hwc);
#if 0
				// TODO:  figure out why this causes a crash when called after a reset
				// exception.
				DIGITAL.Disconnect(m_pins, DIGITAL_DCL_TO_DUT);
#endif
		}
	};  // class UserPatCleanup
};

//*************************************************************************
// Run a user-specified pattern via the Diagnostic Pattern Loader
// The pattern file must NOT have a timing block, because this task will
// control both period and timing.
//*************************************************************************
DCVAPI::DiagStatus MPT_PatNoLB_UserPatVarTiming::Execute(const utl_IPinML& iPins)
{
	const char *fileName(0);
	const char *fixtureCalPath(0);
	const char *fixtureCalFile(0);
	bool status=true;
	double Vil = 0.0;
	double Vih = 3.0;
	double Voh = 1.5;
	double Vtt = 1.5;
	double Start_Period     = 1.875e-9;
	double Stop_Period      = 1.87012e-9;
	double Start_Tx_Offset  = 0.0;
	double Stop_Tx_Offset   =  100.0e-12;
	double Start_Rx_Offset  =  600.0e-12;
	double Stop_Rx_Offset   = 1000.0e-12;
	double Period_Increment = 4.8828125e-12;
	double Tx_Increment     = 100.0e-12;
	double Rx_Increment     = 100.0e-12;
	int    Run_Even_Pattern = 1;
	int    Run_Odd_Pattern  = 1;
	int parallel40(0);
	unsigned repDecRate = 1;
	unsigned int capMemAddr  = 0;
	unsigned int capMemDepth = 32;
	const char *sequenceNameEven = "driveEvenSeq";
	const char *sequenceNameOdd  = "driveOddSeq";

	GenericDlog::useRegistry(MPT_vrf_Registry);
	GenericDlog::DLogTestTitle("PatNoLB: User-spec Pat with Variable Timing Vrf");
	DiagSupportLib::GetCharParameter("Verbose", verbose);
	DiagSupportLib::GetCharParameter("Vil", Vil);
	DiagSupportLib::GetCharParameter("Vih", Vih);
	DiagSupportLib::GetCharParameter("Voh", Voh);
	DiagSupportLib::GetCharParameter("Vtt", Vtt);
	DiagSupportLib::GetCharParameter("Start_Period",     Start_Period);
	DiagSupportLib::GetCharParameter("Stop_Period",      Stop_Period);
	DiagSupportLib::GetCharParameter("Start_Tx_Offset",  Start_Tx_Offset);
	DiagSupportLib::GetCharParameter("Stop_Tx_Offset",   Stop_Tx_Offset);
	DiagSupportLib::GetCharParameter("Start_Rx_Offset",  Start_Rx_Offset);
	DiagSupportLib::GetCharParameter("Stop_Rx_Offset",   Stop_Rx_Offset);
	DiagSupportLib::GetCharParameter("Period_Increment", Period_Increment);
	DiagSupportLib::GetCharParameter("Tx_Increment",     Tx_Increment);
	DiagSupportLib::GetCharParameter("Rx_Increment",     Rx_Increment);
	DiagSupportLib::GetCharParameter("RepDec_Rate", repDecRate);
	DiagSupportLib::GetCharParameter("Capture_Memory_Addr",   capMemAddr);
	DiagSupportLib::GetCharParameter("Capture_Memory_Length", capMemDepth);  // # of SEQ cycles
	DiagSupportLib::GetCharParameter("Run_Even_Pattern", Run_Even_Pattern);
	DiagSupportLib::GetCharParameter("Run_Odd_Pattern",  Run_Odd_Pattern);
	DiagSupportLib::GetCharParameter("Parallel40", parallel40);
	DiagSupportLib::GetCharParameter("Pattern_File_Name", fileName);
    std::string fileName2 = GetPatternFilePath("mpt", fileName);
	bool const isParallel40(!!parallel40);
	cout << "Working with pattern file:  " << fileName2 << endl;

	DiagSupportLib::GetCharParameter("Fixture_Cal_Path", fixtureCalPath);
	// Copy char const * string to a local buffer, before calling
	// GetCharParameter again.  SPR 152318
	char fixtureCalPath2[1024];
	strncpy(fixtureCalPath2, fixtureCalPath, sizeof(fixtureCalPath2));

	DiagSupportLib::GetCharParameter("Fixture_Cal_File", fixtureCalFile);
	// Copy char const * string to a local buffer, before calling
	// GetCharParameter again.  SPR 152318
	char fixtureCalFile2[1024];
	strncpy(fixtureCalFile2, fixtureCalFile, sizeof(fixtureCalFile2));
	cout << "Working with fixture cal data:  " << fixtureCalPath2 << "/" << fixtureCalFile2 << endl;

	Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrc);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(rsrc);

	SetRestoreModeParallel40 parallelMode(hwc, isParallel40);

	MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());
	loader->load(fileName2.c_str(), hwc, true, isParallel40);

	// Set user-specified levels
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	DIGITAL.SetVih (pins, Vih);  //Drive high
	DIGITAL.SetVil (pins, Vil);  //Drive low
	DIGITAL.SetVoh (pins, Voh);  //Compare
	DIGITAL.SetVref (pins, Vtt);  //Vtt / Vref
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	// Must filter out pins 68, 80 before calling fixture cal -- the MP1 digital
	// driver considers them to be "not supported."
	{
		PinML pins2;
		// C++ now supports compile-time init of STL containers.
		std::set<int> excludePins = { 68, 69, 80, 81 };
		for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
			int chan = (*pIter).GetBoardChannel();
			if (excludePins.find(chan) != excludePins.end()) {
				continue;
			}
			pins2 += UTL_GetPinMLFromPgid((*pIter).GetPgid());
		}

		UTL_DIGITALDIAG::instance()->DcvCalibrateFixture(pins2, fixtureCalPath2, fixtureCalFile2, true /*loadFromFile*/);
	}

	UserPatCleanup cleanupObj(pins);
	for (double per=Start_Period; per >= Stop_Period; per -= 4.8828125e-12) {
		for (double txOffset=Start_Tx_Offset; txOffset < Stop_Tx_Offset; txOffset += 100e-12) {
			for (double rxOffset=Start_Rx_Offset; rxOffset < Stop_Rx_Offset; rxOffset += 100e-12) {
				loader->setPeriod(hwc, per, 1 /*repDecRate*/);
				loader->setTxOffset(hwc, txOffset);
				loader->setRxOffset(hwc, rxOffset);
				ostringstream detail;
				detail << "Drive even Period= " << per << " txOffset= " << txOffset << " rxOffset= " << rxOffset;
				cout << detail.str() << endl;
				// Dlog to create a breakpoint.
				GenericDlog::DLogPassMessage(-1 /*slot*/, TR_NO_INT /*chan*/,
						333 /*test ID*/,
						"Pipe Alignment completed", detail.str().c_str());

				reg.setResource(rsrc);
				if (capMemDepth > 0) {
					setupCaptureMemory(hwc, capMemAddr, capMemDepth);
				}
				loader->start(sequenceNameEven, hwc, 0.0, true);
				Cosmos::MicroSecDelay::wait(10000);
				reg.setResource(rsrc);

				// Display Cycle counter, fail counter, and capture memory.
				//DisplayCounters(iPins);
				checkGFC(iPins, 0);
				CheckCycleCnt(iPins, 5, true /*dlog*/, 0 /*verbose*/);
				CheckPinFailCnt2(iPins, 0, true /*dlog*/);
				if (capMemDepth > 0) {
					dumpCaptureMemory(hwc, capMemAddr, capMemDepth);
				}

				// Datalog a message indicating pattern exec done.  This makes the diag
				// summary behave correctly (i.e. it will show a pass), and it allows the
				// use of DCV breakpoints.
				char dlogMsg[256];
				snprintf(dlogMsg, sizeof(dlogMsg), "User pat sequence %s", sequenceNameEven);
				int previousSlot = -1;
				int slot;
				for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
					slot = (*pIter).GetBoardSlot();
					if (slot == previousSlot) {
						continue;
					}
					previousSlot = slot;
					status &= GenericDlog::DLog(100, slot, 0,
						0, 0, 0, 0,   // actual, expect, lower, upper
						DCV::DLOG_SCALE_NONE,
						DCV::DLOG_UNIT_INT, dlogMsg);
				}
			}  // for rxOffset
		}  // for txOffset
	}  // for period

	// Now repeat, but driving data in the opposite direction (odd ports into
	// even).
	for (double per=Start_Period; per >= Stop_Period; per -= 4.8828125e-12) {
		for (double txOffset=Start_Tx_Offset; txOffset < Stop_Tx_Offset; txOffset += 100e-12) {
			for (double rxOffset=Start_Rx_Offset; rxOffset < Stop_Rx_Offset; rxOffset += 100e-12) {
				loader->setPeriod(hwc, per, 1 /*repDecRate*/);
				loader->setTxOffset(hwc, txOffset);
				loader->setRxOffset(hwc, rxOffset);
				ostringstream detail;
				detail << "Drive Odd Period= " << per << " txOffset= " << txOffset << " rxOffset= " << rxOffset;
				cout << detail.str() << endl;
				// Dlog to create a breakpoint.
				GenericDlog::DLogPassMessage(-1 /*slot*/, TR_NO_INT /*chan*/,
						333 /*test ID*/,
						"Pipe Alignment completed", detail.str().c_str());

				reg.setResource(rsrc);
				if (capMemDepth > 0) {
					setupCaptureMemory(hwc, capMemAddr, capMemDepth);
				}
				loader->start(sequenceNameOdd, hwc, 0.0, true);
				Cosmos::MicroSecDelay::wait(10000);
				reg.setResource(rsrc);

				// Display Cycle counter, fail counter, and capture memory.
				//DisplayCounters(iPins);
				checkGFC(iPins, 0);
				CheckCycleCnt(iPins, 5, true /*dlog*/, 0 /*verbose*/);
				CheckPinFailCnt2(iPins, 0, true /*dlog*/);
				if (capMemDepth > 0) {
					dumpCaptureMemory(hwc, capMemAddr, capMemDepth);
				}

				// Datalog a message indicating pattern exec done.  This makes the diag
				// summary behave correctly (i.e. it will show a pass), and it allows the
				// use of DCV breakpoints.
				char dlogMsg[256];
				snprintf(dlogMsg, sizeof(dlogMsg), "User pat sequence %s", sequenceNameOdd);
				int previousSlot = -1;
				int slot;
				for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
					slot = (*pIter).GetBoardSlot();
					if (slot == previousSlot) {
						continue;
					}
					previousSlot = slot;
					status &= GenericDlog::DLog(100, slot, 0,
						0, 0, 0, 0,   // actual, expect, lower, upper
						DCV::DLOG_SCALE_NONE,
						DCV::DLOG_UNIT_INT, dlogMsg);
				}
			}  // for rxOffset
		}  // for txOffset
	}  // for period

	// TODO:  This belongs in class UserPatCleanup
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	loader->unload(hwc);

	return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//*************************************************************************
// Run a user-specified pattern via the Diagnostic Pattern Loader, and do not
// unload the pattern or disconnect DUT relays, etc.  Leave everything set up
// for re-executing the pattern via a pattern trigger (e.g. from a python
// script, or from the "Exec Pattern Trigger" task).
//*************************************************************************
DCVAPI::DiagStatus MPT_PatNoLB_UserPat2::Execute(const utl_IPinML& iPins)
{
	const char *fileName(0);
	const char *sequenceName(0);
	bool status=true;
	double Vil = 0.0;
	double Vih = 3.0;
	double Voh = 1.5;
	double Vtt = 1.5;
	double dutPeriod = 1.875e-09;
	unsigned repDecRate = 1;
	unsigned int capMemAddr  = 0;
	unsigned int capMemDepth = 32;
	int DA_FD_vern = -1;
	int EN_FD_vern = -1;
	int CMP_FD_vern = -1;
	int pin_state_cmp_en = -1;
	int parallel40(0);

	GenericDlog::useRegistry(MPT_vrf_Registry);
	GenericDlog::DLogTestTitle("PatNoLB: User-spec Pattern Without Cleanup Vrf");
	DiagSupportLib::GetCharParameter("Verbose", verbose);
	DiagSupportLib::GetCharParameter("Vil", Vil);
	DiagSupportLib::GetCharParameter("Vih", Vih);
	DiagSupportLib::GetCharParameter("Voh", Voh);
	DiagSupportLib::GetCharParameter("Vtt", Vtt);
	DiagSupportLib::GetCharParameter("DUT_Period", dutPeriod);
	DiagSupportLib::GetCharParameter("RepDec_Rate", repDecRate);
	DiagSupportLib::GetCharParameter("Capture_Memory_Addr",   capMemAddr);
	DiagSupportLib::GetCharParameter("Capture_Memory_Length", capMemDepth);  // # of SEQ cycles
	DiagSupportLib::GetCharParameter("DA_FD_Vernier",  DA_FD_vern);
	DiagSupportLib::GetCharParameter("EN_FD_Vernier",  EN_FD_vern);
	DiagSupportLib::GetCharParameter("CMP_FD_Vernier", CMP_FD_vern);
	DiagSupportLib::GetCharParameter("Parallel40", parallel40);
	DiagSupportLib::GetCharParameter("Pattern_File_Name", fileName);
    std::string fileName2 = GetPatternFilePath("mpt", fileName);
	bool const isParallel40(!!parallel40);
	DiagSupportLib::GetCharParameter("Sequence_Name", sequenceName);
	char sequenceName2[1024];
	strncpy(sequenceName2, sequenceName, sizeof(sequenceName2));
	cout << "Working with pattern file:  " << fileName2 ;
	cout << " and sequence name:  " << sequenceName2 << endl;
	// Value to be applied in register PIN_STATE to all selected pins:
	// 0=disable, 1=enable, -1=do not change.
	DiagSupportLib::GetCharParameter("PIN_STATE_CMP_EN", pin_state_cmp_en);

	Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrc);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(rsrc);

	SetRestoreModeParallel40 parallelMode(hwc, isParallel40);

	MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());
	if (dutPeriod >= 0.0) {
		loader-> setPeriod(hwc, dutPeriod, repDecRate);
		cout << "DUT period from char parameter = " << dutPeriod << ", freq = " << (1.0/dutPeriod)
			<< ", RepDec rate = " << repDecRate << endl;
	}

	loader->load(fileName2.c_str(), hwc, true, isParallel40);

	// Set user-specified levels
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	DIGITAL.SetVih (pins, Vih);  //Drive high
	DIGITAL.SetVil (pins, Vil);  //Drive low
	DIGITAL.SetVoh (pins, Voh);  //Compare
	DIGITAL.SetVref (pins, Vtt);  //Vtt / Vref
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	{
		for (Core::SegmentRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr)
		{
			Core::HWContext::ResourcePusher pushit(hwc, *sItr);
			reg.setResource(*sItr);

		// Program the verniers with the user-specified values.
		if (DA_FD_vern >= 0)
			reg.write(PE_CH_DA_DLY,
				(PE_CH_DA_DLY_D_FD_WE   | ((DA_FD_vern  << PE_CH_DA_DLY_D_FD_OFFSET)  & PE_CH_DA_DLY_D_FD)));
		if (EN_FD_vern >= 0)
			reg.write(PE_CH_EN_DLY,
				(PE_CH_EN_DLY_EN_FD_WE  | ((EN_FD_vern  << PE_CH_EN_DLY_EN_FD_OFFSET) & PE_CH_EN_DLY_EN_FD)));
		if (CMP_FD_vern >= 0)
			reg.write(PE_CH_CMP_DLY,
				(PE_CH_CMP_DLY_CA_FD_WE | ((CMP_FD_vern << PE_CH_CMP_DLY_CA_FD_OFFSET)& PE_CH_CMP_DLY_CA_FD)));
		// Enable or disable pin fail counters for all selected pins, as requested
		// via char param.
		if (pin_state_cmp_en >= 0) {
			reg.write(PIN_STATE,
				(PIN_STATE_CMP_EN_WE | ((pin_state_cmp_en << PIN_STATE_CMP_EN_OFFSET) & PIN_STATE_CMP_EN)));
		}
		}  // for sItr
	}

	try {
		loader->load(fileName2.c_str(), hwc, true, isParallel40);
		reg.setResource(rsrc);
		if (capMemDepth > 0) {
			setupCaptureMemory(hwc, capMemAddr, capMemDepth);
		}
		// Start pattern execution, without the usual checking and verbose data
		// dumps provided by "Start."
		loader->start(sequenceName2, hwc, 0.0, true);
		Cosmos::MicroSecDelay::wait(10000);
		//loader->abort(hwc);
		reg.setResource(rsrc);

		// Display Cycle counter, fail counter, and capture memory.
		DisplayCounters(iPins);
		if (capMemDepth > 0) {
			dumpCaptureMemory(hwc, capMemAddr, capMemDepth);
		}

		// Datalog a message indicating pattern exec done.  This makes the diag
		// summary behave correctly (i.e. it will show a pass), and it allows the
		// use of DCV breakpoints.
		char dlogMsg[256];
		snprintf(dlogMsg, sizeof(dlogMsg), "User pattern %s", fileName2.c_str());
		int previousSlot = -1;
		int slot;
		for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
			slot = (*pIter).GetBoardSlot();
			if (slot == previousSlot) {
				continue;
			}
			previousSlot = slot;
			status &= GenericDlog::DLog(100, slot, 0,
				0, 0, 0, 0,   // actual, expect, lower, upper
				DCV::DLOG_SCALE_NONE,
				DCV::DLOG_UNIT_INT, dlogMsg);
		}
	}
	catch (...) {
		loader->abort(hwc);
		DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
		throw;
	}

	// Do not abort, unload, or disconnect the DCL to DUT in this task.  Leave
	// it in a state where the pattern can be re-executed.

	return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//*************************************************************************
// Sends a pattern trigger to the instrument:  no load pattern, no set period.
//*************************************************************************
DCVAPI::DiagStatus MPT_PatNoLB_ExecPat::Execute(const utl_IPinML& iPins)
{
	bool status=true;
	unsigned int capMemAddr  = 0;
	unsigned int capMemDepth = 32;

	GenericDlog::useRegistry(MPT_vrf_Registry);
	GenericDlog::DLogTestTitle("PatNoLB: Send Pattern Start Event Vrf");
	DiagSupportLib::GetCharParameter("Verbose", verbose);
	DiagSupportLib::GetCharParameter("Capture_Memory_Addr",   capMemAddr);
	DiagSupportLib::GetCharParameter("Capture_Memory_Length", capMemDepth);  // # of SEQ cycles
	const char *sequenceName(0);
	DiagSupportLib::GetCharParameter("Sequence_Name", sequenceName);
	char sequenceName2[1024];
	strncpy(sequenceName2, sequenceName, sizeof(sequenceName2));
	cout << "Working with sequence name:  " << sequenceName2 << endl;

	Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrc);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(rsrc);

	MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());

	// Set user-specified levels
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	{
		try {
			if (capMemDepth > 0) {
				setupCaptureMemory(hwc, capMemAddr, capMemDepth);
			}
			loader->start(sequenceName2, hwc, 0.0, true);
			Cosmos::MicroSecDelay::wait(10000);
			loader->abort(hwc);
			reg.setResource(rsrc);

			// Display Cycle counter, fail counter, and capture memory.
			DisplayCounters(iPins);
			if (capMemDepth > 0) {
				dumpCaptureMemory(hwc, capMemAddr, capMemDepth);
			}

			// Datalog a message indicating pattern exec done.  This makes the diag
			// summary behave correctly (i.e. it will show a pass), and it allows the
			// use of DCV breakpoints.
			char dlogMsg[256];
			snprintf(dlogMsg, sizeof(dlogMsg), "Execute pattern trigger" );
			int previousSlot = -1;
			int slot;
			for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
				slot = (*pIter).GetBoardSlot();
				if (slot == previousSlot) {
					continue;
				}
				previousSlot = slot;
				status &= GenericDlog::DLog(100, slot, 0,
					0, 0, 0, 0,   // actual, expect, lower, upper
					DCV::DLOG_SCALE_NONE,
					DCV::DLOG_UNIT_INT, dlogMsg);
			}
		}
		catch (...) {
			throw;
		}
	}  // for per

	return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Given a Unison pin list, datalog one falure for each tester slot
// represented in the list.
static void DLogFailingSlots(const utl_IPinML& iPins, int testID, const char *msg1, const char *msg2)
{
	int previousSlot = -1;
	for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
		int slot = (*pIter).GetBoardSlot();
		if (slot != previousSlot) {
			previousSlot = slot;
			GenericDlog::DLogFailMessage(slot, TR_NO_INT /*chan*/,
					testID, msg1, msg2);
		}
	}
}

//*************************************************************************
// Run a user-specified pattern at 193 different MP1 periods
//*************************************************************************
DCVAPI::DiagStatus MPT_PatNoLB_UserPat193::Execute(const utl_IPinML& iPins)
{
	bool status=true;
	
	// get per slot PinML
	PinGroupFilter filtForAllPins(iPins, 1); // use pin filter to get one pin per PE for testing.
	SlotIPinMLMap slotPinGrpByPinMap(filtForAllPins.SlotPinMLGroupMap());
	SlotIPinMLMap::iterator slotItr;
	utl_IPinML iPinsPerSlot;
	
	// Iterate over slots
	for (slotItr = slotPinGrpByPinMap.begin(); slotItr!= slotPinGrpByPinMap.end(); slotItr++ )
	{
		iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot
		// int slot = (*(slotOnePinPerPe.Begin())).GetBoardSlot();
		
		status &= ExecutePerSlot(iPinsPerSlot);
	}
	
	return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//*************************************************************************
// Run a user-specified pattern at 193 different MP1 periods
//*************************************************************************
bool MPT_PatNoLB_UserPat193::ExecutePerSlot(const utl_IPinML& iPins)
{
	const char *fileName(0);
	const char *sequenceName(0);
	bool status=true;
	double Vil = 0.0;
	double Vih = 3.0;
	double Voh = 1.5;
	double Vtt = 1.5;
	double dutPeriod = 1.875e-09;
	unsigned repDecRate = 1;
	unsigned int capMemAddr  = 0;
	unsigned int capMemDepth = 32;
	int DA_FD_vern = -1;
	int EN_FD_vern = -1;
	int CMP_FD_vern = -1;
	int pin_state_cmp_en = -1;
	int parallel40(0);
	MP1SetPeriod *mp1per = MP1SetPeriod::instance();

	GenericDlog::useRegistry(MPT_vrf_Registry);
	GenericDlog::DLogTestTitle("PatNoLB: User-spec Pattern at 193 Periods Vrf");
	DiagSupportLib::GetCharParameter("Verbose", verbose);
	DiagSupportLib::GetCharParameter("Vil", Vil);
	DiagSupportLib::GetCharParameter("Vih", Vih);
	DiagSupportLib::GetCharParameter("Voh", Voh);
	DiagSupportLib::GetCharParameter("Vtt", Vtt);
	DiagSupportLib::GetCharParameter("DUT_Period", dutPeriod);
	DiagSupportLib::GetCharParameter("RepDec_Rate", repDecRate);
	DiagSupportLib::GetCharParameter("Capture_Memory_Addr",   capMemAddr);
	DiagSupportLib::GetCharParameter("Capture_Memory_Length", capMemDepth);  // # of SEQ cycles
	DiagSupportLib::GetCharParameter("DA_FD_Vernier",  DA_FD_vern);
	DiagSupportLib::GetCharParameter("EN_FD_Vernier",  EN_FD_vern);
	DiagSupportLib::GetCharParameter("CMP_FD_Vernier", CMP_FD_vern);
	DiagSupportLib::GetCharParameter("Parallel40", parallel40);
	DiagSupportLib::GetCharParameter("Pattern_File_Name", fileName);
    std::string fileName2 = GetPatternFilePath("mpt", fileName);
	bool const isParallel40(!!parallel40);
	DiagSupportLib::GetCharParameter("Sequence_Name", sequenceName);
	char sequenceName2[1024];
	strncpy(sequenceName2, sequenceName, sizeof(sequenceName2));
	cout << "Working with pattern file:  " << fileName2 ;
	cout << " and sequence name:  " << sequenceName2 << endl;
	// Value to be applied in register PIN_STATE to all selected pins:
	// 0=disable, 1=enable, -1=do not change.
	DiagSupportLib::GetCharParameter("PIN_STATE_CMP_EN", pin_state_cmp_en);

	Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrc);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(rsrc);

	SetRestoreModeParallel40 parallelMode(hwc, isParallel40);

	MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());

	loader->load(fileName2.c_str(), hwc, true, isParallel40);

	// Set user-specified levels
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	DIGITAL.SetVih (pins, Vih);  //Drive high
	DIGITAL.SetVil (pins, Vil);  //Drive low
	DIGITAL.SetVoh (pins, Voh);  //Compare
	DIGITAL.SetVref (pins, Vtt);  //Vtt / Vref
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	{
		for (Core::SegmentRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr)
		{
			Core::HWContext::ResourcePusher pushit(hwc, *sItr);
			reg.setResource(*sItr);

		// Program the verniers with the user-specified values.
		if (DA_FD_vern >= 0)
			reg.write(PE_CH_DA_DLY,
				(PE_CH_DA_DLY_D_FD_WE   | ((DA_FD_vern  << PE_CH_DA_DLY_D_FD_OFFSET)  & PE_CH_DA_DLY_D_FD)));
		if (EN_FD_vern >= 0)
			reg.write(PE_CH_EN_DLY,
				(PE_CH_EN_DLY_EN_FD_WE  | ((EN_FD_vern  << PE_CH_EN_DLY_EN_FD_OFFSET) & PE_CH_EN_DLY_EN_FD)));
		if (CMP_FD_vern >= 0)
			reg.write(PE_CH_CMP_DLY,
				(PE_CH_CMP_DLY_CA_FD_WE | ((CMP_FD_vern << PE_CH_CMP_DLY_CA_FD_OFFSET)& PE_CH_CMP_DLY_CA_FD)));
		// Enable or disable pin fail counters for all selected pins, as requested
		// via char param.
		if (pin_state_cmp_en >= 0) {
			reg.write(PIN_STATE,
				(PIN_STATE_CMP_EN_WE | ((pin_state_cmp_en << PIN_STATE_CMP_EN_OFFSET) & PIN_STATE_CMP_EN)));
		}
		}  // for sItr
	}

	for (double per = 0.9375e-9; per <= 1.875e-9; per += 4.8828125e-12)
	{
		try {
			cout << "DUT period from loop = " << per << ", freq = " << (1.0/per);
			if (repDecRate > 1) {
				cout << ", RepDec rate = " << repDecRate << endl;
			}
			cout << endl;

			loader-> setPeriod(hwc, per, repDecRate);

			loader->load(fileName2.c_str(), hwc, true, isParallel40);

			reg.setResource(rsrc);
			int slot = 0;  //rsrc.GetSlotId();
			if (capMemDepth > 0) {
				mp1per->setupCaptureMemory(hwc, capMemAddr, capMemDepth);
			}

			// Start pattern execution, without the usual checking and verbose data
			// dumps provided by "Start."
			loader->start(sequenceName2, hwc, 0.0, true);
			Cosmos::MicroSecDelay::wait(10000);
			loader->abort(hwc);
			reg.setResource(rsrc);


			// Datalog a message indicating pattern exec done.  This makes the diag
			// summary behave correctly (i.e. it will show a pass), and it allows the
			// use of DCV breakpoints.
			char dlogMsg[256];
			snprintf(dlogMsg, sizeof(dlogMsg), "User pattern %s", fileName2.c_str());
			int previousSlot = -1;

			for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
				slot = (*pIter).GetBoardSlot();
				if (slot == previousSlot) {
					continue;
				}
				previousSlot = slot;

				signed int valTSTCA = reg.read(FCC_TSTCA);
				signed int globFailCnt = reg.read(GFC_FAIL_CNT);
				status &= GenericDlog::DLog(200, slot, 0,
									valTSTCA, 20, 20, 20,   // actual, expect, lower, upper
									DCV::DLOG_SCALE_NONE,
									DCV::DLOG_UNIT_INT,
									"Check pat exec length");

				status &= GenericDlog::DLog(300, slot, 0,
									globFailCnt, 0, 0, 0,   // actual, expect, lower, upper
									DCV::DLOG_SCALE_NONE,
									DCV::DLOG_UNIT_INT,
									"Check global fail count");

				if (verbose > 0)
				{
						// Display Cycle counter, fail counter, and capture memory.
						DisplayCounters(iPins);
						if (capMemDepth > 0) {
							mp1per->dumpCaptureMemory(hwc, capMemAddr, capMemDepth);
						}
				}

				status &= GenericDlog::DLog(100, slot, 0,
					0, 0, 0, 0,   // actual, expect, lower, upper
					DCV::DLOG_SCALE_NONE,
					DCV::DLOG_UNIT_INT, dlogMsg);
			}
		}
		// Re-throw reset button events to the DCVBase class for normal exception
		// handling.
		catch( DCV::DcvResetException& e ) {
			throw;
		}
		catch ( DCV::DcvAbortException& e )
		{
			DLogFailingSlots(iPins, 333 /*test ID*/, "Caught ABORT", e.what());
			throw;
		}

		catch ( LTXC::Cosmos::BaseException& e )
		{
			// Catch Cosmos exceptions here (i.e. exceptions thrown by the
			// physical or config driver), and continue the loop at the next
			// MP1 period.  Do not re-throw.  During software / firmware debug, we
			// expect certain periods to fail pipe alignment and throw an exception.
			DLogFailingSlots(iPins, 343 /*test ID*/, "Caught Cosmos::BaseException", e.what());

			mp1per->dumpCaptureMemory(hwc, 0, 144);  // dump enough to show TX search

			Core::Resource const rsrcsToTest("MP1_TX_PORT_CHANNELS");
			for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
			{
				Core::HWContext::ResourcePusher pushit(hwc, *rItr);
				Core::Resource r(hwc.getResource());
				r &= rsrcsToTest;
				if (r.any()) {
					reg.setResource(*rItr);
					unsigned data = (reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL) >> PE_TX_BIT_SHIFT_VAL_OFFSET;
					cout << "pin " << (*rItr) << " PE_TX_BIT_SHIFT.VAL = " << data << endl;
				}
			}
		}
		catch ( std::exception& e )
		{
			// This exception is probably not an instrument-specific software /
			// hardware problem, so we probably do need to re-throw.  E.g. it could
			// be an out-of-memory condition.
			DLogFailingSlots(iPins, 353 /*test ID*/, "Caught std::exception", e.what());
			throw;
		}

		catch (...) {
			// Catch all other exceptions here.  This exception is probably not an
			// instrument-specific software / hardware problem, so we probably do
			// need to re-throw.  E.g. it could be an out-of-memory condition.

		    char dlogMsg[512];
		    snprintf(dlogMsg, sizeof(dlogMsg), "Caught exception for period %e (freq %e) and continuing with next period.", per, 1 / per);

				// Since the driver didn't tell us which slot had a problem when it
				// threw an exception, Dlog a fail for every affected slot.  That is
				// better than logging the fail against slot 0, which was the previous
				// behavior.  SPR 155917.
				int previousSlot = -1;
				for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
					int slot = (*pIter).GetBoardSlot();
					if (slot == previousSlot) {
						continue;
					}
					previousSlot = slot;
					status &= GenericDlog::DLogFailMessage(slot, TR_NO_INT /*chan*/,
							0 /*test ID*/,
							dlogMsg, "");
				}
		}
	}  // for per
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

	loader->unload(hwc);

	return status;
}


///////////////////////////////////////////////////////////////////////////
/////////// PATTERN ALL 0 TEST (No LB)     ////////////////////////////////
///////////////////////////////////////////////////////////////////////////
DCVAPI::DiagStatus MPT_PatNoLB_All0::Execute(const utl_IPinML& iPins)
{
  bool status=true;
  std::string fileName = GetPatternFilePath("mpt", "PatNoLB_All0.pat");

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("PatNoLB: All 0");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  status &= StartPatternTest(iPins,fileName.c_str(),"mySeq1",1.0,0,true,true, DCV::DataCapture);
  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

///////////////////////////////////////////////////////////////////////////
/////////// PATTERN ALL 1 TEST (No LB)     ////////////////////////////////
///////////////////////////////////////////////////////////////////////////
DCVAPI::DiagStatus MPT_PatNoLB_All1::Execute(const utl_IPinML& iPins)
{
  bool status=true;
  std::string fileName = GetPatternFilePath("mpt", "PatNoLB_All1.pat");

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("PatNoLB: All 1");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  status &= StartPatternTest(iPins,fileName.c_str(),"mySeq1",1.0,0,true,true, DCV::DataCapture);
  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

///////////////////////////////////////////////////////////////////////////
/////////// PATTERN WALKING 0 TEST (No LB)     ////////////////////////////
///////////////////////////////////////////////////////////////////////////
DCVAPI::DiagStatus MPT_PatNoLB_Walk0::Execute(const utl_IPinML& iPins)
{
  bool status=true;
  std::string fileName = GetPatternFilePath("mpt", "PatNoLB_Walk0.pat");

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("PatNoLB: Walking 0");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  status &= StartPatternTest(iPins,fileName.c_str(),"mySeq1",1.0,0,true,true, DCV::DataCapture);
  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

///////////////////////////////////////////////////////////////////////////
/////////// PATTERN WALKING 1 TEST (No LB)     ////////////////////////////
///////////////////////////////////////////////////////////////////////////
DCVAPI::DiagStatus MPT_PatNoLB_Walk1::Execute(const utl_IPinML& iPins)
{
  bool status=true;
  std::string fileName = GetPatternFilePath("mpt", "PatNoLB_Walk1.pat");

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("PatNoLB: Walking 1");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  status &= StartPatternTest(iPins,fileName.c_str(),"mySeq1",1.0,0,true,true, DCV::DataCapture);
  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

///////////////////////////////////////////////////////////////////////////
/////////// PATTERN TOGGLE TEST (No LB)     ///////////////////////////////
///////////////////////////////////////////////////////////////////////////
DCVAPI::DiagStatus MPT_PatNoLB_Toggle::Execute(const utl_IPinML& iPins)
{
  bool status=true;
  std::string fileName = GetPatternFilePath("mpt", "PatNoLB_Toggle.pat");

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("PatNoLB: Toggle");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  status &= StartPatternTest(iPins,fileName.c_str(),"mySeq1",1.0,0,true,true, DCV::DataCapture);
  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


