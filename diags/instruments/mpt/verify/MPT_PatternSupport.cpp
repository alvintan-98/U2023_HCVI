///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2013-2014 by LTX-Credence, Milpitas, California.         //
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
// Module     : MPT_PatternSupport.cpp
// Created    : 01/08.2013
// Description: PE Functional Tests for MP1.
//
// History    : 01/08/2013  -mfu- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "MPT_PatternSupport.h"               // MPT class definition.
#include "core/testerbus/manager/InstrumentTable.h"
#include "include/dev/UTLDriver.h"
#include "common/MPTDiagUtil.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"

using namespace UDS;
using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace LTXC::PHX_MP1::SEG0::CPIN;
using namespace LTXC::PHX_MP1::SEG1::CPIN;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {
    MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // return true is on simulator
    bool isSim() {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

    std::vector<int *> testPatList;
}

/************************************************************************
 * This is temporary and should be removed once the training is working
 * in the Fpga
 ************************************************************************/

/************************************************************************
 * This is temporary and should be removed once the training is working
 * in the Fpga
 ************************************************************************/

/************************************************************************
 * This is temporary and should be removed once the training is working
 * in the Fpga
 ************************************************************************/

// This is temporary and should be removed once the training is working in the Fpga.
// This is spesifically for SN11434491

/************************************************************************
 * This is temporary and should be removed once the training is working
 * in the Fpga
 ************************************************************************/
void PatternTrainingInit(const utl_IPinML& iPins)
{
  using namespace PHX_MP1::SEG1::PAT;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    int slot = rItr.getSlotId();
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    std::string serialNum = instr->getId().serialNum();


    if ("11434488" == serialNum) {
      ;
    } else if ("11434490" == serialNum) {
      ;
    } else if ("11434491" == serialNum) {
      ;
    }
  }
}


/************************************************************************
 * Get Mem Ch
 ************************************************************************/
int GetMemCh(int dutPin)
{
  int memChArry[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8,99, 9,99,
                     10,11,12,13,14,15,16,17,18,99,19,99,
                     20,21,22,23,24,25,26,27,28,99,29,99,
                     30,31,32,33,34,35,36,37,38,99,39,99,
                     40,41,42,43,44,45,46,47,48,99,49,99,
                     50,51,52,53,54,55,56,57,58,59,60,99,
                     61,62,63,64,65,66,67,68,69,70,71,99};

  return memChArry[dutPin];
}


/************************************************************************
 * Get Rx Mem Ch
 ************************************************************************/
int GetRxMemCh(int txMemCh)
{
  int rxMemChArry[] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
                        0,  1,  2,  3,  4,  5,  6,  7,  8,  9,
                       30, 31, 32, 33, 34, 35, 36, 37, 38, 39,
                       20, 21, 22, 23, 24, 25, 26, 27, 28, 29,
                       61, 62, 63, 64, 65, 66, 54, 55, 52, 50,
                       49, 99, 48, 99, 46, 47, 67, 68, 69, 70, 71,
                       40, 41, 42, 43, 44, 45, 56, 57, 58, 59, 60};

  return rxMemChArry[txMemCh];
}

/************************************************************************
 * Get Rx Dut Pin Channel Number
 ************************************************************************/
int GetRxDutPin(int txDutPin)
{
  int rxDutPinArry[] = {12,13,14,15,16,17,18,19,20,21,22,23,
                         0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,
                        36,37,38,39,40,41,42,43,44,45,46,47,
                        24,25,26,27,28,29,30,31,32,33,34,35,
                        72,73,74,75,76,77,64,65,62,99,60,99,
                        58,99,56,99,54,55,78,79,80,81,82,99,
                        48,49,50,51,52,53,66,67,68,69,70,99};

  return rxDutPinArry[txDutPin];
}

/************************************************************************
 * Dut Pin Name
 ************************************************************************/
string GetDutPinName(int chNum)
{
  string DutPinName[TornadoDcvUtil::MPT_MAX_PINS_PER_SLOT] = {
  "P0D0","P0D1","P0D2","P0D3","P0D4","P0D5","P0D6","P0D7","P0D8",""    ,"P0CP","",
  "P1D0","P1D1","P1D2","P1D3","P1D4","P1D5","P1D6","P1D7","P1D8",""    ,"P1CP","",
  "P2D0","P2D1","P2D2","P2D3","P2D4","P2D5","P2D6","P2D7","P2D8",""    ,"P2CP","",
  "P3D0","P3D1","P3D2","P3D3","P3D4","P3D5","P3D6","P3D7","P3D8",""    ,"P3CP","",
  "P4D0","P4D1","P4D2","P4D3","P4D4","P4D5","P4D6","P4D7","P4D8",""    ,"P4CP","",
  "P5D0","P5D1","P5D2","P5D3","P5D4","P5D5","P5D6","P5D7","P5D8","P5D9","P5CP","",
  "P6D0","P6D1","P6D2","P6D3","P6D4","P6D5","P6D6","P6D7","P6D8","P6D9","P6CP",""};

  return DutPinName[chNum];
}

//------------------------------------------------------------------------
// Table of regisers to save
//------------------------------------------------------------------------
namespace {
  // Structure to save original register values
  typedef struct {
    int slot;
    int regAddr;
    int regVal;
  } RegInfo_t;
  vector<RegInfo_t> RegInfo;

  int RegToSave[] =
  {
    PE_TX_FRC_MODE,
    CSC_CSR,
    CSC_FAIL_PTR,
    CSC_DATA_PTR,
    CLC_CSR,
    CGEN_CSR,
    CGEN_FAIL_LEN,
    CGEN_DATA_LEN,

    // Needs to enable write enable bits
    VGEN_CSR,
    VMC_GSF_CSR,
    CGEN_INPUT_FILT_CSR,
  };
  size_t RegToSaveSize = sizeof(RegToSave)/sizeof(RegToSave[0]);
}

/************************************************************************
 * Save Original Register Values
 ************************************************************************/
void SaveOrigRegVal(const utl_IPinML& iPins, int verbose)
{
  char strMsg[256];
  RegInfo_t RegSaveInfo;

  // Clear vector
  RegInfo.clear();

  // Get HW context
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    for (int i=0; i<RegToSaveSize; i++)
    {
      int regAddr = RegToSave[i];
      int rdData  = reg.read(regAddr);

      RegSaveInfo.slot    = slot;
      RegSaveInfo.regAddr = regAddr;
      RegSaveInfo.regVal  = rdData;
      RegInfo.push_back(RegSaveInfo);

      snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, rdData=0x%08X",
              slot, regAddr, rdData);
      PAT_DIAG_DEBUG(verbose, "Save original reg data", strMsg);
    }
  }
}

/************************************************************************
 * Restore the Original Register Values
 ************************************************************************/
void RestoreOrigRegVal(const utl_IPinML& iPins, int verbose)
{
  char strMsg[256];
  vector<RegInfo_t>::iterator it;

  // Get HW context
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    for (it=RegInfo.begin(); it<RegInfo.end(); it++)
    {
      int regAddr = it->regAddr;
      int regVal  = it->regVal;

      if (regAddr == VGEN_CSR) {
        regVal |= VGEN_CSR_AUX_MEM_LB_WE  |
                  VGEN_CSR_AUX_MEM_LEN_WE |
                  VGEN_CSR_AUX_MEM_WE     |
                  VGEN_CSR_EN_KAP_WE      |
                  VGEN_CSR_MODE_WE;
      }

      else if (regAddr == VMC_GSF_CSR) {
        regVal |= VMC_GSF_CSR_LPBK_WE;
      }

      else if (regAddr == CGEN_INPUT_FILT_CSR) {
        regVal |= CGEN_INPUT_FILT_CSR_QUAL_WE    |
                  CGEN_INPUT_FILT_CSR_ARM_TRIG_WE;
      }

      reg.write(regAddr, regVal);
      snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, wrData=0x%08X",
              slot, regAddr, regVal);
      PAT_DIAG_DEBUG(verbose, "Restore original reg data", strMsg);
    }
  }
}

