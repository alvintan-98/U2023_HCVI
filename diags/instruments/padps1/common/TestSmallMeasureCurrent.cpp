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
// Module: TestSmallMeasureCurrent.cpp
//
// Purpose:   PADPS1 current force check, cal, and verify
//            for current ranges less than 500uA (per sub-channel)
//
//////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>
#include <cmath>

#include "instruments/padps1/common/TestSmallMeasureCurrent.h"
#include "instruments/padps1/common/PADPS1_DiagUtil.h"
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
#include "dev/UTLPropertyManager.h"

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
	bool _displayAlarms(false);

	bool isSimMode() {
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		return hwc.isSimMode();
	}
};

// Measures current on the channel under test, while using the other 7
// channels to provide the calibrated force current, one at a time.  The cal
// bus is used to connect one channel to the other.  Requires valid Current
// Force calibration.
static double measureSmallI(const UTL::PinM &testPin, 
  const utl_IPinML &allPins, const UTL::PinM &slaveTestPin,
  double testCurrent, int rangeIdx, int checkerMode, unsigned gangMultiplier)
{
	const Core::Resource groupRsrc(allPins.GetFilteredTesterBusResource());
	double averageSum = 0.0;
	unsigned numForceChannels = 0;
	PADPS1_DiagUtil::CalbusRelayCtrl(testPin, true /*close relay*/);
	if (checkerMode == DCV::verify4chan)
		PADPS1_DiagUtil::CalbusRelayCtrl(slaveTestPin, true /*close relay*/);
	VI.Gate(testPin, VI_GATE_ON);
	utl_IPinML iTestPin = UTL_GetInternalPinML(testPin);
	utl_IPinMLIter testPinItr(iTestPin.Begin());
	int const testPinSlot = (*testPinItr).GetBoardSlot();
	int const testPinChanId((*testPinItr).GetTesterBusResourceItem().getInstrRelativeId());
	int slaveTestPinChanId(testPinChanId);
	PinML slavePinML;
	if (checkerMode == DCV::verify4chan) {
		utl_IPinML iSlaveTestPin = UTL_GetInternalPinML(slaveTestPin);
		utl_IPinMLIter slaveTestPinItr(iSlaveTestPin.Begin());
		slaveTestPinChanId = (*slaveTestPinItr).GetTesterBusResourceItem().getInstrRelativeId();
		slavePinML += testPin;
		slavePinML += slaveTestPin;
	}

	for (utl_IPinMLIter forcePinItr(allPins.Begin()); !forcePinItr.End(); ++forcePinItr) {
		int const slot((*forcePinItr).GetBoardSlot());
		int const chanId((*forcePinItr).GetTesterBusResourceItem().getInstrRelativeId());
		if (slot != testPinSlot) {
			// do not disturb other PADPS1 boards.
			continue;
		}
		if ((chanId == testPinChanId) || chanId == slaveTestPinChanId) {
			// do not force and measure on the same channel.
			continue;
		}
		if ((checkerMode == DCV::checker) && (numForceChannels > 3)) {
			// Reduce number of measurement channels in order to speed up execution
			// for the checker.
			continue;
		}
		PinM forcePin;
		PinM slaveForcePin;
		if (checkerMode == DCV::verify4chan) {
			if (!(chanId % 2)) {
				forcePin = UTL_GetPinMFromPgid((*forcePinItr).GetPgid());
				slaveForcePin = PADPS1_DiagUtil::getSlavePin(allPins, slot, chanId);
				if (slaveForcePin != UTL_VOID) {
					// set ganging by 2 on the master channel
					VI.SetConfig(forcePin, 8.0, 1.0 * gangMultiplier);
					++numForceChannels;
				} else
					continue;
			} else {
				continue;
			}
		} else {
			forcePin = UTL_GetPinMFromPgid((*forcePinItr).GetPgid());
			++numForceChannels;
		}

		VI.Gate(testPin, VI_GATE_OFF_HIZ);
		PADPS1_DiagUtil::CalbusRelayCtrl(testPin, false /*open relay*/);
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::CalbusRelayCtrl(slaveTestPin, false /*open relay*/);

		PADPS1_DiagUtil::CalbusRelayCtrl(forcePin, true /*close relay*/);  
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::CalbusRelayCtrl(slaveForcePin, true /*close relay*/);
		PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);

		PADPS1_DiagUtil::GSConnect(forcePin, true);

		VI.ForceI(forcePin, testCurrent, iRangeMax[rangeIdx] * gangMultiplier);

		PADPS1_DiagUtil::setCompensation(forcePin,
			PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
			PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
			PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::setCompensation(slaveForcePin,
				PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
				PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
				PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);

		PADPS1_DiagUtil::CalbusRelayCtrl(testPin, true /*close relay*/);
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::CalbusRelayCtrl(slaveTestPin, true /*close relay*/);
		VI.Gate(testPin, VI_GATE_ON);
		VI.Gate(forcePin, VI_GATE_ON);

		if (iRangeNames[rangeIdx] == "50uA") {
			PADPS1_DiagUtil::hdwWait(groupRsrc, 8000 /*usec*/);
		}
		else if (iRangeNames[rangeIdx] == "5uA") {
			//PADPS1_DiagUtil::hdwWait(groupRsrc, 48000 /*usec*/);  // no improvement over 24 msec wait
			PADPS1_DiagUtil::hdwWait(groupRsrc, 24000 /*usec*/);
		}

		FloatM result;
		VI.MeasureIAverage(testPin, result, testCurrent/*simval*/);
		double site1 = result[SITE_1];  // for debug
		if (isSimMode()) {
			site1 *= -1.0;
		}
		// Dlog the measurements from the 7 contributing channels only in factory
		// mode.  This is restricted in order to reduce the size of the STDF
		// files.
		if (PADPS1_DiagUtil::IsFactoryMode()) {
			ostringstream buff;
			buff << "ADC Imeas from adjacent chan " ;
			PADPS1_DiagUtil::DLog(
					/* testID    */ rangeIdx * 100000,
					/* PinM      */ forcePin,
					/* actual    */ -site1,
					/* expected  */ testCurrent,
					/* loLim     */ -10.0 * iRangeMax[rangeIdx] * gangMultiplier,
					/* hiLim     */  10.0 * iRangeMax[rangeIdx] * gangMultiplier,
					/* scaling   */ static_cast<DCV::DLOG_SCALE_ENUM>(dlogScaling[rangeIdx]),
					/* units     */ DCV::DLOG_UNIT_AMP,
					/* comment   */ buff.str().c_str(),
					/* numDigits */ DCV::DlogDefaultPrecision,
					/*           */ DCV::STDF_RATIO_LINEAR);
			if (checkerMode == DCV::verify4chan) {
				FloatM2D gangRes;
				FloatM2D simRes;
				gangRes.Resize(2, 1);
				simRes.Resize(2, 1);
				VIDIAG.ReadMeasureGanged(slavePinML, gangRes, simRes);
				PinMLIter slaveIter(slavePinML.Begin());	
				std::ostringstream OSS;
				for (RFloatS2DIter gang2Iter(gangRes[SITE_1].Begin()); !gang2Iter.End(); ++gang2Iter, ++slaveIter) {
					for (RFloatS1DIter gangIter((*gang2Iter).Begin());  !gangIter.End(); ++gangIter) {
						PinM slavePin(*slaveIter);
						utl_IPinML iPin = UTL_GetInternalPinML(slavePin);
						utl_IPinMLIter tmpIter(iPin.Begin());
						int const slaveChan((*tmpIter).GetTesterBusResourceItem().getInstrRelativeId()+1);

						OSS.clear();
						OSS.str("");
						OSS << "ADC Imeas from adjacent sub-chan " << slaveChan << endl;
						GenericDlog::DLog(
							rangeIdx * 1000000,
							slot,
							slaveChan,
							-(*gangIter),
							testCurrent / gangMultiplier,
							-10.0 * iRangeMax[rangeIdx],
							10.0 * iRangeMax[rangeIdx],				
							DCV::DLOG_SCALE_AUTO,
							DCV::DLOG_UNIT_AMP,
							OSS.str().c_str(),
							DCV::DlogDefaultPrecision,
							DCV::STDF_RATIO_LINEAR);
					}
				}
			}
		}

		averageSum -= site1;
		VI.Gate(forcePin, VI_GATE_OFF_HIZ);
		VI.ForceI(forcePin, 0.0, iRangeMax[rangeIdx] * gangMultiplier);
		PADPS1_DiagUtil::setCompensation(forcePin,
			PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
			PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
			PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::setCompensation(slaveForcePin,
				PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
				PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
				PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);

		PADPS1_DiagUtil::CalbusRelayCtrl(forcePin, false /*open relay*/);  
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::CalbusRelayCtrl(slaveForcePin, false /*open relay*/);
		PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);

		PADPS1_DiagUtil::GSConnect(forcePin, false);
		if (checkerMode == DCV::verify4chan) {
			// unganging the channels
			VI.SetConfigIndependent(forcePin);
		}
	}  // for forcePinItr

	PADPS1_DiagUtil::CalbusRelayCtrl(testPin, false /*open relay*/);  
	if (checkerMode == DCV::verify4chan)
		PADPS1_DiagUtil::CalbusRelayCtrl(slaveTestPin, false /*open relay*/);
	PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);
	return (averageSum / (numForceChannels));
}

