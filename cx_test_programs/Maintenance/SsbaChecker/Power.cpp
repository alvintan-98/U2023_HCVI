// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

//  12 May 2011 Armen Kharachtryan
//   Restored resolution parameter to all DVM setups.
//   Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
//   Fixed "missing delay before DVM measurement" bug using 10mS as default

// Date     Revision Label    Engineers Name    Description of Change
// ======   ================  =================  =====================================================================
// 092805   R14.0.0           McFarland          SPR #100684 - Added FX1 so SSBA checker can test 48 v supply.

#include "StdAfx.h"             // Ssba Checker includes
#include "DcvMeter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// ASLX_INTERLOCK (DUT) supplies drop to zero when the loadboard HvInterlock (+12V) is off.
// Both ASLX_DUT and ASLX_INTERLOCK supplies drop to zero when the DutSite Power switch is off.
typedef enum { X_BACKPLANE, ASLX_BACKPLANE, ASLX_DUT, ASLX_INTERLOCK, X_BACKPLANE_SB3 } PowerGroup;

struct powerSupply
{
	PowerGroup   psGroup;
	bool         ASLx_only;
	int          psType;
	double       sbaMultiplier;
	double       dvmMultiplier;
	double       level;
	const char  *name;
	int          testID;
};

// The first 8 supply assignments coincide with the arrangement of inputs
// going into the ADC mux U9 on SSBA (pg 9 of schematic).
static struct powerSupply powerSupplies[] = 
{
	//                Aslx                      -multiplier-- 
	// psGroup        only?  psType               SBA    DVM   level  name             testID
	// -------------  -----  ----------------   ------- ----- ------- ---------------- ------

	{ X_BACKPLANE,    false, POWER_SUPPLY_3P3V,  1.0,   1.0,     3.3, "+3.3V",          20000 },
	{ X_BACKPLANE,    false, POWER_SUPPLY_P5V,   1.0,   1.0,     5.0,  "+5V",           50000 },
	{ X_BACKPLANE,    false, POWER_SUPPLY_M5V,   1.0,   1.0,    -5.0,  "-5V",           80000 },
	{ X_BACKPLANE,    false, POWER_SUPPLY_M20V,  1.0,   3.132, -20.0, "-20V",          110000 },
	{ X_BACKPLANE,    false, POWER_SUPPLY_M15V,  1.0,   2.066, -15.0, "-15V",          170000 },
	{ X_BACKPLANE,    false, POWER_SUPPLY_P15V,  1.0,   2.066,  15.0, "+15V",          200000 },
	{ X_BACKPLANE,    false, POWER_SUPPLY_P12V,  1.0,   2.066,  12.0, "+12V",          230000 },
	{ X_BACKPLANE,    false, POWER_SUPPLY_P48V,  1.0,  19.500,  48.0, "+48V",          260000 },

	{ ASLX_BACKPLANE, true,  PMUX_BACKPLANE_P24, 5.975, 5.975,  24.0, "ASLX +24V",     300000 },
	{ ASLX_BACKPLANE, true,  PMUX_BACKPLANE_M24, 5.975, 5.975, -24.0, "ASLX -24V",     330000 },
	{ X_BACKPLANE,    true,  POWER_SUPPLY_SV,    5.000, 5.000,  50.0, "ASLX +50V",     360000 },
	{ ASLX_BACKPLANE, true,  PMUX_BACKPLANE_M50, 8.299, 8.299, -50.0, "ASLX -50V",     390000 },
	{ ASLX_BACKPLANE, true,  PMUX_BACKPLANE_P65, 8.143, 8.143,  65.0, "ASLX +65V",     420000 },
	{ ASLX_BACKPLANE, true,  PMUX_BACKPLANE_M65, 8.143, 8.143, -65.0, "ASLX -65V",     450000 },

	{ ASLX_DUT,       true,  PMUX_DUT_P12,       5.975, 5.975,  12.0, "ASLX DUT +12V", 500000 },
	{ ASLX_DUT,       true,  PMUX_DUT_P16,       5.310, 5.310,  16.0, "ASLX DUT +16V", 530000 },
	{ ASLX_DUT,       true,  PMUX_DUT_M16,       5.310, 5.310, -16.0, "ASLX DUT -16V", 560000 },
	{ ASLX_DUT,       true,  PMUX_DUT_P24,       4.824, 4.824,  24.0, "ASLX DUT +24V", 590000 },
	{ ASLX_DUT,       true,  PMUX_DUT_M24,       4.824, 4.824, -24.0, "ASLX DUT -24V", 620000 },
	{ ASLX_INTERLOCK, true,  PMUX_DUT_P50,       7.173, 7.173,  50.0, "ASLX DUT +50V", 650000 },
	{ ASLX_INTERLOCK, true,  PMUX_DUT_M50,       7.173, 7.173, -50.0, "ASLX DUT -50V", 680000 },
	{ ASLX_INTERLOCK, true,  PMUX_DUT_P65,       7.173, 7.173,  65.0, "ASLX DUT +65V", 710000 },
	{ ASLX_INTERLOCK, true,  PMUX_DUT_M65,       7.173, 7.173, -65.0, "ASLX DUT -65V", 740000 },

