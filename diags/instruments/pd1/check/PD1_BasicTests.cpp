
/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD1_BasicTests.cpp
//
// Purpose: Contains PD Basic Test definition.
//
// History:
//          10/13/2014 Anthony T.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <cmath>

#include "PD1_CheckerSupport.h"
#include "PD1_Check_TestID_Registry.h"    // for PD_ck_Registry
#include "PD1_BasicTests.h"               // class definition.
#include "config/phx_pd1/PD1CalData.h"
#include "common/PD1_DiagUtil.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "SYSTEMDiag.h"                                         // for UTL_SYSTEMDIAG
#include "UnisonDlog.h"
#include "UTLDelayManager.h"
#include "EventBusTest.h"
#include "DcvPmu.h"//for g_pmu()
#include "dev/DcvMemory.h"

#include <sstream>

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_PD1::SEG1;
using namespace LTXC::PHX_PD1::SEG1::PDIG;
using LTXC::Cosmos::MicroSecDelay;

namespace LTXC {
  namespace Core {
    class Register;
  };
};

namespace {
    // return true is on simulator
    bool isSim() {
        static bool isSim = TesterBusIf::isSimMode();
        return isSim;
    }
}

#define PD1_REGFMT_0          0

ChkUtils BasicTest;
static UTL_DELAY_MANAGER*  viDelayManager = UTL_DELAY_MANAGER::GetDelayManager();

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {
    int verbose=0;        // verbosity level for debugging

    // fpga test id
    enum fpgaTestId {
        CPIN_ID,
        PDIG_ID,
    };

    // Structure to save slot and chip revisions
    typedef struct {
      int slot;
      int pdigMajor;
      int pdigMinor;
      int pdigRev;
    } ChipRev_t;
    vector<ChipRev_t> chipRevVec;
}


//======================================================================
// Board ID Test: 
//======================================================================

/************************************************************************
 * Get Board ID
 ************************************************************************/
static bool GetBoardId(const utl_IPinML& iPins) 
{
  bool status=true;
  char dlogMsg[256];

  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  // Loop on all slots
  for(SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) 
  {
    int slot = slotItr.getSlotId();
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    string partNum    = instr->getId().partNum();
    string serialNum  = instr->getId().serialNum();        
    string boardRev   = instr->getId().getFullVRev();
    string boardName  = instr->getId().partName();

    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: P/N: %-13s, "
            "Rev: %-6s, S/N: %11s, Type: %s\n", slot, partNum.c_str(),
            boardRev.c_str(), serialNum.c_str(), boardName.c_str());
    DCV::GenericDlog::DLogTestMessage(0, dlogMsg);
  }

  return status;
}

/************************************************************************
 * Get Chip Revisions
 ************************************************************************/
static bool GetChipRev(const utl_IPinML& iPins) 
{
  bool status=true;
  int  readRev=0x0, regAddr;
  int  pdigMajor=0, pdigMinor=0, pdigRev=0;
  ChipRev_t chipRev;
  
  // Clear structure
  chipRevVec.clear();

  // Get resources
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  PinGroupFilter filtGrpPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
  utl_IPinML pinGrpPerSlot(filtGrpPerSlot.PinMLGroup());
  Core::Resource rsrc(pinGrpPerSlot.GetFilteredTesterBusResource());

  //loop on all resources (segNum=1).
  for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) 
  {
    int slot = rItr.getSlotId();

    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());

    // Get PDIG FPGA Revision
    regAddr = CPIN::FPGA_REV;
    readRev = reg.read(regAddr);
    if (isSim()) {
      readRev = pdigRev; 
    } 
    pdigMajor = (readRev & CPIN::FPGA_REV_MAJOR) >> CPIN::FPGA_REV_MAJOR_OFFSET;
    pdigMinor = (readRev & CPIN::FPGA_REV_MINOR) >> CPIN::FPGA_REV_MINOR_OFFSET;
    pdigRev   = (readRev & CPIN::FPGA_REV_REV)   >> CPIN::FPGA_REV_REV_OFFSET;

    // Save revisions to vector
    chipRev.slot = slot;
    chipRev.pdigMajor = pdigMajor;
    chipRev.pdigMinor = pdigMinor;
    chipRev.pdigRev   = pdigRev;
    chipRevVec.push_back(chipRev);
  }

  return status;
}

/************************************************************************
 * Display Chip Revisions
 ************************************************************************/
void DisplayChipRev(const utl_IPinML& iPins)
{
  char strMsg[256];
  vector<ChipRev_t>::iterator it;

  // Get resources
  PinGroupFilter filtGrpPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
  utl_IPinML pinGrpPerSlot(filtGrpPerSlot.PinMLGroup());
  Core::Resource rsrc(pinGrpPerSlot.GetFilteredTesterBusResource());
  
  printf("\n");

  // Loop on all resources (segNum=1).
  for (SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) 
  {
    int slot = slotItr.getSlotId();

    for (it=chipRevVec.begin(); it<chipRevVec.end(); it++) 
    {
      if (it->slot == slot) {
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: PDIG: %d.%d.%d",
          it->slot,
          it->pdigMajor,
          it->pdigMinor,
          it->pdigRev);
        DCV::GenericDlog::DLogTestMessage(1, strMsg);
      }
    }
  }
  printf("\n");
}

/************************************************************************
 * Get PD1/PD2 FPGA Revision
 ************************************************************************/
static bool GetFpgaRev(const utl_IPinML& iPins) 
{
    bool status=true;
    int  readRev  = 0x0, regAddr=0x0;
    int  pdigLoRev = 0x1, pdigHiRev = 0xfe;
    int  pdigRev  = 0x0;
    char dlogMsg[256];

    // Get resources
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    //loop on all resources: regFmt=0, bus register, set the right segment
    for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
        int slot = rItr.getSlotId();  
        int segNum = 1;

        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);  

        // Get PDIG FPGA Revision
        regAddr = CPIN::FPGA_REV;
        readRev = reg.read(regAddr);

        if (isSim()) {
          readRev = pdigLoRev;
        }

        if (readRev == 0xdeadbad1) {
          status = false;
          snprintf(dlogMsg, sizeof(dlogMsg), "ERROR: PDIG Rev=0xdeadbad1");
          DCV::GenericDlog::DLogFailMessage(slot,0,0,dlogMsg,"");
        } else {
          pdigRev = readRev & CPIN::FPGA_REV_REV;
        }

        // dlog
        status &= DCV::GenericDlog::DLog(10, "PDIG Rev", pdigRev, 
                        pdigLoRev, pdigHiRev, U_HEX16, "", slot, 0);
    }

    return status;
}

/************************************************************************
 * TestChipId()
 ************************************************************************/
static bool TestChipId(const utl_IPinML& iPins)
{
    bool status=true;

    // Get PDIG FPGA revisions
    status &= GetFpgaRev(iPins);
    if (!status) {
        return status;
    }

    return status;
}

//=======================================================================
// Temperature Test
//=======================================================================


/************************************************************************
 * Check Board Temperature
 ************************************************************************/
static bool CheckBoardTemp(const utl_IPinML& iPins) 
{
    bool status=true;
    double  minTemp = 5.0;
    double  maxTemp = 70.0;
    double  temp=0;

    // Get resources
    Resource gRsrc(iPins.GetFilteredTesterBusResource());

    //loop on all resources
    for (SegmentRsrcIter rItr(gRsrc); !rItr.atEnd(); ++rItr) {
        int slot = rItr.getSlotId();  

        // Get the first board temperature
        temp = UTL_SYSTEMDIAG::GetTempSensor(slot, 0, 35.0);
        status &= GenericDlog::DLog(10, "Board Temperature 0", temp,
                            minTemp, maxTemp, U_deg_C, NULL, slot, 0);
        
        // Get the second board temperature
        temp = UTL_SYSTEMDIAG::GetTempSensor(slot, 1, 35.0);
        status &= GenericDlog::DLog(20, "Board Temperature 1", temp,
                            minTemp, maxTemp, U_deg_C, NULL, slot, 0);
    }

    return status;
}

/************************************************************************
 * TestTemperature()
 ************************************************************************/
static bool TestTemperature(const utl_IPinML& iPins) 
{
    bool status=true;

    // Check Board temperature
    status &= CheckBoardTemp(iPins);

    return status;
}

//=======================================================================
// Trigger Test:
//=======================================================================
// CPIN: reg = EV1DBG      : SEG0::CPIN (segNum=0, regFmt=0)
// PDIG: reg = EVRDBG      : SEG1::CPIN (segNum=1, regFmt=0)


/*
** TestTrigger()
*/
bool TestTrigger(const utl_IPinML& iPins) 
{
    bool status=true;
    int  slot=0;
    DCV::TriggerReg_t trigReg;

    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, PD1_REGFMT_0);
    utl_IPinML pinGrpBy0(filtGrpBy0.PinMLGroup());

    // Get pin resource
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    Resource rsrcBy0(pinGrpBy0.GetFilteredTesterBusResource());

    //loop on all resources (regFmt=0).
    for(RsrcItemIter rItr(rsrcBy0); !rItr.atEnd(); ++rItr) {
        slot =rItr.getSlotId();

        // push resource into the context.
        HWContext::ResourcePusher pushit(hwc,*rItr );
        reg.setResource(hwc.getResource());

        //------------------------------
        // CPIN -> PDIG 
        //------------------------------
        trigReg.srcName       = "CPIN";
        trigReg.srcSegNum     = 0;        
        trigReg.srcAddr       = PHX_PD1::SEG0::CPIN::EV1DBG;
        trigReg.srcXdatOffset = PHX_PD1::SEG0::CPIN::EV1DBG_XDAT_OFFSET;        
        trigReg.srcFrcWe      = PHX_PD1::SEG0::CPIN::EV1DBG_FRC_WE;
        trigReg.srcFrc        = PHX_PD1::SEG0::CPIN::EV1DBG_FRC;        

        trigReg.desName       = "PDIG";
        trigReg.desSegNum     = 1;        
        trigReg.desAddr       = PHX_PD1::SEG1::CPIN::EVRDBG;
        trigReg.desXdatOffset = PHX_PD1::SEG1::CPIN::EVRDBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

        //------------------------------
        // PDIG -> CPIN
        //------------------------------
        trigReg.srcName       = "PDIG";
        trigReg.srcSegNum     = 1;        
        trigReg.srcAddr       = PHX_PD1::SEG1::CPIN::EVRDBG;
        trigReg.srcXdatOffset = PHX_PD1::SEG1::CPIN::EVRDBG_XDAT_OFFSET; 
        trigReg.srcFrcWe      = PHX_PD1::SEG1::CPIN::EVRDBG_FRC_WE;
        trigReg.srcFrc        = PHX_PD1::SEG1::CPIN::EVRDBG_FRC;

        trigReg.desName       = "CPIN";
        trigReg.desSegNum     = 0;        
        trigReg.desAddr       = PHX_PD1::SEG0::CPIN::EV1DBG;
        trigReg.desXdatOffset = PHX_PD1::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
    }

    return status;
}