/**************************************************************************
** Instrument Reset
***************************************************************************/
void FullReset(const utl_IPinML& iPins, int verbose)
{
  int resetWaitDly(1000); // Wait 1000us after issuing an SBUS reset
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

#if 0
  //========================
  // Hard reset internal Fpga.
  //========================
  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());

    int errBits = reg.read(SBUS_STAT) &
                          (SBUS_STAT_SB_OFF |
                           SBUS_STAT_SB_TO  |
                           SBUS_STAT_SB_ERR);

    if (errBits != 0)
    {
      using namespace PHX_MP1::SEG0::CPIN; // Set to Segment0 access.
      int segNum=0;
      int slot = rItr.getSlotId();
      Instrument *instr(Core::TesterBusIf().getInstrumentTable()
                                      .getInstrument(slot));
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
      reg.setRegisterBus(regBus);

      // Read before to assure reset is processed next.
      // Cannot read after until delay is pro
      reg.read(CKR_RST);
      reg.write(CKR_RST, CKR_RST_LCL_RST );

      // Wait 200us before any read/writes to CPI
      Cosmos::MicroSecDelay::wait(200);
    }
  }
#endif

  //========================
  // Reset FPGAs
  //========================
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*slotItr );
    reg.setResource(hwc.getResource());

    int errBits = reg.read(SBUS_STAT) &
                          (SBUS_STAT_SB_OFF |
                           SBUS_STAT_SB_TO  |
                           SBUS_STAT_SB_ERR);
    if (errBits != 0) {


      hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
    }
  }

#if 0
  //========================
  // Reset Instrument
  //========================
  PinGroupFilter filtGrpByPin(iPins, 1);
  SlotIPinMLMap slotPinGrpByPinMap(filtGrpByPin.SlotPinMLGroupMap());
  SlotIPinMLMap::iterator slotPinItr;

  for (slotPinItr = slotPinGrpByPinMap.begin();
       slotPinItr!= slotPinGrpByPinMap.end(); slotPinItr++ )
  {
    int thisSlot = (*slotPinItr).first;
    utl_IPinML ThisSlotPinMl =((*slotPinItr).second);
    Core::Resource slotRsrc(ThisSlotPinMl.GetFilteredTesterBusResource());

    Core::HWContext::ResourcePusher pushit(hwc, slotRsrc);
    reg.setResource(hwc.getResource());
    Core::Instrument *instr(Core::TesterBusIf().getInstrumentTable()
                                               .getInstrument(thisSlot));

    instr->fullReset(hwc); // It calls the full reset routine for MP1

    TIME.Wait(100e-3);  //100ms delay
  }
#endif

  //========================
  // Driver reset
  //========================
  dvrMgr->GetDriver("mp1_ppmu")   ->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
  dvrMgr->GetDriver("mp1_digital")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
  hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
}


/************************************************************************
 * MPT External Loopback Setup:
 ************************************************************************/
static void DiagPatternSetup(const utl_IPinML& iPins)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  //--------------------------------------------------------------
  // Central channel:
  //--------------------------------------------------------------
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*slotItr );
    reg.setResource(hwc.getResource());

#if 0
    //These should be set up properly by CMI service
    reg.write(PE_CEN_PWR_CTL,        0xffff1683);  //0x0808
    reg.write(PE_CEN_MON_CTL,        0xffffc041);  //0x080C
    reg.write(PE_CEN_PWR_DN1,        0xffff0022);  //0x0810
    reg.write(PE_CEN_FN_DLY_DAC_CTL, 0xffff8abc);  //0x0814
    reg.write(PE_CEN_PWR_DN2,        0xffff00af);  //0x0828
#endif
  }

  //--------------------------------------------------------------
  // Both Tx and Rx:
  //--------------------------------------------------------------
  PinGroupFilter filtGrpBy1(iPins, 1);
  utl_IPinML pinGrpBy1(filtGrpBy1.PinMLGroup());
  Core::Resource rsrcBy1(pinGrpBy1.GetFilteredTesterBusResource());
  for (Core::RsrcItemIter rItr(rsrcBy1); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());

    // Use DIGITAL.Connect()
    reg.write(PE_DRV_CTL,            0x00000003);  //Connect PE DCL to DUT.
                                                   //Setup the Driver to the
                                                   //configured state.
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);

    // Use DIGITAL_DIAG.SetDifferentialMode()

    // Use SetVih() and SetVil
    reg.write(PE_CH_F0_LVL,          0xffff417d);  //~0.0V
    reg.write(PE_CH_F1_LVL,          0xffff7d05);  //~1.9V
    reg.write(PE_CH_F2_LVL,          0xffff6400);  //~0.9V
  }
}


/************************************************************************
 * Disconnect and Cleanup
 ************************************************************************/
void DcvPatternCleanup(const utl_IPinML& iPins)
{
  // Convert an IPinML to PinML
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

  //DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
  //DIGITAL.SetLoadMode  (pins, DIGITAL_LD_MODE_VTT);
  DIGITAL.SetDriveMode (pins, DIGITAL_DRV_MODE_OFF);
  DIGITAL.Disconnect   (pins, DIGITAL_DCL_TO_DUT);
}

/**************************************************************************
** Pattern Setup
***************************************************************************/
void DcvPatternSetup(const utl_IPinML& iPins, int verbose)
{
  DiagPatternSetup(iPins);
  //DigitalPatternSetup(iPins);
}

/**************************************************************************
** Serdes Reset
***************************************************************************/
void SerdesReset(const utl_IPinML& iPins, int verbose)
{

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*slotItr );
    reg.setResource(hwc.getResource());

  }

  TIME.Wait(1);  //1s delay
}

/************************************************************************
 * Check Serdes alive
 ************************************************************************/
bool CheckSerdesAlive(const utl_IPinML& iPins, int verbose)
{
  bool status=true;
  int regAddr;
  int mpatData=0x0, xpatData=0x0, expData=0x7fffc;
  char dlogMsg[256];

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    // Check MPAT serdes up
    regAddr = MPAT_SERDES_CSR;
    mpatData  = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rd=0x%08X", slot, regAddr, mpatData);
    PAT_DIAG_DEBUG(verbose, "MPAT_SERDES_CSR", dlogMsg);

    mpatData &= expData;
    if (mpatData != expData) {
      snprintf(dlogMsg, sizeof(dlogMsg), "ERROR: MPAT serdes is not alive.");
      status &= DCV::GenericDlog::DLog(-1, NULL, mpatData, expData, expData,
                            U_HEX32, dlogMsg, slot, 0);
    }

    // Check XPAT serdes up
    regAddr = XPAT_SERDES_CSR;
    xpatData  = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rd=0x%08X", slot, regAddr, xpatData);
    PAT_DIAG_DEBUG(verbose, "XPAT_SERDES_CSR", dlogMsg);

    xpatData &= expData;
    if (xpatData != expData) {
      snprintf(dlogMsg, sizeof(dlogMsg), "ERROR: XPAT serdes is not alive.");
      status &= DCV::GenericDlog::DLog(-1, NULL, xpatData, expData, expData,
                            U_HEX32, dlogMsg, slot, 0);
    }
  }

  return status;
}

/************************************************************************
 * Check Period
 ************************************************************************/
static bool CheckPeriod(const utl_IPinML& iPins, int verbose)
{
  bool status=true;
  char strmsg[256];

  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    reg.write(DDS_INST, 0x80 << DDS_INST_INST_OFFSET); //CFR1
    if (verbose) {
      printf("DDS CFR1: Upper 0x%08x, Lower 0x%x\n",
              reg.read(DDS_DATA_U), reg.read(DDS_DATA_L));
    }

    reg.write(DDS_INST, 0x81 << DDS_INST_INST_OFFSET); //CFR2
    if (verbose) {
      printf("DDS CFR2: Upper 0x%08x, Lower 0x%x\n",
              reg.read(DDS_DATA_U), reg.read(DDS_DATA_L));
    }

    reg.write(DDS_INST, 0x86 << DDS_INST_INST_OFFSET); //PCR0
    unsigned long long seqClkTuning = reg.read(DDS_DATA_L);
    int rdat = reg.read(DDS_DATA_U);
    seqClkTuning = seqClkTuning | ((unsigned long long)(rdat&0xffff)<<32);
    if (verbose) {
      printf("DDS PCR0: Upper 0x%08x, Lower 0x%llx\n",
              rdat, seqClkTuning & 0xffffffff);
      printf("Sequencer Clock Tuning   : 0x%llx\n", seqClkTuning);
    }

    // measure clock frequency
    reg.write(SEQ_CLK_CSR, 0xffff); //kick off measurement
    TIME.Wait(100e-3);
    rdat = reg.read(SEQ_CLK_CSR);

    double clkFreq = ((rdat >> 15) & 0x7fff) * 100.0 / 8192;
    double expFreq = 281474976710656.0 * 6.25 / seqClkTuning;
    if ((clkFreq > (expFreq + 0.1)) || (clkFreq < (expFreq - 0.1)))
    {
      snprintf(strmsg, sizeof(strmsg), "ERROR: Sequencer Clock Frequency: "
               "Exp=%0.2fMHz, Read=%0.2fMHz\n", expFreq, clkFreq);
      DCV::GenericDlog::DLogFailMessage(slot, 0, 0, strmsg,"");
      return false;
    } else {
      if (verbose) {
        printf("PASSED: Sequencer Clock Frequency: Exp=%0.2fMHz, "
               "Read=%0.2fMHz\n", expFreq, clkFreq);
      }
    }
  }

  return status;
}