	{ X_BACKPLANE_SB3,false, POWER_SUPPLY_P1V_PLX, 1.0,   1.0,   1.0, "+1V PLX",       770000 },
	{ X_BACKPLANE_SB3,false, POWER_SUPPLY_1P1V,    1.0,   1.0,   1.1, "+1.1V",         800000 },
	{ X_BACKPLANE_SB3,false, POWER_SUPPLY_1P2V_PLX,1.0,   1.0,   1.2, "+1.2V PLX",     830000 },
	{ X_BACKPLANE_SB3,false, POWER_SUPPLY_1P5V,    1.0,   1.0,   1.5, "+1.5V",         860000 },
	{ X_BACKPLANE_SB3,false, POWER_SUPPLY_2P5V,    1.0,   1.0,   2.5, "+2.5V",         890000 },
	{ X_BACKPLANE_SB3,false, POWER_SUPPLY_P15V_RF, 1.0, 2.066,  15.0, "+15V RF",       920000 },
	{ X_BACKPLANE_SB3,false, POWER_SUPPLY_M15V_RF, 1.0, 2.066, -15.0, "-15V RF",       950000 },

	{ ASLX_DUT,       false, 0,0,0,0.0,0 } // terminator
};

//
// Notes regarding the +48 volt check (POWER_SUPPLY_P48V):  
// The resistor network in the SSBA suggests that 48 volts should divide down to 6.86 volts and then be cut in half by the opamp, giving us 
// 3.43.  But there's a little gotcha: the op-amp isn't really an op-amp, its a differential amplifier with an effective input resistance of 24 ohms.
// So instead of having 3 33 ohm resistors in parallel, there's really 3 33 ohm resistors and another 24 ohm resistor in parallel with them.  
// Now, instead of getting 6.86 volts, we have 4.92 volts cut by two in the "op-amp" to 2.46, giving us an attenuation of 19.50.
//

