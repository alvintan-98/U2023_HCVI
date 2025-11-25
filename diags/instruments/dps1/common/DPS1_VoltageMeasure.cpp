
/*************************************************************************
* (c) Copyright 2015-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_VoltageMeasure.cpp
//
// Purpose:   DPS1 voltage measure check, cal, and verify
//
//////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>

#include "instruments/dps1/common/DPS1_VoltageMeasure.h"
#include "UnisonDiag.h"
#include "instruments/dps1/common/DPS1_DiagUtil.h"
#include "dev/PinGroupFilter.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "UDSDiagSupport.h"
#include "instruments/dps1/check/DPS1_Check_TestID_Registry.h"
#include "instruments/dps1/common/DPS1_Cal_Vrf_TestID_Registry.h"
#include "DcvPmu.h"
#include "UnisonDlog.h"
#include "config/rack_hp34401/DMMGlobals.h"
#include "dmm/diag/DMMDiag.h"
#include "config/phx_dps1/DPS1CalData.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace PHX_DPS1::SEG1::HHOG;
using namespace std;

namespace {

static const int	FIRST_THCTL_SLOT	= 30;
static const int	SECOND_THCTL_SLOT	= 62;

// Wait for a hardware-relative delay to elapse.
// Args
//   slot  - slot number where the wait will occur
//   delay - delay in microseconds
void hdwWait(int slot, int delay)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	const unsigned int segment = 1;  // Use seg 1, it is present in all instruments
	// need to get the regBus for the current slot & segment
	Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus( regBus );
	hwc.usDelay().wait(reg.getTag(delay).get());
}

}

static void initCalFactors(const utl_IPinML & iPins)
{
	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		DPS1::DPS1CalData &calData(DPS1::DPS1CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

		double coeffs1D[2] = {0.0, 1.0};

		for (int vr = 0; vr < 2; vr++)
		{
			for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr)
			{
				int ch = rItr.getInstrRelativeId();
				Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
				// The double array is the coefficients C0, C1, etc. (offset, gain).
				// Subscripts are [range][channel]
				calData.mv.accessElement()[vr][ch].setDArray(coeffs);
			}  // for rItr
		}	// for vr
	}  // for slot
	return;
}

static void ConnectToCalBus(const utl_IPinML &ipins, bool connect)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		if (connect)
		{
			reg.write(CAL_CONNECT, CAL_CONNECT_EN_WE | CAL_CONNECT_EN);
		}
		else
		{
			reg.write(CAL_CONNECT, CAL_CONNECT_EN_WE);
		}
	};  // for sItr
}

static void ConnectChanToHC(const utl_IPinML &ipins, bool enable)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		if (enable)
		{
			reg.write(CAL_SW_CSR, CAL_SW_CSR_HIGH_EN_WE | CAL_SW_CSR_HIGH_EN);
		}
		else
		{
			reg.write(CAL_SW_CSR, CAL_SW_CSR_HIGH_EN_WE);
		}
	};  // for sItr
}

static void SetVCoreValue(const utl_IPinML &ipins, unsigned value)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );
		// Set range 6V and bypass mode on
		reg.write(DAC_CSR, DAC_CSR_CAL_BYPASS_MODE_WE | DAC_CSR_CAL_BYPASS_MODE | DAC_CSR_DAC_RNG_WE);
		reg.write(DAC_V_REF, DAC_V_REF_VAL_WE | value);
	};  // for sItr

	for (;;)
	{
		int	flag = 0;
		for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
			reg.setResource( *sItr );

			unsigned data = reg.read(DAC_DIRTY);
			if (data)	flag = 1;
		}
		if (flag == 0) break;
	};  // for sItr
}

static void DisableBypass(const utl_IPinML &ipins)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );
		// Set range 6V and bypass mode on
		reg.write(DAC_CSR, DAC_CSR_CAL_BYPASS_MODE_WE);
	};  // for sItr
}


/*
 * TODO:  Improvements suggested by Scott Conway / Dave Leip, Dec 2015.
 * Need updated bit charts in order to do some of these.

Voltage Measure Cal:
Connect the THCTL Vforce to the DPS1 ADC via the per-channel SENSEp_BUS and
SENSEn_BUS.   This is to ensure that the cal path has the per-channel same
gain and offset errors that a user program would see.

Connect SENSEp_BUS to VSENSEp_CH (U2014.11 and U2014.10)
Turn off c33_OUTPUT_CONNECT_CH (U2003.11)
Turn off c33_HRNG_FET_SW_CH (U2003.10)
SC: Turn off c33_HCAL_SW_CH (U2003.20)
SC: Turn off c33_IDDQ_EN_CH (U2002.10)
SC: Turn off c33_IM_RNG_20uA_EN_CH (2002.1)
On the Mezz, set the per-channel ADC Measure MUX select to VSENSE+ and VSENSE-

When calibrating VMeas offset :
Turn off THCTL Vforce
Turn on 8A_FET_ON (U014.1) 
SC: The 8A FET control switch ref des has changed to U014.1.
This connects Sense Hi to Sense Low through a very small resistor.  It's a
better ground ref than the THCTL.

 *
 */