/************************************************************************
 * Print Memory Data
 ************************************************************************/
void PrintMemoryData(int slot, string memName, int startAddr,
                     unsigned int dataLen, int *data)
{
  printf("=============================================================="
         "===========\n");
  printf("SLOT %d: %s SODIMM RAW DATA\n", slot, memName.c_str());
  printf("=============================================================="
         "===========\n");

  for (int i=0; i<dataLen; i+=6)
  {
    printf("0x%04X: 0x%08x 0x%08x 0x%08x 0x%08x 0x%08x 0x%08x\n", startAddr+i,
          data[i], data[i+1], data[i+2], data[i+3], data[i+4], data[i+5]);
  }
  printf("\n");
}

/************************************************************************
 * Print Pattern Data
 ************************************************************************/
static void PrintPatternData(string strName, int startAddr, int dataLen,
                      Cosmos::ArrayOfInt data)
{
  printf("=============================================================="
         "===========\n");
  printf("%s\n", strName.c_str());
  printf("=============================================================="
         "===========\n");

  for (int i=0; i<dataLen; i+=6)
  {
    printf("0x%04X: 0x%08x 0x%08x 0x%08x 0x%08x 0x%08x 0x%08x\n", startAddr+i,
          data[i], data[i+1], data[i+2], data[i+3], data[i+4], data[i+5]);
  }
  printf("\n");
}

/************************************************************************
 * Print Vector Data
 ************************************************************************/
void PrintVectData(string strName, int vectorLen, int *data[72], int direction)
{
  printf("=============================================================="
         "======================\n");
  printf("%s\n", strName.c_str());
  printf("=============================================================="
         "======================\n");
  if (direction == 1) {
    printf("          PE6         PE5 <------ PE4        PE3 <----- "
           "PE2        PE1 <----- PE0\n");
  }

  else if (direction == 2) {
    printf("          PE6  -----> PE5         PE4        PE3 -----> "
           "PE2        PE1 -----> PE0\n");
  }

  else if (direction == 3) {
    printf("          PE6  <----- PE5 ------> PE4        PE3        "
           "PE2        PE1        PE0\n");
  } else {
    printf("          PE6         PE5         PE4        PE3        "
           "PE2        PE1        PE0\n");
  }
  printf("--------------------------------------------------------------"
         "----------------------\n");

  for (int i=0; i<vectorLen; i++)
  {
    printf("V%-3d: ", i);

    for (int j=71; j>=61; j--) {
      printf("%d", data[j][i]);
    }
    printf(" ");

    for (int j=60; j>=50; j--) {
      printf("%d", data[j][i]);
    }
    printf(" ");

    for (int j=49; j>=40; j--) {
      printf("%d", data[j][i]);
    }
    printf(" ");

    for (int j=39; j>=30; j--) {
      printf("%d", data[j][i]);
    }
    printf(" ");

    for (int j=29; j>=20; j--) {
      printf("%d", data[j][i]);
    }
    printf(" ");

    for (int j=19; j>=10; j--) {
      printf("%d", data[j][i]);
    }
    printf(" ");

    for (int j=9; j>=0; j--) {
      printf("%d", data[j][i]);
    }

    printf("\n");
  }
  printf("\n");
}


/************************************************************************
 * Clear Fail Counters
 ************************************************************************/
void ClearFailCounters(const utl_IPinML& iPins, int verbose)
{
    int  regAddr = VGEN_CSR;
    int  wrData=0x0;
    char strMsg[256];

    // Get resources
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register  &reg(hwc.getRegister());

    //loop on all resources:
    for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
        Core::HWContext::ResourcePusher pushit(hwc,*rItr );
        reg.setResource(hwc.getResource());
        int slot = rItr.getSlotId();

        wrData = VGEN_CSR_MODE_WE | VGEN_CSR_INIT_SEQ;
        reg.write(regAddr, wrData);
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot,regAddr,wrData);
        PAT_DIAG_DEBUG(verbose, "Clear fail counters", strMsg);
    }
}

/************************************************************************
 * Clear Capture Counter
 ************************************************************************/
void ClearCaptureCounter(const utl_IPinML& iPins, int verbose)
{
    int  regAddr = CGEN_CSR;
    int  wrData=0x0;
    char strMsg[256];

    // Get resources
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register  &reg(hwc.getRegister());

    //loop on all resources:
    for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
        Core::HWContext::ResourcePusher pushit(hwc,*rItr );
        reg.setResource(hwc.getResource());
        int slot = rItr.getSlotId();

        wrData = CGEN_CSR_SOFT_RST;
        reg.write(regAddr, wrData);
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot,regAddr,wrData);
        PAT_DIAG_DEBUG(verbose, "Clear capture counter", strMsg);
    }
}


/************************************************************************
 * Check Pin Fail Counter:  (Deprecated -- use CheckPinFailCnt2 instead)
 ************************************************************************/
bool CheckFailPinCnt(const utl_IPinML& iPins, int expFailCnt, bool dlog)
{
  int  regAddr = PFC_FAIL_CNT;
  int  failCnt=0, slot, ch;
  char dlogMsg[256];
  bool status=true;

  //-----------------------------------------------------------------
  // Resources: 0-8,10,12-20,22,24-32,34,36-44,46,48-56,58,60-70,72-82
  //-----------------------------------------------------------------
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  // pins: 0,1,2,3, ......., 83
  PinGroupFilter filtGrpBy1(iPins, 1);
  utl_IPinML grp1_iPins(filtGrpBy1.PinMLGroup());

  // pins: 9, 21, 33, 45, 57, ...
  PinGroupFilter filtByPin9(iPins, 12, 9);
  utl_IPinML grp2_iPins(filtByPin9.PinMLGroup());

  // pins: 11, 23, 35, 47, 59, ...
  PinGroupFilter filtByPin11(iPins, 12, 11);
  utl_IPinML grp3_iPins(filtByPin11.PinMLGroup());

  // Transfer IPinML to PinML
  PinML grp1_ML = UTL_GetPinMLFromPgid(grp1_iPins.GetPgid());
  PinML grp2_ML = UTL_GetPinMLFromPgid(grp2_iPins.GetPgid());
  PinML grp3_ML = UTL_GetPinMLFromPgid(grp3_iPins.GetPgid());

  // Add two groups together
  PinML newGrp_ML = grp1_ML;
  if (grp2_iPins.GetNumPins()) {
    newGrp_ML -= grp2_ML;
  }
  if (grp3_iPins.GetNumPins()) {
    newGrp_ML -= grp3_ML;
  }

  utl_IPinML testPins = UTL_GetInternalPinML(newGrp_ML);
  Core::Resource rsrc(testPins.GetFilteredTesterBusResource());
  //int totalPins = testPins.GetNumPins()+1;

  //loop on all resources:
  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    slot = rItr.getSlotId();
    ch   = rItr.getInstrRelativeId();

    int rdData = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rdData);
    //PAT_DIAG_DEBUG(verbose, "Pin fail counter", dlogMsg);
    failCnt += rdData;

    // Dlog
    if (rdData) {
      snprintf(dlogMsg, sizeof(dlogMsg), "Pin %2d fail count", ch);
      status &= GenericDlog::DLog(0, slot, ch, rdData, expFailCnt,
                                  expFailCnt, expFailCnt,
                                  DCV::DLOG_SCALE_NONE,
                                  DCV::DLOG_UNIT_INT, dlogMsg);
    }
  }

