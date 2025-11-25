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
// Module: TestVoltageForce.cpp
//
// Purpose:   PADPS1 voltage force check, cal, and verify
//
//////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>
#include <cmath>

#include "instruments/padps1/common/TestVoltageForce.h"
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
#include "config/rack_hp34401/DMMGlobals.h"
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
    bool _logDacVals(false);
};

#if 0
static void setExtendedValidation(bool enable)
{
  char const pinname[] = "PADPS1_9B";
  char const IUname[] = "padps1";
  char const drivername[] = "padps1";
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
  UTL_AddValidationTypes(pinname, &hwType, 1);  
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(enable);
}
#endif

bool TestVoltageForce::runtest(const utl_IPinML& iPins, int checkerMode)
{
#if defined(SHOW_DEBUG)
	cout << __PRETTY_FUNCTION__ << endl;
#endif
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	bool status (true);
	// Must calibrate both the 4V, 8V and 16V ranges.  -2V is the lower limit
	// for all ranges.
	double const vrangeMin[3] = {-2.0, -2.0,  -2.0};
	double const vrangeMax[3] = { 4.0,  8.0,  16.0};
	double const hwVrangeMax[3] = { 4.08,  8.16,  16.32};
	unsigned const numRanges = sizeof(vrangeMax) / sizeof(vrangeMax[0]);
	bool dlogStatus = true;
	bool enableOverRangeTest(false);
	DiagSupportLib::GetTaskParameter("enableOverRangeTest", enableOverRangeTest, false /*default*/);
	slotChanMap offset;
	slotChanMap gain;

	unsigned numTestPoints(12);
	// Because of different voltage ranges, it's not useful to specify min and
	// max point as char parameters.  Calculate them based on requested number
	// of points.

	// Accuracy specs for PAPDS1 are specified as +/- percent of value +/-
	// percent of range.  E.g. for Voltage Force Verify on the 16V range,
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
		DiagSupportLib::GetTaskLimits("VforceCheckPctOfValue",  expectErrorPctOfValue, loErrorPctOfValue, hiErrorPctOfValue, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("VforceCheckPctOfRange",  expectErrorPctOfRange, loErrorPctOfRange, hiErrorPctOfRange, 0.0, 0.0, 0.0);
		break;
	case DCV::calibrate:
		DiagSupportLib::GetTaskLimits("VforceCalPctOfValue",  expectErrorPctOfValue, loErrorPctOfValue, hiErrorPctOfValue, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("VforceCalPctOfRange",  expectErrorPctOfRange, loErrorPctOfRange, hiErrorPctOfRange, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("VforceOffset",  calOffsetExpect, calOffsetLoLimit, calOffsetHiLimit, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("VforceGain",    calGainExpect,   calGainLoLimit,   calGainHiLimit,   1.0, 1.0, 1.0);
		break;
	case DCV::verify:
	case DCV::verify4chan:
		DiagSupportLib::GetTaskLimits("VforceVerifyPctOfValue",  expectErrorPctOfValue, loErrorPctOfValue, hiErrorPctOfValue, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("VforceVerifyPctOfRange",  expectErrorPctOfRange, loErrorPctOfRange, hiErrorPctOfRange, 0.0, 0.0, 0.0);
		break;
	}

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Connect local ground sense.

	PinML allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	VI.Initialize(allPins);

	bool pinFailStat[9] = {true, true, true, true, true, true,  true, true, true};

	// Vforce cal & verify uses the DMM, so iterate through each pin serially.
	for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr)
	{
		int const chanId((*iPinItr).GetTesterBusResourceItem().getInstrRelativeId());
		int slot = (*iPinItr).GetBoardSlot();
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

		// SYS_VI_MODE_REMOTE might work here too.
#if 0
		PADPS1_DiagUtil::InitializeBoard(dpsPin);  // TODO: temporary
#endif
		PADPS1_DiagUtil::InitializeMeasure(dpsPin, checkerMode);
		PADPS1_DiagUtil::CalbusConnect(dpsPin, checkerMode, true /*voltage*/);
		PADPS1_DiagUtil::GSConnect(dpsPin, true);
		PADPS1_DiagUtil::setCompensation(dpsPin,
			PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
			PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
			PADPS1_DiagUtil::PADPS1_COMP_TIME_9US, false);
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::setCompensation(slaveDpsPin,
				PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
				PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
				PADPS1_DiagUtil::PADPS1_COMP_TIME_9US, false);
		// gate on.
		VI.Gate(dpsPin, VI_GATE_ON);

		for (int rng = 0; rng < numRanges; ++rng)
		{
			// For cal, we must explicitly test (measure) each range.
			std::vector<double> calPoints;
			// Chec, Cal, and Verify all iterate explicitly through the 3 supported
			// V ranges.  They rely on the Unison drivers to select the proper
			// hardware voltage range, based on the requested force voltage.
			std::vector<double> testPoints;
			switch (checkerMode) {
			case DCV::checker:
			case DCV::verify:
			case DCV::verify4chan:
				for (int i=vrangeMin[rng]; i <= vrangeMax[rng]; ++i) {
					testPoints.push_back(1.0*i);
				}
				break;
			case DCV::calibrate:
				// Do it like it was done for HCOVI Vforce cal:  measure at 0, at
				// Vmin, and Vmax.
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

			FloatM fvRange = vrangeMax[rng]; //VI.GetForceVRange(dpsPin);
			// Configure DMM or OVI for voltage measurement.
			// -2.0 == highest possible resolution
			if (rng == 2)  //16V
			{
				PADPS1_DiagUtil::SetVoltageConfig(dpsPin, checkerMode, fabs(vrangeMax[rng]),
								  fabs(vrangeMax[rng]) * 10e-6);
			}
			else
			{
			    	PADPS1_DiagUtil::SetVoltageConfig(dpsPin, checkerMode, fabs(vrangeMax[rng]),
								  fabs(vrangeMax[rng]) * 100e-6);
			}

			FloatM mvRange = PADPS1_DiagUtil::GetMeasureVRange(dpsPin, checkerMode,
									  vrangeMax[rng] /*simval*/);
			VI.SetMeasureIRange(dpsPin, 0.005);
			VI.ForceI(dpsPin, 0.0, 0.005);
			//UTL_PROPERTY_MANAGER::SetPropertyValidation (false);
			VI.SetClampsI(dpsPin, 0.005, -0.005);
			//UTL_PROPERTY_MANAGER::SetPropertyValidation (true);
			for (unsigned tp = 0; tp < numTestPoints; ++tp) {
				VI.ForceV(dpsPin, testPoints[tp], vrangeMax[rng]);

#if 0
				PADPS1_DiagUtil::SetVoltageMode(dpsPin);  // TODO: temporary
#endif
				// Wait for Vforce to settle.  The delay can be relative to any slot in
				// the tester, so we use the first selected slot for simplicity.
				// Note:  This is the settling time from HCOVI verify.
				unsigned const VFORCE_DELAY = 10000;  // usec
				PADPS1_DiagUtil::hdwWait(groupRsrc, VFORCE_DELAY * gangMultiplier);

#if 0
				// Read alarms once to clear stale flags, and a second time to see if
				// any alarm conditions persist.
				(void) VI.ReadAlarms(dpsPin);
				IntM alarms = VI.ReadAlarms(dpsPin);
				if (alarms[SITE_1] != 0)
				{
					ostringstream buff;
					buff << "FVrng " << fixed << setw(4) << fvRange[SITE_1] << " Alarms " ;
					PADPS1_DiagUtil::DLog(
							/* testID    */ tp*10 + rng * 20000,
							/* PinM      */ dpsPin,
							/* double    */ alarms[SITE_1],
							/* expected  */ 0,
							/* loLim     */ 0,
							/* hiLim     */ 0,
							/* scaling   */ DCV::DLOG_SCALE_NONE,
							/* units     */ DCV::DLOG_UNIT_HEX32,
							/* comment   */ buff.str().c_str(),
							/* numDigits */ DCV::DlogDefaultPrecision,
							/*           */ DCV::STDF_RATIO_LINEAR);
				}
#endif
				double result = PADPS1_DiagUtil::MeasureVoltage(dpsPin, checkerMode,
					testPoints[tp] /*simVal*/);
				if (checkerMode == DCV::calibrate) {
					// Save cal results for later gain and offset processing.
					calPoints.push_back(result);
				}

				// Compute limits as % of Range and % of value, and multiply by 0.01
				// to convert % to a decimal.
				double loLimit  = fvRange[SITE_1] * (loErrorPctOfRange * 0.01);
				double hiLimit  = fvRange[SITE_1] * (hiErrorPctOfRange * 0.01);
				loLimit += testPoints[tp] * (loErrorPctOfValue * 0.01);
				hiLimit += testPoints[tp] * (hiErrorPctOfValue * 0.01);

				ostringstream buff;
				buff << "FVrng " << fixed << setprecision(0) << setw(4) << fvRange[SITE_1] ;
				if (checkerMode == DCV::checker)
					buff << " using OVI ";
				else
					buff << " using DMM ";
				buff << " MVrng " << mvRange[SITE_1];
				bool tmpStat = PADPS1_DiagUtil::DLog(
						/* testID    */ tp*100 + rng * 20000,
						/* PinM      */ dpsPin,
						/* double    */ result,
						/* expected  */ testPoints[tp],
						/* loLim     */ testPoints[tp] + loLimit,
						/* hiLim     */ testPoints[tp] + hiLimit,
						/* scaling   */ DCV::DLOG_SCALE_NONE,
						/* units     */ DCV::DLOG_UNIT_VOLT,
						/* comment   */ buff.str().c_str(),
						/* numDigits */ DCV::DlogDefaultPrecision,
						/*           */ DCV::STDF_RATIO_LINEAR);
				if (!tmpStat)
				    pinFailStat[chanId+1] = false;
			}  // for tp

			if (checkerMode == DCV::calibrate) {
				// Calculate gain and offset.  The formula assumes that calPoints[0]
				// contains the zero offset, calPoints[1] contains the Vmin
				// measurement, and calPoints[2] contains the Vmax measurement.
				slotChanKey k = make_tuple(rng, slot, chanId);
				offset[k] = (calPoints[0] - testPoints[0]);
				gain[k]   = PADPS1_DiagUtil::CalculateGain(vrangeMax[rng], vrangeMin[rng],
					calPoints[2], calPoints[1]);
				// Invert gain before saving the values:  this is done to convert
				// the measured gain to forcing  gain for use at runtime.
				// Datalog the inverted value, to facilitate comparison
				// of the datalog with the cal file.
				offset[k] = -1.0 * offset[k];
//				gain[k]   = 1.0 / gain[k];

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
					//*  For the ideal case of force voltage
					//*  The DAC value for +(max_voltage_for_the range)     ===> 0xFFFF
					//*  The DAC value of positive one LSB                  ===> 0x8001
					//*  The DAC value for 0                                ===> 0x8000
					//*  The DAC value of negative one LSB                  ===> 0x7FFF
					//*  The DAC value for -(max_voltage_for the_range)     ===> 0x0000
					//*
					//*  The equation is derived from device driver ForceDac() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double Umax_rng = vrangeMax[rng];
					double Umin_rng = vrangeMin[rng];
					double resolution = (hwVrangeMax[rng] * 2) / 65536.0;

					// For +(max_voltage_for_the_range)
					double set_val = (Umax_rng * gain[k]) - offset[k];
					int count = (int) (set_val / resolution);
					int dac_count = count + 32768;

					unsigned midDacVal(0x8000);
					unsigned minDacVal(0);
					unsigned maxDacVal(0xFFFF);
					DiagSupportLib::GetTaskLimits("DAC_LIMITS", midDacVal, minDacVal, maxDacVal, 0, 0, 0);
					ostringstream comment;

					if (_logDacVals || ((dac_count < minDacVal) || (dac_count > maxDacVal)))
					{
						comment << "DAC value for range max " << vrangeMax[rng] << "V";
						dlogStatus &= PADPS1_DiagUtil::DLog(
										/* testID    */ 120000 + rng * 10,
										/* PinM      */ dpsPin,
										/* double    */ dac_count,
										/* expected  */ midDacVal,
										/* loLim     */ minDacVal,
										/* hiLim     */ maxDacVal,
										/* scaling   */ DCV::DLOG_SCALE_NONE,
										/* units     */ DCV::DLOG_UNIT_HEX16,
										/* comment   */ comment.str().c_str(),
										/* numDigits */ DCV::DlogDefaultPrecision,
										/*           */ DCV::STDF_RATIO_LINEAR);
					}

					// For -(min_voltage_for_the_range)
					set_val = (Umin_rng - offset[k]) * gain[k];
					count = (int) (set_val / resolution);
					dac_count = count + 32768;
					comment.clear();
					comment.str("");
					if (_logDacVals || ((dac_count < minDacVal) || (dac_count > maxDacVal)))
					{
						comment << "DAC value for range min " << vrangeMin[rng] << "V";
						dlogStatus &= PADPS1_DiagUtil::DLog(
										/* testID    */ 130000 + rng * 10,
										/* PinM      */ dpsPin,
										/* double    */ dac_count,
										/* expected  */ midDacVal,
										/* loLim     */ minDacVal,
										/* hiLim     */ maxDacVal,
										/* scaling   */ DCV::DLOG_SCALE_NONE,
										/* units     */ DCV::DLOG_UNIT_HEX16,
										/* comment   */ comment.str().c_str(),
										/* numDigits */ DCV::DlogDefaultPrecision,
										/*           */ DCV::STDF_RATIO_LINEAR);
					}
				}		// if (enableOverRangeTest)
			}  // if calibrate
		} // for rng
		VI.ForceV(dpsPin, 0.0, 8.0); // avoid a current spike in gate-off
		PADPS1_DiagUtil::hdwWait(groupRsrc, 1000);  //1mS delay to eliminate glitch
		VI.Gate(dpsPin, VI_GATE_OFF_HIZ);
		PADPS1_DiagUtil::CalbusDisconnect(dpsPin, checkerMode, true/*voltage*/);
		PADPS1_DiagUtil::GSConnect(dpsPin, false);

		if (checkerMode == DCV::verify4chan) {
			// unganging the channels
			VI.SetConfigIndependent(dpsPin);
			PADPS1_DiagUtil::CalbusDisconnect(slaveDpsPin, checkerMode, true/*voltage*/);
			PADPS1_DiagUtil::GSConnect(slaveDpsPin, false);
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
					if (!pinFailStat[ch + 1]) {
						coeffs1D[0] = 0.0;
						coeffs1D[1] = 1.0;
					}
					Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
					// The double array is the coefficients C0, C1, etc. (offset, gain).
					// Subscripts are [range][channel]
					calData.fv.accessElement()[rng][ch].setDArray(coeffs);
				}  // for rng
			}  // for rItr
			
			calData.fv.writeDataToHw(hwc);
		}  // for slot
	}  // if dlogStatus

	return status;
}

DCVAPI::DiagStatus TestVoltageForce::Execute(const utl_IPinML& iPins)
{
#if defined(SHOW_DEBUG)
	cout << __PRETTY_FUNCTION__ << endl;
#endif
	int checkerMode(0);
	DiagSupportLib::GetTaskParameter("CCV_MODE", checkerMode, 0 /*default*/);

	utl_IPinMLIter iPinItr(iPins.Begin());
	int slotNum((*iPinItr).GetBoardSlot());  // Slot associated with first DPS1 pin in crate
	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
	PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

	// Set registry
	switch (checkerMode) {
	case DCV::checker:
		GenericDlog::useRegistry(PADPS1_ck_Registry);
		calData.useDefaults += PADPS1::PADps1CalData::DPS_FV;  //Default FV cal
		break;

	case DCV::calibrate:
		GenericDlog::useRegistry(PADPS1_cal_vrf_Registry);
		DiagSupportLib::GetCharParameter("forceCalSave", _forceCalSave);
		DiagSupportLib::GetCharParameter("logDacVals", _logDacVals);
		calData.useDefaults += PADPS1::PADps1CalData::DPS_FV;  //Default FV cal
		break;

	case DCV::verify:
	case DCV::verify4chan:
		GenericDlog::useRegistry(PADPS1_cal_vrf_Registry);
		calData.useDefaults.clear();
		break;
	}

	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	runtest(iPins, checkerMode);   // pass the full pin list
	
	// Return status does not really matter:  the DCV datalogger controls the
	// status displayed in the diag summary, and stored in the PDB.
	return DCVAPI::DIAGSTATUS_PASS;
}


void TestVoltageForce::TaskCleanup(const utl_IPinML& iPins)
{
#if defined(SHOW_DEBUG)
	cout << __PRETTY_FUNCTION__ << endl;
#endif
	int pgid = iPins.GetPgid();
	PinML dpsPins = UTL_GetPinMLFromPgid(pgid);
	int checkerMode(0);
	DiagSupportLib::GetTaskParameter("CCV_MODE", checkerMode, 0 /*default*/);

	// Enable use of actual FV cal values for the remainder of calibration.
	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	if (checkerMode == calibrate) {
		for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
			int slotNum(slotItr.getSlotId());
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
			PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
			calData.useDefaults -= PADPS1::PADps1CalData::DPS_FV;
			UTL_SYSTEMDIAG::WriteRegister(P20V_POS_RAIL_EN,  slotNum, 1, 0);
		}  // for SlotItr
	}  // if calibrate

	for (PinMLIter pinItr(dpsPins.Begin()); !pinItr.End(); ++pinItr) {
		PADPS1_DiagUtil::CalbusDisconnect((*pinItr), checkerMode, true/*voltage*/);
	}

	VI.ForceV(dpsPins, 0.0, 6.0);       // restore default force condition
	VI.Gate(dpsPins, VI_GATE_OFF_HIZ);  // restore default gate condition
	VI.SetMeasureIRange(dpsPins, 100e-3);  // restore default current sense range
	VI.SetMeasureVRange(dpsPins, 8.0);  // restore default vmeas range
	VI.SetMeasureSamples(dpsPins, 1);   // restore default sample count
}