void waitForDacBusy(Register &reg)
{
    Core::HwStatus::TagPtr tag = reg.getTag(0);
    tag->append(Core::HwStatus::Event(reg.getStatusItem("DAC_BUSY"), Core::HwStatus::IsClear),  8000);
    reg.waitForTag(tag);
    MicroSecDelay::wait(50); // TBD: Status poller on DAC_BUSY is not working correctly
}

void waitForSwitchBusy(Register &reg)
{
    Core::HwStatus::TagPtr tag = reg.getTag(0);
    tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear),  8000);
    reg.waitForTag(tag);
    MicroSecDelay::wait(50); // TBD: Status poller on SWITCH_BUSY is not working correctly
}

bool TestDacControlPath(const utl_IPinML& iPins)
{
    bool status (true);
    unsigned int const writeCsrDac0 (0x100000);
    unsigned int const writeCsrDac1 (0x110000);
    unsigned int const writeDataPatA(0x00AAAA);
    unsigned int const writeDataPat5(0x005555);
    unsigned int const writeDataPat0(0x000000);
    unsigned int const writeDac2DataPatA(0x02AAAA);
    unsigned int const writeDac2DataPat5(0x015555);
    unsigned int const writeDac2DataPat0(0x000000);

    unsigned int const expReadDataDac0PatA(writeCsrDac0 | writeDataPatA);
    unsigned int const expReadDataDac0Pat5(writeCsrDac0 | writeDataPat5);
    unsigned int const expReadDataDac0Pat0(writeCsrDac0 | writeDataPat0);
    unsigned int const expReadDataDac1PatA(writeCsrDac1 | writeDataPatA);
    unsigned int const expReadDataDac1Pat5(writeCsrDac1 | writeDataPat5);
    unsigned int const expReadDataDac1Pat0(writeCsrDac1 | writeDataPat0);
    unsigned int const expReadDataDac2PatA(writeDac2DataPatA);
    unsigned int const expReadDataDac2Pat5(writeDac2DataPat5);
    unsigned int const expReadDataDac2Pat0(writeDac2DataPat0);

    unsigned int const reserveBit(0x400000); // reserve bit 22

    // Get HW context
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());
    const Core::Resource allPd2Rsrc("PD2");

    // Get resources
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    // Program force level for all channels
    for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
    {
        HWContext::ResourcePusher pushit(hwc,*sItr );
        const Core::Resource segRsrc(hwc.getResource());
        reg.setResource(hwc.getResource());
        int slot = sItr.getSlotId();

        // Test Dac0 with data pattern 0xAAAA
        reg.write(DAC0_LVL, writeDataPatA);
        waitForDacBusy(reg);
        reg.write(DAC_CSR, writeCsrDac0);
        waitForDacBusy(reg);
        unsigned int readData = (reg.read(DAC_READ) & DAC_READ_VAL) & ~reserveBit;
        if (isSim())
            readData = expReadDataDac0PatA;
        status &= DCV::GenericDlog::DLog(-1, "Dac0 data pattern 0xAAAA", readData, 
            expReadDataDac0PatA, expReadDataDac0PatA, U_HEX16, "", slot, 0);

        // Test Dac0 with data pattern 0x5555
        reg.write(DAC0_LVL, writeDataPat5);
        waitForDacBusy(reg);
        reg.write(DAC_CSR, writeCsrDac0);
        waitForDacBusy(reg);
        readData = (reg.read(DAC_READ) & DAC_READ_VAL) & ~reserveBit;
        if (isSim())
            readData = expReadDataDac0Pat5;
        status &= DCV::GenericDlog::DLog(-1, "Dac0 data pattern 0x5555", readData, 
            expReadDataDac0Pat5, expReadDataDac0Pat5, U_HEX16, "", slot, 0);

        // Test Dac0 with data pattern 0x0000
        reg.write(DAC0_LVL, writeDataPat0);
        waitForDacBusy(reg);
        reg.write(DAC_CSR, writeCsrDac0);
        waitForDacBusy(reg);
        readData = (reg.read(DAC_READ) & DAC_READ_VAL) & ~reserveBit;
        if (isSim())
            readData = expReadDataDac0Pat0;
        status &= DCV::GenericDlog::DLog(-1, "Dac0 data pattern 0x0000", readData, 
            expReadDataDac0Pat0, expReadDataDac0Pat0, U_HEX16, "", slot, 0);

        // Test Dac1 with data pattern 0xAAAA
        reg.write(DAC1_LVL, writeDataPatA);
        waitForDacBusy(reg);
        reg.write(DAC_CSR, writeCsrDac1);
        waitForDacBusy(reg);
        readData = (reg.read(DAC_READ) & DAC_READ_VAL) & ~reserveBit;
        if (isSim())
            readData = expReadDataDac1PatA;
        status &= DCV::GenericDlog::DLog(-1, "Dac1 data pattern 0xAAAA", readData, 
            expReadDataDac1PatA, expReadDataDac1PatA, U_HEX16, "", slot, 0);

        // Test Dac1 with data pattern 0x5555
        reg.write(DAC1_LVL, writeDataPat5);
        waitForDacBusy(reg);
        reg.write(DAC_CSR, writeCsrDac1);
        waitForDacBusy(reg);
        readData = (reg.read(DAC_READ) & DAC_READ_VAL) & ~reserveBit;
        if (isSim())
            readData = expReadDataDac1Pat5;
        status &= DCV::GenericDlog::DLog(-1, "Dac1 data pattern 0x5555", readData, 
            expReadDataDac1Pat5, expReadDataDac1Pat5, U_HEX16, "", slot, 0);

        // Test Dac1 with data pattern 0x0000
        reg.write(DAC1_LVL, writeDataPat0);
        waitForDacBusy(reg);
        reg.write(DAC_CSR, writeCsrDac1);
        waitForDacBusy(reg);
        readData = (reg.read(DAC_READ) & DAC_READ_VAL) & ~reserveBit;
        if (isSim())
            readData = expReadDataDac1Pat0;
        status &= DCV::GenericDlog::DLog(-1, "Dac1 data pattern 0x0000", readData, 
            expReadDataDac1Pat0, expReadDataDac1Pat0, U_HEX16, "", slot, 0);

        if (allPd2Rsrc.hasIntersect(segRsrc)) {
            // Test Dac2 with data pattern 0x2AAAA
            reg.write(DAC2_LVL, writeDac2DataPatA);
            waitForDacBusy(reg);
            // need to write DAC2_LVL twice in order to read from DAC2_READ
            reg.write(DAC2_LVL, writeDac2DataPatA);
            waitForDacBusy(reg);
            readData = (reg.read(DAC2_READ) & DAC2_READ_VAL) & ~reserveBit;
            if (isSim())
                readData = expReadDataDac2PatA;
            status &= DCV::GenericDlog::DLog(-1, "Dac2 data pattern 0x2AAAA", readData, 
                expReadDataDac2PatA, expReadDataDac2PatA, U_HEX16, "", slot, 0);

            // Test Dac2 with data pattern 0x15555
            reg.write(DAC2_LVL, writeDac2DataPat5);
            waitForDacBusy(reg);
            // need to write DAC2_LVL twice in order to read from DAC2_READ
            reg.write(DAC2_LVL, writeDac2DataPat5);
            waitForDacBusy(reg);
            readData = (reg.read(DAC2_READ) & DAC2_READ_VAL) & ~reserveBit;
            if (isSim())
                readData = expReadDataDac2Pat5;
            status &= DCV::GenericDlog::DLog(-1, "Dac2 data pattern 0x15555", readData, 
                expReadDataDac2Pat5, expReadDataDac2Pat5, U_HEX16, "", slot, 0);

            // Test Dac2 with data pattern 0x0000
            reg.write(DAC2_LVL, writeDac2DataPat0);
            waitForDacBusy(reg);
            // need to write DAC2_LVL twice in order to read from DAC2_READ
            reg.write(DAC2_LVL, writeDac2DataPat0);
            waitForDacBusy(reg);
            readData = (reg.read(DAC2_READ) & DAC2_READ_VAL) & ~reserveBit;
            if (isSim())
                readData = expReadDataDac2Pat0;
            status &= DCV::GenericDlog::DLog(-1, "Dac2 data pattern 0x00000", readData, 
                expReadDataDac2Pat0, expReadDataDac2Pat0, U_HEX16, "", slot, 0);
        }
    }

    return status;
}

bool TestAdcControlPath(const utl_IPinML& iPins)
{
    bool status (true);

    unsigned int const expReadData(0x700A);

    // Get HW context
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    // Get resources
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    // Program force level for all channels
    for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
    {
        HWContext::ResourcePusher pushit(hwc,*sItr );
        reg.setResource(hwc.getResource());
        int slot = sItr.getSlotId();

        Core::Resource adcPins("PD_ADC");
        adcPins &= *sItr;
        for (Core::RsrcItemIter rItr(adcPins); !rItr.atEnd(); ++rItr) {
            reg.setResource(*rItr);
            int const chan(rItr.getInstrRelativeId());
            reg.write(ADC_CFG,
                (ADC_CFG_INX_WE | ((3 << ADC_CFG_INX_OFFSET) & ADC_CFG_INX) |
	         ADC_CFG_PGIA0_WE | ADC_CFG_PGIA1_WE | ADC_CFG_PGIA2_3_WE | ADC_CFG_PGIA7_4_WE | // 10V range
	         ADC_CFG_REFEN_WE |
	         ADC_CFG_CMS_WE | ADC_CFG_CMS | // warp off
	         ADC_CFG_SDO2_WE));
            reg.waitForTag(reg.getTag(100));
            unsigned int readData = (reg.read(ADC_CFG_RD) & 0x7FFF);
            if (isSim())
                readData = expReadData;
            status &= DCV::GenericDlog::DLog(-1, "ADC data pattern 0x700A", readData, 
                expReadData, expReadData, U_HEX16, "", slot, chan);
        }
    }
    return status;
}