#if 0
  if ((dlog) || (verbose))
  {
    int expTotalFailCnt = expFailCnt * totalCh;
    snprintf(dlogMsg, sizeof(dlogMsg), "Total Pin Fail Count");
    status &= GenericDlog::DLog(-1, slot, 0, failCnt, expTotalFailCnt,
                                expTotalFailCnt, expTotalFailCnt,
                                DCV::DLOG_SCALE_NONE,
                                DCV::DLOG_UNIT_INT, dlogMsg);
  }
#endif

  return status;
}

/************************************************************************
 * Check Pin Fail Counters
 ************************************************************************/
bool CheckPinFailCnt2(const utl_IPinML& iPins, int expFailCnt, bool dlog)
{
  int  failCnt=0, slot, ch;
  char dlogMsg[256];
  bool status=true;

  //-----------------------------------------------------------------
  // Resources: 0-8,10,12-20,22,24-32,34,36-44,46,48-56,58,60-70,72-82
  //-----------------------------------------------------------------
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  utl_IPinML testPins = iPins;
  Core::Resource rsrc(testPins.GetFilteredTesterBusResource());

  //loop on all resources:
  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(*rItr);
    slot = rItr.getSlotId();
    ch   = rItr.getInstrRelativeId();

    int rdData = reg.read(PFC_FAIL_CNT);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, PFC_FAIL_CNT, rdData);
    failCnt += rdData;

    // Dlog
    snprintf(dlogMsg, sizeof(dlogMsg), "Pin %2d fail count", ch);
    status &= GenericDlog::DLog(0, slot, ch, rdData, expFailCnt,
                                expFailCnt, expFailCnt,
                                DCV::DLOG_SCALE_NONE,
                                DCV::DLOG_UNIT_INT, dlogMsg);
  }

  return status;
}


/************************************************************************
 * Check Global Pin Fail Counter:
 ************************************************************************/
bool CheckGlobalFailCnt(const utl_IPinML& iPins, int expFailCnt, bool dlog,
                        int verbose)
{
  int  regAddr = GFC_FAIL_CNT;
  char dlogMsg[256];
  bool status=true;

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    int rdData = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rdData);
    //PAT_DIAG_DEBUG(verbose, "Global fail counter", dlogMsg);

    if (isSim()) {
      rdData = expFailCnt;
    }

    // Dlog
    if ((verbose) || (dlog)) {
      snprintf(dlogMsg, sizeof(dlogMsg), "Total Global Fail Count");
      status &= GenericDlog::DLog(-1, slot, 0, rdData, expFailCnt, expFailCnt,
                                  expFailCnt, DCV::DLOG_SCALE_NONE,
                                  DCV::DLOG_UNIT_INT, dlogMsg);
    }
  }

  return status;
}



/************************************************************************
 * Check Fail Capture Store Count:
 ************************************************************************/
bool CheckCaptureFailCnt(const utl_IPinML& iPins, int expFailCnt,
                         bool dlog, int verbose)
{
  int  regAddr = CSC_FAIL;
  char dlogMsg[256];
  bool status=true;

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    int rdData = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rdData);
    PAT_DIAG_DEBUG(verbose, "Fail capture count", dlogMsg);

    if (isSim()) {
      rdData = expFailCnt;
    }

    // Dlog
    if ((dlog) || (verbose)) {
      snprintf(dlogMsg, sizeof(dlogMsg), "Total Capture Fail Count");
      status &= GenericDlog::DLog(-1, slot, 0, rdData, expFailCnt, expFailCnt,
                                  expFailCnt, DCV::DLOG_SCALE_NONE,
                                  DCV::DLOG_UNIT_INT, dlogMsg);
    }
  }

  return status;
}

/************************************************************************
 * Display cycle counter and fail coiunter values, but do not test against
 * limits.
 ************************************************************************/
bool DisplayCounters(const utl_IPinML& iPins)
{
	bool status=true;

	// Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	//loop on all resources:
	for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc,*rItr );
		reg.setResource(hwc.getResource());
		int slot = rItr.getSlotId();

		char dlogMsg[256];
		int regAddr=FCC_TSTCA;
		int data = reg.read(regAddr);
		snprintf(dlogMsg, sizeof(dlogMsg), "Cycle Count A       Slot %2d: reg=0x%04X, "
						"rdData=0x%08X", slot, regAddr, data);
		GenericDlog::DLogTestMessage(1, dlogMsg);
		regAddr=FCC_TSTCB;
		data = reg.read(regAddr);
		snprintf(dlogMsg, sizeof(dlogMsg), "Cycle Count B       Slot %2d: reg=0x%04X, "
						"rdData=0x%08X", slot, regAddr, data);
		GenericDlog::DLogTestMessage(1, dlogMsg);
		regAddr = GFC_FAIL_CNT;
		data = reg.read(regAddr);
		snprintf(dlogMsg, sizeof(dlogMsg), "Global Fail Count   Slot %2d: reg=0x%04X, "
						"rdData=0x%08X", slot, regAddr, data);
		GenericDlog::DLogTestMessage(1, dlogMsg);
		regAddr = CSC_FAIL;
		data = reg.read(regAddr);
		snprintf(dlogMsg, sizeof(dlogMsg), "Capture Fail Count  Slot %2d: reg=0x%04X, "
						"rdData=0x%08X", slot, regAddr, data);
		GenericDlog::DLogTestMessage(1, dlogMsg);
	}

	return status;
}

/************************************************************************
 * Display global fail counter and test against limits.
 ************************************************************************/
bool checkGFC(const utl_IPinML& iPins, unsigned expectVal)
{
	bool status=true;

	// Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	//loop on all resources:
	for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(*rItr);
		int slot = rItr.getSlotId();

		char dlogMsg[256];
		unsigned data = reg.read(GFC_FAIL_CNT);
		snprintf(dlogMsg, sizeof(dlogMsg), "GFC_FAIL_CNT");
		status &= GenericDlog::DLog(-1, slot, 0, data, expectVal,
		                      expectVal, expectVal, DCV::DLOG_SCALE_NONE,
		                      DCV::DLOG_UNIT_INT, dlogMsg);
	}

	return status;
}

/************************************************************************
 * Check Sequencer Cycle Counter A:
 * This is the primary cycle counter.
 * expectCycleCountA is the expected Sequencer cycle count (DUT cycles / 8)
 ************************************************************************/
bool CheckCycleCnt(const utl_IPinML& iPins, unsigned long long  expCycleCntA,
                   bool dlog, int verbose)
{
  int  regAddr=FCC_TSTCA;
  char dlogMsg[256];
  bool status=true;
  unsigned int expCycleCnt32;

  expCycleCnt32 = expCycleCntA & 0xFFFFFFFF;

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    int rdCycleCnt = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rdCycleCnt);
    PAT_DIAG_DEBUG(verbose, "Read sequencer cycle counter", dlogMsg);

    if (isSim()) {
      rdCycleCnt = expCycleCnt32;
    }

    if ((dlog) || (verbose)) {
      if (expCycleCntA >= 0xFFFFFFFFULL) {
        snprintf(dlogMsg, sizeof(dlogMsg),
                "Total Sequencer Cycle count (32 bits only)");
      } else {
        snprintf(dlogMsg, sizeof(dlogMsg),
                "Total Sequencer Cycle count");
      }
      status &= GenericDlog::DLog(-1, slot, 0, rdCycleCnt, expCycleCnt32,
                          expCycleCnt32, expCycleCnt32, DCV::DLOG_SCALE_NONE,
                          DCV::DLOG_UNIT_INT, dlogMsg);
    }
  }

  return status;
}


/************************************************************************
 * Check Vector Sequencer Instruction Pointer. After a pttern burst, it
 * will contain the last executed parallel vector.
 ************************************************************************/
