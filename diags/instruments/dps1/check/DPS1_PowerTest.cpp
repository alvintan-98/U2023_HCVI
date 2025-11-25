/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_PowerTest.cpp
//
// Purpose: Check power
//
// History:
//  03/13/2017 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"                                       // Class definition (must be first #include)
#include "UnisonDiagnosticDrivers.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskLimits
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"
#include "dev/UTLPropertyManager.h"
#include "../common/DPS1_DiagUtil.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"
#include <iomanip>

static const int      MAX_CHANNELS_PER_BOARD = 16;
static const int      SAMPLE_COUNT  = 4096;
static const int      RELAY_DELAY   = 8000;	// 8.0 mS.
static const int      STABLE_DELAY  = 100000;	// 100 mS.
static const double   MEASURE_DELAY = 4.0e-6;
static const double   HIGH_VOLTAGE  = 6.0;
static const double   LOW_VOLTAGE   = 0.0;
static const double   ICLAMP_ADJUST = 0.080;

using namespace LTXC;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace UTL;
using namespace PHX_DPS1::SEG1::HHOG;
using namespace PowerMonTest;

namespace
{
PinML	master_pins;
bool	isGanged(false);
PinML	pwrPins_0;
PinML	pwrPins_32;
enum { NumTestPoints = 3, MaxNumCages = 2, RecoverFromPowerFault = 0x0, CleanupFromPowerFault = 0x1, Enable_BP = 0x2, };
bool cage[MaxNumCages] = { false, false };

    // The limit values in these structures are initialized at compile time.
    // The XML limits are filled in during Execute()

    mydcvPwrMonChInfo mon2ChPowerOn[] =
	{	/* channel     name             powerDownTest expected  loLim   hiLim   factor */
		/* -------   ----------------   ------------- --------  ------  ------  -------*/
		{     0,     "P12V0P",          false,        12.0,     10.20,  13.80,	3.84228	},
	};
	size_t sizeof_mon2ChPowerOn = sizeof(mon2ChPowerOn) / sizeof(mon2ChPowerOn[0]);

    mydcvPwrMonInfo pwrMonInfo_On = {
		/* partName      */ "MAX16046",
		/* busName       */ "CpiB2",
		/* devAddr       */ 0xA4,
		/* numOfChToTest */ sizeof_mon2ChPowerOn,
		/* channels      */ mon2ChPowerOn
	};

    mydcvPwrMonChInfo mon2ChPowerOff[] =
	{	/* channel     name             powerDownTest expected  loLim   hiLim   factor */
		/* -------   ----------------   ------------- --------  ------  ------  -------*/
		{     0,     "P12V0P",          true,         0.0,      -1.50,  1.50,	3.84228	},
	};
	size_t sizeof_mon2ChPowerOff = sizeof(mon2ChPowerOff) / sizeof(mon2ChPowerOff[0]);

    mydcvPwrMonInfo pwrMonInfo_Off = {
		/* partName      */ "MAX16046",
		/* busName       */ "CpiB2",
		/* devAddr       */ 0xA4,
		/* numOfChToTest */ sizeof_mon2ChPowerOff,
		/* channels      */ mon2ChPowerOff
	};

// Writes to the MEAS_CONFIG reg take about 300us for the operation to complete at the hardware level
// (the reg.write returns much faster than that).
// The Shark-Fin relays (and associated circuits) controlled via the CBIT's take about 8ms to settle
void setCBIT(const utl_IPinML &ipins, unsigned mask, bool on)
{
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		int 	chan	= rItr.getInstrRelativeId();

		if (mask & (0x01 << chan))
		{
			reg.setResource(*rItr);

			if (on)
			{
				reg.write(MEAS_CONFIG, MEAS_CONFIG_IDDQ_FET_SW_WE | MEAS_CONFIG_IDDQ_FET_SW);
			}
			else
			{
				reg.write(MEAS_CONFIG, MEAS_CONFIG_IDDQ_FET_SW_WE);
			}
		}
	}
}

void displayCBIT(const utl_IPinML &iPins)
{
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		int 		slot	= rItr.getSlotId();
		int 		chan	= rItr.getInstrRelativeId();
		unsigned	data	= 0;
		reg.setResource(*rItr);
		data = reg.read(MEAS_CONFIG);
		std::cout << "Slot=" << slot << "  chan=" << std::setw(2) << chan+1 << "  CBIT=0x" 
			<< std::setw(4) << std::hex << std::setfill('0') << data << std::dec  <<std::endl;
	}
}

void displayGangConf(const utl_IPinML &iPins)
{
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr)
	{
		int slot = sItr.getSlotId();

		reg.setResource( *sItr );
		unsigned data = reg.read(GANG_CFG_SET);
		std::cout <<"Slot="<< slot << std::hex << "  GANG_CFG_SET=0x" << data << std::dec << std::endl;
	}
}

// vProg is the programmed voltage for each channel of the board.
// iClamp is the total current from all 16 channels of the board.
// mIRange is the measure current range for each bank of ganged channels.
// rLoad is the calculated load resistance.
double calcPower(double const vProg, double const iClamp, double const mIRange, double const rLoad)
{
	// Power calculation formula from the DPS1x SVM Internal Specified Power Limit
	// Ptotal = 16 * ((Iclamp(ch) + 0.18A) * ((Rp + Rload) * Iclamp(ch) + Vprog(ch) + 0.75V))
	double const chanMIRange(mIRange / (MAX_CHANNELS_PER_BOARD/2));
	double Rp(0.0);
	if ( chanMIRange < 2.0 ) Rp = 1.14;
	else if ( chanMIRange < 8.0 ) Rp = 0.13;
	else Rp = 0.03;

	double const chanIClamp(iClamp / MAX_CHANNELS_PER_BOARD);
	double const term1(chanIClamp + 0.18);
	double const term2(Rp + rLoad);
	double const term3(vProg + 0.75);

	double power(term2 * chanIClamp);
	power += term3;
	power *= term1;
	power *= MAX_CHANNELS_PER_BOARD;
	return(power);
}

