
/*************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_BasicTests.cpp
//
// Purpose: Contains MPT Basic Test definition.
//
// History:
//          10/01/2012 Ming Fu.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <cmath>
#include "MPT_CheckerSupport.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "MPT_Check_TestID_Registry.h"    // for MPT_ck_Registry
#include "MPT_BasicTests.h"               // class definition.
#include "common/MPTDiagUtil.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "SYSTEMDiag.h"                                         // for UTL_SYSTEMDIAG
#include "support_lib/port_support/PortRsrcIter.h"
#include "EventBusTest.h"
#include "DcvDlogControl.h"  //

#include <sstream>

template<class T>
static std::string SSTR(T && x)
{
  std::ostringstream strm;
  strm << std::dec << x;
  return strm.str();
}

#define MPT_SEGNUM_0          0
#define MPT_SEGNUM_1          1
#define MPT_REGFMT_0          0
#define MPT_REGFMT_1          1
#define MPT_REGFMT_12         12

#define TOTAL_PES             7
#define ADC_BUSY_TIMEOUT      50

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_MP1::SEG1;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace LTXC {
  namespace Core {
    class Register;
  };
};

namespace {
    ChkUtils chkUtils;

    // return true is on simulator
    bool isSim() {
        static bool isSim = TesterBusIf::isSimMode();
        return isSim;
    }
}

ChkUtils BasicTest;
MPT_PeIntVoltagesTest PeIntVolt;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {
    int verbose=0;        // verbosity level for debugging
    string chipIdStr;     // string for cip ID
    const double VLSB = 91.55413e-6;

    // fpga test id
    enum fpgaTestId {
        CPIN,
        XPAT,
        MPAT,
    };

    // PE diagnostic pattern
    enum peDiagPattern {
        PE_PATTERN_0,
        PE_PATTERN_1,
        PE_PATTERN_2,
        PE_PATTERN_3,
    };

    // Structure to save original register values
    typedef struct {
      int slot;
      int regAddr;
      int regVal;
    } RegInfo_t;
    vector<RegInfo_t> RegInfo;

    // Structure to save slot and chip revisions
    typedef struct {
      int slot;
      int xpatMajor;
      int xpatMinor;
      int xpatRev;
      int mpatMajor;
      int mpatMinor;
      int mpatRev;
      int pe[TOTAL_PES];
    } ChipRev_t;
    vector<ChipRev_t> chipRevVec;

    // PE init for PE interface IO test
    unsigned int peSetupTable[][2] =
    {
        {PAT::PE_CH_EN_PATH_CTL,     0xFFFF0084},
        {PAT::PE_CH_DA_PATH_CTL,     0xFFFF4004},
        {PAT::PE_CH_CMP_PATH_CTL,  0xFFFF0000},
        {PAT::PE_CH_PWR_DN1,         0xFFFF9FC7},
        {PAT::PE_CH_MON_CTL,         0xFFFF7777},
    };
    int peSetupTableSize = sizeof(peSetupTable) / sizeof(peSetupTable[0]);

}

//------------------------------------------------------------------------
// Check for register LVL_STATUS busy bits:
//------------------------------------------------------------------------
#define CHECK_LEVEL_BUSY(x) 																			\
{ 																																\
	if (TornadoDcvUtil::getInstance()->CheckLevelsBusy(x)) { 				\
 		GenericDlog::DLogFailMessage(-1,0,0,"CheckLevelsBusy(): timeout","");\
		return false; 																								\
	} 																															\
}

//*************************************************************************
// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
//*************************************************************************
static bool debugPrint()
{
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("DIAG_DEBUG") != 0);
  return debug_enable;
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
  int  peRev=0x30c;
	int xpatMajor=0, xpatMinor=0, xpatRev=0;
	int mpatMajor=0, mpatMinor=0, mpatRev=0;
  ChipRev_t chipRev;

  // Clear structure
  chipRevVec.clear();

  for (int peNum=0; peNum<TOTAL_PES; peNum++)
  {
    chipRev.pe[peNum] = peRev;
  }

  // Get resources
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  PinGroupFilter filtGrpBy0(iPins, MPT_REGFMT_0);
  utl_IPinML pinGrpBy0(filtGrpBy0.PinMLGroup());
  Core::Resource rsrc(pinGrpBy0.GetFilteredTesterBusResource());

  //loop on all resources (segNum=1).
  for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    int slot    = rItr.getSlotId();
    int channel = rItr.getInstrRelativeId();
    int peNum   = channel / MPT_REGFMT_12;

    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());

    // Get XPAT Revision
    regAddr = CPIN::FPGA_REV;
    readRev = reg.read(regAddr);
    if (isSim()) {
      readRev = xpatRev;
    }
    xpatMajor = (readRev & CPIN::FPGA_REV_MAJOR) >> CPIN::FPGA_REV_MAJOR_OFFSET;
    xpatMinor = (readRev & CPIN::FPGA_REV_MINOR) >> CPIN::FPGA_REV_MINOR_OFFSET;
    xpatRev   = (readRev & CPIN::FPGA_REV_REV)   >> CPIN::FPGA_REV_REV_OFFSET;

    // Get MPAT Revision
    regAddr = PAT::MPAT_FPGA_REV;
    readRev = reg.read(regAddr);
    if (isSim()) {
      readRev = mpatRev;
    }
    mpatMajor = (readRev & PAT::MPAT_FPGA_REV_MAJOR) >> PAT::MPAT_FPGA_REV_MAJOR_OFFSET;
    mpatMinor = (readRev & PAT::MPAT_FPGA_REV_MINOR) >> PAT::MPAT_FPGA_REV_MINOR_OFFSET;
    mpatRev   = (readRev & PAT::MPAT_FPGA_REV_REV)   >> PAT::MPAT_FPGA_REV_REV_OFFSET;

    // Get PE Revision
    regAddr = PAT::PE_CEN_CHIP_ID;
    readRev = reg.read(regAddr);
    if (isSim()) {
      readRev = peRev;
    }
    peRev = readRev & (PAT::PE_CEN_CHIP_ID_CHIP_ID |
                      PAT::PE_CEN_CHIP_ID_DIE_REV);

    // Save revisions to vector
    chipRev.slot = slot;
    chipRev.xpatMajor = xpatMajor;
    chipRev.xpatMinor = xpatMinor;
    chipRev.xpatRev   = xpatRev;
    chipRev.mpatMajor = mpatMajor;
    chipRev.mpatMinor = mpatMinor;
    chipRev.mpatRev   = mpatRev;
    chipRev.pe[peNum] = peRev;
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
  PinGroupFilter filtGrpBy0(iPins, MPT_REGFMT_0);
  utl_IPinML pinGrpBy0(filtGrpBy0.PinMLGroup());
  Core::Resource rsrc(pinGrpBy0.GetFilteredTesterBusResource());

  printf("\n");

  // Loop on all resources (segNum=1).
  for (SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
  {
    int slot = slotItr.getSlotId();

    for (it=chipRevVec.begin(); it<chipRevVec.end(); it++)
    {
      if (it->slot == slot) {
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: XPAT: %d.%d.%d, MPAT: "
                "%d.%d.%d, PE: Rev=%d", it->slot,
								it->xpatMajor, it->xpatMinor, it->xpatRev,
								it->mpatMajor, it->mpatMinor, it->mpatRev,
                it->pe[0]);
        DCV::GenericDlog::DLogTestMessage(1, strMsg);
      }
    }
  }
  printf("\n");
}

/************************************************************************
 * Get XPAT/MPAT Revisions
 ************************************************************************/
static bool GetFpgaRev(const utl_IPinML& iPins)
{
    bool status=true;
    int  readRev  = 0x0, regAddr=0x0;
    int  xpatLoRev = 0x1, xpatHiRev = 0xfe;
    int  mpatLoRev = 0x1, mpatHiRev = 0xfe;
    int  xpatRev  = 0x0;
    int  mpatRev  = 0x0;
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

        // Get XPAT Revision
        regAddr = CPIN::FPGA_REV;
        readRev = reg.read(regAddr);

        if (isSim()) {
          readRev = xpatLoRev;
        }

        if (readRev == 0xdeadbad1) {
          status = false;
          snprintf(dlogMsg, sizeof(dlogMsg), "ERROR: XPAT Rev=0xdeadbad1");
          DCV::GenericDlog::DLogFailMessage(slot,0,0,dlogMsg,"");
        } else {
          xpatRev = readRev & CPIN::FPGA_REV_REV;
        }

        // Get MPAT Revision
        regAddr = PAT::MPAT_FPGA_REV;
        readRev = reg.read(regAddr);

        if (isSim()) {
          readRev = mpatLoRev;
        }

        if (readRev == 0xdeadbad1) {
          status = false;
          snprintf(dlogMsg, sizeof(dlogMsg), "ERROR: MPAT Rev=0xdeadbad1");
          DCV::GenericDlog::DLogFailMessage(slot,0,0,dlogMsg,"");
        } else {
          mpatRev = readRev & PAT::MPAT_FPGA_REV_REV;
        }

        // dlog
        status &= DCV::GenericDlog::DLog(-1, "XPAT Rev", xpatRev,
                        xpatLoRev, xpatHiRev, U_HEX16, "", slot, 0);

        status &= DCV::GenericDlog::DLog(-1, "MPAT Rev", mpatRev,
                        mpatLoRev, mpatHiRev, U_HEX16, "", slot, 0);
    }

    return status;
}

/************************************************************************
 * Get PE Revision
 ************************************************************************/
static bool GetPeRev(const utl_IPinML& iPins)
{
    bool status=true;
    char dlogMsg[128];
    int  regAddr=0x0, readRev=0x0;
    int  lowerRev = 0x30c;
    int  upperRev = 0xfffe;

    // Get resources
    PinGroupFilter filtGrpBy12(iPins, MPT_REGFMT_12);
    utl_IPinML pinGrpBy12(filtGrpBy12.PinMLGroup());

    Core::Resource rsrc(pinGrpBy12.GetFilteredTesterBusResource());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    //loop on all resources (regFmt=12, segNum=1).
    for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
        int slot =rItr.getSlotId();
        int channel = rItr.getInstrRelativeId();
        int peNum = channel / MPT_REGFMT_12;

        // regFmt != 0: Push resource into the context for access.
        HWContext::ResourcePusher pushit(hwc,*rItr );
        reg.setResource(hwc.getResource());

        regAddr = PAT::PE_CEN_CHIP_ID;
        readRev = reg.read(regAddr);

        if (isSim()) {
          readRev = lowerRev;
        }

        if (readRev == 0xdeadbad1) {
          status = false;
          snprintf(dlogMsg, sizeof(dlogMsg), "ERROR: PE%d Rev=0xdeadbad1",
                  peNum);
          DCV::GenericDlog::DLogFailMessage(slot,0,0,dlogMsg,"");
        } else {
          readRev &= (PAT::PE_CEN_CHIP_ID_CHIP_ID |
                      PAT::PE_CEN_CHIP_ID_DIE_REV);
          snprintf(dlogMsg, sizeof(dlogMsg), "PE %d Rev", peNum);
          status &= DCV::GenericDlog::DLog(-1, dlogMsg, readRev,
                        lowerRev, upperRev, U_HEX16, "", slot, channel);
        }
    }

    return status;
}


/************************************************************************
 * TestChipId()
 ************************************************************************/
static bool TestChipId(const utl_IPinML& iPins)
{
    bool status=true;

    // Get XPAT/MPAT revisions
    status &= GetFpgaRev(iPins);
    if (!status) {
        return status;
    }

    // Get PE revision
    status &= GetPeRev(iPins);

    return status;
}


//=======================================================================
// Temperature Test
//=======================================================================

/*
** structure to save PE data per slot
*/
struct PeInfo
{
    int    slot;
    double measTempArr[TOTAL_PES];
    bool   isMeasured[TOTAL_PES];
    int    numOfPEs;

    // Initialize PE
    PeInfo(void) {
        numOfPEs = 0;
        for (int i=0; i<TOTAL_PES; i++)
            isMeasured[i] = false;
    }
};
vector<PeInfo> peTempVec;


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
        status &= GenericDlog::DLog(-1, "Board outlet temperature (sensor 0)", temp,
                            minTemp, maxTemp, U_deg_C, NULL, slot, 0);

        // Get the second board temperature
        temp = UTL_SYSTEMDIAG::GetTempSensor(slot, 1, 35.0);
        status &= GenericDlog::DLog(-1, "Board inlet temperature (sensor 1)", temp,
                            minTemp, maxTemp, U_deg_C, NULL, slot, 0);
    }

    return status;
}

/************************************************************************
 * Check FPGA Temperature
 ************************************************************************/
static bool CheckFpgaTemp(const utl_IPinML& iPins, int fpgaTestId)
{
    int  csrAddr, adrAddr, datAddr, rdData;
    int  adcStart, adcBusy, adcData;
    int  adcBusyTimeout = 100;
    bool status=true;
    char dlogMsg[125], strMsg[125];
    string fpgaName;
    double  minTemp = 25.0;
    double  maxTemp = 85.0;
    double  temp=0;

    // XPAT:
    if (fpgaTestId == XPAT) {
        fpgaName = "XPAT";
        csrAddr  = PAT::XPAT_XADC_MEAS_CSR;
        adrAddr  = PAT::XPAT_XADC_DRP_ADR;
        datAddr  = PAT::XPAT_XADC_DRP_DAT;
        adcStart = PAT::XPAT_XADC_MEAS_CSR_START;
        adcBusy  = PAT::XPAT_XADC_MEAS_CSR_BUSY;
        adcData  = PAT::XPAT_XADC_DRP_DAT_DAT;
    }
    // MPAT:
    else {
        fpgaName = "MPAT";
        csrAddr  = PAT::MPAT_XADC_MEAS_CSR;
        adrAddr  = PAT::MPAT_XADC_DRP_ADR;
        datAddr  = PAT::MPAT_XADC_DRP_DAT;
        adcStart = PAT::MPAT_XADC_MEAS_CSR_START;
        adcBusy  = PAT::MPAT_XADC_MEAS_CSR_BUSY;
        adcData  = PAT::MPAT_XADC_DRP_DAT_DAT;
    }

    // Get resources
    Resource gRsrc(iPins.GetFilteredTesterBusResource());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    //loop on all resources: regFmt=0, bus register, set the right segment
    for (SegmentRsrcIter rItr(gRsrc); !rItr.atEnd(); ++rItr) {

        int segNum=1;
        int slot = rItr.getSlotId();
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);

        ////////////////////////////////////////////////////
        // Configure ADC to measure On-chip temperature
        ////////////////////////////////////////////////////
        // Set Config Register #0 address
        int configRegAddr = 0x40;
        reg.write(adrAddr, configRegAddr);
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, adrAddr, configRegAddr);
        DIAG_DEBUG("Set config reg #0 addr", strMsg);

        // Set ADC channel to 0
        int adcChannel = 0x001f0000;
        reg.write(datAddr, adcChannel);
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, datAddr, adcChannel);
        DIAG_DEBUG("Set ADC channel to 0", strMsg);

        // Read back to verify
        if (verbose) {
            rdData = reg.read(datAddr);
            snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                    "rdData=0x%08X", slot, datAddr, rdData);
            DIAG_DEBUG("Read config reg #0 data", strMsg);
        }

        ///////////////////////////////////////////////////
        // Start the ADC measurement
        ///////////////////////////////////////////////////
        // Enable ADC measurement
        reg.write(csrAddr, adcStart);
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, csrAddr, adcStart);
        DIAG_DEBUG("Enable ADC measurement", strMsg);

        // Wait for completion
        int timeout = adcBusyTimeout;
        while (timeout-- && adcBusy) {
            rdData = reg.read(csrAddr);
            adcBusy = rdData & adcBusy;
            snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                    "rdData=0x%08X, loopCnt=%d", slot, csrAddr, rdData,
                    adcBusyTimeout-timeout);
            DIAG_DEBUG("Check ADC busy bit", dlogMsg);

            // delay 1 msec
            TIME.Wait(1e-3);
        }
        if (timeout <= 0) { // do dlog if timeout
            DCV::GenericDlog::DLog(-1 , NULL, 2, 0, 0, U_HEX32,
                                    "ADC Busy bit has timed out", slot,0);
            return false;
        }

        // Set ADC address for temperature sensor
        int tempAddr = 0x0;
        reg.write(adrAddr, tempAddr);
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, adrAddr, tempAddr);
        DIAG_DEBUG("Set ADC addr for temperature", strMsg);

        // Read ADC temperature data
        rdData = reg.read(datAddr);
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "rdData=0x%08X", slot, datAddr, rdData);
        DIAG_DEBUG("Read ADC temperature data", strMsg);

        // Calculate the temperature (12-bit MSB)
        temp = (((rdData & adcData) >> 4) * 503.975)/4096 - 273.15;
        if (isSim()) {
            temp = (maxTemp - minTemp) / 2 + minTemp;
        }

        // dlog
        snprintf(dlogMsg, sizeof(dlogMsg), "%s Temperature",
                fpgaName.c_str());
        status &= GenericDlog::DLog(-1, dlogMsg, temp, minTemp, maxTemp,
                                    U_deg_C, NULL, slot, 0);
    }

    return status;
}

/************************************************************************
 * Get PE Temperature
 ************************************************************************/