bool CheckTxVectorCnt(const utl_IPinML& iPins, bool dlog,
                      const unsigned long long testVectCnt, int verbose)
{
  int  regAddr=SEQ_IPTR;
  int  rdData, txVecCnt=0x0;
  char dlogMsg[256], strmsg[256];
  bool status=true;

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    rdData = reg.read(regAddr);
    snprintf(strmsg, sizeof(strmsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rdData);
    PAT_DIAG_DEBUG(verbose, "SEQ_IPTR", strmsg);

    int pageAddr   = (rdData & 0xffffff80) >> 3;
    int iptrOffset = rdData & 0x7f;
    txVecCnt = ((rdData & 0x7f) + 1) * 8;

    snprintf(strmsg, sizeof(strmsg), "0x%x", pageAddr);
    PAT_DIAG_DEBUG(verbose, "Sequencer page address       ", strmsg);
    snprintf(strmsg, sizeof(strmsg), "0x%x", iptrOffset);
    PAT_DIAG_DEBUG(verbose, "Sequencer instruction pointer", strmsg);
    PAT_DIAG_DEBUG(verbose, "Total vectors transmitted    ", txVecCnt);

    if (isSim()) {
      txVecCnt = testVectCnt;
    }

    // Compare the expected and Tx vector counts
    if ((dlog) || (verbose))
    {
    snprintf(dlogMsg, sizeof(dlogMsg), "Total Tx Vector Count");
    status &= GenericDlog::DLog(-1, slot, 0, txVecCnt, testVectCnt,
                                  testVectCnt, testVectCnt,
                                  DCV::DLOG_SCALE_NONE,
                                  DCV::DLOG_UNIT_INT, dlogMsg);
    }
  }

  return status;
}


/************************************************************************
 * CheckRxVectorCnt()
 ************************************************************************/
bool CheckRxVectorCnt(const utl_IPinML& iPins, bool dlog,
                      const unsigned long long testVectCnt, int verbose,
                      int captureType)
{
  int  rxVecCnt=0x0;
  char dlogMsg[256];
  bool status=true;

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    // Get the number of captured vectors
    unsigned  regAddr(0);
    unsigned  mask(0);
    if (captureType == DCV::DataCapture) {
      regAddr = CSC_DATA;
      mask    = CSC_DATA_VAL;
    }
    else {
      regAddr = CSC_FAIL;
      mask    = CSC_FAIL_VAL;
    }
    rxVecCnt = reg.read(regAddr) & mask;
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rxVecCnt);
    PAT_DIAG_DEBUG(verbose, "Rx vector count", dlogMsg);

    if (isSim()) {
      rxVecCnt = testVectCnt;
    }

    // Compare the expected and Rx vector counts
    if ((dlog) || (verbose))
    {
      snprintf(dlogMsg, sizeof(dlogMsg), "Total Rx Vector Count");
      status &= GenericDlog::DLog(-1, slot, 0, rxVecCnt, testVectCnt,
                                  testVectCnt, testVectCnt,
                                  DCV::DLOG_SCALE_NONE,
                                  DCV::DLOG_UNIT_INT, dlogMsg);
    }
  }

  return status;
}

/************************************************************************
 * Get Pattern Data from File:
 ************************************************************************/
static void GetTxExptPatData(int& startAddr, Cosmos::ArrayOfInt &data,
                             int& dataLen, int verbose)
{
  using namespace LTXC::MP1DiagPatPsr;
  MP1DiagPatternParser *mp1Parser(MP1DiagPatternParser::currentParser());
  //std::cout << *mp1Parser << std::endl;

  for (PatternMap::const_iterator str(mp1Parser->patterns.begin()),
       sEnd(mp1Parser->patterns.end()); str != sEnd; ++str)
  {
    LTXC::MP1DiagPatPsr::Pattern const *const pat(str->second);
    pat->getIArray(data);
    startAddr = pat->loadAddress;
    dataLen = data.size();

    // Print pattern data
    if (verbose) {
      PrintPatternData("MPAT: EXPECTED PATTERN DATA",startAddr,dataLen,data);
    }
  }
}

/************************************************************************
 * Get Pattern Data from Drive Memory
 ************************************************************************/
static void GetTxMemPatData(const utl_IPinML& iPins, int startAddr,
                            int *rdData, int dataLen, int verbose)
{
  char dlogMsg[256];

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    // Set the start address
    reg.write(TXR_DIR_ADR, startAddr & TXR_DIR_ADR_ADDR);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %-2d: reg=0x%04x, wrData=0x%08x",
             slot, TXR_DIR_ADR, startAddr & TXR_DIR_ADR_ADDR);
    PAT_DIAG_DEBUG(verbose, "Set the start address", dlogMsg);

    // Read memory data
    for (int i=0; i<dataLen; i++) {
      rdData[i] = reg.read(TXR_DIR_DAT);
    }

    // Print memory data
    if (verbose) {
      PrintMemoryData(slot, "MPAT", startAddr, dataLen, rdData);
    }
  }
}


/************************************************************************
 * Get Drive Memory Data
 ************************************************************************/
bool GetTxMemRawData(int slot, Core::Register &reg, unsigned int startAddr,
                     int dataLen, int *rdData, int verbose)
{
  char dlogMsg[256];

  if (startAddr > TXR_DIR_ADR_ADDR) {
    snprintf(dlogMsg, sizeof(dlogMsg), "GetTxMemRawData() invalid "
            "parameters: startAddr > 0x%x", TXR_DIR_ADR_ADDR);
    DCV::GenericDlog::DLogFailMessage(slot, 0, 0, dlogMsg, "");
    return false;
  }

  // Set the start address
  reg.write(TXR_DIR_ADR, startAddr & TXR_DIR_ADR_ADDR);
  snprintf(dlogMsg, sizeof(dlogMsg), "Slot %-2d: reg=0x%04x, wrData=0x%08x",
          slot, TXR_DIR_ADR, startAddr & TXR_DIR_ADR_ADDR);
  PAT_DIAG_DEBUG(verbose, "Set the start address", dlogMsg);

  // Read memory data
  for (int i=0; i<dataLen; i++) {
    rdData[i] = reg.read(TXR_DIR_DAT);
  }

  // Print memory data
  if (verbose) {
    PrintMemoryData(slot, "MPAT", startAddr, dataLen, rdData);
  }

  return true;
}

// Return 'true' if a pattern is executing, false otherwise.  Uses the status
// poller to check the contents of the MPAT_STATUS register.
bool checkPatternBusy(Core::Register &reg, int verbose)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Resource const &rsrcs(hwc.getResource());
	if (rsrcs.empty()) {
		return true;
	}
	for (Core::SegmentRsrcIter rtr(rsrcs); !rtr.atEnd(); ++rtr) {
		Core::HWContext::ResourcePusher pushit(hwc, *rtr);
		reg.setResource(hwc.getResource());
		Core::HwStatus::ItemPtr patBusy(reg.getStatusItem("PAT_RUN_EN")); // do not rely on transient PAT_BUSY
		if ((! isSim()) && (patBusy->isSet())) {
			PAT_DIAG_DEBUG(verbose, "Note: cannot access capture memory while pattern is executing.", "");
			return true;
		}
	}  // for SegmentRsrcIter
	return false;
}

/************************************************************************
 * Get Capture Memory Data:
 *
 * The read return is a hydrant:
 *     Vector address for the First Data/Fail (32-bits)
 *     Cycle count for the First Data/Fail  (32-bits)
 *     Vector Data/Fail for CH BITN:31-0
 *     Vector Data/Fail for CH BITN:63-32
 *     Vector Data/Fail for CH BITN:71-64
 ************************************************************************/
