/*************************************************************************
* (c) Copyright 2016-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: TestVoltageMeasure.cpp
//
// Purpose:   PADPS1 voltage measure check, cal, and verify
//
//////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>
#include <cmath>

#include "instruments/padps1/common/TestVoltageMeasure.h"
#include "instruments/padps1/common/PADPS1_DiagUtil.h"
#include "include/dev/PinSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "UDSDiagSupport.h"
#include "instruments/padps1/check/Padps1ChkIDRegistry.h"
#include "instruments/padps1/common/PADPS1_Cal_Vrf_TestID_Registry.h"
#include "support_lib/padps1/PADps1CalData.h"
#include "genericDlog.h"            // for class GenericDlog
#include "UnisonDiagnosticDrivers.h"

#undef SHOW_DEBUG
//#define SHOW_DEBUG 1

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace std;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;
using namespace UTL;

namespace {
    bool _forceCalSave(false);
};

bool TestVoltageMeasure::runtest(const utl_IPinML& iPins, int checkerMode)
{
#if defined(SHOW_DEBUG)
	cout << __PRETTY_FUNCTION__ << endl;
#endif
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	bool status (true);
	// Must calibrate both the 4V, 8V and 16V ranges.  -2V is the lower limit
	// for all ranges.
	// MV range[0] is present in hardware (and the cal data struct) but is not
	// calibrated.
	double const vrangeMin[] = {-2.0, -2.0, -2.0,  -2.0};
	double const vrangeMax[] = { 2.0,  4.0,  8.0,  16.0};
	unsigned const numRanges = sizeof(vrangeMax) / sizeof(vrangeMax[0]);
	bool dlogStatus = true;
	unsigned const VFORCE_DELAY = 10000;  // usec
	bool enableOverRangeTest(false);
	DiagSupportLib::GetTaskParameter("enableOverRangeTest", enableOverRangeTest, false /*default*/);
	slotChanMap offset;
	slotChanMap gain;

	unsigned numTestPoints(0);
	// Because of different voltage ranges, it's not useful to specify min and
	// max point as char parameters.  Calculate them based on requested number
	// of points.

	// Accuracy specs for PAPDS1 are specified as +/- percent of value +/-
	// percent of range.  E.g. for Voltage Measure Verify on the 16V range,
	// accuracy is +/- 0.05% of value +/- 0.1% of range (16mV).
	// For verify, test limits are generally set to the published spec.  For
	// check and cal, they will be looser.  Actual test limits are given in the
	// XML file, and retrieved here.
	double expectErrorPctOfValue(0.0),  loErrorPctOfValue(0.0),  hiErrorPctOfValue(0.0);
	double expectErrorPctOfRange(0.0),  loErrorPctOfRange(0.0),  hiErrorPctOfRange(0.0);
	double calOffsetExpect(0.0),        calOffsetLoLimit(0.0),   calOffsetHiLimit(0.0);
	double calGainExpect(0.0),          calGainLoLimit(1.0),     calGainHiLimit(1.0);
	switch (checkerMode) {
	case DCV::checker:
		DiagSupportLib::GetTaskLimits("VmeasureCheckPctOfValue",  expectErrorPctOfValue, loErrorPctOfValue, hiErrorPctOfValue, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("VmeasureCheckPctOfRange",  expectErrorPctOfRange, loErrorPctOfRange, hiErrorPctOfRange, 0.0, 0.0, 0.0);
		break;
	case DCV::calibrate:
		DiagSupportLib::GetTaskLimits("VmeasureCalPctOfValue",  expectErrorPctOfValue, loErrorPctOfValue, hiErrorPctOfValue, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("VmeasureCalPctOfRange",  expectErrorPctOfRange, loErrorPctOfRange, hiErrorPctOfRange, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("VmeasureOffset",  calOffsetExpect, calOffsetLoLimit, calOffsetHiLimit, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("VmeasureGain",    calGainExpect,   calGainLoLimit,   calGainHiLimit,   1.0, 1.0, 1.0);
		break;
	case DCV::verify:
	case DCV::verify4chan:
		DiagSupportLib::GetTaskLimits("VmeasureVerifyPctOfValue",  expectErrorPctOfValue, loErrorPctOfValue, hiErrorPctOfValue, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("VmeasureVerifyPctOfRange",  expectErrorPctOfRange, loErrorPctOfRange, hiErrorPctOfRange, 0.0, 0.0, 0.0);
		break;
	}

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Connect local ground sense.

	PinML allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	VI.Initialize(allPins);
	// Vmeasure cal & verify uses the DMM, so iterate through each pin serially.
	for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr)
	{
		int const slot((*iPinItr).GetBoardSlot());
		int const chanId((*iPinItr).GetTesterBusResourceItem().getInstrRelativeId());
		PinM dpsPin = UTL_GetPinMFromPgid((*iPinItr).GetPgid());
		PinM slaveDpsPin;

		unsigned gangMultiplier(1);
		if (checkerMode == DCV::verify4chan) {
			gangMultiplier = 2;
			if (!(chanId % 2)) {
				slaveDpsPin = PADPS1_DiagUtil::getSlavePin(iPins, slot, chanId);
				if (slaveDpsPin != UTL_VOID)
					// set ganging by 2 on the master channel
					VI.SetConfig(dpsPin, 8.0, 1.0 * gangMultiplier);
				else
					continue;	
			} else {
				// skip on the slave channel
				continue;
			}
		}

#if 0
		PADPS1_DiagUtil::InitializeBoard(dpsPin);  // TODO: temporary
#endif
		PADPS1_DiagUtil::InitializeMeasure(dpsPin, checkerMode);
		PADPS1_DiagUtil::CalbusConnect(dpsPin, checkerMode, true/*voltage*/);
		PADPS1_DiagUtil::GSConnect(dpsPin, true);
		PADPS1_DiagUtil::hdwWait(groupRsrc, 1000);
		PADPS1_DiagUtil::setCompensation(dpsPin,
			PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
			PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
			PADPS1_DiagUtil::PADPS1_COMP_TIME_9US, false);
		if (checkerMode == DCV::verify4chan) {
			PADPS1_DiagUtil::setCompensation(slaveDpsPin,
				PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
				PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
				PADPS1_DiagUtil::PADPS1_COMP_TIME_9US, false);
			PADPS1_DiagUtil::CalbusConnect(slaveDpsPin, checkerMode, true/*voltage*/);
			PADPS1_DiagUtil::GSConnect(slaveDpsPin, true);
		}

		VI.ForceV(dpsPin, 0.0, vrangeMax[0]);	// init

		// gate on.
		VI.Gate(dpsPin, VI_GATE_ON);

		for (int rng = 0; rng < numRanges; ++rng)
		{
			if (rng == 0)
				continue;  // skip the 2V range

			// For cal, we must explicitly test (measure) each range.
			std::vector<double> calPoints;
			std::vector<double> actualVforce;  // AKA meterMeasured from Hcovi cal
			// Check, Cal, and Verify all iterate explicitly through the 3 supported
			// V ranges.  They rely on the Unison drivers to select the proper
			// hardware voltage range, based on the requested measure voltage.
			std::vector<double> testPoints;
			switch (checkerMode) {
			case DCV::checker:
			case DCV::verify:
			case DCV::verify4chan:
				{
				// first tp is a throw-away - spr 166510
				testPoints.push_back(0.0);
				for (int i=vrangeMin[rng]; i <= vrangeMax[rng]; ++i) {
						if ((i%2) == 0) {
							// Use fewer test points for checker.
							continue;
						}
					testPoints.push_back(1.0*i);
				}
				}
				break;
			case DCV::calibrate:
				// Do it like it was done for HCOVI Vmeasure cal:  measure at 0, at
				// Vmin, and Vmax.
				// first tp is a throw-away - spr 166510
				testPoints.push_back(0.0);
				testPoints.push_back(0.0);
				testPoints.push_back(vrangeMin[rng]);
				testPoints.push_back(vrangeMax[rng]);
				break;
			}
			numTestPoints = testPoints.size();

			if (vrangeMax[rng] > 8.0) {
			    UTL_SYSTEMDIAG::WriteRegister(P20V_POS_RAIL_EN,  slot, 1, 0xFF);  //1 << (chan - 1));
			}
			else {
			    UTL_SYSTEMDIAG::WriteRegister(P20V_POS_RAIL_EN,  slot, 1, 0);
			}
			// Configure DMM or OVI for voltage measurement.
			// 0.001 == 1mV resolution.
			if (rng == 3)  //16V
			{
				PADPS1_DiagUtil::SetVoltageConfig(dpsPin, checkerMode, fabs(vrangeMax[rng]),
								  fabs(vrangeMax[rng]) * 10e-6);
			}
			else
			{
				PADPS1_DiagUtil::SetVoltageConfig(dpsPin, checkerMode, fabs(vrangeMax[rng]),
								  fabs(vrangeMax[rng]) * 100e-6);
			}

			VI.ForceV(dpsPin, 0.0, vrangeMax[rng]);
			PADPS1_DiagUtil::hdwWait(groupRsrc, 1000);
			for (unsigned tp = 0; tp < numTestPoints; ++tp) {
 				PADPS1_DiagUtil::hdwWait(groupRsrc, 1000);  //1mS delay to eliminate glitch
				VI.ForceV(dpsPin, testPoints[tp], vrangeMax[rng]);

				// Wait for Vforce to settle.  The delay can be relative to any slot in
				// the tester, so we use the first selected slot for simplicity.
				// Note:  This is the settling time from HCOVI verify.
				double settlingDelay(VFORCE_DELAY);
				if (checkerMode == DCV::verify4chan)
					settlingDelay = VFORCE_DELAY * 5; // Change from x4 to x5 make the outputs more stable
				if ((rng == 1) || (rng == 2))
					settlingDelay *= 2.0;  // need extra delay on 4V and 8V range.  SPR166510
				PADPS1_DiagUtil::hdwWait(groupRsrc, settlingDelay);

				// Use DMM (or OVI, in checker mode) to spot-cal the force voltage.
				double vf = PADPS1_DiagUtil::MeasureVoltage(dpsPin, checkerMode,
					testPoints[tp] /*simVal*/);

				FloatM result;
				// An average of 10 samples, delayed by 10usec each:
				VI.SetMeasureVRange (dpsPin, vrangeMax[rng]);
				FloatM mvRange = VI.GetMeasureVRange(dpsPin);
				if (checkerMode == DCV::calibrate)
					VI.SetMeasureSamples (dpsPin, 30);
				else
					VI.SetMeasureSamples (dpsPin, 10);

				PADPS1_DiagUtil::hdwWait(groupRsrc, 10000);  //10mS delay to allow more settling when using 34461

				VI.MeasureVAverage(dpsPin, result, testPoints[tp]/*simval*/);
#if SHOW_DEBUG
				double vdiff = vf - testPoints[tp];
				cout << " raw ADC value = " << result[SITE_1] ;
				cout << " vforce DMM meas = " << vf ;
				cout << " vdiff = " << vdiff ;
#endif

				// Compute limits as % of Range and % of value, and multiply by 0.01
				// to convert % to a decimal.
				double loLimit  = mvRange[SITE_1] * (loErrorPctOfRange * 0.01);
				double hiLimit  = mvRange[SITE_1] * (hiErrorPctOfRange * 0.01);
				loLimit += testPoints[tp] * (loErrorPctOfValue * 0.01);
				hiLimit += testPoints[tp] * (hiErrorPctOfValue * 0.01);

				if (tp != 0) {
					// Skip datalogging for first measurement, because readings are
					// unstable.  Also, subtract 1 from tp for datalogging, to maintain
					// the same testID sequence as previous releases.  SPR 166510.
				PADPS1_DiagUtil::DLog(
							/* testID    */ (tp-1)*100 + rng * 20000 + 2,
						/* PinM      */ dpsPin,
						/* double    */ result[SITE_1],
						/* expected  */ testPoints[tp],
						/* loLim     */ testPoints[tp] + 4*loLimit,
						/* hiLim     */ testPoints[tp] + 4*hiLimit,
						/* scaling   */ DCV::DLOG_SCALE_NONE,
						/* units     */ DCV::DLOG_UNIT_VOLT,
						/* comment   */ "average ADC value",
						/* numDigits */ DCV::DlogDefaultPrecision,
						/*           */ DCV::STDF_RATIO_LINEAR);
				ostringstream buff;
				if (checkerMode == DCV::checker)
					buff << "OVI reading";
				else
					buff << "DMM reading";
				PADPS1_DiagUtil::DLog(
							/* testID    */ (tp-1)*100 + rng * 20000 + 4,
						/* PinM      */ dpsPin,
						/* double    */ vf,
						/* expected  */ testPoints[tp],
						/* loLim     */ testPoints[tp] + 4*loLimit,
						/* hiLim     */ testPoints[tp] + 4*hiLimit,
						/* scaling   */ DCV::DLOG_SCALE_NONE,
						/* units     */ DCV::DLOG_UNIT_VOLT,
						/* comment   */ buff.str().c_str(),
						/* numDigits */ DCV::DlogDefaultPrecision,
						/*           */ DCV::STDF_RATIO_LINEAR);

				if (checkerMode == DCV::calibrate) {
					// Save cal results for later gain and offset processing.
					calPoints.push_back(result[SITE_1]);
					actualVforce.push_back(vf);
				}
				// From this point onward, use the actual (spot-calibrated) Vforce in
				// calculations, rather than the ideal value.
#if SHOW_DEBUG
				cout << " result[SITE_1] = " << result[SITE_1] ;
				cout << endl;
#endif

				buff.str("");
				buff.clear();
				buff << "MVrng " << fixed << setprecision(0) << setw(2) << mvRange[SITE_1] ;
				buff << " delta between ADC and ";
				if (checkerMode == DCV::checker)
					buff << "OVI";
				else
					buff << "DMM";
				buff << " meas";
				PADPS1_DiagUtil::DLog(
							/* testID    */ (tp-1)*100 + rng * 20000,
						/* PinM      */ dpsPin,
						/* double    */ result[SITE_1] - vf,
						/* expected  */ 0.0,
						/* loLim     */ 0.0 + loLimit,
						/* hiLim     */ 0.0 + hiLimit,
						/* scaling   */ DCV::DLOG_SCALE_NONE,
						/* units     */ DCV::DLOG_UNIT_VOLT,
						/* comment   */ buff.str().c_str(),
						/* numDigits */ DCV::DlogDefaultPrecision,
						/*           */ DCV::STDF_RATIO_LINEAR);
				}  //  (tp != 0)
			}  // for tp

			if (checkerMode == DCV::calibrate) {
				// Calculate gain and offset.  The formula assumes that calPoints[0]
				// contains the zero offset, calPoints[1] contains the Vmin
				// measurement, and calPoints[2] contains the Vmax measurement.
				// hcovi:  offset = measured1 - meterMeasured1;
				// Invert offset because HCOVI did it that way (in the driver).  There
				// was an offset in the PADPS1 verify datalog output until this change
				// was made.
				slotChanKey k = make_tuple(rng, slot, chanId);
				offset[k] = -1.0 * (calPoints[0] - actualVforce[0]);
				gain[k]   = PADPS1_DiagUtil::CalculateGain(actualVforce[1], actualVforce[2],
					calPoints[1], calPoints[2]);

				ostringstream buff;
				buff << "offset vrange = " << fixed << setw(4) << setprecision(0) << vrangeMax[rng];
				dlogStatus &= PADPS1_DiagUtil::DLog(
						/* testID    */ 100000 + rng * 100,
						/* PinM      */ dpsPin,
						/* double    */ offset[k],
						/* expected  */ calOffsetExpect,
						/* loLim     */ calOffsetExpect + calOffsetLoLimit,
						/* hiLim     */ calOffsetExpect + calOffsetHiLimit,
						/* scaling   */ DCV::DLOG_SCALE_AUTO,
						/* units     */ DCV::DLOG_UNIT_VOLT,
						/* comment   */ buff.str().c_str(),
						/* numDigits */ DCV::DlogDefaultPrecision,
						/*           */ DCV::STDF_RATIO_LINEAR);

				buff.str("");
				buff.clear();
				buff << "gain vrange = " << fixed << setw(4) << setprecision(0) << vrangeMax[rng];
				dlogStatus &= PADPS1_DiagUtil::DLog(
						/* testID    */ 110000 + rng * 100 + 50,
						/* PinM      */ dpsPin,
						/* double    */ gain[k],
						/* expected  */ calGainExpect,
						/* loLim     */ calGainExpect * calGainLoLimit,
						/* hiLim     */ calGainExpect * calGainHiLimit,
						/* scaling   */ DCV::DLOG_SCALE_NONE,
						/* units     */ DCV::DLOG_UNIT_NONE,
						/* comment   */ buff.str().c_str(),
						/* numDigits */ DCV::DlogDefaultPrecision,
						/*           */ DCV::STDF_RATIO_LINEAR);

				// The over-range test is modeled after the one in HCOVI cal.  It
				// examines the cal values to see if they are within the allowed
				// range.  It does not directly test the hardware.
				if (enableOverRangeTest) {
					//*******************************************************************
					//*  For the ideal case of measure voltage
					//*  The DAC value for +(max_voltage_for_the range)     ===> 0xFFFF
					//*  The DAC value of positive one LSB                  ===> 0x8001
					//*  The DAC value for 0                                ===> 0x8000
					//*  The DAC value of negative one LSB                  ===> 0xFFFF
					//*  The DAC value for -(max_voltage_for the_range)     ===> 0x0000
					//*
					//*  The equation is derived from device driver ScaleVoltageFifoValue() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp, and
					//*  modified to limit min voltage to -2.0.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double const adcVrangeMax[] = { 2.5, 5.0, 10.0, 20.0 };  // 2V range is not tested
					double Umax_rng = adcVrangeMax[rng];
					double Umin_rng = vrangeMin[rng];
					double resolution = (Umax_rng * 2 * 1.02) / ((double) 0xFFFF);

					// For +(max_voltage_for_the_range)
					double set_val = (Umax_rng / gain[k]) + offset[k];
					int count = (int) (set_val / resolution);
					int dac_count = count + 32768;

					int midDacVal(0x8000);
					int minDacVal(0);
					int maxDacVal(0xFFFF);
					DiagSupportLib::GetTaskLimits("DAC_LIMITS",  midDacVal, minDacVal,
						maxDacVal, 0, 0, 0);
					ostringstream comment;

					comment << "ADC value for range max " << vrangeMax[rng] << "V";
					dlogStatus &= PADPS1_DiagUtil::DLog(
							/* testID    */ 120000 + rng * 10,
							/* PinM      */ dpsPin,
							/* double    */ dac_count-32768,
							/* expected  */ midDacVal,
							/* loLim     */ minDacVal,
							/* hiLim     */ maxDacVal,
							/* scaling   */ DCV::DLOG_SCALE_NONE,
							/* units     */ DCV::DLOG_UNIT_INT,
							/* comment   */ comment.str().c_str(),
							/* numDigits */ DCV::DlogDefaultPrecision,
							/*           */ DCV::STDF_RATIO_LINEAR);

					// For -(min_voltage_for_the_range).  This differs from HCOVI MV
					// cal, where the lower limit was -max_range.  Here it's always -2V.
					set_val = (Umin_rng / gain[k]) + offset[k];
					count = (int) (set_val / resolution);
					dac_count = count + 32768;
					comment.clear();
					comment.str("");
					comment << "ADC value for range min " << vrangeMin[rng] << "V";
					dlogStatus &= PADPS1_DiagUtil::DLog(
							/* testID    */ 130000 + rng * 10,
							/* PinM      */ dpsPin,
							/* double    */ dac_count-32768,
							/* expected  */ midDacVal,
							/* loLim     */ minDacVal,
							/* hiLim     */ maxDacVal,
							/* scaling   */ DCV::DLOG_SCALE_NONE,
							/* units     */ DCV::DLOG_UNIT_INT,
							/* comment   */ comment.str().c_str(),
							/* numDigits */ DCV::DlogDefaultPrecision,
							/*           */ DCV::STDF_RATIO_LINEAR);
				}		// if (enableOverRangeTest)
			}  // if calibrate
		} // for rng
		VI.ForceV(dpsPin, 0.0, 8.0); // avoid a current spike in gate-off
		PADPS1_DiagUtil::hdwWait(groupRsrc, VFORCE_DELAY);
		VI.Gate(dpsPin, VI_GATE_OFF_HIZ);
		PADPS1_DiagUtil::CalbusDisconnect(dpsPin, checkerMode, true/*voltage*/);
		PADPS1_DiagUtil::GSConnect(dpsPin, false);
		if (checkerMode == DCV::verify4chan) {
			PADPS1_DiagUtil::CalbusDisconnect(slaveDpsPin, checkerMode, true/*voltage*/);
			PADPS1_DiagUtil::GSConnect(slaveDpsPin, false);
		}

		if (checkerMode == DCV::verify4chan) {
			// unganging the channels
			VI.SetConfigIndependent(dpsPin);
		}
	} // for iPins

	// Save the cal data only if all pins and ranges passed.
	// TODO:  This has a bug that if one board fails, then cal data for the
	// other passing slots will not get saved.
	if ((checkerMode == DCV::calibrate) && ((dlogStatus) || _forceCalSave)) {
		// If cal values are valid or _forceCalSave is set, save cal data here
		for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
			int slot = slotItr.getSlotId();
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

			PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
			for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
				for (int rng = 0; rng < numRanges; ++rng) {
					int ch = rItr.getInstrRelativeId();
					slotChanKey k = make_tuple(rng, slot, ch/*cal_index*/);
					double coeffs1D[2] = {offset[k], gain[k]};
					Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
					// The double array is the coefficients C0, C1, etc. (offset, gain).
					// Subscripts are [range][channel]
					calData.mv.accessElement()[rng][ch].setDArray(coeffs);
				}  // for rng
			}  // for rItr
			
			calData.mv.writeDataToHw(hwc);
		}  // for slot
	}  // if dlogStatus

	return status;
}

DCVAPI::DiagStatus TestVoltageMeasure::Execute(const utl_IPinML& iPins)
{
#if defined(SHOW_DEBUG)
	cout << __PRETTY_FUNCTION__ << endl;
#endif
	int checkerMode(0);
	DiagSupportLib::GetTaskParameter("CCV_MODE", checkerMode, 0 /*default*/);
	switch (checkerMode) {
	case DCV::checker:
		GenericDlog::useRegistry(PADPS1_ck_Registry);
		break;
	case DCV::calibrate:
		DiagSupportLib::GetCharParameter("forceCalSave", _forceCalSave);
		GenericDlog::useRegistry(PADPS1_cal_vrf_Registry);
		break;
	case DCV::verify:
	case DCV::verify4chan:
		GenericDlog::useRegistry(PADPS1_cal_vrf_Registry);
		break;
	}

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
		int slotNum(slotItr.getSlotId());
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
		PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

		switch (checkerMode) {
		case DCV::checker:
			// For checker, use default cal values for FV and MV.
			calData.useDefaults += PADPS1::PADps1CalData::DPS_FV;
			calData.useDefaults += PADPS1::PADps1CalData::DPS_MV;
			break;
		case DCV::calibrate:
			// For cal, use default cal values for MV only.
			// Calibrated FV is required.
			calData.useDefaults -= PADPS1::PADps1CalData::DPS_FV;
			calData.useDefaults += PADPS1::PADps1CalData::DPS_MV;
			break;
		case DCV::verify:
		case DCV::verify4chan:
			calData.useDefaults.clear();
			break;
		}
	}  // for SlotItr

	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	runtest(iPins, checkerMode);   // pass the full pin list
	
	// Return status does not really matter:  the DCV datalogger controls the
	// status displayed in the diag summary, and stored in the PDB.
	return DCVAPI::DIAGSTATUS_PASS;
}