static bool GetPeTemp(const utl_IPinML& iPins)
{
    bool status = true;
    char dlogMsg[128];
    int  regAddr, rdData, wrData;
    int  adcMeasSamples = 50;
    double  minTemp = 25.0;
    double  maxTemp = 125.0;
    double  readTemp= 0x0;

    PeInfo peInf; // structure to save the PE data per slot

    // Clear structure
    peTempVec.clear();

    // Get HW context
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    // Get resources
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    for (SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
	for (LTXC::PortRsrcIter pItr(*segItr); !pItr.atEnd(); ++pItr)
	{
	    int slot = pItr.getSlotId();

	    Core::ResourceItem const &rsrcItem(Core::Resource(pItr.getRsrcId()).getFirstResourceItem());
	    reg.setResource(rsrcItem);

        // Program delay of ADC measure settling time
        regAddr = PAT::ADC_MEAS_STIME;
        wrData  = 0x0DAC; // 35us delay
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Program ADC measure delay", dlogMsg);

        // Enable thermal monitor (PE_CH_PWR_DN1: bit[15])
        regAddr = PAT::PE_CH_PWR_DN1;
        wrData  = PAT::PE_CH_PWR_DN1_TJ_ON_WE | PAT::PE_CH_PWR_DN1_TJ_ON;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Enable thermal monitor", dlogMsg);

        // Enable Central-Bias-On
        regAddr = PAT::PE_CEN_PWR_CTL;
        wrData  = PAT::PE_CEN_PWR_CTL_CEN_BIAS_ON_WE |
                  PAT::PE_CEN_PWR_CTL_CEN_BIAS_ON;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Set Central-Bias-On", dlogMsg);

        // Enable Central Thermal Monitor power
        regAddr = PAT::PE_CEN_PWR_DN1;
        wrData  = PAT::PE_CEN_PWR_DN1_CEN_TJ_ON_WE |
                  PAT::PE_CEN_PWR_DN1_CEN_TJ_ON;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Set Central-Tj-On", dlogMsg);

        // Set to Chip ground and An-Diag (PE_CH_MON_CTL bits[6:4][2:0])
        regAddr = PAT::PE_CH_MON_CTL;
        wrData  = PAT::PE_CH_MON_CTL_SEL_AUX_MON_N_WE |
                  PAT::PE_CH_MON_CTL_SEL_AUX_MON_N    |
                  PAT::PE_CH_MON_CTL_SEL_AUX_MON_P_WE |
                  PAT::PE_CH_MON_CTL_SEL_AUX_MON_P;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Set Ref-GND and An-Diag", dlogMsg);

        // Set to Central-Diag (PE_CH_DIAG bits[4:0])
        regAddr = PAT::PE_CH_DIAG;
        wrData  = PAT::PE_CH_DIAG_SEL_AD_WE | PAT::PE_CH_DIAG_SEL_AD;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Set Central-Diag", dlogMsg);

        // Connect PE Monitor output to instrument amplifier
        regAddr = PAT::CAL_SWITCH_CTL;
#ifdef FPGA_CCAL_ISSUE_IS_FIXED
        wrData  = PAT::CAL_SWITCH_CTL_CCAL_WE | PAT::CAL_SWITCH_CTL_CCAL;
#else
        wrData  = PAT::CAL_SWITCH_CTL_CCAL_WE;
#endif
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("ConnectPE monitor to amplifier", dlogMsg);

        // Set Sel-Aux-Mon=0, Central-Tj is routed via Chan#0 Central Diag
        regAddr = PAT::PE_CEN_MON_CTL;
        wrData  = PAT::PE_CEN_MON_CTL_AUX_MON_OE_WE |
                  PAT::PE_CEN_MON_CTL_AUX_MON_OE    |
                  PAT::PE_CEN_MON_CTL_AUX_MON_ON_WE |
                  PAT::PE_CEN_MON_CTL_AUX_MON_ON    |
                  PAT::PE_CEN_MON_CTL_SEL_AUX_MON_WE &
                 ~PAT::PE_CEN_MON_CTL_SEL_AUX_MON;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Set Sel-Aux-Mon", dlogMsg);

        // Set the sample count & start ADC measurement
        regAddr = PAT::PMU_ADC_CSR;
        wrData  = PAT::PMU_ADC_CSR_SMPL_WE | adcMeasSamples |
                  PAT::PMU_ADC_CSR_GO;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Set sample cnt & start ADC", dlogMsg);

        // Wait 10ms
        TIME.Wait(10e-3);

        // Poll on the ADC busy bit to be cleared in LVL_STATUS register
#ifdef USE_SYSTEM_POLL_ROUTINE
        CHECK_LEVEL_BUSY(rsrcBy12);
#else
        int adcBusy = 1;
        int timeout = ADC_BUSY_TIMEOUT;
        while (timeout-- && adcBusy) {
            regAddr = PAT::LVL_STATUS;
            rdData = reg.read(regAddr);
            adcBusy = rdData & PAT::LVL_STATUS_ADC_BUSY;
            snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                    "rdData=0x%08X, loopCnt=%d", slot, regAddr, adcBusy,
                    ADC_BUSY_TIMEOUT-timeout);
            DIAG_DEBUG("Read ADC busy bit", dlogMsg);

            // delay 100 usec
            TIME.Wait(100e-6);
        }
        if (timeout <= 1) { // do dlog if timeout
          snprintf(dlogMsg, sizeof(dlogMsg), "ADC Busy bit has timed out");
          DCV::GenericDlog::DLogFailMessage(slot,0,0,dlogMsg,"");
          return false;
        }
#endif
	}  //port iterator
    }  //segment iterator

    for (SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
	for (LTXC::PortRsrcIter pItr(*segItr); !pItr.atEnd(); ++pItr)
	{
	    int slot = pItr.getSlotId();
	    int channel = pItr.getInstrRelativeId() * 12;
	    int peNum = channel / MPT_REGFMT_12;

	    Core::ResourceItem const &rsrcItem(Core::Resource(pItr.getRsrcId()).getFirstResourceItem());

        //==================================
        // Setup ADC measurement
        //==================================
        // regFmt != 0: Push resource into the context for access.
	    //        HWContext::ResourcePusher pushit(hwc, rsrcItem);
	    reg.setResource(rsrcItem);  //hwc.getResource());

	    //	std::cout<<"port "<<pItr.getInstrRelativeId()<< ", 1st rsrc in port "<<rsrcItem<<", all rsrcs in port= "<<pItr.getRsrcId()<<std::endl;

        //==================================
        // Read ADC measurement
        //==================================

        // Write the start reading address:
        // Since ADC_MEAS_P is on Segment 1, and all segment 1 registers
        // are resurce registers, so we just use "setResource()" and don't
        // need to use "setRegisterBus()"

#ifdef USE_SECOND_HALF_MEASUREMENT
        // Read data from the second half of measurements
        wrData = adcMeasSamples/2;
#else
        wrData = 0;
#endif
        regAddr = PAT::ADC_MEAS_P;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Write the start address", dlogMsg);

        // Read ADC_MEAS value
        int totalData   = 0x0;
        regAddr = PAT::ADC_MEAS;
        for (int i=0; i<adcMeasSamples/2; i++) {
          rdData = ((reg.read(regAddr) & PAT::ADC_MEAS_DAT)) >>
                   PAT::ADC_MEAS_DAT_OFFSET;
          snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                  "rdData=0x%08X", slot, regAddr, rdData);
          DIAG_DEBUG("ADC measured value", dlogMsg);

          totalData += rdData;
        }

        // Do the calculation (avarage)
        //double TjVal = (2*totalData/adcMeasSamples) * VLSB;
        double avarageVal = 2*totalData/adcMeasSamples;
        double FS    = 6.0;
        double Vmid  = 1.5;
        double Vmin  = Vmid - (FS/2);
        double TjVal = avarageVal*FS/65535 + Vmin;
        readTemp = 24 - (TjVal - 2.08) * 1000/5.6;
        if (isSim()) {
          readTemp = (maxTemp - minTemp) / 2 + minTemp;
        }

        // dlog
        snprintf(dlogMsg, sizeof(dlogMsg), "PE %d Temperature", peNum);
        status &= DCV::GenericDlog::DLog(-1, dlogMsg, readTemp, minTemp,
                                maxTemp, U_deg_C, NULL, slot, channel);

        // Save temperature
        peInf.slot               = slot;
        peInf.measTempArr[peNum] = readTemp;   // per PE
        peInf.isMeasured[peNum]  = true;       // this PE is measured
        peInf.numOfPEs           = peNum+1;

        // Clear PMU_ADC
        regAddr = PAT::PMU_ADC;
        wrData  = PAT::PMU_ADC_TRIGGERED;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wr=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Clear PMU_ADC", dlogMsg);

	}  //port iterator

                peTempVec.push_back(peInf);
    }  //segment iterator

    return status;
}

/************************************************************************
 * Check PE Temperature
 ************************************************************************/
static bool CheckPeTemp(const utl_IPinML& iPins)
{
    bool status=true;
    char dlogMsg[128];
    double lowTemp=0.0, highTemp=0.0, worseDelta=0.0;
    double delta1, delta2, delta3;
    PeInfo peInf; // structure to save the PE data per slot

    // TODO
    double maxTempPE_All = 40;
    double maxTempPE_SameHeatsink = 25;

    // Get PE temperature
    status &= GetPeTemp(iPins);
    if (!status) {
        return status;
    }

    //---------------------------------------------------------
    // PE 0-1: using the same heatsink 1
    // PE 2-3: using the same heatsink 2
    // PE 4-6: using the same heatsink 3
    //---------------------------------------------------------

    //---------------------------------------------------------
    // Delta between the same heatsink
    //---------------------------------------------------------
    vector<PeInfo>::iterator it;

    // loop on all the slots in the vector and get the temperature
    for (it=peTempVec.begin(); it<peTempVec.end(); it++) {

        // Temperature delta between PE0 and PE1 (shared heatsink 1)
        if ((it->isMeasured[0]) && (it->isMeasured[1])) {
            delta1 = fabs(it->measTempArr[0] - it->measTempArr[1]);
            status &= GenericDlog::DLog(-1, "PE 0-1 delta (heatsink 1)",
            delta1, TR_NO_FLOAT, maxTempPE_SameHeatsink,
            U_deg_C, NULL, it->slot, 0);
        }

        // Temperature delta between PE2 and PE3 (shared heatsink 2)
        if ((it->isMeasured[2]) && (it->isMeasured[3])) {
            delta2 = fabs(it->measTempArr[2] - it->measTempArr[3]);
            status &= GenericDlog::DLog(-1, "PE 2-3 delta (heatsink 2)",
            delta2, TR_NO_FLOAT, maxTempPE_SameHeatsink,
            U_deg_C, NULL, it->slot, 0);
        }

        // Temperature delta between PE4, 5 and 6 (shared heatsink 3)
        bool firstTime=true; //use this to initialize the low and high temp
        int  peCnt=0;        //use this to count PEs sharing the heatsink 3
        for (int i=4; i<=6; i++) {
            if (it->isMeasured[i]) {
                peCnt++;
                if (firstTime) {
                    lowTemp  = it->measTempArr[i];
                    highTemp = it->measTempArr[i];
                    firstTime = false;
                }
                else {
                    // set the lowest temp
                    if (lowTemp > it->measTempArr[i]) {
                        lowTemp = it->measTempArr[i];
                    }
                    // set the highest temp
                    if (highTemp < it->measTempArr[i]) {
                        highTemp = it->measTempArr[i];
                    }
                }
            }
        }

        // Check only if heatsink 3 has two or three PEs
        if (peCnt >= 2) {
            delta3 = highTemp - lowTemp;
            status &= GenericDlog::DLog(-1, "PE 4-6 delta (heatsink 3)",
            delta3, TR_NO_FLOAT, maxTempPE_SameHeatsink,
            U_deg_C, NULL, it->slot, 0);
        }
    }

    //---------------------------------------------------------
    // The worse delta between different heatsinks
    //---------------------------------------------------------
    // loop on all the slots in the vector and get the temperature
    for (it=peTempVec.begin(); it<peTempVec.end(); it++) {
        //use this to initialize the low and high temp
        bool firstTime=true;

        for ( int i=0; i<it->numOfPEs; i++) {
            if (it->isMeasured[i]) {
                // Initialize lowTemp and highTemp with the first measured
                if (firstTime) {
                    lowTemp  = it->measTempArr[i];
                    highTemp = it->measTempArr[i];
                    firstTime = false;
                }
                else {
                    // set the lowest temp
                    if (lowTemp > it->measTempArr[i]) {
                        lowTemp = it->measTempArr[i];
                    }
                    // set the highest temp
                    if (highTemp < it->measTempArr[i]) {
                        highTemp = it->measTempArr[i];
                    }
                }
            }
        }

        if (it->numOfPEs > 2) { //if more than two heatsinks
            worseDelta = highTemp - lowTemp;
            snprintf(dlogMsg, sizeof(dlogMsg), "PE 0-%d worse delta",
                    it->numOfPEs-1);
            status &= GenericDlog::DLog(-1, dlogMsg, worseDelta,
                TR_NO_FLOAT, maxTempPE_All, U_deg_C, NULL, it->slot, 0);
        }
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

    // Check XPAT temperature
    status &= CheckFpgaTemp(iPins, XPAT);

    // Check MPAT temperature
    status &= CheckFpgaTemp(iPins, MPAT);

    // Check PE temperature
    status &= CheckPeTemp(iPins);

    return status;
}


//=======================================================================
// Clock Register Test
//=======================================================================
unsigned int const RATE_CLKDIV_RESET(0x80000000);
unsigned int const RATE_CLKDIV_ENABLED(0x4800000e);
unsigned int const RATE_CLKDIV_CLOCKSETUP(0x00030205);

/*
** Reset all DDS registers to their default values
*/
static bool ResetDDS(int slot, Register & reg)
{
    char strMsg[256];
    int  regAddr = PAT::RATE_CLKDIV;

    // Reset DDS
    reg.write(PAT::XPAT_RST, PAT::XPAT_RST_DDS_RST);
    snprintf(strMsg, sizeof(strMsg), "Slot %02d: reg=0x%04x, wrData=0x%08x",
              slot, PAT::XPAT_RST, PAT::XPAT_RST_DDS_RST);
    DIAG_DEBUG("Reset DDS", strMsg);
    TIME.Wait(100e-6);  // Wait 100us

    // Since this is the first access to this device, a reset is supposed
    // to be issued
    reg.write(regAddr, RATE_CLKDIV_RESET);
    snprintf(strMsg, sizeof(strMsg), "Slot %02d: reg=0x%04x, wrData=0x%08x",
              slot, regAddr, RATE_CLKDIV_RESET);
    DIAG_DEBUG("Set LMK device", strMsg);

    // Confirm goe is enabled, and clk select = 0 *required to get part
    // working properly
    reg.write(regAddr, RATE_CLKDIV_ENABLED);
    snprintf(strMsg, sizeof(strMsg), "Slot %02d: reg=0x%04x, wrData=0x%08x",
              slot, regAddr, RATE_CLKDIV_ENABLED);
    DIAG_DEBUG("Set LMK device", strMsg);

    // DDS clock, 133-267MHz
    reg.write(regAddr, RATE_CLKDIV_CLOCKSETUP);
    snprintf(strMsg, sizeof(strMsg), "Slot %02d: reg=0x%04x, wrData=0x%08x",
              slot, regAddr, RATE_CLKDIV_CLOCKSETUP);
    DIAG_DEBUG("Set LMK device", strMsg);

    return true;
}

/*
** Load data and instruction to DDS
*/
static bool SetDDS(int slot, Register & reg, int dataLSB,
                   int dataMSB,int inst)
{
    char strMsg[256];

    // set dds data bits 31:0
    reg.write(PAT::DDS_DATA_L, dataLSB);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot,PAT::DDS_DATA_L,dataLSB);
    DIAG_DEBUG("Set DDS data bits 31:0", strMsg);

    // set dds data bits 63:32
    reg.write(PAT::DDS_DATA_U, dataMSB);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot,PAT::DDS_DATA_U,dataMSB);
    DIAG_DEBUG("Set DDS data bits 63:32", strMsg);

    // set dds instruction
    reg.write(PAT::DDS_INST, inst);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot,PAT::DDS_INST,inst);
    DIAG_DEBUG("Set DDS instruction", strMsg);

    return true;
}

/*
** Set clocks
*/
static bool SetClocks(int slot, Register & reg)
{
    char strMsg[256];
    int  regAddr = PAT::RATE_CLKDIV;

    // set Moon alignment flip flop, 67-133MHz
    reg.write(regAddr, 0x00030406);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot,regAddr,0x00030406);
    DIAG_DEBUG("Set Moon clock", strMsg);

    // set FPGA clock, 67-133MHz
    reg.write(regAddr, 0x00030407);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot,regAddr,0x00030407);
    DIAG_DEBUG("Set FPGA clock", strMsg);

    // set PE Tx left (PE0,PE1&PE4) full speed Clocks
    reg.write(regAddr, 0x00010100);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot,regAddr,0x00010100);
    DIAG_DEBUG("Set Tx clocks (PE0,1,4)", strMsg);

    // set PE Tx right (PE2,PE3,PE5&PE6) full speed Clocks
    reg.write(regAddr, 0x00010101);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot,regAddr,0x00010101);
    DIAG_DEBUG("Set Tx clocks (PE2,3,5,6)", strMsg);

    // set PE Rx full speed Clocks
    reg.write(regAddr, 0x00010102);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot,regAddr,0x00010102);
    DIAG_DEBUG("Set Rx clocks (PE0-6)", strMsg);

    return true;
}

/*
** DDS reset and load software default values
*/
void InitDDS(utl_IPinML iPins)
{
    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, MPT_REGFMT_0);
    utl_IPinML pinGrpBy0(filtGrpBy0.PinMLGroup());

    // Get resource
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    Resource rsrcBy0(pinGrpBy0.GetFilteredTesterBusResource());

    // Loop on all resources.
    for(RsrcItemIter rItr(rsrcBy0); !rItr.atEnd(); ++rItr)
    {
        int segNum=1;
        int slot = rItr.getSlotId();
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);

        // Reset DDS registers to their default values
        ResetDDS(slot, reg);
        TIME.Wait(100e-6);  // Wait 100us

        // Write DDS reg 00 (CFR1) to 0x4010, sets up serial communication
        SetDDS(slot, reg, 0x4010, 0x0, 0x0);
        TIME.Wait(100e-6);  // Wait 100us

        // Write DDS reg 01 (CFR2) to 0x680007, sets up control parameters
        SetDDS(slot, reg, 0x00313001, 0x0, 0x1);
        TIME.Wait(100e-6);  // Wait 100us

        // Write DDS reg 06 (FTW) to 0x80000000000, sets clock to 133MHz
        SetDDS(slot, reg, 0x00000000, 0x0C00, 0x6);
        TIME.Wait(100e-6);  // Wait 100us

        // Set clocks
        SetClocks(slot, reg);
        TIME.Wait(100e-6);  // Wait 100us
    }
}


/*
** Clock Register Test
*/
static bool TestClockReg(const utl_IPinML& iPins)
{
    bool status=true;
    int  slot=0, /*channel=0,*/ segNum=1;
    int  readData, writeData, expected;
    char dlogMsg[128];
    int  DDS_INST_RW_CTRL = 0x80;

    int dataToWriteLSB[] = {
        0x00004010, 0x00313001, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000
    };

    int dataToWriteMSB[] = {
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000C00, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000
    };

    int dataDefaulted[] = {
        false,      false,      true,       true,       true,
        true ,      false,      true,       true,       true,
        true ,      true ,      true,       true
    };

    int dataToWriteLen = sizeof(dataToWriteLSB)/sizeof(dataToWriteLSB[0]);

    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, MPT_REGFMT_0);
    utl_IPinML pinGrpBy0(filtGrpBy0.PinMLGroup());

    // Get resource
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    Resource rsrcBy0(pinGrpBy0.GetFilteredTesterBusResource());

    // Initialize DDS, clears all DDS accumulators and resets all DDS
    // registers to their default value
    InitDDS(iPins);
    TIME.Wait(200e-3); // Wait 200ms

    // Loop on all resources.
    for(RsrcItemIter rItr(rsrcBy0); !rItr.atEnd(); ++rItr) {
        slot =rItr.getSlotId();
        //channel = rItr.getInstrRelativeId();

        // regFmt = 0: it is bus register. set the right segment
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);

#if 0
        // Reset DDS, clears all DDS accumulators and resets all DDS
        // registers to their default value
        ResetDDS(slot, reg);
        TIME.Wait(200e-3); // Wait 200ms
#endif

        // Load data and instructions to DDS
        for (int inst=0; inst<dataToWriteLen; inst++) {

            // Do not write the defaulted data
            if (dataDefaulted[inst]) continue;

            // Load data and instruction to DDS
            SetDDS(slot, reg, dataToWriteLSB[inst],
                   dataToWriteMSB[inst], inst);
            TIME.Wait(100e-6);   // Wait 100us

#if 0
            // Set clocks
            SetClocks(slot, reg);
            TIME.Wait(100e-6);  // Wait 100us
#endif
        }

        // Read back the data
        for (int inst=0; inst<dataToWriteLen; inst++) {

            // Skip the defaulted data
            if (dataDefaulted[inst])
                continue;

            // Send the instruction
            writeData = DDS_INST_RW_CTRL | inst;
            reg.write(PAT::DDS_INST, writeData);

            // Wait 100us
            TIME.Wait(100e-6);

            // Read data LSB
            readData = reg.read(PAT::DDS_DATA_L);
            expected = dataToWriteLSB[inst];
            if (isSim()) {
                readData = expected;
            }
            snprintf(dlogMsg, sizeof(dlogMsg), "DDS LSB @ Inst# 0x%02X",
                    inst);
            status &= DCV::GenericDlog::DLog(-1, NULL, readData, expected,
                            expected, U_HEX32, dlogMsg, slot, 0);

            // Read data MSB
            readData = reg.read(PAT::DDS_DATA_U);
            expected = dataToWriteMSB[inst];
            if (isSim()) {
                readData = expected;
            }
            snprintf(dlogMsg, sizeof(dlogMsg), "DDS MSB @ Inst# 0x%02X",
                    inst);
            status &= DCV::GenericDlog::DLog(-1, NULL, readData, expected,
                            expected, U_HEX32, dlogMsg, slot, 0);
        }
    }

    return status;
}

//=======================================================================
// PE -> MPAT Interface I/O Test:
//=======================================================================
/*
** PE Setup for PE Interface IO Test
*/
static void PeInitForPeIntfIoTest(const utl_IPinML& iPins)
{
  unsigned int regAddr, rdData, wrData;
  char dlogMsg[128];

  Resource thisSlotRsrc;
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());

  //loop on all resources.
  for (SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
  {
    HWContext::ResourcePusher slotPush(hwc, *slotItr);
    thisSlotRsrc = hwc.getResource();
    reg.setResource(thisSlotRsrc);

    for (int i=0; i<peSetupTableSize; i++)
    {
      regAddr = peSetupTable[i][0];
      wrData  = peSetupTable[i][1];
      reg.write(regAddr, wrData);
    }
  }

  // Debug
  if (verbose) {
    PinGroupFilter filtGrpBy1(iPins, MPT_REGFMT_1);
    utl_IPinML pinGrpBy1(filtGrpBy1.PinMLGroup());

    Resource rsrcBy1(pinGrpBy1.GetFilteredTesterBusResource());

    for (RsrcItemIter rItr(rsrcBy1); !rItr.atEnd(); ++rItr)
    {
      int slot  = rItr.getSlotId();
      int chNum = rItr.getInstrRelativeId();

      HWContext::ResourcePusher pushit(hwc,*rItr );
      reg.setResource(hwc.getResource());

      for (int i=0; i<peSetupTableSize; i++)
      {
        regAddr = peSetupTable[i][0];
        wrData  = peSetupTable[i][1];
        rdData  = reg.read(regAddr);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%-2d,"
                " reg=0x%04X, wr=0x%08X, rd=0x%08X",
                slot, chNum, regAddr, wrData, rdData);
        DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
      }
    } //for(RsrcItemIter chItr
  } //if (verbose)
}


/*
** Set PE Tx data for PE to MPAT interface I/O test
*/
void SetPeTxData(const utl_IPinML& iPins, int txData)
{
    char strMsg[256];
    int regAddr, wrData;

    Resource thisSlotRsrc;
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
      HWContext::ResourcePusher pushit(hwc, *rItr);
      thisSlotRsrc = hwc.getResource();
      reg.setResource(thisSlotRsrc);
      int slot = rItr.getSlotId();

      regAddr =  PAT::PE_CH_CMP_PATH_CTL;
      wrData  =  PAT::PE_CH_CMP_PATH_CTL_SP_CA_WE | txData;

      reg.write(regAddr, wrData);
      snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
              "wrData=0x%08X", slot, regAddr, wrData);
      DIAG_DEBUG("Set PE Tx data", strMsg);
    }
}