bool TestCalSwitchControlPath(const utl_IPinML& iPins)
{
    bool status(true);
    unsigned int const st1WriteDataPatA =
        CPSW_ST1_NCLAMP_U50_TIE_PT_WE  | (1 << CPSW_ST1_NCLAMP_U50_TIE_PT_OFFSET)  |
        CPSW_ST1_PCLAMP_U50_TIE_PT_WE  | (0 << CPSW_ST1_PCLAMP_U50_TIE_PT_OFFSET)  |
        CPSW_ST1_VCOM_VC_TEST0_WE      | (1 << CPSW_ST1_VCOM_VC_TEST0_OFFSET)      |
        CPSW_ST1_VCOM_VC_TEST1_WE      | (0 << CPSW_ST1_VCOM_VC_TEST1_OFFSET)      |
        CPSW_ST1_VF_OS_3_TIE_PT_WE     | (1 << CPSW_ST1_VF_OS_3_TIE_PT_OFFSET)     |
        CPSW_ST1_VF_OS_2_TIE_PT_WE     | (0 << CPSW_ST1_VF_OS_2_TIE_PT_OFFSET)     |
        CPSW_ST1_VF_OS_1_TIE_PT_WE     | (1 << CPSW_ST1_VF_OS_1_TIE_PT_OFFSET)     |
        CPSW_ST1_VF_OS_0_TIE_PT_WE     | (0 << CPSW_ST1_VF_OS_0_TIE_PT_OFFSET)     |
        CPSW_ST1_VREF25_BD_CAL_HS_WE   | (1 << CPSW_ST1_VREF25_BD_CAL_HS_OFFSET)   |
        CPSW_ST1_PMU1_TIE_PT_WE        | (0 << CPSW_ST1_PMU1_TIE_PT_OFFSET)        |
        CPSW_ST1_NCLAMP_U31_TIE_PT_WE  | (1 << CPSW_ST1_NCLAMP_U31_TIE_PT_OFFSET)  |
        CPSW_ST1_PCLAMP_U31_TIE_PT_WE  | (0 << CPSW_ST1_PCLAMP_U31_TIE_PT_OFFSET)  |
        CPSW_ST1_VF_LK1_BUF_LK1_WE     | (1 << CPSW_ST1_VF_LK1_BUF_LK1_OFFSET)     |
        CPSW_ST1_VF_LK1_TIE_PT_WE      | (0 << CPSW_ST1_VF_LK1_TIE_PT_OFFSET)      |
        CPSW_ST1_VF_LK0_BUF_LK0_WE     | (1 << CPSW_ST1_VF_LK0_BUF_LK0_OFFSET)     |
        CPSW_ST1_VF_LK0_TIE_PT_WE      | (0 << CPSW_ST1_VF_LK0_TIE_PT_OFFSET);

    unsigned int const st0WriteDataPatA =
        CPSW_ST0_VCOM3_INT_WE          | (1 << CPSW_ST0_VCOM3_INT_OFFSET)          |
        CPSW_ST0_VCOM2_INT_WE          | (0 << CPSW_ST0_VCOM2_INT_OFFSET)          |
        CPSW_ST0_VCOM1_INT_WE          | (1 << CPSW_ST0_VCOM1_INT_OFFSET)          |
        CPSW_ST0_VCOM0_INT_WE          | (0 << CPSW_ST0_VCOM0_INT_OFFSET)          |
        CPSW_ST0_VF_OS3_PMU0_WE        | (1 << CPSW_ST0_VF_OS3_PMU0_OFFSET)        |
        CPSW_ST0_VF_OS2_PMU0_WE        | (0 << CPSW_ST0_VF_OS2_PMU0_OFFSET)        |
        CPSW_ST0_VF_OS1_PMU0_WE        | (1 << CPSW_ST0_VF_OS1_PMU0_OFFSET)        |
        CPSW_ST0_VF_OS0_PMU0_WE        | (0 << CPSW_ST0_VF_OS0_PMU0_OFFSET)        | 
        CPSW_ST0_DAC_REFB_BD_CAL_HS_WE | (1 << CPSW_ST0_DAC_REFB_BD_CAL_HS_OFFSET) |
        CPSW_ST0_DAC_REFA_BD_CAL_HS_WE | (0 << CPSW_ST0_DAC_REFA_BD_CAL_HS_OFFSET) |
        CPSW_ST0_VCOM3_BD_CAL_HS_WE    | (1 << CPSW_ST0_VCOM3_BD_CAL_HS_OFFSET)    |
        CPSW_ST0_VCOM2_BD_CAL_HS_WE    | (0 << CPSW_ST0_VCOM2_BD_CAL_HS_OFFSET)    |
        CPSW_ST0_VCOM1_BD_CAL_HS_WE    | (1 << CPSW_ST0_VCOM1_BD_CAL_HS_OFFSET)    |
        CPSW_ST0_VCOM0_BD_CAL_HS_WE    | (0 << CPSW_ST0_VCOM0_BD_CAL_HS_OFFSET)    |
        CPSW_ST0_VFDAC_LK_BD_CAL_HS_WE | (1 << CPSW_ST0_VFDAC_LK_BD_CAL_HS_OFFSET) | 
        CPSW_ST0_VFDAC_OS_BD_CAL_HS_WE | (0 << CPSW_ST0_VFDAC_OS_BD_CAL_HS_OFFSET);

    unsigned int const st1WriteDataPat5 =
        CPSW_ST1_NCLAMP_U50_TIE_PT_WE  | (0 << CPSW_ST1_NCLAMP_U50_TIE_PT_OFFSET)  |
        CPSW_ST1_PCLAMP_U50_TIE_PT_WE  | (1 << CPSW_ST1_PCLAMP_U50_TIE_PT_OFFSET)  |
        CPSW_ST1_VCOM_VC_TEST0_WE      | (0 << CPSW_ST1_VCOM_VC_TEST0_OFFSET)      |
        CPSW_ST1_VCOM_VC_TEST1_WE      | (1 << CPSW_ST1_VCOM_VC_TEST1_OFFSET)      |
        CPSW_ST1_VF_OS_3_TIE_PT_WE     | (0 << CPSW_ST1_VF_OS_3_TIE_PT_OFFSET)     |
        CPSW_ST1_VF_OS_2_TIE_PT_WE     | (1 << CPSW_ST1_VF_OS_2_TIE_PT_OFFSET)     |
        CPSW_ST1_VF_OS_1_TIE_PT_WE     | (0 << CPSW_ST1_VF_OS_1_TIE_PT_OFFSET)     |
        CPSW_ST1_VF_OS_0_TIE_PT_WE     | (1 << CPSW_ST1_VF_OS_0_TIE_PT_OFFSET)     |
        CPSW_ST1_VREF25_BD_CAL_HS_WE   | (0 << CPSW_ST1_VREF25_BD_CAL_HS_OFFSET)   |
        CPSW_ST1_PMU1_TIE_PT_WE        | (1 << CPSW_ST1_PMU1_TIE_PT_OFFSET)        |
        CPSW_ST1_NCLAMP_U31_TIE_PT_WE  | (0 << CPSW_ST1_NCLAMP_U31_TIE_PT_OFFSET)  |
        CPSW_ST1_PCLAMP_U31_TIE_PT_WE  | (1 << CPSW_ST1_PCLAMP_U31_TIE_PT_OFFSET)  |
        CPSW_ST1_VF_LK1_BUF_LK1_WE     | (0 << CPSW_ST1_VF_LK1_BUF_LK1_OFFSET)     |
        CPSW_ST1_VF_LK1_TIE_PT_WE      | (1 << CPSW_ST1_VF_LK1_TIE_PT_OFFSET)      |
        CPSW_ST1_VF_LK0_BUF_LK0_WE     | (0 << CPSW_ST1_VF_LK0_BUF_LK0_OFFSET)     |
        CPSW_ST1_VF_LK0_TIE_PT_WE      | (1 << CPSW_ST1_VF_LK0_TIE_PT_OFFSET);

    unsigned int const st0WriteDataPat5 =
        CPSW_ST0_VCOM3_INT_WE          | (0 << CPSW_ST0_VCOM3_INT_OFFSET)          |
        CPSW_ST0_VCOM2_INT_WE          | (1 << CPSW_ST0_VCOM2_INT_OFFSET)          |
        CPSW_ST0_VCOM1_INT_WE          | (0 << CPSW_ST0_VCOM1_INT_OFFSET)          |
        CPSW_ST0_VCOM0_INT_WE          | (1 << CPSW_ST0_VCOM0_INT_OFFSET)          |
        CPSW_ST0_VF_OS3_PMU0_WE        | (0 << CPSW_ST0_VF_OS3_PMU0_OFFSET)        |
        CPSW_ST0_VF_OS2_PMU0_WE        | (1 << CPSW_ST0_VF_OS2_PMU0_OFFSET)        |
        CPSW_ST0_VF_OS1_PMU0_WE        | (0 << CPSW_ST0_VF_OS1_PMU0_OFFSET)        |
        CPSW_ST0_VF_OS0_PMU0_WE        | (1 << CPSW_ST0_VF_OS0_PMU0_OFFSET)        | 
        CPSW_ST0_DAC_REFB_BD_CAL_HS_WE | (0 << CPSW_ST0_DAC_REFB_BD_CAL_HS_OFFSET) |
        CPSW_ST0_DAC_REFA_BD_CAL_HS_WE | (1 << CPSW_ST0_DAC_REFA_BD_CAL_HS_OFFSET) |
        CPSW_ST0_VCOM3_BD_CAL_HS_WE    | (0 << CPSW_ST0_VCOM3_BD_CAL_HS_OFFSET)    |
        CPSW_ST0_VCOM2_BD_CAL_HS_WE    | (1 << CPSW_ST0_VCOM2_BD_CAL_HS_OFFSET)    |
        CPSW_ST0_VCOM1_BD_CAL_HS_WE    | (0 << CPSW_ST0_VCOM1_BD_CAL_HS_OFFSET)    |
        CPSW_ST0_VCOM0_BD_CAL_HS_WE    | (1 << CPSW_ST0_VCOM0_BD_CAL_HS_OFFSET)    |
        CPSW_ST0_VFDAC_LK_BD_CAL_HS_WE | (0 << CPSW_ST0_VFDAC_LK_BD_CAL_HS_OFFSET) | 
        CPSW_ST0_VFDAC_OS_BD_CAL_HS_WE | (1 << CPSW_ST0_VFDAC_OS_BD_CAL_HS_OFFSET);

    unsigned int const st1WriteDataPat0 =
        CPSW_ST1_NCLAMP_U50_TIE_PT_WE  | (0 << CPSW_ST1_NCLAMP_U50_TIE_PT_OFFSET)  |
        CPSW_ST1_PCLAMP_U50_TIE_PT_WE  | (0 << CPSW_ST1_PCLAMP_U50_TIE_PT_OFFSET)  |
        CPSW_ST1_VCOM_VC_TEST0_WE      | (0 << CPSW_ST1_VCOM_VC_TEST0_OFFSET)      |
        CPSW_ST1_VCOM_VC_TEST1_WE      | (0 << CPSW_ST1_VCOM_VC_TEST1_OFFSET)      |
        CPSW_ST1_VF_OS_3_TIE_PT_WE     | (0 << CPSW_ST1_VF_OS_3_TIE_PT_OFFSET)     |
        CPSW_ST1_VF_OS_2_TIE_PT_WE     | (0 << CPSW_ST1_VF_OS_2_TIE_PT_OFFSET)     |
        CPSW_ST1_VF_OS_1_TIE_PT_WE     | (0 << CPSW_ST1_VF_OS_1_TIE_PT_OFFSET)     |
        CPSW_ST1_VF_OS_0_TIE_PT_WE     | (0 << CPSW_ST1_VF_OS_0_TIE_PT_OFFSET)     |
        CPSW_ST1_VREF25_BD_CAL_HS_WE   | (0 << CPSW_ST1_VREF25_BD_CAL_HS_OFFSET)   |
        CPSW_ST1_PMU1_TIE_PT_WE        | (0 << CPSW_ST1_PMU1_TIE_PT_OFFSET)        |
        CPSW_ST1_NCLAMP_U31_TIE_PT_WE  | (0 << CPSW_ST1_NCLAMP_U31_TIE_PT_OFFSET)  |
        CPSW_ST1_PCLAMP_U31_TIE_PT_WE  | (0 << CPSW_ST1_PCLAMP_U31_TIE_PT_OFFSET)  |
        CPSW_ST1_VF_LK1_BUF_LK1_WE     | (0 << CPSW_ST1_VF_LK1_BUF_LK1_OFFSET)     |
        CPSW_ST1_VF_LK1_TIE_PT_WE      | (0 << CPSW_ST1_VF_LK1_TIE_PT_OFFSET)      |
        CPSW_ST1_VF_LK0_BUF_LK0_WE     | (0 << CPSW_ST1_VF_LK0_BUF_LK0_OFFSET)     |
        CPSW_ST1_VF_LK0_TIE_PT_WE      | (0 << CPSW_ST1_VF_LK0_TIE_PT_OFFSET);

    unsigned int const st0WriteDataPat0 =
        CPSW_ST0_VCOM3_INT_WE          | (0 << CPSW_ST0_VCOM3_INT_OFFSET)          |
        CPSW_ST0_VCOM2_INT_WE          | (0 << CPSW_ST0_VCOM2_INT_OFFSET)          |
        CPSW_ST0_VCOM1_INT_WE          | (0 << CPSW_ST0_VCOM1_INT_OFFSET)          |
        CPSW_ST0_VCOM0_INT_WE          | (0 << CPSW_ST0_VCOM0_INT_OFFSET)          |
        CPSW_ST0_VF_OS3_PMU0_WE        | (0 << CPSW_ST0_VF_OS3_PMU0_OFFSET)        |
        CPSW_ST0_VF_OS2_PMU0_WE        | (0 << CPSW_ST0_VF_OS2_PMU0_OFFSET)        |
        CPSW_ST0_VF_OS1_PMU0_WE        | (0 << CPSW_ST0_VF_OS1_PMU0_OFFSET)        |
        CPSW_ST0_VF_OS0_PMU0_WE        | (0 << CPSW_ST0_VF_OS0_PMU0_OFFSET)        | 
        CPSW_ST0_DAC_REFB_BD_CAL_HS_WE | (0 << CPSW_ST0_DAC_REFB_BD_CAL_HS_OFFSET) |
        CPSW_ST0_DAC_REFA_BD_CAL_HS_WE | (0 << CPSW_ST0_DAC_REFA_BD_CAL_HS_OFFSET) |
        CPSW_ST0_VCOM3_BD_CAL_HS_WE    | (0 << CPSW_ST0_VCOM3_BD_CAL_HS_OFFSET)    |
        CPSW_ST0_VCOM2_BD_CAL_HS_WE    | (0 << CPSW_ST0_VCOM2_BD_CAL_HS_OFFSET)    |
        CPSW_ST0_VCOM1_BD_CAL_HS_WE    | (0 << CPSW_ST0_VCOM1_BD_CAL_HS_OFFSET)    |
        CPSW_ST0_VCOM0_BD_CAL_HS_WE    | (0 << CPSW_ST0_VCOM0_BD_CAL_HS_OFFSET)    |
        CPSW_ST0_VFDAC_LK_BD_CAL_HS_WE | (0 << CPSW_ST0_VFDAC_LK_BD_CAL_HS_OFFSET) | 
        CPSW_ST0_VFDAC_OS_BD_CAL_HS_WE | (0 << CPSW_ST0_VFDAC_OS_BD_CAL_HS_OFFSET);

    unsigned int const expReadDataPatAA(0xAAAAAAAA);
    unsigned int const expReadDataPat55(0x55555555);
    unsigned int const expReadDataPatA5(0xAAAA5555);
    unsigned int const expReadDataPat5A(0x5555AAAA);
    unsigned int const expReadDataPat00(0x00000000);
   
    // Get HW context
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    // Get resources
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    // Program force level for all channels
    for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
    {
        HWContext::ResourcePusher pushit(hwc,*sItr );
        reg.setResource(hwc.getResource());
        int slot = sItr.getSlotId();

        reg.write(CPSW_ST1, st1WriteDataPatA);
        reg.write(CPSW_ST0, st0WriteDataPatA);
        waitForSwitchBusy(reg);
        reg.write(CPSW_CSR, CPSW_CSR_PROG); // write PROG twice to shift the bits accross
        waitForSwitchBusy(reg);
        reg.write(CPSW_CSR, CPSW_CSR_PROG);
        waitForSwitchBusy(reg);
        unsigned int readData = reg.read(CPSW_PREV) & 0xFFFFFFFF;
        if (isSim())
            readData = expReadDataPatAA;
        status &= DCV::GenericDlog::DLog(-1, "Cal Switch Control pattern 0xAAAAAAAA",
            readData, expReadDataPatAA, expReadDataPatAA, U_HEX32, "", slot, 0);

        reg.write(CPSW_ST1, st1WriteDataPat5);
        reg.write(CPSW_ST0, st0WriteDataPat5);
        waitForSwitchBusy(reg);
        reg.write(CPSW_CSR, CPSW_CSR_PROG); // write PROG twice to shift the bits accross
        waitForSwitchBusy(reg);
        reg.write(CPSW_CSR, CPSW_CSR_PROG);
        waitForSwitchBusy(reg);
        readData = reg.read(CPSW_PREV) & 0xFFFFFFFF;
        if (isSim())
            readData = expReadDataPat55;
        status &= DCV::GenericDlog::DLog(-1, "Cal Switch Control pattern 0x55555555",
            readData, expReadDataPat55, expReadDataPat55, U_HEX32, "", slot, 0);

        reg.write(CPSW_ST1, st1WriteDataPatA);
        reg.write(CPSW_ST0, st0WriteDataPat5);
        waitForSwitchBusy(reg);
        reg.write(CPSW_CSR, CPSW_CSR_PROG); // write PROG twice to shift the bits accross
        waitForSwitchBusy(reg);
        reg.write(CPSW_CSR, CPSW_CSR_PROG);
        waitForSwitchBusy(reg);
        readData = reg.read(CPSW_PREV) & 0xFFFFFFFF;
        if (isSim())
            readData = expReadDataPatA5;
        status &= DCV::GenericDlog::DLog(-1, "Cal Switch Control pattern 0xAAAA5555",
            readData, expReadDataPatA5, expReadDataPatA5, U_HEX32, "", slot, 0);

        reg.write(CPSW_ST1, st1WriteDataPat5);
        reg.write(CPSW_ST0, st0WriteDataPatA);
        waitForSwitchBusy(reg);
        reg.write(CPSW_CSR, CPSW_CSR_PROG); // write PROG twice to shift the bits accross
        waitForSwitchBusy(reg);
        reg.write(CPSW_CSR, CPSW_CSR_PROG);
        waitForSwitchBusy(reg);
        readData = reg.read(CPSW_PREV) & 0xFFFFFFFF;
        if (isSim())
            readData = expReadDataPat5A;
        status &= DCV::GenericDlog::DLog(-1, "Cal Switch Control pattern 0x5555AAAA",
            readData, expReadDataPat5A, expReadDataPat5A, U_HEX32, "", slot, 0);

        reg.write(CPSW_ST1, st1WriteDataPat0);
        reg.write(CPSW_ST0, st0WriteDataPat0);
        waitForSwitchBusy(reg);
        reg.write(CPSW_CSR, CPSW_CSR_PROG); // write PROG twice to shift the bits accross
        waitForSwitchBusy(reg);
        reg.write(CPSW_CSR, CPSW_CSR_PROG);
        waitForDacBusy(reg);
        readData = reg.read(CPSW_PREV) & 0xFFFFFFFF;
        if (isSim())
            readData = expReadDataPat00;
        status &= DCV::GenericDlog::DLog(-1, "Cal Switch Control pattern 0x00000000",
            readData, expReadDataPat00, expReadDataPat00, U_HEX32, "", slot, 0);
    } 
        
    return status;
}

