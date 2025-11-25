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
// Module: TestForceCurrent.cpp
//
// Purpose:   PADPS1 voltage measure check, cal, and verify
//
//////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>
#include <cmath>

#include "instruments/padps1/common/TestForceCurrent.h"
#include "instruments/padps1/common/PADPS1_DiagUtil.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "UDSDiagSupport.h"
#include "instruments/padps1/check/Padps1ChkIDRegistry.h"
#include "instruments/padps1/common/PADPS1_Cal_Vrf_TestID_Registry.h"
#include "UnisonDlog.h"
#include "support_lib/padps1/PADps1CalData.h"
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


// Forces current on the channel under test, while using the other 7
// channels to measure the current, one at a time.  The 7 measured values
// are averaged and returned as the "true" measured current.  The cal
// bus is used to connect one channel to the other.  Requires valid Current
// Measure calibration (or very loose limits, in the case of Force Current
// Chk).
static double measureZeroOffset(const UTL::PinM &forcePin, 
  const utl_IPinML &allPins, const UTL::PinM &slaveForcePin,
  double testCurrent, int rangeIdx, int checkerMode, unsigned gangMultiplier)
{
	const Core::Resource groupRsrc(allPins.GetFilteredTesterBusResource());
	double averageSum = 0.0;
	unsigned numMeasureChannels = 0;
	PADPS1_DiagUtil::CalbusRelayCtrl(forcePin, true /*close relay*/);
	if (checkerMode == DCV::verify4chan)
		PADPS1_DiagUtil::CalbusRelayCtrl(slaveForcePin, true /*close relay*/);
	VI.Gate(forcePin, VI_GATE_ON);
	utl_IPinML iTestPin = UTL_GetInternalPinML(forcePin);
	utl_IPinMLIter testPinItr(iTestPin.Begin());
	int testPinSlot = (*testPinItr).GetBoardSlot();
	int const testPinChanId(testPinItr->GetTesterBusResourceItem().getInstrRelativeId());
	int slaveTestPinChanId(testPinChanId);
	if (checkerMode == DCV::verify4chan) {
		utl_IPinML iSlaveTestPin = UTL_GetInternalPinML(slaveForcePin);
		utl_IPinMLIter slaveTestPinItr(iSlaveTestPin.Begin());
		slaveTestPinChanId = (*slaveTestPinItr).GetTesterBusResourceItem().getInstrRelativeId();
	}
	for (utl_IPinMLIter measurePinItr(allPins.Begin());
		!measurePinItr.End(); ++measurePinItr) {
		int const slot((*measurePinItr).GetBoardSlot());
		int const chanId(measurePinItr->GetTesterBusResourceItem().getInstrRelativeId());
		if (slot != testPinSlot) {
			// do not disturb other PADPS1 boards.
			continue;
		}
		if ((chanId == testPinChanId || chanId == slaveTestPinChanId)) {
			// do not force and measure on the same channel.
			continue;
		}
		if ((checkerMode == DCV::checker) && (numMeasureChannels > 3)) {
			// Reduce number of measurement channels in order to speed up execution
			// for the checker.
			continue;
		}
		PinM measurePin;
		PinM slaveMeasurePin;
		PinML slavePinML;
		if (checkerMode == DCV::verify4chan) {
			if (!(chanId % 2)) {
				measurePin = UTL_GetPinMFromPgid((*measurePinItr).GetPgid());
				slaveMeasurePin = PADPS1_DiagUtil::getSlavePin(allPins, slot, chanId);
				if (slaveMeasurePin != UTL_VOID) {
					// set ganging by 2 on the master channel
					VI.SetConfig(measurePin, 8.0, 1.0 * gangMultiplier);
					slavePinML += measurePin;
                                	slavePinML += slaveMeasurePin;
					++numMeasureChannels;
				} else
					continue;
			} else {
				continue;
			}
		} else {
			measurePin = UTL_GetPinMFromPgid((*measurePinItr).GetPgid());
			++numMeasureChannels;
		}

		VI.Gate(forcePin, VI_GATE_OFF_HIZ);
		PADPS1_DiagUtil::CalbusRelayCtrl(forcePin, false /*open relay*/);
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::CalbusRelayCtrl(slaveForcePin, false /*open relay*/);

		PADPS1_DiagUtil::CalbusRelayCtrl(measurePin, true /*close relay*/);  
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::CalbusRelayCtrl(slaveMeasurePin, true /*close relay*/);
		PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);
		VI.InitializeMeasure(measurePin);
		if ((checkerMode == DCV::checker)) {
			VI.SetMeasureSamples(measurePin, 128);
		}
		else {
			VI.SetMeasureSamples(measurePin, 256);
		}
		VI.SetMeasureDelay(measurePin, 10.0e-6);
		VI.SetClampsI(measurePin, 0.055, -0.055);
		VI.ForceV(measurePin, 0.0, 8.0);
		VI.SetMeasureIRange(measurePin, iRangeMax[rangeIdx] * gangMultiplier);
		PADPS1_DiagUtil::setCompensation(measurePin,
			PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
			PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
			PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::setCompensation(slaveMeasurePin,
			PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
			PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
			PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);

		PADPS1_DiagUtil::CalbusRelayCtrl(forcePin, true /*close relay*/);
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::CalbusRelayCtrl(slaveForcePin, true /*close relay*/);
		VI.Gate(forcePin, VI_GATE_ON);

#if 0
		PADPS1_DiagUtil::hdwWait(groupRsrc, iDelay[rangeIdx] /*usec*/);
#endif
		VI.Gate(measurePin, VI_GATE_ON);

		if (_displayAlarms) {
			// Read alarms once to clear stale flags, and a second time to see if
			// any alarm conditions persist.
			(void) VI.ReadAlarms(measurePin);
			IntM alarms = VI.ReadAlarms(measurePin);
			if (alarms[SITE_1] != 0)
			{
				ostringstream buff;
				buff << "FIrng " << (checkerMode == DCV::verify4chan ? iRangeNames4Chan[rangeIdx] : iRangeNames[rangeIdx]) << " Alarms " ;
				PADPS1_DiagUtil::DLog(
						/* testID    */ rangeIdx * 20000,
						/* PinM      */ measurePin,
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

		PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);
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
#if 0
		PADPS1_DiagUtil::hdwWait(groupRsrc, iDelay[rangeIdx] /*usec*/);
#endif
		PADPS1_DiagUtil::hdwWait(groupRsrc, 10000);

		// These delays were characterized by examining individual ADC samples
		// from the hardware, and observing when the readings settled to less than
		// approx 3 decimal digits.  The long settling delay is  believed to be
		// due to large capacitance on the backplane cal bus.
		//if (iRangeNames[rangeIdx] == "500uA") {
			PADPS1_DiagUtil::hdwWait(groupRsrc, 4000 /*usec*/);
		//}

		if (_displayAlarms) {
			// Read alarms once to clear stale flags, and a second time to see if
			// any alarm conditions persist.
			(void) VI.ReadAlarms(forcePin);
			IntM alarms = VI.ReadAlarms(forcePin);
			if (alarms[SITE_1] != 0)
			{
				ostringstream buff;
				buff << "FIrng " << (checkerMode == DCV::verify4chan ? iRangeNames4Chan[rangeIdx] : iRangeNames[rangeIdx]) << " Alarms " ;
				PADPS1_DiagUtil::DLog(
						/* testID    */ rangeIdx * 20000,
						/* PinM      */ measurePin,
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
		VI.MeasureIAverage(measurePin, result, testCurrent/*simval*/);
		double site1 = result[SITE_1];  // for debug
		if (isSimMode()) {
			site1 *= -1.0;
		}
		// Dlog the measurements from the 7 contributing channels only in factory
		// mode.  This is restricted in order to reduce the size of the STDF
		// files.
		if (PADPS1_DiagUtil::IsFactoryMode()) {
			ostringstream buff;
			buff.clear();
			buff.str("");
			buff << "Imeas from adjacent chan " ;
			PADPS1_DiagUtil::DLog(
					/* testID    */ rangeIdx * 100000 + 5,
					/* PinM      */ measurePin,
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
				for (RFloatS2DIter gang2Iter(gangRes[SITE_1].Begin()); !gang2Iter.End(); ++gang2Iter, ++slaveIter) {
					for (RFloatS1DIter gangIter((*gang2Iter).Begin());  !gangIter.End(); ++gangIter) {
						PinM slavePin(*slaveIter);
						utl_IPinML iPin = UTL_GetInternalPinML(slavePin);
						utl_IPinMLIter tmpIter(iPin.Begin());
						int const slaveChan((*tmpIter).GetTesterBusResourceItem().getInstrRelativeId()+1);

						buff.clear();
						buff.str("");
						buff << "Imeas from adjacent sub-chan " << slaveChan << endl;
						GenericDlog::DLog(
							rangeIdx * 1000000 + 5,
							slot,
							slaveChan,
							-(*gangIter),
							testCurrent / gangMultiplier,
							-10.0 * iRangeMax[rangeIdx],
							10.0 * iRangeMax[rangeIdx],				
							static_cast<DCV::DLOG_SCALE_ENUM>(dlogScaling[rangeIdx]),
							DCV::DLOG_UNIT_AMP,
							buff.str().c_str(),
							DCV::DlogDefaultPrecision,
							DCV::STDF_RATIO_LINEAR);

					}
				}
			}
		}
		averageSum -= site1;
#if defined(SHOW_DEBUG)
		cout << " meas chan " << (chanId+1) << " Imeas = " << -1.0*site1 << endl;
#endif

		// Set current to zero (or near zero) before opening either the force or
		// measure channel relay.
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

		PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);
		VI.Gate(measurePin, VI_GATE_OFF_HIZ);
		PADPS1_DiagUtil::CalbusRelayCtrl(measurePin, false /*open relay*/);  
		if (checkerMode == DCV::verify4chan)
			PADPS1_DiagUtil::CalbusRelayCtrl(slaveMeasurePin, false /*open relay*/);
		PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);

		if (checkerMode == DCV::verify4chan) {
			// unganging the channels
			VI.SetConfigIndependent(measurePin);
		}
	}  // for measurePinItr
	VI.ForceV(forcePin, 0.0, 8.0); // avoid a current spike in gate-off
	PADPS1_DiagUtil::hdwWait(groupRsrc, 10000);
	VI.Gate(forcePin, VI_GATE_OFF_HIZ);
	PADPS1_DiagUtil::CalbusRelayCtrl(forcePin, false /*open relay*/);  
	if (checkerMode == DCV::verify4chan)
		PADPS1_DiagUtil::CalbusRelayCtrl(slaveForcePin, false /*open relay*/);
	PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);
#if defined(SHOW_DEBUG)
	double retval = (averageSum / numMeasureChannels);
	cout << " average over all channels = " << retval << endl;
#endif

	return (averageSum / numMeasureChannels);
}

bool TestForceCurrent::runtest(const utl_IPinML& iPins, int checkerMode)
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

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Connect local ground sense.

	PinML allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	VI.Initialize(allPins);
	// Vmeasure cal & verify uses the DMM, so iterate through each pin serially.
	for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr)
	{
		int const slot((*iPinItr).GetBoardSlot());
		int const chanId(iPinItr->GetTesterBusResourceItem().getInstrRelativeId());
		PinM dpsPin = UTL_GetPinMFromPgid((*iPinItr).GetPgid());
		PinM slaveDpsPin;

		unsigned gangMultiplier(1);
		if (checkerMode == DCV::verify4chan) {
			gangMultiplier = 2;
			if ((!chanId % 2)) {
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

		PADPS1_DiagUtil::InitializeMeasure(dpsPin, checkerMode);
		PADPS1_DiagUtil::CalbusConnect(dpsPin, checkerMode, false /*current mode*/);
		PADPS1_DiagUtil::GuardRelayCtrl(dpsPin, true);
		//PADPS1_DiagUtil::GSConnect(dpsPin, true);

		VI.ForceV(dpsPin, 0.0, 8.0);
		VI.Gate(dpsPin, VI_GATE_ON);

		// Force Current Cal does the 50mA thru 500uA ranges first, then the 1A
		// range.  Ranges below 500uA are tested in Force Small Current Ranges,
		// using a different algorithm.
		for (int rng = 0; rng < 4; ++rng) {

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
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("IforceCheckPctOfValue",rng),
					expectErrorPctOfValue, loErrorPctOfValue, hiErrorPctOfValue, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("IforceCheckPctOfRange",rng),
					expectErrorPctOfRange, loErrorPctOfRange, hiErrorPctOfRange, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("IforceCheckPctOfRangePerVolt",rng),
					expectErrorPctOfRangePerVolt, loErrorPctOfRangePerVolt, hiErrorPctOfRangePerVolt, 0.0, 0.0, 0.0);
				break;
			case DCV::calibrate:
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("IforceCalPctOfValue",rng),
					expectErrorPctOfValue, loErrorPctOfValue, hiErrorPctOfValue, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("IforceCalPctOfRange",rng),
					expectErrorPctOfRange, loErrorPctOfRange, hiErrorPctOfRange, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("IforceCalPctOfRangePerVolt",rng),
					expectErrorPctOfRangePerVolt, loErrorPctOfRangePerVolt, hiErrorPctOfRangePerVolt, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits("IforceOffsetPctOfRange",  calOffsetExpect, calOffsetLoLimit, calOffsetHiLimit, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits("IforceGain",              calGainExpect,   calGainLoLimit,   calGainHiLimit,   1.0, 1.0, 1.0);
				break;
			case DCV::verify:
			case DCV::verify4chan:
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("IforceVrfPctOfValue",rng),
					expectErrorPctOfValue, loErrorPctOfValue, hiErrorPctOfValue, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("IforceVrfPctOfRange",rng),
					expectErrorPctOfRange, loErrorPctOfRange, hiErrorPctOfRange, 0.0, 0.0, 0.0);
				DiagSupportLib::GetTaskLimits(PADPS1_DiagUtil::getLimitName("IforceVrfPctOfRangePerVolt",rng),
					expectErrorPctOfRangePerVolt, loErrorPctOfRangePerVolt, hiErrorPctOfRangePerVolt, 0.0, 0.0, 0.0);
				break;
			}

			// For cal, we must explicitly test (measure) each range.
			std::vector<double> calPoints;
			// Check, Cal, and Verify all iterate explicitly through the 3 supported
			// V ranges.  They rely on the Unison drivers to select the proper
			// hardware voltage range, based on the requested measure voltage.
			std::vector<double> testPoints;
			switch (checkerMode) {
			case DCV::checker:
			case DCV::verify:
			case DCV::verify4chan:
				// For the 1A range, we must limit the current to 50mA.
				if (iRangeNames[rng] == "1A") {
					testPoints.push_back( 0.0 * gangMultiplier);
					testPoints.push_back(-0.05 * gangMultiplier);
					testPoints.push_back(-0.025 * gangMultiplier);
					testPoints.push_back( 0.025 * gangMultiplier);
					testPoints.push_back( 0.05 * gangMultiplier);
				}
				else {
					// Test 0V first, because this test point needs to change the DMM
					// setup.
					testPoints.push_back( 0.0 );
					testPoints.push_back(-1.00 * iRangeMax[rng] * gangMultiplier);
					testPoints.push_back(-0.50 * iRangeMax[rng] * gangMultiplier);
					testPoints.push_back( 0.50 * iRangeMax[rng] * gangMultiplier);
					testPoints.push_back( 1.00 * iRangeMax[rng] * gangMultiplier);
				}
				break;
			case DCV::calibrate:
				// Do it like it was done for HCOVI Vmeasure cal:  measure at 0, at
				// Vmin, and Vmax.  For the 1A range, we must limit the current to
				// 50mA.
				// Test 0V first, because this test point needs to change the DMM
				// setup.
				testPoints.push_back(0.0);
				if (iRangeNames[rng] == "1A") {
					testPoints.push_back(-0.05);
					testPoints.push_back( 0.05);
				}
				else {
					testPoints.push_back(-1.0 * iRangeMax[rng]);
					testPoints.push_back(iRangeMax[rng]);
				}
				break;
			}
			numTestPoints = testPoints.size();

			UTL_PROPERTY_MANAGER::SetPropertyValidation(false);
			VI.SetClampsV(dpsPin, 16.1, -2.1);
			UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
			for (unsigned tp = 0; tp < numTestPoints; ++tp) {
				UnisonDlog::bp_enableBreakPts();

				// Measure zero offset using the calibrated Imeas from the other
				// channels.  This is done because the 34401A Imeas accuracy is not
				// good at very low currents.  All other test points can be measured
				// using OVI or DMM, depending on checkerMode.
				double iforce = 0.0;
				if (PADPS1_DiagUtil::fpequal(testPoints[tp], 0.0, 1e-12)) {
					PADPS1_DiagUtil::CalbusDisconnect(dpsPin, checkerMode, false/*current mode*/);

					iforce = measureZeroOffset(dpsPin, 
						iPins, slaveDpsPin, 0.0, rng, checkerMode, gangMultiplier);
				}
				else {
					VI.ForceV(dpsPin, 0.0, 8.0);
					PADPS1_DiagUtil::hdwWait(groupRsrc, 1000);
					PADPS1_DiagUtil::SetCurrentConfig(dpsPin, checkerMode, fabs(iRangeMax[rng] * gangMultiplier),
						fabs(iRangeMax[rng] * gangMultiplier) * 0.0001);

					VI.ForceV(dpsPin, 0.0, 8.0);
					VI.Gate(dpsPin, VI_GATE_OFF_HIZ);
					PADPS1_DiagUtil::CalbusConnect(dpsPin, checkerMode, false);
					VI.Gate(dpsPin, VI_GATE_ON);
					VI.ForceI(dpsPin, testPoints[tp], iRangeMax[rng] * gangMultiplier);
					PADPS1_DiagUtil::setCompensation(dpsPin,
						PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
						PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
						PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
					if (checkerMode == DCV::verify4chan)
						PADPS1_DiagUtil::setCompensation(slaveDpsPin,
							PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
							PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
							PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);

					// Wait for Iforce to settle.  The delay can be relative to any slot in
					// the tester, so we use the first selected slot for simplicity.
					PADPS1_DiagUtil::hdwWait(groupRsrc, iDelay[rng]);

					// Use DMM (or OVI, in checker mode) to measure the current.
					iforce = PADPS1_DiagUtil::MeasureCurrent(dpsPin, checkerMode,
						testPoints[tp] /*simVal*/);
				}

				if (checkerMode == DCV::calibrate) {
					// Save cal results for later gain and offset processing.
					calPoints.push_back(iforce);
				}

				// Compute limits as % of Range and % of value, and multiply by 0.01
				// to convert % to a decimal.
				// TODO:  Common mode error (PctOfRangePerVolt) is not currently
				// included in the limits calculation.  It is probably not needed for
				// DCV, because the common mode voltage is close to zero.
				double loLimit  = iRangeMax[rng] * gangMultiplier * (loErrorPctOfRange * 0.01);
				double hiLimit  = iRangeMax[rng] * gangMultiplier * (hiErrorPctOfRange * 0.01);
				loLimit += fabs(testPoints[tp]) * (loErrorPctOfValue * 0.01);
				hiLimit += fabs(testPoints[tp]) * (hiErrorPctOfValue * 0.01);

				// Note:  do not allow DCV breakpoints while forcing high current.
				if (testPoints[tp] > 0.700)
					UnisonDlog::bp_disableBreakPts();

				ostringstream buff;
				buff << "FIrng " << (checkerMode != verify4chan ? iRangeNames[rng] : iRangeNames4Chan[rng]);
				if (checkerMode == DCV::checker)
					buff << " with OVI ";
				else
					buff << " with DMM ";
				double miRange = PADPS1_DiagUtil::GetMeasureIRange(dpsPin, checkerMode, iRangeMax[rng] * gangMultiplier);
				buff << " MIrng = " << miRange << "A";
				dlogStatus &= PADPS1_DiagUtil::DLog(
						/* testID    */ tp*100 + rng * 20000,
						/* PinM      */ dpsPin,
						/* double    */ iforce,
						/* expected  */ testPoints[tp],
						/* loLim     */ testPoints[tp] - loLimit,
						/* hiLim     */ testPoints[tp] + hiLimit,
						/* scaling   */ static_cast<DCV::DLOG_SCALE_ENUM>(dlogScaling[rng]),
						/* units     */ DCV::DLOG_UNIT_AMP,
						/* comment   */ buff.str().c_str(),
						/* numDigits */ DCV::DlogDefaultPrecision,
						/*           */ DCV::STDF_RATIO_LINEAR);
			}  // for tp
			VI.ForceI(dpsPin, 0.0, iRangeMax[rng] * gangMultiplier);

			if (checkerMode == DCV::calibrate) {
				// Calculate gain and offset.  The formula assumes that calPoints[0]
				// contains the zero offset, calPoints[1] contains the Imin
				// measurement, and calPoints[2] contains the Imax measurement.
				// Invert offset and gain before saving the values:  this is done to
				// convert the measured gain to forcing  gain for use at runtime.
				slotChanKey k = make_tuple(rng, slot, chanId);
				offset[k] = -1.0 * (calPoints[0] - testPoints[0]);
				// hcovi:  gain = CalculateGain (meterMeasured1 - meterMeasured2, measured1 - measured2);
				gain[k]   = PADPS1_DiagUtil::CalculateGain(testPoints[1], testPoints[2],
					calPoints[1], calPoints[2]);

				ostringstream buff;
				buff << "offset irange = " << iRangeNames[rng];
				dlogStatus &= PADPS1_DiagUtil::DLog(
						/* testID    */ 100000 + rng * 100,
						/* PinM      */ dpsPin,
						/* double    */ offset[k],
						/* expected  */ calOffsetExpect,
						/* loLim     */ iRangeMax[rng] * gangMultiplier * (calOffsetLoLimit*0.01),
						/* hiLim     */ iRangeMax[rng] * gangMultiplier * (calOffsetHiLimit*0.01),
						/* scaling   */ DCV::DLOG_SCALE_AUTO,
						/* units     */ DCV::DLOG_UNIT_AMP,
						/* comment   */ buff.str().c_str(),
						/* numDigits */ DCV::DlogDefaultPrecision,
						/*           */ DCV::STDF_RATIO_LINEAR);

				buff.str("");
				buff.clear();
				buff << "gain irange = " << iRangeNames[rng];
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
					//*  For the ideal case of force current
					//*  The DAC value for +(max_current_for_the range)    ===> 0xFFFF
					//*  The DAC value of positive one LSB                 ===> 0x8001
					//*  The DAC value for 0                               ===> 0x8000
					//*  The DAC value of negative one LSB                 ===> 0x7FFF
					//*  The DAC value for -(max_current_for the_range)    ===> 0x0000
					//*
					//*  The equation is derived from device driver ForceDac() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double Umax_rng    = iRangeMax[rng] * gangMultiplier;

					// For +(max_voltage_for_the_range)
					double set_val     = (Umax_rng * gain[k]) + offset[k];
					double dacOffset   = dacRangeMax[rng] / 2.0;
					int    count       = (set_val + dacOffset) * (65536.0 / dacRangeMax[rng]);

					int midDacVal(0x8000);
					int minDacVal(0);
					int maxDacVal(0xFFFF);
					DiagSupportLib::GetTaskLimits("DAC_LIMITS",  midDacVal, minDacVal,
						maxDacVal, 0, 0, 0);
					ostringstream comment;
					comment << "DAC value for range max " << iRangeMax[rng] * gangMultiplier << "A";
					dlogStatus &= PADPS1_DiagUtil::DLog(
									/* testID    */ 120000 + rng * 10,
									/* PinM      */ dpsPin,
									/* double    */ count-32768,
									/* expected  */ midDacVal,
									/* loLim     */ minDacVal,
									/* hiLim     */ maxDacVal,
									/* scaling   */ DCV::DLOG_SCALE_NONE,
									/* units     */ DCV::DLOG_UNIT_INT,
									/* comment   */ comment.str().c_str(),
									/* numDigits */ DCV::DlogDefaultPrecision,
									/*           */ DCV::STDF_RATIO_LINEAR);

					// For -(min_voltage_for_the_range)
					set_val     = (-Umax_rng * gain[k]) + offset[k];
					dacOffset   = dacRangeMax[rng] / 2.0;
					count       = (set_val + dacOffset) * (65536.0 / dacRangeMax[rng]);
					comment.clear();
					comment.str("");
					comment << "DAC value for range min " << iRangeMax[rng] * gangMultiplier << "A";
					dlogStatus &= PADPS1_DiagUtil::DLog(
									/* testID    */ 130000 + rng * 10,
									/* PinM      */ dpsPin,
									/* double    */ count-32768,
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
		PADPS1_DiagUtil::CalbusDisconnect(dpsPin, checkerMode, false/*current mode*/);
		PADPS1_DiagUtil::GSConnect(dpsPin, false);
		// TODO:  open K7 (Guard to gnd)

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
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

			PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
			for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
				for (int rng = 0; rng < 4; ++rng) {
					int ch = rItr.getInstrRelativeId();
					slotChanKey k = make_tuple(rng, slot, ch/*cal_index*/);
					double coeffs1D[2] = {offset[k], gain[k]};
					Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
					// The double array is the coefficients C0, C1, etc. (offset, gain).
					// Subscripts are [range][channel]
					calData.fi.accessElement()[iRangeLookup[rng]][ch].setDArray(coeffs);
				}  // for rng
			}  // for rItr
			
			calData.fi.writeDataToHw(hwc);
		}  // for slot
	}  // if dlogStatus

	return status;
}

DCVAPI::DiagStatus TestForceCurrent::Execute(const utl_IPinML& iPins)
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
			// For checker, use default cal values for everything.
			calData.useDefaults += PADPS1::PADps1CalData::DPS_FV;
			calData.useDefaults += PADPS1::PADps1CalData::DPS_MV;
			calData.useDefaults += PADPS1::PADps1CalData::DPS_FI;
			calData.useDefaults += PADPS1::PADps1CalData::DPS_MI;
			break;
		case DCV::calibrate:
			// For cal, use default cal values for FI only.
			// Calibrated FV is required??
			calData.useDefaults -= PADPS1::PADps1CalData::DPS_FV;
			calData.useDefaults += PADPS1::PADps1CalData::DPS_FI;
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


void TestForceCurrent::TaskCleanup(const utl_IPinML& iPins)
{
#if defined(SHOW_DEBUG)
	cout << __PRETTY_FUNCTION__ << endl;
#endif
  int pgid = iPins.GetPgid();
	PinML dpsPins = UTL_GetPinMLFromPgid(pgid);
	int checkerMode(0);
	DiagSupportLib::GetTaskParameter("CCV_MODE", checkerMode, 0 /*default*/);

	// Do not turn off calData.useDefaults here.  Do that in Small Force Current
	// Cal, after all ranges have been calibrated.

	for (PinMLIter pinItr(dpsPins.Begin()); !pinItr.End(); ++pinItr) {
		PADPS1_DiagUtil::CalbusDisconnect((*pinItr), checkerMode, false/*current mode*/);
		PADPS1_DiagUtil::GuardRelayCtrl((*pinItr), false);
		PADPS1_DiagUtil::GSConnect((*pinItr), false);
		PADPS1_DiagUtil::DisconnectMeasurement((*pinItr), checkerMode);
		// TODO:  open K7 (Guard to gnd)
	}
	VI.ForceV(dpsPins, 0.0, 8.0);       // restore default force condition
	VI.Gate(dpsPins, VI_GATE_OFF_HIZ);  // restore default gate condition
	VI.SetMeasureIRange(dpsPins, 100e-3);  // restore default current sense range
	VI.SetMeasureVRange(dpsPins, 8.0);  // restore default vmeas range
	VI.SetMeasureSamples(dpsPins, 1);   // restore default sample count
	VI.SetClampsV(dpsPins, 16.0, -2.0);
}