bool Dps1VoltageMeasureCommon::runtest(const utl_IPinML& iPins, int checkerMode)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());
	bool status (true);
	// Must calibrate both the 4V and 8V ranges.
	double const testPointsCal[2][2] = { {0.0, 3.6 }, {0.0, 7.2} };
	double const vrangeMax[2] = {4.0, 8.0};
	unsigned const numTestPointsCal = sizeof(testPointsCal) / sizeof(testPointsCal[0]);

	unsigned numTestPoints(9);
	double minTestPoint(0.0);
	double maxTestPoint(8.0);
	if (checkerMode == DCV::calibrate) {
		numTestPoints = 2;
	}
	if (numTestPoints < 2) {
		// Avoid division by zero
		numTestPoints = 2;
	}

	PinM dmmPin;

	if (checkerMode != DCV::checker)
	{
		// Find the installed system DMM and assign value to "dmmPin."
		Core::Resource systemDmm(SYSTEM_METER_NAME);
		if (systemDmm.empty())
		COSMOS_THROW(Cosmos::RuntimeError, "No System meter detected", "Please properly connect the System meter (data bus and calbus connectors)");

		// Define the Unison PinM object for the system meter.  This pin object
		// is needed for all calls to the Unison DMM driver.
		utl_PinSRec const &pinsrec(utl_PinSRec::Lookup(systemDmm.getFirstResourceItem()));
		dmmPin = UTL_GetPinMFromPgid(pinsrec.GetPgid());
		DMMDIAG.Initialize(dmmPin);
	}

   	std::vector<std::string> const rangeNames = { "4V", "8V" };

	double expect(0.0),          loLimit(0.0),          hiLimit(0.0);
	double rngExpect(0.0),       rngLoError(0.0),       rngHiError(0.0);
	double measExpect(0.0),      measLoError(0.0),      measHiError(0.0);

	// double expectError(0.0),     loError(0.0),          hiError(0.0);
	double calOffsetExpect(0.0), calOffsetLoLimit(0.0), calOffsetHiLimit(0.0);
	double calGainExpect(0.0),   calGainLoLimit(1.0),   calGainHiLimit(1.0);
	switch (checkerMode) {
	case DCV::checker:
		DiagSupportLib::GetTaskLimits("checkerTest100", expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
		initCalFactors(iPins);
		break;
	case DCV::calibrate:
		DiagSupportLib::GetTaskLimits("calTest100",     expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("calTest100000",  calOffsetExpect, calOffsetLoLimit, calOffsetHiLimit, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("calTest110000",  calGainExpect,   calGainLoLimit,   calGainHiLimit,   1.0, 1.0, 1.0);
		initCalFactors(iPins);
		break;
	case DCV::verify:
		DiagSupportLib::GetTaskLimits("measError",   measExpect, measLoError, measHiError, 0.0, 0.0, 0.0);
		break;
	}

	PinGroupFilter filtGrpAllChansPerSlot(iPins, 1);   // Select all chans for the slot

	// Iterate through each selected crate/cage.  CageIPinMLMap contains all
	// selected pins.  cageItr contains all pins for the currently iterated
	// cage.
	// The test does not operate on all selected pins / crates in parallel, because
	// there is some concern about how many slots / backplanes a single THCTL
	// Vforce can drive.
	CageIPinMLMap 	cagePinGrpSlotMap(filtGrpAllChansPerSlot.CagePinMLGroupMap());
	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpSlotMap.begin(); cageItr!= cagePinGrpSlotMap.end(); ++cageItr) {
		//int cage = (*cageItr).first;
		utl_IPinML cageIpins = ((*cageItr).second);
		PinML cagePins = UTL_GetPinMLFromPgid(cageIpins.GetPgid());
		const Core::Resource cageRsrc(cageIpins.GetFilteredTesterBusResource());
		int numPins = cagePins.GetNumPins();
		utl_IPinMLIter iPinItr(((*cageItr).second).Begin());
		int firstSlot = (*iPinItr).GetBoardSlot();  // Slot associated with first DPS1 pin in crate
		int thc_slot = 0;

		// Init the generic PMU for the current crate.  Any slot in this crate is
		// okay here.
		g_pmu->init(firstSlot);
		g_pmu->force(firstSlot, 1, 0.0, 1.0, -100e-3,  100e-3, DcvPmu::ForceVoltage);
		g_pmu->close_relay_cal_bus(firstSlot, 1 /*chan*/);
		g_pmu->gate_on(firstSlot, 1);

		if (checkerMode != DCV::checker)
		{
			if (firstSlot < FIRST_THCTL_SLOT)
			{
				thc_slot = FIRST_THCTL_SLOT;
			}
			else
			{
				thc_slot = SECOND_THCTL_SLOT;
			}

			// Connect to the DMM
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_BHS_DHF_N", true);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_BLS_DLF_N", true);
		}

		// Note.  Do not call VI.Connect, it does not offer the connect path
		// that we want for cal.

		// Connect cal bus to backplane, CPIN::CALBUS
		DPS1DcvUtil::connectCalBusToBackplane(cageIpins, DPS1DcvUtil::CAL_BUS_CONNECT);
		
		//**************************************
		// David Leip's approach
		//**************************************
		VI.SetMeasureIRange(cagePins, 200.0e-6);
		DPS1DcvUtil::rangeGateControl(cageIpins,		false);		// Disconnect HRNG_FET_SW
		DPS1DcvUtil::enableLowRangeOutput(cageIpins,	false);		// Disconnect IDDQ_EN 
		DPS1DcvUtil::enableCurrentSinking(cageIpins,	false);		// Disable 500 mA isink

		ConnectChanToHC(cageIpins, false);							// Select chan to LC
		ConnectToCalBus(cageIpins, true);							// Connect chan to cal bus

		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, SENSEP_BUS_TO_HC_CAL_HS_CONNECT |
														SENSEN_BUS_TO_HC_CAL_LS_CONNECT);

		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, CAL_FH_TO_HC_CAL_FH_CONNECT |
														CAL_SH_TO_HC_CAL_HS_CONNECT );

		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, CAL_SL_TO_HC_CAL_LS_CONNECT);

		DPS1DcvUtil::setMeasureSourceMux(cageIpins, DPS1DcvUtil::DPS1MeasureVoltage);

		if (checkerMode != DCV::checker)
		{
			DPS1DcvUtil::setupCalSupportSwitches(cageIpins, P5V0_TO_8A_FET_ON_CONNECT);
		}

    	VI.ForceV(cagePins, 0.0, 6.0);