bool TestDutSwitchControlPath(const utl_IPinML& iPins)
{
    bool status(true);
    // Filter pins
    PinGroupFilter filtByPin_0_80_160_240(iPins, 80, 0);
    PinGroupFilter filtByPin_1_81_161_241(iPins, 80, 1);
    PinGroupFilter filtByPin_2_82_162_242(iPins, 80, 2);
    PinGroupFilter filtByPin_3_83_163_243(iPins, 80, 3);

    unsigned int const expData_0_80_160_240(2); // pat: 10
    unsigned int const expData_1_81_161_241(1); // pat: 01
    unsigned int const expData_2_82_162_242(0); // pat: 00
    unsigned int const expData_3_83_163_243(3); // pat: 11

    // Get resources
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    utl_IPinML iPin_0_80_160_240(filtByPin_0_80_160_240.PinMLGroup());
    // Get resources
    Core::Resource rsrc_0_80_160_240(iPin_0_80_160_240.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(rsrc_0_80_160_240); !sItr.atEnd(); ++sItr) {
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource()); 
            reg.write(CHSW_STATE,
                CHSW_STATE_OSSW_ST_WE | (1 << CHSW_STATE_OSSW_ST_OFFSET) |
                CHSW_STATE_LKSW_ST_WE | (0 << CHSW_STATE_LKSW_ST_OFFSET));
        }
    }

    utl_IPinML iPin_1_81_161_241(filtByPin_1_81_161_241.PinMLGroup());
    // Get resources
    Core::Resource rsrc_1_81_161_241(iPin_1_81_161_241.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(rsrc_1_81_161_241); !sItr.atEnd(); ++sItr) {
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource()); 
            reg.write(CHSW_STATE,
                CHSW_STATE_OSSW_ST_WE | (0 << CHSW_STATE_OSSW_ST_OFFSET) |
                CHSW_STATE_LKSW_ST_WE | (1 << CHSW_STATE_LKSW_ST_OFFSET));
        }
    }

    utl_IPinML iPin_2_82_162_242(filtByPin_2_82_162_242.PinMLGroup());
    // Get resources
    Core::Resource rsrc_2_82_162_242(iPin_2_82_162_242.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(rsrc_2_82_162_242); !sItr.atEnd(); ++sItr) {
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource()); 
            reg.write(CHSW_STATE,
                CHSW_STATE_OSSW_ST_WE | (0 << CHSW_STATE_OSSW_ST_OFFSET) |
                CHSW_STATE_LKSW_ST_WE | (0 << CHSW_STATE_LKSW_ST_OFFSET));
        }
    }

    utl_IPinML iPin_3_83_163_243(filtByPin_3_83_163_243.PinMLGroup());
    // Get resources
    Core::Resource rsrc_3_83_163_243(iPin_3_83_163_243.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(rsrc_3_83_163_243); !sItr.atEnd(); ++sItr) {
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource()); 
            reg.write(CHSW_STATE,
                CHSW_STATE_OSSW_ST_WE | (1 << CHSW_STATE_OSSW_ST_OFFSET) |
                CHSW_STATE_LKSW_ST_WE | (1 << CHSW_STATE_LKSW_ST_OFFSET));
        }
    }

    // Get resources
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
    {
        HWContext::ResourcePusher pushit(hwc,*sItr );
        reg.setResource(hwc.getResource());
        reg.write(CHSW_CSR, CHSW_CSR_PROG); // write PROG twice to shift the bits accross
        //MicroSecDelay::wait(50); // TBD: need accumulate setting delay in idriver
        waitForSwitchBusy(reg);
        reg.write(CHSW_CSR, CHSW_CSR_PROG);
        waitForSwitchBusy(reg);
    }

    for (Core::SlotRsrcIter sItr(rsrc_0_80_160_240); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
            int const chan(rItr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource()); 
            unsigned int readData = reg.read(CHSW_PREV) & 0x3;
            if (isSim())
                readData = expData_0_80_160_240;
            status &= DCV::GenericDlog::DLog(-1, "DUT Switch Control chans: 0,80,160,240",
                readData, expData_0_80_160_240, expData_0_80_160_240, U_HEX16, "", slot, chan);
        }
    }

    for (Core::SlotRsrcIter sItr(rsrc_1_81_161_241); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
            int const chan(rItr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource()); 
            unsigned int readData = reg.read(CHSW_PREV) & 0x3;
            if (isSim())
                readData = expData_1_81_161_241;
            status &= DCV::GenericDlog::DLog(-1, "DUT Switch Control chans: 1,81,161,241",
                readData, expData_1_81_161_241, expData_1_81_161_241, U_HEX16, "", slot, chan);
        }
    }

    for (Core::SlotRsrcIter sItr(rsrc_2_82_162_242); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
            int const chan(rItr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource()); 
            unsigned int readData = reg.read(CHSW_PREV) & 0x3;
            if (isSim())
                readData = expData_2_82_162_242;
            status &= DCV::GenericDlog::DLog(-1, "DUT Switch Control chans: 2,82,162,242",
                readData, expData_2_82_162_242, expData_2_82_162_242, U_HEX16, "", slot, chan);
        }
    }

    for (Core::SlotRsrcIter sItr(rsrc_3_83_163_243); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
            int const chan(rItr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource()); 
            unsigned int readData = reg.read(CHSW_PREV) & 0x3;
            if (isSim())
                readData = expData_3_83_163_243;
            status &= DCV::GenericDlog::DLog(-1, "DUT Switch Control chans: 3,83,163,243",
                readData, expData_3_83_163_243, expData_3_83_163_243, U_HEX16, "", slot, chan);
        }
    }

    return status;
}

