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
// Module: TestMeasureCurrent.cpp
//
// Purpose:   PADPS1 voltage measure check, cal, and verify
//
//////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>
#include <cmath>

#include "instruments/padps1/common/TestMeasureCurrent.h"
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

};

bool TestMeasureCurrent::runtest(const utl_IPinML& iPins, int checkerMode)
{
#if defined(SHOW_DEBUG)
	cout << __PRETTY_FUNCTION__ << endl;
#endif
	bool status (true);
	bool dlogStatus    = true;
	bool enableOverRangeTest(false);
	DiagSupportLib::GetTaskParameter("enableOverRangeTest", enableOverRangeTest, false /*default*/);
	slotChanMap offset;
	slotChanMap gain;
	bool dmmInitDone(false);

	unsigned numTestPoints(0);

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	PinML allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	VI.Initialize(allPins);
	// Vmeasure cal & verify uses the DMM, so iterate through each pin serially.
	for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr)
	{
		int const slot((*iPinItr).GetBoardSlot());
		int const chanId((*iPinItr).GetTesterBusResourceItem().getInstrRelativeId());
		PinM dpsPin = UTL_GetPinMFromPgid((*iPinItr).GetPgid());
		PinM slaveDpsPin;
		PinML slavePinML;

		unsigned gangMultiplier(1);
		if (checkerMode == DCV::verify4chan) {
			gangMultiplier = 2;
			if (!(chanId % 2)) {
				slaveDpsPin = PADPS1_DiagUtil::getSlavePin(iPins, slot, chanId);
				if (slaveDpsPin != UTL_VOID) {
					// set ganging by 2 on the master channel
					VI.SetConfig(dpsPin, 8.0, 1.0 * gangMultiplier);
					slavePinML += dpsPin;
					slavePinML += slaveDpsPin;
				} else
					continue;	
			} else {
				// skip on the slave channel
				continue;
			}
		}

		if (checkerMode != DCV::checker) {
		    if (!dmmInitDone) {
			PADPS1_DiagUtil::InitializeMeasure(dpsPin, checkerMode);
			dmmInitDone = true;
		    }
		}
		else {
		    //TO_DO only needed once per crate?
		    PADPS1_DiagUtil::InitializeMeasure(dpsPin, checkerMode);
		}

		PADPS1_DiagUtil::CalbusConnect(dpsPin, checkerMode, false /*current*/);
		PADPS1_DiagUtil::GuardRelayCtrl(dpsPin, true);
		PADPS1_DiagUtil::GSConnect(dpsPin, true);
		// TODO:  close K7 (Guard to gnd)

		VI.Gate(dpsPin, VI_GATE_ON);

		// Measure Current Cal does the 1A thru 500uA ranges.
		// Ranges below 500uA are tested in Force Small Current Ranges,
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
				// For the 1A range, we must limit the current to 50mA.
				if (iRangeNames[rng] == "1A") {
					testPoints.push_back(-0.05);
					testPoints.push_back(-0.025);
					testPoints.push_back( 0.0);
					testPoints.push_back( 0.025);
					testPoints.push_back( 0.05);
				}
				else {
					// multiply by 1.001 to allow for rounding error.
					for (double i=(-1.0*iRangeMax[rng]); i <= (iRangeMax[rng] * 1.001); i += inc[rng]) {
						testPoints.push_back(1.0*i);
					}
				}
				break;
			case DCV::verify:
			case DCV::verify4chan:
				// For the 1A range, we must limit the current to 50mA.
				if (iRangeNames[rng] == "1A") {
					testPoints.push_back(-0.05 * gangMultiplier);
					testPoints.push_back(-0.025 * gangMultiplier);
					testPoints.push_back( 0.0);
					testPoints.push_back( 0.025 * gangMultiplier);
					testPoints.push_back( 0.05 * gangMultiplier);
				}
				else {
					testPoints.push_back(-1.0 * iRangeMax[rng] * gangMultiplier);
					testPoints.push_back(0.0);
					testPoints.push_back(iRangeMax[rng] * gangMultiplier);
				}
				break;
			case DCV::calibrate:
				// Do it like it was done for HCOVI Vmeasure cal:  measure at 0, at
				// Vmin, and Vmax.  For the 1A range, we must limit the current to
				// 50mA.
				testPoints.push_back(0.0);
				if (iRangeNames[rng] == "1A") {
					testPoints.push_back(-0.05);
					testPoints.push_back( 0.05);
				}
				else {
					testPoints.push_back(-0.85 * iRangeMax[rng]);
					testPoints.push_back( 0.85 * iRangeMax[rng]);
				}
				break;
			}
			numTestPoints = testPoints.size();

			// Configure DMM or OVI for current measurement.
			// 0.001 == 1mA resolution.
			PADPS1_DiagUtil::SetCurrentConfig(dpsPin, checkerMode, fabs(iRangeMax[rng] * gangMultiplier),
				fabs(iRangeMax[rng] * gangMultiplier) * 0.0001);

			VI.ForceV(dpsPin, 0.0, 8.0);
			if (checkerMode == DCV::checker) {
			    VI.InitializeMeasure (dpsPin);
			}
			VI.SetMeasureIRange(dpsPin, iRangeMax[rng] * gangMultiplier);
			
			UTL_PROPERTY_MANAGER::SetPropertyValidation(false);
			VI.SetClampsI(dpsPin,  0.1, -0.1);
			VI.SetClampsV(dpsPin, 16.1, -2.1);
			UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
			for (unsigned tp = 0; tp < numTestPoints; ++tp) {
				UnisonDlog::bp_enableBreakPts();
				if (((checkerMode == DCV::calibrate) || (checkerMode == DCV::verify) || (checkerMode == DCV::verify4chan))
					&& (PADPS1_DiagUtil::fpequal(testPoints[tp], 0.0, 1e-12))) {
					// For the zero-offset measurement, open all relays, force a (any)
					// current, and measure locally.  With no path to ground for the
					// force current, no current will flow.

					VI.ForceV(dpsPin, 0.0, 8.0);
					PADPS1_DiagUtil::setCompensation(dpsPin,
						PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
						PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
						PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
					if (checkerMode == DCV::verify4chan)
						PADPS1_DiagUtil::setCompensation(slaveDpsPin,
							PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
							PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
							PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
					//VI.Gate(dpsPin, VI_GATE_OFF_HIZ);

					PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);
					PADPS1_DiagUtil::CalbusDisconnect(dpsPin, checkerMode, false /*current*/);
					PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);
					//VI.Gate(dpsPin, VI_GATE_ON);
				}

				VI.ForceI(dpsPin, testPoints[tp], iRangeMax[rng] * gangMultiplier);

				// The VI.ForceI driver code changes the compensation settings, so the
				// diag needs to set its required compensation here.
				// Use string compare here to avoid uncertainty of floating-point ==.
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
				PADPS1_DiagUtil::hdwWait(groupRsrc, 1 * iDelay[rng] * gangMultiplier);

				std::string const iRangeName(checkerMode != verify4chan ? iRangeNames[rng] : iRangeNames4Chan[rng]);

				if (_displayAlarms) {
					// See if alarms were set for any channel, not just the channel under
					// test.
					// TODO:  Limit the loop to channels on the current slot only.
					// Read alarms once to clear stale flags, and a second time to see if
					// any alarm conditions persist.  Read just twice, then iterate.
					(void) VI.ReadAlarms(allPins);
					IntM1D alarms = VI.ReadAlarms(allPins);
					{
						int ch=0;
						for (PinMLIter pItr(allPins.Begin()); !pItr.End(); ++pItr, ++ch) {
						if (alarms[SITE_1][ch] != 0)
						{
							ostringstream buff;
							buff << "MIrng " << iRangeName.c_str() << " Alarms " ;
							dlogStatus &= PADPS1_DiagUtil::DLog(
								/* testID    */ tp*10 + rng * 20000,
								/* PinM      */ (*pItr),
								/* double    */ alarms[SITE_1][ch],
								/* expected  */ 0,
								/* loLim     */ 0,
								/* hiLim     */ 0,
								/* scaling   */ DCV::DLOG_SCALE_NONE,
								/* units     */ DCV::DLOG_UNIT_HEX32,
								/* comment   */ buff.str().c_str(),
								/* numDigits */ DCV::DlogDefaultPrecision,
								/*           */ DCV::STDF_RATIO_LINEAR);
						}
					}
					}
				}  // if _displayAlarms

				FloatM result;
				int numSamples=0;
				switch (checkerMode) {
				case DCV::calibrate:
				case DCV::verify:
				case DCV::verify4chan:
					numSamples=500;
					break;
				case DCV::checker:
					numSamples=30;
					break;
				}
				VI.SetMeasureSamples (dpsPin, numSamples);
#if 1
				VI.MeasureIAverage(dpsPin, result, testPoints[tp]/*simval*/);
#else
				// Debug code to display the individual samples.
				FloatM1D resultM1D;
				VI.MeasureISamples(dpsPin, resultM1D, testPoints[tp]/*simval*/);
				double average=0.0;
				for (int i=0; i<numSamples; ++i) {
					double r = resultM1D[SITE_1][i];
					cout << r << endl;
					average += r;
				}
				average /= numSamples;
				result[SITE_1] = average;
#endif

				double iforce = testPoints[tp];
				// Use DMM (or OVI, in checker mode) to spot-cal the force current,
				// unless measuring with open relays (when it is zero by definition).
				if (! (((checkerMode == DCV::calibrate) || (checkerMode == DCV::verify) || (checkerMode == DCV::verify4chan))
						&& (PADPS1_DiagUtil::fpequal(testPoints[tp], 0.0, 1e-12))) ) {
					iforce = PADPS1_DiagUtil::MeasureCurrent(dpsPin, checkerMode,
						testPoints[tp] /*simVal*/);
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

				if (checkerMode == DCV::calibrate) {
					// Save actual cal points (measurements) for later gain and offset
					// processing.
					calPoints.push_back(iforce);
					adcMeas.push_back(result[SITE_1]);
				}
				ostringstream buff;
				buff << "average ADC value, MIrng " << iRangeName.c_str();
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
				if (PADPS1_DiagUtil::IsFactoryMode() && checkerMode == DCV::verify4chan) {
					FloatM2D gangRes;
					FloatM2D simRes;
					gangRes.Resize(2, 1);
					simRes.Resize(2, 1);
					double const testPoint(testPoints[tp] / gangMultiplier);
					simRes[SITE_1][0][0] = testPoint;
					simRes[SITE_1][1][0] = testPoint;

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
							OSS << "average ADC value, MIrng " << iRangeName.c_str() << ", sub-chan " << slaveChan << endl;
							GenericDlog::DLog(
								(tp+1)*100 + (rng+1) * 200000 + 2,
								slot,
								slaveChan,
								(*gangIter),
								testPoint,
								testPoint - 10*loLimit/gangMultiplier,
								testPoint + 10*hiLimit/gangMultiplier,
								DCV::DLOG_SCALE_AUTO,
								DCV::DLOG_UNIT_AMP,
								OSS.str().c_str(),
								DCV::DlogDefaultPrecision,
								DCV::STDF_RATIO_LINEAR);
						}
					}
				}
				buff.str("");
				buff.clear();
				buff << "Iforce measured by";
				if (checkerMode == DCV::checker)
					buff << " OVI ";
				else
					buff << " DMM ";
				buff << "MIrng " << iRangeName.c_str();
				if (! (((checkerMode == DCV::calibrate) || (checkerMode == DCV::verify) || (checkerMode == DCV::verify4chan))
					&& (PADPS1_DiagUtil::fpequal(testPoints[tp], 0.0, 1e-12))) ) {
					dlogStatus &= PADPS1_DiagUtil::DLog(
							/* testID    */ tp*100 + rng * 20000 + 4,
							/* PinM      */ dpsPin,
							/* double    */ iforce,
							/* expected  */ testPoints[tp],
							/* loLim     */ testPoints[tp] - 10*loLimit,
							/* hiLim     */ testPoints[tp] + 10*hiLimit,
							/* scaling   */ static_cast<DCV::DLOG_SCALE_ENUM>(dlogScaling[rng]),
							/* units     */ DCV::DLOG_UNIT_AMP,
							/* comment   */ buff.str().c_str(),
							/* numDigits */ DCV::DlogDefaultPrecision,
							/*           */ DCV::STDF_RATIO_LINEAR);
				}


				// Note:  do not allow DCV breakpoints while forcing high current.
				if (testPoints[tp] > 0.700)
					UnisonDlog::bp_disableBreakPts();

			double difference = result[SITE_1] - iforce;
			buff.str("");
			buff.clear();
			if (! (((checkerMode == DCV::calibrate) || (checkerMode == DCV::verify) || (checkerMode == DCV::verify4chan))
					&& (PADPS1_DiagUtil::fpequal(testPoints[tp], 0.0, 1e-12))) ) {
					buff << "difference, MIrng " << iRangeName.c_str();
				}
			else {
					buff << "absolute Imeas, MIrng " << iRangeName.c_str();
			}
					dlogStatus &= PADPS1_DiagUtil::DLog(
							/* testID    */ tp*100 + rng * 20000+6,
							/* PinM      */ dpsPin,
							/* double    */ difference,
							/* expected  */ 0.0,
							/* loLim     */ 0 - 1.0*loLimit,
							/* hiLim     */ 0 + 1.0*hiLimit,
							/* scaling   */ static_cast<DCV::DLOG_SCALE_ENUM>(dlogScaling[rng]),
							/* units     */ DCV::DLOG_UNIT_AMP,
							/* comment   */ buff.str().c_str(),
							/* numDigits */ DCV::DlogDefaultPrecision,
							/*           */ DCV::STDF_RATIO_LINEAR);


				if (((checkerMode == DCV::calibrate) || (checkerMode == DCV::verify) || (checkerMode == DCV::verify4chan))
					&& (PADPS1_DiagUtil::fpequal(testPoints[tp], 0.0, 1e-12))) {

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
					// Restore the connection that was opened for the zero-offset
					// measurement.
					PADPS1_DiagUtil::CalbusConnect(dpsPin, checkerMode, false /*current*/);
					//SPR 164526 - Add delay after connect per H. Vo
					PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);

					VI.Gate(dpsPin, VI_GATE_ON);
					PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);
				}
			}  // for tp

			VI.ForceI(dpsPin, 0.0, iRangeMax[rng] * gangMultiplier);
			// Set compensation again, to avoid oscillation.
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
				// Calculate gain and offset.  The formula assumes that adcMeas[0]
				// contains the zero offset, adcMeas[1] contains the Imin measurement,
				// and adcMeas[2] contains the Imax measurement.
				// Invert offset before saving the values:  this is done because the
				// HCOVI driver subtracted the offset, while the PADPS1 driver adds
				// it.
				// TODO:  divide by 1.064 ??
				slotChanKey k = make_tuple(rng, slot, chanId);
				offset[k] = (testPoints[0] - (adcMeas[0]));
				gain[k]   = 1.0 / PADPS1_DiagUtil::CalculateGain(
					adcMeas[1], adcMeas[2], calPoints[1], calPoints[2]);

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
					//*******************************************************************
					//*  For the ideal case of measure voltage
					//*  The ADC value for +(max_voltage_for_the range)     ===> 0xFFFF
					//*  The ADC value of positive one LSB                  ===> 0x8001
					//*  The ADC value for 0                                ===> 0x8000
					//*  The ADC value of negative one LSB                  ===> 0xFFFF
					//*  The ADC value for -(max_voltage_for the_range)     ===> 0x0000
					//*
					//*  The equation is derived from device driver ScaleCurrentFifoValue() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp ...
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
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

					comment << "ADC value for range max " << iRangeMax[rng] << "A";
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
					comment << "ADC value for range min " << -1.0 * iRangeMax[rng] << "V";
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
		PADPS1_DiagUtil::hdwWait(groupRsrc, 10000);
		VI.Gate(dpsPin, VI_GATE_OFF_HIZ);
		PADPS1_DiagUtil::CalbusDisconnect(dpsPin, checkerMode, false/*current*/);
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
					calData.mi.accessElement()[iRangeLookup[rng]][ch].setDArray(coeffs);
				}  // for rng
			}  // for rItr
			
			calData.mi.writeDataToHw(hwc);
		}  // for slot
	}  // if dlogStatus

	return status;
}