//***********************************************************************************
//*	Check the correct version of sharkfin is present
//*	- very low power check of the expected current
//***********************************************************************************
bool IsCorrectTestFixtureDetected(const int slot_id, const utl_IPinML& slot_iPins, const PinML& testPin,
				 const int verbose, const char* a_msg)
{
	bool status = true;

	FloatM1D	measureTest(1, 0.0);
	VI.Connect(testPin, VI_TO_DUT, VI_MODE_REMOTE);
	VI.SetMeasureIRange(testPin, 200.0e-3);
	VI.SetClampsI(testPin, 200.0e-3);
	VI.ForceV(testPin, 0.1, 1.5);
	VI.Gate(testPin, VI_GATE_ON);
	DPS1DcvUtil::hdwWait(slot_id, STABLE_DELAY);

	// Turn CBIT 4 high
	setCBIT(slot_iPins, 0x0008, true);
	DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

	// Turn CBIT 6 high to trigger
	setCBIT(slot_iPins, 0x0020, true);
	DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

	VI.MeasureIAverage(testPin,  measureTest, 50.0e-3);
	if (verbose)
	{
		std::cout << "Slot[" << slot_id << "] Sharkfin version check : MI = " << measureTest[SITE_1][0] << std::endl;
	}
	if ( (measureTest[SITE_1][0] <= 40.0e-3) || (60.0e-3 <= measureTest[SITE_1][0]) )
	{
		status = false;
		GenericDlog::DLogFailMessage(slot_id, TR_NO_INT, 0, a_msg, "");
	}

	VI.Gate(testPin, VI_GATE_OFF_LOZ);

	// Clear CBIT 4 & 6
	setCBIT(slot_iPins, 0x0028, false);
	DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

	VI.ForceV(testPin, 0.0, 6.0);
	VI.SetClampsI(testPin, 10.0e-3);
	VI.SetMeasureIRange(testPin, 2.0);
	VI.Disconnect(testPin);
	return(status);
}

void DoPowerFaultRecoveryAction(const int action, const int verbose, const int slot_id, const utl_IPinML& slot_iPins, const PinML& testPins, const int usDelay = 0)
{
// Temporary code for board bringup / debug (TBD = could some portion of this eventually move into the DSP1x driver)

	if ( verbose ) {
		std::cout << "DoPowerFaultRecoveryAction: action= 0x" << std::hex << action << std::dec << ", usDelay= " << usDelay << std::endl;
	}

	unsigned const mask_RecoverFromPowerFault(0x33);

	int const DPS1_PD_RST_DELAY(5000);  // amount of time to allow after performing a reset of the power fault detection circuitry (5ms)

	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(slot_iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	if ( action & CleanupFromPowerFault ) {
		// Perform the steps to restore settings prior to the power fault recovery actions
		// - as if return was from VI.ReadAlarms() power fault error recovery
		VI.SetMeasureIRange(testPins, 55.2);
		setCBIT(slot_iPins, mask_RecoverFromPowerFault, false);
		DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);
	} else {// RecoverFromPowerFault : Perform the steps to recover from the power fault
		// Ground the HS of all channels to be near 0V and
		// Force the output of all channel gate drives negative
		VI.SetClampsI(testPins, 10.0e-3);
		reg.setResource( rsrc );  // select all VI resources for slot_iPins
		// Set VDAC to Zero code (requires Cal bypass mode to be active)
		reg.write(DAC_CSR, DAC_CSR_CAL_BYPASS_MODE_WE | DAC_CSR_CAL_BYPASS_MODE);
		reg.write(DAC_V_REF, DAC_V_REF_VAL_WE);

		// CBIT.Open(cbit_gang_A0);
		// CBIT.Open(cbit_gang_A1);
		// CBIT.Open(cbit_2A_Bank_EN);
		// CBIT.Open(cbit_8A_Bank_EN);
		// CBIT.Open(cbit_trigger);
		setCBIT(slot_iPins, 0xFFFF, false);
		DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

		setCBIT(slot_iPins, mask_RecoverFromPowerFault, true);
		DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

		for ( int t_delay(0); t_delay < usDelay; )
		{
			int delay(usDelay - t_delay);
			if ( STABLE_DELAY < delay ) delay = STABLE_DELAY;
			DPS1DcvUtil::hdwWait(slot_iPins, delay);
			t_delay += delay;
		}
		if ( action & Enable_BP ) {
			GenericDlog::DLogPassMessage(slot_id, TR_NO_INT, 735, "Before PD_RST", "");
		}
		// Issue the Power Fault Reset and wait for it to complete
		reg.write(PWR_CSR, PWR_CSR_PD_RST);
		hwc.usDelay() |= reg.getTag(DPS1_PD_RST_DELAY).get();  // queue a 5ms wait
		hwc.usDelay().wait();
		// Disable Cal bypass mode
		reg.setResource( rsrc );  // select all VI resources for slot_iPins
		reg.write(DAC_CSR, DAC_CSR_CAL_BYPASS_MODE_WE);
	}
}

}  // namespace