//    	VI.Gate(cagePins, VI_GATE_ON);
		// Force -0.049...V
		SetVCoreValue(cageIpins, 0);
		// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "CWLEE: Break point at set low force from channels",  "");

		// 300 samples = integer # of power-line cycle at 50 or 60 Hz
		VI.SetMeasureSamples(cagePins, 300);
		VI.SetMeasureDelay(cagePins, FloatM(UTL_VOID) /*min delay*/);

		// Set filter to 16.4 kHz
		VI.SetMeasureFilter(cagePins, VI_FILTER_LOW_PASS, 16400);

		// For checker and verify, looping over all test points will test both
		// voltage ranges.  For cal, we must explicitly test (measure) each
		// range.
		// Init all array elements to avoid valgrind errors.
		FloatM1D calPoint0Result(numPins, 0.0);
		FloatM1D calPoint1Result(numPins, 0.0);
		double   vforce[numTestPoints];
		memset(vforce, 0, sizeof(double) * numTestPoints);
		// Calibration is done for two explicit ranges (4V and 8V).  Check and
		// Verify are auto-ranging (all test points belong to the same range).
		for (unsigned vr = 0; vr < 2; ++vr)
		{
			if (checkerMode == DCV::verify)
			{
				std::string limitName = rangeNames[vr];
				limitName = "rangeError" + rangeNames[vr];
				DiagSupportLib::GetTaskLimits(limitName.c_str(), rngExpect, rngLoError, rngHiError, 0.0, 0.0, 0.0);
			}

			if (checkerMode != DCV::calibrate)
			{
				if (vr == 0)
				{
					DCVAPI::DiagSupportAPI::GetCharParameter("NUM_POINTS_4V", numTestPoints);
					DCVAPI::DiagSupportAPI::GetCharParameter("MIN_POINT_4V",  minTestPoint);
					DCVAPI::DiagSupportAPI::GetCharParameter("MAX_POINT_4V",  maxTestPoint);
				}
				else
				{
					DCVAPI::DiagSupportAPI::GetCharParameter("NUM_POINTS_8V", numTestPoints);
					DCVAPI::DiagSupportAPI::GetCharParameter("MIN_POINT_8V",  minTestPoint);
					DCVAPI::DiagSupportAPI::GetCharParameter("MAX_POINT_8V",  maxTestPoint);
				}
			}

			if (0) 	// Debug usage: Print out cal factors
			{
					const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
					for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
						int slot = slotItr.getSlotId();
						Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
						DPS1::DPS1CalData &calData(DPS1::DPS1CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL, false));
						double resistance = calData.resistor.accessElement()[0].getD(0);
						printf("Resis=%f\n", resistance);
						for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
							int ch = rItr.getInstrRelativeId();
							double coeffs1D[2] = {0.0, 0.0};
							Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
							coeffs = calData.mv.accessElement()[vr][ch].getDArray();
							printf("slot=%d vr=%d ch=%d coe[0]=%f coe[1]=%f\n", slot, vr, ch, coeffs[0], coeffs[1]);
						}  // for rItr
					}  // for slot
			}

			std::vector<double> testPoints;

			testPoints.clear();
			switch (checkerMode) {
			case DCV::checker:
			case DCV::verify:
				for (int i=0; i < numTestPoints; ++i) {
					double point = ((i*1.0 / (numTestPoints-1)) * (maxTestPoint - minTestPoint)) + minTestPoint;
					testPoints.push_back(point);
				}
				break;
			case DCV::calibrate:
				for (int i=0; i < numTestPoints; ++i) {
					testPoints.push_back(testPointsCal[vr][i]);
				}
				break;
			}

			FloatM1D zero_point(numPins, 0.0);

			for (unsigned i = 0; i < numTestPoints; ++i)
			{
				if ((checkerMode != DCV::checker) && (testPoints[i] == 0.0))
				{
					DPS1DcvUtil::setupCalSupportSwitches(cageIpins, P5V0_TO_8A_FET_ON_CONNECT);
					hwc.usDelay().wait(reg.getTag(500).get());
				}

				VI.SetMeasureVRange(cagePins, FloatM1D(numPins, vrangeMax[vr]));

				FloatM1D mvRange = VI.GetMeasureVRange(cagePins);

				// For all other cases (test point != 0.0 and not calibration), use
				// the THCTL voltage source.
				g_pmu->force(firstSlot, 1, testPoints[i], testPoints[i], -100e-3,  100e-3, DcvPmu::ForceVoltage);
				// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "CWLEE: Break point at THC forceV",  "");

				// Wait for Vforce to settle.  The delay can be relative to any slot in
				// the tester, so we use the first selected slot for simplicity.
				unsigned const VFORCE_DELAY = 200;  // usec
				hdwWait(firstSlot, VFORCE_DELAY);

				if (checkerMode != DCV::checker)
				{
					// Use the DMM to spot-cal the THCTL Vforce values (cal & verify only).
					DMMDIAG.SetMeasureMode(dmmPin, DMM_MODE_MEASURE_V);
					DMMDIAG.SetVoltageConfig(dmmPin,
						testPoints[i] /*range*/,
						-1 /* 5.5 digit slow resolution*/);
					DMMDIAG.setNPLC(dmmPin, DMM_MODE_MEASURE_V, 1.0);
					vforce[i] = DMMDIAG.Measure(dmmPin, testPoints[i] /*simVal*/);

 					if (testPoints[i] == 0.0)
					{
						GenericDlog::DLog(100 * vr +i, firstSlot, TR_NO_INT, vforce[i],
												testPoints[i],
												-0.001,
												+0.001,
   				 								DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT, "DMM reading of the cage");
					}
					else
					{
						GenericDlog::DLog(100 * vr +i, firstSlot, TR_NO_INT, vforce[i],
												testPoints[i],
												testPoints[i] * 0.85,
												testPoints[i] * 1.15,
   				 								DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT, "DMM reading of the cage");
					}

				}
				else
				{
					vforce[i] = testPoints[i];
				}

				// Init all array elements to avoid valgrind errors.
				FloatM1D result(numPins, 0.0);
				DPS1DcvUtil::AlarmClear(cageIpins);
				VI.MeasureVAverage(cagePins, result, testPoints[i] /*simVal*/);
				DPS1DcvUtil::AlarmCheck(cageIpins, 5, false, true);

				if (checkerMode == DCV::calibrate) {
					// Save cal results for further processing.
					if (i == 0)
						calPoint0Result = result;
					else if (i == 1)
						calPoint1Result = result;
				}
				else if (checkerMode == DCV::verify) {
					loLimit = rngLoError + testPoints[i] * measLoError;
					hiLimit = rngHiError + testPoints[i] * measHiError;
				}

				ostringstream buff;
				if (checkerMode != DCV::verify)
					buff << "ADC Vmeas " << fixed << setw(4) << setprecision(2) << testPoints[i] << " MVrng " << mvRange[SITE_1][0];
				else
					buff << "(ADC Vmeas-DMMmeas) " << fixed << setw(4) << setprecision(2) << testPoints[i] << " MVrng " << mvRange[SITE_1][0];

				if (1)
				{

					int index	= 0;
					for (Core::RsrcItemIter rItr(cageRsrc); !rItr.atEnd(); ++rItr)
					{
						int 	chan	= rItr.getInstrRelativeId();
						int 	slot	= rItr.getSlotId();

						if (checkerMode != DCV::verify) {
							GenericDlog::DLog(
											i*10 + vr * 10000 + 10,
											slot, chan+1, 
											result[SITE_1][index],
											testPoints[i],
											testPoints[i] + loLimit,
											testPoints[i] + hiLimit,
											DCV::DLOG_SCALE_NONE,
											DCV::DLOG_UNIT_VOLT,
											buff.str().c_str());
						}
						else
						{
							GenericDlog::DLog(
											i*10 + vr * 10000 + 10,
											slot, chan+1, 
											result[SITE_1][index] - vforce[i],
											0,
											loLimit,
											hiLimit,
											DCV::DLOG_SCALE_NONE,
											DCV::DLOG_UNIT_VOLT,
											buff.str().c_str());
						}
						index++;
					}

				}

				if ((checkerMode != DCV::checker) && (testPoints[i] == 0.0))
				{
					DPS1DcvUtil::setupCalSupportSwitches(cageIpins, P5V0_TO_8A_FET_ON_DISCONNECT);
					hwc.usDelay().wait(reg.getTag(500).get());
				}
			}  // for i

			if (checkerMode == DCV::calibrate) {
				// Determine gain and offset.
				FloatS1D offset(numPins, 0.0);
				FloatS1D gain(numPins, 0.0);
				for (int i=0; i < numPins; ++i) {
					// Calculate gain and offset based on the spot-calibrated THCTL force
					// voltage, not based on the testPoints[] values.
					offset[i] = vforce[0] - calPoint0Result[SITE_1][i];
					// offset[i] = -zero_point[SITE_1][i];
					gain[i]   = (vforce[1] - vforce[0]) /
								(calPoint1Result[SITE_1][i] - calPoint0Result[SITE_1][i]);
				}
				bool offsetStatus	= true;
				bool gainStatus		= true;

				ostringstream buff;
				buff << "offset vrange = " << fixed << setw(4) << setprecision(2) << vrangeMax[vr];

				if (1)
				{
					int index	= 0;
					for (Core::RsrcItemIter rItr(cageRsrc); !rItr.atEnd(); ++rItr)
					{
						int 	chan	= rItr.getInstrRelativeId();
						int 	slot	= rItr.getSlotId();

						offsetStatus &= GenericDlog::DLog(
										1000 + vr * 20000,
										slot, chan+1, 
										offset[index],
										calOffsetExpect,
										calOffsetExpect + calOffsetLoLimit,
										calOffsetExpect + calOffsetHiLimit,
										DCV::DLOG_SCALE_AUTO,
										DCV::DLOG_UNIT_VOLT,
										buff.str().c_str());
						index++;
					}

				}
				buff.str("");
				buff.clear();
				buff << "gain vrange = " << fixed << setw(4) << setprecision(2) << vrangeMax[vr];
				if (1)
				{
					int index	= 0;
					for (Core::RsrcItemIter rItr(cageRsrc); !rItr.atEnd(); ++rItr)
					{
						int 	chan	= rItr.getInstrRelativeId();
						int 	slot	= rItr.getSlotId();

						gainStatus &= GenericDlog::DLog(
										1100 + vr * 20000,
										slot, chan+1, 
										gain[index],
										calGainExpect,
										calGainExpect * calGainLoLimit,
										calGainExpect * calGainHiLimit,
										DCV::DLOG_SCALE_NONE,
										DCV::DLOG_UNIT_NONE,
										buff.str().c_str());
						index++;
					}

				}

				if (offsetStatus && gainStatus) {
					// If cal values are valid, save cal data here

					// TODO:  put in caldata header file
					const int CALFACTOR_OFFSET_INDEX = 0;
					const int CALFACTOR_GAIN_INDEX = 1;

					// const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
					const Core::Resource groupRsrc(cageIpins.GetFilteredTesterBusResource());
					int	  cal_index = 0;
					for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
						int slot = slotItr.getSlotId();
						Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
						DPS1::DPS1CalData &calData(DPS1::DPS1CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
						for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
							int ch = rItr.getInstrRelativeId();
							double coeffs1D[2] = {offset[cal_index], gain[cal_index]};
							Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
							// The double array is the coefficients C0, C1, etc. (offset, gain).
							// Subscripts are [range][channel]
							calData.mv.accessElement()[vr][ch].setDArray(coeffs);
							cal_index++;
						}  // for rItr
					}  // for slot
				}  // if offStatus && gainStatus
			}  // if calibrate
		}  // for vr

		DisableBypass(cageIpins);
    	VI.Gate(cagePins, VI_GATE_OFF_LOZ);  // restore default gate condition

		if (checkerMode != DCV::checker)
		{
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_BHS_DHF_N", false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_BLS_DLF_N", false);
		}

		// Always do gate off before the open relays to avoid hot switch problems.
		g_pmu->gate_off(firstSlot, 1);
		g_pmu->open_relay_cal_bus(firstSlot, 1 /*chan*/);
		g_pmu->force(firstSlot, 1, 0.0, 1.0, -100e-3,  100e-3, DcvPmu::ForceVoltage);

		ConnectToCalBus(cageIpins, false);						// disconnect chan to cal bus

		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, SENSEP_BUS_TO_HC_CAL_HS_DISCONNECT |
														SENSEN_BUS_TO_HC_CAL_LS_DISCONNECT);

		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, CAL_FH_TO_HC_CAL_FH_DISCONNECT);

		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, CAL_SH_TO_HC_CAL_HS_DISCONNECT |
														CAL_SL_TO_HC_CAL_LS_DISCONNECT);


	} // for cageItr

	return status;
}