/*
** Read MPAT Rx data
*/
bool CheckMpatRxData(const utl_IPinML& iPins, int expData)
{
    bool status=true;
    char dlogMsg[256];
    int regAddr, rdData;
    Resource thisSlotRsrc;
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    //-----------------------------------------------------------------
    // Resources: 0-8,10,12-20,22,24-32,34,36-44,46,48-56,58,60-70,72-82
    //-----------------------------------------------------------------
    // pins: 0,1,2,3, ......., 83
    PinGroupFilter filtGrpBy1(iPins, MPT_REGFMT_1);
    utl_IPinML grp1_iPins(filtGrpBy1.PinMLGroup());

    // pins: 9, 21, 33, 45, 57, ...
    PinGroupFilter filtByPin9(iPins, MPT_REGFMT_12, 9);
    utl_IPinML grp2_iPins(filtByPin9.PinMLGroup());

    // pins: 11, 23, 35, 47, 59, ...
    PinGroupFilter filtByPin11(iPins, MPT_REGFMT_12, 11);
    utl_IPinML grp3_iPins(filtByPin11.PinMLGroup());

    // Check selected pins
    //DIAG_DEBUG("Number of grp1 pins", grp1_iPins.GetNumPins());
    //DIAG_DEBUG("Number of grp2 pins", grp2_iPins.GetNumPins());
    //DIAG_DEBUG("Number of grp3 pins", grp3_iPins.GetNumPins());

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
    //DIAG_DEBUG("rsrc", rsrc);

    //loop on all resources
    for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
      HWContext::ResourcePusher pushit(hwc, *rItr );
      reg.setResource(hwc.getResource());
      int slot    = rItr.getSlotId();
      int channel = rItr.getInstrRelativeId();
      int peNum   = channel / 12;
      int peicNum = channel % 12;

      // Read data
      regAddr = PAT::PE_RX_RB;
      rdData  = reg.read(regAddr);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
              "rdData=0x%08X, ch=%d", slot, regAddr, rdData, channel);
      DIAG_DEBUG("Read MPAT Rx data", dlogMsg);

      // dlog
      rdData &= PAT::PE_RX_RB_RX;

      if (isSim()) {
          rdData = expData;
      }
      snprintf(dlogMsg, sizeof(dlogMsg), "PE %d: C_PEIC%d", peNum, peicNum);
      status &= DCV::GenericDlog::DLog(-1, NULL, rdData, expData,
                      expData, U_HEX16, dlogMsg, slot, channel);
    }

    return status;
}

/*
** PE to MPAT Interface I/O Test
*/
static bool TestPeToMpatIntfIo(const utl_IPinML& iPins)
{
    bool status=true;
    int txData, expData;

    // PE Init
    PeInitForPeIntfIoTest(iPins);

    // Set C_# path
    //SetPathForPeToMpatIoTest(iPins);

    // Set PE Tx data to high
    SetPeTxData(iPins, txData=1);

    // Check MPAT Rx data
    status &= CheckMpatRxData(iPins, expData=0xff);

    // Set PE Tx data to low
    SetPeTxData(iPins, txData=0);

    // Check MPAT Rx data
    status &= CheckMpatRxData(iPins, expData=0x00);

    // Reset PE to default values
    chkUtils.SetPeToDefaultValues(iPins);

    return status;
}

//=======================================================================
// PE I/O Internal Loopback Test:
//=======================================================================
/*
** For each PE channel, setup Tx->Rx loopback
*/
static void SetPeInternalLoopback(utl_IPinML iPins, bool enable)
{
    char strMsg[256];
    int regAddr, wrData;

    // Get resources
    Resource thisSlotRsrc;
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    //loop on all resources (segnum=1, regFmt=1)
    for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
        HWContext::ResourcePusher pushit(hwc, *rItr);
        thisSlotRsrc = hwc.getResource();
        reg.setResource(thisSlotRsrc);
        int slot = rItr.getSlotId();

        if (enable) {
          // Set PE Tx path
          regAddr =  PAT::PE_CH_DA_PATH_CTL;
          wrData  =  PAT::PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE             |
                    (0x1<<PAT::PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_OFFSET)   |
                     PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE               |
                    (0x0<<PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA_OFFSET);
          reg.write(regAddr, wrData);
          snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                  "wrData=0x%08X", slot, regAddr, wrData);
          DIAG_DEBUG("Set PE Tx path", strMsg);

          // Set PE Rx path
          regAddr =  PAT::PE_CH_CMP_PATH_CTL;
          wrData  =  PAT::PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE           |
                    (0x0<<PAT::PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_OFFSET) |
                     PAT::PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE               |
                    (0x1<<PAT::PE_CH_CMP_PATH_CTL_SEL_ALT_CA_OFFSET);

          reg.write(regAddr, wrData);
          snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                  "wrData=0x%08X", slot, regAddr, wrData);
          DIAG_DEBUG("Set PE Rx path", strMsg);

          // Set PE internal loopback path
          regAddr =  PAT::PE_CH_DA_PATH_CTL;
          wrData  =  PAT::PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE |
                    (0x0<<PAT::PE_CH_DA_PATH_CTL_SEL_PAT_FB_OFFSET);
          reg.write(regAddr, wrData);
          snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                  "wrData=0x%08X", slot, regAddr, wrData);
          DIAG_DEBUG("Enable PE internal loopback", strMsg);
        }

        // Disable the internal loopback
        else {
          regAddr =  PAT::PE_CH_DA_PATH_CTL;
          wrData  =  PAT::PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE |
                    (0x1<<PAT::PE_CH_DA_PATH_CTL_SEL_PAT_FB_OFFSET);
          reg.write(regAddr, wrData);
          snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                  "wrData=0x%08X", slot, regAddr, wrData);
          DIAG_DEBUG("Disablee PE internal loopback", strMsg);
        }
    }
}


/*
** PE loopback test
*/
static bool PeLoopbackTest(utl_IPinML iPins, int pattern)
{
    bool status=true;
    int  slot=0, channel=0, peicNum=0, peNum=0;
    int  regAddr, patMode, rdData, wrData, txPat, rxPat;
    char dlogMsg[128];
    string patType;

    if (pattern == PE_PATTERN_0) {
        patMode = 0x0;      // pattern 0x00
        patType = "0x00";
        txPat   = 0x00;
    } else if (pattern == PE_PATTERN_1) {
        patMode = 0x1;      // pattern 0xff
        patType = "0xFF";
        txPat   = 0xFF;
    } else if (pattern == PE_PATTERN_2) {
        patMode = 0x2;      // pattern 0x55
        patType = "0x55";
        txPat   = 0x55;
    } else if (pattern == PE_PATTERN_3) {
        patMode = 0x3;      // pattern LFSR8
        patType = "LFSR8";
        txPat   = 0x88; //TODO
    }

    //-----------------------------------------------------------------
    // Setup Pattern: regFmt=1
    //-----------------------------------------------------------------
    // Get resources
    Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());
    Resource thisSlotRsrc;
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    //loop on all resources (segnum=1, regFmt=1)
    for (SegmentRsrcIter rItr(gRsrc); !rItr.atEnd(); ++rItr) {
        HWContext::ResourcePusher pushit(hwc, *rItr);
        thisSlotRsrc = hwc.getResource();
        reg.setResource(thisSlotRsrc);
        int slot = rItr.getSlotId();

        // Enable force data
        regAddr = PAT::PE_TX_FRC_MODE;
        wrData  = PAT::PE_TX_FRC_MODE_SEL;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Enable PE force data", dlogMsg);

        // Set Tx pattern mode
        regAddr = PAT::PE_TX_FRC;
        reg.write(regAddr, patMode);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, patMode);
        DIAG_DEBUG("Setup Tx pattern mode", dlogMsg);
    }

    // Wait 1000us
    TIME.Wait(1000e-6);

    //-----------------------------------------------------------------
    // Read Pattern:
    //-----------------------------------------------------------------
    // Resources: 0-8,10,12-20,22,24-32,34,36-44,46,48-56,58,60-70,72-82
    //-----------------------------------------------------------------

    // pins: 0,1,2,3, ......., 83
    PinGroupFilter filtGrpBy1(iPins, MPT_REGFMT_1);
    utl_IPinML grp1_iPins(filtGrpBy1.PinMLGroup());

    // pins: 9, 21, 33, 45, 57, ...
    PinGroupFilter filtByPin9(iPins, MPT_REGFMT_12, 9);
    utl_IPinML grp2_iPins(filtByPin9.PinMLGroup());

    // pins: 11, 23, 35, 47, 59, ...
    PinGroupFilter filtByPin11(iPins, MPT_REGFMT_12, 11);
    utl_IPinML grp3_iPins(filtByPin11.PinMLGroup());

    // Check selected pins
    //DIAG_DEBUG("Number of grp1 pins", grp1_iPins.GetNumPins());
    //DIAG_DEBUG("Number of grp2 pins", grp2_iPins.GetNumPins());
    //DIAG_DEBUG("Number of grp3 pins", grp3_iPins.GetNumPins());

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
    //DIAG_DEBUG("rsrc", rsrc);

    //loop on all resources
    for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {

        // regFmt != 0: resource register
        HWContext::ResourcePusher pushit(hwc, *rItr );
        reg.setResource(hwc.getResource());
        slot    = rItr.getSlotId();
        channel = rItr.getInstrRelativeId();
        peNum   = channel / 12;
        peicNum = channel % 12;

        // Read pattern data
        regAddr = PAT::PE_RX_RB;
        rdData  = reg.read(regAddr);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "rdData=0x%08X, ch=%d", slot, regAddr, rdData, channel);
        DIAG_DEBUG("Read Rx pattern data", dlogMsg);

        // dlog
        rxPat = rdData & PAT::PE_RX_RB_RX;

        if (isSim()) {
            rxPat = txPat;
        }
        snprintf(dlogMsg, sizeof(dlogMsg), "PE %d: D_PEIC%-2d -> "
                "C_PEIC%-2d", peNum, peicNum, peicNum);
        status &= DCV::GenericDlog::DLog(-1, NULL, rxPat, txPat,
                        txPat, U_HEX16, dlogMsg, slot, channel);
    }

    return status;
}


/*****************************************************************
** PE I/O Internal Loopback Test
******************************************************************/
static bool PeIoInternalLoopbackTest(const utl_IPinML& iPins)
{
    bool status=true;

    // DDS reset and load software default values
    //InitDDS(iPins);

    // PE init
    PeInitForPeIntfIoTest(iPins);

    // Setup Tx->Rx loopback for each PE channel
    SetPeInternalLoopback(iPins, true);

    // Run pattern LFSR8 loopback test
    //status &= PeLoopbackTest(iPins, PE_PATTERN_3);

    // Run pattern 0xff loopback test
    status &= PeLoopbackTest(iPins, PE_PATTERN_1);

    // Run pattern 0x00 loopback test
    status &= PeLoopbackTest(iPins, PE_PATTERN_0);

    // Run pattern 0x55 loopback test
    //status &= PeLoopbackTest(iPins, PE_PATTERN_2);

    // Disable Tx->Rx loopback
    SetPeInternalLoopback(iPins, false);

    // Reset PE to default values
    chkUtils.SetPeToDefaultValues(iPins);

    return status;
}

//=======================================================================
// PE I/O Drive to Compare Loopback Test:
//=======================================================================
static void SetPeDriveToCompLoopback(utl_IPinML iPins, bool enable)
{
    char strMsg[256];
    int regAddr, wrData;

    // Get resources
    Resource thisSlotRsrc;
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    //loop on all resources (segnum=1, regFmt=1)
    for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
        HWContext::ResourcePusher pushit(hwc, *rItr);
        thisSlotRsrc = hwc.getResource();
        reg.setResource(thisSlotRsrc);
        int slot = rItr.getSlotId();

        if (enable) {
        // Set D_# path
          regAddr =  PAT::PE_CH_DA_PATH_CTL;
          wrData  =  PAT::PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE            |
                    (0x1<<PAT::PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_OFFSET)  |
                     PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE              |
                    (0x0<<PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA_OFFSET);
          reg.write(regAddr, wrData);
          snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                  "wrData=0x%08X", slot, regAddr, wrData);
          DIAG_DEBUG("Set D_# path", strMsg);

          // Set C_# path
          regAddr =  PAT::PE_CH_CMP_PATH_CTL;
          wrData  =  PAT::PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE            |
                    (0x0<<PAT::PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_OFFSET)  |
                     PAT::PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE               |
                    (0x1<<PAT::PE_CH_CMP_PATH_CTL_SEL_CA_SRC_OFFSET)     |
                     PAT::PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE           |
                    (0x0<<PAT::PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_OFFSET) |
                     PAT::PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE               |
                    (0x0<<PAT::PE_CH_CMP_PATH_CTL_SEL_ALT_CA_OFFSET);
          reg.write(regAddr, wrData);
          snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                  "wrData=0x%08X", slot, regAddr, wrData);
          DIAG_DEBUG("Set C_# path", strMsg);

          // Set Driver enable path
          regAddr =  PAT::PE_CH_EN_PATH_CTL;
          wrData  =  PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE               |
                    (0x1<<PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_OFFSET)     |
                     PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE                 |
                    (0x0<< PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN_OFFSET);
          reg.write(regAddr, wrData);
          snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                  "wrData=0x%08X", slot, regAddr, wrData);
          DIAG_DEBUG("Set driver enbale path", strMsg);
        }

        // Driver Enable/Disable
        regAddr =  PAT::PE_TXEN_FRC;
        reg.write(regAddr, enable);
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, enable);
        if (enable) {
          DIAG_DEBUG("Enable driver", strMsg);
        } else {
          DIAG_DEBUG("Disable driver", strMsg);
        }
    }
}

/*****************************************************************
** PE I/O Drive to Compare Loopback Test
******************************************************************/
static bool PeIoDriveToCompLoopbackTest(const utl_IPinML& iPins)
{
    bool status=true;
    double vLow = 0.0, vHigh = 3.0;

    // PE Init
    PeInitForPeIntfIoTest(iPins);

    // Set Level
    BasicTest.SetLevels(iPins, vLow, vHigh);

    // Setup Tx->Rx loopback for each PE channel
    SetPeDriveToCompLoopback(iPins, true);

    // Run pattern 0xff loopback test
    status &= PeLoopbackTest(iPins, PE_PATTERN_1);

    // Run pattern 0x00 loopback test
    status &= PeLoopbackTest(iPins, PE_PATTERN_0);

    // Disable the loopback path
    SetPeDriveToCompLoopback(iPins, false);

    // Reset PE to default values
    chkUtils.SetPeToDefaultValues(iPins);

    return status;
}

//=======================================================================
// SODIMM BIST Test:
//=======================================================================
#define DCVSDRAMBIST_CLASS   // nothing

typedef struct {
  int regAddr;
  int initMask;
} SodimmReg_t;

struct DcvBistInfo {
    string fpgaName;        // fpga name
    int csrAddr;            // BIST Control and Status register
    int dpthAddr;           // BIST Depth register
    int eadrAddr;           // BIST Error Address register
    int edatAddr;           // BIST Error Bits register
    int depthVal;           // number of bytes to run BIST test
    int datSelWe;           // data select write enable
    int bistStartVal;       // start BIST test
    int bistErrFlag;        // BIST error flag
    int sodimmHydAddr;      // sodimm direct hydrant address
    int sodimmHydData;      // sodimm direct hydrant data
    int sodimmSize;         // sodimm size
    int numDataToRead;      // number of data to read from sodimm
};

class DCVSDRAMBIST_CLASS DcvSdramBist
{
public:
    DcvSdramBist(DcvBistInfo bistInfo);
    ~DcvSdramBist();

    bool DoSdramBistTest(int slot, Register &reg,int pattern);

private:
    DcvBistInfo bistCtxt;
};


static string BistTestMsg;

/*
** GetBistErrData()
*/
static void GetBistErrData(Register &reg, int eadrAddr, int edatAddr)
{
    char tmpMsg[128];
    int  errAddr=0, errData=0;

    // Get error address from BIST engine
    BistTestMsg += ": ErrADDR = ";
    errAddr = reg.read(eadrAddr);
    snprintf(tmpMsg, sizeof(tmpMsg), "0x%X", errAddr);
    BistTestMsg += tmpMsg;

    // Get error data from BIST engine
    BistTestMsg += ", ErrDATA = ";
    errData = reg.read(edatAddr);
    snprintf(tmpMsg, sizeof(tmpMsg), "0x%X", errData);
    BistTestMsg += tmpMsg;
}

DcvSdramBist::DcvSdramBist(DcvBistInfo bistInfo)
{
    bistCtxt.fpgaName      = bistInfo.fpgaName;
    bistCtxt.csrAddr       = bistInfo.csrAddr;
    bistCtxt.dpthAddr      = bistInfo.dpthAddr;
    bistCtxt.eadrAddr      = bistInfo.eadrAddr;
    bistCtxt.edatAddr      = bistInfo.edatAddr;
    bistCtxt.depthVal      = bistInfo.depthVal;
    bistCtxt.datSelWe      = bistInfo.datSelWe;
    bistCtxt.bistStartVal  = bistInfo.bistStartVal;
    bistCtxt.bistErrFlag   = bistInfo.bistErrFlag;
    bistCtxt.sodimmHydAddr = bistInfo.sodimmHydAddr;
    bistCtxt.sodimmHydData = bistInfo.sodimmHydData;
    bistCtxt.sodimmSize    = bistInfo.sodimmSize;
    bistCtxt.numDataToRead = bistInfo.numDataToRead;
}

DcvSdramBist::~DcvSdramBist()
{
    // Nothing to do here
}

bool DcvSdramBist::DoSdramBistTest(int slot, Register &reg, int pattern)
{
    bool status=true;
    char dlogMsg[128];
    int cnt=0, maxCnt=20;
    int wrData, rdData, expData=0, firstPatData, lastPatData;
    int csrAddr       = bistCtxt.csrAddr;
    int dpthAddr      = bistCtxt.dpthAddr;
    int eadrAddr      = bistCtxt.eadrAddr;
    int edatAddr      = bistCtxt.edatAddr;
    int depthVal      = bistCtxt.depthVal;
    int datSelWe      = bistCtxt.datSelWe;
    int bistStartVal  = bistCtxt.bistStartVal;
    int bistErrFlag   = bistCtxt.bistErrFlag;
    int sodimmHydAddr = bistCtxt.sodimmHydAddr;
    int sodimmHydData = bistCtxt.sodimmHydData;
    int numDataToRead = bistCtxt.numDataToRead;
    BistTestMsg       = bistCtxt.fpgaName;
    string patternMsg = bistCtxt.fpgaName;

    if (pattern == 0) {
        patternMsg  += ": Pat: Alt_10";
        BistTestMsg += ": Pat: Alt_10";
        firstPatData = 0x00000000;
        lastPatData  = 0xffffffff;
    } else if (pattern == 1) {
        patternMsg  += ": Pat: LFSR32";
        BistTestMsg += ": Pat: LFSR32";
        firstPatData = 0x00000001;
        lastPatData  = 0x00000000;
    } else if (pattern == 2) {
        patternMsg  += ": Pat: All_0s";
        BistTestMsg += ": Pat: All_0s";
        firstPatData = 0x00000000;
        lastPatData  = 0x00000000;
    } else if (pattern == 3) {
        patternMsg  += ": Pat: All_1s";
        BistTestMsg += ": Pat: All_1s";
        firstPatData = 0xFFFFFFFF;
        lastPatData  = 0xFFFFFFFF;
    }

    // Select maximum depth for the test
    reg.write(dpthAddr, depthVal);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg=0x%04X, "
            "wr=0x%08X", slot, dpthAddr, depthVal);
    DIAG_DEBUG("Select max depth", dlogMsg);

    // Select BIST test pattern
    wrData  = (pattern << 1) | datSelWe;
    reg.write(csrAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg=0x%04X, "
            "wr=0x%08X", slot, csrAddr, wrData);
    DIAG_DEBUG("Select bist pattern", dlogMsg);

    // Start BIST engine
    reg.write(csrAddr, bistStartVal);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg=0x%04X, "
            "wr=0x%08X", slot, csrAddr, bistStartVal);
    DIAG_DEBUG("Start bist engine", dlogMsg);
    reg.read(csrAddr); //Dummy read to flush all writes.

    // Wait for test to finish
    do {
        TIME.QueueDelay("BIST POLL DELAY", 100e-3);
        TIME.Wait("BIST POLL DELAY");
        rdData = reg.read(csrAddr) & bistStartVal;

        if (isSim()) {
            rdData = 0;
        }

        // BIST test finished
        if (rdData == 0) {

            rdData = reg.read(csrAddr);
            snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg=0x%04X, "
                    "rd=0x%08X", slot, csrAddr, rdData);
            DIAG_DEBUG("Check bist error", dlogMsg);

            //----------------------------
            // Check Error Flag bit
            //----------------------------
            rdData &= bistErrFlag;

            // Fail: Get error address and data
            if (rdData != 0) {
                GetBistErrData(reg, eadrAddr, edatAddr);
            }

            // Log test result
	    stringstream ss;
	    ss << cnt;	    
            string bistErrMsg = BistTestMsg + " (bist err); cnt=" + ss.str();
            status &= DCV::GenericDlog::DLog(-1, slot, 0, rdData, expData,
                                expData, expData, DLOG_SCALE_NONE,
                                DLOG_UNIT_HEX32, bistErrMsg.c_str(), 0);

            //----------------------------
            // Check first data in memory
            //----------------------------
            reg.write(sodimmHydAddr, 0); // write the start address

            int sodimmRdData;
            string memDataMsg;
            for (int i=0; i<numDataToRead; i++)
            {
              sodimmRdData = reg.read(sodimmHydData);

              if (pattern == 1)   /* pattern: LFSR32 */
              {
                firstPatData = sodimmRdData;
              }

              if (isSim()) {
                sodimmRdData = firstPatData;
              }

              snprintf(dlogMsg, sizeof(dlogMsg), " (Index 0x%08x)", i);
              memDataMsg = patternMsg + dlogMsg;
              status &= DCV::GenericDlog::DLog(-1, slot, 0, sodimmRdData,
                                firstPatData, firstPatData, firstPatData,
                                DLOG_SCALE_NONE, DLOG_UNIT_HEX32,
                                memDataMsg.c_str(), 0);
            }

            //---------------------------
            // Check last data in memory
            //---------------------------
            reg.write(sodimmHydAddr, depthVal+1);
            sodimmRdData = reg.read(sodimmHydData);
            sodimmRdData = reg.read(sodimmHydData);

            for (int i=0; i<numDataToRead; i++)
            {
              sodimmRdData = reg.read(sodimmHydData);

              if (pattern == 1)   /* pattern: LFSR32 */
              {
                lastPatData = sodimmRdData;
              }

              if (isSim()) {
                sodimmRdData = lastPatData;
              }

              snprintf(dlogMsg, sizeof(dlogMsg), " (Index 0x%08x)",
                      depthVal+i-1);
              memDataMsg = patternMsg + dlogMsg;

              status &= DCV::GenericDlog::DLog(-1, slot, 0, sodimmRdData,
                                lastPatData, lastPatData, lastPatData,
                                DLOG_SCALE_NONE, DLOG_UNIT_HEX32,
                                memDataMsg.c_str(), 0);
            }

            return status;
        }

        cnt++;
    } while (cnt < maxCnt);

    // BIST test timeout
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg=0x%04X, "
            "rd=0x%08X", slot, csrAddr, rdData);
    DIAG_DEBUG("Bist busy status", dlogMsg);
    string bistErr = "BIST engine did not finish, timeout!!!!";
    DCV::GenericDlog::DLogFailMessage(slot, 0, 0, bistErr.c_str(), "");

    if (verbose) {
        rdData = reg.read(csrAddr);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg=0x%04X, "
                "rd=0x%08X", slot, csrAddr, rdData);
        DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
    }

    return false;
}