bool PD_ContinuityDacTest::TestContinuityDac(const utl_IPinML& iPins)
{
    bool status(true);
    double spec(0.0);
    double specLo(0.0);
    double specHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    int numTestPoints(2);

    DiagSupportLib::GetTaskLimits("WideDacLimit", spec, specLo, specHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("FvTestPointLo", testPointLo);
    DiagSupportLib::GetCharParameter("FvTestPointHi", testPointHi);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);

    PDDcvUtil *dcvUtil(PDDcvUtil::getInstance());

    utl_IPinMLIter pinItr;

    // use pin filter to get one pin per slot for testing.
    PinGroupFilter filtOnePinPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
    utl_IPinML pinGrpOnePinPerSlot(filtOnePinPerSlot.PinMLGroup());

    SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    utl_IPinML onePinPerSlot;

    double const testPointStep((testPointHi - testPointLo) / (numTestPoints-1));
    std::vector<int> dlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        dlogIncrements.push_back((testPointIdx+1) * 10);
    }

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
   
    // Iterate over slots
    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); slotItr++ )
    {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        pinItr = onePinPerSlot.Begin();
	int slot = (*pinItr).GetBoardSlot();
	int chan = (*pinItr).GetBoardChannel();

        g_pmu->init(slot);
        // Connect the slot to system cal bus. chan=1 and voltage range=10.0V
        g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
        g_pmu->close_relay_cal_bus( slot, 1);

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));

        Cosmos::BitMask useDefaultsSave(calData.useDefaults);

        calData.useDefaults = (1 << PD::PDCalData::PPMU_FV);

        status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::DAC_DISCONNECT);
        status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_CONNECT);
        status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::CONTINUITY_DAC_CONNECT);

        PinML pins = UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid());
        VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);

        for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
            double const testPoint(testPointLo + testPointIdx * testPointStep);
            double limitLo = testPoint + specLo;
            double limitHi = testPoint + specHi;
            char testPointStr[80];
            sprintf(testPointStr, "%4.4f V", testPoint);
            std::stringstream comment;
            comment << DCVAPI::DiagSupportAPI::GetExternalName()
                << " @ " << (testPointStr);

            VI.ForceV(pins, testPoint);
            hwc.usDelay().wait(); // status poller DAC_BUSY
            viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers

            double measValue=0.0;
            g_pmu->measure(slot, 1, &measValue);
            if (isSim())
                measValue = testPoint;

            status &= dlog->DLog(
                /* testID   */ dlogIncrements[testPointIdx],
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ measValue,
                /* expected */ testPoint,
                /* loLim    */ limitLo,
                /* hiLim    */ limitHi,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ comment.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
        }
        VI.ForceV(pins, 0.0);
        status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::DAC_DISCONNECT);
        status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_DISCONNECT);
        g_pmu->init(slot);

        calData.useDefaults = useDefaultsSave;
    }

    return status;
}

bool PD_LeakageDacTest::TestLeakageDac(const utl_IPinML& iPins)
{
    bool status(true);
    double spec(0.0);
    double specLo(0.0);
    double specHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    int numTestPoints(2);

    DiagSupportLib::GetTaskLimits("WideDacLimit", spec, specLo, specHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("FvTestPointLo", testPointLo);
    DiagSupportLib::GetCharParameter("FvTestPointHi", testPointHi);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);

    PDDcvUtil *dcvUtil(PDDcvUtil::getInstance());

    utl_IPinMLIter pinItr;

    // get per slot PinML 
    PinGroupFilter filtOnePinPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT); // use pin filter to get one pin per slot for testing.
    utl_IPinML pinGrpOnePinPerSlot(filtOnePinPerSlot.PinMLGroup());

    SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    utl_IPinML onePinPerSlot;

    double const testPointStep((testPointHi - testPointLo) / (numTestPoints-1));
    std::vector<int> dlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        dlogIncrements.push_back((testPointIdx+1) * 10);
    }

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    // Iterate over slots
    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); slotItr++ )
    {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        pinItr = onePinPerSlot.Begin();
	int slot = (*pinItr).GetBoardSlot();
	int chan = (*pinItr).GetBoardChannel();

        g_pmu->init(slot);
        // Connect the slot to system cal bus. chan=1 and voltage range=10.0V
        g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
        g_pmu->close_relay_cal_bus( slot, 1);

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));

        Cosmos::BitMask useDefaultsSave(calData.useDefaults);

        calData.useDefaults = (1 << PD::PDCalData::PPMU_FV);

        status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::DAC_DISCONNECT);
        status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_CONNECT);
        status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::LEAKAGE_DAC_CONNECT);

        PinML pins = UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid());
        VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);

        for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
            double const testPoint(testPointLo + testPointIdx * testPointStep);
            double limitLo = testPoint + specLo;
            double limitHi = testPoint + specHi;
            char testPointStr[80];
            sprintf(testPointStr, "%4.4f V", testPoint);
            std::stringstream comment;
            comment << DCVAPI::DiagSupportAPI::GetExternalName()
                << " @ " << (testPointStr);

            VI.ForceV(pins, testPoint);
            hwc.usDelay().wait(); // status poller DAC_BUSY
            viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers

            double measValue=0.0;
            g_pmu->measure(slot, 1, &measValue);
            if (isSim())
                measValue = testPoint;

            status &= dlog->DLog(
                /* testID   */ dlogIncrements[testPointIdx],
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ measValue,
                /* expected */ testPoint,
                /* loLim    */ limitLo,
                /* hiLim    */ limitHi,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ comment.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
        }
        VI.ForceV(pins, 0.0);
        status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::DAC_DISCONNECT);
        status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_DISCONNECT);
        g_pmu->init(slot);

        calData.useDefaults = useDefaultsSave;
    }

    return status;
}

bool PD_HighVoltageDacTest::TestHighVoltageDac(const utl_IPinML& iPins)
{
    bool status(true);
    double spec(0.0);
    double specLo(0.0);
    double specHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    int numTestPoints(2);

    DiagSupportLib::GetTaskLimits("WideDacLimit", spec, specLo, specHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("FvTestPointLo", testPointLo);
    DiagSupportLib::GetCharParameter("FvTestPointHi", testPointHi);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);

    PDDcvUtil *dcvUtil(PDDcvUtil::getInstance());

    utl_IPinMLIter pinItr;

    // get per slot PinML 
    PinGroupFilter filtOnePinPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT); // use pin filter to get one pin per slot for testing.
    utl_IPinML pinGrpOnePinPerSlot(filtOnePinPerSlot.PinMLGroup());

    SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    utl_IPinML onePinPerSlot;

    double const testPointStep((testPointHi - testPointLo) / (numTestPoints-1));
    std::vector<int> dlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        dlogIncrements.push_back((testPointIdx+1) * 10);
    }

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    // Iterate over slots
    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); slotItr++ )
    {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        pinItr = onePinPerSlot.Begin();
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();

        g_pmu->init(slot);
        // Connect the slot to system cal bus. chan=1 and voltage range=10.0V
        g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
        g_pmu->close_relay_cal_bus( slot, 1);

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));

        Cosmos::BitMask useDefaultsSave(calData.useDefaults);

        calData.useDefaults = (1 << PD::PDCalData::PPMU_FV);

        status &= dcvUtil->connectHvDactoCalBus(onePinPerSlot, PDDcvUtil::HV_DAC_DISCONNECT);
        status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_CONNECT);
        status &= dcvUtil->connectHvDactoCalBus(onePinPerSlot, PDDcvUtil::CONTINUITY_HV_DAC_CONNECT);

        PinML pins = UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid());
        VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);

        for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
            double const testPoint(testPointLo + testPointIdx * testPointStep);
            double limitLo = testPoint + specLo;
            double limitHi = testPoint + specHi;
            char testPointStr[80];
            sprintf(testPointStr, "%4.4f V", testPoint);
            std::stringstream comment;
            comment << DCVAPI::DiagSupportAPI::GetExternalName()
                << " @ " << (testPointStr);

            VI.ForceV(pins, testPoint, PD_VRANGE_20V);
            hwc.usDelay().wait(); // status poller DAC_BUSY
            viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers

            double measValue=0.0;
            g_pmu->measure(slot, 1, &measValue);
            if (isSim())
                measValue = testPoint;

            status &= dlog->DLog(
                /* testID   */ dlogIncrements[testPointIdx],
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ measValue,
                /* expected */ testPoint,
                /* loLim    */ limitLo,
                /* hiLim    */ limitHi,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ comment.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
        }
        VI.ForceV(pins, 0.0, PD_VRANGE_20V); // force 0V on HV DAC
        VI.ForceV(pins, 0.0, PD_VRANGE_10V); // restore default vforce range
        status &= dcvUtil->connectHvDactoCalBus(onePinPerSlot, PDDcvUtil::HV_DAC_DISCONNECT);
        status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_DISCONNECT);
        g_pmu->init(slot);

        calData.useDefaults = useDefaultsSave;
    }

    return status;
}

