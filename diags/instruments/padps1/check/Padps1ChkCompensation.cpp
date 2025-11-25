/*************************************************************************\
* (c) Copyright 2016-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// File: Padps1ChkCompensation.cpp
// Description: PADPS1 Compensation Check
//

#include <cmath>
#include "Sba/Sba.h"
#include "InitTester.h"               // For GetIDriverPointer()
#include "Padps1ChkCompensation.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Resource::Instrument
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "UDSDiagSupport.h"
#include "vi/diag/VIDiag.h"
#include "genericDlog.h"            // for class GenericDlog
#include "boost/lexical_cast.hpp"

//#define SHOW_DEBUG
// Force Current is the normal algorithm.  Undefine this to use Force Voltage
// (alternate algorithm).
#define FORCE_CURRENT

using namespace LTXC;
using namespace Core;
using namespace UTL;

namespace {
	bool enableGainTest = true;
	bool enableRiseTimeTest = true;
};

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace std;

// This method is where parameters are initialized.
void Padps1ChkCompensation::InitParams(const utl_IPinML& pins)
{
}

// This method is where Hardware setup is done.
void Padps1ChkCompensation::TaskSetup(const utl_IPinML&)
{
}

// This forces current and makes the measurements for a given gain selection.
void Padps1ChkCompensation::forceAndMeasure(PinM testPin,
	Core::Resource groupRsrc,
	PADPS1_DiagUtil::PADPS1_COMP_GAIN1 comp_gain1_range,
	PADPS1_DiagUtil::PADPS1_COMP_GAIN2 comp_gain2_range,
	int gain1Index,   // [0..4]
	int gain2Index,   // [0..1]
	int numAverages,
	double samplePeriod,
	double vrange,
	double expect,
	double lolmt,
	double hilmt
	)
{
	double measured1, fi, offset;
	int usecDelay = 20000;  // microseconds
	bool const dcTest = true;

	// Set force current value to full value, will cause "LOOP_ERR_OUT" to go
	// to clamp, ~0.5V
	fi = 1.0;
	VI.Gate(testPin, VI_GATE_ON);
	// Iterate through the gain selections by integer index.  Do not iterate
	// through the enum values:  they are not sequential.

	std::ostringstream comment;
	comment.str("");
	comment << "Gain1=" << compGain1Strings[gain1Index]
		<< ", Gain2=" << compGain2Strings[gain2Index]
		<< ", Comp Time=" << compTimeStrings[4] ;
	PADPS1_DiagUtil::setCompensation(testPin,
		comp_gain1_range,
		comp_gain2_range,
		PADPS1_DiagUtil::PADPS1_COMP_TIME_INFINITE, dcTest);
#ifdef FORCE_CURRENT
	VI.SetClampsV(testPin, 8.0, -2.0);
#else
	VI.SetClampsI(testPin, 1.0, -1.0);
#endif
	VI.InitializeMeasure(testPin);
	VI.SetMeasureSamples(testPin, numAverages);
	VI.SetMeasureDelay(testPin, samplePeriod);
	VI.SetMeasureVRange(testPin, 8.0);

#ifdef FORCE_CURRENT
	VI.ForceV(testPin, 0.0, 8.0);  // select 8V range
	VI.ForceI(testPin, 0.0, 1.0);  // force zero current on 1A range
	// Set compensation again, because the driver changes compensation when
	// forcing current.
	PADPS1_DiagUtil::setCompensation(testPin,
		comp_gain1_range,
		comp_gain2_range,
		PADPS1_DiagUtil::PADPS1_COMP_TIME_INFINITE, dcTest);
#else
	VI.ForceV(testPin, 0.0, 8.0);
#endif
	PADPS1_DiagUtil::hdwWait(groupRsrc, usecDelay);
	FloatM resultM(1);
	FloatM utlVoidM(1);
	utlVoidM = UTL_VOID;
	// pass in UTL_VOID to execute the physical driver read to clear the accumlate samples
	VI.MeasureVAverage(testPin, resultM, utlVoidM); 
	if (TesterBusIf::isSimMode())
		resultM = 0.0; // stuff sim value
	offset = resultM[SITE_1];

#ifdef FORCE_CURRENT
	VI.ForceI(testPin, fi, 1.0);  // force test current
	// Set compensation again, because the driver changes compensation when
	// forcing current.
	PADPS1_DiagUtil::setCompensation(testPin,
		comp_gain1_range,
		comp_gain2_range,
		PADPS1_DiagUtil::PADPS1_COMP_TIME_INFINITE, dcTest);
#else
	VI.ForceV(testPin, 8.0, 8.0);
#endif
	PADPS1_DiagUtil::hdwWait(groupRsrc, usecDelay);
	// pass in UTL_VOID to execute the physical driver read to clear the accumlate samples
	VI.MeasureVAverage(testPin, resultM, utlVoidM);
	if (TesterBusIf::isSimMode())
		resultM = 0.0; // stuff sim value
	measured1 = resultM[SITE_1];

#ifdef SHOW_DEBUG
	cout<<"Offset: " << offset << "\tMeasured: " << measured1<<endl;
#endif
	measured1 = measured1-offset;

	PADPS1_DiagUtil::DLog(
		/* testID    */ 20000 + (gain1Index * 10) + (gain2Index * 100),
		/* PinM      */ testPin,
		/* double    */ measured1,
		/* expected  */ expect,
		/* loLim     */ lolmt,
		/* hiLim     */ hilmt,
		/* scaling   */ static_cast<DCV::DLOG_SCALE_ENUM>(DCV::DLOG_SCALE_AUTO),
		/* units     */ DCV::DLOG_UNIT_VOLT,
		/* comment   */ comment.str().c_str(),
		/* numDigits */ DCV::DlogDefaultPrecision,
		/*           */ DCV::STDF_RATIO_LINEAR);

	PADPS1_DiagUtil::hdwWait(groupRsrc, usecDelay);
