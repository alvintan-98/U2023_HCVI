/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "libdiags/DcvUtils/DcvZoneSearch.h"                    // Class definition must be the first #include
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "libdiags/polyFitCal/polyFitCal.h"                     // for ComputeLinearRegression()
#include "genericDlog.h"                                        // for GenericDlog
#include "UDSDiagSupport.h"                                     // for DiagSupportLib::GetCharParameter

#include <iomanip>
#include <stdlib.h>                     // for abs()
#include <algorithm>                    // for std::min()
#include <math.h>                       // for INFINITY

using namespace LTXC;
using namespace Core;
using namespace UTL;

//----------------------------------------------------------

// our compiler does not process unnamed namespaces correctly - must use a different name in each file
namespace DcvZoneSearch_cpp {

	static bool verbose;

	unsigned int debug_srch(0);
	void debug_enable()
	{
		bool debugSearchEnable(false);
		DiagSupportLib::GetCharParameter("DebugSearchEnable",debugSearchEnable);
		verbose = debugSearchEnable;

		int debugSearchOptions(23);
		DiagSupportLib::GetCharParameter("DebugSearchOptions",debugSearchOptions);
		debug_srch = debugSearchEnable ? debugSearchOptions : 0;
		if (debugSearchEnable)
		{
				std::cout
					<< '\n'
				<< "Char parameter DebugSearchEnable = true" << std::endl
				<< "Char parameter DebugSearchOptions = " << debugSearchOptions << " (0x"
					<< std::hex << std::setfill('0') << std::setw(8) << debug_srch
				<< std::dec << std::setfill(' ') << ")\n"
					<< "  bit values:\n"
				<< "    bit    value  enables messages for:\n"
				<< "   ------  -----  -----------------------------------\n"
				<< "   0x0001      1  binary (per zone) results\n"
				<< "   0x0002      2  binary step up/down decision\n"
				<< "   0x0004      4  binary search current and next step\n"
				<< "   0x0010     16  binary search conditions\n"
				<< "   0x0100    256  linear search\n"
				<< "   0x1000   4096  Analysis conditions\n"
				<< "   0x2000   8192  Analysis input values\n"
				<< "   0x4000  16384  Analysis details\n"
				<< "   0x8000  32768  Analysis result\n"
					<< std::endl;
					// " ... TODO: add more debug messages for linear\n"
					// " 0x100 = print the linear ...
			}
	} // end debug_enable()

}; // end namespace DcvZoneSearch_cpp
using namespace DcvZoneSearch_cpp;

//----------------------------------------------------------