bool PD_AdcTimeoutTest::isAdcTimeout(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    bool timeout(false);
    BoolM1D timeoutM1D(VI.Wait(pins));
    utl_IPinMLIter pinItr;
    utl_IRBoolM1DIter timeoutItr(timeoutM1D, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End() && !timeout; pinItr++) {
        if (*timeoutItr)
            timeout = true;
    }
    return timeout;     
}

void PD_AdcTimeoutTest::clearAdcTimeout(const utl_IPinML& iPins)
{
    // Get HW context
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    // Get resources
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
    {
        HWContext::ResourcePusher pushit(hwc,*sItr );
        reg.setResource(hwc.getResource());

        Core::Resource adcPins("PD_ADC");
        adcPins &= *sItr;
        for (Core::RsrcItemIter rItr(adcPins); !rItr.atEnd(); ++rItr) {
            reg.setResource(*rItr);
            reg.write(ADC_DBG, 0x4);
        }
    }
}

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) 
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

bool PD_AdcTimeoutTest::TestAdcTimeout(const utl_IPinML& iPins)
{
    bool status (true);
    double measDelay(10e-6);
    int measSamples(2);
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    clearAdcTimeout(iPins);

    VI.StartMeasure(
        pins,
        VI_MEASURE_V,
        VI_MEASURE_AVERAGE,
        10.0,    // measure range is 10 V
        measSamples,
        measDelay);

    if (isAdcTimeout(iPins)) {
        // Get HW context
        HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
        Register  &reg(hwc.getRegister());

        // Get resources
        const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

        // Program force level for all channels
        for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
        {
            int const slot(sItr.getSlotId());
            HWContext::ResourcePusher pushit(hwc,*sItr );
            reg.setResource(hwc.getResource());

            Core::Resource adcPins("PD_ADC");
            adcPins &= *sItr;
            for (Core::RsrcItemIter rItr(adcPins); !rItr.atEnd(); ++rItr) {
                reg.setResource(*rItr);
                unsigned int adcDbgTimeout = (reg.read(ADC_DBG) & ADC_DBG_ADC_TIMEOUT);
                int const chan(rItr.getInstrRelativeId());
                if (adcDbgTimeout) {
                    status &= DCV::GenericDlog::DLog(
                        10,
                        slot,
                        chan,
                        1,
                        0,
                        0,
                        0,
                        DLOG_SCALE_NONE,
                        DLOG_UNIT_INT,
                        "ADC timeout");
                } else {
                    status &= DCV::GenericDlog::DLog(
                        10,
                        slot,
                        chan,
                        0,
                        0,
                        0,
                        0,
                        DLOG_SCALE_NONE,
                        DLOG_UNIT_INT,
                        "ADC timeout");             
                }
                Breakpoint("After_Timeout");
            }
        }
        clearAdcTimeout(iPins);
    } else {
        // Get resources
        const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
        {
            int const slot(sItr.getSlotId());
            Core::Resource adcPins("PD_ADC");
            adcPins &= *sItr;
            for (Core::RsrcItemIter rItr(adcPins); !rItr.atEnd(); ++rItr) {
                int const chan(rItr.getInstrRelativeId());
                status &= DCV::GenericDlog::DLog(
                    10,
                    slot,
                    chan,
                    0,
                    0,
                    0,
                    0,
                    DLOG_SCALE_NONE,
                    DLOG_UNIT_INT,
                    "ADC timeout");
            }
        }
    }

    return status;
}

void PD_AdcTimeoutTest::TaskCleanup(const utl_IPinML& iPins)
{
    // Reset Instrument
    MicroSecDelay::wait(200);
    BasicTest.FullReset(iPins);
}

bool PD_AdcPathTest::TestAdcPath(const utl_IPinML& iPins)
{
    bool status (true);
    double spec(0.0);
    double specLo(0.0);
    double specHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    double measDelay(10e-6);
    int const numTestPoints(4);
    int measSamples(2);
    bool isHighVoltage(false);

    DiagSupportLib::GetTaskLimits("WideAdcLimit", spec, specLo, specHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("MvTestPointLo", testPointLo);
    DiagSupportLib::GetCharParameter("MvTestPointHi", testPointHi);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("IsHighVoltage", isHighVoltage);

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    PinGroupFilter filtByEvenPins(iPins, 2, 0);
    PinGroupFilter filtByOddPins(iPins, 2, 1);
    PinGroupFilter filtOnePinPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);

    utl_IPinML iEvenPins(filtByEvenPins.PinMLGroup());
    utl_IPinML iOddPins(filtByOddPins.PinMLGroup());

    PinML evenPins = UTL_GetPinMLFromPgid(iEvenPins.GetPgid());
    PinML oddPins = UTL_GetPinMLFromPgid(iOddPins.GetPgid());
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    utl_IPinML onePinPerSlot;
    std::map<int, Cosmos::BitMask> useDefaultsSave;
    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        useDefaultsSave[slot] = calData.useDefaults; // save the previous default value
        calData.useDefaults = 
            (1 << PD::PDCalData::PPMU_FV) |
            (1 << PD::PDCalData::PPMU_MV);
    }

    std::vector<int> dlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        dlogIncrements.push_back((testPointIdx+1) * 10);
    }
    FloatM1D ResultsEvenPins;
    FloatM1D ResultsOddPins;
    FloatM1D utlSimM1DEvenPinsTp1(evenPins.GetNumPins());
    FloatM1D utlSimM1DOddPinsTp1(oddPins.GetNumPins());
    FloatM1D utlSimM1DEvenPinsTp2(evenPins.GetNumPins());
    FloatM1D utlSimM1DOddPinsTp2(oddPins.GetNumPins());

    VI_SOURCE_TYPE ePinSources[]    = {VI_SOURCE_LOAD_CONTINUITY, VI_SOURCE_LOAD_LEAKAGE, VI_SOURCE_LOAD_CONTINUITY, VI_SOURCE_LOAD_LEAKAGE};
    VI_SOURCE_TYPE oPinSources[]    = {VI_SOURCE_LOAD_LEAKAGE, VI_SOURCE_LOAD_CONTINUITY, VI_SOURCE_LOAD_LEAKAGE, VI_SOURCE_LOAD_CONTINUITY};
    double ePinVforceRanges[]       = {PD_VRANGE_10V, PD_VRANGE_20V, PD_VRANGE_20V, PD_VRANGE_10V};
    double oPinVforceRanges[]       = {PD_VRANGE_20V, PD_VRANGE_10V, PD_VRANGE_10V, PD_VRANGE_20V};
    double ePinTestPointsA[]        = {testPointHi, testPointLo, testPointHi, testPointLo};
    double oPinTestPointsA[]        = {testPointLo, testPointHi, testPointLo, testPointHi};
    double ePinTestPointsB[]        = {testPointLo, testPointHi, testPointLo, testPointHi};
    double oPinTestPointsB[]        = {testPointHi, testPointLo, testPointHi, testPointLo};
    std::string ePinLvLogMessages[] = {" Continuity @ ", " Leakage @ ", " Continuity @ ", " Leakage @ "};
    std::string oPinLvLogMessages[] = {" Leakage @ ", " Continuity @ ", " Leakage @ ", " Continuity @ "};
    std::string ePinHvLogMessages[] = {" Continuity @ ", " HvLeakage @ ", " HvContinuity @ ", " Leakage @ "};
    std::string oPinHvLogMessages[] = {" HvLeakage @ ", " Continuity @ ", " Leakage @ ", " HvContinuity @ "};
    int ePinDlogNumsTpA[]           = {10, 20, 50, 60};
    int oPinDlogNumsTpA[]           = {20, 10, 60, 50};
    int ePinDlogNumsTpB[]           = {30, 40, 70, 80};
    int oPinDlogNumsTpB[]           = {40, 30, 80, 70};
        
    int const numLoops(isHighVoltage ? 4 : 2);

    VI.SetMeasureVRange(pins, isHighVoltage ? PD_VRANGE_20V : PD_VRANGE_10V);

	if (!isHighVoltage)	// This section is used to verify the ADC training under cmiService  
	{
		double dac_lsb       = 10.5 / 32768;

		// set DAC to 0xABF0, the value is used during the training
		double force_voltage = dac_lsb * ((~0xABF0 + 1) & 0x0FFFF) * -1.0;
		double llim          = dac_lsb * ((~0xA800 + 1) & 0x0FFFF) * -1.0;
		double ulim          = dac_lsb * ((~0xAFFF + 1) & 0x0FFFF) * -1.0;

    	FloatM1D ResultsPins(pins.GetNumPins(), 0.0);
    	FloatM1D SimPins(pins.GetNumPins(), force_voltage);

        VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);
        VI.ForceV(pins, force_voltage, PD_VRANGE_10V);

        VI.MeasureVAverage(pins, ResultsPins, SimPins); 

        status &= UnisonDlog::DLog(
            /* testID    */ 5,
            /* utl_IPinML*/ iPins,
            /* FloatS1D  */ ResultsPins[SITE_1],
            /* expected  */ force_voltage,
            /* loLim     */ llim,
            /* hiLim     */ ulim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "ForceV DAC=0xABF0, MSB 5 bits of ADC meas should be 0b10101",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);
	}

    // loop 1: even channels on Continuity DAC, odd channels on Leakage DAC
    // loop 2: even channels on Leakage DAC, odd channels on Continuity DAC
    for (int idx = 0; idx < numLoops; ++idx) {

        VI.SetSource(evenPins, ePinSources[idx]);
        VI.SetSource(oddPins,  oPinSources[idx]);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        hwc.usDelay().wait(); // status poller SWITCH_BUSY
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);

        if (isHighVoltage) {
            VI.ForceV(evenPins, ePinTestPointsA[idx], ePinVforceRanges[idx]);
            VI.ForceV(oddPins,  oPinTestPointsA[idx], oPinVforceRanges[idx]);
        } else {
            VI.ForceV(evenPins, ePinTestPointsA[idx], PD_VRANGE_10V);
            VI.ForceV(oddPins,  oPinTestPointsA[idx], PD_VRANGE_10V);
        }

        utlSimM1DEvenPinsTp1 = ePinTestPointsA[idx];
        utlSimM1DOddPinsTp1  = oPinTestPointsA[idx];
        VI.MeasureVAverage(evenPins, ResultsEvenPins, utlSimM1DEvenPinsTp1); 
        VI.MeasureVAverage(oddPins, ResultsOddPins, utlSimM1DOddPinsTp1);

        double testPoint(ePinTestPointsA[idx]);
        double limitLo = testPoint + specLo;
        double limitHi = testPoint + specHi;
        char ePinTpAStr[80];
        sprintf(ePinTpAStr, "%4.4f V", testPoint);
        std::stringstream ePinCommentTpA;
        ePinCommentTpA << DCVAPI::DiagSupportAPI::GetExternalName()
            << (isHighVoltage ? ePinHvLogMessages[idx] : ePinLvLogMessages[idx])
            << (ePinTpAStr);

        status &= UnisonDlog::DLog(
            /* testID    */ ePinDlogNumsTpA[idx],
            /* utl_IPinML*/ iEvenPins,
            /* FloatS1D  */ ResultsEvenPins[SITE_1],
            /* expected  */ testPoint,
            /* loLim     */ limitLo,
            /* hiLim     */ limitHi,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ ePinCommentTpA.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);

        testPoint = oPinTestPointsA[idx];
        limitLo = testPoint + specLo;
        limitHi = testPoint + specHi;
        char oPinTpAStr[80];
        sprintf(oPinTpAStr, "%4.4f V", testPoint);
        std::stringstream oPinCommentTpA;
        oPinCommentTpA << DCVAPI::DiagSupportAPI::GetExternalName()
            << (isHighVoltage ? oPinHvLogMessages[idx] : oPinLvLogMessages[idx])
            << (oPinTpAStr);

        status &= UnisonDlog::DLog(
            /* testID    */ oPinDlogNumsTpA[idx],
            /* utl_IPinML*/ iOddPins,
            /* FloatS1D  */ ResultsOddPins[SITE_1],
            /* expected  */ testPoint,
            /* loLim     */ limitLo,
            /* hiLim     */ limitHi,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ oPinCommentTpA.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);

        if (isHighVoltage) {
            VI.ForceV(evenPins, ePinTestPointsB[idx], ePinVforceRanges[idx]);
            VI.ForceV(oddPins,  oPinTestPointsB[idx], oPinVforceRanges[idx]);
        } else {
            VI.ForceV(evenPins, ePinTestPointsB[idx], PD_VRANGE_10V);
            VI.ForceV(oddPins,  oPinTestPointsB[idx], PD_VRANGE_10V);
        }

        FloatM1D utlSimM1DEvenPinsTp2(evenPins.GetNumPins());
        FloatM1D utlSimM1DOddPinsTp2(oddPins.GetNumPins());

        utlSimM1DEvenPinsTp2 = ePinTestPointsB[idx];
        utlSimM1DOddPinsTp2 = oPinTestPointsB[idx];
        VI.MeasureVAverage(evenPins, ResultsEvenPins, utlSimM1DEvenPinsTp2); 
        VI.MeasureVAverage(oddPins, ResultsOddPins, utlSimM1DOddPinsTp2);

        testPoint = ePinTestPointsB[idx];
        limitLo = testPoint + specLo;
        limitHi = testPoint + specHi;
        char ePinTpBStr[80];
        sprintf(ePinTpBStr, "%4.4f V", testPoint);
        std::stringstream ePinCommentTpB;
        ePinCommentTpB << DCVAPI::DiagSupportAPI::GetExternalName()
            << (isHighVoltage ? ePinHvLogMessages[idx] : ePinLvLogMessages[idx])
            << (ePinTpBStr);

        status &= UnisonDlog::DLog(
            /* testID    */ ePinDlogNumsTpB[idx],
            /* utl_IPinML*/ iEvenPins,
            /* FloatS1D  */ ResultsEvenPins[SITE_1],
            /* expected  */ testPoint,
            /* loLim     */ limitLo,
            /* hiLim     */ limitHi,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ ePinCommentTpB.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);

        testPoint = oPinTestPointsB[idx];
        limitLo = testPoint + specLo;
        limitHi = testPoint + specHi;
        char oPinTpBStr[80];
        sprintf(oPinTpBStr, "%4.4f V", testPoint);
        std::stringstream oPinCommentTpB;
        oPinCommentTpB << DCVAPI::DiagSupportAPI::GetExternalName()
            << (isHighVoltage ? oPinHvLogMessages[idx] : oPinLvLogMessages[idx])
            << (oPinTpBStr);

        status &= UnisonDlog::DLog(
            /* testID    */ oPinDlogNumsTpB[idx],
            /* utl_IPinML*/ iOddPins,
            /* FloatS1D  */ ResultsOddPins[SITE_1],
            /* expected  */ testPoint,
            /* loLim     */ limitLo,
            /* hiLim     */ limitHi,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ oPinCommentTpB.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);

        if (isHighVoltage) {
            VI.ForceV(evenPins, 0.0, ePinVforceRanges[idx]);
            VI.ForceV(oddPins,  0.0, oPinVforceRanges[idx]);
            
        } else {
            VI.ForceV(pins, 0.0, PD_VRANGE_10V);
        }
        VI.Disconnect(pins);
        hwc.usDelay().wait(); // status poller SWITCH_BUSY
    }
    if (isHighVoltage) {
        // restore the default vforce and vmeas range
        VI.ForceV(pins, 0.0, PD_VRANGE_10V);
        VI.SetMeasureVRange(pins, PD_VRANGE_10V);
    }

    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        calData.useDefaults = useDefaultsSave[slot];
    }

    return status;
}