static CCV_STATE PowerCheck (UINT slot)
{
  int sbaSlot = slot;
  BOOL passFlag = TRUE;
	const char *msg;

  int meterInitialized = InitializeMeter();

  tester->DLogTestTitle ("SSBA Power Supply Test");

	if (meterInitialized == 0) {
		msg = "DVM Not responding, Bypassing DVM Measurements";
	}
	else if (meterInitialized == -1)
	{
		msg = "DVM Must be set to Rear Terminals position";
	}
	else {
		msg = "DVM detected";
	}
	passFlag &= tester->DLog(SSBA_AUTONUM, msg, meterInitialized, 0, 1, U_INT, NULL, slot, 0);

	if (meterInitialized==1)
	{
		// All the DVM measurements are on the same (10V) range.
		g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
		tester->WaitmSec(10);

		// Connect DVM to Analog 1/2
		sba->SetDVMRelay    (sbaSlot, SSBA_RELAY_HS_DVM, SBA_RELAY_CLOSE);       // K19
		sba->SetDVMRelay    (sbaSlot, SSBA_RELAY_HF_DVM, SBA_RELAY_CLOSE);       // K18
		sba->SetDVMRelay    (sbaSlot, SSBA_RELAY_LF_DVM, SBA_RELAY_CLOSE);       // K17
		sba->SetDVMRelay    (sbaSlot, SSBA_RELAY_LS_DVM, SBA_RELAY_CLOSE);       // K16

		// Connect MEASURE_OUT output to Analog 1 (Force), Analog 2 (Sense)
		// For SSBA 912-0255-02F04-AA, signal is on page 9, relay is on page 11
		sba->SetAnalogBusMeasureRelay(sbaSlot, SBA_RELAY_ANALOG1_OUT, SBA_RELAY_CLOSE); // K30
		sba->SetAnalogBusMeasureRelay(sbaSlot, SBA_RELAY_ANALOG2_OUT, SBA_RELAY_CLOSE); // K29

		// Connect DVM to Analog 1/2
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE); // K10
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_CLOSE); // K11
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_CLOSE); // K14
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_CLOSE); // K15
		sba->WaitmSec(10); // Combined DVM and Relay delay
	}

	// SPR 100684 - Add check for 48 volts
	// SPR 112611 - some DX systems may have FX1, but don't have a 48V supply
	// SPR 119860 - 48 power supplies are per-cage
	// 48V supply is required when there are PECFX boards in this cage,
	// but can be present with no PECFX

	// Algorithm for SPR 119860:
	//   Measure the 48V power supply
	//   If close to zero, and no PECFX's,
	//     print a "48V supply not detected" message.
	//   else
	//     test to normal limits

	StiInstrumentConfig *testerConfig = StiIDriver::GetInstrumentConfig();
	SYS_TYPE sysType = GetSysType();
	int cage         = (slot / OEM_TESTHEAD_SLOTS);
	int slotsPerCage = testerConfig->GetSysSlotCount(sysType);
	int endOfCage    = (cage * OEM_TESTHEAD_SLOTS) + slotsPerCage;
	bool needs48V    = false;

	for (int i = slot+1; ( !needs48V) && (i < endOfCage); i++)
	{
		TESTHEAD_SLOT_TYPE slotType = tester->GetBoardType(i);
		switch (slotType)
		{
			case TH_SLOT_PECFX:
			case TH_SLOT_PECHD:
			case TH_SLOT_PECHS:
			case TH_SLOT_PECHV:
				needs48V = true;
				break;
			case TH_SLOT_AWGHR:
			case TH_SLOT_AWGHSB:
			case TH_SLOT_DCTM:
			case TH_SLOT_DDP:
			case TH_SLOT_DIGHR:
			case TH_SLOT_DIGHSB:
			case TH_SLOT_DPC:
			case TH_SLOT_DPC2:
			case TH_SLOT_DSPHR:
			case TH_SLOT_DSQ:
			case TH_SLOT_DVM_CHCD:
			case TH_SLOT_EMPTY:
			case TH_SLOT_FACFX:
			case TH_SLOT_FEMCON:
			case TH_SLOT_HCOVI:
			case TH_SLOT_HVDP:
			case TH_SLOT_HVVI:
			case TH_SLOT_HSIO:
			case TH_SLOT_LTXFX:
			case TH_SLOT_MAX:
			case TH_SLOT_OVI:
			case TH_SLOT_PADPS1:
			case TH_SLOT_PECUNKNOWN:
			case TH_SLOT_QFVI:
			case TH_SLOT_QTMU:
			case TH_SLOT_REFCLKFX:
			case TH_SLOT_RF16:
			case TH_SLOT_RF16_EVEN:
			case TH_SLOT_RFEXP:
			case TH_SLOT_RFTRAY:
			case TH_SLOT_SBA:
			case TH_SLOT_SBC:
			case TH_SLOT_SSBA:
			case TH_SLOT_TDIO:
			case TH_SLOT_TMBDFX:
			case TH_SLOT_TMUFX:
			case TH_SLOT_TMU_RIDER:
			case TH_SLOT_UNKNOWN:
			case TH_SLOT_VI16:
			case TH_SLOT_VI16B:
			case TH_SLOT_VS1K:
			case TH_SLOT_AXIA:
			case TH_SLOT_PMUX:
				break;

			// Do not put a default on this switch
			// add new types when the compiler warns you

		} // end switch (slotType)
	} // end for (slot)

	bool hasPocketMux = false;
	bool dutSitePower = true;

	std::string ssbaName = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(sbaSlot)->getName();
	bool isStepBusIII = (ssbaName.find("STEPBUSIII") != std::string::npos);

	for (int idx = 0; powerSupplies[idx].name != NULL; idx++)
	{
		powerSupply &supply = powerSupplies[idx];
		if (supply.ASLx_only && (sysType != SYS_ASLX)) {
			continue; // to next powerSupply
		}
		PowerGroup    group = supply.psGroup;

		string name         = supply.name;
		double expectedV    = supply.level;
		int    testID       = abs(supply.testID);
		double tolerance    = fabs(expectedV) * 0.05; // 5%

		// (The DVM is already connected to the Ssba measurement buffer output).
		// psType    : Selects the mux input for the Ssba measurement buffer input.
		// pmux_state: Selects which voltage (or none) to send to Analog3
		// analog3_in: Connects Analog3 to the Ssba "ABI" mux input.
		//             ABI = Analog Bus Input
		POWER_SUPPLY         psType = (POWER_SUPPLY)0;
		SBA_RELAY_STATE      analog3_in = (SBA_RELAY_STATE)0;
		switch (group)
		{
			case X_BACKPLANE:
				psType           = (POWER_SUPPLY) supply.psType;
				analog3_in       = SBA_RELAY_OPEN;
				break;

			case ASLX_DUT:        // Assume 12V interlock is On
			case ASLX_INTERLOCK:
				if (!dutSitePower) {
					expectedV = 0.0;
					testID++;
					name += " (DutPower Off)";
				}
			case ASLX_BACKPLANE:
				if (!hasPocketMux) {
					// No pocket mux available
					continue; // to next power supply
				}
				psType           = POWER_SUPPLY_ABI; // Connect Analog 3 to SSBA MEASURE_IN
				analog3_in       = SBA_RELAY_CLOSE;
				break;
			case X_BACKPLANE_SB3:
				if (!isStepBusIII)
					continue;
				psType           = (POWER_SUPPLY) supply.psType;
				analog3_in       = SBA_RELAY_OPEN;
				break;
		}

		double loLim        = expectedV - tolerance;
		double hiLim        = expectedV + tolerance;

		// Connect or Disconnect Ssba MEASURE_IN to ANALOG 3
		// Pocket mux does not connect to ANALOG4, no need to close SBA_RELAY_ANALOG4_IN
		sba->SetAnalogBusMeasureRelay(sbaSlot, SBA_RELAY_ANALOG3_IN, analog3_in); // K28
		sba->WaitmSec(10);

		double sbaMeasuredV = sba->PowerSupplyLevel(sbaSlot, psType);
		sbaMeasuredV *= supply.sbaMultiplier;

		// SPR 119860 - Detect the presence of the 48V power supply.
		if ((psType == POWER_SUPPLY_P48V) && (!needs48V) && (fabs(sbaMeasuredV) < tolerance))
		{
			// If the measured value is almost zero, the 48V supply is not installed.
			// This is not a failure unless there is a board that needs it (PECFX)
			// Log the measured value for debugging
			tester->DLogTestMessage(0, "Skipping 48V power test: +48V Power supply not detected");
			tester->DLog(900000, "Power supply not detected",
				sbaMeasuredV, -tolerance, hiLim, U_V, supply.name, sbaSlot, 0);
			continue; // to next supply
		}

		passFlag &= tester->DLog(testID, "SBA Measure", sbaMeasuredV, loLim, hiLim, U_V, name.c_str(), sbaSlot, 0);

		if (meterInitialized==1)
		{
			testID += 10000;
			double DVMMeasuredV;
			g_dcv_meter->make_meter_measurement(DVMMeasuredV);
			DVMMeasuredV *= supply.dvmMultiplier;
			passFlag &= tester->DLog(testID, "DVM Measure", DVMMeasuredV, loLim, hiLim, U_V, name.c_str(), sbaSlot, 0);
		}
	}

	// Disconnect everything

	sba->SetAnalogBusMeasureRelay(sbaSlot, SBA_RELAY_ANALOG1_OUT, SBA_RELAY_OPEN); // K30
	sba->SetAnalogBusMeasureRelay(sbaSlot, SBA_RELAY_ANALOG2_OUT, SBA_RELAY_OPEN); // K29
	sba->SetAnalogBusMeasureRelay(sbaSlot, SBA_RELAY_ANALOG3_IN,  SBA_RELAY_OPEN); // K28
	sba->SetAnalogBusMeasureRelay(sbaSlot, SBA_RELAY_ANALOG4_IN,  SBA_RELAY_OPEN); // K27
	sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); // K10
	sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_OPEN); // K11
	sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_OPEN); // K14
	sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_OPEN); // K15
	sba->SetDVMRelay    (sbaSlot, SSBA_RELAY_HS_DVM, SBA_RELAY_OPEN);       // K19
	sba->SetDVMRelay    (sbaSlot, SSBA_RELAY_HF_DVM, SBA_RELAY_OPEN);       // K18
	sba->SetDVMRelay    (sbaSlot, SSBA_RELAY_LF_DVM, SBA_RELAY_OPEN);       // K17
	sba->SetDVMRelay    (sbaSlot, SSBA_RELAY_LS_DVM, SBA_RELAY_OPEN);       // K16

	sba->WaitmSec(5); // Relay delay

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;

}

extern "C" TESTAPP_API CCV_STATE Power() 
{
	UINT slot = GetSlotNumber();
	if (slot) {
        return PowerCheck(slot);
	}
	return CCV_NOT_RUN;
}