bool GetRxMemRawData(int slot, Core::Register &reg, unsigned int startAddr,
                     int dataLen, int *rdData, int verbose, int captureType)
{
  char dlogMsg[256];

  if (startAddr > CLC_PTR_ADR) {
    snprintf(dlogMsg, sizeof(dlogMsg), "GetRxMemRawData() invalid "
            "parameters: startAddr > 0x%x", CLC_PTR_ADR);
    DCV::GenericDlog::DLogFailMessage(slot, 0, 0, dlogMsg, "");
    return false;
  }
  if ((captureType != DCV::DataCapture) && (captureType != DCV::FailCapture)) {
    snprintf(dlogMsg, sizeof(dlogMsg), "GetRxMemRawData() invalid "
            "parameter: dataCapture == %d, should be %d or %d",
            captureType, DCV::DataCapture, DCV::FailCapture);
    DCV::GenericDlog::DLogFailMessage(slot, 0, 0, dlogMsg, "");
    return false;
  }
  if (checkPatternBusy(reg, verbose)) {
    return false;
  }

#if 0
  // Reset capture retrieval engine
  reg.write(CLC_CSR, CLC_CSR_CLC_RST);
  snprintf(dlogMsg, sizeof(dlogMsg), "Slot %-2d: reg=0x%04x, wrData=0x%08x",
          slot, CLC_CSR, CLC_CSR_CLC_RST);
  PAT_DIAG_DEBUG(verbose, "Reset capture engine", dlogMsg);
#endif

  // Write the start address
  unsigned data = ((startAddr & CLC_PTR_ADR) << CLC_PTR_ADR_OFFSET) |
                  ((captureType) << CLC_PTR_DATA_MD_OFFSET) ;
  reg.write(CLC_PTR, data);
  snprintf(dlogMsg, sizeof(dlogMsg), "Slot %-2d: reg=0x%04x, wrData=0x%08x",
          slot, CLC_PTR, startAddr & CLC_PTR_ADR);
  PAT_DIAG_DEBUG(verbose, "Set the start address", dlogMsg);

  for (int i=0; i<dataLen; i++) {
    rdData[i] = reg.read(CLC_DAT_1);
  }

  reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);

  // Write to new address to stop current fetch and reset the read pipe
  reg.write(CLC_PTR, data);
  snprintf(dlogMsg, sizeof(dlogMsg), "Slot %-2d: reg=0x%04x, wrData=0x%08x",
          slot, CLC_PTR, startAddr & CLC_PTR_ADR);
  PAT_DIAG_DEBUG(verbose, "Write new addr to reset pipe", dlogMsg);

  // Print memory data
  if (verbose) {
    PrintMemoryData(slot, "XPAT (CLC_DAT_1)", startAddr, dataLen, rdData);
  }

  return true;
}


/************************************************************************
 * Get Capture Memory Pattern Data:
 *
 * The read return is a hydrant:
 *     Vector address for the First Data/Fail (32-bits)
 *     Cycle count for the First Data/Fail  (32-bits)
 *     Vector Data/Fail for CH BITN:31-0
 *     Vector Data/Fail for CH BITN:63-32
 *     Vector Data/Fail for CH BITN:71-64
 ************************************************************************/
bool GetRxMemVectPattern(int slot, Core::Register &reg, unsigned int startAddr,
                         int vectorLen, int direction, int wordn,
                         int *testPatData[72], int *rdData[72], int verbose,
                         bool NoLB, int captureType)
{
  char dlogMsg[256], strmsg[256];

  if (startAddr > CLC_PTR_ADR) {
    snprintf(dlogMsg, sizeof(dlogMsg), "GetRxMemVectPattern() invalid "
            "parameters: startAddr > 0x%x", CLC_PTR_ADR);
    DCV::GenericDlog::DLogFailMessage(slot, 0, 0, dlogMsg, "");
    return false;
  }
  if ((captureType != DCV::DataCapture) && (captureType != DCV::FailCapture)) {
    snprintf(dlogMsg, sizeof(dlogMsg), "GetRxMemVectPattern() invalid "
            "parameter: dataCapture == %d, should be %d or %d",
            captureType, DCV::DataCapture, DCV::FailCapture);
    DCV::GenericDlog::DLogFailMessage(slot, 0, 0, dlogMsg, "");
    return false;
  }
  if (checkPatternBusy(reg, verbose)) {
    return false;
  }

  // Write the start address
  unsigned data = ((startAddr & CLC_PTR_ADR) << CLC_PTR_ADR_OFFSET) |
                  ((captureType) << CLC_PTR_DATA_MD_OFFSET) ;
  reg.write(CLC_PTR, data);
  snprintf(dlogMsg, sizeof(dlogMsg), "Slot %-2d: reg=0x%04x, wrData=0x%08x",
          slot, CLC_PTR, startAddr & CLC_PTR_ADR);
  PAT_DIAG_DEBUG(verbose, "Set the start address", dlogMsg);

  // Read memory data
  int *vectAddr;
  int *cycleCnt;
  int *vecData0;
  int *vecData1;
  int *vecData2;
  int *vecData3;

  vectAddr = new int[vectorLen];
  cycleCnt = new int[vectorLen];
  vecData0 = new int[vectorLen];
  vecData1 = new int[vectorLen];
  vecData2 = new int[vectorLen];
  vecData3 = new int[vectorLen];

  for (int i=0; i<vectorLen; i++)
  {
    vectAddr[i] = 0; //Vector addr
    cycleCnt[i] = 0; //Cycle count
    vecData0[i] = 0; //Vector ch31-0
    vecData1[i] = 0; //Vector ch63-32
    vecData2[i] = 0; //Vector ch71-64
    vecData3[i] = 0; //Vector ch127-72
  }

  // 1 word for 32 bit map
  if (wordn == 0) {
    for (int i=0; i<vectorLen; i++)
    {
      vectAddr[i] = reg.read(CLC_DAT_0); //Vector addr
      cycleCnt[i] = reg.read(CLC_DAT_0); //Cycle count
      vecData0[i] = reg.read(CLC_DAT_0); //Vector ch31-0
    }
  }

  // 2 word for 64 bit map
  else if (wordn == 1) {
    for (int i=0; i<vectorLen; i++)
    {
      vectAddr[i] = reg.read(CLC_DAT_0); //Vector addr
      cycleCnt[i] = reg.read(CLC_DAT_0); //Cycle count
      vecData0[i] = reg.read(CLC_DAT_0); //Vector ch31-0
      vecData1[i] = reg.read(CLC_DAT_0); //Vector ch63-32
    }
  }

  // 3 word for 96 bit map
  else if (wordn == 2) {
    for (int i=0; i<vectorLen; i++)
    {
      vectAddr[i] = reg.read(CLC_DAT_0); //Vector addr
      cycleCnt[i] = reg.read(CLC_DAT_0); //Cycle count
      vecData0[i] = reg.read(CLC_DAT_0); //Vector ch31-0
      vecData1[i] = reg.read(CLC_DAT_0); //Vector ch63-32
      vecData2[i] = reg.read(CLC_DAT_0); //Vector ch71-64
    }
  }

  // 4 word for 128 bit map
  else if (wordn == 3) {
    for (int i=0; i<vectorLen; i++)
    {
      vectAddr[i] = reg.read(CLC_DAT_0); //Vector addr
      cycleCnt[i] = reg.read(CLC_DAT_0); //Cycle count
      vecData0[i] = reg.read(CLC_DAT_0); //Vector ch31-0
      vecData1[i] = reg.read(CLC_DAT_0); //Vector ch63-32
      vecData2[i] = reg.read(CLC_DAT_0); //Vector ch71-64
      vecData3[i] = reg.read(CLC_DAT_0); //Vector ch127-72
    }
  }

  // Print vector address and cycle count
  if (verbose) {
      printf("\n===============================================================================================================\n");
      printf("SLOT %d: XPAT (CLC_DAT_0) Vector Address, Cycle Count, Data\n", slot);
      printf("===============================================================================================================\n");

      for (int i=0; i<vectorLen; i++)
      {
        printf("V%-3d: Addr=0x%08x, Cycle=0x%08x, Data0=0x%08x, Data1=0x%08x, "
               "Data2=0x%08x, Data3=0x%08x\n", i, vectAddr[i], cycleCnt[i],
               vecData0[i], vecData1[i], vecData2[i], vecData3[i]);
      }
  }

  for (int ch=0; ch<MAX_MEM_CH; ch++)
  {
    for (int vec=0; vec<vectorLen; vec++)
    {
      if (ch<32) {
        rdData[ch][vec] = (vecData0[vec]>>ch) & 0x1;
      } else if (ch<64) {
        rdData[ch][vec] = (vecData1[vec]>>ch) & 0x1;
      } else if (ch<72) {
        rdData[ch][vec] = (vecData2[vec]>>ch) & 0x1;
      } else {
        rdData[ch][vec] = (vecData3[vec]>>ch) & 0x1;
      }
    }
  }

#if 0
  // Write to new address to stop current fetch and reset the read pipe
  reg.write(CLC_PTR, startAddr & CLC_PTR_ADR);
  snprintf(dlogMsg, sizeof(dlogMsg), "Slot %-2d: reg=0x%04x, wrData=0x%08x",
          slot, CLC_PTR, startAddr & CLC_PTR_ADR);
  PAT_DIAG_DEBUG(verbose, "Write new addr to reset pipe", dlogMsg);
#endif

  // print raw data
  if (verbose) {
    printf("\n==============================================================\n");
    printf("SLOT %d: XPAT (CLC_DAT_0) SODIMM VECTOR DATA\n", slot);
    printf("==============================================================\n");
    printf("| Vector |   Ch31-0   |   Ch63-32  |   Ch71-64  |  Ch127-72  |\n");
    printf("--------------------------------------------------------------\n");

    for (int i=0; i<vectorLen; i++)
    {
      printf("| V%-3d   | 0x%08x   0x%08x   0x%08x    0x%08x |\n", i,
            vecData0[i], vecData1[i], vecData2[i], vecData3[i]);
    }
    printf("\n");
  }

  // In Simulation mode, use the expected vector data instead
  if (isSim()) {
    int rxMemCh;
    for (int txMemCh=0; txMemCh<MAX_MEM_CH; txMemCh++)
    {
      if (NoLB) {
        rxMemCh = txMemCh;
      } else {
        rxMemCh = GetRxMemCh(txMemCh);
      }
      if (rxMemCh == 99) {
        continue;
      }

      for (int vec=0; vec<vectorLen; vec++)
      {
        rdData[rxMemCh][vec] = testPatData[txMemCh][vec];
        //printf("rdData[%2d][%3d]=0x%x\n", rxMemCh, vec, rdData[rxMemCh][vec]);
      }
    }
  }

  // Print memory data
  if (verbose) {
    snprintf(strmsg, sizeof(strmsg),
            "SLOT %d: XPAT CAPTURED VECTOR PATTERN", slot);
    PrintVectData(strmsg, vectorLen, rdData, direction);
  }

  // deallocate the array
  delete[] vectAddr;
  delete[] cycleCnt;
  delete[] vecData0;
  delete[] vecData1;
  delete[] vecData2;
  delete[] vecData3;

  return true;
}