bool PD_HighSampleRateTest::TestHighSampleRate(const utl_IPinML& iPins)
{
    bool status (true);
    double spec(0.0);
    double specLo(0.0);
    double specHi(0.0);
    double loSampleRateForce(5.0);
    double hiSampleRateForce(5.0);
    double measDelay(10e-6);
    int measSamples(2);
    int  testId = 0;

    DiagSupportLib::GetTaskLimits("WideAdcLimit", spec, specLo, specHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("LoSampleRateForce", loSampleRateForce);
    DiagSupportLib::GetCharParameter("HiSampleRateForce", hiSampleRateForce);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    PinGroupFilter filtOnePinPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);

    Core::Resource pdPinMode160Rsrcs("PD_PIN_MODE_160");
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    PinML highSampleRatePins;
    PDDcvUtil::GetHighSampleRatePinML(iPins, pdPinMode160Rsrcs, highSampleRatePins);
    utl_IPinML iHighSampleRatePins = UTL_GetInternalPinML(highSampleRatePins);
#if 0
    std::cout << "PinMode160:" << std::endl;
    for (utl_IPinMLIter pinItr = iHighSampleRatePins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();
        std::cout << "IPinML: slot = " << slot << ", chan = " << chan << std::endl;
    }
#endif

#if 0
    for (PinMLIter pinItr = highSampleRatePins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetSlotNumber()[SITE_1];
        int chan = (*pinItr).GetSlotChannel()[SITE_1];
        std::cout << "PinML: slot = " << slot << ", chan = " << chan << std::endl;
    }
#endif

    SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    utl_IPinML onePinPerSlot;
    std::map<int, Cosmos::BitMask> useDefaultsSave;
    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        useDefaultsSave[slot] = calData.useDefaults; // save the previous default value
        calData.useDefaults = 
            (1 << PD::PDCalData::PPMU_FV) |
            (1 << PD::PDCalData::PPMU_MV);
    }

    testId = 0;
    double expect(loSampleRateForce);
    double limitLo = expect + specLo;
    double limitHi = expect + specHi;
    char message[128];
    sprintf(message, "Low sample rate.");
    FloatM1D results;
    FloatM1D utlSimM1D(pins.GetNumPins());
    utlSimM1D = expect;
    FloatM1D highSampleRateResults;
    FloatM1D highSampleRateSimM1D(highSampleRatePins.GetNumPins());
    highSampleRateSimM1D = expect;

    VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureDelay(pins, measDelay);
    VI.ForceV(pins, loSampleRateForce);
    VI.MeasureVAverage(pins, results, utlSimM1D);

    status &= UnisonDlog::DLog(
        /* testID    */ testId,
        /* utl_IPinML*/ iPins,
        /* FloatS1D  */ results[SITE_1],
        /* expected  */ expect,
        /* loLim     */ limitLo,
        /* hiLim     */ limitHi,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ message,
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);

    VI.SetSource(highSampleRatePins, VI_SOURCE_LOAD_CONTINUITY);
    VI.Connect(highSampleRatePins, VI_TO_DUT, VI_MODE_LOCAL);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.ForceV(highSampleRatePins, hiSampleRateForce);

    for (int loopIdx = 0; loopIdx < 2; ++loopIdx) {
        utl_IPinMLIter pinItr;
        if (loopIdx == 0) {
            VI.SetMeasureDelay(highSampleRatePins, measDelay, 4.2e-6);
            VI.MeasureVAverage(highSampleRatePins, highSampleRateResults, highSampleRateSimM1D);
            pinItr = iHighSampleRatePins.Begin();
        } else {
            VI.SetMeasureDelay(highSampleRatePins, measDelay, 8.2e-6);
            VI.MeasureVAverage(pins, results, utlSimM1D);
            pinItr = iPins.Begin();
        }
        for (int index = 0; !pinItr.End(); ++pinItr, ++index)
        {
            char message[128];
            int chanId = (*pinItr).GetBoardChannel();
            int slotId = (*pinItr).GetBoardSlot();
            Core::Resource pinRsrc((*pinItr).GetTesterBusResourceItem());

            double result;
            if (loopIdx == 0)
                result = highSampleRateResults[SITE_1][index];
            else
                result = results[SITE_1][index];
            if (pdPinMode160Rsrcs.hasIntersect(pinRsrc)) {
                // high sample rate
                expect = hiSampleRateForce;
                testId = 10;
                sprintf(message, "High sample rate.");
            } else {
                // low sample rate
                testId = 0;
                expect = loSampleRateForce;
                sprintf(message, "Low sample rate.");
            }
            limitLo = expect + specLo;
            limitHi = expect + specHi;
            if (isSim())
               result = expect;
            status &= GenericDlog::DLog(
                testId,
                slotId,
                chanId,
                result,
                expect,
                limitLo,
                limitHi,
                DCV::DLOG_SCALE_NONE,
                DCV::DLOG_UNIT_VOLT,
                message);
        }
    }
    // restore back the default state
    VI.ForceV(pins, 0.0);
    VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
    VI.Disconnect(pins);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY

    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        calData.useDefaults = useDefaultsSave[slot];
    }

    return status;
}

