
/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_Comparator.cpp
//
// Purpose: Comparators High/Low (Voh/Vol) cal and vrf tasks.
//
// History:
//          06/15/2021 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "../cal/PD3x_Cal_TestID_Registry.h"
#include "../verify/PD3x_Vrf_TestID_Registry.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "libdiags/DcvUtils/DcvZoneSearch.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"              // PD3x registers
#include "config/phx_pd3x/PD3xGlobals.h"
#include "PD3x_DiagUtil.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "PD3x_Comparator.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;

namespace {

	//******************************************************
	//* Support linear searches
	//******************************************************

#define FILT_OUT_SEARCH_DATA            1
#define VRF_LINEAR_SEARCH_STEP          1
#define DRIVER_VALIDATION_DISABLE       1
#define HOT_ZONE_TESTING                1   // 0: all in one zone; 1: one zone per slot

#define DISPLAY_VODTHRESHOLD_VALUE      0 

	int const SEARCH_SAMPLE_COUNT(1);
	double const SEARCH_FILT_RATE(0.5);

	// add some padding steps to the linear search to search 16 wider steps further than the hotzone.
	// Note: Since the generic linear search algorithm does not include the first and last points of
	//       the linear search points during the analysis, only 14 points of padding is used here.
	int const LINEAR_STEP_ZONE_PADDING(0);

	class ComparatorSearch : public DCV::DcvSearchStep
	{
		protected:
			int verbose;
			bool skipHWRead;
			double sweepVStart;
			double sweepVEnd;
			int compCount;
			int compThreshold;
			int tpFVHexVal;
			int compToAnalyze;
			std::map<int,std::map<int,std::map<int,double>>> mvTpFVMeas; // indexed by slot, channel, testpoint Voltage (hex), and measurement;
			std::map<int,std::map<int,std::map<int,std::map<int,int>>>> compTransitionCount; // indexed by slot, channel, comparator, testpoint Voltage (hex), and comparator measurement;

		public:
			//******************************************************
			//* Constructor
			//******************************************************
			ComparatorSearch(
					utl_IPinML const &  iPins,
					unsigned int        pinsPerHotzone,
					unsigned int        samplesPerExec,
					double              LSB
					) : DcvSearchStep(iPins, pinsPerHotzone, samplesPerExec, LSB, LINEAR_STEP_ZONE_PADDING)
			{
				verbose = 0;
				compCount = 1;
				compThreshold = 0;
				skipHWRead = false;
				tpFVHexVal = 0;
				compToAnalyze = VOH; //Voh default
			}

			//******************************************************
			//* Destructor
			//******************************************************
			~ComparatorSearch(){

			}

			//******************************************************
			//*
			//******************************************************
			void setVerbose(int value)
			{
				verbose = value;
			}

			void setCountAvg(int value)
			{
				compCount = value;
				compThreshold = compCount/2;
			}

			void sweepVRange(double startV, double endV)
			{
				sweepVStart = startV;
				sweepVEnd = endV;
			}

			void setSkipHWRead(bool value)
			{
				skipHWRead = value;
			}

			void setCompToAnalyze(int value)
			{
				compToAnalyze = value;
			}

			double getStepPointMVValue(int slot, int chan, int stepPoint)
			{
				if (mvTpFVMeas[slot][chan].count(stepPoint) > 0)
					return mvTpFVMeas[slot][chan][stepPoint];
				else
					return -1234.0; //step value not found on map, return bad value
			}

			void showStepResultsAroundTransition(int slot, int chan, int comparator, int stepPoint, int showRange)
			{
				for (int idx = -showRange; idx <= showRange; ++idx) {
					int step = stepPoint+idx;
					std::cout << " Slot " << slot
						<< " Chan " << chan
						<< " Comp " << ((comparator == VOH) ? "VOH" : "VOL")
						<< " Step " << step
						<< " TransCount " << compTransitionCount[slot][chan][comparator][step]
						<< " MV " << getStepPointMVValue(slot, chan, step)
						<< std::endl;
				}
			}
			//******************************************************
			//*
			//******************************************************
			virtual bool SetupStep(utl_IPinML const & zonePins, int hwVal);

			//******************************************************
			//* Use default
			//******************************************************
			bool ExecuteStep();

			//******************************************************
			//*
			//******************************************************
			virtual void GetSampleCounts(utl_IPinML const & zonePins, UTL::UnsignedS1D &count);

	}; // class ComparatorSearch

	//******************************************************
	//* Support linear searches
	//******************************************************