/************************************************************************
 * Clear MPAT SODIMM Memory Data:
 ************************************************************************/
void ClearTxMemData(const utl_IPinML& iPins, int startAddr,
                    int clearLen, int dumpLen, int verbose)
{
  //--------------------------------
  // Get resources
  //--------------------------------
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());
  Core::HWContext::ResourcePusher pushit(hwc, rsrc);

  if (checkPatternBusy(reg, verbose)) {
    return;
  }

  //loop on all resources:
  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    //--------------------------------
    // Write data:
    //--------------------------------
    reg.write(TXR_DIR_ADR, startAddr);

#if 0
    for (int i=0; i<clearLen; i++) {
      reg.write(TXR_DIR_DAT, 0x0);
    }
#endif

#if 1 //Using DMA Write
    int *wrBuff = new int[clearLen];
    int *buff = wrBuff;
    for (int i=clearLen; --i >= 0;
      *buff++ = 0x0
    );
    Cosmos::ArrayOfInt wrData(wrBuff, clearLen, false);
    reg.dmaWrite(TXR_DIR_DAT, wrData);
    if (wrBuff) delete[](wrBuff);
#endif

    //--------------------------------
    // Read data:
    //--------------------------------
    if (verbose) {
      int *rdData;
      rdData = new int[dumpLen];
      GetTxMemRawData(slot, reg, startAddr, dumpLen, rdData, verbose);
      delete[] rdData;
    }
  }
}

/************************************************************************
 * Clear XPAT SODIMM Memory Data:
 ************************************************************************/
void ClearRxMemData(const utl_IPinML& iPins, int startAddr,
                    int clearLen, int dumpLen, int verbose, int captureType)
{
  //--------------------------------
  // Get resources
  //--------------------------------
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());
  Core::HWContext::ResourcePusher pushit(hwc, rsrc);

  if (checkPatternBusy(reg, verbose)) {
    return;
  }

  //loop on all resources:
  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    //--------------------------------
    // Write data:
    //--------------------------------

    // Reset capture retrieval engine
    reg.write(CLC_CSR, CLC_CSR_CLC_RST);

    // Write the start address
    unsigned data = ((startAddr & CLC_PTR_ADR) << CLC_PTR_ADR_OFFSET) |
                    ((captureType) << CLC_PTR_DATA_MD_OFFSET) ;
    reg.write(CLC_PTR, data);

    // Write the data
    int *wrBuff = new int[clearLen];
    int *buff = wrBuff;
    for (int i=clearLen; --i >= 0;
      *buff++ = 0x0
    );
    Cosmos::ArrayOfInt wrData(wrBuff, clearLen, false);
    reg.dmaWrite(CLC_DAT_1, wrData);
    if (wrBuff) delete[](wrBuff);

    // Write to new address to stop current fetch and reset the read pipe
    reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);
    reg.write(CLC_PTR, data);

    //--------------------------------
    // Read data:
    //--------------------------------
    if (verbose)
    {
      int *rdData;
      rdData = new int[dumpLen];
      GetRxMemRawData(slot, reg, startAddr, dumpLen, rdData, verbose, captureType);
      delete[] rdData;
    }
  }
  TIME.Wait(100e-3);
}


/************************************************************************
** Check if Opcode event received after starting pattern sequencer
*************************************************************************/
static bool CheckEvent(const utl_IPinML& iPins, int verbose)
{
  bool status=true;
  char strMsg[256];
  int regAddr = MPAT_EVRDBG;
  int rdData;

  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    rdData = reg.read(regAddr);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rdData);
    PAT_DIAG_DEBUG(verbose, "MPAT_EVRDBG", strMsg);
    if (verbose) {
      int evrdbg = (rdData & MPAT_EVRDBG_FAIL) >> MPAT_EVRDBG_FAIL_OFFSET ;
      GenericDlog::DLogTestMessage(0, "MPAT_EVRDBG:FAIL = 0x%08x ", evrdbg);
      int loopback = (reg.read(VMC_GSF_CSR) & VMC_GSF_CSR_LPBK) >> VMC_GSF_CSR_LPBK_OFFSET;
      GenericDlog::DLogTestMessage(0, "VMC_GSF_CSR:LPBK = 0x%08x ", loopback);
      int vgen_stat = reg.read(VGEN_STAT);
      GenericDlog::DLogTestMessage(0, "VGEN_STAT = 0x%08x ", vgen_stat);
      int fcc_csr = (reg.read(FCC_CSR) & FCC_CSR_ST_FL) >> FCC_CSR_ST_FL_OFFSET;
      GenericDlog::DLogTestMessage(0, "FCC_CSR:ST_FL = 0x%08x ", fcc_csr);
    }

    if (!(rdData & MPAT_EVRDBG_OPC)) {
      status = false;
    }
  }

  return status;
}


/************************************************************************
** Check if trigger happens after starting pattern sequencer
*************************************************************************/
static bool CheckTrig(const utl_IPinML& iPins, int verbose)
{
  char strMsg[256];
  int regAddr = PAT_START_MOON_CNT;

  Core::Resource thisSlotRsrc;
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  //loop on all resources.
  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    thisSlotRsrc = hwc.getResource();
    reg.setResource(thisSlotRsrc);
    int slot = rItr.getSlotId();

    // First read
    int val1 = reg.read(regAddr) & PAT_START_MOON_CNT_VAL;
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, val1);
    PAT_DIAG_DEBUG(verbose, "Pattern start moon count, 1st read", strMsg);

    // Secons read
    int val2 = reg.read(regAddr) & PAT_START_MOON_CNT_VAL;
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, val2);
    PAT_DIAG_DEBUG(verbose, "Pattern start moon count, 2nd read", strMsg);

    // third read
    int val3 = reg.read(regAddr) & PAT_START_MOON_CNT_VAL;
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, val3);
    PAT_DIAG_DEBUG(verbose, "Pattern start moon count, 3rd read", strMsg);

    if (val2 == val3)
    {
      return true;
    } else {
      return false;
    }
  }
  return false;
}


/************************************************************************
 * Check Capture Busy:
 ************************************************************************/
int CheckCapBusy(const utl_IPinML& iPins, int verbose)
{
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    Core::HWContext::ResourcePusher pushit(hwc,*rtr);
    reg.setResource(hwc.getResource());
    Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called prior
    if (!isSim())
      tag->append(Core::HwStatus::Event(reg.getStatusItem("CSC_BUSY"), Core::HwStatus::IsClear), 1000000); //1s
    hwc.usDelay() |= tag.get();
  }
  hwc.usDelay().wait(); // wait for clear of run_en bit (pat not busy) on all segments

  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    Core::HWContext::ResourcePusher pushit(hwc, *rtr);
    reg.setResource(hwc.getResource());
    if (!isSim() && reg.getStatusItem("CSC_BUSY")->isSet()) {
      GenericDlog::DLogFailMessage(rtr.getSlotId(),0,0,"ERROR: capture busy timeout.","");
      return false;
    }
  }
  return true;
}