#ifdef FORCE_CURRENT
	VI.ForceI(testPin, 0.0, 1.0);
#else
	VI.ForceV(testPin, 0.0, 8.0);
#endif
	PADPS1_DiagUtil::setCompensation(testPin,
		comp_gain1_range,
		comp_gain2_range,
		PADPS1_DiagUtil::PADPS1_COMP_TIME_9US, false /*DCTEST*/);
	PADPS1_DiagUtil::hdwWait(groupRsrc, usecDelay);
	VI.Gate(testPin, VI_GATE_OFF_HIZ);
}

// This method is where the task is performed.
DCVAPI::DiagStatus Padps1ChkCompensation::Execute(const utl_IPinML& iPins)
{
	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	bool useOpVars = !PADPS1_DiagUtil::IsSequencerSMCPlus();

// mcollins SPR150881 01/28/2014
// The instrument has a known tendency to oscillate with certain compensation
// settings The compensation gain checks use extensive averaging to remove
// these oscillations

	double expect = 0.0;
	double lolmt  = 0.0;
	double hilmt  = 0.0;
	double vrange = 8.0;
	int numSamples = 1000;
	int numAverages = 4000;
	double samplePeriod = 10e-6;

	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// Get Char Params and/or Opvars.
	if( !DiagSupportLib::GetCharParameter ("enableGainTest", enableGainTest))
		cout << "Internal Error: Characaterization Parameter enableGainTest not found, defaulting to " << enableGainTest << endl;
	if( !DiagSupportLib::GetCharParameter ("enableRiseTimeTest", enableRiseTimeTest))
		cout << "Internal Error: Characaterization Parameter enableRiseTimeTest not found, defaulting to " << enableRiseTimeTest << endl;
	if( useOpVars ) {
		const char * OpVarName = "ENABLE_GAIN_TEST";
		enableGainTest = DiagSupportLib::GetBoolOpVar( OpVarName );
		OpVarName = "ENABLE_RISE_TIME_TEST";
		enableRiseTimeTest = DiagSupportLib::GetBoolOpVar( OpVarName );
	} // TODO: remove when characterization parameters are editable in the TestTool.
#ifdef SHOW_DEBUG
	if (enableGainTest)
		cout << "enableGainTest = " << enableGainTest <<  endl;
	if (enableRiseTimeTest)
		cout << "enableRiseTimeTest = " << enableRiseTimeTest <<  endl;
#endif

	if (enableGainTest) {
		//* Compensation Gain setting checks  X1/16, X1/4, X1, X4, Comp9 GAIN = X1 
		GenericDlog::DLogSubtitle("Compensation Gain");

		for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {

			const Core::Resource rsrc((*iPinItr).GetTesterBusResourceItem());
			int slot = rsrc.getFirstResourceItem().getSlotId();
			Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
			const Core::InstrumentId &instrId(instr->getId());
			int variation = 0;
			try {
				variation = boost::lexical_cast<int>((instrId.variationId()));
			}
			catch (const boost::bad_lexical_cast &e) {
				// Variation should always be integer format, 0 <= v <= 99, but just
				// in case somebody goofed, handle that gracefully:
				variation = 0;
			}
			catch (...) {
				throw;
			}

			PinM testPin = UTL_GetPinMFromPgid((*iPinItr).GetPgid());
			VI.Gate(testPin, VI_GATE_ON);
			// Iterate through the gain selections by integer index.  Do not iterate
			// through the enum values:  they are not sequential.
			PADPS1_DiagUtil::PADPS1_COMP_GAIN1 comp_gain1_range = PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X1;
			PADPS1_DiagUtil::PADPS1_COMP_GAIN2 comp_gain2_range = PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5;
			for (int gain1=0; gain1 < 5; ++gain1) {
				switch (gain1) {
				case 0:
					comp_gain1_range = PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0;
					vrange = 4.0;
					numAverages = 1000;
					samplePeriod = 8e-6;  // period s/b a multiple of 4usec
					break;
				case 1:
					comp_gain1_range = PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X1_16;   // gain = 1/16
					vrange = 4.0;
					numAverages = 1000;
					samplePeriod = 8e-6;
					break;
				case 2:
					comp_gain1_range = PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X1_4;
					vrange = 4.0;
					numAverages = 2000;
					samplePeriod = 8e-6;
					break;
				case 3:
					comp_gain1_range = PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X1;
					vrange = 8.0;
					numAverages = 4000;
					samplePeriod = 100e-6;
					break;
				case 4:
					comp_gain1_range = PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X4;
					vrange = 8.0;
					numAverages = 4000;
					samplePeriod = 100e-6;
					break;
				}

				std::string limitName("Gain1_" + compGain1Strings[gain1]);
				// If board variation is -02 or newer, use the new test limits.
				if (variation >= 2)
					limitName += "_02";
				DiagSupportLib::GetTaskLimits(limitName.c_str(),
					expect, lolmt, hilmt, 0.0, 0.0, 0.0);

				forceAndMeasure(testPin,
					groupRsrc,
					comp_gain1_range,
					comp_gain2_range,
					gain1,
					0,    // gain2Index, x1.5
					numAverages,
					samplePeriod,
					vrange,
					expect,
					lolmt,
					hilmt);
			}  // for gain1 

			for (int gain2 = 0; gain2 < 2; ++gain2) {
				switch (gain2) {
				case 0:
					comp_gain2_range = PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5;
					break;
				case 1:
					comp_gain2_range = PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X5;
					break;
				}
				comp_gain1_range = PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X1;
				vrange = 8.0;
				numAverages = 4000;
				samplePeriod = 100e-6;
				std::string limitName("Gain2_" + compGain2Strings[gain2]);
				if (variation >= 2)
					limitName += "_02";
				DiagSupportLib::GetTaskLimits(limitName.c_str(),
					expect, lolmt, hilmt, 0.0, 0.0, 0.0);

				forceAndMeasure(testPin,
					groupRsrc,
					comp_gain1_range,
					comp_gain2_range,
					3,   // gain1Index, x1
					gain2,
					numAverages,
					samplePeriod,
					vrange,
					expect,
					lolmt,
					hilmt);

			}  // for gain2 
			VI.Gate(testPin, VI_GATE_OFF_HIZ);
		}  // for iPinItr

	}  // _gain1Test

	if (enableRiseTimeTest) {
		//* Compensation Time setting checks 

		GenericDlog::DLogSubtitle("Compensation Time");

		double period = 0.0;      // sample period in seconds
		unsigned periodUsec = 0;  // integer period in microseconds
		bool const dcTest = false;
		int timeDelay = 1;
		PADPS1_DiagUtil::PADPS1_COMP_TIME comp_time_range = PADPS1_DiagUtil::PADPS1_COMP_TIME_INFINITE;
		StiSba *sba((StiSba*) GetIDriverPointer(TH_SLOT_SBA));

		for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
			int slot = (*iPinItr).GetBoardSlot();
			unsigned const sbaSlot(SbaSlotForCageSlot(slot));
			sba->BoardInit(sbaSlot);
			PinM testPin = UTL_GetPinMFromPgid((*iPinItr).GetPgid());
			VI.Gate(testPin, VI_GATE_ON);
			// TODO:  add test for i==4 (infinite time const)
			for (int i=0; i < 4;  ++i) {
				vrange = 8.0;
				numSamples = 1200;
				switch (i) {
				case 0:
					//* Compensation Time 9400uS 
					comp_time_range = PADPS1_DiagUtil::PADPS1_COMP_TIME_4500US;
					period = 24e-6;
					periodUsec = 24;
					timeDelay = 10000;
					break;
				case 1:
					//* Compensation Time 940uS 
					comp_time_range = PADPS1_DiagUtil::PADPS1_COMP_TIME_450US;
					period = 20e-6;
					periodUsec = 20;
					timeDelay = 1000;
					break;
				case 2:
					//* Compensation Time 98uS 
					comp_time_range = PADPS1_DiagUtil::PADPS1_COMP_TIME_50US;
					period = 4.0e-6;
					periodUsec = 4;
					timeDelay = 1000;
					break;
				case 3:
					//* Compensation Time 14uS 
					comp_time_range = PADPS1_DiagUtil::PADPS1_COMP_TIME_9US;
					period = 4.0e-6;
					periodUsec = 4;
					timeDelay = 1000;
					break;
				case 4: //not used
					//* Compensation Time Infinity 
					comp_time_range = PADPS1_DiagUtil::PADPS1_COMP_TIME_INFINITE;
					period = 4.0e-6;
					periodUsec = 4;
					timeDelay = 1000;
					break;
				}
				std::string limitName("CompTime_" + compTimeStrings[i]);
				DiagSupportLib::GetTaskLimits(limitName.c_str(),
					expect, lolmt, hilmt, 0.0, 0.0, 0.0);

				std::ostringstream comment;
				comment.str("");
				comment << "Gain X1=0, Gain X2=1.5, Comp Time "
					<< compTimeStrings[i] ;
				PADPS1_DiagUtil::setCompensation(testPin,
					PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					comp_time_range, dcTest);

				// This is really a measure setup call.  ADC sampling does not
				// actually begin until the call to SyncBusCPUTrigger().
				VIDIAG.StartMeasureSync(
						testPin,
						VI_MEASURE_V,
						VI_MEASURE_SAMPLES,
						8.0,  // vrange
						numSamples,
						period,
						VI_TRIGGER_START,
						CONNECT_ON,
						1);   // sync line

				VI.SetClampsI(testPin, 1.0, -1.0);
				VI.ForceV(testPin, 0.0, 8.0);
				PADPS1_DiagUtil::setCompensation(testPin,
					PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					comp_time_range, dcTest);
				PADPS1_DiagUtil::hdwWait(groupRsrc, 100000);  // usec

				// TODO:  Replace this with a Unison driver call that generates
				// triggers.
				sba->SyncBusCPUTrigger(sbaSlot, static_cast<SYNCBUS_LINE>(1));

				PADPS1_DiagUtil::hdwWait(groupRsrc, 1000);  // usec
				VI.ForceV(testPin, 8.0, 8.0);
				PADPS1_DiagUtil::hdwWait(groupRsrc, timeDelay);
				PADPS1_DiagUtil::hdwWait(groupRsrc, 100000);  // usec

				FloatM2D resultM2D(1);
				FloatM2D utlVoidM2D(1);
				utlVoidM2D = UTL_VOID;
				// pass in UTL_VOID to execute the physical driver read to clear the accumlate samples
				VI.ReadMeasureSamples(testPin, resultM2D, utlVoidM2D);
				if (TesterBusIf::isSimMode())
					resultM2D = 8.0; // stuff sim value
#ifdef SHOW_DEBUG
				cout << "Sample data:" << endl;
				for (int n = 0; n<numSamples;n++)
				{
					cout << resultM2D[SITE_1][0][n] << endl;
				}
				cout << endl;
#endif

				double  startValue = 0.0;
				double  endValue = 0.0;
				int startIndex=0;
				int endIndex=0;

				for (int n = 0; n<50; n++) {
					startValue += fabs(resultM2D[SITE_1][0][n]);
				}
				startValue = (startValue/50.0);

				for (int n = numSamples -50; n<numSamples; n++) {
					endValue += fabs(resultM2D[SITE_1][0][n]);
				}
				endValue = (endValue/50.0);

#ifdef SHOW_DEBUG
				std::cout << "Start Value = " << startValue << "\tEnd Value = " << endValue <<std::endl;
#endif

				//find 10% point
				for (int n = 0; n<numSamples;n++) {
					 if ((0.1 * endValue) < fabs(resultM2D[SITE_1][0][n])) {
#ifdef SHOW_DEBUG
						cout <<"10% Value " << 0.1 * endValue
							<< "\tArray Value " << fabs(resultM2D[SITE_1][0][n]) << endl;
#endif
						startIndex = n;
						break;
					 }
				}
				//find the 90% point
				for (int n = 0; n<numSamples;n++) {
					 if ((0.9 * endValue) < fabs(resultM2D[SITE_1][0][n])) {
#ifdef SHOW_DEBUG
						cout <<"90% Value " << 0.9 * endValue
							<< "\tArray Value " << fabs(resultM2D[SITE_1][0][n]) << endl;
#endif
						endIndex = n;
						break;
					 }
				}

				double risetime = (1 + endIndex - startIndex) * period;
#ifdef SHOW_DEBUG
				std::cout << "Start Index = " << startIndex << "\tEnd Index = " << endIndex << "\t riseTime = " << risetime <<std::endl;
				std::cout << "Sample period = " << period << std::endl;
#endif
				PADPS1_DiagUtil::DLog(
					/* testID    */ 10000 + i * 10,
					/* PinM      */ testPin,
					/* double    */ risetime,
					/* expected  */ expect,
					/* loLim     */ lolmt,
					/* hiLim     */ hilmt,
					/* scaling   */ static_cast<DCV::DLOG_SCALE_ENUM>(DCV::DLOG_SCALE_AUTO),
					/* units     */ DCV::DLOG_UNIT_SEC,
					/* comment   */ comment.str().c_str(),
					/* numDigits */ DCV::DlogDefaultPrecision,
					/*           */ DCV::STDF_RATIO_LINEAR);

				PADPS1_DiagUtil::hdwWait(groupRsrc, 20000);  // usec
				VI.ForceV(testPin, 0.0, 8.0);
			}  // for comp_time_range
			VI.Gate(testPin, VI_GATE_OFF_HIZ);
		}  // for iPinItr
	}  // enableRiseTimeTest

  return (DIAGSTATUS_PASS);
}