	//******************************************************
	//*
	//******************************************************
	bool ComparatorSearch::SetupStep(utl_IPinML const & zonePins, int hwVal)
	{
		tpFVHexVal = hwVal; //This need to occur even when skipping hardware read to get correct saved data index.

		if (skipHWRead)
			return true;

		//DD1. Set Cal DAC to sweep value.
		PinML pinsZonePins = UTL_GetPinMLFromPgid(zonePins.GetPgid());

		double fvVal = LSB * hwVal;

		PD3xDcvUtil::setCalDacFV(zonePins, fvVal, false);

		//DD2. Measure each channel and store measurement tied to testpoint, channel, slot.
		FloatM1D mvTpFVM1D(pinsZonePins.GetNumPins(), 0.0);

		VI.ClearMeasurements(pinsZonePins);//Clear measurement buffer/fifo 
		VI.StartMeasure(pinsZonePins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pinsZonePins, mvTpFVM1D, 0.0);

		utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter mvTpFVM1DIter(mvTpFVM1D, pinItr);

		for (pinItr = zonePins.Begin(); !pinItr.End(); ++pinItr) {
			int slot = (*pinItr).GetBoardSlot();
			int chan = (*pinItr).GetBoardChannel();

			double mvTpFV(*mvTpFVM1DIter);

			mvTpFVMeas[slot][chan][hwVal] = mvTpFV;
		}

# if (DISPLAY_VODTHRESHOLD_VALUE)
		char ss[128];
		sprintf(ss, "SetupStep: VTH=%X FvVal=%f", hwVal, fvVal);
		GenericDlog::DLog(50000, ss, 0, 0, 0, U_INT, "", 0, 0); // Debug statement
# endif
		return true;
	}

	//******************************************************
	//* Use default: the class definition says that it runs pattern if needed; otherwise, use default, which is just a delay
	//******************************************************
	bool ComparatorSearch::ExecuteStep()
	{
		//DD3. Execute step.
		return true;
	};

	//******************************************************
	//*
	//******************************************************
	void ComparatorSearch::GetSampleCounts(utl_IPinML const & zonePins, UTL::UnsignedS1D &count)
	{
		using namespace LTXC::PHX_PD3x::SEG1::PD3;

		PinML pins(UTL_GetPinMLFromPgid((zonePins).GetPgid()));
		///Core::Resource rsrcZonePins(zonePins.GetFilteredTesterBusResource());

		int const pinCount = zonePins.GetNumPins();

		count.Resize(pinCount, 0);

		//DD4. Read Comparator Data for sweep value (Voh and Vol) # times to remove noise.

		///TODO: Keep this block of code that used to read using DIGITAL API while performance is characterized
		//        for (int idxAvg = 0; idxAvg < compCount && !skipHWRead; ++idxAvg) {

		//            DigitalCmpStateM1D compDigLevelM1D(pins.GetNumPins(), DIGITAL_CMP_STATE_LOW);

		//            DIGITAL.ReadCompareState(pins, compDigLevelM1D, DIGITAL_CMP_STATE_HIGH);

		//            utl_IPinMLIter pinItr;
		//            utl_IRWEnumM1DIter compDigLevelM1DIter(compDigLevelM1D, pinItr);

		//            for (pinItr = zonePins.Begin(); !pinItr.End(); ++pinItr) {
		//                int slot = (*pinItr).GetBoardSlot();
		//                int chan = (*pinItr).GetBoardChannel();

		//                for (int compIdx = 0; compIdx < COMP_MAX; ++compIdx) { //0:Voh     1:Vol

		//                    if (idxAvg == 0)
		//                        compTransitionCount[slot][chan][compIdx][tpFVHexVal] = 0;

		//                    //DD5. Save the processed comparator data from previous step as comparator type, testpoint, channel, slot.
		//                    if (compIdx == VOH)
		//                        compTransitionCount[slot][chan][compIdx][tpFVHexVal] += ((*compDigLevelM1DIter == DIGITAL_CMP_STATE_HIGH) || (*compDigLevelM1DIter == DIGITAL_CMP_STATE_REVERSE)) ? 1 : 0;
		//                    else
		//                        compTransitionCount[slot][chan][compIdx][tpFVHexVal] += ((*compDigLevelM1DIter == DIGITAL_CMP_STATE_LOW) || (*compDigLevelM1DIter == DIGITAL_CMP_STATE_REVERSE)) ? 1 : 0;
		//                }
		//            }
		//        }

		///TODO: Keep this block of code that used to read using direct register read while performance is characterized
		//        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		//        Core::HWContext::ResourcePusher rsrcPush(hwc, zonePins.GetFilteredTesterBusResource());
		//    
		//        const Core::Resource groupRsrc(hwc.getResource());
		//        Core::Register &reg(hwc.getRegister());
		//    
		//        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
		//            int const slot(segItr.getSlotId());
		//            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
		//                int const chan(rItr.getInstrRelativeId());
		//    
		//                Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		//                reg.setResource(hwc.getResource());
		//    
		//                for (int idxAvg = 0; idxAvg < compCount && !skipHWRead; ++idxAvg) {
		//                    int compState = reg.read(TG_MODE_STB);
		//        
		//                    for (int compIdx = 0; compIdx < COMP_MAX; ++compIdx) { //0:Voh     1:Vol
		//        
		//                        if (idxAvg == 0)
		//                            compTransitionCount[slot][chan][compIdx][tpFVHexVal] = 0;
		//        
		//                        //DD5. Save the processed comparator data from previous step as comparator type, testpoint, channel, slot.
		//                        if (compIdx == VOH)
		//                            compTransitionCount[slot][chan][compIdx][tpFVHexVal] += (compState & TG_MODE_STB_CHI) ? 1 : 0;
		//                        else
		//                            compTransitionCount[slot][chan][compIdx][tpFVHexVal] += (compState & TG_MODE_STB_CLO) ? 1 : 0;
		//                    }
		//                }
		//            }
		//        }


		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::HWContext::ResourcePusher rsrcPush(hwc, zonePins.GetFilteredTesterBusResource());

		Core::DmaAccessBuffer dmabuff(hwc.getRegister(), zonePins.GetNumSRecs());

		const Core::Resource groupRsrc(hwc.getResource());
		for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
			int const slot(segItr.getSlotId());
			std::map <int, unsigned> resultmap;

			for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
				int const chan(rItr.getInstrRelativeId());
				dmabuff.setResource(*rItr);
				dmabuff.postRead(TG_MODE_STB, resultmap[chan]);
			}

