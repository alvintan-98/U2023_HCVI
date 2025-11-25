//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2015 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Anthony Thongkham
// Module: CLIPON_DcCalBusTest.cpp
// Created: April 27, 2015
// Description:
//             Implementation of class for CLIPON DUT board DC Cal bus functionality test.
//
// History:
//            2015/27/04  Anthony T. Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "Pgid.hxx"
#include "CLIPON_DcCalBusTest.h"
#include "genericDlog.h"                        // for GenericDlog::
#include "CLIPON_Check_TestID_Registry.h"       // for CLIPON_ck_Registry
#include "system/diag/SYSTEMDiag.h"             // for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/PHX_CLIPON.h"  // for CLIPON registers
#include "UDSDiagSupport.h"
#include "utl_PinML.h"                          // for utl_IPinML
#include "testerbus/manager/TesterBusIf.h"      // for Core::TesterBusIf
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h" // Resource::Instrument
#include "dev/PinGroupFilter.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInativeModule.h"
#include "dev/Clipon_DcvUtil.h"

// Define where the registers live to shorten the names being used
using namespace std;
using namespace UTL;
using namespace LTXC;
using namespace LTXC::Phoenix;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_CLIPON::SEG0;
using namespace LTXC::PHX_CLIPON::SEG0::CPIN;
using namespace LTXC::PHX_CLIPON::SEG1::COBT;

namespace {
  const int MAX_SLOTS_PER_CAGE(32);
  const int FIRST_THCTL_SLOT(30);
  const int SECOND_THCTL_SLOT(62);

  // These structs will be used in the checker to both set up
  // the test path and determine which relays in the path to test.
  //

  static map <const char *, const char *> testNames;
}; // namespace

void CLIPON_DcCalBusTest::SetupTestCurrent(DcvPmu *g_pmu, int testSlot, float current, float range)
{
  const StringS PMU_DlyName = "PMU_Dly";
  double PMU_DlyVal = 50e-6;

  g_pmu->gate_off(testSlot, 1);
  g_pmu->force(testSlot, 1, 0.0, 1.0, current, range, DcvPmu::ForceCurrent);
  UTL_SYSTEMDIAG::SetRelay(testSlot, "IHF_BHF", true);  // Close IHF_BHF relay AFTER force
  g_pmu->gate_on(testSlot, 1);

  DiagSupportLib::secDly(testSlot, PMU_DlyVal);
}

//**********************************************************************
// state bits: CALBUS_G, CALBUS_LS, CALBUS_HS, CALBUS_LF, CALBUS_HF
//**********************************************************************
#if (0)
static void	setup_cpin_cal_relays(int slot_id, int state)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot_id));
	Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/0));
	reg.setRegisterBus(regBus);

	int calBusState = reg.read(CALBUS); // Get current CALBUS state
	reg.write(CALBUS, CALBUS_G_WE | CALBUS_LS_WE | CALBUS_HS_WE | CALBUS_LF_WE | CALBUS_HF_WE | state);

   	hwc.usDelay() |= (calBusState & CALBUS_CVAL) >> CALBUS_CVAL_OFFSET; // If a relay changed state, set settling delay based on register setting

	 return;
}
#endif

//**********************************************************************
// state bits: CAL_DIAG
//
// State: CAL_DIAG_SH_GND
//        CAL_DIAG_SH_SL
//        CAL_DIAG_FH_FL
//**********************************************************************
static void	setup_clipon_cal_relays(int slot_id, int state)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot_id));
	Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
	reg.setRegisterBus(regBus);

	reg.write(CAL_DIAG, CAL_DIAG_SH_GND_WE | CAL_DIAG_SH_SL_WE | CAL_DIAG_FH_FL_WE | state);
	 return;
}

