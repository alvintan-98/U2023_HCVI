#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DcvZoneSearch.cpp
//
// Purpose: Multi-zone Binary and Linear search functions for DCV.
//
// History:
//   20131008 - Lew Mullen
//
//////////////////////////////////////////////////////////////////////////////
//
//  DcvLinearSearch / DcvSearchZoneBoundaries
//
//  Parallel search functions for DCV.
//  Intended for both Timing and Levels searches.
//  Modeled on the DcvUtil::DcvSearch.
//
//  Designed for speed:
//    Operates on multiple boards in parallel.
//    Uses broadcast writes, DMA reads, and waits using the hardware "hwc.delay" timer.
//    Decisions are made in binary (integer number of LSB's). (also avoids round-off errors).
//
//  Caller can run a series of searches to get coarse/medium/fine granularity:
//    "Zig-zag" search:
//	    - Coarse Linear "up", medium Linear "down", fine Linear "up".
//    HotZone search:
//	    - DcvSearchZoneBoundares() to define the noise region (= HotZone).
//	    - DcvLinearSearch() to collect and analyze sample counts within the zone.
//    KeepAlive search for Stinger:
//	    - DcvSearchZoneBoundaries() to align the free-running DDSCLK to the pattern generator +-5nS.
//	    - (KeepAlive maintains the coarse alignment)
//	    - Coarse Binary to find the DDSCLK HotZone (expected to be ~250pS)
//	    - Fine Linear at ~1.2207pS resolution
//
//  Multiple Independent HotZones
//	Multiple HotZones support parallel search when the per-board HotZones do not overlap (Stinger).
//	Options are HotZone per-pin, per-PE, per-segment, per-board, or per-tester.
//	Typical HotZone usage is per-board, to match GX1 DDSCLK hardware, which is one-per-board.
//	Single hotZone per-tester provides traditional MPT combined HotZone search.
//
//  Can search from pass-to-fail or fail-to-pass (= upward/downward, left/right)
//    Searches for a count value, not a hard-coded pass or fail.
//
//  Overview:
//
//  * Initialize the hardware before calling search
//
//  * Derive a hardware-specific Derived GX1ComparatorStep class from DcvSearchStep,
//    tailored to the specific hardware (register writes and reads)
//	- Add member variables to record hardware-specific options
//
//	Hardware-specific methods:
//	  Constructor
//	  - controls how many sample to collect on each search step
//	  - records the LSB (for debug messsages)
//	  SetupSetup() method:
//      - controls which register is moved on each step, and writes to it
//	  ExecuteStep() - optional
//      - can run a pattern, e.g. for timing searches
//	  GetSampleCounts() method:
//	  - controls which register is observed, and reads it
//	  AnalyzeSearch() method: (for LinearSearch only)
//	  - Interpolates the counts for a single pin.
//
//  * Instantiate 2 hardware-specific SearchStep classes:
//    - start-of-hotzone
//    - end-of-hotzone
//  * Call BinarySearch to find start-of-hotzone
//  * Call BinarySearch to find end-of-hotzone
//  * Call LinearSearch to collect and analyze the counts within the HotZone
//
//////////////////////////////////////////////////////////////////////////////

#include <vector>
#include "PinSupport.h"
#include "dev/PinGroupFilter.h"                                 // for PinGroupFilter

#include <stdlib.h>                     // for abs()

namespace DCV {

// class DcvSearchStep
//   This is the base class for Timing and Level searches
// 
class DcvSearchStep
{
private:
	LTXC::DCVAPI::PinGroupFilter      _zoneFilter;
	LTXC::DCVAPI::SlotIPinMLMap       _slotMap;

public:
	const utl_IPinML      &searchPins;
	unsigned int           numHotZones;
	const unsigned int     pinsPerHotZone;
	const unsigned int     samplesPerExec;
	const double           LSB;
	std::vector<LTXC::Cosmos::BitMask> deadPinMask; // One element[] per zone
	std::vector<utl_IPinML>     zoneList;
	const int numOfstepsToAddForLinearSearch; // number of steps to add to the hotzone on either sides when doing linear search.
	std::vector<int >savedStartGrpHotZone; // the hotZone start that was passed to linear search. Used to display extra error log.
	std::vector<int > savedStopGrpHotZone; // the hotZone stop that was passed to linear search. Used to display extra error log.

public:
	// Constructor:
	// Parameters:
	//   iPins      : the pins to be searched
	//   pins_per_hotzone
	//     - pin grouping:
	//       0 = all pins in one hotzone
	//       non-zero = one zone per slot
	//   samples_per_exec
	//    - The number of fail counts collected per call to ExecuteStep(),
	//    - and returned by GetSampleCounts()
	//   LSB
	//    - The LSB of the start/stop (searched) values
	DcvSearchStep(
		const utl_IPinML   &iPins,
		unsigned int        pins_per_hotzone,
		unsigned int        samples_per_exec,
		double              LSB,
		int nOfstepsToAddForLinearSearch=0); // by default add 0 steps to each end of the search for the linear search.