			for (int idxAvg = 0; idxAvg < compCount && !skipHWRead; ++idxAvg) {

				dmabuff.doDma();

				for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
					int const chan(rItr.getInstrRelativeId());
					int compState = resultmap[chan];

					for (int compIdx = VOH; compIdx < COMP_MAX; ++compIdx) { //0:Voh     1:Vol

						if (idxAvg == 0)
							compTransitionCount[slot][chan][compIdx][tpFVHexVal] = 0;

						//DD5. Save the processed comparator data from previous step as comparator type, testpoint, channel, slot.
						if (compIdx == VOH)
							compTransitionCount[slot][chan][compIdx][tpFVHexVal] += (compState & TG_MODE_STB_CHI) ? 1 : 0;
						else
							compTransitionCount[slot][chan][compIdx][tpFVHexVal] += (compState & TG_MODE_STB_CLO) ? 1 : 0;
					}
				}
			}
			dmabuff.clear();
		}


		utl_IPinMLIter pinItr;
		utl_IRWUnsignedS1DIter countS1Iter(count, pinItr);

		for (pinItr = zonePins.Begin(); !pinItr.End(); ++pinItr) {
			int slot = (*pinItr).GetBoardSlot();
			int chan = (*pinItr).GetBoardChannel();

			int compStateCount = compTransitionCount[slot][chan][compToAnalyze][tpFVHexVal];

			if ((compToAnalyze == VOH) && (compStateCount > compThreshold))
				*countS1Iter = 1;
			else if ((compToAnalyze == VOL) && (compStateCount < compThreshold))
				*countS1Iter = 1;
		}

		return;
	}

	std::vector<double> polyMult(std::vector<double> coeffA, std::vector<double> coeffB, double scalarMult, int maxDeg)
	{
		std::vector<double> finalCoeff(maxDeg+1, 0.0);
		for (int idxA = 0; idxA < coeffA.size(); ++idxA)
			for (int idxB = 0; idxB < coeffB.size(); ++idxB) {
				int polyDeg = idxA + idxB;

				if (polyDeg > maxDeg)
					continue;

				finalCoeff[polyDeg] += coeffA[idxA]*coeffB[idxB];
			}

		for (int idxF = 0; idxF < finalCoeff.size(); ++idxF)
			finalCoeff[idxF] *= scalarMult;

		return finalCoeff;
	}

}