/*
** TestSodimmBist()
*/
bool TestSodimmBist(const utl_IPinML& iPins, SodimmReg_t sodimmReg,
                    DcvBistInfo bistInfo)
{
    bool status=true;
    char dlogMsg[256];
    int  slot=0, segNum=1, pattern=0;
		int  prevSlot=-1;
    int  regAddr=0x0, rdData=0x0;

    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, MPT_REGFMT_0);
    utl_IPinML pinGrpBy0(filtGrpBy0.PinMLGroup());

    // Get pin resource
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    Resource rsrcBy0(pinGrpBy0.GetFilteredTesterBusResource());

    //loop on all resources (regFmt=0).
    for(RsrcItemIter rItr(rsrcBy0); !rItr.atEnd(); ++rItr) {
        bool ddrInitFail = false;
        slot =rItr.getSlotId();
				if (slot != prevSlot) {
					status=true;
					ddrInitFail=false;
					prevSlot = slot;
				}

        // regFmt=0: it is bus register. set the right segment
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);

        // Check DDR3 initialization completion:
        regAddr = sodimmReg.regAddr;
        rdData  = reg.read(regAddr);

        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg=0x%04X, "
                "rd=0x%08X", slot, regAddr, rdData);
        DIAG_DEBUG("Check DDR init", dlogMsg);

        if (!isSim())
        {
          int expData = sodimmReg.initMask;
          int gotData = rdData & sodimmReg.initMask;
          snprintf(dlogMsg, sizeof(dlogMsg), "%s: init (reg=0x%x)",
                    bistInfo.fpgaName.c_str(), regAddr);
          status &= GenericDlog::DLog(-1, slot, 0, gotData, expData,
                           expData, expData, DCV::DLOG_SCALE_NONE,
                           DCV::DLOG_UNIT_HEX32, dlogMsg);

          if (!status) {
            ddrInitFail = true;
          }
        }

        // Start BIST test:
        if (ddrInitFail != true) {
          DcvSdramBist sdramBist(bistInfo);

          // Run pattern: All_0s
          status &= sdramBist.DoSdramBistTest(slot, reg, pattern=2);

          // Run pattern: All_1s
          status &= sdramBist.DoSdramBistTest(slot, reg, pattern=3);

          // Run pattern: Alt_10
          status &= sdramBist.DoSdramBistTest(slot, reg, pattern=0);

          // Run pattern: LFSR32
          status &= sdramBist.DoSdramBistTest(slot, reg, pattern=1);
        }
    }

    return status;
}


//=======================================================================
// Trigger Test:
//=======================================================================
// CPIN: reg = EV1DBG      : SEG0::CPIN (segNum=0, regFmt=0)
// XPAT: reg = EVRDBG      : SEG1::CPIN (segNum=1, regFmt=0)
// MPAT: reg = MPAT_EVRDBG : SEG1::CPIN (segNum=1, regFmt=0)


/*
** TestTrigger()
*/
bool TestTrigger(const utl_IPinML& iPins)
{
    bool status=true;
    int  slot=0;
    DCV::TriggerReg_t trigReg;

    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, MPT_REGFMT_0);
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
        // CPIN -> MPAT
        //------------------------------
        trigReg.srcName       = "CPIN";
        trigReg.srcSegNum     = 0;
        trigReg.srcAddr       = PHX_MP1::SEG0::CPIN::EV1DBG;
        trigReg.srcXdatOffset = PHX_MP1::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
        trigReg.srcFrcWe      = PHX_MP1::SEG0::CPIN::EV1DBG_FRC_WE;
        trigReg.srcFrc        = PHX_MP1::SEG0::CPIN::EV1DBG_FRC;

        trigReg.desName       = "MPAT";
        trigReg.desSegNum     = 1;
        trigReg.desAddr       = PHX_MP1::SEG1::PAT::MPAT_EVRDBG;
        trigReg.desXdatOffset = PHX_MP1::SEG1::PAT::MPAT_EVRDBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

        //------------------------------
        // MPAT -> CPIN
        //------------------------------
        trigReg.srcName       = "MPAT";
        trigReg.srcSegNum     = 1;
        trigReg.srcAddr       = PHX_MP1::SEG1::PAT::MPAT_EVRDBG;
        trigReg.srcXdatOffset = PHX_MP1::SEG1::PAT::MPAT_EVRDBG_XDAT_OFFSET;
        trigReg.srcFrcWe      = PHX_MP1::SEG1::PAT::MPAT_EVRDBG_FRC_WE;
        trigReg.srcFrc        = PHX_MP1::SEG1::PAT::MPAT_EVRDBG_FRC;

        trigReg.desName       = "CPIN";
        trigReg.desSegNum     = 0;
        trigReg.desAddr       = PHX_MP1::SEG0::CPIN::EV1DBG;
        trigReg.desXdatOffset = PHX_MP1::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
    }

    return status;
}


//=======================================================================
// Alarm Test:
//=======================================================================
// The XPAT FPGA has the capability to monitor the PE Alarm signals on the
// board, if the External Alarm monitoring is enabled in PEs. Note the PE
// should also be configured to use the internal pull up resistor on the
// Alarm signals as the board has no pull up resistors on these signals.
// The PE has the capability to monitor over temperature fault, Current
// clamp fault and Serial port communications fault. See PE_CH_RAF_CTL
// register for configuring the faults to monitor. The fault status is
// stored in PE_FAULT register.
//-----------------------------------------------------------------------

typedef std::map<int, int> Slot_PeAlarmMap;
Slot_PeAlarmMap slot_PeAlarmMap;
Slot_PeAlarmMap slot_ChAlarmMap;


/*
** ClearAlarm()
*/
static bool ClearAlarm(const utl_IPinML& iPins)
{
  int  wrData, slot=0, regAddr;
  char dlogMsg[128];
  bool status=true;

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    slot = rItr.getSlotId();

    // Reset OT and ICI
    regAddr = PAT::PE_CH_RAF_CTL;
    wrData  = PAT::PE_CH_RAF_CTL_OT_RST_WE  | PAT::PE_CH_RAF_CTL_OT_RST |
              PAT::PE_CH_RAF_CTL_ICL_RST_WE | PAT::PE_CH_RAF_CTL_ICL_RST;

    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Reset OT and ICI", dlogMsg);

    // delay 1 msec
    TIME.Wait(1e-3);

    // Clear OT, ICI, SP_OT bits
    regAddr = PAT::PE_CH_RAF_CTL;
    wrData  = PAT::PE_CH_RAF_CTL_OT_RST_WE  |
              PAT::PE_CH_RAF_CTL_ICL_RST_WE |
              PAT::PE_CH_RAF_CTL_SP_OT_WE;

    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Clear OT, ICI, SP_OT bits", dlogMsg);

    // delay 1 msec
    TIME.Wait(1e-3);

    // Clear XPAT Alarms
    regAddr = PAT::PE_FAULT;
    wrData  = PAT::PE_FAULT_AL_FLAG; // write 1s to clear the bits
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Clear xpat alarms", dlogMsg);

    // DLog
    //snprintf(dlogMsg, sizeof(dlogMsg), "PE Alarm Cleanup");
    //DCV::GenericDlog::DLogPassMessage(slot,0,0,dlogMsg,"");
  }

  // Delay 1 msec
  TIME.Wait(1e-3);

  return status;
}


/*
** SetAlarm()
*/
static void SetAlarm(const utl_IPinML& iPins)
{
    int  slot=0, wrData, chNum, peNum, slotPe, peChNum;
    int  regAddr = PAT::PE_CH_RAF_CTL;
 	  char dlogMsg[128];

    // Clear slot map and channel map
    slot_PeAlarmMap.clear();
    slot_ChAlarmMap.clear();

    // Filter pins by group
    PinGroupFilter filtGrpBy1(iPins, MPT_REGFMT_1);
    utl_IPinML pinGrpBy1(filtGrpBy1.PinMLGroup());

    // Get pin resource
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());
    Resource rsrcBy1(pinGrpBy1.GetFilteredTesterBusResource());

    // Add selected channels to slot map
    for(RsrcItemIter rItr(rsrcBy1); !rItr.atEnd(); ++rItr) {
        slot    = rItr.getSlotId();
        chNum   = rItr.getInstrRelativeId();
        peNum   = chNum / MPT_REGFMT_12;
        peChNum = chNum % MPT_REGFMT_12;
        slotPe  = peNum | (slot << 16); // slot=bits[15:8], pe=bits[7:0]
        slot_PeAlarmMap[slot]   |= (1<<peNum);   //add peNum to the map
        slot_ChAlarmMap[slotPe] |= (1<<peChNum); //add chNum to the map
    }

    // Loop on all resources.
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
        slot = rItr.getSlotId();

        // push resource into the context.
        HWContext::ResourcePusher pushit(hwc,*rItr );
        reg.setResource(hwc.getResource());

        // Enable OT and select Latched version
        wrData = PAT::PE_CH_RAF_CTL_EXT_ALM_EN_WE |
                 PAT::PE_CH_RAF_CTL_EXT_ALM_EN    |
                 PAT::PE_CH_RAF_CTL_OT_EN_WE      |
                 PAT::PE_CH_RAF_CTL_OT_EN         |
                 PAT::PE_CH_RAF_CTL_SEL_OT_WE     |
                 PAT::PE_CH_RAF_CTL_SEL_OT;

        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wr=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Enable OT and select latch", dlogMsg);

        // Set diagnostic OT
        wrData = PAT::PE_CH_RAF_CTL_SP_OT_WE | PAT::PE_CH_RAF_CTL_SP_OT;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wr=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Set diag OT", dlogMsg);
    }

    // Delay 1 msec
    TIME.Wait(1e-3);
}


/*
** CheckAlarm()
*/
static bool CheckAlarm(const utl_IPinML& iPins, bool alarm)
{
    int  regAddr, rdData, rdMask, slot=0, chNum=0, segNum=1;
    int  peNum=0, slotPe=0, extAlmOffset=0x0, expAlarmsPerCh=0x0;
    char dlogMsg[128];
    bool status=true;

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    ///////////////////////////////////////////////////////////////
    ///// Check Alarm on PE ///////////////////////////////////////
    ///////////////////////////////////////////////////////////////
    // Get resources
    PinGroupFilter filtGrpBy12(iPins, MPT_REGFMT_12);
    utl_IPinML pinGrpBy12(filtGrpBy12.PinMLGroup());
    Resource rsrcBy12(pinGrpBy12.GetFilteredTesterBusResource());

    //loop on all resources (segNum=1, regFmt=12).
    for(RsrcItemIter rItr(rsrcBy12); !rItr.atEnd(); ++rItr) {
        // regFmt != 0: resource reg: push resource into the context.
        HWContext::ResourcePusher pushit(hwc,*rItr );
        reg.setResource(hwc.getResource());

        slot   = rItr.getSlotId();
        chNum  = rItr.getInstrRelativeId();
        peNum  = chNum / MPT_REGFMT_12;
        slotPe = peNum | (slot << 16); // slot=bits[15:8], pe=bits[7:0]

        if (alarm) {
          expAlarmsPerCh = slot_ChAlarmMap[slotPe];
        }

        // Check alarm bits on PE
        regAddr      = PAT::PE_CEN_EXT_ALARM;
        rdMask       = PAT::PE_CEN_EXT_ALARM_EXT_ALM;
        extAlmOffset = PAT::PE_CEN_EXT_ALARM_EXT_ALM_OFFSET;

        rdData = reg.read(regAddr);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "rd=0x%08X", slot, regAddr, rdData);
        DIAG_DEBUG("Check alarm bits on pe", dlogMsg);

        rdData = (rdData & rdMask) >> extAlmOffset;
        if (isSim()) {
            rdData = expAlarmsPerCh;
        }
        snprintf(dlogMsg, sizeof(dlogMsg), "Alarms detected on PE %d", peNum);
        status &= DCV::GenericDlog::DLog(-1, slot, chNum, rdData,
                        expAlarmsPerCh, expAlarmsPerCh, expAlarmsPerCh,
                        DLOG_SCALE_NONE, DLOG_UNIT_HEX32, dlogMsg, 0);
    }

    ////////////////////////////////////////////////////////////////
    /////// Check Alarm on XPAT ////////////////////////////////////
    ////////////////////////////////////////////////////////////////

    // Get resources
    PinGroupFilter filtGrpBy0(iPins, MPT_REGFMT_0);
    utl_IPinML pinGrpBy0(filtGrpBy0.PinMLGroup());
    Resource rsrcBy0(pinGrpBy0.GetFilteredTesterBusResource());

    //loop on all resources (segNum=1, regFmt=0).
    for(RsrcItemIter rItr(rsrcBy0); !rItr.atEnd(); ++rItr) {
        slot = rItr.getSlotId();

        // regFmt=0: it is bus register. set the right segment
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);

        // Check PE_FAULT register
        regAddr = PAT::PE_FAULT;
        rdData  = reg.read(regAddr);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "rd=0x%08X", slot, regAddr, rdData);
        DIAG_DEBUG("Check alarm bits on xpat", dlogMsg);

        if (!alarm) {
          slot_PeAlarmMap[slot] = 0;
        }

        rdData &= PAT::PE_FAULT_AL_FLAG;
        if (isSim()) {
            rdData = slot_PeAlarmMap[slot];
        }

        snprintf(dlogMsg, sizeof(dlogMsg), "Alarms detected on XPAT");
        status &= DCV::GenericDlog::DLog(-1, slot, 0, rdData,
                        slot_PeAlarmMap[slot], slot_PeAlarmMap[slot],
                        slot_PeAlarmMap[slot], DLOG_SCALE_NONE,
                        DLOG_UNIT_HEX32, dlogMsg, 0);
    }

    return status;
}


/*
** TestAlarm()
*/
bool TestAlarm(const utl_IPinML& iPins)
{
    bool status=true;

    // Power up PE
    //PowerupPe(iPins);

    // Clear Alarm before test
    status &= ClearAlarm(iPins);

    // Set Alarm
    SetAlarm(iPins);

    // Check Alarm
    status &= CheckAlarm(iPins, true);

    // Clear Alarm after test
    status &= ClearAlarm(iPins);

    // Check Alarm after clear
    status &= CheckAlarm(iPins, false);

    return status;
}

/************************************************************************
 * TestSerdesConnections()
 ************************************************************************/
