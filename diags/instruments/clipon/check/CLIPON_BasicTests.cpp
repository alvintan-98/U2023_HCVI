
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: CLIPON_BasicTests.cpp
//
// Purpose: Contains CLIPON Basic Test definition.
//
// History:
//          04/13/2015 Anthony T.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <cmath>

#include "CLIPON_Check_TestID_Registry.h"    // for CLIPON_ck_Registry
#include "CLIPON_BasicTests.h"               // class definition.
#include "UDSDiagSupport.h"
#include "utl_PinML.h"               // for utl_IPinML
#include "testerbus/manager/TesterBusIf.h"        // for Core::TesterBusIf
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "SYSTEMDiag.h"                      // for UTL_SYSTEMDIAG
#include "UnisonDlog.h"
#include "UTLDelayManager.h"
#include "dev/DcvPowerMonitor.h"
#include "dev/PinGroupFilter.h"
#include "XDB/Phoenix/derived/registers/PHX_CLIPON.h"
#include "tailor/config/infrastructure/TailorInstrument.h"
#include "EventBusTest.h"
#include "dev/Clipon_DcvUtil.h"

#include <sstream>

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_CLIPON::SEG0;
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

#if CLIPON_DEBUG
		int showDebug(1);
#else
		int showDebug(0);
#endif

};

//ChkUtils BasicTest;
static UTL_DELAY_MANAGER*  viDelayManager = UTL_DELAY_MANAGER::GetDelayManager();

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {
    int verbose=0;        // verbosity level for debugging

#if 0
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
#endif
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
#if 0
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
#endif
  return status;
}


/************************************************************************
 * Display Chip Revisions
 ************************************************************************/
void DisplayChipRev(const utl_IPinML& iPins)
{
}

/************************************************************************
 * Get XPAT/MPAT Revisions
 ************************************************************************/
static bool GetFpgaRev(const utl_IPinML& iPins) 
{
    bool status=true;

    int  readRev  = 0x0, regAddr=0x0;
    int  cliponLoRev = 0x1, cliponHiRev = 0xfe;
    int  cliponRev  = 0x0;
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

        // Get CLIPON FPGA Revision
        regAddr = CPIN::FPGA_REV;
        readRev = reg.read(regAddr);

        if (isSim()) {
          readRev = cliponLoRev;
        }

        if (readRev == 0xdeadbad1) {
          status = false;
          snprintf(dlogMsg, sizeof(dlogMsg), "ERROR: CLIPON Rev=0xdeadbad1");
          DCV::GenericDlog::DLogFailMessage(slot,0,0,dlogMsg,"");
        } else {
          cliponRev = readRev & CPIN::FPGA_REV_REV;
        }

        // dlog
        status &= DCV::GenericDlog::DLog(10, "CLIPON Rev", cliponRev, 
                        cliponLoRev, cliponHiRev, U_HEX16, "", slot, 0);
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
// CLIPON_ChipIdTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus CLIPON_ChipIdTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;


    // Log test title
    GenericDlog::useRegistry(CLIPON_ck_Registry);
    GenericDlog::DLogTestTitle("Board ID Chk"); 

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    //BasicTest.verbose = verbose;

    // Get resource
    utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
    Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
    PinGroupFilter filtGrpPerSlot(clipon_iPins, 1); // 1 pin per slot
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

//----------------------------------------------------------
// On CLIPON, skip channel 0, 1, 2, and 3 of MAX16046. They are unused.
//----------------------------------------------------------

namespace /*unnamed*/ {
    // CLIPON only has one monitor

    // The limit values in this structure are initialized to at compile time.
    // The XML limits are filled in during Execute()
    dcvPwrMonChInfo monChannels[] =
    {       /* channel        name        expected  loLim    hiLim     */ 
            /* =======       =======      ========  =====    ======    */
        {        4,          "P5V0",         5.00,   4.50,   5.50      },
        {        5,          "P3V3",         3.30,   2.97,   3.63      },
        {        6,          "P2V5" ,        2.50,   2.25,   2.75      },
        {        7,          "P1V8",         1.80,   1.62,   1.98      },
        {        8,          "P1V5",         1.50,   1.35,   1.65      },
        {        9,          "P1V1",         1.10,   0.99,   1.21      },
        {        10,         "P1V0",         1.00,   0.90,   1.10      },
        {        11,         "P0V9",         0.90,   0.81,   0.99      },

    };

    size_t sizeof_mon = sizeof(monChannels) / sizeof(monChannels[0]);

    dcvPwrMonInfo pwrMonInfo = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiID",    
        /* devAddr       */ 0xA4,
        /* numOfChToTest */ sizeof_mon,
        /* channels      */ monChannels
    };
};