DCVAPI::DiagStatus TestMeasureCurrent::Execute(const utl_IPinML& iPins)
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
		DiagSupportLib::GetCharParameter("displayAlarms", _displayAlarms);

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


void TestMeasureCurrent::TaskCleanup(const utl_IPinML& iPins)
{
#if defined(SHOW_DEBUG)
	cout << __PRETTY_FUNCTION__ << endl;
#endif
	int pgid = iPins.GetPgid();
	PinML dpsPins = UTL_GetPinMLFromPgid(pgid);
	bool dmmInitDone(false);
	int checkerMode(0);
	DiagSupportLib::GetTaskParameter("CCV_MODE", checkerMode, 0 /*default*/);

	// Don't turn off useDefaults here:  do it in Small Measure Current Cal,
	// after ALL ranges have been calibrated.

	for (PinMLIter pinItr(dpsPins.Begin()); !pinItr.End(); ++pinItr) {
		PADPS1_DiagUtil::CalbusDisconnect((*pinItr), checkerMode, false/*current*/);
		PADPS1_DiagUtil::GuardRelayCtrl((*pinItr), false);
		PADPS1_DiagUtil::GSConnect((*pinItr), false);
		if (checkerMode != DCV::checker) {
		    if (!dmmInitDone) {
			PADPS1_DiagUtil::InitializeMeasure((*pinItr), checkerMode);
			dmmInitDone = true;
		    }
		}
		else {
		    //TO_DO only needed once per crate?
		    PADPS1_DiagUtil::InitializeMeasure((*pinItr), checkerMode);
		}
		// TODO:  open K7 (Guard to gnd)
	}
	VI.ForceV(dpsPins, 0.0, 6.0);       // restore default force condition
	VI.Gate(dpsPins, VI_GATE_OFF_HIZ);  // restore default gate condition
	VI.SetMeasureIRange(dpsPins, 100e-3);  // restore default current sense range
	VI.SetMeasureVRange(dpsPins, 8.0);  // restore default vmeas range
	VI.SetMeasureSamples(dpsPins, 1);   // restore default sample count
}