bool PD3x_Comparator::runtest(const utl_IPinML& iPins, int dcvMode)
{
	double dummyVar(0.0);
	bool status(true);
	bool isSim(TesterBusIf::isSimMode());
	int pwrMode(0);
	int verbose(0);
	int dbgShowTransRange(0);
	int measSamples(1);
	double mvRangeVoltage(6.0);
	double compLevelSearchRange(0.0);
	double compLevelSearchCoarseStep(0.0);
	double compLevelSearchFineStep(0.0);
	double compLevelSearchRangeOverhead(0.0);
	int compLevelSearchAvg(1);
	int numTestPoints(2);
	double tpCompLevelHigh(0.0);
	double tpCompLevelLow(0.0);
	bool skipCompVohCalUpdate(false);
	bool skipCompVolCalUpdate(false);

	double tpCompLevelPercentLimit(0.0);
	double tpCompLevelOffsetLimit(0.0);

	bool modeHVRange(false);
	double compMidPoint(0.0);

	DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
	DiagSupportLib::GetCharParameter("Verbose", verbose);
	DiagSupportLib::GetCharParameter("DbgShowTransRange", dbgShowTransRange);
	DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
	DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
	DiagSupportLib::GetCharParameter("CompLevelSearchRange", compLevelSearchRange);
	DiagSupportLib::GetCharParameter("CompLevelSearchCoarseStep", compLevelSearchCoarseStep);
	DiagSupportLib::GetCharParameter("CompLevelSearchFineStep", compLevelSearchFineStep);
	DiagSupportLib::GetCharParameter("CompLevelSearchRangeOverhead", compLevelSearchRangeOverhead);
	DiagSupportLib::GetCharParameter("CompLevelSearchAvg", compLevelSearchAvg);
	DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
	DiagSupportLib::GetCharParameter("TpCompLevelHigh", tpCompLevelHigh);
	DiagSupportLib::GetCharParameter("TpCompLevelLow", tpCompLevelLow);
	DiagSupportLib::GetCharParameter("SkipCompVohCalUpdate", skipCompVohCalUpdate);
	DiagSupportLib::GetCharParameter("SkipCompVolCalUpdate", skipCompVolCalUpdate);

	DiagSupportLib::GetTaskLimits("TpCompLevelPercentLimit", dummyVar, dummyVar, tpCompLevelPercentLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TpCompLevelOffsetLimit", dummyVar, dummyVar, tpCompLevelOffsetLimit, 0.0, 0.0, 0.0);

	std::vector<PinInfoStatusData> pinInfoStatusData1D[COMP_MAX];// holds all pin data
	pinInfoStatusData1D[VOH].assign(iPins.GetNumPins(), PinInfoStatusData());
	pinInfoStatusData1D[VOL].assign(iPins.GetNumPins(), PinInfoStatusData());

	modeHVRange = (pwrMode == 2) ? true : false;
	compMidPoint = PMU_DCV_MID_RANGE[pwrMode];

	const double minSearchValue = (modeHVRange) ? 0.0 : -12.5;
	const double maxSearchValue = (modeHVRange) ? 25.0 : 12.5;

	bool isSearchHighToLow(tpCompLevelHigh < tpCompLevelLow);

	std::vector<double> testPoints;

	double stepTp = (tpCompLevelHigh - tpCompLevelLow)/ (numTestPoints - 1);

	for (int idx = 0; idx < numTestPoints; ++idx) {
		double tp(tpCompLevelLow + idx * stepTp);
		testPoints.push_back(tp);
	}

	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	if (verbose & SIM_TRACE)
		Core::TesterBusIf().enableLog();

	//1. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
	PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

	DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);

	VI.InitializeMeasure(pins);
	VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);

	//2. Close CDACHVOUT to CAL_FORCE switches on all four segments.
	PD3xDcvUtil::setCalSwitch(iPins, CDAC_CF_ALL, CONNECT);

	//3. Close EXT_FORCE on all channels.
	PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, PMU_CON_EF);

	//4. Close K_PMU and K_ADC for all channels.

	// Since the VI driver sets the FVMI operating mode by default, the firmware will manipuate or
	// disconnect K_PMU when it switches from MI to MV due to the connect state #4 (K_PMU open) for
	// FNMV. To work around the firmware, we need to call VI.StartMeasure to set MV and then
	// connect K_PMU for the special CalDac connection. When we call VI.StartMeasure to actually
	// do the measurement, firmware will not disconnect the K_PMU.
	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

	PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, CONNECT);

	//5. Set ADC for MV (Mode1: +/-12.5V or Mode2: 0V to 25V) Range.
	VI.SetMeasureSamples(pins, measSamples);
	VI.SetMeasureVRange(pins, mvRangeVoltage);
	VI.SetMeasureDelay(pins, 5e-6);

	//10. Repeat 6-9 for all comparator test points.
	for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
		const double tp = testPoints[tpIdx];
		double tpCompLevelExpect(tp);
		double tpCompLevelLoLimit = tp - (fabs(tp-compMidPoint)*tpCompLevelPercentLimit + tpCompLevelOffsetLimit);
		double tpCompLevelHiLimit = tp + (fabs(tp-compMidPoint)*tpCompLevelPercentLimit + tpCompLevelOffsetLimit);
		int commonDlogId = 10000*tpIdx;

		char tpStr[80];
		sprintf(tpStr, "%g V", tp);

		//6. Set Comparators Voh and Vol to the same level.
		DIGITAL.SetVohVol(pins, tp, tp);

		//7. With Cal DAC, sweep comparator levels in coarse steps and find the transition points for all channel comparators, MV at the channel on each step.
		double searchCoarseStart = tp - compLevelSearchRange/2;
		double searchCoarseEnd = tp + compLevelSearchRange/2;

		//For verify, the coarse search range is limited to testpoint limits range plus extra from search range.
		if (dcvMode == VERIFY) {
			searchCoarseStart = tpCompLevelLoLimit - compLevelSearchRange/2;
			searchCoarseEnd = tpCompLevelHiLimit + compLevelSearchRange/2;
		}

		int searchStart(searchCoarseStart / compLevelSearchCoarseStep);
		int searchStop(searchCoarseEnd / compLevelSearchCoarseStep);

		IntS1D bottomCoarseSearch(slotCount, searchStart);
		IntS1D topCoarseSearch(slotCount, searchStop);

		//Ensure that search range will not exceed MV range
		if (isSearchHighToLow)
			std::swap(searchCoarseStart, searchCoarseEnd);

		if (searchCoarseStart < minSearchValue)
			searchCoarseStart = minSearchValue;
		if (searchCoarseEnd > maxSearchValue)
			searchCoarseEnd = maxSearchValue;

		if (isSearchHighToLow)
			std::swap(searchCoarseStart, searchCoarseEnd);

		IntS1D bottomCoarseResult(slotCount, searchStart);
		IntS1D topCoarseResult(slotCount, searchStop);

		FloatS1D searchCoarseResultsVohS1D(pins.GetNumPins(), 0.0);
		FloatS1D searchCoarseResultsVolS1D(pins.GetNumPins(), 0.0);

		ComparatorSearch searchCoarseStep(iPins, HOT_ZONE_TESTING, SEARCH_SAMPLE_COUNT, compLevelSearchCoarseStep);

		searchCoarseStep.setCountAvg(compLevelSearchAvg);
		searchCoarseStep.sweepVRange(searchCoarseStart, searchCoarseEnd);
		searchCoarseStep.setSkipHWRead(false);
		searchCoarseStep.setCompToAnalyze(VOH);

		if (!isSim)
			DcvLinearSearch(searchCoarseStep, bottomCoarseResult, topCoarseResult, VRF_LINEAR_SEARCH_STEP, SEARCH_SAMPLE_COUNT, searchCoarseResultsVohS1D);

		searchCoarseStep.setSkipHWRead(true);
		searchCoarseStep.setCompToAnalyze(VOL);

		if (!isSim)
			DcvLinearSearch(searchCoarseStep, bottomCoarseResult, topCoarseResult, VRF_LINEAR_SEARCH_STEP, SEARCH_SAMPLE_COUNT, searchCoarseResultsVolS1D);

		//8. Determine the search range across all channels for the comparator level.
		utl_IPinMLIter pinItr;
		utl_IRWFloatS1DIter searchCoarseResultsVohS1DIter(searchCoarseResultsVohS1D, pinItr);
		utl_IRWFloatS1DIter searchCoarseResultsVolS1DIter(searchCoarseResultsVolS1D, pinItr);

		double maxRangeVal(0.0);
		double minRangeVal(0.0);
		bool firstRun(true);

		for (pinItr = iPins.Begin(); !pinItr.End() && !isSim; ++pinItr) {

			double measSamples[2] = {*searchCoarseResultsVohS1DIter, *searchCoarseResultsVolS1DIter} ;

			for (int measIdx = VOH; measIdx < COMP_MAX; ++measIdx) {

				double meas = measSamples[measIdx];

				if(isSim)
					meas = tp;

				if ((meas < searchCoarseStart) || (meas > searchCoarseEnd)) //skip meas if no transition point found (inf). 
					continue;

				if (firstRun) {
					maxRangeVal = minRangeVal = meas;
					firstRun = false;
				} else {
					if (maxRangeVal < meas)
						maxRangeVal = meas;
					if (minRangeVal > meas)
						minRangeVal = meas;
				}
			}
		}

		//Apply additional fine search range overhead to compensate for search code offset in coarse search.
		minRangeVal -= compLevelSearchRangeOverhead + compLevelSearchCoarseStep/2;
		maxRangeVal += compLevelSearchRangeOverhead + compLevelSearchCoarseStep/2;

		//Ensure that search range will not greater than defined Search Range
		if (isSearchHighToLow)
			std::swap(searchCoarseStart, searchCoarseEnd);

		if (minRangeVal < searchCoarseStart)
			minRangeVal = searchCoarseStart;
		if (maxRangeVal > searchCoarseEnd)
			maxRangeVal = searchCoarseEnd;

		if (isSearchHighToLow)
			std::swap(searchCoarseStart, searchCoarseEnd);


		//9. With Cal DAC, sweep the search range of the previous step from comparator levels in fine step and find the transition points for all channel comparators, MV at the channel on each step.
		double searchFineStart = (isSearchHighToLow) ? maxRangeVal : minRangeVal;
		double searchFineEnd = (isSearchHighToLow) ? minRangeVal : maxRangeVal;

		if (verbose & SUPPORT_INFO)
			std::cout << "Fine search Start: " <<  searchFineStart << "V End: " << searchFineEnd << "V Comparators @ " << tp << "V " << std::endl;

		searchStart = round(searchFineStart / compLevelSearchFineStep);
		searchStop = round(searchFineEnd / compLevelSearchFineStep);

		IntS1D bottomFineSearch(slotCount, searchStart);
		IntS1D topFineSearch(slotCount, searchStop);

		IntS1D bottomFineResult(slotCount, searchStart);
		IntS1D topFineResult(slotCount, searchStop);

		FloatS1D searchFineResultsVohS1D(pins.GetNumPins(), 0.0);
		FloatS1D searchFineResultsVolS1D(pins.GetNumPins(), 0.0);

		ComparatorSearch searchFineStep(iPins, HOT_ZONE_TESTING, SEARCH_SAMPLE_COUNT, compLevelSearchFineStep);

		searchFineStep.setCountAvg(compLevelSearchAvg);
		searchFineStep.sweepVRange(searchFineStart, searchFineEnd);
		searchFineStep.setSkipHWRead(false);
		searchFineStep.setCompToAnalyze(VOH);

		if (!isSim)
			DcvLinearSearch(searchFineStep, bottomFineResult, topFineResult, VRF_LINEAR_SEARCH_STEP, SEARCH_SAMPLE_COUNT, searchFineResultsVohS1D);

		searchFineStep.setSkipHWRead(true);
		searchFineStep.setCompToAnalyze(VOL);

		if (!isSim)
			DcvLinearSearch(searchFineStep, bottomFineResult, topFineResult, VRF_LINEAR_SEARCH_STEP, SEARCH_SAMPLE_COUNT, searchFineResultsVolS1D);


		utl_IRWFloatS1DIter searchFineResultsVohS1DIter(searchFineResultsVohS1D, pinItr);
		utl_IRWFloatS1DIter searchFineResultsVolS1DIter(searchFineResultsVolS1D, pinItr);

		for (int compIdx = VOH; compIdx < COMP_MAX; ++compIdx) {

			int tpCompLevelDlogId = commonDlogId + compIdx*1000;

			std::stringstream tpCompLevelDlogMsg;
			tpCompLevelDlogMsg << "Comparator " << ((compIdx == VOH) ? "Voh" : "Vol") << " threshold @ " << tpStr;

			int pinIdx(0);
			for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
				int slot = (*pinItr).GetBoardSlot();
				int chan = (*pinItr).GetBoardChannel();
				bool logStatus(true);

				double tpCompLevel(0.0);
				int tpFineStepPoint(0);
				double tpCompLevelMV(0.0);

				double tpCompLevelAdj(0.0);

				if(isSim) {
					tpCompLevelAdj = tpCompLevelExpect;
				} else {
					tpCompLevel = (compIdx == VOH) ? *searchFineResultsVohS1DIter : *searchFineResultsVolS1DIter;
					tpFineStepPoint = tpCompLevel / compLevelSearchFineStep;
					tpCompLevelMV = searchFineStep.getStepPointMVValue(slot, chan, tpFineStepPoint);

					tpCompLevelAdj = tpCompLevelMV;
				}

				if (verbose & SUPPORT_INFO && dbgShowTransRange > 0)
					searchFineStep.showStepResultsAroundTransition(slot, chan, compIdx, tpFineStepPoint, dbgShowTransRange);

				logStatus &= GenericDlog::DLog(
						/* testID   */ tpCompLevelDlogId,
						/* slot     */ slot,
						/* chan     */ chan+1,
						/* value    */ tpCompLevelAdj,
						/* expected */ tpCompLevelExpect,
						/* loLim    */ tpCompLevelLoLimit,
						/* hiLim    */ tpCompLevelHiLimit,
						/* scaling  */ DCV::DLOG_SCALE_AUTO,
						/* units    */ DCV::DLOG_UNIT_VOLT,
						/* comment  */ tpCompLevelDlogMsg.str().c_str());

				status &= logStatus;

				if (dcvMode == CALIBRATE) {
					int const dataIdx(pinIdx);
					pinInfoStatusData1D[compIdx][dataIdx].slot = slot;
					pinInfoStatusData1D[compIdx][dataIdx].chNum = chan;
					pinInfoStatusData1D[compIdx][dataIdx].expect1D.push_back(tp);
					pinInfoStatusData1D[compIdx][dataIdx].meas1D.push_back(tpCompLevelAdj);
					pinInfoStatusData1D[compIdx][dataIdx].isPass &= logStatus;
				}
			}
		}
	}


	if (dcvMode == CALIBRATE) {
		std::set<int> calDataSlots;
		int vRange(-1);

		vRange = (pwrMode == 2) ? VRANGE_25V : VRANGE_12p5V;

		for (int compIdx = VOH; compIdx < COMP_MAX; ++compIdx) {

			//Skip software/hardware cal update
			if (((compIdx == VOH) && skipCompVohCalUpdate) || ((compIdx == VOL) && skipCompVolCalUpdate))
				continue;

			//iterate through each pin stored in vector 
			for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D[compIdx].begin(); it != pinInfoStatusData1D[compIdx].end(); ++it) {
				int const slot((*it).slot);
				int const chan((*it).chNum);

				calDataSlots.insert(slot);

				if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 

					std::vector<double> coeffs1D;
					coeffs1D.push_back(0.0);//offset
					coeffs1D.push_back(1.0);//gain
					coeffs1D.push_back(0.0);//c2
					coeffs1D.push_back(0.0);//c3

					std::vector<double> coeffsPreCal1D;
					coeffsPreCal1D.push_back(0.0);//offset
					coeffsPreCal1D.push_back(1.0);//gain
					coeffsPreCal1D.push_back(0.0);//c2
					coeffsPreCal1D.push_back(0.0);//c3

					Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
					PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

					if (!CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, coeffsPreCal1D))
						return false;

					if (!compPreCal) {
						if (compIdx == VOH) {
							coeffsPreCal1D[0] = calData.ppmu.preCalVoh.accessElement()[vRange][chan].getD(0);
							coeffsPreCal1D[1] = calData.ppmu.preCalVoh.accessElement()[vRange][chan].getD(1);
							coeffsPreCal1D[2] = calData.ppmu.preCalVoh.accessElement()[vRange][chan].getD(2);
							coeffsPreCal1D[3] = calData.ppmu.preCalVoh.accessElement()[vRange][chan].getD(3);
						} else {
							coeffsPreCal1D[0] = calData.ppmu.preCalVol.accessElement()[vRange][chan].getD(0);
							coeffsPreCal1D[1] = calData.ppmu.preCalVol.accessElement()[vRange][chan].getD(1);
							coeffsPreCal1D[2] = calData.ppmu.preCalVol.accessElement()[vRange][chan].getD(2);
							coeffsPreCal1D[3] = calData.ppmu.preCalVol.accessElement()[vRange][chan].getD(3);
						}
					}

					if (!compPreCal) {
						std::vector<double> scalrVec(1,1.0);
						std::vector<double> coeffsX1 = polyMult(coeffsPreCal1D, scalrVec, coeffs1D[1], 3);
						std::vector<double> coeffsX2 = polyMult(coeffsPreCal1D, coeffsPreCal1D, 1.0, 3);
						std::vector<double> coeffsX3 = polyMult(coeffsPreCal1D, coeffsX2, coeffs1D[3], 3);
						coeffsX2 = polyMult(coeffsX2, scalrVec, coeffs1D[2], 3);

						coeffs1D[0] += coeffsX1[0]+coeffsX2[0]+coeffsX3[0];
						coeffs1D[1]  = coeffsX1[1]+coeffsX2[1]+coeffsX3[1];
						coeffs1D[2]  = coeffsX1[2]+coeffsX2[2]+coeffsX3[2];
						coeffs1D[3]  = coeffsX1[3]+coeffsX2[3]+coeffsX3[3];
					}

					Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.

					if (compPreCal) {
						if (compIdx == VOH)
							calData.ppmu.preCalVoh.accessElement()[vRange][chan].setDArray(coeffs);
						else
							calData.ppmu.preCalVol.accessElement()[vRange][chan].setDArray(coeffs);
					} else {
						if (compIdx == VOH)
							calData.ppmu.voh.accessElement()[vRange][chan].setDArray(coeffs);
						else
							calData.ppmu.vol.accessElement()[vRange][chan].setDArray(coeffs);
					}
				}
			}
		}

		// write new real cal to hardware
		Core::HWContext hwc;
		for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
			PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

			if (compPreCal) {
				{
					Core::Resource const & rsrc(calData.ppmu.preCalVoh.getManagedRsrcs());
					Core::HWContext::ResourcePusher pusher(hwc, rsrc);
					calData.writePmuPreCalDatatoHw(hwc, calData.ppmu.preCalVoh.getElement(), PMU_VOH);
				}
				{
					Core::Resource const & rsrc(calData.ppmu.preCalVol.getManagedRsrcs());
					Core::HWContext::ResourcePusher pusher(hwc, rsrc);
					calData.writePmuPreCalDatatoHw(hwc, calData.ppmu.preCalVol.getElement(), PMU_VOL);
				}
			} else {
				{
					Core::Resource const & rsrc(calData.ppmu.voh.getManagedRsrcs());
					Core::HWContext::ResourcePusher pusher(hwc, rsrc);
					calData.ppmu.voh.writeDataToHw(hwc);
				}
				{
					Core::Resource const & rsrc(calData.ppmu.vol.getManagedRsrcs());
					Core::HWContext::ResourcePusher pusher(hwc, rsrc);
					calData.ppmu.vol.writeDataToHw(hwc);
				}
			}
		}
	}


	if (verbose & SIM_TRACE)
		Core::TesterBusIf().disableLog();

	return status;
}