bool TestSmallMeasureCurrent::runtest(const utl_IPinML& iPins, int checkerMode)
{
#if defined(SHOW_DEBUG)
	cout << __PRETTY_FUNCTION__ << endl;
#endif
	bool status (true);
	bool dlogStatus = true;
	bool enableOverRangeTest(false);
	DiagSupportLib::GetTaskParameter("enableOverRangeTest", enableOverRangeTest, false /*default*/);
	slotChanMap offset;
	slotChanMap gain;

	unsigned numTestPoints(0);
	int const startRange(checkerMode == DCV::calibrate ? 0 : 4);

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	PinML allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	VI.Initialize(allPins);
	// Force 0V on all pins before testing any pins.
	VI.ForceV(allPins, 0.0, 8.0);
	VI.Gate(allPins, VI_GATE_OFF_HIZ);

	std::vector<utl_IPinML> iPiMlVec;
	PADPS1_DiagUtil::StuffSlotVect(iPins, iPiMlVec);

	for (std::vector<utl_IPinML>::iterator slotIter(iPiMlVec.begin()); slotIter != iPiMlVec.end(); ++slotIter) {
		utl_IPinMLIter ipinIter((*slotIter).Begin());
		int slotNum = (*ipinIter).GetBoardSlot();

		if ((checkerMode == DCV::checker) || (checkerMode == DCV::verify) || (checkerMode == DCV::verify4chan)) {
			if (! PADPS1_DiagUtil::checkMinPins((*slotIter), checkerMode))
				{ continue; }  //skip this slot - should show up as 'untested' in summary
		}

	// Vmeasure cal & verify uses the DMM, so iterate through each pin serially.
	for (utl_IPinMLIter iPinItr((*slotIter).Begin()); !iPinItr.End(); ++iPinItr) {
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

		PADPS1_DiagUtil::CalbusRelayCtrl(dpsPin, true /*connect*/);
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::CalbusRelayCtrl(slaveDpsPin, true /*close relay*/);
		VI.Gate(dpsPin, VI_GATE_ON);

		for (int rng = startRange; rng < 6; ++rng) {

			// Accuracy specs for PAPDS1 are specified as +/- percent of value +/-
			// percent of range.  E.g. for Voltage Measure Verify on the 16V range,
			// accuracy is +/- 0.05% of value +/- 0.1% of range (16mV).
			// For Force & measure current, there is also a common mode error component
			// to the spec, which is not currently applied in the limits calculation.
			// For verify, test limits are generally set to the published spec.  For
			// check and cal, they will be looser.  Actual test limits are given in the
			// XML file, and retrieved here.
			double expectErrorPctOfValue(0.0),  loErrorPctOfValue(0.0),  hiErrorPctOfValue(0.0);
			double expectErrorPctOfRange(0.0),  loErrorPctOfRange(0.0),  hiErrorPctOfRange(0.0);
			double expectErrorPctOfRangePerVolt(0.0),  loErrorPctOfRangePerVolt(0.0),  hiErrorPctOfRangePerVolt(0.0);
			double calOffsetExpect(0.0),        calOffsetLoLimit(0.0),   calOffsetHiLimit(0.0);
			double calGainExpect(0.0),          calGainLoLimit(1.0),     calGainHiLimit(1.0);
			switch (checkerMode) {
			case DCV::checker:
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("ImeasCheckPctOfValue",rng),
					expectErrorPctOfValue, loErrorPctOfValue, hiErrorPctOfValue, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("ImeasCheckPctOfRange",rng),
					expectErrorPctOfRange, loErrorPctOfRange, hiErrorPctOfRange, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("ImeasCheckPctOfRangePerVolt",rng),
					expectErrorPctOfRangePerVolt, loErrorPctOfRangePerVolt, hiErrorPctOfRangePerVolt, 0.0, 0.0, 0.0);
				break;
			case DCV::calibrate:
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("ImeasCalPctOfValue",rng),
					expectErrorPctOfValue, loErrorPctOfValue, hiErrorPctOfValue, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("ImeasCalPctOfRange",rng),
					expectErrorPctOfRange, loErrorPctOfRange, hiErrorPctOfRange, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("ImeasCalPctOfRangePerVolt",rng),
					expectErrorPctOfRangePerVolt, loErrorPctOfRangePerVolt, hiErrorPctOfRangePerVolt, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits("ImeasOffsetPctOfRange",  calOffsetExpect, calOffsetLoLimit, calOffsetHiLimit, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits("ImeasGain",              calGainExpect,   calGainLoLimit,   calGainHiLimit,   1.0, 1.0, 1.0);
				break;
			case DCV::verify:
			case DCV::verify4chan:
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("ImeasVrfPctOfValue",rng),
					expectErrorPctOfValue, loErrorPctOfValue, hiErrorPctOfValue, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("ImeasVrfPctOfRange",rng),
					expectErrorPctOfRange, loErrorPctOfRange, hiErrorPctOfRange, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("ImeasVrfPctOfRangePerVolt",rng),
					expectErrorPctOfRangePerVolt, loErrorPctOfRangePerVolt, hiErrorPctOfRangePerVolt, 0.0, 0.0, 0.0);
				break;
			}

			// calPoints contains the actual measured values.  testPoints contains
			// the ideal (iforce) values at each point.
			std::vector<double> calPoints;
			std::vector<double> adcMeas;
			// Check, Cal, and Verify all iterate explicitly through the supported
			// I ranges.  They rely on the Unison drivers to select the proper
			// hardware voltage range, based on the requested measure voltage.
			std::vector<double> testPoints;
			switch (checkerMode) {
			case DCV::checker:
			case DCV::verify:
				case DCV::verify4chan: {
					testPoints.push_back(0.0);
					int j=0;
				// multiply range by 1.001 to allow for rounding error.
					for (double i=(-1.0*iRangeMax[rng]); i <= (iRangeMax[rng] * 1.001); i += 2*inc[rng], ++j) {
						if ((checkerMode == DCV::checker) && ((j%2) == 0)) {
							// Use fewer test points for the checker.
							continue;
						}
					testPoints.push_back(1.0 * i * gangMultiplier);
				}
				}
				break;
			case DCV::calibrate:
				// For small measure current cal, zero is the only test point that is
				// actually measured on hardware.
				testPoints.push_back(0.0);
				break;
			}

			numTestPoints = testPoints.size();

			VI.ForceV(dpsPin, 0.0, 8.0);
			PADPS1_DiagUtil::CalbusRelayCtrl(dpsPin, false /*disconnect*/);
			VI.Gate(dpsPin, VI_GATE_OFF_HIZ);
			VI.SetMeasureIRange(dpsPin, iRangeMax[rng] * gangMultiplier);
			VI.Gate(dpsPin, VI_GATE_ON);
			PADPS1_DiagUtil::CalbusRelayCtrl(dpsPin, true /*connect*/);
			if (checkerMode == DCV::checker) {
				// Use fewer samples to speed up checker execution.
				VI.SetMeasureSamples(dpsPin, 50);
			}
			else {
			VI.SetMeasureSamples(dpsPin, 100);
			}

			UTL_PROPERTY_MANAGER::SetPropertyValidation(false);
			VI.SetClampsV(dpsPin, 16.1, -2.1);
			UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
			for (unsigned tp = 0; tp < numTestPoints; ++tp) {
				if ((checkerMode == DCV::calibrate) && (PADPS1_DiagUtil::fpequal(testPoints[tp], 0.0, 1e-12))) {
					// For the zero-offset measurement, open all relays, force zero,
					// and measure locally.  With no path to ground for the force
					// voltage, no current will flow.
					PADPS1_DiagUtil::CalbusDisconnect(dpsPin, checkerMode, false /*voltage?*/);
				}

				PADPS1_DiagUtil::setCompensation(dpsPin,
						PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
						PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
						PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);

				if (checkerMode == DCV::verify4chan)
					PADPS1_DiagUtil::setCompensation(slaveDpsPin,
						PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
						PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
						PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
				// Wait for Iforce to settle.
				PADPS1_DiagUtil::hdwWait(groupRsrc, 1 * iDelay[rng]);

				if (_displayAlarms) {
					// Read alarms once to clear stale flags, and a second time to see if
					// any alarm conditions persist.
					(void) VI.ReadAlarms(dpsPin);
					IntM alarms = VI.ReadAlarms(dpsPin);
					if (alarms[SITE_1] != 0)
					{
						ostringstream buff;
						buff << "MIrng " << iRangeNames[rng] << " Alarms " ;
						dlogStatus &= PADPS1_DiagUtil::DLog(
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
				}  // if (_displayAlarms)

				FloatM result;
				if (checkerMode == DCV::calibrate) {
					// measure the current with all relays open -- should be
					// zero by definition.
					VI.MeasureIAverage(dpsPin, result, testPoints[tp]/*simval*/);
				}
				else {
					// measure the current forced by the other channels.
					result[SITE_1] = measureSmallI(dpsPin, iPins,
						slaveDpsPin,
						testPoints[tp],
						rng,
						checkerMode,
						gangMultiplier);
				}

				// Iforce comes from the other channels (for checker and verify), so 
				// we assume the value to be correct.  There is no reference measurement,
				// such as the DMM or OVI.
				double iforce = testPoints[tp];

				// Compute limits as % of Range and % of value, and multiply by 0.01
				// to convert % to a decimal.
				// TODO:  Common mode error (PctOfRangePerVolt) is not currently
				// included in the limits calculation.  It is probably not needed for
				// DCV, because the common mode voltage is close to zero.
				double loLimit  = iRangeMax[rng] * gangMultiplier * (loErrorPctOfRange * 0.01);
				double hiLimit  = iRangeMax[rng] * gangMultiplier * (hiErrorPctOfRange * 0.01);
				loLimit += fabs(testPoints[tp]) * (loErrorPctOfValue * 0.01);
				hiLimit += fabs(testPoints[tp]) * (hiErrorPctOfValue * 0.01);

				if (checkerMode == DCV::calibrate) {
					// Save actual cal points (measurements) for later gain and offset
					// processing.
					calPoints.push_back(iforce);
					adcMeas.push_back(result[SITE_1]);
				}

				ostringstream buff;
				buff << "average ADC value MIrng " << iRangeNames[rng];
				dlogStatus &= PADPS1_DiagUtil::DLog(
						/* testID    */ tp*100 + rng * 20000 + 2,
						/* PinM      */ dpsPin,
						/* double    */ result[SITE_1],
						/* expected  */ testPoints[tp],
						/* loLim     */ testPoints[tp] - 10*loLimit,
						/* hiLim     */ testPoints[tp] + 10*hiLimit,
						/* scaling   */ static_cast<DCV::DLOG_SCALE_ENUM>(dlogScaling[rng]),
						/* units     */ DCV::DLOG_UNIT_AMP,
						/* comment   */ buff.str().c_str(),
						/* numDigits */ DCV::DlogDefaultPrecision,
						/*           */ DCV::STDF_RATIO_LINEAR);

				if ((checkerMode == DCV::calibrate) && (PADPS1_DiagUtil::fpequal(testPoints[tp], 0.0, 1e-12))) {
					// Restore the connection that was opened for the zero-offset
					// measurement.
					VI.ForceI(dpsPin, 0.0, iRangeMax[rng] * gangMultiplier);
					PADPS1_DiagUtil::setCompensation(dpsPin,
						PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
						PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
						PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
					if (checkerMode == DCV::verify4chan)
						PADPS1_DiagUtil::setCompensation(slaveDpsPin,
						PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
						PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
						PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
					PADPS1_DiagUtil::CalbusConnect(dpsPin, checkerMode, false /*voltage?*/);
				}
			}  // for tp

			VI.ForceI(dpsPin, 0.0, iRangeMax[rng] * gangMultiplier);
			PADPS1_DiagUtil::setCompensation(dpsPin,
				PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
				PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
				PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
			if (checkerMode == DCV::verify4chan)
				PADPS1_DiagUtil::setCompensation(slaveDpsPin,
				PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
				PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
				PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);

			if (checkerMode == DCV::calibrate) {
				// Calculate gain and offset.
				// Invert offset before saving the values:  this is done because the
				// HCOVI driver subtracted the offset, while the PADPS1 driver adds
				// it.
				slotChanKey k = make_tuple(rng, slot, chanId);
				offset[k] = (testPoints[0] - (adcMeas[0]));
				{
					// gain lookup
					Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

					PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
					// The double array is the coefficients C0, C1, etc. (offset, gain).
					Cosmos::ArrayOfDouble coeffs(2);
					// Use the gain from the 5mA range for all of the smaller current
					// ranges.
					int const rangeIdx((rng == 4 || rng == 5) ? 2 : rng);
					coeffs = calData.mi.getElement()[iRangeLookup[rangeIdx]][chanId].getDArray();
					// coeffs[0] is offset, coeffs[1] is gain.
					gain[k]  = coeffs[1];
				}

				ostringstream buff;
				buff << "offset irange = " << iRangeNames[rng] ;
				dlogStatus &= PADPS1_DiagUtil::DLog(
						/* testID    */ 100000 + rng * 100,
						/* PinM      */ dpsPin,
						/* double    */ offset[k],
						/* expected  */ calOffsetExpect,
						/* loLim     */ iRangeMax[rng] * (calOffsetLoLimit*0.01),
						/* hiLim     */ iRangeMax[rng] * (calOffsetHiLimit*0.01),
						/* scaling   */ DCV::DLOG_SCALE_AUTO,
						/* units     */ DCV::DLOG_UNIT_AMP,
						/* comment   */ buff.str().c_str(),
						/* numDigits */ DCV::DlogDefaultPrecision,
						/*           */ DCV::STDF_RATIO_LINEAR);

				buff.str("");
				buff.clear();
				buff << "gain irange = " << iRangeNames[rng] ;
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
						// *******************************************************************
						// *  For the ideal case of measure voltage
						// *  The ADC value for +(max_voltage_for_the range)     ===> 0xFFFF
						// *  The ADC value of positive one LSB                  ===> 0x8001
						// *  The ADC value for 0                                ===> 0x8000
						// *  The ADC value of negative one LSB                  ===> 0xFFFF
						// *  The ADC value for -(max_voltage_for the_range)     ===> 0x0000
						// *
						// *  The equation is derived from device driver ScaleCurrentFifoValue() of
						// *  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp ...
						// *  The code must be updated, if the device driver changes the equation.
						// ******************************************************************
					double Umax_rng = iRangeMax[rng];
					double Umin_rng = -1.0 * iRangeMax[rng];
					// These constants come from the PADPS1 functional spec.  They
					// possibly account for difference from ideal value in the Isense
					// resistors?
					double const k1[] = { -1.136453, -1.000203, -1.002296, -1.000079,
						-0.99908, -0.99908 };
					double resolution = (Umax_rng * 2 * k1[rng] * 1.02) / ((double) 0xFFFF);

					// For +(max_voltage_for_the_range)
					double set_val = (Umax_rng / gain[k]) + offset[k];
					int count = (int) (set_val / resolution);
					int dac_count = count + 32768;

					int midDacVal(0x8000);
					int minDacVal(0);
					int maxDacVal(0xFFFF);
					DiagSupportLib::GetTaskLimits("ADC_LIMITS",  midDacVal, minDacVal,
						maxDacVal, 0, 0, 0);
					ostringstream comment;

					comment << "ADC value for range max " << iRangeNames[rng] << "A";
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
					comment << "ADC value for range min " << iRangeNames[rng] << "V";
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
		VI.Gate(dpsPin, VI_GATE_OFF_HIZ);
		PADPS1_DiagUtil::CalbusDisconnect(dpsPin, checkerMode, false/*voltage*/);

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
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

		for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
			int slot = slotItr.getSlotId();
				if (slot != slotNum)
				{ continue; }

			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

			PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
			for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
				for (int rng = startRange; rng < 6; ++rng) {
					int ch = rItr.getInstrRelativeId();
					slotChanKey k = make_tuple(rng, slot, ch/*cal_index*/);
					double coeffs1D[2] = {offset[k], gain[k]};
						//                                         size  rflg
						Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2,    false );
					// The double array is the coefficients C0, C1, etc. (offset, gain).
					// Subscripts are [range][channel]
					calData.mi.accessElement()[iRangeLookup[rng]][ch].setDArray(coeffs);
				}  // for rng
			}  // for rItr
			
			calData.mi.writeDataToHw(hwc);
			}  // for cal factors per slot
	}  // if dlogStatus
	}  //slot loop
	return status;
}

DCVAPI::DiagStatus TestSmallMeasureCurrent::Execute(const utl_IPinML& iPins)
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
		DiagSupportLib::GetCharParameter("displayAlarms", _displayAlarms);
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
		case DCV::calibrate:
			// For calibration, no other cals are required.  The PADPS1 forces
			// un-caled current, and the DMM corrects for the error.
			// For checker, use default cal values for everything
			calData.useDefaults += PADPS1::PADps1CalData::DPS_FV;
			calData.useDefaults += PADPS1::PADps1CalData::DPS_MV;
			calData.useDefaults += PADPS1::PADps1CalData::DPS_FI;
			calData.useDefaults += PADPS1::PADps1CalData::DPS_MI;
			break;
			break;
		case DCV::verify:
		case DCV::verify4chan:
			break;
		}
	}  // for SlotItr

	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	runtest(iPins, checkerMode);   // pass the full pin list
	
	// Return status does not really matter:  the DCV datalogger controls the
	// status displayed in the diag summary, and stored in the PDB.
	return DCVAPI::DIAGSTATUS_PASS;
}

void TestSmallMeasureCurrent::TaskCleanup(const utl_IPinML& iPins)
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
			// This turns of "use default cal values" for both large and small
			// measure current.
			calData.useDefaults -= PADPS1::PADps1CalData::DPS_MI;
		}  // for SlotItr
	}  // if calibrate


	for (PinMLIter pinItr(dpsPins.Begin()); !pinItr.End(); ++pinItr) {
		PADPS1_DiagUtil::CalbusDisconnect((*pinItr), checkerMode, false/*voltage*/);
		PADPS1_DiagUtil::GSConnect((*pinItr), false);
	}
	VI.ForceV(dpsPins, 0.0, 6.0);       // restore default force condition
	VI.Gate(dpsPins, VI_GATE_OFF_HIZ);  // restore default gate condition
	VI.SetMeasureIRange(dpsPins, 100e-3);  // restore default current sense range
	VI.SetMeasureVRange(dpsPins, 8.0);  // restore default vmeas range
	VI.SetMeasureSamples(dpsPins, 1);   // restore default sample count
}