LTXC::DCVAPI::DiagStatus DPS1_PowerTest::Execute(const utl_IPinML& iPins)
{
	int           verbose     = 0;
	int           enableBP    = 0;
	int           startDelay  = 0;  // delay in microsecond ticks to wait for SDU DUT Power off to on transition
	int           onDelay     = 0;  // additional delay in microsecond ticks to wait before starting the loadboard detection testing
	int           enableUnderPowerTest = 1; // 1=enable Rload & Full Power testing
	double        rt[NumTestPoints] = {   0.10,      0.20,      0.20      };  // Rload tolerance values
	int           enableOverPowerTest = 1; // 1=enable testing of the H/W OverPower circuitry
	double        percentOverV = 0.0;      // percent change applied to vCalc for the overpower test
	int           P12V0P_OffDelay = 5000000; // additional delay in microsecond ticks to wait for channels to be at state needed prior to issuing PD_RST (min 300mS)
	int           P12V0P_OnDelay  = 5000000; // additional delay in microsecond ticks to wait for P12V0P to come back up after recovery from a power fault
	int           slotWaitId  = -1;
	int           test_id     = 0;
	const bool    is_sim      = LTXC::Core::TesterBusIf().isSimMode();
	const int     gangFactor  = 8; // this test uses 8 channels ganged together

	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();

	//***********************************************************************************
	// NOTE: This is a factory mode test!
	//  - Person running the test is expected to not deviate from the necessary test setup.
	//  - The boards being tested are expected to have passed the checker before running this test.
	// (1) All the channels of the slots being tested must be selected. Otherwise the test may
	//     not work correctly (CBITs used are associated with their respective channels).
	// (2) The "Shark Fin" loadboard does not have EEPROM, so Load Resistor values are
	//     used to detect the loadboard's existance. The user needs to care about mounting
	//     the correct loadboard.
	//***********************************************************************************

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("Power Chk");

	DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	        verbose);
	DCVAPI::DiagSupportAPI::GetCharParameter("EnableBP",	        enableBP);
	DCVAPI::DiagSupportAPI::GetCharParameter("Rt_SVM_7.1",          rt[0]);
	DCVAPI::DiagSupportAPI::GetCharParameter("Rt_SVM_7.2",          rt[1]);
	DCVAPI::DiagSupportAPI::GetCharParameter("Rt_SVM_7.4",          rt[2]);
	DCVAPI::DiagSupportAPI::GetCharParameter("EnableOverPowerTest", enableOverPowerTest);
	DCVAPI::DiagSupportAPI::GetCharParameter("P12V0P_OffDelay",     P12V0P_OffDelay);
	DCVAPI::DiagSupportAPI::GetCharParameter("P12V0P_OnDelay",      P12V0P_OnDelay);

	mydcvPwrMonChInfo *infoPwrOn  = mon2ChPowerOn;
	mydcvPwrMonChInfo *infoPwrOff = mon2ChPowerOff;
	size_t             sizePwrOn  = sizeof_mon2ChPowerOn;
	size_t             sizePwrOff = sizeof_mon2ChPowerOff;

	// Get the limits from the .xml file
	bool testLimitsFound(true);
	for ( unsigned int i = 0; i < sizePwrOn; ++i, ++infoPwrOn )
	{
		std::string limitName("OnLimit");
		limitName += infoPwrOn->voltageName;
		bool foundLimit = DiagSupportLib::GetTaskLimits(limitName.c_str(),
			infoPwrOn->voltageExpt, infoPwrOn->volLowLimit, infoPwrOn->volHighLimit,
			infoPwrOn->voltageExpt, infoPwrOn->volLowLimit, infoPwrOn->volHighLimit);
		if ( !foundLimit ) {
			testLimitsFound = false;
			std::ostringstream buff;
			buff << "Could not find limit " << '"' << limitName << '"' << " in XML file - Aborting!";
			GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, buff.str().c_str(), "");
		}
	}

	for ( unsigned int i = 0; i < sizePwrOff; ++i, ++infoPwrOff )
	{
		std::string limitName("OffLimit");
		limitName += infoPwrOff->voltageName;
		bool foundLimit = DiagSupportLib::GetTaskLimits(limitName.c_str(),
			infoPwrOff->voltageExpt, infoPwrOff->volLowLimit, infoPwrOff->volHighLimit,
			infoPwrOff->voltageExpt, infoPwrOff->volLowLimit, infoPwrOff->volHighLimit);
		if ( !foundLimit ) {
			testLimitsFound = false;
			std::ostringstream buff;
			buff << "Could not find limit " << '"' << limitName << '"' << " in XML file - Aborting!";
			GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, buff.str().c_str(), "");
		}
	}
	if ( !testLimitsFound ) {
		return  DCVAPI::DIAGSTATUS_FAIL;
	}

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

 	PinGroupFilter	filtGrpBySlot(iPins, 1);	// Select all available channels on the slot
   	utl_IPinML 	pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());
	SlotIPinMLMap	pinPerSlotMap(filtGrpBySlot.SlotPinMLGroupMap());

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = pinPerSlotMap.begin(); slotItr != pinPerSlotMap.end(); ++slotItr)
	{
		int slot_id = ((*slotItr).first);   
		int cage_id = slot_id / 32;

		if ( (0 <= cage_id) && (cage_id < MaxNumCages) )
		{
			cage[cage_id] = true;
		}
		else
		{
			std::ostringstream buff;
			buff << "Slot " << slot_id << " maps to Cage " << cage_id << " which is not supported by this test - Aborting!";
			GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, buff.str().c_str(), "");
			return  DCVAPI::DIAGSTATUS_FAIL;
		}
	}

	if (cage[0])
	{
		PinM pwrPin1_0( "Slot0_P5V_1" );
		PinM pwrPin2_0( "Slot0_N5V_1" );
   		PinM pwrPin3_0( "Slot0_P12V_1" );
   		if ( pwrPin1_0.Valid() && pwrPin2_0.Valid() && pwrPin3_0.Valid() )
		{
   			slotWaitId = 0;
   			pwrPins_0  = pwrPin1_0;
   			pwrPins_0 += pwrPin2_0;
   			pwrPins_0 += pwrPin3_0;
		}
		else
		{
			cage[0] = false;
			GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, "Slot 0 SDU resources not found: P5V_1, N5V_1 or P12V_1.","");
		}
	}

	if (cage[1])
	{
		PinM pwrPin1_32( "Slot32_P5V_1" );
		PinM pwrPin2_32( "Slot32_N5V_1" );
   		PinM pwrPin3_32( "Slot32_P12V_1" );
   		if ( pwrPin1_32.Valid() && pwrPin2_32.Valid() && pwrPin3_32.Valid() )
		{
   			slotWaitId = 32;
   			pwrPins_32  = pwrPin1_32;
   			pwrPins_32 += pwrPin2_32;
   			pwrPins_32 += pwrPin3_32;
		}
		else
		{
			cage[1] = false;
			GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, "Slot 32 SDU resources not found: P5V_1, N5V_1 or P12V_1.","");
		}
	}

	if (verbose)
	{
		std::cout << "EnableBP = " << enableBP << std::endl;
		std::cout << "Rt_SVM_7.1 = " << rt[0] << ", Rt_SVM_7.2 = " << rt[1] << ", Rt_SVM_7.4 = " << rt[2] << std::endl;
		std::cout << "EnableOverPowerTest = " << enableOverPowerTest<< std::endl;
		std::cout << "P12V0P_OffDelay = " << P12V0P_OffDelay << std::endl;
		std::cout << "P12V0P_OnDelay = " << P12V0P_OnDelay << std::endl;
	}

	if ((0 < startDelay) && (0 <= slotWaitId))
	{
		// allow for min SDU off to on time
		for ( int delay(0); delay < startDelay; )
		{
			int usDelay(startDelay - delay);
			if ( STABLE_DELAY < usDelay ) usDelay = STABLE_DELAY;
			DPS1DcvUtil::hdwWait(slotWaitId, usDelay);
			delay += usDelay;
		}
	}
	if (cage[0])
	{
   		SYS.EnableDUTPower( pwrPins_0 );
	}
	if (cage[1])
	{
   		SYS.EnableDUTPower( pwrPins_32 );
	}
	if (0 <= slotWaitId)
	{
		DPS1DcvUtil::hdwWait(slotWaitId, STABLE_DELAY+10000); // 110 mS, value determined by H/W scope shots
		if (0 < onDelay)
		{
			for ( int delay(0); delay < onDelay; )
			{
				int usDelay(onDelay - delay);
				if ( STABLE_DELAY < usDelay ) usDelay = STABLE_DELAY;
				DPS1DcvUtil::hdwWait(slotWaitId, usDelay);
				delay += usDelay;
			}
		}
	}

	double             vforce_rlb_detect[NumTestPoints] = { 1.5,	0.8,	0.5	};
	double   const     vrange_rlb_detect[NumTestPoints] = { 1.5,	1.5,	1.5	};
	double   const    iexpect_rlb_detect[NumTestPoints] = { 5.6,	47.38,	53.64	};
	double   const Itolerance_rlb_detect[NumTestPoints] = { 0.05,	0.10,	0.10	};
	double   const Ptolerance_rlb_detect[NumTestPoints] = { 0.15,	0.15,	0.15	};
	double   const    mirange_rlb_detect[NumTestPoints] = { 8.0,	64.0,	64.0	};
	double   const     iclamp_rlb_detect[NumTestPoints] = { 8.0,	64.0,	64.0	};

	double                   rTarget[NumTestPoints] = { 0.266698,	0.016339,	0.009033	};  // expected Rload (Load Resistor + Path resistance) values
	double                rtolerance[NumTestPoints] = { 0.10,	0.20,	0.20	};  // percentage values for validating Rload values

	//*******************************************************************
	// PinM cbit_gang_A0    ("Slot#_CBIT_1");
	// PinM cbit_gang_A1    ("Slot#_CBIT_2");
	// PinM cbit_2A_Bank_EN ("Slot#_CBIT_3");
	// PinM cbit_8A_Bank_EN ("Slot#_CBIT_4");
	// PinM cbit_trigger    ("Slot#_CBIT_6");
	// *******************************************************************

	unsigned const              mask[NumTestPoints] = { 0x0B,	0x06,	0x07	};  // causes the desired load resistor to be selected

	//********************************************************************
	// Configuration:
	// - The Bank and Gang values are in terms of the Shark-Fin configuration controlled by the CBIT's.
	// SVM 7.1 -> 132.0W (6.0V @ 22A) => 121.43W (6.0948V @ 21.28A), 8A Bank, 8x gang
	// SVM 7.2 ->  91.2W (1.2V @ 76A) =>  96.30W (1.3200V @ 75.28A), 2A Bank, 4x gang
	// SVM 7.4 ->  73.6W (0.8V @ 92A) =>  75.48W (0.9000V @ 89.28A), 2A Bank, 8x gang
	// - The FV and IClamp values chosen should guarantee current clamp occurs as well as avoiding
	//   over power condition from being prevented by the SW & FW. All these values came from H/W team.
	//*********************************************************************

	double       vforce[NumTestPoints]  = { 6.0948,		1.3200,		0.9000		};
	double const vrange[NumTestPoints]  = { 6.0,		1.5,		1.5		};
	double const vMAX[NumTestPoints]    = { 6.0948,		1.5237,		1.5237		};
	double const irange[NumTestPoints]  = { 16.0,		64.0,		64.0		};
	double       iclamp[NumTestPoints]  = { 10.64,		37.64,		44.64		};  // = itarget / 2
	double       itarget[NumTestPoints]    = { 21.28,	75.28,		89.28		};
	double       Itolerance[NumTestPoints] = { 0.15,	0.10,		0.10		};
	double       Pexpect[NumTestPoints]    = { 121.296,	95.68644,	74.30035	};
	double       Ptolerance[NumTestPoints] = { 0.15,	0.20,		0.15		};

	for (slotItr = pinPerSlotMap.begin(); slotItr != pinPerSlotMap.end(); ++slotItr)
	{
		int slot_id = ((*slotItr).first);   
		int cage_id = slot_id / 32;
		if ( !cage[cage_id] )
		{
			GenericDlog::DLogFailMessage(slot_id, TR_NO_INT, 0, "Slot not tested due to missing SDU resources.","");
			continue;
		}

		utl_IPinML slot_iPins = ((*slotItr).second);   
		PinML      allPins    = UTL_GetPinMLFromPgid(slot_iPins.GetPgid());

		PinML      pin_valid[MAX_CHANNELS_PER_BOARD];
		for (PinMLIter pinMlItr = allPins.Begin(); !pinMlItr.End(); ++pinMlItr)
		{
			PinML          pin_local    = *pinMlItr;
			utl_IPinML     pinml_local  = UTL_GetInternalPinML(pin_local);
			utl_IPinMLIter pinItr_local = pinml_local.Begin();
			int            chan_id      = pinItr_local->GetBoardChannel();

			pin_valid[chan_id] = *pinMlItr;
		}

		VI.SetMeasureFilter(allPins, VI_FILTER_LOW_PASS, 65.9e3);
		VI.SetMeasureSamples(allPins, SAMPLE_COUNT);
		VI.SetMeasureDelay(allPins, MEASURE_DELAY);

		IntM1D kalarms = VI.ReadAlarms(allPins, VI_ALARM_ALLBITS);  // Try to clear all possible alarm signals
		if (verbose)
		{
			std::cout << "Initial state, Detected Alarms (before clearing) = " << kalarms << std::endl;
		}
		kalarms = VI.ReadAlarms(allPins);
		if (verbose)
		{
			std::cout << "Initial state, Detected Alarms (after clearing) = " << kalarms << std::endl;
		}

		if ( !IsCorrectTestFixtureDetected(slot_id, slot_iPins, pin_valid[0], verbose,
							"Check sharkfin loadboard. Require -01 sharkfin") )
		{
			VI.Initialize(allPins);
			DPS1DcvUtil::hdwWait(slot_id, 10000); // 10 mS
			continue;
		}

		PinML	master_ch_1      = pin_valid[0];
		PinML	master_ch_9      = pin_valid[8];
		PinML	slave_ch_1       = pin_valid[1]  + pin_valid[2]  + pin_valid[3]  +
		                           pin_valid[4]  + pin_valid[5]  + pin_valid[6]  +
		                           pin_valid[7] ;
		PinML	slave_ch_9       = pin_valid[9]  + pin_valid[10] + pin_valid[11] +
		                           pin_valid[12] + pin_valid[13] + pin_valid[14] +
		                           pin_valid[15] ;
   		utl_IPinML master_iPins1 = UTL_GetInternalPinML(master_ch_1);
   		utl_IPinML master_iPins9 = UTL_GetInternalPinML(master_ch_9);

		const Core::Resource rsrc1(master_iPins1.GetFilteredTesterBusResource());
		const Core::Resource rsrc9(master_iPins9.GetFilteredTesterBusResource());

		master_pins = master_ch_1 + master_ch_9;

		// Must be done before set config
		// VI.Gate(allPins, VI_GATE_OFF_LOZ);
		// VI.Disconnect(allPins);
		VI.Initialize(allPins);
		DPS1DcvUtil::hdwWait(slot_id, 10000); // 10 mS

		bool execute_subtest(true);
		double Rload_Overpower(enableUnderPowerTest ? 0.0 : rTarget[2]);

		for (int subtest(0); enableUnderPowerTest && execute_subtest && (subtest < NumTestPoints); ++subtest)
		{
			char message[80];

			// Impose Char Parameter values
			rtolerance[subtest] = rt[subtest];

			//**********************************************************************
			// Flush CBITs
			// CBIT.Open(cbit_gang_A0);
			// CBIT.Open(cbit_gang_A1);
			// CBIT.Open(cbit_2A_Bank_EN);
			// CBIT.Open(cbit_8A_Bank_EN);
			// CBIT.Open(cbit_trigger);
			// **********************************************************************
			setCBIT(slot_iPins, 0xFFFF, false);
			DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

			// Perform the test of the Rload that will be used for the SVM test
			// subtest 0 uses master_ch_1 unganged; subtest 1 & 2 uses master_ch_1 ganged by 8

			const int rlb_gangFactor((0 == subtest) ? 1 : gangFactor);
			double expect_val_rlb_detect(iexpect_rlb_detect[subtest] / rlb_gangFactor);

			// Compensate for the extra 80mA per channel of Iclamp programmed by the driver
			double nominalIclamp_rlb_detect(iclamp_rlb_detect[subtest] - (ICLAMP_ADJUST * rlb_gangFactor));

			if (verbose)
			{
				switch (subtest)
				{
					case 0:	sprintf(message, "SVM 7.1");
						break;
					case 1: sprintf(message, "SVM 7.2");
						break;
					case 2: sprintf(message, "SVM 7.4");
						break;
					default: sprintf(message, "SVM ???");
						break;
				}
				std::cout << message << " Rload determination : vrange = " << vrange_rlb_detect[subtest] << ",  irange = " << mirange_rlb_detect[subtest] << ",  ";
				std::cout << "iclamp(nominal) = " << nominalIclamp_rlb_detect << ",  ";
				std::cout << "iclamp = " << iclamp_rlb_detect[subtest] << ",  itarget = " << iexpect_rlb_detect[subtest] << std::endl;
			}

			VI.SetConfig(master_ch_1, vrange_rlb_detect[subtest], mirange_rlb_detect[subtest]);
			isGanged = true;
			DPS1DcvUtil::hdwWait(slot_id, 1000); // 1 mS

			VI.Connect(master_ch_1, VI_TO_DUT, VI_MODE_REMOTE);
			VI.SetMeasureIRange(master_ch_1, mirange_rlb_detect[subtest]);
			VI.SetClampsI(master_ch_1, nominalIclamp_rlb_detect);

			FloatM1D	measure1(1, iexpect_rlb_detect[subtest]);
			FloatM1D	measure9(1, 0.0);

			VI.ForceV(master_ch_1, vforce_rlb_detect[subtest], vrange_rlb_detect[subtest]);

			// CBIT.Close(cbit_gang_A0);
			// CBIT.Close(cbit_gang_A1);
			// CBIT.Close(cbit_8A_Bank_EN);
			setCBIT(slot_iPins, mask[subtest], true);
			DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

			// CBIT.Close(cbit_trigger);
			setCBIT(slot_iPins, 0x20, true);
			DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

			DPS1DcvUtil::hdwWait(slot_id, STABLE_DELAY);  // The value of this delay is critical to getting a good measurement

			VI.Gate(master_ch_1, VI_GATE_ON);
			DPS1DcvUtil::hdwWait(slot_id, STABLE_DELAY);

			VI.MeasureIAverage(master_ch_1, measure1, iexpect_rlb_detect[subtest]);

			if (verbose)
			{
				displayGangConf(slot_iPins);
				displayCBIT(slot_iPins);

				std::cout << "Vforce = " << vforce_rlb_detect[subtest] << ", Expected I = " << expect_val_rlb_detect << std::endl;
				if ( 1 < rlb_gangFactor )
				{
					FloatM2D expect_ganged_curr(rlb_gangFactor, rlb_gangFactor, expect_val_rlb_detect);
					FloatM2D actual_ganged_curr(rlb_gangFactor, rlb_gangFactor, 0.0);

					VIDIAG.ReadMeasureGanged(master_ch_1, actual_ganged_curr, expect_ganged_curr);

					for (int n = 0; n < rlb_gangFactor; n++)
						std::cout << "chan=" << std::setw(2) << n+1 << "  I= " << actual_ganged_curr[SITE_1][0][n] << std::endl;
				}
			}

			switch (subtest)
			{
				case 0:	sprintf(message, "SVM 7.1 LBCK Power Fault Status");
						break;
				case 1: sprintf(message, "SVM 7.2 LBCK Power Fault Status");
						break;
				case 2: sprintf(message, "SVM 7.4 LBCK Power Fault Status");
						break;
				default: sprintf(message, "SVM ??? LBCK Power Fault Status");
						break;
			}

			// Check if a Power Fault occurred (at this point, do not attempt to recover from alarms that were detected)
			IntM1D alarms = VI.ReadAlarms(master_ch_1, VI_ALARM_NONE);
			int gate_alarm_state((alarms & VI_ALARM_GATE).AnyEqual(VI_ALARM_GATE) ? 1 : 0);
			if ( verbose && alarms.AnyGreater(VI_ALARM_NONE) )
				std::cout << "Detected Alarms = " << alarms << std::endl;

			GenericDlog::DLog(100 + subtest * 10, slot_id, TR_NO_INT, gate_alarm_state, 0, 0, 0,
						DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, message);

			switch (subtest)
			{
				case 0:	sprintf(message, "8A Bank, 8X gang, Current Output");
						break;
				case 1: sprintf(message, "2A Bank, 4X gang, Current Output");
						break;
				case 2: sprintf(message, "2A Bank, 8X gang, Current Output");
						break;
				default: sprintf(message, "??? Bank, ??? gang, Current Output");
						break;
			}

			double itotal = measure1[SITE_1][0];
			double const rcalc  = vforce_rlb_detect[subtest] / itotal;
			double Pdelivered(itotal * itotal * rcalc);  // Pdelivered = I2R
			double Pexpect_rlb_detect = vforce_rlb_detect[subtest] * iexpect_rlb_detect[subtest];

			// Save the load value that will be used for the Overpower test
			if ( (NumTestPoints-1) == subtest )
				Rload_Overpower = rcalc;

			double 	ulim	= iexpect_rlb_detect[subtest] * (1 + Itolerance_rlb_detect[subtest]);
			double 	llim	= iexpect_rlb_detect[subtest] * (1 - Itolerance_rlb_detect[subtest]);

			int index	= 0;
			if ( verbose )
			{
				for (Core::RsrcItemIter rItr(rsrc1); !rItr.atEnd(); ++rItr)
				{
					int 	chan	= rItr.getInstrRelativeId();
					int 	slot	= rItr.getSlotId();

					GenericDlog::DLog(200 + subtest * 10, slot, chan+1, measure1[SITE_1][index], 
								iexpect_rlb_detect[subtest], llim, ulim,
								DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP, message);
					index++;
				}

				ulim = Pexpect_rlb_detect * (1 + Ptolerance_rlb_detect[subtest]);
				llim = Pexpect_rlb_detect * (1 - Ptolerance_rlb_detect[subtest]);

				GenericDlog::DLog(200 + subtest * 10 + 3, slot_id, TR_NO_INT, Pdelivered, 
								Pexpect_rlb_detect, llim, ulim,
								DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_WATT, "Delivered Power");

				std::cout << "vforce = " << vforce_rlb_detect[subtest] << ",  measI1 = " << itotal << std::endl;
				std::cout << "calculated resistance = vforce / measI1 = " << rcalc << std::endl;
			}

			double const rGoodMin(rTarget[subtest] * (1.0 - rtolerance[subtest]));
			double const rGoodMax(rTarget[subtest] * (1.0 + rtolerance[subtest]));
			//bool rcalcGood((rGoodMin <= rcalc) && (rcalc <= rGoodMax));

			bool const rcalcGood = GenericDlog::DLog(300 + subtest * 10, slot_id, TR_NO_INT, rcalc,
							rTarget[subtest], rGoodMin, rGoodMax,
							DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_OHM,
							"R calculated");

			VI.ForceV(master_ch_1, 0.0, vrange_rlb_detect[subtest]);
			DPS1DcvUtil::hdwWait(slot_id, 2000); // 2 mS - allow time for the voltage to bleed down via Isink

			// CBIT.Open(cbit_trigger);
			setCBIT(slot_iPins, 0x20, false);
			DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

			// Handle Power Fault (and any other alarms that were detected)
			VI.ReadAlarms(master_ch_1);

			VI.Gate(master_ch_1, VI_GATE_OFF_LOZ);
			VI.Disconnect(master_ch_1);
			DPS1DcvUtil::hdwWait(slot_id, 5000); // 5 mS

			VI.SetConfigIndependent(master_ch_1);  // This also restores the MI range and IClamps to their default values
			isGanged = false;
			DPS1DcvUtil::hdwWait(slot_id, 1000); // 1 mS

			if ( !rcalcGood )
			{
 				// Skip remaining testing of this slot if rcalc error exceeds tolerance
				GenericDlog::DLogFailMessage(slot_id, TR_NO_INT, 0, "Check loadboard. Incorrect test conditions; skipping remaining test for this slot","");
				execute_subtest = false;
				continue;
			}

			// Perform the test of the SVM condtions
			// master_pins		= 	master_ch_1 + master_ch_9;

			setCBIT(slot_iPins, 0xFFFF, false);
			DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

			// Compensate for the extra 80mA per channel of Iclamp programmed by the driver
			double nominalIclamp(iclamp[subtest] - (ICLAMP_ADJUST * gangFactor));  // value used for the SVM test cases

			if (verbose)
			{
				switch (subtest)
				{
					case 0:	sprintf(message, "SVM 7.1");
						break;
					case 1: sprintf(message, "SVM 7.2");
						break;
					case 2: sprintf(message, "SVM 7.4");
						break;
					default: sprintf(message, "SVM ???");
						break;
				}
				std::cout << message << " Full Power Test : vrange = " << vrange[subtest] << ",  irange = " << irange[subtest] << ",  ";
				std::cout << "iclamp(nominal) = " << nominalIclamp << ",  ";
				std::cout << "iclamp = " << iclamp[subtest] << ",  itarget = " << itarget[subtest] << std::endl;
			}

			VI.SetConfig(master_pins, vrange[subtest], irange[subtest]);
			isGanged = true;
			DPS1DcvUtil::hdwWait(slot_id, 1000); // 1 mS

			VI.Connect(master_pins, VI_TO_DUT, VI_MODE_REMOTE);
			VI.SetMeasureIRange(master_pins, irange[subtest]);
			VI.SetClampsI(master_pins, nominalIclamp);

			if ( vrange[subtest] < vforce[subtest] )
			{
				// disable constraint checking for FV exceeds Range so that we can do the test point
				drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(false);
			}
			VI.ForceV(master_pins, vforce[subtest], vrange[subtest]);
			if ( vrange[subtest] < vforce[subtest] )
			{
				drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(true);
			}

			// CBIT.Close(cbit_gang_A0);
			// CBIT.Close(cbit_gang_A1);
			// CBIT.Close(cbit_8A_Bank_EN);
			setCBIT(slot_iPins, mask[subtest], true);
			DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

			// CBIT.Close(cbit_trigger);
			setCBIT(slot_iPins, 0x20, true);
			DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

			DPS1DcvUtil::hdwWait(slot_id, STABLE_DELAY);  // The value of this delay is critical to getting a good measurement

			VI.Gate(master_pins, VI_GATE_ON);
			DPS1DcvUtil::hdwWait(slot_id, STABLE_DELAY);

			VI.MeasureIAverage(master_ch_1, measure1, iclamp[subtest]);
			VI.MeasureIAverage(master_ch_9, measure9, iclamp[subtest]);
			itotal = measure1[SITE_1][0] + measure9[SITE_1][0];

			if (verbose)
			{
				displayGangConf(slot_iPins);
				displayCBIT(slot_iPins);

				double iexpect(iclamp[subtest] / gangFactor);
				std::cout << "Vforce = " << vforce[subtest] << ", Expected I = " << iexpect << std::endl;
				FloatM2D expect_ganged_curr(gangFactor, gangFactor, iexpect);
				FloatM2D actual_ganged_curr(gangFactor, gangFactor, 0.0);

				VIDIAG.ReadMeasureGanged(master_ch_1, actual_ganged_curr, expect_ganged_curr);

				for (int n = 0; n < gangFactor; n++)
					std::cout << "chan=" << std::setw(2) << n+1 << "  I= " << actual_ganged_curr[SITE_1][0][n] << std::endl;

				VIDIAG.ReadMeasureGanged(master_ch_9, actual_ganged_curr, expect_ganged_curr);

				for (int n = 0; n < gangFactor; n++)
					std::cout << "chan=" << std::setw(2) << n+8+1 << "  I= " << actual_ganged_curr[SITE_1][0][n] << std::endl;
			}

			// Check if a Power Fault occurred (at this point, do not attempt to recover from alarms that were detected)
			alarms = VI.ReadAlarms(master_pins, VI_ALARM_NONE);
			gate_alarm_state = (alarms & VI_ALARM_GATE).AnyEqual(VI_ALARM_GATE) ? 1 : 0;
			if ( verbose && alarms.AnyGreater(VI_ALARM_NONE) )
				std::cout << "Detected Alarms = " <<  alarms << std::endl;

			GenericDlog::DLog(500 + subtest * 10, slot_id, TR_NO_INT, gate_alarm_state, 0, 0, 0,
						DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
						"Power Fault Status");

			int const clamp_alarm_mask(VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP);
			for ( int bank(0); bank < 2; ++bank )
			{
				int chan = (0 == bank) ? rsrc1.getFirstResourceItem().getInstrRelativeId() :
							 rsrc9.getFirstResourceItem().getInstrRelativeId();

				int clamp_alarm_state = (clamp_alarm_mask == (alarms[SITE_1][bank] & clamp_alarm_mask)) ? 1 : 0;

				GenericDlog::DLog(500 + subtest * 10 + (bank + 1), slot_id, chan+1, clamp_alarm_state, 1, 1, 1,
							DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
							"Clamp Alarm Status");
			}

			switch (subtest)
			{
				case 0:	sprintf(message, "8A Bank, 8X gang, Calibrated Current Output");
					break;
				case 1: sprintf(message, "2A Bank, 4X gang, Calibrated Current Output");
					break;
				case 2: sprintf(message, "2A Bank, 8X gang, Calibrated Current Output");
					break;
				default: sprintf(message, "??? Bank, ??? gang, Calibrated Current Output");
						break;
			}

			if ( verbose )
			{
				ulim	= iclamp[subtest] * (1.0 + Itolerance[subtest]);
				llim	= iclamp[subtest] * (1.0 - Itolerance[subtest]);

				index	= 0;
				for (Core::RsrcItemIter rItr(rsrc1); !rItr.atEnd(); ++rItr)
				{
					int 	chan	= rItr.getInstrRelativeId();
					int 	slot	= rItr.getSlotId();

					GenericDlog::DLog(600 + subtest * 10, slot, chan+1, measure1[SITE_1][index], 
								iclamp[subtest], llim, ulim,
								DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP, message);
					index++;
				}
				index	= 0;
				for (Core::RsrcItemIter rItr(rsrc9); !rItr.atEnd(); ++rItr)
				{
					int 	chan	= rItr.getInstrRelativeId();
					int 	slot	= rItr.getSlotId();

					GenericDlog::DLog(600 + subtest * 10 + 1, slot, chan+1, measure9[SITE_1][index], 
								iclamp[subtest], llim, ulim,
								DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP, message);
					index++;
				}

				ulim *= 2.0;  // = itarget[subtest] * (1.0 - Itolerance[subtest]);
				llim *= 2.0;  // = itarget[subtest] * (1.0 + Itolerance[subtest]);

				GenericDlog::DLog(600 + subtest * 10 + 2, slot_id, TR_NO_INT, itotal, 
							itarget[subtest], llim, ulim,
							DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP, message);

				switch (subtest)
				{
					case 0:	sprintf(message, "SVM 7.1");
						break;
					case 1: sprintf(message, "SVM 7.2");
						break;
					case 2: sprintf(message, "SVM 7.4");
						break;
					default: sprintf(message, "SVM ???");
						break;
				}
				double const Pboard = calcPower(vforce[subtest], itarget[subtest], irange[subtest], rcalc);
				std::cout << message << " : Pboard = " <<  Pboard << std::endl;
			}

			double P_expect = itarget[subtest] * itarget[subtest] * rcalc;
			Pdelivered = itotal * itotal * rcalc;  // Pdelivered = I2R
			ulim = Pexpect[subtest] * (1.0 + Ptolerance[subtest]);
			llim = Pexpect[subtest] * (1.0 - Ptolerance[subtest]);
			GenericDlog::DLog(600 + subtest * 10 + 3, slot_id, TR_NO_INT, Pdelivered, 
						Pexpect[subtest], llim, ulim,
						DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_WATT, "Delivered Power");

			VI.ForceV(master_pins, 0.0, vrange[subtest]);
			DPS1DcvUtil::hdwWait(slot_id, 2000); // 2 mS - allow time for the voltage to bleed down via the Isink

			// CBIT.Open(cbit_trigger);
			setCBIT(slot_iPins, 0x20, false);
			DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

			// Handle Power Fault (and any other alarms that were detected)
			VI.ReadAlarms(master_pins);

			VI.Gate(master_pins, VI_GATE_OFF_LOZ);
			VI.Disconnect(master_pins);
			DPS1DcvUtil::hdwWait(slot_id, 5000); // 5 mS

			VI.SetConfigIndependent(master_pins);  // This also restores the MI range and IClamps to their default values
			isGanged = false;
			DPS1DcvUtil::hdwWait(slot_id, 1000); // 1 mS
		}

		// CBIT.Open(cbit_gang_A0);
		// CBIT.Open(cbit_gang_A1);
		// CBIT.Open(cbit_2A_Bank_EN);
		// CBIT.Open(cbit_8A_Bank_EN);
		// CBIT.Open(cbit_trigger);
		setCBIT(slot_iPins, 0xFFFF, false);
		DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

		// If conditions are suitable for testing the hardware overpower circuitry, then test it.
		if ( execute_subtest && enableOverPowerTest )
		{
			unsigned const mask_Overpower(0x07);  // causes the desired load resistor to be selected
			double const vf_Overpower(1.1);  // target value for achieving overpower, max = 1.5
			double const vrange_Overpower(1.5);
			double const mirange_Overpower(64.0);
			double const itarget_Overpower(6.9 * MAX_CHANNELS_PER_BOARD);
			double const iclamp_Overpower(itarget_Overpower / 2.0);

			double overVforce = itarget_Overpower * Rload_Overpower;  // aka Vcalc
			if ( overVforce < vf_Overpower )
				overVforce = vf_Overpower;

			// prepare to force more than the calculated FV to get the desired current and ensure the current clamps are engaged
			overVforce *= (1.0 + percentOverV);
			if ( vrange_Overpower < overVforce ) { // limit the FV value to its max
				if (verbose)
					std::cout << "WARNING: overVforce = " << overVforce << " exceeds Vrange, imposing Vrange limit!" << std::endl;
				overVforce = vrange_Overpower;
			}
			double const Pboard = calcPower(overVforce, itarget_Overpower, mirange_Overpower, Rload_Overpower);

			if (verbose)
			{
				std::cout << "OverPower Test : Pboard = " << Pboard << ", vf = " << overVforce << ", ";
				std::cout << "vrange = " << vrange_Overpower << ",  irange = " << mirange_Overpower << ",  ";
				std::cout << "iclamp = " << iclamp_Overpower << ",  itarget = " << itarget_Overpower << ",  Rload = " << Rload_Overpower << std::endl;
				// Check that the P12V0P rail is up and datalog it
				MyDcvPowerMonitor::doPowerMonitorTest(pwrMonInfo_On, master_iPins1);
			}

			// master_pins		= 	master_ch_1 + master_ch_9;
			VI.SetConfig(master_pins, overVforce, iclamp_Overpower);
			isGanged = true;
			DPS1DcvUtil::hdwWait(slot_id, 1000); // 1 mS

			VI.Connect(master_pins, VI_TO_DUT, VI_MODE_REMOTE);
			VI.SetMeasureIRange(master_pins, iclamp_Overpower);
			VI.SetClampsI(master_pins, iclamp_Overpower);
			VI.ForceV(master_pins, overVforce);

			// Bypass the S/W & Firmware interlocks so that an overpower condition can be reached
			VIDIAG.SetPowerOverloadInterlock(master_pins, false);

			// setup Sharkfin loads to perform the overpower test
			setCBIT(slot_iPins, mask_Overpower, true);
			DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

			// CBIT.Close(cbit_trigger);
			setCBIT(slot_iPins, 0x20, true);
			DPS1DcvUtil::hdwWait(slot_id, RELAY_DELAY);

			DPS1DcvUtil::hdwWait(slot_id, STABLE_DELAY);  // The value of this delay is critical to getting a good measurement

			VI.Gate(master_pins, VI_GATE_ON);  // This should cause the H/W Overpower circuit to trip
			DPS1DcvUtil::hdwWait(slot_id, STABLE_DELAY);

			// Check that the overpower was detected and datalog it
			// (at this point, do not attempt to recover from alarms that were detected)
			IntM1D alarms = VI.ReadAlarms(master_pins, VI_ALARM_NONE);
			int gate_alarm_state = (alarms & VI_ALARM_GATE).AnyEqual(VI_ALARM_GATE) ? 1 : 0;
			if ( verbose && alarms.AnyGreater(VI_ALARM_NONE) )
				std::cout << "Detected Alarms @ H/W Overpower = " << alarms << std::endl;

			GenericDlog::DLog(700, slot_id, TR_NO_INT, gate_alarm_state, 1, 1, 1,
					DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
					"Power Fault Status");

			if ( verbose && !gate_alarm_state )
			{
				char const *message = "2A Bank, 8X gang, Calibrated Current Output";
				FloatM1D	measure1(1, 0.0);
				FloatM1D	measure9(1, 0.0);

				VI.MeasureIAverage(master_ch_1, measure1, iclamp_Overpower);
				VI.MeasureIAverage(master_ch_9, measure9, iclamp_Overpower);
				double itotal = measure1[SITE_1][0] + measure9[SITE_1][0];

				double ulim = iclamp_Overpower * 1.1;
				double llim = iclamp_Overpower * 0.9;

				int index(0);
				for (Core::RsrcItemIter rItr(rsrc1); !rItr.atEnd(); ++rItr)
				{
					int 	chan	= rItr.getInstrRelativeId();
					int 	slot	= rItr.getSlotId();

					GenericDlog::DLog(710 + index, slot, chan+1, measure1[SITE_1][index], 
								iclamp_Overpower, llim, ulim,
								DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP, message);
					index++;
				}
				index = 0;
				for (Core::RsrcItemIter rItr(rsrc9); !rItr.atEnd(); ++rItr)
				{
					int 	chan	= rItr.getInstrRelativeId();
					int 	slot	= rItr.getSlotId();

					GenericDlog::DLog(720 + index, slot, chan+1, measure9[SITE_1][index], 
								iclamp_Overpower, llim, ulim,
								DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP, message);
					index++;
				}

				ulim = itarget_Overpower * 1.1;
				llim = itarget_Overpower * 0.9;
				GenericDlog::DLog(730, slot_id, TR_NO_INT, itotal, 
							itarget_Overpower, llim, ulim,
							DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP, message);
			}

			// Check that the P12V0P rail went down and datalog it
			MyDcvPowerMonitor::doPowerMonitorTest(pwrMonInfo_Off, master_iPins1);

			// Remove the overpower condition
			int action( RecoverFromPowerFault | (enableBP ? Enable_BP : 0) );
			// This call will change the state of the CBIT's
			DoPowerFaultRecoveryAction(action, verbose, slot_id, slot_iPins, master_pins, P12V0P_OffDelay);

			// (if overpower is active, this API will cause Clamps to goto min value, disconnect & gate off)
			VI.ReadAlarms(master_pins);

			if ( verbose )
				std::cout << "=> Overpower Recovery Actions Performed <=" << std::endl;

			// Check that the overpower flag went inactive
			alarms = VI.ReadAlarms(master_pins, VI_ALARM_NONE);
			gate_alarm_state = (alarms & VI_ALARM_GATE).AnyEqual(VI_ALARM_GATE) ? 1 : 0;
			if ( verbose && alarms.AnyGreater(VI_ALARM_NONE) )
				std::cout << "Detected Alarms @ H/W Overpower recovered = " <<  alarms << std::endl;

			GenericDlog::DLog(740, slot_id, TR_NO_INT, gate_alarm_state, 0, 0, 0,
					DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
					"Power Fault Status");

			// Check that the P12V0P rail came back up and datalog it
			for ( int delay(0); delay < P12V0P_OnDelay; )
			{
				int usDelay(P12V0P_OnDelay - delay);
				if ( STABLE_DELAY < usDelay ) usDelay = STABLE_DELAY;
				DPS1DcvUtil::hdwWait(slot_id, usDelay);
				delay += usDelay;
			}
			MyDcvPowerMonitor::doPowerMonitorTest(pwrMonInfo_On, master_iPins1);

			// Cleanup from the overpower testing
			action |= CleanupFromPowerFault;
			// This call will change the state of the CBIT's (result = all should be off)
			DoPowerFaultRecoveryAction(action, verbose, slot_id, slot_iPins, master_pins);
			VI.Gate(master_pins, VI_GATE_OFF_LOZ);
			VI.ForceV(master_pins, 0.0, 6.0);
			VI.Disconnect(master_pins);
			DPS1DcvUtil::hdwWait(slot_id, 5000); // 5 mS

			// Restore the S/W & Firmware interlocks so that an overpower condition can NOT be reached
			VIDIAG.SetPowerOverloadInterlock(master_pins, true);

			VI.SetConfigIndependent(master_pins);  // This also restores the MI range and IClamps to their default values
			isGanged = false;
			DPS1DcvUtil::hdwWait(slot_id, 1000); // 1 mS

			// Rerun the sharkfin-01 presence test to confirm things are still basically working
			IsCorrectTestFixtureDetected(slot_id, slot_iPins, pin_valid[0], verbose, "Power Fault recovery");
		}
		// Force the test to fail if the underpower and overpower tests were skipped
		if ( !enableUnderPowerTest && !enableOverPowerTest )
		{
			GenericDlog::DLogFailMessage(slot_id, TR_NO_INT, 0, "Under power & Over power tests were not enabled", "");
		}
	}

	if (cage[0])
	{
   		SYS.DisableDUTPower( pwrPins_0 );
		cage[0] = false;
	}
	if (cage[1])
	{
   		SYS.DisableDUTPower( pwrPins_32 );
		cage[1] = false;
	}

	return  DCVAPI::DIAGSTATUS_PASS;

} // end DPS1_PowerTest::Execute()