bool PD_AdcNoiseTest::TestAdcNoise(const utl_IPinML& iPins)
{
    bool status (true);
    double avgSpec(0.0);
    double avgSpecLo(0.0);
    double avgSpecHi(0.0);
    double diffSpec(0.0);
    double diffSpecLo(0.0);
    double diffSpecHi(0.0);
    double testPoint(0.0);
    double measDelay(10e-6);
    double settlingDelay(0.0);
    int measSamples(1);
    bool isHighVoltage(false);
    bool isDlogAllMeasures(false);

    DiagSupportLib::GetTaskLimits("AvgLimit", avgSpec, avgSpecLo, avgSpecHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("DiffLimit", diffSpec, diffSpecLo, diffSpecHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("TestPoint", testPoint);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("SettlingDelay", settlingDelay);
    DiagSupportLib::GetCharParameter("IsHighVoltage", isHighVoltage);
    DiagSupportLib::GetCharParameter("IsDlogAllMeasures", isDlogAllMeasures);

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    PinGroupFilter filtOnePinPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    utl_IPinML onePinPerSlot;
    std::map<int, Cosmos::BitMask> useDefaultsSave;
    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        useDefaultsSave[slot] = calData.useDefaults; // save the previous default value
        calData.useDefaults = 
            (1 << PD::PDCalData::PPMU_FV) |
            (1 << PD::PDCalData::PPMU_MV);
    }

    double const vmrange(isHighVoltage ? PD_VRANGE_20V : PD_VRANGE_10V);
    double avgLimitLo = testPoint + avgSpecLo;
    double avgLimitHi = testPoint + avgSpecHi;
    char testPointStr[80];
    sprintf(testPointStr, "%4.4f V", testPoint);
    std::stringstream avgComment;
    avgComment << DCVAPI::DiagSupportAPI::GetExternalName()
        << " on Average @ " << (testPointStr);
    std::stringstream diffComment;
    diffComment << DCVAPI::DiagSupportAPI::GetExternalName()
        << " on Diff (Max-Min) @ " << (testPointStr);
    std::stringstream rawDataComment;
    rawDataComment << DCVAPI::DiagSupportAPI::GetExternalName()
        << " on Raw Data @ " << (testPointStr);

    VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
    VI.ForceV(pins, 0.0, PD_VRANGE_10V);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureDelay(pins, measDelay);
    VI.SetMeasureVRange(pins, vmrange);
    VI.SetTimeout(1.0);

    VI.ForceV(pins, testPoint, PD_VRANGE_10V);
    hwc.usDelay().wait(); // status poller DAC_BUSY
    viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers
    MicroSecDelay::wait(settlingDelay * 1e6);

    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.Wait(pins);
    int const numPins(pins.GetNumPins());
    FloatM2D Result2D(pins.GetNumPins(), measSamples, testPoint);
    VI.ReadMeasureSamples(pins, Result2D, static_cast<FloatM>(UTL_VOID));
    
    utl_IPinMLIter pinItr(iPins.Begin());
    for (int pinIdx = 0; !pinItr.End() && pinIdx < numPins; ++pinItr, ++pinIdx) {
        int const slot((*pinItr).GetBoardSlot());
        int const chan((*pinItr).GetBoardChannel());
        double maxVal(0.0);
        double minVal(0.0);
        double sum(0.0);
        for (int sampleIdx = 0; sampleIdx < measSamples; ++sampleIdx) {
            double const meas(Result2D[SITE_1][pinIdx][sampleIdx]);
            sum += meas;
            if (sampleIdx == 0) {
                maxVal = minVal = meas;
            } else {
                if (maxVal < meas)
                    maxVal = meas;
                if (minVal > meas)
                    minVal = meas;
            }
        }
        double const diffMeas(fabs(maxVal - minVal));
        status &= DCV::GenericDlog::DLog(
            0,
            slot,
            chan,
            isSim() ? diffSpec : diffMeas,
            diffSpec,
            diffSpecLo,
            diffSpecHi,
            DCV::DLOG_SCALE_AUTO,
            DCV::DLOG_UNIT_VOLT,
            diffComment.str().c_str());
        double const avgMeas(sum/measSamples);
        status &= DCV::GenericDlog::DLog(
            10,
            slot,
            chan,
            isSim() ? testPoint : avgMeas,
            testPoint,
            avgLimitLo,
            avgLimitHi,
            DCV::DLOG_SCALE_AUTO,
            DCV::DLOG_UNIT_VOLT,
            avgComment.str().c_str());

        if (isDlogAllMeasures) {
            for (int sampleIdx = 0; sampleIdx < measSamples; ++sampleIdx) {
                double const meas(Result2D[SITE_1][pinIdx][sampleIdx]);
                status &= DCV::GenericDlog::DLog(
                    20,
                    slot,
                    chan,
                    isSim() ? testPoint : meas,
                    testPoint,
                    avgLimitLo,
                    avgLimitHi,
                    DCV::DLOG_SCALE_AUTO,
                    DCV::DLOG_UNIT_VOLT,
                    rawDataComment.str().c_str());
            }
        }
    }

    VI.ForceV(pins, 0.0, PD_VRANGE_10V);
    VI.Disconnect(pins);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.SetMeasureVRange(pins, PD_VRANGE_10V);

    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        calData.useDefaults = useDefaultsSave[slot];
    }
    return status;
}

//=======================================================================
// PD_ChipIdTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_ChipIdTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Get resource
    PinGroupFilter filtGrpPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
    utl_IPinML pinGrpPerSlot(filtGrpPerSlot.PinMLGroup());

    SlotIPinMLMap slotPinGrpPerSlotMap(filtGrpPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Get Board ID
    status &= GetBoardId(iPins);

    // Loop through all slots
    for (slotItr  = slotPinGrpPerSlotMap.begin(); 
         slotItr != slotPinGrpPerSlotMap.end(); slotItr++ ) 
    {
      utl_IPinML ThisSlotPinMl =((*slotItr).second);

      // Start the test
      status &= TestChipId(ThisSlotPinMl);    
    }

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// PD_HardwarePresentTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_HardwarePresentTest::Execute(const utl_IPinML& iPins)
{
    bool status(true);
    char dlogMsg[256];

    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Get HW context
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());
    // Get resources
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
    {
        HWContext::ResourcePusher pushit(hwc,*sItr );
        const Core::Resource segRsrc(hwc.getResource());
        reg.setResource(hwc.getResource());
        int slot = sItr.getSlotId();
        if (reg.read(STATUS) & STATUS_PD2X != STATUS_PD2X) {
            status = false;
            snprintf(dlogMsg, sizeof(dlogMsg), "ERROR: PD2x Hardware is not present");
            DCV::GenericDlog::DLogFailMessage(slot,0,0,dlogMsg,"");
        } else {
            snprintf(dlogMsg, sizeof(dlogMsg), "PD2x Hardware is present");
            DCV::GenericDlog::DLogPassMessage(slot,0,0,dlogMsg,"");
        }
    }

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

/***************************************************************************
** PD DDR Memory Test
****************************************************************************/
LTXC::DCVAPI::DiagStatus PD_DdrMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool dlogPassed(true);
    int memInc=0x64000, numOfPrints=5;
    unsigned startAddr=0x0, length=0x3fffffff;

    utl_IPinML pinToTest;
    dcvMemoryInfo ddrMemInfo;

    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get parameters from SMC+
    if (!DiagSupportLib::GetCharParameter("StartAddr", startAddr) ||
        !DiagSupportLib::GetCharParameter("Length", length)       ||
        !DiagSupportLib::GetCharParameter("Inc", memInc)          ||
        !DiagSupportLib::GetCharParameter("NumOfPrints", numOfPrints))
    { 
        // use default values
    }

    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, 0);
    utl_IPinML pinInfoGrpBy0(filtGrpBy0.PinMLGroup());

    ddrMemInfo.memName               = "PD2x DDR";
    ddrMemInfo.regAddress            = DDRDAT_P;
    ddrMemInfo.regData               = DDRDAT;
    ddrMemInfo.testID                = 20000;    
    ddrMemInfo.pinsToTest            = pinInfoGrpBy0;    
    ddrMemInfo.regAddress_Msk        = DDRDAT_P_ADR;  // test both DC and FC sections
    ddrMemInfo.regAddress_Wprtct     = 0;    
    ddrMemInfo.regData_Msk           = DDRDAT_VAL;    
    ddrMemInfo.regData_Wprtct        = 0x0;    
    ddrMemInfo.segNum                = 1;    
    ddrMemInfo.regFmt                = 0;    
    ddrMemInfo.startAddrToTest       = startAddr; 
    ddrMemInfo.addressInc            = memInc; 
    ddrMemInfo.numberOfFailsToDlog   = 10; 
    ddrMemInfo.numberOfPassesToDlog  = numOfPrints;    
    if (isSim()) {
        ddrMemInfo.lengthOfAddressToTest = 1;    
    } else {
        ddrMemInfo.lengthOfAddressToTest = length;
    }
    for (int i=0; i<NUMOFPAT; i++) {
        ddrMemInfo.patternsToTest[i] = true;  
    }

    dcvMemory testXpatMemory(ddrMemInfo);
    testXpatMemory.doMemTest();

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// PD_TemperatureTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_TemperatureTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle("Temperature"); 

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Get resource
    PinGroupFilter filtGrpPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
    utl_IPinML pinGrpPerSlot(filtGrpPerSlot.PinMLGroup());

    SlotIPinMLMap slotPinGrpPerSlotMap(filtGrpPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Loop through all slots
    for (slotItr  = slotPinGrpPerSlotMap.begin(); 
         slotItr != slotPinGrpPerSlotMap.end(); slotItr++ ) 
    {
      utl_IPinML ThisSlotPinMl =((*slotItr).second);

      // Start the test
      status = TestTemperature(ThisSlotPinMl);
    }

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// PD_TriggerTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_TriggerTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the test
    status = TestTrigger(iPins); 

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// PD_BusAccessTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_BusAccessTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the tests
    if (!TestDacControlPath(iPins))
        status = false;
    if (!TestCalSwitchControlPath(iPins))
        status = false;
    if (!TestDutSwitchControlPath(iPins))
        status = false;
    if (!TestAdcControlPath(iPins))
        status = false;

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void PD_BusAccessTest::TaskCleanup(const utl_IPinML& iPins)
{
    // Reset Instrument
    MicroSecDelay::wait(1000);
    BasicTest.FullReset(iPins);
    MicroSecDelay::wait(1000);
    BasicTest.FullReset(iPins);
}

//=======================================================================
// PD_ContinuityDacTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_ContinuityDacTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the tests
    if (!TestContinuityDac(iPins))
        status = false;

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// PD_LeakageDacTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_LeakageDacTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the tests
    if (!TestLeakageDac(iPins))
        status = false;

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// PD_HighVoltageDacTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_HighVoltageDacTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the tests
    if (!TestHighVoltageDac(iPins))
        status = false;

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// PD_ContinuityPathAdcTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_AdcTimeoutTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the tests
    if (!TestAdcTimeout(iPins))
        status = false;

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// PD_AdcPathTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_AdcPathTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the tests
    if (!TestAdcPath(iPins))
        status = false;

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// PD_HighSampleRateTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_HighSampleRateTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the tests
    if (!TestHighSampleRate(iPins))
        status = false;

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// PD_AdcNoiseTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_AdcNoiseTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the tests
    if (!TestAdcNoise(iPins))
        status = false;

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// PD_BasicTestStartup::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_BasicTestStartup::Execute(
                                                const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Reset Instrument
    BasicTest.FullReset(iPins);

    // Get Chip Rev
    status &= GetChipRev(iPins);

    // Print Chip Rev
    DisplayChipRev(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// PD_BasicTestCleanup::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PD_BasicTestCleanup::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(PD_ck_Registry);

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Reset Instrument
    BasicTest.FullReset(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