namespace DCV {

//----------------------------------------------------------
// Constructor
DcvSearchStep::DcvSearchStep(
	const utl_IPinML   &iPins,
	unsigned int        pins_per_hotzone,
	unsigned int        samples_per_exec,
	double              lsb,
	int nOfstepsToAddForLinearSearch) 
: searchPins(iPins)
, pinsPerHotZone(std::min(pins_per_hotzone, 1u))
, samplesPerExec(samples_per_exec)
, LSB(lsb)
, _zoneFilter(iPins, pins_per_hotzone)
, _slotMap(_zoneFilter.SlotPinMLGroupMap())
, numHotZones(1)
, numOfstepsToAddForLinearSearch(nOfstepsToAddForLinearSearch)
{
	debug_enable();

	savedStartGrpHotZone.clear();
	savedStopGrpHotZone.clear();

	zoneList.clear();
	if (pinsPerHotZone == 0) {
		// All channels in the same zone
		zoneList.push_back(searchPins);
    savedStartGrpHotZone.push_back(0);
    savedStopGrpHotZone.push_back(0);
	}
	else {
		// One zone per board
		DCVAPI::SlotIPinMLMap ::iterator it;
		numHotZones = 0;
		for (it = _slotMap.begin(); it != _slotMap.end(); ++it) {
			// int thisSlot = (*it).first;
			zoneList.push_back((*it).second);
			savedStartGrpHotZone.push_back(0);
			savedStopGrpHotZone.push_back(0);
			++numHotZones;
		}
	}
	deadPinMask.clear();
	deadPinMask.resize(numHotZones);
}

//----------------------------------------------------------
// Default implementation of ExecuteStep() waits for posted writes.
bool DcvSearchStep::ExecuteStep()
{
	HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
	hwc.usDelay().wait();
	return true;
}


//----------------------------------------------------------
// Default implementation of AnalyzeSearch()
double DcvSearchStep::AnalyzeSearch(
	const std::string &pinName,
	int                zoneStart,
	int                zoneStop,
	UTL::UnsignedS1D  &pinZoneCounts,
	unsigned int       step_size,
	size_t             totalSamples)
{
	unsigned int numSteps = abs(zoneStart - zoneStop) + 1;
	if (debug_srch & 0x1000) {
		std::cout
			<< "DcvSearchStep::AnalyzeSearch():"
			<< "pinName=" << '"' << pinName << '"'
			<< ",zoneStart=" << zoneStart
			<< ",zoneStop=" << zoneStop
			<< std::endl;
	}
	if (numSteps < 2) {
		std::cout
			<< "Error in DcvSearchStep::AnalyzeSearch(): "
			<< "Number of steps (" << numSteps
			<< ") = 1+abs(zoneStart - zoneStop) = (" << zoneStart << " - " << zoneStop
			<< ") is less than minimum(2)"
			<< ", numOfstepsToAddForLinearSearch =" << numOfstepsToAddForLinearSearch;

		unsigned int numElements = pinZoneCounts.GetSize();
		// prints as                                "pinZoneCounts[12] = {0,0,0,1,2,13,23,30,30,30,30,30}"
		std::cout << "; Count= "  << pinZoneCounts[0];
		for (unsigned int x = 1; x < numElements; ++x)
		{
				std::cout << ',' << pinZoneCounts[x];
		}
		std::cout << "; ";

		std::cout << " StartGrpHotZone ={"   <<	savedStartGrpHotZone[0];
		for (unsigned int zone = 1; zone < numHotZones; ++zone)
		{
				std::cout << ',' << savedStartGrpHotZone[zone];
		}
		std::cout << "}; ";
		std::cout << " StopGrpHotZone = {" <<	savedStopGrpHotZone[0];
		for (unsigned int zone = 1; zone < numHotZones; ++zone)
		{
				std::cout << ',' << savedStopGrpHotZone[zone];
		}
		std::cout << "}" << std::endl;

		return INFINITY;
	}
	if (pinZoneCounts == UTL_VOID) {
		if (debug_srch & 0x1000) {
			std::cout << "pinZoneCounts[] parameter is UTL_VOID (search failed)" << std::endl;
		}
		return INFINITY;
	}

	unsigned int numElements = pinZoneCounts.GetSize();
	if (debug_srch & 0x2000) {
		// prints as                                "pinZoneCounts[12] = {0,0,0,1,2,13,23,30,30,30,30,30}"
		std::cout << "DcvSearchStep::AnalyzeSearch(): pinZoneCounts[" << numElements << "] = {" << pinZoneCounts[0];
		for (unsigned int x = 1; x < numElements; ++x)
		{
			std::cout << ',' << pinZoneCounts[x];
		}
		std::cout << "}" << std::endl;
	}

	//------------------------------------------------------
	// Cut off the leading "0,0,0,0," and trailing ",30,30"
	// (should do nothing since it was already done by the caller)
	int increment = (zoneStop > zoneStart) ? step_size : -step_size;

	unsigned int last_zero(0);
	for (; last_zero < (numElements-1); ++last_zero)
	{
		if (pinZoneCounts[last_zero+1] != 0)
			break;
	}

	unsigned int last_one = (numElements-1);
	for (; last_one > 0; --last_one)
	{
		if (pinZoneCounts[last_one-1] != totalSamples)
			break;
	}
	unsigned int active_elements = 1 + last_one - last_zero;

	if (debug_srch & 0x0100) {
		std::cout << "DcvSearchStep::AnalyzeSearch(): last_one: " << last_one 
				  << ", last_zero: " << last_zero << ", active_elements: " << active_elements << std::endl;
	}

	//------------------------------------------------------
	std::vector<double> inputs(active_elements);
	std::vector<double> outputs(active_elements);
	unsigned int zone_idx;
	unsigned int linear_idx(0);
	double halfScale = (totalSamples / 2.0) * increment;
	for (zone_idx = last_zero; zone_idx <= last_one; ++zone_idx, ++linear_idx) {
		inputs[linear_idx] = zoneStart + ((int)zone_idx * increment);
		outputs[linear_idx] = (pinZoneCounts[zone_idx] * increment) - halfScale;
	}

	double gain; /* not used */
	double offset;
	DCV::ComputeLinearRegression(outputs, inputs, gain, offset);
	if (debug_srch & 0x4000) {
		std::cout << "DcvSearchStep::AnalyzeSearch(): LinearRegression gain = " << gain << std::endl;
	}
	if (debug_srch & 0x8000) {
		std::cout << "DcvSearchStep::AnalyzeSearch(): LinearRegression offset = " << offset << std::endl;
		std::cout << "DcvSearchStep::AnalyzeSearch(): LinearRegression offset * LSB = " << offset * LSB << std::endl;
	}
	
	return offset * LSB;

}; // end AnalyzeSearch()


bool DcvSearchFindZoneBoundaries(
	DcvSearchStep    &search_step,
	int               startValue,
	int               stopValue,
	unsigned int      resolution,
	unsigned int      num_samples,
	IntS1D           &bottom_result,
	IntS1D           &top_result)
{
	bool status = true;

	//------------------------------------------------------
	// Find the dead pins, and collect them into searchPins.deadPinMask[zone]
	// For this purpose, treat all of the pins as a single zone.
	const utl_IPinML &searchPins     (search_step.searchPins);
	std::vector<Cosmos::BitMask> &deadPinMask (search_step.deadPinMask);
	const unsigned int numHotZones       (search_step.numHotZones);

	// ------------------------------------------------------
	// At the start value, all pins should have 0 (zero) count.
	search_step.SetupStep(searchPins, startValue);
	search_step.ExecuteStep();
	std::vector<UTL::UnsignedS1D > perPinStartCounts (numHotZones);

	const std::vector<utl_IPinML> &zoneList   (search_step.zoneList);
	int deadPinCount(0);
	for (unsigned int zone = 0; zone < numHotZones; ++zone)
	{
		const utl_IPinML &zonePins(zoneList[zone]);
		unsigned int pins_in_zone = zonePins.GetNumPins();

		search_step.GetSampleCounts(zonePins, perPinStartCounts[zone]);
		for (int idx = 0; idx < pins_in_zone; ++idx) {
			if (perPinStartCounts[zone][idx] > 0) {
				++deadPinCount;
				deadPinMask[zone] += idx; // Add this pin to the collection
			}
		}
	}

	// ------------------------------------------------------
	// At the stop value, all pins should have maximum (num_samples) count.
	search_step.SetupStep(searchPins, stopValue);
	search_step.ExecuteStep();
	std::vector<UTL::UnsignedS1D > perPinStopCounts (numHotZones);

	for (unsigned int zone = 0; zone < numHotZones; ++zone)
	{
		const utl_IPinML &zonePins(zoneList[zone]);
		unsigned int pins_in_zone = zonePins.GetNumPins();

		search_step.GetSampleCounts(zonePins, perPinStopCounts[zone]);
		for (int idx = 0; idx < pins_in_zone; ++idx) {
			if (perPinStopCounts[zone][idx] < num_samples) { 
				if ( !deadPinMask[zone][idx]) {
					deadPinMask[zone] += idx; // Add this pin to the collection
					++deadPinCount;
				}
			}
		}
	}

	// ------------------------------------------------------
	// Datalog the dead pins
	if (deadPinCount) {
		status = false;
		GenericDlog::DLogTestMessage(1,
			"Search failure in DcvSearchFindZoneBoundaries: no transition between (%g) and (%g) for %d pins:\n",
			startValue * search_step.LSB, stopValue * search_step.LSB, deadPinCount);

		std::string deadNames;
		for (unsigned int zone = 0; zone < numHotZones; ++zone)
		{
			const utl_IPinML &zonePins(zoneList[zone]);
			unsigned int pins_in_zone = zonePins.GetNumPins();

			for (int idx = 0; idx < pins_in_zone; ++idx)
			{
				if (deadPinMask[zone][idx]) {
					const utl_PinSRec &pinRec(zonePins.GetPinRec(SITE_1, idx));
					if (verbose)
					{
						//  Datalog the actual count values
						int slot = pinRec.GetBoardSlot();
						int chan = pinRec.GetBoardChannel();
						char comment[200];
				snprintf(comment, sizeof(comment), "Counter value at search start(%d = %g)",
					startValue, startValue * search_step.LSB);
						GenericDlog::DLog(0, slot, chan, perPinStartCounts[zone][idx],
							0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_INT, comment);
				snprintf(comment, sizeof(comment), "Counter value at search stop(%d = %g)",
					stopValue, stopValue * search_step.LSB);
						GenericDlog::DLog(0, slot, chan, perPinStopCounts[zone][idx],
							num_samples, num_samples, num_samples, DLOG_SCALE_NONE, DLOG_UNIT_INT, comment);
					}
					else /* !verbose */ {
						// Make a list of pin names which had no-transition
						if ( !deadNames.empty()) {
							deadNames += ",";
						}
						deadNames += pinRec.GetPinName();
					}
				}
			} // end for idx
		} // end for zone
		if ( !deadNames.empty()) {
			GenericDlog::DLogTestMessage(1, "  %s", deadNames.c_str());
		}

	} // end deadPinCount

	//------------------------------------------------------

	status &= DcvSearchFindTransition(
	/* DcvSearchStep  &search_step      */ search_step,
	/* IntS1D          startValue       */ IntS1D(/*size*/search_step.numHotZones, startValue),
	/* IntS1D          stopValue        */ IntS1D(/*size*/search_step.numHotZones, stopValue),
	/* unsigned int    resolution       */ resolution,
	/* unsigned int    num_samples      */ search_step.samplesPerExec,
	/* unsigned int    targetSamples    */ search_step.samplesPerExec,
	/* bool            findTopOfZone    */ true,
	/* IntS1D         &zone_result      */ top_result);

	status &= DcvSearchFindTransition(
	/* DcvSearchStep  &search_step      */ search_step,
	/* IntS1D          startValue       */ IntS1D(/*size*/search_step.numHotZones, startValue),
	/* IntS1D          stopValue        */ top_result,
	/* unsigned int    resolution       */ resolution,
	/* unsigned int    num_samples      */ search_step.samplesPerExec,
	/* unsigned int    targetSamples    */ 0,
	/* bool            findTopOfZone    */ false,
	/* IntS1D         &zone_result      */ bottom_result);

	return status;

} // end DcvSearchFindZoneBoundaries()

bool DcvSearchFindTransition(
	DcvSearchStep       &search_step,
	const UTL::IntS1D   &startParam,
	const UTL::IntS1D   &stopParam,
	unsigned int         resolution,
	unsigned int         totalSamples,
	unsigned int         targetSamples,
	bool                 findTopOfZone,
	UTL::IntS1D         &zone_result)
{
	// References to the pins and zones which are already defined in the DcvSearchStep
	const utl_IPinML           &searchPins    (search_step.searchPins);
	const unsigned int         &pinsPerHotZone(search_step.pinsPerHotZone);
	const std::vector<utl_IPinML >  &zoneList      (search_step.zoneList);

	// deadPinMask[zone] stores the idx, for zonePins[idx] which have no transition
	const std::vector<Cosmos::BitMask> &deadPinMask (search_step.deadPinMask);

	unsigned int  numHotZones(zoneList.size());
	int           startValue[numHotZones];
	int           stopValue[numHotZones];
	int           curStep[numHotZones];
	unsigned int  numStarts = startParam.GetSize();
	unsigned int  numStops = stopParam.GetSize();

	if (startParam == UTL_VOID) {
    if (verbose)
		  std::cout << "Error in DcvSearchFindTransition(): startValue is UTL_VOID" << std::endl;
		return false;
	}
	if (stopParam == UTL_VOID) {
    if (verbose)
			std::cout << "Error in DcvSearchFindTransition(): stopValue is UTL_VOID" << std::endl;
		return false;
	}

	// Per-HotZone data. One element per zone.
	int                 untestedStart[numHotZones];
	int                 untestedStop [numHotZones];
	bool                searchDone   [numHotZones];
	bool                zoneDead     [numHotZones];
	int                 increment    [numHotZones]; // adding "increment" moves closer to the stop end

	zone_result.Resize(numHotZones);
	for (unsigned int zone = 0; zone < numHotZones; ++zone)
	{
		zone_result[zone] = UTL_VOID_VALUE;
		startValue[zone] = startParam[std::min(zone,numStarts)] ;
		stopValue[zone] = stopParam[std::min(zone,numStops)];
	}
	if (numStarts == 1) {
		numStarts = numHotZones;
	}
	if (numStops == 1) {
		numStops = numHotZones;
	}
	if ((numStarts != numHotZones) || (numStops != numHotZones))
	{
		std::cout
			<< "Error in DcvSearchFindTransition(): number of starts("
			<< numStarts << "), and stops(" << numStops
			<< ") must match the number of zones (" << numHotZones
			<< "), or UTL::IntS1D(1, value) to expand automatically."
			<< std::endl;
		return false;
	}

	bool done(true);
	for (unsigned int zone = 0; zone < numHotZones; ++zone)
	{
		searchDone[zone] = false;
		if (stopValue[zone] == UTL_VOID_VALUE) {
			zoneDead[zone] = true;
			stopValue[zone] = startValue[zone]; // Used to SetupStep on the zone
		}
		else if (startValue[zone] == UTL_VOID_VALUE) {
			zoneDead[zone] = true;
			startValue[zone] = stopValue[zone];
		}

		if ((startValue[zone] == UTL_VOID_VALUE) && (stopValue[zone] == UTL_VOID_VALUE)) {
			// Not even enough information to call SetupStep() on this zone
			searchDone[zone] = true;
		}
		else {
			done = false; // At least one zone can be searched
		}

		unsigned zoneDeadPinCount = 0;
		const utl_IPinML &zonePins(zoneList[zone]);
		unsigned int pins_in_zone = zonePins.GetNumPins();
		for (unsigned int idx = 0; idx < pins_in_zone; ++idx) {
			if (deadPinMask[zone][idx]) {
				++zoneDeadPinCount;
			}
		}
		zoneDead[zone] = (zoneDeadPinCount == pins_in_zone);
	}

	// 0x010 = print the binary search conditions
	if (debug_srch && 0x010) {
		std::cout
			<< "DcvBinary search conditions:" << std::endl
			<< "  resolution (" << resolution << ")" << std::endl
			<< "  pins/zone  (" << pinsPerHotZone << ")" << std::endl
			<< "  numZones   (" << numHotZones << ")" << std::endl
			<< "  target     (" << (findTopOfZone ? ">=" : "<=") << targetSamples 
			<< " samples) out of " << totalSamples << std::endl;
		for (unsigned int zone = 0; zone < numHotZones; ++zone)
		{
			for (int startStop = 0; startStop < 2; ++startStop)
			{
				std::cout << "  zone[" << zone << "]";
				IntS val;
				if (startStop == 0) {
					val = startValue[zone];
					std::cout << " start = ";
				}
				else {
					val = stopValue[zone];
					std::cout << " stop  = ";
				}

				if (val == UTL_VOID_VALUE) {
					std::cout << "UTL_VOID_VALUE" << std::endl;
				}
				else {
					std::cout
						<< "0x" << std::hex << std::setfill('0') << std::setw(8) << val
						<< std::dec << std::setfill(' ')
						<< "(" << std::right << std::setw(7) << val << ")"
						<< " = " << val * search_step.LSB
						<< std::endl;
				}
			}
			std::cout << "  failed pins = " << deadPinMask[zone] << std::endl;
		}
	}

	// Are all hot zones dead?
	bool allZonesDead(true);
	for (unsigned int zone = 0; zone < numHotZones; ++zone) {
		if (zoneDead[zone] == false) {
			allZonesDead = false;
		} 
	}
	if (allZonesDead == true) {
		std::cout << "DcvBinarySearch: ERROR: Failed to find any transition on all zones." << std::endl; 
		return false;
	}

	for (unsigned int zone = 0; zone < numHotZones; ++zone)
	{
		untestedStart[zone] = startValue[zone];
		untestedStop[zone] = stopValue[zone];

		// Binary search starts in the middle
		curStep[zone] = (untestedStart[zone] + untestedStop[zone]) / 2;
		increment[zone] = ((stopValue[zone] > startValue[zone]) ? 1 : -1);
	}

	//------------------------------------------------------
	// This is the main loop for Binary searches
	//------------------------------------------------------

	while (!done)
	{
		// perPinCounts contains per-zone, per-pin counts for the current step
		std::vector<UTL::UnsignedS1D > perPinCounts (numHotZones);

		for (unsigned int zone = 0; zone < numHotZones; ++zone) {
			if (searchDone[zone]) {
				continue; // to next zone
			}
			const utl_IPinML &zonePins(zoneList[zone]);
			search_step.SetupStep(zonePins, curStep[zone]);
		}

		// RunStep()
		// - Loops on Execute(), GetSampleCount()
		//   Collects "samplesPerExec" on each loop
		//   Stops when the totalSamples has been collected.
		for (unsigned int sampleCount = 0;
			sampleCount < totalSamples;
			sampleCount += search_step.samplesPerExec)
		{
			// ExecuteStep() collects "search_step.samplesPerExec" samples,
			// which may be less than the total 
			search_step.ExecuteStep();

			// GetSampleCounts()
			for (unsigned int zone = 0; zone < numHotZones; ++zone)
			{
				if (searchDone[zone] || zoneDead[zone]) {
					continue; // to next zone
				}

				const utl_IPinML &zonePins(zoneList[zone]);
				unsigned int pins_in_zone = zonePins.GetNumPins();

				if (sampleCount == 0) {
					perPinCounts[zone].Resize(pins_in_zone);
					for (unsigned int idx=0; idx < pins_in_zone; ++idx) {
						perPinCounts[zone][idx] = 0;
					}
					// Collect directly into the perPinCounts element:
					search_step.GetSampleCounts(zonePins, perPinCounts[zone]);
				}
				else {
					// Collect into moreCounts
					// and accumulate the total into perPinCounts
					UTL::UnsignedS1D moreCounts(pins_in_zone, 0);
					search_step.GetSampleCounts(zonePins, moreCounts);
					for (unsigned int idx=0; idx < pins_in_zone; ++idx) {
						perPinCounts[zone][idx] += moreCounts[idx];
					}
				}
			}
		}

		// Compute the next binary step, for each zone, and store it curStep[zone]
		// Also determine if the search is done, both globally and per-zone.
		done = true;
		for (unsigned int zone = 0; zone < numHotZones; ++zone)
		{
			const utl_IPinML &zonePins(zoneList[zone]);
			unsigned int pins_in_zone = zonePins.GetNumPins();
			if (searchDone[zone]) {
				continue; // to next zone
			}

			//----------------------------------------------
			// The decision to move toward stop or toward start, for this zone,
			// depends on whether we are searching for the top of the zone (findTopOfZone = true)
			// or the bottom of the zone (findTopOfZone = false)
			//
			// Collect the facts needed to make the decision (also used for debug messages)
			bool above_target(true);
			bool below_target(true);
			bool at_or_above_target(true);
			bool at_or_below_target(true);
			bool all_same(true);
			bool have_sameCount(false);
			unsigned int sameCount(0);
			unsigned int zonePinIdx(0);
			utl_IPinMLIter pinIter;
			unsigned int voting_pins(0);
			for (pinIter = zonePins.Begin(); !pinIter.End(); ++pinIter, ++zonePinIdx)
			{
				if (searchDone[zone] || zoneDead[zone] || deadPinMask[zone][zonePinIdx]) {
					continue; // to next pin
				}
				++voting_pins;
				unsigned int pinCount = perPinCounts[zone][zonePinIdx];
				if (have_sameCount) {
					all_same &= (pinCount == sameCount);
				} else {
					sameCount = pinCount;
					have_sameCount = true;
				}
				above_target &= (pinCount > targetSamples);
				below_target &= (pinCount < targetSamples);
				at_or_above_target &= (pinCount >= targetSamples);
				at_or_below_target &= (pinCount <= targetSamples);
			}

			bool move_toward_stop(!findTopOfZone);
			if (findTopOfZone && !at_or_above_target) {
				move_toward_stop = true;
			}
			else if (!findTopOfZone && !at_or_below_target) {
				move_toward_stop = false;
			}

			if (debug_srch & 0x006)
			{
				// 0x002 = print the binary step up/down decision, or
				// 0x004 = print the current and next step
				std::cout
					<< "zone[" << std::right << std::setw(3) << zone << "]"
					<< " cur=" << std::setw(7) << curStep[zone] << "(" << curStep[zone] * search_step.LSB << ") ";
			}

			if (zoneDead[zone]) {
				if (debug_srch & 0x006) {
					std::cout << "Failed to find any transition on pins in zone: " << pins_in_zone << std::endl;
				}
				// Print the "all pins are dead" only once per zone
				searchDone[zone] = true;
				continue; // to next zone
			}

			if (debug_srch && 0x002)
			{
				// 0x002 = print the binary step up/down decision
				// Which pin is causing the decision ?
				int idx; // preserves "idx" for debug messages
				for (idx = 0, pinIter = zonePins.Begin(); !pinIter.End(); ++pinIter, ++idx)
				{
					if (deadPinMask[zone][idx]) {
						continue;
					}
					if (findTopOfZone && (perPinCounts[zone][idx] < targetSamples)) {
						break;
					}
					if (!findTopOfZone && (perPinCounts[zone][idx] > targetSamples)) {
						break;
					}
				}

				std::cout << "zone[" << std::right << std::setw(3) << zone << "] : ";

				if (all_same) {
					std::cout << "all " << voting_pins << " pins have " << sameCount << " samples";
				} else if (below_target) {
					std::cout << "all " << voting_pins << " pins have < " << targetSamples << " samples";
				} else if (above_target) {
					std::cout << "all " << voting_pins << " pins have > " << targetSamples << " samples";
				} else {
					UTL::StringS tempZonePin =searchPins.GetPinRec(SITE_1, idx).GetPinName();
					const char *pinName((const char *) tempZonePin);
					std::cout << " idx[" << idx << "] " << pinName << " has " << perPinCounts[zone][idx] << " samples";
				}
				if (above_target) {
					std::cout << " : above target(" << targetSamples << ")";
				}
				if (below_target) {
					std::cout << " : below target(" << targetSamples << ")";
				}
			}

			if ( (debug_srch & 0x006) == 0x002) { 
				// bit 0x004 is not set: no more details to be printed
				std::cout << std::endl;
			}

			//----------------------------------------------
			// Increment or decrement to the next search step

			if (move_toward_stop)
			{
				if (debug_srch & 0x004) { // print the current and next step
					std::cout << " : move " << ((increment[zone] > 0) ? "up" : "down");
				}
				unsigned int stopDelta = abs(untestedStop[zone] - curStep[zone]);
				if (stopDelta < resolution) {
					// The last step (at the stop end of the untested region) has just been tested.
					// If searching for the top of the zone, the zone_result is one step higher,
					// which will be 1 step over the searchStop if there is no transition.
					// If searching for the botton of the zone, this is it.
					searchDone[zone] = true;
					if (findTopOfZone) {
						curStep[zone] += increment[zone];
						if (debug_srch & 0x004) { // print the current and next step
							if (curStep[zone] > stopValue[zone]) {
								std::cout << " : search fail" << std::endl;
							} else {
								std::cout << " zone_result=cur" << std::showpos << increment[zone] << std::noshowpos << std::endl;
							}
						}
					}
					else { /* findBottomOfZone */
						if (debug_srch & 0x004) { // print the current and next step
							std::cout << " zone_result=cur" << std::endl;
						}
					}
					continue; // to next zone
				}
				untestedStart[zone] = curStep[zone] + increment[zone];
			}
			else /* move_toward_start (== !move_toward_stop) */
			{
				if (debug_srch & 0x004) { // print the current and next step
					std::cout << " : move " << ((increment[zone] < 0) ? "up" : "down");
				}
				unsigned int startDelta = abs(untestedStart[zone] - curStep[zone]);
				if (startDelta < resolution) {
					// The last step (at the start end of the untested region) has just been tested.
					// If searching for the bottom of the zone, the zone_result is one step lower.
					// which will be 1 step less than the searchStart if there is no transition.
					// If searching for the top of the zone, this is it.
					searchDone[zone] = true;
					if (!findTopOfZone) {
						/* findBottomOfZone */
						curStep[zone] -= increment[zone];
						if (debug_srch & 0x004) { // print the current and next step
							if (curStep[zone] < stopValue[zone]) {
								std::cout << " : search fail";
							} else {
								std::cout << " zone_result=cur" << std::showpos << -increment[zone] << std::noshowpos;
							}
						}
					}
					else { /* findTopOfZone */
						if (debug_srch & 0x004) { // print the current and next step
							std::cout << " zone_result=cur" << std::endl;
						}
					}
					continue; // to next zone
				}
				untestedStop[zone] = curStep[zone] - increment[zone];
			}
			if (debug_srch & 0x004) { // print the current and next step
				std::cout << std::endl;
			}

			curStep[zone] = (untestedStart[zone] + untestedStop[zone]) / 2;
			done = false;

		} // end for (zone)
	} // end search loop

	bool srch_success(true);
	for (unsigned int zone = 0; zone < numHotZones; ++zone)
	{
		bool range_error(false);
		if (zoneDead[zone]) {
			zone_result[zone] = UTL_VOID_VALUE;
			if (debug_srch && 0x001) {
				std::cout << "DcvBinary search ERROR: zone " << zone 
					<< " is dead." << std::endl;
			}
			zone_result[zone] = UTL_VOID_VALUE;
		// Check for the start and stop values both ways:  start <= stop and start >= stop.
		} else if ( startValue[zone] <= stopValue[zone] ) {
		  	// free variable (of time or DAC values) varies directly with the search values (fail counts or voltage levels)
			if ( ! ( (startValue[zone] <= curStep[zone]) && (curStep[zone] <= stopValue[zone]) ) ) {
				range_error = true;
			}
		} else if ( startValue[zone] >= stopValue[zone] ) {
			// free variable varies inversely
			if ( ! ( (startValue[zone] >= curStep[zone]) && (curStep[zone] >= stopValue[zone]) ) ) {
				range_error = true;
			}
		}	
		if ( ! range_error ) { 
			zone_result[zone] = curStep[zone];
		} else {
			zone_result[zone] = UTL_VOID_VALUE;
			if (debug_srch && 0x001) {
				std::cout << "DcvBinary search ERROR: zone " << zone 
					<< " is outside the search range:" 
					<< "; start: " << startValue[zone] << ", stop: " << stopValue[zone]
					<< ", current step: " << curStep[zone]
					<< std::endl;
			}
		}
		if (zone_result[zone] == UTL_VOID_VALUE) {
			// The value UTL_VOID_VALUE may cause several hours linear searching. reassign to a 
			// reasonable value.
			zone_result[zone] = startValue[zone];             // Linear search starts at the beginning
			srch_success = false;
		}
	}

	// 0x001 = print the binary (per zone) results
	if (debug_srch && 0x001) {
		std::cout << "Per-zone binary search results:" << std::endl;
		for (unsigned int zone = 0; zone < numHotZones; ++zone) {
			std::cout
				<< "  [" << std::right << std::setw(3) << zone << "] = "
				<< "0x" << std::hex << std::setfill('0') << std::setw(8) << zone_result[zone]
				<< std::dec << std::setfill(' ')
				<< "(" << std::right << std::setw(7) << zone_result[zone] << ") = ";
			if (zone_result[zone] == UTL_VOID_VALUE) {
				std::cout << "UTL_VOID_VALUE" << std::endl;
			} else {
				std::cout << zone_result[zone] * search_step.LSB << std::endl;
			}
		}
	}
	return srch_success;

}; // end DcvSearchFindTransition()


//----------------------------------------------------------
// DcvLinearSearch()
//   This is the function called by diags
//
// Parameters:
//   search_step:
//     - An instance of the hardware-specific search class, derived from DcvSearchStep,
//       which also provides the list of pins to be searched.
//       (see description of DcvSearchStep)
//   pinsPerHotZone
//     - Specifies how the searchPins will be divided into separate hotZones.
//       1 = One zone group per board
//       0 = One zone group for all pins on all boards
//       TODO: This is currently limited to exactly one zone (0), or one-per-board(1)
//   startValue[]
//   stopValue[]
//     - Two arrays of per-zone values, specifying the search region for each zone, in LSB's.
//       These arrays are normally the outputs from DcvSearchFindZoneBoundaries(),
//       or 2 separate calls to DcvSearchFindTransition()
//       but can be specified manually as one-element arrays (which are resized internally)
//     - The difference between the 2 arrays determines the step direction (positive or negative).
//   stepSize
//     - The increment for each linear step (unsigned).
//       This value is added or subtracted, dependent on the search direction.
//   totalSamples
//     - Total number of samples collected at each search step
//
// Outputs:
//    pin_results
//     - A per-pin array of search results.
//       Each pin's array element is computed by search_step.AnalyzeSearch().
//
// Generates and exeption for programming errors.
// Returns false on error

bool DcvLinearSearch(
	DcvSearchStep     &search_step,
	const UTL::IntS1D &startParam,
	const UTL::IntS1D &stopParam,
	unsigned int       step_size,
	unsigned int       totalSamples,
	UTL::FloatS1D     &pin_results)
{

	const utl_IPinML   &searchPins  (search_step.searchPins);
	// deadPinMask[zone] stores the idx, for zonePins[idx] which have no transition
	const std::vector<LTXC::Cosmos::BitMask> &deadPinMask (search_step.deadPinMask);

	unsigned int        numPins = searchPins.GetNumPins();

	const std::vector<utl_IPinML > &zoneList(search_step.zoneList);
	unsigned int        numHotZones(zoneList.size());

	int           startValue[numHotZones];
	int           stopValue[numHotZones];
	unsigned int  numStarts = startParam.GetSize();
	unsigned int  numStops = stopParam.GetSize();

	if (startParam == UTL_VOID) {
    if (verbose)
			std::cout << "Error in DcvLinearSearch(): startValue is UTL_VOID" << std::endl;
		return false;
	}
	if (stopParam == UTL_VOID) {
    if (verbose)
			std::cout << "Error in DcvLinearSearch(): stopValue is UTL_VOID" << std::endl;
		return false;
	}


	int  numToAddSubtract ( search_step.numOfstepsToAddForLinearSearch);
	for (unsigned int zone = 0; zone < numHotZones; ++zone)
	{
		if (stopParam[std::min(zone,numStops)] < startParam[std::min(zone,numStarts)])
		{
      		numToAddSubtract = -numToAddSubtract;
		}

		search_step.savedStartGrpHotZone[zone]= startValue[zone] = startParam[std::min(zone,numStarts)] - numToAddSubtract;
		search_step.savedStopGrpHotZone[zone]= stopValue[zone] = stopParam[std::min(zone,numStops)] + numToAddSubtract;
	}
	if (numStarts == 1) {
		numStarts = numHotZones;
	}
	if (numStops == 1) {
		numStops = numHotZones;
	}
	if ((numStarts != numHotZones) || (numStops != numHotZones))
	{
		std::cout
			<< "Error in DcvLinearSearch(): number of starts("
			<< numStarts << "), and stops(" << numStops
			<< ") must match the number of zones (" << numHotZones
			<< "), or UTL::IntS1D(1, value) to expand automatically."
			<< std::endl;
		return false;
	}

	pin_results.Resize(numPins, UTL::UTL_VOID);

	// per-HotZone data. One element per zone.
	bool                searchDone    [numHotZones];
	bool                searchFail    [numHotZones];
	int                 curStep       [numHotZones];
	int                 increment     [numHotZones];

	if (debug_srch & 0x0100) {
		std::cout << "DcvLinearSearch... " << std::endl;
	}
	bool done(true);
	for (unsigned int zone = 0; zone < numHotZones; ++zone)
	{
		searchDone[zone] = false;
		searchFail[zone] = false;
		if (stopValue[zone] >= startValue[zone]) {
			increment[zone] = static_cast<int>(step_size);
		}
		else {
			increment[zone] = -(static_cast<int>(step_size));
		}
		curStep[zone] = startValue[zone];             // Linear search starts at the beginning
		const utl_IPinML &zonePins(zoneList[zone]);
		unsigned int pins_in_zone = zonePins.GetNumPins();
		if (startValue[zone] == UTL_VOID_VALUE)
		{
			if (verbose)
				std::cout << "Error in DcvLinearSearch(): startValue[" << zone << "] is UTL_VOID" << std::endl;
			searchFail[zone] = true; // Can't call SetupStep()
			continue; // to next zone
		}
		if (stopValue[zone] == UTL_VOID_VALUE)
		{
			if (verbose)
				std::cout << "Error in DcvLinearSearch(): stopValue[" << zone << "] is UTL_VOID" << std::endl;
			searchFail[zone] = true;
			continue; // to next zone
		}

		unsigned int zoneDeadPinCount(0);
		for (unsigned int idx = 0; idx < pins_in_zone; ++idx) {
			if (deadPinMask[zone][idx]) {
				++zoneDeadPinCount;
			}
		}
		if (zoneDeadPinCount == pins_in_zone) {
			searchFail[zone] = true;
			std::cout
				<< "DcvLinearSearch(): "
				<< "zone[" << std::right << std::setw(3) << zone
				<< "] Failed to find any transition on all pins within this zone" << std::endl;
			continue; // to next zone
		}

		done = false; // At least one pin to be searched
	}

	if (debug_srch & 0x0100) {
		std::cout << "DcvLinearSearch: done:  " << done << std::endl;
	}

	if ((done) && (verbose)) {
		std::cout << "Error in DcvLinearSearch(): No pins to be tested" << std::endl;
	}

	// perPinZones[zone][pin][step] - accumulated values for AnalyzeSearch()
	std::map<int, std::map<int, std::vector<unsigned int > > > perPinZones;

	//------------------------------------------------------
	// This is the main loop for Linear searches
	//------------------------------------------------------

	while (!done)
	{
		// perPinCounts[zone][pin] - changes on each step
		std::vector<UTL::UnsignedS1D > perPinCounts(numHotZones);

		// SetupStep()
		// The first "while (!done)" calls SetupStep() for all zones,
		// including dead zones, to initialize the hardware.
		for (unsigned int zone = 0; zone < numHotZones; ++zone) {
			if (searchDone[zone]) {
				continue; // to next zone
			}
			const utl_IPinML &zonePins(zoneList[zone]);
			search_step.SetupStep(zonePins, curStep[zone]);
		}

		// RunStep()
		// - Loops on Execute(), GetSampleCounts()
		//   Collects "samplesPerExec" on each loop
		//   Stops when the totalSamples has been collected.
		bool clear_first(true);
		for (unsigned int sampleCount = 0;
			sampleCount < totalSamples;
			sampleCount += search_step.samplesPerExec)
		{
			// ExecuteStep() collects "search_step.samplesPerExec" samples,
			// which may be less than the total 
			search_step.ExecuteStep();

			// GetSampleCounts()
			for (unsigned int zone = 0; zone < numHotZones; ++zone)
			{
				if (searchFail[zone]) {
					// Stop calling SetupStep() on the next while (!done).
					searchDone[zone] = true;
				}
				if (searchDone[zone]) {
					// Stop reading counts after the zone is done
					continue; // to next zone
				}
				const utl_IPinML &zonePins(zoneList[zone]);
				unsigned int pins_in_zone = zonePins.GetNumPins();
				if (clear_first) {
					perPinCounts[zone].Resize(pins_in_zone);
					for (unsigned int idx=0; idx < pins_in_zone; ++idx) {
						perPinCounts[zone][idx] = 0;
					}
					// Collect directly into the perPinCounts element:
					search_step.GetSampleCounts(zonePins, perPinCounts[zone]);
				}
				else {
					// Collect into moreCounts[]
					// and accumulate the total into perPinCounts
					UTL::UnsignedS1D moreCounts(pins_in_zone, 0);
					search_step.GetSampleCounts(zonePins, moreCounts);
					for (unsigned int idx=0; idx < pins_in_zone; ++idx) {
						perPinCounts[zone][idx] += moreCounts[idx];
					}
				}
			}
			clear_first = false;
		}

		// Save the sample counts for this step

		for (unsigned int zone = 0; zone < numHotZones; ++zone)
		{
			if (debug_srch & 0x0100) {
				std::cout << "DcvLinearSearch: zone: " << zone;
			}
			if (searchDone[zone]) {
				// Stop accumulating counts after the zone is done
				continue; // to next zone
			}
			const utl_IPinML &zonePins(zoneList[zone]);
			unsigned int pins_in_zone = zonePins.GetNumPins();
                        unsigned int pinIdx(0); // Index into perPinZones[zone][pin] array
			for (unsigned int zonePin = 0; zonePin < pins_in_zone; ++zonePin, ++pinIdx) {
				// Accumulate the zone values for every pin in the zone
				unsigned int perPinCounter = perPinCounts[zone][zonePin];
				if (debug_srch & 0x0100) {
					std::cout << ", zone pin: " << zonePin << ", count: " << perPinCounter ;
				}
				perPinZones[zone][pinIdx].push_back(perPinCounter);
			}
			if (debug_srch & 0x0100) {
				std::cout << std::endl; 
			}
		}

		// This loop computes the next linear step, for each zone, which it stores in curStep[zone]
		// It also determines if the search is done, both globally and per-zone.
		//
		// Once a zone is done, the value in curStep[zone] remains constant (but is not used).

		done = true;
		// Linear searches can go either up or down, on a per-zone basis,
		// but the direction is constant
		for (unsigned int zone = 0; zone < numHotZones; ++zone)
		{
			if (searchDone[zone]) {
				continue; // to next zone
			}
			int nextStep = curStep[zone] + increment[zone];
			if (increment[zone] > 0) {
				searchDone[zone] = (nextStep > stopValue[zone]);
			} else {
				searchDone[zone] = (nextStep < stopValue[zone]);
			}
			done &= searchDone[zone];
			if (searchDone[zone]) {
				continue; // to next zone
			}
			curStep[zone] = nextStep;

		} // end compute the next step

	} // end search loop


	// DcvLinearSearch ends here...

	// ... Now set up to call default AnalyzeSearch() method.
	unsigned int rstIdx(0);
	utl_IPinMLIter pinIter(searchPins.Begin());
	for (unsigned int zone = 0; zone < numHotZones; ++zone)
	{
		const utl_IPinML &zonePins(zoneList[zone]);
		unsigned int pins_in_zone = zonePins.GetNumPins();
                unsigned int idx(0);
		for (unsigned int zonePin = 0; zonePin < pins_in_zone; ++zonePin, ++idx, ++rstIdx, ++pinIter)
		{
			if (debug_srch & 0x0100) {
				std::cout << "DcvLinearSearch: zonePin: " << zonePin << std::endl;
			}
			if (searchFail[zone] || deadPinMask[zone][idx]) {
				pin_results[rstIdx] = UTL_VOID_VALUE;
				continue; // to next zonePin
			}

			// - Analysis is done one pin at a time
      UTL::StringS tempZonePin =zonePins.GetPinRec(SITE_1, idx).GetPinName();
			const char *pinName((const char *) tempZonePin);
			const std::vector<unsigned int > &pinZone(perPinZones[zone][idx]); // raw data for one pin
			unsigned int numRawData = pinZone.size();
			if (debug_srch & 0x0100) {
				std::cout << "DcvLinearSearch: numRawData: " << numRawData << std::endl;
			}

			unsigned int last_zero(0);
			for (; last_zero < (numRawData-1); ++last_zero)
			{
				if (pinZone[last_zero+1] != 0)
					break;
			}

			unsigned int last_one = (numRawData-1);
			for (; last_one > 0; --last_one)
			{
				if (pinZone[last_one-1] != totalSamples)
					break;
			}
			unsigned int numSteps = 1 + last_one - last_zero;

			if (debug_srch & 0x0100) {
				std::cout << "DcvLinearSearch: before AnalyzeSearch(): last_one: " << last_one 
						  << ", last_zero: " << last_zero << ", numSteps: " << numSteps << std::endl;
			}

			// Create an UnsignedS1D for AnalyzeSearch()
			UnsignedS1D stepCounts(numSteps, 0);

			// Copy the pinZone data into the UnsignedS1D
			if (debug_srch & 0x0100) 
				std::cout << "	stepCounts[s1d]: "  ;
			for (unsigned int x=last_zero, s1d=0; s1d < numSteps; ++x, ++s1d) {
				stepCounts[s1d] = pinZone[x];
			if (debug_srch & 0x0100) 
				std::cout << " ," <<stepCounts[s1d] ;
			}
			if (debug_srch & 0x0100) 
				std::cout<<"/n  last_zero ="<<last_zero<<std::endl;

			int firstStep = (last_zero * increment[zone])  +  startValue[zone];
			int lastStep = firstStep + (increment[zone] * numSteps - 1);
			pin_results[rstIdx] = search_step.AnalyzeSearch(
                                                   pinName, firstStep, lastStep, stepCounts, increment[zone], totalSamples);
		}
	}

	return true;

}; // end DcvLinearSearch()

//----------------------------------------------------------

}; // end namespace DCV