	// SetupStep()
	//   Establishes the hardware conditions for one search step.
	//   typically by doing a broadcast write to a comparator level or strobe.
	// Design Notes:
	//   - This method must be provided by the derived class.
	//   - It is called once per step, on each HotZone.
	//   - Waiting for settling time should be done later, in ExecuteStep(),
	//     so that all zones settle in parallel.
	// Parameters:
	//   zoneVal
	//     The hardware value in LSB's (or generically, the step number).
	//     Ideally, this value can be broadcast directly to a register,
	//     and converted to an actual value by multiplying * LSB.1G
	virtual bool SetupStep(const utl_IPinML &zonePins, int zoneVal) = 0;

	// ExecuteStep()
	//    This method is executed once per step, typically to execute a pattern.
	//    It is primarily intended for searches which use fail counters,
	//    where it should be overloaded in the derived class, where it would
	//    execute a pattern, causing it to generate sample counts into the fail counters.
	//
	//    If the designed samplesPerExec is greater than the amount generated by the pattern,
	//    this method and GetSampleCounts(), below will be called more than once per step,
	//    
	//    The default implementation in the base class waits for hwc.wait(), 
	//    which should be sufficient for Levels searches.
	virtual bool ExecuteStep();

	// GetSampleCounts()
	//    This method must be provided by the derived class.
	//    It is executed once per HotZone, after each ExecuteStep.
	//
	//    If the designed samplesPerExec is greater than the amount generated by the pattern,
	//    this method will be called more than once per step.
	//
	// Inputs:
	//    zonePins    - defines the pins included in this HotZone
	// Outputs:
	//    counts[] - per-pins pass/fail counts
	// Notes:
	//    This is where the timing search would read the pass/fail counts from the hardware.
	virtual void GetSampleCounts(const utl_IPinML &zonePins, UTL::UnsignedS1D &counts) = 0;

	// AnalyzeSearch();
	//   This method is used by DcvLinearSearch(), to process the accumulated samples.
	//   It is called once-per-pin, with only the data for that pin.
	//
	//  Algorithm:
	//    Linear regression from 10% to 90%, interpolating within the LSB value.
	//
	//  Parameters:
	//    pinName      - for debug messages
	//    zoneStart    - The search step corresponding to the first array element
	//    zoneStop     - The search step corresponding to the last array element
	//    counts[]     - The sample counts
	//    step_size     - The StepSize used for doing the search. Used in the calculations.
	//    totalSamples - The maximum possible count value
	//
	virtual double AnalyzeSearch(
			const std::string &pinName,
			int zoneStart,
			int zoneStop,
			UTL::UnsignedS1D &perPinCounts,
			unsigned int       step_size,
			size_t totalSamples);

}; // end class DcvSearchStep


//----------------------------------------------------------
// DcvSearchFindZoneBoundaries()
//   Call this function to find both the top and bottom of the HotZone.
//
// Parameters:
//   search_step:
//     - An instance of the hardware-specific search class, derived from DcvSearchStep,
//       which also provides the list of pins to be searched.
//       It also divides the pinlist into per-board zones.
//       (see description of DcvSearchStep)
//   pinsPerHotZone
//     - Specifies how the searchPins will be divided into separate hotZones.
//       1 = One zone group per board
//       0 = One zone group for all pins on all boards
//       TODO: This is currently limited to exactly one zone (0), or one-per-board(1)
//   startValue, stopValue
//     - Specifies the search region, in LSB's.
//   resolution
//     - controls when to stop subdividing the search region.
//   totalSamples
//     - Total number of samples to collect at each search step
//
//  Outputs:
//   top_result
//   bottom_result
//     - Two, per-zone arrays of search results.
//       These are normally passed directly as the startValue and stopValue parameters to DcvLinearSearch()
//

bool DcvSearchFindZoneBoundaries(
	DcvSearchStep    &search_step,
	int               startValue,
	int               stopValue,
	unsigned int      resolution,
	unsigned int      num_samples,
	UTL::IntS1D      &bottom_result,
	UTL::IntS1D      &top_result);

bool DcvSearchFindTransition(
	DcvSearchStep       &search_step,
	const UTL::IntS1D   &startValue,
	const UTL::IntS1D   &stopValue,
	unsigned int         resolution,
	unsigned int         numSamples,
	unsigned int         targetSamples,
	bool                 findTopOfZone,
	UTL::IntS1D         &zone_results);

bool DcvLinearSearch(
	DcvSearchStep       &search_step,
	const UTL::IntS1D   &startValues,
	const UTL::IntS1D   &stopValues,
	unsigned int         step_size,
	unsigned int         num_samples,
	UTL::FloatS1D       &pin_results);

}; // end namespace DCV