LTXC::DCVAPI::DiagStatus CLIPON_DcCalBusTest::Execute(const utl_IPinML& iPins)
{
  DCV::GenericDlog::useRegistry(CLIPON_ck_Registry);
  DCV::GenericDlog::DLogTestTitle("DC Cal Bus Chk");

  bool testPassed(true);

  const int DLOG_INCREMENT = 10;
  int testID = 0;

  double expVal, limLow, limHigh;
  double measVal = 0.0;

  const StringS Reg_DlyName = "WriteRegDly";
  double Reg_DlyVal = 500e-6;
  const StringS Relay_DlyName = "RelayRegDly";
  double Relay_DlyVal = 500e-6;
  double Guard_DlyVal = 1e-3;
  unsigned int thctlSlot = FIRST_THCTL_SLOT;
  int minSlot = 999;
  int maxSlot = -1;
  std::string boardVersion("");
  int brdVer(0);

  struct dcCalBusLimits
  {
	  char name[80];
	  double	expect;
	  double	hi_lim;
	  double	lo_lim;
  }	calBusLim[] =
  {
	{	"FORCE_CLOSE",	0.014,	0.010,	0.018	},
	{	"FORCE_OPEN",	2.5,	2.2,	2.7		},
	{	"SENSE_CLOSE",	0.14,	0.10,	0.18	},
	{	"SENSE_OPEN",	2.5,	2.2,	2.7		},
	{	"GUARD_CLOSE",	0.32,	0.29,	0.35	},
	{	"GUARD_OPEN",	5.0,	4.7,	5.3		},
  };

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

	double		expect;
	double		hi_limit;
	double		lo_limit;

    int const slot(rItr.getSlotId());
	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    HWContext::ResourcePusher pushit(hwc,*rItr );
    Core::Resource slotRsrc(hwc.getResource());

    thctlSlot = (slot < MAX_SLOTS_PER_CAGE) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT;

    if (tr_sp->reset_flag != EVs_RUN_MODE)
    {
      UTL_SYSTEMDIAG::InitDCSubSystem(thctlSlot);  // Make sure all THCTL relays are open
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    testID = 0;

    if (slot < minSlot)
      minSlot = slot;

    if (slot > maxSlot)
      maxSlot = slot;

    // boardVersion = UTL_SYSTEMDIAG::ReadBoardVersion(slot);
    // brdVer = atoi(boardVersion.c_str());

    g_pmu->init(slot);

    // Open cal bus relays for VSource and ISource
    UTL_SYSTEMDIAG::SetRelay(slot, "VHF_BHF", false);
    UTL_SYSTEMDIAG::SetRelay(slot, "IHF_BHF", false);

    //Program THCTL to force 10uA
    g_pmu->force(
      slot,     // Slot
      1,        // Channel
      0.0,      // Voltage
      1.0,      // VRange
      10e-6,    // Current
      1.0e-3,   // IRange
    DcvPmu::ForceCurrent);  //Force mode

    g_pmu->gate_off(slot, 1);
    g_pmu->set_measure_mode_voltage(slot, 1, 1.0);
	
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", true);  // Open IHF_BHF relay

	expect		= calBusLim[0].expect;
	hi_limit	= calBusLim[0].hi_lim;
	lo_limit	= calBusLim[0].lo_lim;

    DiagSupportLib::GetTaskLimits(
               calBusLim[0].name, expect, lo_limit, hi_limit,
               calBusLim[0].expect, calBusLim[0].lo_lim, calBusLim[0].hi_lim);

	// Connect FH and FL to backplane
	// setup_cpin_cal_relays(slot, CALBUS_HF | CALBUS_LF);
	static_cast<CPInativeModule&>(instr->getBus()).setCalBusState(hwc,	CALBUS_G_WE  |
																		CALBUS_HF_WE | CALBUS_HF |
																		CALBUS_LF_WE | CALBUS_LF |
																		CALBUS_HS_WE |
																		CALBUS_LS_WE );

    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MLF_GND_N", true);	// Ground meter low
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "R_BLF_GND", true);		// Ground LF
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "R_BHS_BHF", false);	// Open connection HF and HS
	setup_clipon_cal_relays(slot, CAL_DIAG_FH_FL);				// Close FH-FL

    DiagSupportLib::secDly(slot, Reg_DlyVal);

    SetupTestCurrent(g_pmu, slot, 500.0e-6, 10.0e-3);  // Program THCTL to force 500 uA

    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHF_N", true);   // Connect meter high to HighForce
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHG_N", false);  // Disconnect meter high from Guard
    double dlyVal = Relay_DlyVal;
    DiagSupportLib::secDly(thctlSlot, dlyVal);   // Wait(500e-6)

    g_pmu->measure(slot, 1, &measVal);  // measure resulting voltage with CLOSED path

	GenericDlog::DLog(
    		 testID + 10,
			 slot,
			 0,
			 measVal,
			 expect,
			 lo_limit,
			 hi_limit,
			 DCV::DLOG_SCALE_NONE,
			 DCV::DLOG_UNIT_VOLT, 
			 "FH-FL relay close");

	expect		= calBusLim[1].expect;
	hi_limit	= calBusLim[1].hi_lim;
	lo_limit	= calBusLim[1].lo_lim;

    DiagSupportLib::GetTaskLimits(
               calBusLim[1].name, expect, lo_limit, hi_limit,
               calBusLim[1].expect, calBusLim[1].lo_lim, calBusLim[1].hi_lim);

	setup_clipon_cal_relays(slot, 0);	// Open FH-FL

    dlyVal = Relay_DlyVal;
    DiagSupportLib::secDly(slot, dlyVal);  // Wait(500e-6);

    g_pmu->measure(slot, 1, &measVal);  // measure resulting voltage with CLOSED path

	GenericDlog::DLog(
    		 testID + 20,
			 slot,
			 0,
			 measVal,
			 expect,
			 lo_limit,
			 hi_limit,
			 DCV::DLOG_SCALE_NONE,
			 DCV::DLOG_UNIT_VOLT, 
			 "FH-FL relay open");

	// Restore the relay status
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "R_BLF_GND", false);

	// Setup for HS-LS relay test
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "R_BHS_BHF", true);	// connect connection HF and HS
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "R_BLS_GND", true);	// Ground LS

	expect		= calBusLim[2].expect;
	hi_limit	= calBusLim[2].hi_lim;
	lo_limit	= calBusLim[2].lo_lim;

    DiagSupportLib::GetTaskLimits(
                calBusLim[2].name, expect, lo_limit, hi_limit,
                calBusLim[2].expect, calBusLim[2].lo_lim, calBusLim[2].hi_lim);


	// Connect SH and SL to backplane
	// setup_cpin_cal_relays(slot, CALBUS_HS | CALBUS_LS);
	static_cast<CPInativeModule&>(instr->getBus()).setCalBusState(hwc,	CALBUS_G_WE  |
																		CALBUS_HF_WE |
																		CALBUS_LF_WE |
																		CALBUS_HS_WE | CALBUS_HS |
																		CALBUS_LS_WE | CALBUS_LS);

	setup_clipon_cal_relays(slot, CAL_DIAG_SH_SL);				// Close SH-SL

    dlyVal = Relay_DlyVal;
    DiagSupportLib::secDly(slot, dlyVal);  // Wait(500e-6);

    g_pmu->measure(slot, 1, &measVal);  // measure resulting voltage with CLOSED path

	GenericDlog::DLog(
    		 testID + 30,
			 slot,
			 0,
			 measVal,
			 expect,
			 lo_limit,
			 hi_limit,
			 DCV::DLOG_SCALE_NONE,
			 DCV::DLOG_UNIT_VOLT, 
			 "SH-SL relay close");

	expect		= calBusLim[3].expect;
	hi_limit	= calBusLim[3].hi_lim;
	lo_limit	= calBusLim[3].lo_lim;

    DiagSupportLib::GetTaskLimits(
                calBusLim[3].name, expect, lo_limit, hi_limit,
                calBusLim[3].expect, calBusLim[3].lo_lim, calBusLim[3].hi_lim);

	setup_clipon_cal_relays(slot, 0);	// Open FH-FL

    dlyVal = Relay_DlyVal;
    DiagSupportLib::secDly(slot, dlyVal);   // Wait(500e-6);

    g_pmu->measure(slot, 1, &measVal);  // measure resulting voltage with CLOSED path

	GenericDlog::DLog(
    		 testID + 40,
			 slot,
			 0,
			 measVal,
			 expect,
			 lo_limit,
			 hi_limit,
			 DCV::DLOG_SCALE_NONE,
			 DCV::DLOG_UNIT_VOLT, 
			 "SH-SL relay open");


	// Restore the relay state
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "R_BHS_BHF", false);	// open connection HF and HS
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "R_BLS_GND", false);	// release Ground LS
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", false);
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHF_N", false);  // open meter high to HighForce

    SetupTestCurrent(g_pmu, slot, 1.0e-3, 10.0e-3);  			// Program THCTL to force  1 mA

    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_IHG_BHG_N", true);	// connect HG to ISRC
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHG_N", true);	// connect meter high from Guard

	expect		= calBusLim[4].expect;
	hi_limit	= calBusLim[4].hi_lim;
	lo_limit	= calBusLim[4].lo_lim;

    DiagSupportLib::GetTaskLimits(
                calBusLim[4].name, expect, lo_limit, hi_limit,
                calBusLim[4].expect, calBusLim[4].lo_lim, calBusLim[4].hi_lim);


	// setup_cpin_cal_relays(slot, CALBUS_G);
	static_cast<CPInativeModule&>(instr->getBus()).setCalBusState(hwc,	CALBUS_G_WE  | CALBUS_G |
																		CALBUS_HF_WE |
																		CALBUS_LF_WE |
																		CALBUS_HS_WE |
																		CALBUS_LS_WE );

	setup_clipon_cal_relays(slot, CAL_DIAG_SH_GND);	

    dlyVal = Relay_DlyVal;
    DiagSupportLib::secDly(slot, dlyVal);   // Wait(500e-6);

    g_pmu->measure(slot, 1, &measVal);  // measure resulting voltage with CLOSED path

	GenericDlog::DLog(
    		 testID + 50,
			 slot,
			 0,
			 measVal,
			 expect,
			 lo_limit,
			 hi_limit,
			 DCV::DLOG_SCALE_NONE,
			 DCV::DLOG_UNIT_VOLT, 
			 "SH-GND relay close");

	expect		= calBusLim[5].expect;
	hi_limit	= calBusLim[5].hi_lim;
	lo_limit	= calBusLim[5].lo_lim;

    DiagSupportLib::GetTaskLimits(
                calBusLim[5].name, expect, lo_limit, hi_limit,
                calBusLim[5].expect, calBusLim[5].lo_lim, calBusLim[5].hi_lim);

	setup_clipon_cal_relays(slot, 0);	

    dlyVal = Relay_DlyVal;
    DiagSupportLib::secDly(slot, dlyVal);   // Wait(500e-6);

    g_pmu->measure(slot, 1, &measVal);  // measure resulting voltage with CLOSED path

	GenericDlog::DLog(
    		 testID + 60,
			 slot,
			 0,
			 measVal,
			 expect,
			 lo_limit,
			 hi_limit,
			 DCV::DLOG_SCALE_NONE,
			 DCV::DLOG_UNIT_VOLT, 
			 "SH-GND relay open");

	// setup_cpin_cal_relays(slot, 0);
	static_cast<CPInativeModule&>(instr->getBus()).setCalBusState(hwc,	CALBUS_G_WE  |
																		CALBUS_HF_WE |
																		CALBUS_LF_WE |
																		CALBUS_HS_WE |
																		CALBUS_LS_WE );

	setup_clipon_cal_relays(slot, 0);	

    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_IHG_BHG_N", false);
    UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHG_N", false);

    SetupTestCurrent(g_pmu, slot, 0.0e-3, 10.0e-3); 	

    g_pmu->gate_off(slot, 1);
  } // slot loop

  if (minSlot < 32)  // Reset lower THCTL
    UTL_SYSTEMDIAG::InitDCSubSystem(FIRST_THCTL_SLOT);

  if (maxSlot > 31)  // Reset upper THCTL
    UTL_SYSTEMDIAG::InitDCSubSystem(SECOND_THCTL_SLOT);

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}  // CLIPON_DcCalBusTest::DCVTaskExecute