bool TestSerdesConnections(const utl_IPinML& iPins)
{
    bool status=true;
    char dlogMsg[256];
    int  slot=0, segNum=1, regAddr, rdData, wrData;
    int  mpatData, xpatData;
    int  mpatRdMask, mpatExp;
    int  xpatRdMask, xpatExp;
    int  loopCnt=0, timeout=10; //TODO

    //======================================================
    // TODO: will remove it once the speed is fxed by HW/FW
    //       using the lowest speed 66.7MHz for now
    //======================================================

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    // Get resources
    PinGroupFilter filtGrpBy0(iPins, MPT_REGFMT_0);
    utl_IPinML pinGrpBy0(filtGrpBy0.PinMLGroup());
    Resource rsrcBy0(pinGrpBy0.GetFilteredTesterBusResource());

    //loop on all resources (segNum=1, regFmt=0).
    for(RsrcItemIter rItr(rsrcBy0); !rItr.atEnd(); ++rItr) {
        slot = rItr.getSlotId();
	status = true; // Reset status to true for each board.

        // regFmt=0: it is bus register. set the right segment
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);


        //==============================================
        // MPAT: Clear out CRC and Count data
        //==============================================
        int  MAX_SERDES_CLEAR_LOOPS = 10;
        int  serdesClearLoops = 0;
        int  expSerdesVal = 0x12340000; //default value
        bool serdesCrcMismatch = true;
        while (serdesClearLoops++<MAX_SERDES_CLEAR_LOOPS && serdesCrcMismatch)
        {
          // Clear out the CRC & Count
          regAddr = PAT::MPAT_SERDES_DAT;
          reg.write(regAddr, expSerdesVal);
          snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                  "wr=0x%08X", slot, regAddr, expSerdesVal);
          DIAG_DEBUG("Clear mpat crc and count", dlogMsg);

          // Read back to verify.
          mpatData = reg.read(regAddr);
          snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                  "rd=0x%08X", slot, regAddr, mpatData);
          DIAG_DEBUG("Check mpat crc and count", dlogMsg);

          if (mpatData != expSerdesVal) {
            serdesCrcMismatch = true;
          } else {
            serdesCrcMismatch = false;
          }
        }

        // dlog
        snprintf(dlogMsg, sizeof(dlogMsg), "Clear MPT Serdes CRC & Count "
                "(loopCnt = %d)", serdesClearLoops);
        status &= DCV::GenericDlog::DLog(-1, dlogMsg, mpatData, expSerdesVal,
                              expSerdesVal, U_HEX32, NULL, slot, 0);


        //==============================================
        // XPAT: Clear out CRC and Count data
        //==============================================
        serdesCrcMismatch = true;
        serdesClearLoops  = 0;
        while (serdesClearLoops++<MAX_SERDES_CLEAR_LOOPS && serdesCrcMismatch)
        {
          // Clear out the CRC & Count
          regAddr = PAT::XPAT_SERDES_DAT;
          reg.write(regAddr, expSerdesVal);
          snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                  "wr=0x%08X", slot, regAddr, expSerdesVal);
          DIAG_DEBUG("Clear xpat crc and count", dlogMsg);

          // Read back to verify.
          xpatData = reg.read(regAddr);
          snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                  "rd=0x%08X", slot, regAddr, xpatData);
          DIAG_DEBUG("Check xpat crc and count", dlogMsg);

          if (xpatData != expSerdesVal) {
            serdesCrcMismatch = true;
          } else {
            serdesCrcMismatch = false;
          }
        }

        // dlog
        snprintf(dlogMsg, sizeof(dlogMsg), "Clear XPT Serdes CRC & Count "
                "(loogCnt = %d)", serdesClearLoops);
        status &= DCV::GenericDlog::DLog(-1, dlogMsg, xpatData, expSerdesVal,
                              expSerdesVal, U_HEX32, NULL, slot, 0);

        //==============================================
        // Clear out soft and hard errors
        //==============================================

        // Clear out MPAT soft and hard errors
        regAddr = PAT::MPAT_SERDES_CSR;
        wrData  = (((0x1)<<PAT::MPAT_SERDES_CSR_HARD_ERR_OFFSET) |
		   ((0x1)<<PAT::MPAT_SERDES_CSR_SOFT_ERR_OFFSET));
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wr=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Clear mpat soft error", dlogMsg);

        // Clear out XPAT soft and hard errors
        regAddr = PAT::XPAT_SERDES_CSR;
        wrData  = (((0x1)<<PAT::XPAT_SERDES_CSR_HARD_ERR_OFFSET) |
		   ((0x1)<<PAT::XPAT_SERDES_CSR_SOFT_ERR_OFFSET));
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wr=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Clear xpat soft error", dlogMsg);

        //==============================================
        // Check if lanes/channels/locks/hard/soft error
        //==============================================

        // Check MPAT lanes/channels/locks/hard/soft error
        regAddr  = PAT::MPAT_SERDES_CSR;
        mpatRdMask = PAT::MPAT_SERDES_CSR_LANE_UP     |
                   PAT::MPAT_SERDES_CSR_CHANNEL_UP  |
                   PAT::MPAT_SERDES_CSR_MMCM_LCK    |
	    PAT::MPAT_SERDES_CSR_HARD_ERR |
	    PAT::MPAT_SERDES_CSR_SOFT_ERR;

        mpatExp = PAT::MPAT_SERDES_CSR_LANE_UP     |
	    PAT::MPAT_SERDES_CSR_CHANNEL_UP  |
	    PAT::MPAT_SERDES_CSR_MMCM_LCK;

        rdData  = reg.read(regAddr);

        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rd=0x%08X", slot, regAddr, rdData);
        DIAG_DEBUG("Check mpat serdes errors", dlogMsg);

        if (isSim()) {
            rdData = mpatRdMask;
        }
        if ((rdData & mpatRdMask) !=  mpatExp) {
            status = false;
        }
        snprintf(dlogMsg, sizeof(dlogMsg), "MPAT_SERDES_CSR");
        status &= DCV::GenericDlog::DLog(-1, dlogMsg, (rdData & mpatRdMask),
                                mpatExp, mpatExp, U_HEX32, "", slot, 0);

        // Check XPAT lanes/channels/locks/hard/soft error
        regAddr  = PAT::XPAT_SERDES_CSR;
        xpatRdMask = PAT::XPAT_SERDES_CSR_LANE_UP     |
	    PAT::XPAT_SERDES_CSR_CHANNEL_UP  |
	    PAT::XPAT_SERDES_CSR_MMCM_LCK |
	    PAT::XPAT_SERDES_CSR_HARD_ERR |
	    PAT::XPAT_SERDES_CSR_SOFT_ERR;

        xpatExp = PAT::XPAT_SERDES_CSR_LANE_UP     |
	    PAT::XPAT_SERDES_CSR_CHANNEL_UP  |
	    PAT::XPAT_SERDES_CSR_MMCM_LCK;

        rdData  = reg.read(regAddr);

        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rd=0x%08X", slot, regAddr, rdData);
        DIAG_DEBUG("Check xpat serdes errors", dlogMsg);

        if (isSim()) {
            rdData = xpatRdMask;
        }
        if ((rdData & xpatRdMask) !=  xpatExp) {
            status = false;
        }
        snprintf(dlogMsg, sizeof(dlogMsg), "XPAT_SERDES_CSR");
        status &= DCV::GenericDlog::DLog(-1, dlogMsg, (rdData & xpatRdMask),
                                xpatExp, xpatExp, U_HEX32, "", slot, 0);

        if (!status) {
          continue; // BJH was return false;
        }

        //==============================================
        // Start BIST test
        //==============================================

        // Turn BIST on
        regAddr = PAT::MPAT_SERDES_CSR;
        wrData  = PAT::MPAT_SERDES_CSR_BIST_WE | PAT::MPAT_SERDES_CSR_BIST;
        reg.write(regAddr, wrData);

        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wr=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Start bist in mpat", dlogMsg);

        // Wait for the MPAT has the BIST done (self clear)
        loopCnt = 0;
        timeout = 10;
        while (timeout--) {
            loopCnt++;

            // Delay 100 msec
            TIME.Wait(100e-3); //TODO

            regAddr = PAT::MPAT_SERDES_CSR;
            mpatData  = reg.read(regAddr);
            snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "rd=0x%08X, loopCnt=%d", slot, regAddr, mpatData, loopCnt);
            DIAG_DEBUG("Check mpat bist done", dlogMsg);

            if (!(mpatData & PAT::MPAT_SERDES_CSR_BIST))
                break;
        }

        // Timeout
        if (!isSim()) {
            snprintf(dlogMsg, sizeof(dlogMsg), "MPAT BIST done");
            status &= DCV::GenericDlog::DLog(-1, dlogMsg,
                      mpatData & PAT::MPAT_SERDES_CSR_BIST, 0, 0,
                      U_HEX32, "", slot, 0);

            if (!status) {
		continue; // BJH was return false;
            }
        }

        // Wait for the XPAT has the BIST done (self clear)
        loopCnt = 0;
        timeout = 10;
        while (timeout--) {
            loopCnt++;

            // Delay 100 msec
            TIME.Wait(100e-3); //TODO

            regAddr = PAT::XPAT_SERDES_CSR;
            xpatData  = reg.read(regAddr);
            snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "rd=0x%08X, loopCnt=%d", slot, regAddr, xpatData, loopCnt);
            DIAG_DEBUG("Check xpat bist done", dlogMsg);

            if (!(xpatData & PAT::XPAT_SERDES_CSR_BIST))
                break;
        }

        // Timeout
        if (!isSim()) {
            snprintf(dlogMsg, sizeof(dlogMsg), "XPAT BIST done");
            status &= DCV::GenericDlog::DLog(-1, dlogMsg,
                      xpatData & PAT::MPAT_SERDES_CSR_BIST, 0, 0,
                      U_HEX32, "", slot, 0);

            if (!status) {
		continue; // BJH was return false;
            }
        }

        //==============================================
        // Check if lanes/channels/locks/hard/soft error
        //==============================================

        // Check MPAT lanes/channels/locks/hard/soft error
        regAddr  = PAT::MPAT_SERDES_CSR;
        rdData  = reg.read(regAddr);

        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rd=0x%08X", slot, regAddr, rdData);
        DIAG_DEBUG("Check mpat serdes errors", dlogMsg);

        if (isSim()) {
            rdData = mpatRdMask;
        }
        if ((rdData & mpatRdMask) !=  mpatExp) {
            status = false;
        }
        snprintf(dlogMsg, sizeof(dlogMsg), "MPAT_SERDES_CSR");
        status &= DCV::GenericDlog::DLog(-1, dlogMsg, (rdData & mpatRdMask),
                                mpatExp, mpatExp, U_HEX32, "", slot, 0);

        // Check XPAT lanes/channels/locks/hard/soft error
        regAddr  = PAT::XPAT_SERDES_CSR;
        rdData  = reg.read(regAddr);

        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rd=0x%08X", slot, regAddr, rdData);
        DIAG_DEBUG("Check xpat serdes errors", dlogMsg);

        if (isSim()) {
            rdData = xpatRdMask;
        }
        if ((rdData & xpatRdMask) !=  xpatExp) {
            status = false;
        }
        snprintf(dlogMsg, sizeof(dlogMsg), "XPAT_SERDES_CSR");
        status &= DCV::GenericDlog::DLog(-1, dlogMsg, (rdData & xpatRdMask),
                                xpatExp, xpatExp, U_HEX32, "", slot, 0);


        //==============================================
        // Check Serdes CRC and Count
        //==============================================

        // Check the CRC & count in the MPAT and XPAT to be the same
        regAddr = PAT::MPAT_SERDES_DAT;
        mpatData  = reg.read(regAddr);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "rd=0x%08X", slot, regAddr, mpatData);
        DIAG_DEBUG("Check mpat crc and count", dlogMsg);

        regAddr = PAT::XPAT_SERDES_DAT;
        xpatData  = reg.read(regAddr);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "rd=0x%08X", slot, regAddr, xpatData);
        DIAG_DEBUG("Check xpat crc and count", dlogMsg);

        //dlog
        int expCnt = 0x6a03140a;
        if (isSim()) {
          mpatData = expCnt;
          xpatData = expCnt;
        }

        snprintf(dlogMsg, sizeof(dlogMsg), "MPAT Serdes CRC & Count");
        status &= DCV::GenericDlog::DLog(-1, dlogMsg, mpatData,
                                  expCnt, expCnt, U_HEX32, "", slot, 0);

        snprintf(dlogMsg, sizeof(dlogMsg), "XPAT Serdes CRC & Count");
        status &= DCV::GenericDlog::DLog(-1, dlogMsg, xpatData,
                                  expCnt, expCnt, U_HEX32, "", slot, 0);
    }

    return status;
}

//=====================================s==================================
// CPLD to PE Connection Test:
//=======================================================================
// The CPLD provides termination to the high speed signals from the MPAT
// to the PE and the feedback path for the Address/Control PE timing
// searches to the Data channels as specified in the LPDDR3 spec. They
// also provide feedback for the DQS timing searches to DQ[0] as specified
// for DDR3 write leveling.
//-----------------------------------------------------------------------
// Test method:
// 1. Use CPLD_CTL register to drive the CPLD control lines in Diag mode
// 2. Use the diagnostic mode in PE to set the compare bits to a known
//    state on DQS lines and measure on DQ lines to see if the loopback
//    connection is valid through the CPLD.
// 3. Use the same approach to set the Addr/Ctrl lines and observe the
//    DQ bits to make sure the connections are hooked up correctly.
//-----------------------------------------------------------------------
// There are three different conditions to verify the loopback connections:
//
// Mode 1: WR_LVL_EN = 1, CA_TRAIN_EN = 0, CA_DQ_MAP_SEL = 0
//         P0CP -> P0D[7:0]     pin 11 ->  0:7
//         P1CP -> P1D[7:0]     pin 23 -> 12:19
//         P2CP -> P2D[7:0]     pin 35 -> 24:31
//         P3CP -> P3D[7:0]     pin 47 -> 36:43
//
// Mode 2: WR_LVL_EN = 0, CA_TRAIN_EN = 1, CA_DQ_MAP_SEL = 0
//         P5D[0] -> P0D[1:0]   pin 60 ->   0,1
//         P5D[1] -> P0D[3:2]   pin 61 ->   2,3
//         P5D[2] -> P0D[5:4]   pin 62 ->   4,5
//         P5D[3] -> P0D[7:6]   pin 63 ->   6,7
//         P5D[5] -> P1D[1:0]   pin 65 ->  12,13
//         P5D[6] -> P1D[3:2]   pin 66 ->  14,15
//         P5D[7] -> P1D[5:4]   pin 67 ->  16,17
//         P5D[8] -> P1D[7:6]   pin 68 ->  18,19
//         P6D[0] -> P2D[1:0]   pin 72 ->  24,25
//         P6D[1] -> P2D[3:2]   pin 73 ->  26,27
//         P6D[2] -> P2D[5:4]   pin 74 ->  28,29
//         P6D[3] -> P2D[7:6]   pin 75 ->  30,31
//         P6D[5] -> P3D[1:0]   pin 77 ->  36,37
//         P6D[6] -> P3D[3:2]   pin 78 ->  38,39
//         P6D[7] -> P3D[5:4]   pin 79 ->  40,41
//         P6D[8] -> P3D[7:6]   pin 80 ->  42,43
//
// Mode 3: WR_LVL_EN = 0, CA_TRIAN_EN = 1, CA_DQ_MAP_SEL = 1
//         P5D[4] -> P0D[1:0]   pin 64 ->  0,1
//         P5D[9] -> P1D[1:0]   pin 69 -> 12,13
//         P6D[4] -> P2D[1:0]   pin 76 -> 24,25
//         P6D[9] -> P3D[1:0]   pin 81 -> 36,37
//-----------------------------------------------------------------------

namespace {
  //=================================================
  // Mode 1: CPLD connection table
  //=================================================
  #define MODE1_TX_CHS        4
  #define MODE1_RX_CHS_PER_TX 8

  struct Mode1TableInfo {
    string     TxPinName;
    const int  TxCh;
    string     RxPinName[MODE1_RX_CHS_PER_TX];
    const int  RxCh[MODE1_RX_CHS_PER_TX];
  };

  Mode1TableInfo Mode1Table[] =
  {
    {
      /* Tx name    */ "P0CP",
      /* Tx channel */ 11,
      /* Rx name    */ {"P0D0","P0D1","P0D2","P0D3","P0D4","P0D5","P0D6","P0D7"},
      /* Rx channel */ {     0,     1,     2,     3,     4,     5,     6,     7}
    },

    {
      /* Tx name    */ "P1CP",
      /* Tx channel */ 23,
      /* Rx name    */ {"P1D0","P1D1","P1D2","P1D3","P1D4","P1D5","P1D6","P1D7"},
      /* Rx channel */ {    12,    13,    14,    15,    16,    17,    18,    19}
    },

    {
      /* Tx name    */ "P2CP",
      /* Tx channel */ 35,
      /* Rx name    */ {"P2D0","P2D1","P2D2","P2D3","P2D4","P2D5","P2D6","P2D7"},
      /* Rx channel */ {    24,    25,    26,    27,    28,    29,    30,    31}
    },

    {
      /* Tx name    */ "P3CP",
      /* Tx channel */ 47,
      /* Rx name    */ {"P3D0","P3D1","P3D2","P3D3","P3D4","P3D5","P3D6","P3D7"},
      /* Rx channel */ {    36,    37,    38,    39,    40,    41,    42,    43}
    },
  };
  //size_t Mode1TableSize = sizeof(Mode1Table) / sizeof(Mode1Table[0]);

  //=================================================
  // Mode 2: CPLD connection table
  //=================================================
  #define MODE2_TX_CHS        16
  #define MODE2_RX_CHS_PER_TX 2

  struct Mode2TableInfo {
    string     TxPinName;
    const int  TxCh;
    string     RxPinName[2];
    const int  RxCh[2];
  };

  Mode2TableInfo Mode2Table[] =
  {
    {
      /* Tx name    */ "P5D0",
      /* Tx channel */ 60,
      /* Rx name    */ {"P0D0","P0D1"},
      /* Rx channel */ {     0,     1}
    },

    {
      /* Tx name    */ "P5D1",
      /* Tx channel */ 61,
      /* Rx name    */ {"P0D2","P0D3"},
      /* Rx channel */ {     2,     3}
    },

    {
      /* Tx name    */ "P5D2",
      /* Tx channel */ 62,
      /* Rx name    */ {"P0D4","P0D5"},
      /* Rx channel */ {     4,     5}
    },

    {
      /* Tx name    */ "P5D3",
      /* Tx channel */ 63,
      /* Rx name    */ {"P0D6","P0D7"},
      /* Rx channel */ {     6,     7}
    },

    {
      /* Tx name    */ "P5D5",
      /* Tx channel */ 65,
      /* Rx name    */ {"P1D0","P1D1"},
      /* Rx channel */ {    12,    13}
    },

    {
      /* Tx name    */ "P5D6",
      /* Tx channel */ 66,
      /* Rx name    */ {"P1D2","P1D3"},
      /* Rx channel */ {    14,    15}
    },

    {
      /* Tx name    */ "P5D7",
      /* Tx channel */ 67,
      /* Rx name    */ {"P1D4","P1D5"},
      /* Rx channel */ {    16,    17}
    },

    {
      /* Tx name    */ "P5D8",
      /* Tx channel */ 68,
      /* Rx name    */ {"P1D6","P1D7"},
      /* Rx channel */ {    18,    19}
    },

    {
      /* Tx name    */ "P6D0",
      /* Tx channel */ 72,
      /* Rx name    */ {"P2D0","P2D1"},
      /* Rx channel */ {    24,    25}
    },

    {
      /* Tx name    */ "P6D1",
      /* Tx channel */ 73,
      /* Rx name    */ {"P2D2","P2D3"},
      /* Rx channel */ {    26,    27}
    },

    {
      /* Tx name    */ "P6D2",
      /* Tx channel */ 74,
      /* Rx name    */ {"P2D4","P2D5"},
      /* Rx channel */ {    28,    29}
    },

    {
      /* Tx name    */ "P6D3",
      /* Tx channel */ 75,
      /* Rx name    */ {"P2D6","P2D7"},
      /* Rx channel */ {    30,    31}
    },

    {
      /* Tx name    */ "P6D5",
      /* Tx channel */ 77,
      /* Rx name    */ {"P3D0","P3D1"},
      /* Rx channel */ {    36,    37}
    },

    {
      /* Tx name    */ "P6D6",
      /* Tx channel */ 78,
      /* Rx name    */ {"P3D2","P3D3"},
      /* Rx channel */ {    38,    39}
    },

    {
      /* Tx name    */ "P6D7",
      /* Tx channel */ 79,
      /* Rx name    */ {"P3D4","P3D5"},
      /* Rx channel */ {    40,    41}
    },

    {
      /* Tx name    */ "P6D8",
      /* Tx channel */ 80,
      /* Rx name    */ {"P3D6","P3D7"},
      /* Rx channel */ {    42,    43}
    },
  };
  //size_t Mode2TableSize = sizeof(Mode2Table) / sizeof(Mode2Table[0]);

  //=================================================
  // Mode 3: CPLD connection table
  //=================================================
  #define MODE3_TX_CHS        4
  #define MODE3_RX_CHS_PER_TX 2

  struct Mode3TableInfo {
    string     TxPinName;
    const int  TxCh;
    string     RxPinName[2];
    const int  RxCh[2];
  };

  Mode3TableInfo Mode3Table[] =
  {
    {
      /* Tx name    */ "P5D4",
      /* Tx channel */ 64,
      /* Rx name    */ {"P0D0","P0D1"},
      /* Rx channel */ {     0,     1}
    },

    {
      /* Tx name    */ "P5D9",
      /* Tx channel */ 69,
      /* Rx name    */ {"P1D0","P1D1"},
      /* Rx channel */ {    12,    13}
    },

    {
      /* Tx name    */ "P6D4",
      /* Tx channel */ 76,
      /* Rx name    */ {"P2D0","P2D1"},
      /* Rx channel */ {    24,    25}
    },

    {
      /* Tx name    */ "P6D9",
      /* Tx channel */ 81,
      /* Rx name    */ {"P3D0","P3D1"},
      /* Rx channel */ {    36,    37}
    },
  };
  //size_t Mode3TableSize = sizeof(Mode3Table) / sizeof(Mode3Table[0]);
}

/************************************************************************
** CPLD: Setup Loopback Mode
*************************************************************************/
void CpldSetupLoopbackMode(const utl_IPinML& slotPins, int mode)
{
  int wrData;
  char dlogMsg[256], slotStr[125];

  Resource slotRsrc(slotPins.GetFilteredTesterBusResource());
  SlotRsrcIter slotItr(slotRsrc);
  int slot = slotItr.getSlotId();
  snprintf(slotStr, sizeof(slotStr), "Slot %2d", slot);

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  HWContext::ResourcePusher slotPush(hwc, *slotItr);
  reg.setResource(hwc.getResource());

  // Loopback mode 1
  if (mode == 1) {
    wrData =  PAT::CPLD_CTL_DIAG_MODE_EN_WE            |
              (0x1<<PAT::CPLD_CTL_DIAG_MODE_EN_OFFSET) |
              PAT::CPLD_CTL_CA_TRAIN_EN_WE             |
              (0x0<<PAT::CPLD_CTL_CA_TRAIN_EN_OFFSET)  |
              PAT::CPLD_CTL_WR_LVL_EN_WE               |
              (0x1<<PAT::CPLD_CTL_WR_LVL_EN_OFFSET)    |
              PAT::CPLD_CTL_CA_DQ_MAP_SEL_WE           |
              (0x0<<PAT::CPLD_CTL_CA_DQ_MAP_SEL_OFFSET);
  }

  // Loopback mode 2
  else if (mode == 2) {
    wrData =  PAT::CPLD_CTL_DIAG_MODE_EN_WE            |
              (0x1<<PAT::CPLD_CTL_DIAG_MODE_EN_OFFSET) |
              PAT::CPLD_CTL_CA_TRAIN_EN_WE             |
              (0x1<<PAT::CPLD_CTL_CA_TRAIN_EN_OFFSET)  |
              PAT::CPLD_CTL_WR_LVL_EN_WE               |
              (0x0<<PAT::CPLD_CTL_WR_LVL_EN_OFFSET)    |
              PAT::CPLD_CTL_CA_DQ_MAP_SEL_WE           |
              (0x0<<PAT::CPLD_CTL_CA_DQ_MAP_SEL_OFFSET);
  }

  // Loopback mode 3
  else {
    wrData =  PAT::CPLD_CTL_DIAG_MODE_EN_WE            |
              (0x1<<PAT::CPLD_CTL_DIAG_MODE_EN_OFFSET) |
              PAT::CPLD_CTL_CA_TRAIN_EN_WE             |
              (0x1<<PAT::CPLD_CTL_CA_TRAIN_EN_OFFSET)  |
              PAT::CPLD_CTL_WR_LVL_EN_WE               |
              (0x0<<PAT::CPLD_CTL_WR_LVL_EN_OFFSET)    |
              PAT::CPLD_CTL_CA_DQ_MAP_SEL_WE           |
              (0x1<<PAT::CPLD_CTL_CA_DQ_MAP_SEL_OFFSET);
  }

  reg.write(PAT::CPLD_CTL, wrData);
  snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04x, "
          "wrData=0x%08x", slot, PAT::CPLD_CTL, wrData);
  DIAG_DEBUG("Setup CPLD loopback mode", dlogMsg);
}