LTXC::DCVAPI::DiagStatus CLIPON_PowerMonitorTest::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(CLIPON_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Power Monitor Chk");

    bool testPassed(true);
    utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
    Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
    testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo, clipon_iPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

//----------------------------------------------------------
// On CLIPON, skip channel 5 of ADC 156-4754-00 since it is unused.
//----------------------------------------------------------

namespace /*unnamed*/ {

	// CLIPON only has one monitor

	// The limit values in this structure are initialized to at compile time.
	// The XML limits are filled in during Execute()
    dcvPwrMonChInfo bowtieMonChannels[] =
    {       /* channel        name             expected  loLim    hiLim     */ 
            /* =======       =======           ========  =====    ======    */
        {        0,          "P24V0_BT_MON",   24.0,     21.6,    26.4      },
        {        1,          "P9V6_BT_MON",    9.60,     8.64,    10.56     },
        {        2,          "P24V0_BT" ,      24.0,     21.6,    26.4      },
        {        3,          "P9V6_BT",        9.60,     8.64,    10.56     },
        {        4,          "P5V0_USB1",      5.00,     4.50,    5.50      },
        {        6,          "BT_TH_ID_3V3",   3.30,     2.97,    3.63      },

    };

    size_t sizeofBowtieMon = sizeof(bowtieMonChannels) / sizeof(bowtieMonChannels[0]);
};

LTXC::DCVAPI::DiagStatus CLIPON_BowtieVoltagePowerMonitorTest::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(CLIPON_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Bowtie Voltage Power Monitor Chk");

    bool status=true;
    int  devAddr;
    double voltage=0.0;

    bool testPassed(true);

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());
    utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
    Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
    PinGroupFilter filtGrpPerSlot(clipon_iPins, 1); // 1 pin per slot
    utl_IPinML pinGrpPerSlot(filtGrpPerSlot.PinMLGroup());
    Core::Resource rsrc(pinGrpPerSlot.GetFilteredTesterBusResource());

    // loop on all resources (one resource per slot)
    for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) 
    {
        int const slot(rItr.getSlotId());
        HWContext::ResourcePusher pushit(hwc,*rItr );
        Core::Resource slotRsrc(hwc.getResource());

        int chNum = 0;
        const dcvPwrMonChInfo * it = 0;

        // loop on all the channels in the vector 
        int idx;
        for (it = bowtieMonChannels, idx = 0; idx < sizeofBowtieMon; ++it, ++idx)
        {
            chNum = it->channelNum;

            double expected(it->voltageExpt);
            double loLim   (it->volLowLimit);
            double hiLim   (it->volHighLimit);

            DiagSupportLib::GetTaskLimits(
                it->voltageName.c_str(), expected, loLim, hiLim,
                it->voltageExpt, it->volLowLimit, it->volHighLimit);

            Tailor::TailorInstrument &inst(dynamic_cast<Tailor::TailorInstrument &>(Core::SlotRsrcIter(slotRsrc).getInstrument()));
            Tailor::TailorHwInterface &itf(inst.getTailorHwInterface());
            voltage = itf.adcPowerMeas(hwc, it->voltageName );
			// CWLEE : Additional measurement to avoid 24.0V reading too soon
			if (idx == 0)
			{
            	voltage = itf.adcPowerMeas(hwc, it->voltageName );
			}
            if (isSim())
                voltage = expected;

            status &= DCV::GenericDlog::DLog(
                /* testID   */ /*100*devAddr +*/ chNum + 1,
                /* slot     */ slot,
                /* chan     */ 0,
                /* value    */ voltage,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ it->voltageName.c_str(),
                /* digits   */ 3);
        }
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

// We are not able to use the common test to perform the temperature test here,
// because the Tuxedo board has one temperature sensor.
DiagStatus CLIPON_TemperatureTest::Execute(const utl_IPinML& pinsToTest)
{
   int    testID = 0;

    DCV::GenericDlog::useRegistry(CLIPON_ck_Registry);
	DCV::GenericDlog::DLogTestTitle("CPI Temperature Sensor Chk");

	double expected_out_data(35.0);
	double lo_out_limit(15.0);
	double hi_out_limit(55.0);

	DiagSupportLib::GetTaskLimits("OUTLET_LIM", expected_out_data, lo_out_limit, hi_out_limit,
												expected_out_data, lo_out_limit, hi_out_limit);

	std::set <int >slotsToTest;
	utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
	Clipon_DcvUtil::getCliponTestPins(pinsToTest, clipon_iPins);
	for (utl_IPinMLIter iPinsIter = clipon_iPins.Begin(); !iPinsIter.End(); iPinsIter++)
	{
		int slotNum = (*iPinsIter).GetBoardSlot();
		slotsToTest.insert(slotNum); // Ok to insert the same slot more than once
	}

	std::set <int > ::iterator slot_iter;
	for (slot_iter = slotsToTest.begin(); slot_iter != slotsToTest.end(); )
	{
		int slot = (*slot_iter++);

        FloatS	temperature;

        std::ostringstream dlogComment;
        dlogComment << "Temperature sensor ";

		temperature = UTL_SYSTEMDIAG::GetTempSensor(slot, 1, expected_out_data);
		DCV::GenericDlog::DLog(testID, slot, 0, temperature,
					expected_out_data, lo_out_limit, hi_out_limit, DCV::DLOG_SCALE_NONE,
					DCV::DLOG_UNIT_DEGREE, dlogComment.str().c_str(), 1);

	} // slot loop

	return DIAGSTATUS_DONE;
};

LTXC::DCVAPI::DiagStatus CLIPON_EventBusTest::Execute(const utl_IPinML& iPins)
{
    using namespace LTXC::PHX_CLIPON::SEG0::CPIN;
    using namespace LTXC::PHX_CLIPON::SEG1::CPIN;
    bool status=true;
    int  slot=0;
    TriggerReg_t trigReg;

    DCV::GenericDlog::useRegistry(CLIPON_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Event Bus Chk");
    // Filter pins to obtain a single pin representing each board.
    utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
    Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
    PinGroupFilter filtGrpBy0(clipon_iPins, 0);
    utl_IPinML pinGrpBy0(filtGrpBy0.PinMLGroup());

    // Get pin resource
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    Resource rsrcBy0(pinGrpBy0.GetFilteredTesterBusResource());

    //loop on all resources (regFmt=0).
    for(RsrcItemIter rItr(rsrcBy0); !rItr.atEnd(); ++rItr) {
        slot =rItr.getSlotId();

        // CPIN -> COBT 
        trigReg.srcName       = "CPIN";
        trigReg.srcSegNum     = 0;        
        trigReg.srcAddr       = EV1DBG;
        trigReg.srcXdatOffset = EV1DBG_XDAT_OFFSET;        
        trigReg.srcFrcWe      = EV1DBG_FRC_WE;
        trigReg.srcFrc        = EV1DBG_FRC;        

        trigReg.desName       = "COBT";
        trigReg.desSegNum     = 1;        
        trigReg.desAddr       = EVRDBG;
        trigReg.desXdatOffset = EVRDBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

        // COBT -> CPIN
        trigReg.srcName       = "COBT";
        trigReg.srcSegNum     = 1;        
        trigReg.srcAddr       = EVRDBG;
        trigReg.srcXdatOffset = EVRDBG_XDAT_OFFSET; 
        trigReg.srcFrcWe      = EVRDBG_FRC_WE;
        trigReg.srcFrc        = EVRDBG_FRC;

        trigReg.desName       = "CPIN";
        trigReg.desSegNum     = 0;        
        trigReg.desAddr       = EV1DBG;
        trigReg.desXdatOffset = EV1DBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
    }
    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// CLIPON_BasicTestCleanup::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus CLIPON_Cleanup::Execute(const utl_IPinML& iPins)
{
    bool status=true;

    // Log test title
    GenericDlog::useRegistry(CLIPON_ck_Registry);

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    //BasicTest.verbose = verbose;

    // Reset Instrument
    //BasicTest.FullReset(Clipon_DcvUtil::getCliponTestPins(iPins));

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