void TestVoltageMeasure::TaskCleanup(const utl_IPinML& iPins)
{
#if defined(SHOW_DEBUG)
	cout << __PRETTY_FUNCTION__ << endl;
#endif
	int pgid = iPins.GetPgid();
	PinML dpsPins = UTL_GetPinMLFromPgid(pgid);
	int checkerMode(0);
	DiagSupportLib::GetTaskParameter("CCV_MODE", checkerMode, 0 /*default*/);

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	if (checkerMode == calibrate) {
		for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
			int slotNum(slotItr.getSlotId());
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
			PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
			calData.useDefaults -= PADPS1::PADps1CalData::DPS_MV;
			UTL_SYSTEMDIAG::WriteRegister(P20V_POS_RAIL_EN,  slotNum, 1, 0);
		}  // for SlotItr
	}  // if calibrate


	for (PinMLIter pinItr(dpsPins.Begin()); !pinItr.End(); ++pinItr) {
		PADPS1_DiagUtil::CalbusDisconnect((*pinItr), checkerMode, true/*voltage*/);
		PADPS1_DiagUtil::GSConnect((*pinItr), false);
	}
	VI.ForceV(dpsPins, 0.0, 6.0);       // restore default force condition
	VI.Gate(dpsPins, VI_GATE_OFF_HIZ);  // restore default gate condition
	VI.SetMeasureIRange(dpsPins, 100e-3);  // restore default current sense range
	VI.SetMeasureVRange(dpsPins, 8.0);  // restore default vmeas range
	VI.SetMeasureSamples(dpsPins, 1);   // restore default sample count
}