/************************************************************************
** CPLD: Setup Tx path
*************************************************************************/
void CpldSetupTxPath(const utl_IPinML& iPins, bool TxUseDrivePath)
{
  int regAddr, wrData;
  char dlogMsg[256];

  // Loop on all resources.
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    int slot = rItr.getSlotId();

    // Push resource into the context.
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());

    //=================================
    // Use SP-D to force HIGH/LOW
    //=================================
    if (TxUseDrivePath) {
      // Setup Tx Drive path
      regAddr = PAT::PE_CH_DA_PATH_CTL;
      wrData  = PAT::PE_CH_DA_PATH_CTL_SP_D_WE                    |
                (0x0<<PAT::PE_CH_DA_PATH_CTL_SP_D_OFFSET)         |
                PAT::PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE              |
                (0x0<<PAT::PE_CH_DA_PATH_CTL_SEL_DIAG_D_OFFSET)   |
                PAT::PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE            |
                (0x0<<PAT::PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_OFFSET) |
                PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE              |
                (0x0<<PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA_OFFSET);
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04x, wrData=0x%08x",
              slot, regAddr, wrData);
      DIAG_DEBUG("Tx Drive path setup", dlogMsg);

      // Enable Tx Drive path
      regAddr = PAT::PE_CH_EN_PATH_CTL;
      wrData  = PAT::PE_CH_EN_PATH_CTL_SP_EN_WE                   |
                (0x1<<PAT::PE_CH_EN_PATH_CTL_SP_EN_OFFSET)        |
                PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE             |
                (0x0<<PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN_OFFSET)  |
                PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE            |
                (0x0<<PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_OFFSET) |
                PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE              |
                (0x0<<PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN_OFFSET);
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04x, wrData=0x%08x",
              slot, regAddr, wrData);
      DIAG_DEBUG("Tx Drive path enable", dlogMsg);

      // Set Tx C_# path
      regAddr = PAT::PE_CH_CMP_PATH_CTL;
      wrData  = PAT::PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE             |
                (0x0<<PAT::PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_OFFSET)  |
                PAT::PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE                |
                (0x1<<PAT::PE_CH_CMP_PATH_CTL_SEL_CA_SRC_OFFSET)     |
                PAT::PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE            |
                (0x0<<PAT::PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_OFFSET) |
                PAT::PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE                |
                (0x0<<PAT::PE_CH_CMP_PATH_CTL_SEL_ALT_CA_OFFSET);
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04x, wrData=0x%08x",
              slot, regAddr, wrData);
      DIAG_DEBUG("Tx Compare path setup", dlogMsg);
    }

    //=================================
    // Use SP-CA to force HIGH/LOW
    //=================================
    else {
      regAddr = PAT::PE_CH_CMP_PATH_CTL;
      wrData  = PAT::PE_CH_CMP_PATH_CTL_SP_CA_WE                     |
                (0x0<<PAT::PE_CH_CMP_PATH_CTL_SP_CA_OFFSET)          |
                PAT::PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE           |
                (0x0<<PAT::PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_OFFSET)|
                PAT::PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE               |
                (0x0<<PAT::PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_OFFSET)    |
                PAT::PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE                |
                (0x0<<PAT::PE_CH_CMP_PATH_CTL_SEL_CA_SRC_OFFSET)     |
                PAT::PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE                |
                (0x0<<PAT::PE_CH_CMP_PATH_CTL_SEL_ALT_CA_OFFSET)     |
                PAT::PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE            |
                (0x0<<PAT::PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_OFFSET);

      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04x, wrData=0x%08x",
              slot, regAddr, wrData);
      DIAG_DEBUG("Tx Compare path setup", dlogMsg);
    }
  }
}

/************************************************************************
** CPLD: Setup Rx Drive path
*************************************************************************/
void CpldSetupRxPath(const utl_IPinML& iPins)
{
  int regAddr, wrData;
  char dlogMsg[256];

  // Loop on all resources.
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    int slot = rItr.getSlotId();

    // Push resource into the context.
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());

    // Set Rx Drive path
    regAddr = PAT::PE_CH_DA_PATH_CTL;
    wrData  = PAT::PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE            |
              (0x1<<PAT::PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_OFFSET) |
              PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE              |
              (0x0<<PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA_OFFSET);

    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04x, wrData=0x%08x",
             slot, regAddr, wrData);
    DIAG_DEBUG("Rx Drive path setup", dlogMsg);

    // Set Rx Drive enable path
    regAddr = PAT::PE_CH_EN_PATH_CTL;
    wrData  = PAT::PE_CH_EN_PATH_CTL_SP_EN_WE                   |
              (0x1<<PAT::PE_CH_EN_PATH_CTL_SP_EN_OFFSET)        |
              PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE             |
              (0x0<<PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN_OFFSET)  |
              PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE            |
              (0x0<<PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_OFFSET) |
              PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE              |
              (0x0<< PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN_OFFSET);

    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04x, wrData=0x%08x",
             slot, regAddr, wrData);
    DIAG_DEBUG("Rx Drive path enbale", dlogMsg);
  }
}


/************************************************************************
** CPLD: Force Tx HIGH/LOW
*************************************************************************/
void CpldForceTxPins(const utl_IPinML& iPins, int forceVal, bool TxUseDrivePath)
{
  int regAddr, wrData;
  char dlogMsg[256];

  // Loop on all resources.
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    int slot = rItr.getSlotId();

    // Push resource into the context.
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());

    //=================================
    // Use SP-D to force HIGH/LOW
    //=================================
    if (TxUseDrivePath) {
      regAddr = PAT::PE_CH_DA_PATH_CTL;
      wrData  = PAT::PE_CH_DA_PATH_CTL_SP_D_WE |
                (forceVal<<PAT::PE_CH_DA_PATH_CTL_SP_D_OFFSET);
    }

    //=================================
    // Use SP-CA to force HIGH/LOW
    //=================================
    else {
      regAddr = PAT::PE_CH_CMP_PATH_CTL;
      wrData  = PAT::PE_CH_CMP_PATH_CTL_SP_CA_WE |
                (forceVal<<PAT::PE_CH_CMP_PATH_CTL_SP_CA_OFFSET);

    }

    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04x, wrData=0x%08x",
             slot, regAddr, wrData);

    if (forceVal == 0) {
      DIAG_DEBUG("Tx force LOW", dlogMsg);
    } else {
      DIAG_DEBUG("Tx force HIGH", dlogMsg);
    }
  }
}

/************************************************************************
** CPLD: disable path
*************************************************************************/
void CpldDisablePath(const utl_IPinML& iPins, bool TxUseDrivePath)
{
  char dlogMsg[256];
  int  regAddr, wrData;

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    int slot = rItr.getSlotId();

    // Push resource into the context.
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());

    // Disable Tx Drive path
    if (TxUseDrivePath) {
      regAddr = PAT::PE_CH_EN_PATH_CTL;
      wrData  = PAT::PE_CH_EN_PATH_CTL_SP_EN_WE                   |
                (0x0<<PAT::PE_CH_EN_PATH_CTL_SP_EN_OFFSET)        |
                PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE             |
                (0x0<<PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN_OFFSET)  |
                PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE            |
                (0x0<<PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_OFFSET) |
                PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE              |
                (0x0<<PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN_OFFSET);
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04x, "
              "wrData=0x%08x", slot, regAddr, wrData);
      DIAG_DEBUG("Tx Drive path disable", dlogMsg);
    }

    // Disable Rx Drive path
    regAddr = PAT::PE_CH_EN_PATH_CTL;
    wrData  = PAT::PE_CH_EN_PATH_CTL_SP_EN_WE                   |
              (0x0<<PAT::PE_CH_EN_PATH_CTL_SP_EN_OFFSET)        |
              PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE             |
              (0x0<<PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN_OFFSET)  |
              PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE            |
              (0x0<<PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_OFFSET) |
              PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE              |
              (0x0<<PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN_OFFSET);
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04x, wrData=0x%08x",
            slot, regAddr, wrData);
    DIAG_DEBUG("Rx Drive path disable", dlogMsg);

    // Disable loopback mode
    regAddr = PAT::CPLD_CTL;
    wrData = (PAT::CPLD_CTL_DIAG_MODE_EN_WE            |
              (0x0<<PAT::CPLD_CTL_DIAG_MODE_EN_OFFSET) |
              PAT::CPLD_CTL_WR_LVL_EN_WE               |
              (0x0<<PAT::CPLD_CTL_WR_LVL_EN_OFFSET)    |
              PAT::CPLD_CTL_CA_TRAIN_EN_WE             |
              (0x0<<PAT::CPLD_CTL_CA_TRAIN_EN_OFFSET)  |
              PAT::CPLD_CTL_CA_DQ_MAP_SEL_WE           |
              (0x0<<PAT::CPLD_CTL_CA_DQ_MAP_SEL_OFFSET));
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04x, wrData=0x%08x",
            slot, regAddr, wrData);
    DIAG_DEBUG("Disable loopback mode", dlogMsg);
  }
}


/************************************************************************
** CPLD: Measure Receive pins
*************************************************************************/
bool CpldCheckRxPins(const utl_IPinML& iPins, int mode, int expVal)
{
  bool status=true;
  int  regAddr = PAT::PE_CH_FLG_STAT;
  int  rdData[TornadoDcvUtil::MPT_MAX_PINS_PER_SLOT], measData;
  char dlogMsg[256];

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());

  PinGroupFilter filtGrpBy1(iPins, 1);
  utl_IPinML pinGrpBy1(filtGrpBy1.PinMLGroup());
  Resource rsrcBy1(pinGrpBy1.GetFilteredTesterBusResource());

  //==============================
  // Read Receive data
  //==============================
  for(RsrcItemIter rItr(rsrcBy1); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());

    int slot   = rItr.getSlotId();
    int chNum  = rItr.getInstrRelativeId();
    int peNum  = chNum / 12;

    rdData[chNum] = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04x, "
            "rdData=0x%08x. PE%d: Ch=%-2d", slot, regAddr,
            rdData[chNum], peNum,chNum);
    DIAG_DEBUG("Rx received data", dlogMsg);
  }

  //==============================
  // dlog
  //==============================
  int TxChs = 0;
  int RxChsPerTx = 0;

  if (mode == 1) {
    TxChs      = MODE1_TX_CHS;
    RxChsPerTx = MODE1_RX_CHS_PER_TX;
  } else if (mode == 2) {
    TxChs      = MODE2_TX_CHS;
    RxChsPerTx = MODE2_RX_CHS_PER_TX;
  } else if (mode == 3) {
    TxChs      = MODE3_TX_CHS;
    RxChsPerTx = MODE3_RX_CHS_PER_TX;
  }

  for(RsrcItemIter rItr(rsrcBy1); !rItr.atEnd(); ++rItr)
  {
    int slot   = rItr.getSlotId();
    int chNum  = rItr.getInstrRelativeId();

    for (int i=0; i<TxChs; i++)
    {
      for (int j=0; j<RxChsPerTx; j++)
      {
        int RxChToLog = 0;
        string TxName;
        string RxName;

        if (mode == 1) {
          RxChToLog = Mode1Table[i].RxCh[j];
          TxName    = Mode1Table[i].TxPinName;
          RxName    = Mode1Table[i].RxPinName[j];
        } else if (mode == 2) {
          RxChToLog = Mode2Table[i].RxCh[j];
          TxName    = Mode2Table[i].TxPinName;
          RxName    = Mode2Table[i].RxPinName[j];
        } else if (mode == 3) {
          RxChToLog = Mode3Table[i].RxCh[j];
          TxName    = Mode3Table[i].TxPinName;
          RxName    = Mode3Table[i].RxPinName[j];
        }

        if (chNum == RxChToLog)
        {
          measData = (rdData[chNum] & PAT::PE_CH_FLG_STAT_RAW_CA) >>
                      PAT::PE_CH_FLG_STAT_RAW_CA_OFFSET;

          if (isSim()) {
            measData = expVal;
          }

          snprintf(dlogMsg, sizeof(dlogMsg), "Mode %d: %s -> %s",
                    mode, TxName.c_str(), RxName.c_str());

          status &= DCV::GenericDlog::DLog(-1, dlogMsg, measData,
                    expVal, expVal, U_HEX32, "", slot, chNum);
        }
      }
    }
  }

  return status;
}


/************************************************************************
** Test CPLD Mode 1/2/3
*************************************************************************/
bool TestCpldAllModes(const utl_IPinML& iPins, int mode)
{
  bool status=false;
  int  forceVal, TxChs, RxChsPerTx;

  if (mode == 1) {
    TxChs      = MODE1_TX_CHS;
    RxChsPerTx = MODE1_RX_CHS_PER_TX;
  } else if (mode == 2) {
    TxChs      = MODE2_TX_CHS;
    RxChsPerTx = MODE2_RX_CHS_PER_TX;
  } else if (mode == 3) {
    TxChs      = MODE3_TX_CHS;
    RxChsPerTx = MODE3_RX_CHS_PER_TX;
  }

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  for (SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
  {
      PinML tmpSlotPins;
      utl_IPinML slotPins;

      for (LTXC::PortRsrcIter pItr(*segItr); !pItr.atEnd(); ++pItr)
      {
	  Core::Resource const &portRsrcs(pItr.getRsrcId());  //Get ALL resources in port

	  for (Core::RsrcItemIter rItr(portRsrcs); !rItr.atEnd(); ++rItr)
	  {
	      Core::ResourceItem const &rsrcItem(rItr.getFirstResourceItem());

	      utl_PinSRec const & tmpPinRec = utl_PinSRec::Lookup(rsrcItem);
	      int tmpPgid = tmpPinRec.GetPgid();
	      UTL::PinML const & tmpPinML = UTL_GetPinMLFromPgid(tmpPgid);

	      tmpSlotPins += tmpPinML;

	      if (verbose)
	      {
		  int slot = rItr.getSlotId();
		  int chNum = rItr.getInstrRelativeId();
		  printf("Adding slot %d, pin %d\n", slot, chNum);
	      }
	  }
      }
    
      slotPins = UTL_GetInternalPinML(tmpSlotPins);

    //-----------------------------
    // Get all Tx pins
    //-----------------------------
    PinML      TxAll_PinML;
    utl_IPinML TxAll_TestPins;

    for (int i=0; i<TxChs; i++)
    {
      int TxChToTest = 0;

      if (mode == 1) {
        TxChToTest = Mode1Table[i].TxCh;
      } else if (mode == 2) {
        TxChToTest = Mode2Table[i].TxCh;
      } else if (mode == 3) {
        TxChToTest = Mode3Table[i].TxCh;
      }

	  //      PinGroupFilter filtTxModes(slotPins, TornadoDcvUtil::MPT_MAX_PINS_PER_SLOT, TxChToTest);
      PinGroupFilter filtTxModes(slotPins, TornadoDcvUtil::MPT_MAX_PINS_PER_SLOT, TxChToTest);
      utl_IPinML TxAll_IPinML(filtTxModes.PinMLGroup());
      if (!(TxAll_IPinML.GetNumPins())) {
        continue; // skip unselected pins
      }

	  if (verbose) {
	      printf("adding TX channel %d\n", TxChToTest);
	  }

      // Transfer IPinML to PinML
      TxAll_PinML += UTL_GetPinMLFromPgid(TxAll_IPinML.GetPgid());
    }

    // Transfer PinML to IPinML
    TxAll_TestPins = UTL_GetInternalPinML(TxAll_PinML);
    int TxNumPinsModes = TxAll_TestPins.GetNumPins();
    if (!TxNumPinsModes) {
      continue; // no pins selected
    }

    if (verbose) {
      printf("Total Num Of Tx Pins = %d\n", TxNumPinsModes);
    }

    //-----------------------------
    // Get all Rx pins
    //-----------------------------
    PinML      RxAll_PinML;
    utl_IPinML RxAll_TestPins;

    for (int i=0; i<TxChs; i++)
    {
      for (int j=0; j<RxChsPerTx; j++)
      {
        int RxChToTest = 0;

        if (mode == 1) {
          RxChToTest = Mode1Table[i].RxCh[j];
        } else if (mode == 2) {
          RxChToTest = Mode2Table[i].RxCh[j];
        } else if (mode == 3) {
          RxChToTest = Mode3Table[i].RxCh[j];
        }

        PinGroupFilter filtRxModes(slotPins, TornadoDcvUtil::MPT_MAX_PINS_PER_SLOT, RxChToTest);
	      //        PinGroupFilter filtRxModes(slotPins, TornadoDcvUtil::MPT_MAX_PINS_PER_SLOT, RxChToTest);
        utl_IPinML RxAll_IPinML = filtRxModes.PinMLGroup();
        if (!(RxAll_IPinML.GetNumPins())) {
          continue; // skip unselected pins
        }

	      if (verbose) {
		  printf("adding RX channel %d\n", RxChToTest);
	      }

        // Transfer IPinML to PinML
        RxAll_PinML += UTL_GetPinMLFromPgid(RxAll_IPinML.GetPgid());
      }
    }

    // Transfer PinML to IPinML
    RxAll_TestPins = UTL_GetInternalPinML(RxAll_PinML);
    int RxNumPinsModes = RxAll_TestPins.GetNumPins();
    if (!RxNumPinsModes) {
      continue; // no pins selected
    }
    if (verbose) {
      printf("Total Num Of Rx Pins = %d\n", RxNumPinsModes);
    }

    //-----------------------------
    // Setup Mode/Tx/Rx path
    //-----------------------------
    CpldSetupLoopbackMode(slotPins, mode);    //Setup Mode
    CpldSetupTxPath(TxAll_TestPins, false);   //Setup Tx path
    CpldSetupRxPath(RxAll_TestPins);          //Setup Rx path

    //-----------------------------
    // Test: All Tx pins HIGH
    //-----------------------------
    forceVal = 1;
    CpldForceTxPins(TxAll_TestPins, forceVal, false);
    TIME.Wait(100e-6);
    status &= CpldCheckRxPins(RxAll_TestPins, mode, forceVal);

    //-----------------------------
    // Test: All Tx pins LOW
    //-----------------------------
    forceVal = 0;
    CpldForceTxPins(TxAll_TestPins, forceVal, false);
    TIME.Wait(100e-6);
    status &= CpldCheckRxPins(RxAll_TestPins, mode, forceVal);

    //-----------------------------
    // Test: One Tx pin HIGH
    //-----------------------------
    for (int i=0; i<TxChs; i++)
    {
      utl_IPinML pinTx;
      int TxChToTest = 0;

      // Get Tx pin
      if (mode == 1) {
        TxChToTest = Mode1Table[i].TxCh;
      } else if (mode == 2) {
        TxChToTest = Mode2Table[i].TxCh;
      } else if (mode == 3) {
        TxChToTest = Mode3Table[i].TxCh;
      }

      PinGroupFilter filtTx(slotPins, TornadoDcvUtil::MPT_MAX_PINS_PER_SLOT, TxChToTest);
      pinTx = filtTx.PinMLGroup();
      if (!(pinTx.GetNumPins())) {
        continue; // skip unselected pins
      }
      if (verbose) {
        printf("Total Num Of Tx Pins = %d\n", pinTx.GetNumPins());
      }

      // Get Rx pins
      PinML      RxPinML;
      utl_IPinML RxTestPins;
      bool PinAlreadyTested[TxChs][RxChsPerTx];
      for (int k=0; k<TxChs; k++) {
        for (int j=0; j<RxChsPerTx; j++) {
          PinAlreadyTested[k][j] = false;
        }
      }

      for (int j=0; j<RxChsPerTx; j++)
      {
        int RxChToTest = 0;
        PinAlreadyTested[i][j] = true;

        if (mode == 1) {
          RxChToTest = Mode1Table[i].RxCh[j];
        } else if (mode == 2) {
          RxChToTest = Mode2Table[i].RxCh[j];
        } else if (mode == 3) {
          RxChToTest = Mode3Table[i].RxCh[j];
        }

        PinGroupFilter filtRx(slotPins, TornadoDcvUtil::MPT_MAX_PINS_PER_SLOT, RxChToTest);
        utl_IPinML RxIPinML = filtRx.PinMLGroup();
        RxPinML += UTL_GetPinMLFromPgid(RxIPinML.GetPgid());
      }

      // Transfer PinML to IPinML
      RxTestPins = UTL_GetInternalPinML(RxPinML);
      if (verbose) {
        printf("Total Num Of Rx Pins = %d\n", RxTestPins.GetNumPins());
      }

      // Check Rx pins
      forceVal = 1;
      CpldForceTxPins(pinTx, forceVal, false);
      TIME.Wait(100e-6);
      status &= CpldCheckRxPins(RxTestPins, mode, forceVal);

      // Check other Rx pins (should be LOW)
      PinML RxOtherPinML;
      utl_IPinML RxOtherTestPins;

      for (int i=0; i<TxChs; i++)
      {
        for (int j=0; j<RxChsPerTx; j++)
        {
          int RxChToTest = 0;
          if (PinAlreadyTested[i][j] != true)
          {
            if (mode == 1) {
              RxChToTest = Mode1Table[i].RxCh[j];
            } else if (mode == 2) {
              RxChToTest = Mode2Table[i].RxCh[j];
            } else if (mode == 3) {
              RxChToTest = Mode3Table[i].RxCh[j];
            }

            PinGroupFilter filtOtherRx(slotPins, TornadoDcvUtil::MPT_MAX_PINS_PER_SLOT, RxChToTest);
            utl_IPinML RxOtherIPinML = filtOtherRx.PinMLGroup();
            RxOtherPinML += UTL_GetPinMLFromPgid(RxOtherIPinML.GetPgid());
          }
        }
      }

      // Transfer PinML to IPinML
      RxOtherTestPins = UTL_GetInternalPinML(RxOtherPinML);
      if (verbose) {
        printf("Total Num Of Rx Pins = %d\n", RxOtherTestPins.GetNumPins());
      }

      // Check other pins
      status &= CpldCheckRxPins(RxOtherTestPins, mode, forceVal=0);

      // Force the single Tx pin back to HIGH
      CpldForceTxPins(pinTx, forceVal=0, false);
      TIME.Wait(100e-6);
    }

    // Disable the path
    CpldDisablePath(slotPins, false);
  }  //segment iterator

  return status;
}

/************************************************************************
** Test the connections between CPLD and PE
*************************************************************************/
bool TestCpldToPe(const utl_IPinML& iPins)
{
  bool status=true;
  double vLow, vHigh;
  int mode;

  // Set Level
  BasicTest.SetLevels(iPins, vLow=0.0, vHigh=1.0);

  // Test CPLD mode 1
  status &= TestCpldAllModes(iPins, mode=1);

  // Test CPLD mode 2
  status &= TestCpldAllModes(iPins, mode=2);

  // Test CPLD mode 3
  status &= TestCpldAllModes(iPins, mode=3);

  return status;
}

/************************************************************************
 * PE Internal Voltages Test
 ************************************************************************/
namespace {
  struct PeIntVoltInfo {
    string voltageName;          // voltage name
    const int voltChannel;       // voltage channel (0-31)
    double    voltageExpt;       // expected voltage
    double    voltLoLimit;       // low limit voltage
    double    voltHiLimit;       // high limit voltage
    bool      quickTest;
  };


  PeIntVoltInfo peIntVolt[] =
  {
    {
      /* name       */ "L-Gnd",
      /* channel    */ 0,
      /* expected   */ 0.0,
      /* loLimit    */ -0.1,
      /* hiLimit    */  0.25,
      /* quicktest? */ true,
    },
    {
      /* name       */ "F-Gnd",
      /* channel    */ 1,
      /* expected   */ 0.0,
      /* loLimit    */ -0.05,
      /* hiLimit    */ 0.05,
      /* quicktest? */ false,
    },
    {
      /* name       */ "S-Gnd",
      /* channel    */ 2,
      /* expected   */ 0.0,
      /* loLimit    */ -0.05,
      /* hiLimit    */ 0.05,
      /* quicktest? */ false,
    },
    {
      /* name       */ "Tj",
      /* channel    */ 3,
      /* expected   */ 1.9,
      /* loLimit    */ 1.3,
      /* hiLimit    */ 2.4,
      /* quicktest? */ true,
    },
    {
      /* name       */ "Ref-Gnd",
      /* channel    */ 4,
      /* expected   */ 0.0,
      /* loLimit    */ -0.1,
      /* hiLimit    */ 0.1,
      /* quicktest? */ true,
    },
    {
      /* name       */ "F0",
      /* channel    */ 8,
      /* expected   */ 0.0,
      /* loLimit    */ -0.25,
      /* hiLimit    */ +0.25,
      /* quicktest? */ false,
    },
    {
      /* name       */ "F1",
      /* channel    */ 9,
      /* expected   */ 1.0,
      /* loLimit    */ 0.75,
      /* hiLimit    */ 1.25,
      /* quicktest? */ false,
    },
    {
      /* name       */ "VTT",
      /* channel    */ 10,
      /* expected   */ 1.0,
      /* loLimit    */ -5.0,
      /* hiLimit    */ +5.0,
      /* quicktest? */ false,
    },
    {
      /* name       */ "F2",
      /* channel    */ 11,
      /* expected   */ 0.5,
      /* loLimit    */ 0.25,
      /* hiLimit    */ 0.75,
      /* quicktest? */ false,
    },
    {
      /* name       */ "Clamp-P",
      /* channel    */ 12,
      /* expected   */ 2.5,
      /* loLimit    */ 2.0,
      /* hiLimit    */ 3.0,
      /* quicktest? */ false,
    },
    {
      /* name       */ "Clamp-N",
      /* channel    */ 13,
      /* expected   */ -0.5,
      /* loLimit    */ -1.0,
      /* hiLimit    */  0.0,
      /* quicktest? */ false,
    },
    {
      /* name       */ "T-Min",
      /* channel    */ 14,
      /* expected   */ 1.3,
      /* loLimit    */ 1.1,
      /* hiLimit    */ 1.5,
      /* quicktest? */ false,
    },
    {
      /* name       */ "T-Max",
      /* channel    */ 15,
      /* expected   */ 0.5,
      /* loLimit    */ 0.3,
      /* hiLimit    */ 0.7,
      /* quicktest? */ false,
    },
    {
      /* name       */ "Int-EF",
      /* channel    */ 16,
      /* expected   */ 0.5,
      /* loLimit    */ 0.25,
      /* hiLimit    */ 0.75,
      /* quicktest? */ false,
    },
    {
      /* name       */ "Int-ES",
      /* channel    */ 17,
      /* expected   */ 0.5,
      /* loLimit    */ 0.25,
      /* hiLimit    */ 0.75,
      /* quicktest? */ false,
    },
    {
      /* name       */ "DAC-Test-1",
      /* channel    */ 18,
      /* expected   */ 0.5,
      /* loLimit    */ 0.3,
      /* hiLimit    */ 0.7,
      /* quicktest? */ false,
    },
    {
      /* name       */ "PMU",
      /* channel    */ 19,
      /* expected   */ 0.0,
      /* loLimit    */ -0.25,
      /* hiLimit    */ 0.25,
      /* quicktest? */ false,
    },
    {
      /* name       */ "PMU-FB",
      /* channel    */ 20,
      /* expected   */ 0.0,
      /* loLimit    */ -0.25,
      /* hiLimit    */ 0.25,
      /* quicktest? */ false,
    },
    {
      /* name       */ "PMU-Out",
      /* channel    */ 21,
      /* expected   */ 0.0,
      /* loLimit    */ -0.25,
      /* hiLimit    */ 0.25,
      /* quicktest? */ false,
    },
    {
      /* name       */ "V-Ref",
      /* channel    */ 22,
      /* expected   */ 1.5,
      /* loLimit    */ 1.0,
      /* hiLimit    */ 2.0,
      /* quicktest? */ true,
    },
    {
      /* name       */ "An-V-Ref",
      /* channel    */ 23,
      /* expected   */ 1.0,
      /* loLimit    */ 0.5,
      /* hiLimit    */ 1.5,
      /* quicktest? */ true,
    },
    {
      /* name       */ "DAC-Test-0",
      /* channel    */ 24,
      /* expected   */ 0.5,
      /* loLimit    */ 0.0,
      /* hiLimit    */ 1.0,
      /* quicktest? */ false,
    },
    {
      /* name       */ "AN_IN",
      /* channel    */ 26,
      /* expected   */ 1.5,
      /* loLimit    */ 1.0,
      /* hiLimit    */ 2.0,
      /* quicktest? */ true,
    },
    {
      /* name       */ "DG",
      /* channel    */ 27,
      /* expected   */ 0.0,
      /* loLimit    */ -0.1,
      /* hiLimit    */  0.1,
      /* quicktest? */ true,
    },
    {
      /* name       */ "VEE",
      /* channel    */ 28,
      /* expected   */ -1.5,
      /* loLimit    */ -1.6,
      /* hiLimit    */ -1.3,
      /* quicktest? */ true,
    },
    {
      /* name       */ "VDD",
      /* channel    */ 29,
      /* expected   */ 1.8,
      /* loLimit    */ 1.4,
      /* hiLimit    */ 2.0,
      /* quicktest? */ true,
    },
    {
      /* name       */ "VCC",
      /* channel    */ 30,
      /* expected   */ 4.4,
      /* loLimit    */ 4.2,
      /* hiLimit    */ 4.6,
      /* quicktest? */ true,
    },
    {
      /* name       */ "Central-Diag",
      /* channel    */ 31,
      /* expected   */ 1.9,
      /* loLimit    */ 0.5,
      /* hiLimit    */ 3.0,
      /* quicktest? */ true,
    },
  };
  size_t PeIntVoltSize = sizeof(peIntVolt)/sizeof(peIntVolt[0]);

  int RegToSave[] =
  {
    PE_CEN_FN_DLY_DAC_CTL,
    PE_CH_CMP_PATH_CTL,
    ADC_MEAS_STIME,
    PE_CH_ICLAMP_DPC_CTL,
    PE_CEN_PWR_CTL,
    PE_CEN_MON_CTL,
    PE_CEN_PWR_DN1,
    PE_CH_PWR_DN1,
    CAL_LOAD_CTL,
    CAL_SWITCH_CTL,
    PE_CH_LVL_SEL_PMU_CTL,
  };
  size_t RegToSaveSize = sizeof(RegToSave)/sizeof(RegToSave[0]);
}

/************************************************************************
 * Save Original Register Values
 ************************************************************************/
void PeIntVoltSaveOrigVal(const utl_IPinML& iPins)
{
  char strMsg[256];
  RegInfo_t RegSaveInfo;

  // Clear vector
  RegInfo.clear();

  // Get HW context
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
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

      if (PeIntVolt.verbose) {
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, rd=0x%08X",
                 slot, regAddr, rdData);
        string s = SSTR(regAddr);
        printf("%s\n", strMsg);
      }
    }
  }
}