void DPS1_PowerTest::TaskCleanup(const utl_IPinML& iPins)
{
   	PinML	allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	// Restore DPS1 to its default state
	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(true);

	if ( isGanged )
	{
		VI.Gate(master_pins, VI_GATE_OFF_LOZ);

		// Restore the S/W & Firmware interlocks so that an overpower condition can NOT be reached
		VIDIAG.SetPowerOverloadInterlock(master_pins, true);

		VI.Disconnect(master_pins);
		VI.SetConfigIndependent(master_pins);  // This also restores the MI range and IClamps to their default values
		isGanged = false;
	}

	VI.ForceV(allPins, 0.0, 6.0);
	VI.SetMeasureFilter(allPins, VI_FILTER_LOW_PASS, 396.0e3);
	VI.SetMeasureSamples(allPins, 1);

 	PinGroupFilter  filtGrpBySlot(iPins, 1);	// Select all available channels on the slot
   	utl_IPinML      pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());
	SlotIPinMLMap   pinPerSlotMap(filtGrpBySlot.SlotPinMLGroupMap());

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = pinPerSlotMap.begin(); slotItr != pinPerSlotMap.end(); ++slotItr)
	{
		int		slot_id		= ((*slotItr).first);   
		utl_IPinML	slot_iPins	= ((*slotItr).second);   

		setCBIT(slot_iPins, 0xFFFF, false);
	}
	DPS1DcvUtil::hdwWait(iPins, RELAY_DELAY);

	if (cage[0])
	{
   		SYS.DisableDUTPower( pwrPins_0 );
		cage[0] = false;
	}
	if (cage[1])
	{
   		SYS.DisableDUTPower( pwrPins_32 );
		cage[1] = false;
	}
}