LTXC::DCVAPI::DiagStatus PD3x_Comparator::Execute(const utl_IPinML& iPins)
{
	int dcvModeInt(0);
	slotCount = 0; //needed for search function parameter
	DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
	DiagSupportLib::GetTaskParameter("CompPreCal", compPreCal, false);
	DcvMode dcvMode((DcvMode)dcvModeInt);

	switch (dcvMode) {
		case CALIBRATE:
			GenericDlog::useRegistry(PD3x_cal_Registry);
			break;
		case VERIFY:
			GenericDlog::useRegistry(PD3x_vrf_Registry);
			break;
		default:
			break;
	}

	Core::HWContext hwc;
	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
		int slotNum(slotItr.getSlotId());

		if ((dcvMode == CALIBRATE) && compPreCal) {
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
			PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));
			{
				Core::Resource const & rsrc(calData.ppmu.voh.getManagedRsrcs());
				Core::HWContext::ResourcePusher pusher(hwc, rsrc);
				calData.ppmu.voh.writeDefaultsToHw(hwc);
			}
			{
				Core::Resource const & rsrc(calData.ppmu.vol.getManagedRsrcs());
				Core::HWContext::ResourcePusher pusher(hwc, rsrc);
				calData.ppmu.vol.writeDefaultsToHw(hwc);
			}
		}
		slotCount++;
	}  // for SlotItr


	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	runtest(iPins, dcvMode);   // pass the full pin list

	// Return status does not really matter:  the DCV datalogger controls the
	// status displayed in the diag summary, and stored in the PDB.
	return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_Comparator::TaskCleanup(const utl_IPinML& iPins)
{
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	//11. FV 0V with Cal DAC.
	PD3xDcvUtil::setCalDacFV(iPins, 0.0, false);

	//12. Open K_PMU and K_ADC for all channels.
	PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

	//13. Open EXT_FORCE on all channels.
	PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

	//14. Open CDACHVOUT to CAL_FORCE switches on all four segments.
	PD3xDcvUtil::setCalSwitch(iPins, CDAC_CF_ALL, DISCONNECT);

	//15. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
	VI.InitializeMeasure(pins);
	VI.Disconnect(pins);

}