/************************************************************************
 * Restore the Original Register Values
 ************************************************************************/
void PeIntVoltRestoreOrigVal(const utl_IPinML& iPins)
{
  char strMsg[256];
  vector<RegInfo_t>::iterator it;

  // Get HW context
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    for (it=RegInfo.begin(); it<RegInfo.end(); it++)
    {
      int regAddr = it->regAddr;
      int regVal  = it->regVal;

      if (regAddr == PE_CEN_FN_DLY_DAC_CTL) {
        regVal |= PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON_WE |
                  PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX_WE  |
                  PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_WE  |
                  PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN_WE  |
                  PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC_WE;
      }

      else if (regAddr == PE_CH_CMP_PATH_CTL) {
        regVal |= PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE       |
                  PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE  |
                  PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE       |
                  PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE    |
                  PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE        |
                  PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE        |
                  PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE   |
                  PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE       |
                  PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE       |
                  PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE        |
                  PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE     |
                  PE_CH_CMP_PATH_CTL_SEL_CA_WE            |
                  PE_CH_CMP_PATH_CTL_SP_CA_WE;
      }

      else if (regAddr == PE_CH_ICLAMP_DPC_CTL) {
        regVal |= PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_WE |
                  PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_WE |
                  PE_CH_ICLAMP_DPC_CTL_DPC_FL_WE    |
                  PE_CH_ICLAMP_DPC_CTL_DPC_RS_WE    |
                  PE_CH_ICLAMP_DPC_CTL_ICLMP_WE;
      }

      else if (regAddr == PE_CEN_PWR_CTL) {
        regVal |= PE_CEN_PWR_CTL_R_CK_TERM_WE     |
                  PE_CEN_PWR_CTL_IO_ON_WE         |
                  PE_CEN_PWR_CTL_ALT_T_CK_TERM_WE |
                  PE_CEN_PWR_CTL_CEN_BIAS_ON_WE   |
                  PE_CEN_PWR_CTL_PLL_T_MAX_ON_WE  |
                  PE_CEN_PWR_CTL_PLL_T_MIN_ON_WE  |
                  PE_CEN_PWR_CTL_T_CK_TERM_WE     |
                  PE_CEN_PWR_CTL_AL_PU_WE;
      }

      else if (regAddr == PE_CEN_MON_CTL) {
        regVal |= PE_CEN_MON_CTL_AUX_MON_BP_WE      |
                  PE_CEN_MON_CTL_AUX_MON_ON_WE      |
                  PE_CEN_MON_CTL_CON_INT_EF_EF_WE   |
                  PE_CEN_MON_CTL_SEL_AUX_MON_WE     |
                  PE_CEN_MON_CTL_AUX_MON_OE_WE      |
                  PE_CEN_MON_CTL_MON_BP_WE          |
                  PE_CEN_MON_CTL_MON_ON_WE          |
                  PE_CEN_MON_CTL_CON_INT_ES_ES_WE   |
                  PE_CEN_MON_CTL_SEL_MON_WE         |
                  PE_CEN_MON_CTL_MON_OE_WE;

      }

      else if (regAddr == PE_CEN_PWR_DN1) {
        regVal |= PE_CEN_PWR_DN1_UNUSED4_WE      |
                  PE_CEN_PWR_DN1_SEL_OT_TH_WE    |
                  PE_CEN_PWR_DN1_UNUSED3_WE      |
                  PE_CEN_PWR_DN1_SP_CEN_RST_WE   |
                  PE_CEN_PWR_DN1_CEN_TJ_ON_WE    |
                  PE_CEN_PWR_DN1_UNUSED2_WE      |
                  PE_CEN_PWR_DN1_V_REF_ON_WE     |
                  PE_CEN_PWR_DN1_UNUSED1_WE;
      }

      else if (regAddr == PE_CH_PWR_DN1) {
        regVal |= PE_CH_PWR_DN1_TJ_ON_WE         |
                  PE_CH_PWR_DN1_MI_ILC_ON_WE     |
                  PE_CH_PWR_DN1_ILC_ON_WE        |
                  PE_CH_PWR_DN1_S_GND_ON_WE      |
                  PE_CH_PWR_DN1_F_GND_ON_WE      |
                  PE_CH_PWR_DN1_F2_LVL_ON_WE     |
                  PE_CH_PWR_DN1_CLMP_LVL_ON_WE   |
                  PE_CH_PWR_DN1_VTT_LVL_ON_WE    |
                  PE_CH_PWR_DN1_F1_LVL_ON_WE     |
                  PE_CH_PWR_DN1_F0_LVL_ON_WE     |
                  PE_CH_PWR_DN1_MI_FI_ICI_ON_WE  |
                  PE_CH_PWR_DN1_ICL_ON_WE        |
                  PE_CH_PWR_DN1_PMU_ON_WE        |
                  PE_CH_PWR_DN1_DRV_ON_WE        |
                  PE_CH_PWR_DN1_CH_BIAS_ON_WE    |
                  PE_CH_PWR_DN1_DAC_CEN_ON_WE;
      }

      else if (regAddr == CAL_LOAD_CTL) {
        regVal |= CAL_LOAD_CTL_RCAL_40MA_WE      |
                  CAL_LOAD_CTL_RCAL_4MA_WE       |
                  CAL_LOAD_CTL_RCAL_400UA_WE     |
                  CAL_LOAD_CTL_RCAL_40UA_WE      |
                  CAL_LOAD_CTL_RCAL_4UA_WE       |
                  CAL_LOAD_CTL_RCAL_LOAD_SWF_WE  |
                  CAL_LOAD_CTL_RCAL_LOAD_SWS_WE  |
                  CAL_LOAD_CTL_CON_D_AN_IN_WE    |
                  CAL_LOAD_CTL_CON_D_CAL_WE      |
                  CAL_LOAD_CTL_CON_TCAL_LVL_WE;
      }

      else if (regAddr == CAL_SWITCH_CTL) {
        regVal |= CAL_SWITCH_CTL_PE_VREF_DIV_2_WE  |
                  CAL_SWITCH_CTL_PE_G4_WE          |
                  CAL_SWITCH_CTL_PE_G8_WE          |
                  CAL_SWITCH_CTL_CCAL_WE           |
                  CAL_SWITCH_CTL_BD_CHF_WE         |
                  CAL_SWITCH_CTL_BD_CHS_WE;
      }

      else if (regAddr == PE_CH_LVL_SEL_PMU_CTL) {
        regVal |= PE_CH_LVL_SEL_PMU_CTL_IM_WE                |
                  PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_WE       |
                  PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_WE  |
                  PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_WE        |
                  PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE           |
                  PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE;
      }

      reg.write(regAddr, regVal);
      if (PeIntVolt.verbose) {
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, wr=0x%08X",
                 slot, regAddr, regVal);
        printf("%s\n", strMsg);
      }
    }
  }
}

/************************************************************************
 * Test PE Internal Voltages
 ************************************************************************/