/************************************************************************
 * Pattern Sequencer Setup:
 ************************************************************************/
bool SeqSetup(const utl_IPinML& iPins, bool NoLB, int testVectCnt,
              int captureType, int verbose)
{
  bool status=true;
  int  capStartAddr = 0x0;

  // Clear fail/capture counters:
  ClearFailCounters(iPins, verbose);
  ClearCaptureCounter(iPins, verbose);

  // Clear XPAT and MPAT memory data
  int dumpLen  = 0x00000100;
  int clearLen = 0x0003ffff;
  if (isSim()) {
    clearLen = 0x100;
  }
  ClearTxMemData(iPins, 0x0, clearLen, dumpLen, verbose);
  ClearRxMemData(iPins, 0x0, clearLen, dumpLen, verbose, captureType);

  //----------------------------------------------------
  // Sequencer setup
  //----------------------------------------------------
  Core::Resource rsrcBy1;
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());

    // Disable force mode if in effect
    reg.write(PE_TX_FRC_MODE, 0);

    // Halt the CPU and turn off AUX_MEM, clear the error bits
    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
    reg.write(VGEN_CSR, VGEN_CSR_CLR_PAT);
    reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR|VGEN_CSR_CACHE_ERR|VGEN_CSR_FRM_ERR);
    reg.write(VGEN_CSR, VGEN_CSR_AUX_MEM_WE    |
                        VGEN_CSR_AUX_MEM_LB_WE |
                        VGEN_CSR_AUX_MEM_LEN_WE);

    reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);
    reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);
    //reg.write(CGEN_CSR, CGEN_CSR_HARD_RST);

    reg.write(CSC_DATA_PTR, capStartAddr);
    reg.write(CSC_FAIL_PTR, capStartAddr);
    reg.write(CGEN_DATA_LEN, testVectCnt);  // limit how many vectors to capture
    reg.write(CGEN_FAIL_LEN, testVectCnt);

#if 0
    // Set local loopback for the global fail signal.
    // Fail will not be sent to the segbus / cpi.
    reg.write(VMC_GSF_CSR, VMC_GSF_CSR_LPBK_WE | VMC_GSF_CSR_LPBK);
#else
    // Zero is the default after board reset.  This code is only needed to
    // clear out the (1) set by the above code.
    reg.write(VMC_GSF_CSR, VMC_GSF_CSR_LPBK_WE | 0);
#endif

    //Clear BUSY bit in CSC_CSR
    //reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);

    //Setup triggers/arms to trig always for DC, not FC")
    if (captureType == DCV::DataCapture)
    {
      reg.write(CGEN_INPUT_FILT_CSR,
                CGEN_INPUT_FILT_CSR_QUAL_WE                |
                0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // disable FC
                1 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC always
                CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
                2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
                1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always

    //Setup triggers/arms to trig always for FC, not DC")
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

  return status;
}


/************************************************************************
 * Unload the pattern data
 ************************************************************************/
void Unload(const utl_IPinML& iPins)
{
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pushit(hwc, rsrc);

  // SPR 149609:  Must do an 'abort' or 'unload' at the end of test, to force
  // un-registering of the default system event folder.
  loader->abort(hwc);
  loader->unload(hwc);

  // Deallocate the array
  vector<int *>::iterator it;
  for (it = testPatList.begin(); it != testPatList.end(); it++) {
    delete[] (*it);
  }
  testPatList.clear();
}


/************************************************************************
 * Load diag pattern file: Parse the diag pattern file and load its setup
 * to hw. It delegates the parsing to MP1DiagPatternmp1Parser.
 ************************************************************************/
bool Load(const utl_IPinML& iPins, char const *fileName, int verbose)
{
  bool status=true;
  char dlogMsg[256];
  int startAddr=0x0;
  int dataLen=0, errCnt=0;
  Cosmos::ArrayOfInt expData;

  //----------------------------------------------------
  // Load data to memory
  //----------------------------------------------------
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pushit(hwc, rsrc);
  int slot = rsrc.getSlotId();
  loader->load(fileName, hwc, true);
  TIME.Wait(100e-3);

  //----------------------------------------------------
  // Check period and moon alignment
  //----------------------------------------------------
  if (!isSim()) {
    // Check Sequencer Frequence
    status &= CheckPeriod(iPins, verbose);

    // Check Moon Alignment
    //status &= CheckMoonAlign(iPins);

    if (!status) {
      return status;
    }
  }

  //----------------------------------------------------
  // Check loaded pattern data in MPAT memory
  //----------------------------------------------------

  // Get the start address, data lenth, and expected pattern data
  GetTxExptPatData(startAddr, expData, dataLen, verbose);

  // Get mpat memory data
  int *gotData;
  gotData = new int[dataLen];
  GetTxMemPatData(iPins, startAddr, gotData, dataLen, verbose);

  // Compare the pattern data
  int numOfErrToPrint = 5;
  for (int i=0, j=0; i<dataLen; i++) {
    if (expData[i] != gotData[i]) {
      status = false;
      errCnt++;
      if (j<numOfErrToPrint) {
        j++;
        snprintf(dlogMsg, sizeof(dlogMsg), "Drive data: Index %d", i);
        status &= GenericDlog::DLog(-1, dlogMsg, gotData[i], expData[i],
        expData[i], U_HEX32, "", slot, 0);
      }
    }
  }
  if (!status) {
    snprintf(dlogMsg,sizeof(dlogMsg),"Number of passed data in Drive memory");
    status &= GenericDlog::DLog(-1, slot, 0, dataLen-errCnt, dataLen, dataLen,
                                dataLen, DCV::DLOG_SCALE_NONE,
                                DCV::DLOG_UNIT_INT, dlogMsg);
  }

  delete[] gotData;

  return status;
}


/************************************************************************
 * Start pattern execution
 ************************************************************************/
// timeout is in milli-seconds
bool Start(const utl_IPinML& iPins, char const *seqName,
           double timeout, bool checkFailCnt,
           bool doStartBurst, int verbose)
{
  bool status=true;

  // Read back to verify
  if (checkFailCnt) {
    status &= CheckFailPinCnt(iPins, 0, false);
    status &= CheckGlobalFailCnt(iPins, 0, false, verbose);
    status &= CheckCaptureFailCnt(iPins, 0, false, verbose);

    if (!status) {
      return status;
    }
  }

  //GenericDlog::DLog(123456, "", 0, 0, 0, U_HEX32, "Before start()", 0, 0);

  // Start pattern execution
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pushit(hwc, rsrc);
  int slot = rsrc.getSlotId();
  loader->start(seqName, hwc, timeout, doStartBurst);

  if (!isSim())
  {
    // If the TimeOut is 0 it means that the start will not wait for the pattern to finish.
    // So we have to Wait for 200mS (good enough) before Checking the Event and trig.
    // This delay assures that the Pattern has started and it is safe to check the event.
    if (doStartBurst && (timeout == 0.0))
      Cosmos::MicroSecDelay::wait(200000);

  // Check if event folder occurs
  if (doStartBurst && (!CheckEvent(iPins, verbose)))
  {
    DCV::GenericDlog::DLogFailMessage(slot,0,0,
                        "ERROR: Opcode event failed","");
    status = false;
  }

  // Check if trigger occurs
  if (doStartBurst && (!CheckTrig(iPins, verbose)))
  {
    DCV::GenericDlog::DLogFailMessage(slot,0,0,"ERROR: Trigger failed","");
    status = false;
  }

  if (!status) {
    return status;
    }
  }

#if 0
  if (!isSim()) {
    if (!(CheckCapLenTrigArm(iPins))) {
      status = false;
    }
  }
#endif

#if 0
  // Check if event folder occurs
  if (!CheckEvent(iPins))
  {
    DCV::GenericDlog::DLogFailMessage(slot,0,0,"ERROR: Opcode event failed","");
    status = false;
  }

  // Check if trigger occurs
  if (!CheckTrig(iPins))
  {
    DCV::GenericDlog::DLogFailMessage(slot,0,0,"ERROR: Trigger failed","");
    status = false;
  }
#endif

  return status;
}