LTXC::DCVAPI::DiagStatus Dps1VoltageMeasureCommon::Execute(const utl_IPinML& iPins)
{
	int checkerMode(0);
	DiagSupportLib::GetTaskParameter("CCV_MODE", checkerMode, 0 /*default*/);
	// Log test title
	switch (checkerMode) {
	case DCV::checker:
		GenericDlog::useRegistry(DPS1_ck_Registry);
		break;
	case DCV::calibrate:
	case DCV::verify:
		GenericDlog::useRegistry(DPS1_cal_vrf_Registry);
		break;
	}
	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	Dps1VoltageMeasureCommon::runtest(iPins, checkerMode);   // pass the full pin list
	
	// Return status does not really matter:  the DCV datalogger controls the
	// status displayed in the diag summary, and stored in the PDB.
	return DCVAPI::DIAGSTATUS_PASS;
}


void Dps1VoltageMeasureCommon::TaskCleanup(const utl_IPinML& iPins)
{
	// Select any available channel on the slot
	PinGroupFilter	filtGrpAllChansPerSlot(iPins, 1);

	// Cleanup must iterate through each selected crate/cage, because DcvPmu
	// functions require a single slot number as input.  It can be any slot in
	// the cage.
	CageIPinMLMap 	cagePinGrpSlotMap(filtGrpAllChansPerSlot.CagePinMLGroupMap());
	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpSlotMap.begin(); cageItr!= cagePinGrpSlotMap.end(); ++cageItr ) {

		utl_IPinML cageIpins = ((*cageItr).second);
		PinML cagePins = UTL_GetPinMLFromPgid(cageIpins.GetPgid());
		utl_IPinMLIter iPinItr(((*cageItr).second).Begin());
		int firstSlot = (*iPinItr).GetBoardSlot();  // Slot associated with first DPS1 pin in crate

        g_pmu->gate_off(firstSlot, 1);
        g_pmu->open_relay_cal_bus(firstSlot, 1 /*chan*/);
        g_pmu->force(firstSlot, 1, 0.0, 1.0, -100e-3,  100e-3, DcvPmu::ForceVoltage);

		// Disconnect cal bus from backplane, CPIN::CALBUS
		DPS1DcvUtil::connectCalBusToBackplane(cageIpins, DPS1DcvUtil::CAL_BUS_DISCONNECT);

		// Disconnect cal bus from daughterboard (DPS1::LOAD_CAL_CTRL)
		DPS1DcvUtil::setupCalSupportSwitches(cageIpins,	CAL_FH_TO_CALP_DISCONNECT);

        DPS1DcvUtil::setMeasureSourceMux(cageIpins, DPS1DcvUtil::DPS1MeasureCurrent);  // restore default ADC input source

		DPS1DcvUtil::enableCurrentSinking(cageIpins,	true);

    	VI.ForceV(cagePins, 0.0, 6.0);       // restore default force condition
	    VI.SetMeasureIRange(cagePins, 2.0);  // restore default current sense range
	    VI.SetMeasureVRange(cagePins, 8.0);  // restore default vmeas range
	    VI.SetMeasureSamples(cagePins, 1);   // restore default sample count
		VI.SetMeasureFilter(cagePins, VI_FILTER_LOW_PASS, 396000);
    	VI.Gate(cagePins, VI_GATE_OFF_LOZ);  // restore default gate condition

		if (firstSlot < FIRST_THCTL_SLOT)
		{
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_BHS_DHF_N", false);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_BLS_DLF_N", false);
		}
		else
		{
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_BHS_DHF_N", false);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_BLS_DLF_N", false);
		}

	} // for cageItr
}