bool TestPeIntVoltages(const utl_IPinML& iPins)
{
  bool status=true;
  char dlogMsg[256];
  int  slot, chNum;
  int  regAddr, wrData, rdData;

  // Get HW context
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());

  // Get resources
  Resource thisSlotRsrc;
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  //==================================
  // Measurement Setup
  //==================================

  // Program F0=0.0V, F1=1.0V, F2=0.5V
  BasicTest.SetLevels(iPins, 0.0, 1.0);

  // Program DAC to 0.5V
  BasicTest.SetDAC(iPins, 0.5);

  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    slot = rItr.getSlotId();

    // Program Fine Delay DAC Control
    reg.write(PAT::PE_CEN_FN_DLY_DAC_CTL, 0xFFFF8ABC);

    // Program Comparator A Path Control
    reg.write(PAT::PE_CH_CMP_PATH_CTL,  0xFFFF089A);

    // Program delay of ADC measure settling time
    regAddr = PAT::ADC_MEAS_STIME;
    wrData  = 0x0DAC; // 35us delay
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Program ADC measure delay", dlogMsg);

    // Program Current Clamp to half of Imax
    regAddr = PAT::PE_CH_ICLAMP_DPC_CTL;
    wrData  = PAT::PE_CH_ICLAMP_DPC_CTL_ICLMP_WE | 0x7f;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Program ICLAMP", dlogMsg);

    // Enable IO-On and Central-Bias-On
    regAddr = PAT::PE_CEN_PWR_CTL;
    wrData  = PAT::PE_CEN_PWR_CTL_IO_ON_WE       |
              PAT::PE_CEN_PWR_CTL_IO_ON          |
              PAT::PE_CEN_PWR_CTL_CEN_BIAS_ON_WE |
              PAT::PE_CEN_PWR_CTL_CEN_BIAS_ON;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Enable Io-On, Central-Bias-On", dlogMsg);

    // Disable Aux Monitor power and connect Aux Monitor Bypass switches
    regAddr =  PAT::PE_CEN_MON_CTL;
    wrData  =  PAT::PE_CEN_MON_CTL_AUX_MON_ON_WE  |
               PAT::PE_CEN_MON_CTL_AUX_MON_ON;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Enable Aux-Mon-On", dlogMsg);

    // Enable V-REF-ON
    regAddr = PAT::PE_CEN_PWR_DN1;
    wrData  = PAT::PE_CEN_PWR_DN1_V_REF_ON_WE |
              PAT::PE_CEN_PWR_DN1_V_REF_ON;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Enable V-Ref-On", dlogMsg);

    // Set Channel Power Down Option1
    regAddr = PAT::PE_CH_PWR_DN1;
    wrData  = PAT::PE_CH_PWR_DN1_S_GND_ON_WE     |
              PAT::PE_CH_PWR_DN1_S_GND_ON        |
              PAT::PE_CH_PWR_DN1_F_GND_ON_WE     |
              PAT::PE_CH_PWR_DN1_F_GND_ON        |
              PAT::PE_CH_PWR_DN1_F2_LVL_ON_WE    |
              PAT::PE_CH_PWR_DN1_F2_LVL_ON       |
              PAT::PE_CH_PWR_DN1_CLMP_LVL_ON_WE  |
              PAT::PE_CH_PWR_DN1_CLMP_LVL_ON     |
              PAT::PE_CH_PWR_DN1_VTT_LVL_ON_WE   |
              PAT::PE_CH_PWR_DN1_VTT_LVL_ON      |
              PAT::PE_CH_PWR_DN1_F1_LVL_ON_WE    |
              PAT::PE_CH_PWR_DN1_F1_LVL_ON       |
              PAT::PE_CH_PWR_DN1_F0_LVL_ON_WE    |
              PAT::PE_CH_PWR_DN1_F0_LVL_ON       |
              PAT::PE_CH_PWR_DN1_MI_FI_ICI_ON_WE |
              PAT::PE_CH_PWR_DN1_MI_FI_ICI_ON    |
              PAT::PE_CH_PWR_DN1_PMU_ON_WE       |
              PAT::PE_CH_PWR_DN1_PMU_ON          |
              PAT::PE_CH_PWR_DN1_CH_BIAS_ON_WE   |
              PAT::PE_CH_PWR_DN1_CH_BIAS_ON      |
              PAT::PE_CH_PWR_DN1_DAC_CEN_ON_WE   |
              PAT::PE_CH_PWR_DN1_DAC_CEN_ON;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Set Channel Power Down Option1", dlogMsg);

    // Connect BD_CAL_HS to DAC and disconnect AN_IN,
    // connect RCAL_HF_4uA and RCAL_HS_4uA
    regAddr = PAT::CAL_LOAD_CTL;
    wrData  = PAT::CAL_LOAD_CTL_RCAL_4UA_WE                |
              (0x1<< PAT::CAL_LOAD_CTL_RCAL_HF_4UA_OFFSET) |
              (0x1<< PAT::CAL_LOAD_CTL_RCAL_HS_4UA_OFFSET) |
              PAT::CAL_LOAD_CTL_CON_D_AN_IN_WE             |
              (0x0<< PAT::CAL_LOAD_CTL_CON_D_AN_IN_OFFSET) |
              PAT::CAL_LOAD_CTL_CON_D_CAL_WE               |
              (0x1<< PAT::CAL_LOAD_CTL_CON_D_CAL_OFFSET);
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Connect AN_IN, BD_CAL_HS, 4uA", dlogMsg);

    // Connect PE Monitor output to instrument amplifier,
    // connect Board CAL_HF/CAL_HS to PE CAL_HF/CAL_HS.
    regAddr = PAT::CAL_SWITCH_CTL;
    wrData  = PAT::CAL_SWITCH_CTL_CCAL_WE                |
              (0x0 << PAT::CAL_SWITCH_CTL_CCAL_OFFSET)   |
              PAT::CAL_SWITCH_CTL_BD_CHF_WE              |
              (0x1 << PAT::CAL_SWITCH_CTL_BD_CHF_OFFSET) |
              PAT::CAL_SWITCH_CTL_BD_CHS_WE              |
              (0x1 << PAT::CAL_SWITCH_CTL_BD_CHS_OFFSET);
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Connect CCAL, BD_CHF, BD_CHS", dlogMsg);
  }
  TIME.Wait(100e-6);

  // Get resources
  PinGroupFilter filtGrpBy1(iPins, MPT_REGFMT_1);
  utl_IPinML pinGrpBy1(filtGrpBy1.PinMLGroup());
  Resource rsrcBy1(pinGrpBy1.GetFilteredTesterBusResource());

  // Loop on all resources.
  for (RsrcItemIter rItr(rsrcBy1); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    slot = rItr.getSlotId();
    chNum  = rItr.getInstrRelativeId();

    // Configure the Sel-VTT mux to make the measurement of VTT: (F0+F1)/2
    regAddr =  PAT::PE_CH_LVL_SEL_PMU_CTL;
    wrData  =  PAT::PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE &
              ~PAT::PE_CH_LVL_SEL_PMU_CTL_SEL_VTT;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Set Sel-VTT to (F0+F1)/2", dlogMsg);

    for (int voltIdx=0; voltIdx<PeIntVoltSize; voltIdx++)
    {
      //====================================
      // Test a few PE voltages
      //====================================
      if ((peIntVolt[voltIdx].quickTest==false) &&
          (PeIntVolt.testAllVolts==false)){
        continue;   // skip to next for loop iteration
      }

      // Select voltage channel
      regAddr =  PAT::PE_CH_DIAG;
      wrData  =  PAT::PE_CH_DIAG_SEL_AD_WE |
                (PAT::PE_CH_DIAG_SEL_AD & peIntVolt[voltIdx].voltChannel);
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
              "wr=0x%08X", slot, chNum, regAddr, wrData);
      DIAG_DEBUG("Select voltage channel", dlogMsg);

      // Select An-Diag and Ref-Gnd
      regAddr = PAT::PE_CH_MON_CTL;
      wrData  = PAT::PE_CH_MON_CTL_SEL_AUX_MON_P_WE |
                PAT::PE_CH_MON_CTL_SEL_AUX_MON_P    |
                PAT::PE_CH_MON_CTL_SEL_AUX_MON_N_WE |
                PAT::PE_CH_MON_CTL_SEL_AUX_MON_N;
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
              "wr=0x%08X", slot, chNum, regAddr, wrData);
      DIAG_DEBUG("Select An-Diag and Ref-Gnd", dlogMsg);

      // Disable Aux Monitor power, connect Aux Monitor Bypass switches
      // and connect Int-EF to E_F, Int-ES to E_S
      regAddr =  PAT::PE_CEN_MON_CTL;
      wrData  =  PAT::PE_CEN_MON_CTL_AUX_MON_OE_WE               |
                 (0x0<<PAT::PE_CEN_MON_CTL_AUX_MON_OE_OFFSET)    |
                 PAT::PE_CEN_MON_CTL_AUX_MON_BP_WE               |
                 PAT::PE_CEN_MON_CTL_AUX_MON_BP                  |
                 PAT::PE_CEN_MON_CTL_CON_INT_ES_ES_WE            |
                 (0x1<<PAT::PE_CEN_MON_CTL_CON_INT_ES_ES_OFFSET) |
                 PAT::PE_CEN_MON_CTL_CON_INT_EF_EF_WE            |
                 (0x1<<PAT::PE_CEN_MON_CTL_CON_INT_EF_EF_OFFSET) |
                 PAT::PE_CEN_MON_CTL_SEL_AUX_MON_WE              |
                 ((chNum%12)<<PAT::PE_CEN_MON_CTL_SEL_AUX_MON_OFFSET);
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
              "wr=0x%08X", slot, chNum, regAddr, wrData);
      DIAG_DEBUG("Connect Aux mon bypass switch", dlogMsg);

      // Wait 100us
      TIME.Wait(100e-6);

      //==================================
      // Start ADC measurement
      //==================================

      // Set the sample count & start ADC measurement
      int adcMeasSamples = 50;
      regAddr = PAT::PMU_ADC_CSR;
      wrData  = PAT::PMU_ADC_CSR_SMPL_WE | adcMeasSamples |
                PAT::PMU_ADC_CSR_GO;
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
              "wr=0x%08X", slot, chNum, regAddr, wrData);
      DIAG_DEBUG("Set sample cnt & start ADC", dlogMsg);

      // Wait 100us
      TIME.Wait(100e-6);

      // Poll on the ADC busy bit to be cleared in LVL_STATUS register
      int adcBusy = 1;
      int timeout = ADC_BUSY_TIMEOUT;
      while (timeout-- && adcBusy) {
        regAddr = PAT::LVL_STATUS;
        rdData = reg.read(regAddr);
        adcBusy = rdData & PAT::LVL_STATUS_ADC_BUSY;
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
                "rd=0x%08X, loopCnt=%d", slot, chNum, regAddr, adcBusy,
                ADC_BUSY_TIMEOUT-timeout);
        DIAG_DEBUG("Read ADC busy bit", dlogMsg);

        // delay 100 usec
        TIME.Wait(100e-6);
      }
      if (timeout <= 1) { // do dlog if timeout
        snprintf(dlogMsg, sizeof(dlogMsg), "ADC Busy bit has timed out");
        DCV::GenericDlog::DLogFailMessage(slot,chNum,0,dlogMsg,"");
        return false;
      }

      //==================================
      // Read ADC measurement
      //==================================

      // Write the start reading address:
      // Since ADC_MEAS_P is on Segment 1, and all segment 1 registers
      // are resource registers, so we just use "setResource()" and don't
      // need to use "setRegisterBus()"

#ifdef USE_SECOND_HALF_MEASUREMENT
      // Read data from the second half of measurements
      wrData = adcMeasSamples/2;
#else
      // Read data from the beginning
      wrData = 0;
#endif
      regAddr = PAT::ADC_MEAS_P;
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
              "wr=0x%08X", slot, chNum, regAddr, wrData);
      DIAG_DEBUG("Write the start address", dlogMsg);

      // Read ADC_MEAS value
      int totalData = 0x0;
      regAddr = PAT::ADC_MEAS;
      for (int i=0; i<adcMeasSamples/2; i++) {
        rdData = ((reg.read(regAddr) & PAT::ADC_MEAS_DAT)) >>
                  PAT::ADC_MEAS_DAT_OFFSET;
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
                "rd=0x%08X", slot, chNum, regAddr, rdData);
        DIAG_DEBUG("ADC measured value", dlogMsg);

        totalData += rdData;
      }

      // Do the calculation (avarage)
      double avarageVal = 2*totalData/adcMeasSamples;
      double FS     = 6.0;
      double Vmid   = 1.5;
      double Vmin   = Vmid - (FS/2);
      double TjVal  = avarageVal*FS/65535 + Vmin;
      int    testId = 1000000 + voltIdx;

      if (voltIdx == PeIntVoltSize-1) // change the last voltage name   WHY?????
      {
        testId = 1000000 + voltIdx + chNum%12;

        switch (chNum%12) {
          case 0:
            peIntVolt[voltIdx].voltageName = "Central-Tj";
            peIntVolt[voltIdx].voltageExpt = 1.9;
            peIntVolt[voltIdx].voltLoLimit = 0.5;
            peIntVolt[voltIdx].voltHiLimit = 3.0;
            break;
          case 1:
            peIntVolt[voltIdx].voltageName = "OT-Threshold";
            peIntVolt[voltIdx].voltageExpt = 1.9;
            peIntVolt[voltIdx].voltLoLimit = 0.5;
            peIntVolt[voltIdx].voltHiLimit = 3.0;
            break;
          case 2:
            peIntVolt[voltIdx].voltageName = "V-Ref-DAC";
            peIntVolt[voltIdx].voltageExpt = 1.9;
            peIntVolt[voltIdx].voltLoLimit = 0.5;
            peIntVolt[voltIdx].voltHiLimit = 3.0;
            break;
          case 3:
            peIntVolt[voltIdx].voltageName = "DAC-GND";
            peIntVolt[voltIdx].voltageExpt = 0.0;
            peIntVolt[voltIdx].voltLoLimit = -0.05;
            peIntVolt[voltIdx].voltHiLimit = 0.05;
            break;
          case 4:
            peIntVolt[voltIdx].voltageName = "REF-GND-TOP";
            peIntVolt[voltIdx].voltageExpt = 0.0;
            peIntVolt[voltIdx].voltLoLimit = -0.05;
            peIntVolt[voltIdx].voltHiLimit = 0.05;
            break;
          case 5:
            peIntVolt[voltIdx].voltageName = "VCC-Reg-TOP";
            peIntVolt[voltIdx].voltageExpt = 3.5;
            peIntVolt[voltIdx].voltLoLimit = 2.5;
            peIntVolt[voltIdx].voltHiLimit = 4.5;
            break;
          case 6:
            peIntVolt[voltIdx].voltageName = "REF-GND-Mid";
            peIntVolt[voltIdx].voltageExpt = 0.0;
            peIntVolt[voltIdx].voltLoLimit = -0.05;
            peIntVolt[voltIdx].voltHiLimit = 0.05;
            break;
          case 7:
            peIntVolt[voltIdx].voltageName = "REF-GND-Bottom";
            peIntVolt[voltIdx].voltageExpt = 0.0;
            peIntVolt[voltIdx].voltLoLimit = -0.05;
            peIntVolt[voltIdx].voltHiLimit = 0.05;
            break;
          case 8:
            peIntVolt[voltIdx].voltageName = "BG-TC-Adj";
            peIntVolt[voltIdx].voltageExpt = 0.5;
            peIntVolt[voltIdx].voltLoLimit = 0.0;
            peIntVolt[voltIdx].voltHiLimit = 1.0;
            break;
          case 9:
            continue; // skip the PLL-Tmax since it is not set up properly
#if 0
            peIntVolt[voltIdx].voltageName = "PLL-Tmax";
            peIntVolt[voltIdx].voltageExpt = 1.9;
            peIntVolt[voltIdx].voltLoLimit = 1.7;
            peIntVolt[voltIdx].voltHiLimit = 2.1;
            break;
#endif
          case 10:
            continue; // skip the PLL-Tmin since it is not set up properly
#if 0
            peIntVolt[voltIdx].voltageName = "PLL-Tmin";
            peIntVolt[voltIdx].voltageExpt = 1.9;
            peIntVolt[voltIdx].voltLoLimit = 1.7;
            peIntVolt[voltIdx].voltHiLimit = 2.1;
            break;
#endif
          case 11:
            peIntVolt[voltIdx].voltageName = "VCC-Reg-Bottom";
            peIntVolt[voltIdx].voltageExpt = 3.5;
            peIntVolt[voltIdx].voltLoLimit = 3.0;
            peIntVolt[voltIdx].voltHiLimit = 4.0;
            break;
        }
      }


      if (isSim()) {
        TjVal = (peIntVolt[voltIdx].voltHiLimit -
                 peIntVolt[voltIdx].voltLoLimit) / 2 +
                 peIntVolt[voltIdx].voltLoLimit;
      }

      if (peIntVolt[voltIdx].voltageName == "Tj")
	  DcvDlogControl::SetStdfEnable(false);
      else
	  DcvDlogControl::SetStdfEnable(true);

      // dlog
      status &= DCV::GenericDlog::DLog(
      /* testID   */ testId,
      /* slot     */ slot,
      /* chan     */ chNum,
      /* value    */ TjVal,
      /* expected */ peIntVolt[voltIdx].voltageExpt,
      /* loLim    */ peIntVolt[voltIdx].voltLoLimit,
      /* hiLim    */ peIntVolt[voltIdx].voltHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_NONE,
      /* units    */ DCV::DLOG_UNIT_VOLT,
      /* comment  */ peIntVolt[voltIdx].voltageName.c_str(),
      /* digits   */ 3);

      // Clear PMU_ADC
      regAddr = PAT::PMU_ADC;
      wrData  = PAT::PMU_ADC_TRIGGERED;
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
              "wr=0x%08X", slot, regAddr, wrData);
      DIAG_DEBUG("Clear PMU_ADC", dlogMsg);
    }
  }

  return status;
}


/**************************************************************************
** Setup the Driver to the configured state. The register PE_DRV_CTL
** is used to connect/disconnect PE Driver to DUT. Without setting
** up this connection, the PE_CH_EN_PATH_CTL and PE_CH_DA_PATh_CTL
** registers can not be accessed.
***************************************************************************/
void ConnectPeDriverToDut(const utl_IPinML& iPins)
{

  // Get HW context
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  // Make connection
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    reg.write(PAT::PE_DRV_CTL,
              PAT::PE_DRV_CTL_DIG_CON_WE | PAT::PE_DRV_CTL_DIG_CON);
  }
}

//=======================================================================
// MPT_ChipIdTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_ChipIdTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("Chip ID");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Get resource
    PinGroupFilter filtGrpBy12(iPins, MPT_REGFMT_12);
    utl_IPinML pinGrpBy12(filtGrpBy12.PinMLGroup());

    SlotIPinMLMap slotPinGrpBy12Map(filtGrpBy12.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Get Board ID
    status &= GetBoardId(iPins);

    // Loop through all slots
    for (slotItr  = slotPinGrpBy12Map.begin();
         slotItr != slotPinGrpBy12Map.end(); slotItr++ )
    {
      utl_IPinML ThisSlotPinMl =((*slotItr).second);

      // Start the test
      status &= TestChipId(ThisSlotPinMl);
    }

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_TemperatureTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_TemperatureTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("Temperature");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Get resource
    PinGroupFilter filtGrpBy12(iPins, MPT_REGFMT_12);
    utl_IPinML pinGrpBy12(filtGrpBy12.PinMLGroup());

    SlotIPinMLMap slotPinGrpBy12Map(filtGrpBy12.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Loop through all slots
    for (slotItr  = slotPinGrpBy12Map.begin();
         slotItr != slotPinGrpBy12Map.end(); slotItr++ )
    {
      utl_IPinML ThisSlotPinMl =((*slotItr).second);

      // Start the test
      status = TestTemperature(ThisSlotPinMl);
    }

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_ClockRegTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_ClockRegTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("Clock Register");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the test
    status = TestClockReg(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_PeToMpatIoTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_PeToMpatIoTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("PE To MPAT Interface IO");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the test
    status = TestPeToMpatIntfIo(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_PeIoIntLoopTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_PeIoIntLoopTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("PE Interface IO Internal Loopback");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the test
    status = PeIoInternalLoopbackTest(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_PeIoDrToCpLoopTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_PeIoDrToCpLoopTest::Execute(
                          const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("PE Interface IO DrivToComp Loopback");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the test
    status = PeIoDriveToCompLoopbackTest(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_XpatSodimmBistTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_XpatSodimmBistTest::Execute(
                          const utl_IPinML& iPins)
{
    bool status=true;
    DcvBistInfo bistInfo;
    SodimmReg_t sodimmReg;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("XPAT Sodimm Bist");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Fill out the structure
    sodimmReg.regAddr     = PAT::XPAT_STATUS;
    sodimmReg.initMask    = PAT::XPAT_STATUS_DDR_ACQ_INIT;

    bistInfo.fpgaName      = "XPAT";
    bistInfo.csrAddr       = PAT::CM_BIST_CSR;
    bistInfo.dpthAddr      = PAT::CM_BIST_DPTH;
    bistInfo.eadrAddr      = PAT::CM_BIST_EADR;
    bistInfo.edatAddr      = PAT::CM_BIST_EDAT;
    bistInfo.depthVal      = PAT::CM_BIST_DPTH_DEPTH;
    bistInfo.datSelWe      = PAT::CM_BIST_CSR_DAT_SEL_WE;
    bistInfo.bistStartVal  = PAT::CM_BIST_CSR_START;
    bistInfo.bistErrFlag   = PAT::CM_BIST_CSR_ERR;
    bistInfo.sodimmHydAddr = PAT::CLC_PTR;
    bistInfo.sodimmHydData = PAT::CLC_DAT_1;
    bistInfo.sodimmSize    = 0x3fffffff;  // test both DC and FC sections
    bistInfo.numDataToRead = 2;

    // Start the test
    status = TestSodimmBist(iPins, sodimmReg, bistInfo);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_MpatSodimmBistTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_MpatSodimmBistTest::Execute(
                          const utl_IPinML& iPins)
{
    bool status=true;
    DcvBistInfo bistInfo;
    SodimmReg_t sodimmReg;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("MPAT Sodimm Bist");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Fill out the structure
    sodimmReg.regAddr     = PAT::MPAT_STATUS;
    sodimmReg.initMask    = PAT::MPAT_STATUS_DDR_DRV_INIT;

    bistInfo.fpgaName      = "MPAT";
    bistInfo.csrAddr       = PAT::TXR_BIST_CSR;
    bistInfo.dpthAddr      = PAT::TXR_BIST_DPTH;
    bistInfo.eadrAddr      = PAT::TXR_BIST_EADR;
    bistInfo.edatAddr      = PAT::TXR_BIST_EDAT;
    bistInfo.depthVal      = PAT::TXR_BIST_DPTH_DEPTH;
    bistInfo.datSelWe      = PAT::TXR_BIST_CSR_DAT_SEL_WE;
    bistInfo.bistStartVal  = PAT::TXR_BIST_CSR_START;
    bistInfo.bistErrFlag   = PAT::TXR_BIST_CSR_ERR;
    bistInfo.sodimmHydAddr = PAT::TXR_DIR_ADR;
    bistInfo.sodimmHydData = PAT::TXR_DIR_DAT;
    bistInfo.sodimmSize    = 0xffffffff;
    bistInfo.numDataToRead = 2;

    // Start the test
    status = TestSodimmBist(iPins, sodimmReg, bistInfo);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_TriggerTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_TriggerTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("Trigger");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the test
    status = TestTrigger(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_AlarmTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_AlarmTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("Alarm");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the test
    status = TestAlarm(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_AlarmCleanup::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_AlarmCleanup::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("AlarmCleanup");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start Clean up
    status &= ClearAlarm(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_CpldToPeTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_CpldToPeTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("CPLD To PE Connections");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the test
    status = TestCpldToPe(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_SerdesConnectTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_SerdesConnectTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("Serdes Connections");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Start the test
    status = TestSerdesConnections(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_BasicTestStartup::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_BasicTestStartup::Execute(
                                                const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Reset Instrument
    BasicTest.FullReset(iPins);

    // Get Chip Rev
    status &= GetChipRev(iPins);

    // Print Chip Rev
    DisplayChipRev(iPins);

    // Connect PE Driver to DUT
    ConnectPeDriverToDut(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//=======================================================================
// MPT_BasicTestCleanup::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_BasicTestCleanup::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    BasicTest.verbose = verbose;

    // Reset Instrument
    BasicTest.FullReset(iPins);

    // Alarm Clean up
    status &= ClearAlarm(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// InitParams is intended for initializing task data, such as
// characterization parameters.  It is called once per session.
//*************************************************************************
void MPT_PeIntVoltagesTest::InitParams(const utl_IPinML& iPins)
{
  if (debugPrint()) {
    std::cout << "MPT_PeIntVoltagesTest::InitParams(const utl_IPinML& iPins)" << std::endl;
  }
  DiagSupportAPI::GetTaskParameter("Verbose",          PeIntVolt.verbose, 0);
  DiagSupportAPI::GetTaskParameter("TestAllPeVoltages",PeIntVolt.testAllVolts,false);
}

//*************************************************************************
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
//*************************************************************************
void MPT_PeIntVoltagesTest::GetParams()
{
  if (debugPrint()) {
    std::cout << "MPT_PeIntVoltagesTest::GetParams()" << std::endl;
  }
  DiagSupportAPI::GetCharParameter("Verbose",          PeIntVolt.verbose);
  DiagSupportAPI::GetCharParameter("TestAllPeVoltages",PeIntVolt.testAllVolts);
}

//*************************************************************************
// Setup is intended for initializing hardware.
// It is called once per task execution.
//*************************************************************************
void MPT_PeIntVoltagesTest::TaskSetup(const utl_IPinML& iPins)
{
  if (debugPrint()) {
    std::cout << "MPT_PeIntVoltagesTest::TaskSetup(const utl_IPinML& iPins)" << std::endl;
  }

  // Save original register values
  PeIntVoltSaveOrigVal(iPins);
}

//*************************************************************************
// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
//*************************************************************************
void MPT_PeIntVoltagesTest::TaskCleanup(const utl_IPinML& iPins)
{
  if (debugPrint()) {
    std::cout << "MPT_PeIntVoltagesTest::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
  }

  // Restore the original register values back
  PeIntVoltRestoreOrigVal(iPins);
}

//*************************************************************************
// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
//*************************************************************************
void MPT_PeIntVoltagesTest::UpdateCharParams(const utl_IPinML& iPins)
{
   if (debugPrint()) {
     std::cout << "MPT_PeIntVoltagesTest::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
   }
}

//=======================================================================
// MPT_PeIntVoltagesTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus MPT_PeIntVoltagesTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("PE Internal Voltages");

    // Init and Setup
    GetParams();

    // Start the test
    status = TestPeIntVoltages(iPins);

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