// This method is where Hardware cleanup is done (also called when user
// presses reset).
void Padps1ChkCompensation::TaskCleanup(const utl_IPinML& iPins)
{
#if defined(SHOW_DEBUG)
  cout << __PRETTY_FUNCTION__ << endl;
#endif
	int pgid = iPins.GetPgid();
  PinML testPins = UTL_GetPinMLFromPgid(pgid);
  int checkerMode(0);
  DiagSupportLib::GetTaskParameter("CCV_MODE", checkerMode, 0 /*default*/);

  for (PinMLIter pinItr(testPins.Begin()); !pinItr.End(); ++pinItr) {
	  PADPS1_DiagUtil::CalbusDisconnect((*pinItr), checkerMode, false/*voltage*/);
	  PADPS1_DiagUtil::GuardRelayCtrl((*pinItr), false);
	  PADPS1_DiagUtil::GSConnect((*pinItr), false);
	  PADPS1_DiagUtil::DisconnectMeasurement((*pinItr), checkerMode);
	  // TODO:  open K7 (Guard to gnd)
  }
  VI.ForceV(testPins, 0.0, 8.0);       // restore default force condition
  VI.Gate(testPins, VI_GATE_OFF_HIZ);  // restore default gate condition
  VI.SetMeasureIRange(testPins, 100e-3);  // restore default current sense range
  VI.SetMeasureVRange(testPins, 8.0);  // restore default vmeas range
  VI.SetMeasureSamples(testPins, 1);   // restore default sample count
  VI.SetClampsV(testPins, 16.0, -2.0);
}

// This method is called when the characterization parameters are modified and
// should be used to validate the input values for the characterization
// parameters.
void Padps1ChkCompensation::UpdateCharParams(const utl_IPinML& iPins)
{
}






