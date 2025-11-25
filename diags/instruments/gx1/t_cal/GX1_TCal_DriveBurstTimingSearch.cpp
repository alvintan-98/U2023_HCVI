/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_TCal_DriveBurstTimingSearch.cpp
//
// Purpose: Search function for use by GX1 Timing Calibration
//
// History:
//	20131112 Sam Kirk   Created
//	Based on:
//   	/vobs/diags/instruments/gx1/t_cal/GX1_TCalCompareBurstTimingSearch.cpp
//  as the timing search equivalent of that levels search.
//
//	The main differences in implementation is that:
//		- The driver (and IOE) markers are used instead of the strobe markers
//		- fail counters on the TCal finger board are used instead of the those in the GX1
//		  instrument channels
//		- For ExecuteStep(), the channels corresponding to the FBs whose counters are to be
//		  started need to be specified as an additional counter.  (The terminal count is fixed at 100.)
//
//	This API assumes that StgPat never stops and that DDSCLK's phase likewise never changes
//		due to a reset (or a deliberate clock phase).
//	See GX1_TCal_DriveAlignment_Patterns.xml for further details.
//
//////////////////////////////////////////////////////////////////////////

//#include "GX1_TCal_DriveBurstTimingSearch.h"			// class definition (must be first #include)
#include "GX1_TCal_DriveAlignment.h"			// class definition (must be first #include)
#include "genericDlog.h"								// for GenericDlog
#include "libdiags/DcvUtils/DcvZoneSearch.h"            // for DCV generic search
#include "libdiags/DcvUtils/DcvUtils.h"                 // for DmaRead() et al.
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"      // Register address definitions
#include "GX1_TCal_Support.h"							// GX TCal support library
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
#include "UDSDiagSupport.h"						// for DiagSupportLib::GetTaskParameter

												        // for Stinger diagnostic pattern loader API
														// for Core::Resource
#include <string>                                       // for std::string
#include <sstream>										// for std::stringstream

														// and for GX1_TcalFB::readCounter()

#include "libdiags/polyFitCal/polyFitCal.h"				// for ComputeLinearRegression()
#include <math.h>										// for INFINITY
#include "core/testerbus/manager/TesterBusIf.h"			// TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/manager/ThreadInfo.h"		// needed for hardware context
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"


#define ENABLE_PATTERNS 1		// 0 == don't enable any pattern activity except for the one used in phase adjustment.
								// Good for checking phase alignment in regular search since the first
								// pattern in regular search is the one used for phase alignment, i.e., DL_H00
								// TODO - remove this option:  pattern must be stopped or in KAP
								// in order to write the driver marker registers.

#define VERBOSE_IO 0			// 1 == DCV RegWrite will produce their verbose output.

#define USE_FB 1				// TODO Set to 1 when on hardware and/or in simulation when simulation is working

#define BREAK_POINT 0			// 0 == don't break right after a pattern burst during searching
#define SCOPE_BREAK_POINT 0		// 1 == break after the measurement pattern starts up during searching

#define VERBOSE_IO 0			// 1 == DCV RegWrite will produce their verbose output.

#define DRV_APP_DEBUG 	   0	// 1 == output useful debug messages to std::out.
#define DRV_APP_DEBUG_SRCH 0	//      entry into and exit from, phase adjust linear search
								//		and also regular binary and linear search as well
#define DRV_APP_PHASE_DEBUG 0

#define PHASE_VERIFY 0			// Allow for scope verification of phase adjustment.

// The DSSCLK runs at 12.5 MHz with a period of 80 ns
//#define DDSCLK_PERIOD	 ( 1.0 / 12.50e6 )
// The DSSCLK runs at 5 MHz with a period of 200 ns
#define DDSCLK_PERIOD	 ( 1.0 / 5.0e6 )
// Each has a value of some multiple of 1.25xxx  psecs
// For Spear: this is 4.8831105 pSec 80nS period
// For Spear: this is 12.207776 pSec 200nS period 

#define DDSCLK_LSB 		(double) (DDSCLK_PERIOD / N_DDSCLK_FINE_STEPS)


using namespace LTXC;
using namespace DCV;
using namespace DCV::GX1;	// for private support functions
using namespace DCVAPI;		// for PinGroupFilter

using namespace UTL;
using namespace Core;		// for WaitForTaggedDelay and CheckForTaggedTO in GX1_TCal_Support.h 
using namespace PHX_GX1;	// for GX1_TcalFB

using LTXC::Cosmos::MicroSecDelay;


namespace {

	int _idxDly=0; // save the delay value for the simulation.
	int _ddsOffset=0; 
	int _linearStepSize=1; // to speed up the cal routines increment this number. This only effects the linear searches (LSB=4.88pS).
	bool _enableStepLog=false; // to enable the log of the search steps.
	int _addToStartStopLinearSearch = 0; // will cause the linear-search to start earlier and later depending on the number given 
	bool _enableSpreadLog = false;
  bool _inVrfMode = false;
  double _transition_LimitExp=20.0e-9, _transition_LimitLow=12.50e-9, _transition_LimitHigh=27.50e-9;

	unsigned int DebugTestID;

	bool PHASE_ADJUST(false);
		// Internal global variable that tells the main search algorithm to simply do a coarse
		// linear search as a phase adjustment.

	enum DRV_MODE { NL=0, CK, VT, nDrvModes }; // Normal, Clock Mode, Terminated, Tristated
		// TODO - this needs to be moved to a .h file so that is properly shared, not pasted !

	unsigned int STATUS_PHASE_ADJUST_SRCH_RSLT[64];
		// This array stores the status of the phase adjustment search result.
		// == 0 ==> no error in AnalyzeSearch() defined in this file, i.e., the AnalyzeSearch() used by TCal_PhaseAdjust()
		// == 1 ==> AnalyzeSearch() found a falling edge but not a rising edge; the "fence-sitter" case
		//  > 1 ==> AnalyzeSearch() detected a problem in the linear search given to it,
		//			i.e., no  edge transition in the fail counts, either rising (0 to 100) or falling (100 to 0)
		//			This is often the case where there's a constant fail count of 100 or 0 when no
		//			wave form or a wrong voltage is present on the FB.

  
  // the following vars are used when in Vrf mode
  // keep track of the Depa data per channel and slot. This data will be used later on by the Compare task to print the OTA
  map<int, double>  driveEarliest; // int=slot#<<16 | chan#. ie: if slot=9 and chan=2 the value will be: 0x00090002
  map<int, double> driveLatest; // int=slot#<<16 | chan#. ie: if slot=9 and chan=2 the value will be: 0x00090002

} // End of private namespace

//----------------------------------------------------------
// DriveSearchStep
//   Use this when searching for a specific register bit(s) to be high (or low).
//   Typically used for comparator search
// Notes:
//   This is an intermediate base class derived from DCV::DcvSearchStep
//   Derived class must implement the DcvSearchStep pure-virtual method:
//     SetupStep(utl_IPinML &iPins, int zoneVal)
//   

class DriveSearchStep : public DCV::DcvSearchStep
{
private:

	const utl_IPinML      &theSliceRef;
	LTXC::Core::HWContext &HWC;
	std::string            thePattern;
	int                    sliceIndex;
	bool				   edgePolarity;
	int                    theDrvMode;
	int					   samplesPerExecRef;
public:
	//----------------------------------
	// Constructor parameters:
	//   theSlice           - pins to be searched
	//   pins_per_hotzone   - pin grouping:
	//                          0 = all pins in one hotzone
	//                          non-zero = one zone per slot == 1 for timing cal purposes
	//   lsb                - the LSB of the start/stop (searched) values
	//   samples_per_exec   - set this to the register value which will occur

	DriveSearchStep(
		const utl_IPinML               &theSlice,
		unsigned int                    pins_per_hotzone,
		unsigned int                    samples_per_exec, // TODO - NOTE_LEW aka "expected_value" in DcvRegisterBitSearch.h
		double                          LSB,
		      LTXC::Core::HWContext    &HWC_content,
		const std::string               thePatternPrefix,
		const int                       sliceIndexValue,
	    const bool                      edgePolarityValue,
		      int						driveModeValue
	)
	: DcvSearchStep(theSlice, pins_per_hotzone, samples_per_exec, LSB)
	, theSliceRef(theSlice)	
	, HWC(HWC_content)
	, thePattern(thePatternPrefix)
	, sliceIndex(sliceIndexValue)
	, edgePolarity(edgePolarityValue)
	, theDrvMode(driveModeValue)
	, samplesPerExecRef(samples_per_exec)
	{
#if DRV_APP_DEBUG
printPins( theSlice, "\tSRCH: DriveSearchStep: theSlice= ");
std::cout << "\tSRCH: DriveSearchStep: pins per hotzone=" << pins_per_hotzone << std::endl; 
std::cout << "\tSRCH: DriveSearchStep: samples per exec=" << samples_per_exec << std::endl; 
std::cout << "\tSRCH: DriveSearchStep: LSB=" << LSB << std::endl; 
std::cout << "\tSRCH: DriveSearchStep: HWC Context= N/A" << std::endl; 
std::cout << "\tSRCH: DriveSearchStep: the pattern prefix=" << thePatternPrefix << std::endl; 
std::cout << "\tSRCH: DriveSearchStep: slice index value=" << sliceIndexValue << std::endl; 
std::cout << "\tSRCH: DriveSearchStep: drive mode value=" << driveModeValue << std::endl; 
printPins( theSliceRef, "\tSRCH: DriveSearchStep: the Slice Reference= ");
std::cout << "\tSRCH: DriveSearchStep: HWC= N/A" << std::endl; 
std::cout << "\tSRCH: DriveSearchStep: the pattern=" << thePattern << std::endl; 
std::cout << "\tSRCH: DriveSearchStep: slice index=" << sliceIndexValue << std::endl; 
std::cout << "\tSRCH: DriveSearchStep: edge polarity=" << edgePolarityValue << std::endl; 
std::cout << "\tSRCH: DriveSearchStep: the drive mode=" << theDrvMode << std::endl; 
#endif
		};

	//----------------------------------
	virtual ~DriveSearchStep() {};

	//----------------------------------
	// SetupStep() is called once per board to program the comparator threshold.
	// Implements the mandatory pure-virtual method of the base class.
	bool SetupStep(const utl_IPinML &theSlice, int zoneMarker)
	// theSlice.... formerly: zonePins
	// zoneMarker.. formerly: zoneVal - a marker value (not a level) here for timing purposes
	{
		bool Error(false);
#if DRV_APP_DEBUG
std::cout << std::endl << std::endl << std::endl << "\tSRCH: ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
std::cout << "\tSRCH: SetUpStep: PHASE_ADJUST= " << PHASE_ADJUST << std::endl; 
printPins( theSlice, "\tSRCH: SetupStep: Pins in the Slice: ");
printPins( theSliceRef, "\tSRCH: SetupStep: Pins in the SliceRef: ");
std::cout << "\tSRCH: SetUpStep: DDSCLK val (zone marker): 0x" << std::hex << zoneMarker << std::dec << std::endl; 
#endif
		// Set the marker delay for the DDSCLK on the current slice for each board.

 zoneMarker += _ddsOffset;
 
 zoneMarker &= N_DDSCLK_FINE_STEPS;
 _idxDly= zoneMarker;
 
    for (utl_IPinMLIter pinIter (theSlice.Begin()); !pinIter.End(); ++pinIter){
      // Which board is this?
      //utl_IPinMLIter pinIter (theSlice.Begin());
      // Get slot number.
      int theSlot = (*pinIter).GetBoardSlot();
      
      Error |= set_ddsclk(theSlot, (unsigned int) zoneMarker, false, VERBOSE_IO);  // No DDS init
    }
		MicroSecDelay::wait(DELAY_VAL_ddsClk);
    
		return Error;

	}

	// ExecuteStep() - Burst the pattern on a given slice as given by the HWC field.
	// Implements the non-mandatory plain-virtual method of the base class.
	// theSlice - the current FB slice as given in the constructor
//	bool ExecuteStep(const utl_IPinML &theSlice)
	bool ExecuteStep(void)
	{
#if DRV_APP_DEBUG
std::cout << "\tSRCH: ExecuteStep..." << std::endl; 
#endif
		bool Error(false);
		// We do the waiting here as pre-amble to this routine, ExecuteStep(),
		// instead of as an epilog to the above routine, SetupStep(), since SetupStep() is
		// actually used on a per-segment basis (and we don't want to wait on every segment).
// TODO - Do I need this tagged wait as well as a possible delay (below) just before the pattern start?
		DCV::DcvSearchStep::ExecuteStep(); // waits for posted delays, i.e., hwc.wait
				// Note: Same as GX1 TCal's WaitForTaggedDelay(HWC);
			// NOTE_LEW - Shouldn't some part of the name suggest that a wait or delay is involved?

#if DRV_APP_DEBUG
printPins( theSliceRef, "\tSRCH: ExecuteStep: Pins in the Slice Reference: ");
#endif


//isSeqRunning

	// Get resources - This local hwc is slot-oriented, specific to FBs
	Core::HWContext &	hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	const Core::Resource rsrc(theSliceRef.GetFilteredTesterBusResource());
  Core::Register &reg(hwc.getRegister());
  for (SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr){
    int slot = slotItr.getSlotId(); 
    
    for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
      reg.setResource(sItr.getFirstResourceItem());
      int chan= sItr.getFirstResourceItem().getInstrRelativeId(); 
      
      unsigned int vgenStatus = reg.read(PHX_GX1::SEG1::STG::VGEN_CSR);
      if (LTXC::Core::TesterBusIf().isSimMode()) // Make it pass in sim to continue with the test.
        vgenStatus= PHX_GX1::SEG1::STG::VGEN_CSR_RUN_EN |  PHX_GX1::SEG1::STG::VGEN_CSR_BUSY;

      if (((vgenStatus & PHX_GX1::SEG1::STG::VGEN_CSR_RUN_EN)==0) || ((vgenStatus & PHX_GX1::SEG1::STG::VGEN_CSR_BUSY)==0) ){
        std::cout<< " ****** WARNING ExecuteStep::GX1_TCal_startCounters VGEN is not in RunMode. Slot= "<<slot<<" Chan= "<<chan
                 <<"; VGEN_CSR= 0x"<<std::hex<<vgenStatus<<std::dec<<std::endl;
      }      
    }
    // Determine which on which bus the register resides.
     Core::Instrument *instr(Core::TesterBus::InstrumentTable::
                            getInstrumentTable()
                            .getInstrument(slot));	// <==Slot; instr==>
    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(1));  // <===instr; 0,1,2,3 - we want <==1 for SEG1; regBus==>
    reg.setRegisterBus(regBus);
    
    unsigned int ddsStatus = reg.read(PHX_GX1::SEG1::STG::DDSCSR);
    if (LTXC::Core::TesterBusIf().isSimMode()) // Make it pass in sim to continue with the test.
      ddsStatus = PHX_GX1::SEG1::STG::DDSCSR_BSYM;

    if (((ddsStatus & PHX_GX1::SEG1::STG::DDSCSR_BSYM)==PHX_GX1::SEG1::STG::DDSCSR_BSYM) ){
      std::cout<< " ****** WARNING ExecuteStep::GX1_TCal_startCounters DDSCSR_BSYM  is Busy. Slot= "<<slot
               <<"; DDSCSR= 0x"<<std::hex<<ddsStatus<<std::dec<<std::endl;
    }
    
  }

		Error |= GX1_TCal_startCounters(theSliceRef, samplesPerExecRef);
			// Assume that startCounter blocks and that the waiting is done in startCounters.
		if (Error) {
std::cout << "\tSRCH: ExecuteStep: ERROR returned from startCounters()" << std::endl; 
		}
		return Error;
	}

	// GetSampleCounts() reads the per-pin fail counters "samplesPerExec" times,
	// for all of the pins in theSlice.
	// Implements the mandatory pure-virtual method of the base class.
	void GetSampleCounts(const utl_IPinML &theSlice, UTL::UnsignedS1D &passCounts)
	{
#if DRV_APP_DEBUG
std::cout << "\tSRCH: GetSampleCounts..." << std::endl; 
#endif
		// Get resources - This local hwc is slot-oriented, specific to FBs
		Core::HWContext &	hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		const Core::Resource rsrc(theSlice.GetFilteredTesterBusResource());
		Core::Register &reg(hwc.getRegister());

		for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
				reg.setResource(sItr.getFirstResourceItem());
				Core::HwStatus::ItemPtr burstErr(reg.getStatusItem("BURST_ERR"));
				if (burstErr->isSet()) {
						int stat = reg.read(SEG1::STG::STATUS);
						int statVgen = reg.read(SEG1::STG::VGEN_CSR);
						cout << " GetSampleCounts: BURST_ERR Status Poller is not clear STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
        }
		}   

	// theSlice.... formerly: zonePins
	// failCounts.. formerly: zoneCounts - per-pin fail counter values
	// The fail counters on the FB increment  their counters when the Shorted node voltage is higher than the DAC
	// This means they are compare HI comparators.  So they are pass counters for a rising edge.
		GX1_TCal_readCounters(theSlice, edgePolarity, passCounts, samplesPerExecRef, _idxDly);

	// TODO Error handling
#if DRV_APP_DEBUG
std::cout << "\tSRCH: GetSampleCounters: pass counts: " << std::dec << passCounts << std::endl; 
#endif
	}

	// This AnalyzeSearch method overrides the default method
	// But only for the purposes of phase adjustment in which just the first edge needs to be
	// found.
	// For PHASE_ADJUST
	// Scans the per-pin list of sample measurements for the first rising edge.
	// Error PHASE_ADJUST:
	// returns NAN if: 
	// - no rising edge is found, i.e., a zero sample value was found,
	//		but not ensuing max-valued sample was found.
	// - if the linear regression failed. (This should never occur.
	// for all other errors
	// Set STATUS_PHASE_ADJUST_SRCH_RSLT accordingly.
	// TODO - sliding window version of AnalyzeSearch() for regular calibration measurement searches.
	double AnalyzeSearch(
			const std::string &pinName,
			int zoneStart,
			int zoneStop,
			UTL::UnsignedS1D &pinZoneCounts,  // aka perPinCounts
			unsigned int       step_size,
			size_t totalSamples)
	{
		double result;
		if (PHASE_ADJUST) {
			// Do the analysis for phase adjustment.

			// First parse out the slot number from the pin Name, Slot19_DP_0
			unsigned int theSlot;

			std::size_t end_of_string = pinName.find("_"); 
			std::size_t length_of_string = end_of_string - 4;
			std::string theSlotName = pinName.substr (4,length_of_string);   
			theSlot = std::atoi(theSlotName.c_str());
			if (theSlot>63) return NAN;

#if DRV_APP_DEBUG
std::cout
<< "\tPHASE:phase adjustment:AnalyzeSearch(): "
<< " pinName=" << '"' << pinName << '"'
<< ",zoneStart=" << zoneStart
<< ",zoneStop=" << zoneStop
<< ",theSlot=" << theSlot
<< std::endl;
#endif
			unsigned int numSteps = abs(zoneStart - zoneStop) + 1;

			if (numSteps < 2) {
				std::cout
					<< "\tPHASE:phase adjustment:AnalyzeSearch() - ERROR - "
					<< "Number of steps (" << numSteps
					<< ") = 1+abs(zoneStart - zoneStop) = (" << zoneStart << " - " << zoneStop
					<< ") is less than minimum(2)"
					<< std::endl;
				STATUS_PHASE_ADJUST_SRCH_RSLT[theSlot] = 2;
				return NAN;
			}
			if (pinZoneCounts == UTL_VOID) {
#if DRV_APP_DEBUG
std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - pinZoneCounts[] parameter is UTL_VOID (search failed)" << std::endl;
#endif
				STATUS_PHASE_ADJUST_SRCH_RSLT[theSlot] = 2;
				return NAN;
			}
			unsigned int numElements = pinZoneCounts.GetSize();

			// prints as			"pinZoneCounts[12] = {0,0,0,1,2,13,23,30,30,30,30,30}"
			std::ostringstream dLogOMsg; 
			dLogOMsg << "\tSRCH:phase adjustment:AnalyzeSearch() - phase adjustment: pinZoneCounts[" << numElements << "] = {" << pinZoneCounts[0];
			for (unsigned int x = 1; x < numElements; ++x) {
				dLogOMsg << ',' << pinZoneCounts[x];
			}
			dLogOMsg << "}" << std::endl;
			GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str());

			//------------------------------------------------------
			// Instead of cut off the leading "0,0,0,0," and trailing ",30,30"
			// find the first transition, from left to right, from 0 to 30 (number of samples)

			// last_zero = last zero after first zero sample
			// last_one  = first sample thereafter == max value (30; or 100 for fail counters) 

			int increment = (zoneStop > zoneStart) ? step_size : -step_size;

			if (increment == - 1) {
			std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - ERROR - phase adjustment: backward search not supported." << std::endl;
				// Getting this error would mean that the code below will need to do a backwards search (for a falling  edge?).
				STATUS_PHASE_ADJUST_SRCH_RSLT[theSlot] = 2;
				return NAN;
			}

			// Are the fail counts all the same value?
			// Compare them all to the first fail count.
			bool all_same(true);
			unsigned int first_fail_count(pinZoneCounts[0]);
			for (unsigned int idx(1); idx < numElements; ++idx) {
				if ( first_fail_count != pinZoneCounts[idx] ) {
					all_same = false;
					break;
				}
			}
			if (all_same == true) {
				std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - ERROR - All fail counts have the same value: " 
					<< first_fail_count << std::endl;
				STATUS_PHASE_ADJUST_SRCH_RSLT[theSlot] = 2;
				return NAN;
			}

			// Is there a proper rising edge?  0 to TERM_COUNT?
			// Simply show that there's a 0 eventually followed by a TERM_COUNT;
			unsigned int first_0_idx(-1);
			for (unsigned int idx(0); idx < numElements; ++idx) {
				if ( pinZoneCounts[idx] == 0 ) {
					first_0_idx = idx;
					break;
				}
			}
			if (first_0_idx == -1) {
				std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - ERROR - No fail count of 0 detected." << std::endl;
				STATUS_PHASE_ADJUST_SRCH_RSLT[theSlot] = 2;
				return NAN;
			}
			// starting looking at the next element (if there is one)
			unsigned int next_100_idx(-1);
			for (unsigned int idx(++first_0_idx); idx < numElements; ++idx) {
				if ( pinZoneCounts[idx] == TERM_COUNT ) {
					next_100_idx = idx;
					break;
				}
			}
			bool rising_edge(true);
			if (next_100_idx == -1) {
				rising_edge = false;
				std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - WARNING - No rising edge transition from 0 to " << TERM_COUNT<<" detected." << std::endl;
			}

			// Is there a proper falling edge? TERM_COUNT to 0?  Important if there's no rising edge,
			// i.e., fence sitter case.
			// Simply show that there's a TERM_COUNT eventually followed by a 0;
			unsigned int first_100_idx(-1);
			for (unsigned int idx(0); idx < numElements; ++idx) {
				if ( pinZoneCounts[idx] == TERM_COUNT ) {
					first_100_idx = idx;
					break;
				}
			}
			if (first_100_idx == -1) {  // This should now be impossible since we know that there's at least one fail count of 100.
				std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - ERROR - No fail count of 100 detected." << std::endl;
				STATUS_PHASE_ADJUST_SRCH_RSLT[theSlot] = 2;
				return NAN;
			}
			// starting looking at the next element (if there is one)
			unsigned int next_0_idx(-1);
			for (unsigned int idx(++first_100_idx); idx < numElements; ++idx) {
				if ( pinZoneCounts[idx] == 0 ) {
					next_0_idx = idx;
					break;
				}
			}
			bool falling_edge(true);

			if (next_0_idx == -1) {
				falling_edge = false;
			}

			if ( (rising_edge == false) && (falling_edge == true) ) {
				// Alas, we have a fence-sitter.
				// We assume that this will be right at the mid-way point in DDSCLK's period.
				STATUS_PHASE_ADJUST_SRCH_RSLT[theSlot] = 1;
				std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - WARNING - Fence-sitter detected (falling edge with no rising edge)." << std::endl;
				return NAN;
			}

			// From hereon, business as usual.  These calculations are borrowed from the base class.
			// Note: the above code uses a hard-coded value of 100 for "totalSamples" as in the code below.

			// We are now really guaranteed that there's a first zero. (But we'll check again, at least for now TODO)
			unsigned int last_zero(0);
			bool found_last_zero(false);
			for (; last_zero < (numElements-1); ++last_zero) {
				// "< (numElements-1)" ==> last_zero can't be the very last element
				if (pinZoneCounts[last_zero] == 0) {
					// Is the next one zero as well?
					for (; last_zero < (numElements-1); ) {
						if (pinZoneCounts[last_zero+1] == 0) {
							// Got another one.
							last_zero++;
						} else {
							// That's it. Ain't no more zeros.
							found_last_zero = true;
							break;
						}
					}
				}
				if (found_last_zero) break;
			}
#if DRV_APP_DEBUG
std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - phase adjustment: last_zero: " << last_zero  << std::endl;
#endif
			if ( found_last_zero == false ) {
				// We didn't find a zero sample.  TODO This should never happen because of our pre-checking.
				std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - ERROR - phase adjustment: no zero sample found." << std::endl;
				STATUS_PHASE_ADJUST_SRCH_RSLT[theSlot] = 2;
				return NAN;
			}
			unsigned int last_one(last_zero+1);
			for ( ; last_one < numElements; ++last_one) {
				if (pinZoneCounts[last_one] == totalSamples)
					break;
			}
#if DRV_APP_DEBUG
std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - phase adjustment: last_one: " << last_one << std::endl; 
#endif
			if (last_one > numElements){
				// We didn't find a max value sample.
#if DRV_APP_DEBUG
std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - ERROR - phase adjustment: no max value sample found." << std::endl;
#endif
				STATUS_PHASE_ADJUST_SRCH_RSLT[theSlot] = 2;
				return NAN;
			}
			
			unsigned int active_elements = 1 + last_one - last_zero;
#if DRV_APP_DEBUG
std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - phase adjustment: active elements: " << active_elements << std::endl; 
#endif
			//------------------------------------------------------
			std::vector<double> inputs(active_elements);
			std::vector<double> outputs(active_elements);
			unsigned int zone_idx;
			unsigned int linear_idx(0);
			double halfScale = (totalSamples / 2.0) * increment;
			for (zone_idx = last_zero; zone_idx <= last_one; ++zone_idx, ++linear_idx) {
				inputs[linear_idx] = zoneStart + ( (int)zone_idx * increment);
				outputs[linear_idx] = (pinZoneCounts[zone_idx] * increment) - halfScale;
			}

			double gain; /* not used */
			double offset;
			DCV::ComputeLinearRegression(outputs, inputs, gain, offset);
#if DRV_APP_DEBUG
std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - phase adjustment: LinearRegression gain = " << gain << std::endl;
std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - phase adjustment: LinearRegression offset = " << offset << std::endl;
#endif
			result =  offset * LSB;
#if DRV_APP_DEBUG
std::cout << "\tSRCH:phase adjustment:AnalyzeSearch() - phase adjustment: LinearRegression offset * LSB = " << result << std::endl;
#endif
			STATUS_PHASE_ADJUST_SRCH_RSLT[theSlot] = 0;  // Normal result.
		} else {
      if((_enableSpreadLog)||(_inVrfMode)){
    // First parse out the slot number from the pin Name, Slot19_DP_0
    std::size_t end_of_string = pinName.find("_"); 
    std::size_t length_of_string = end_of_string - 4;
    std::string theSlotName = pinName.substr (4,length_of_string);   
    int slot = std::atoi(theSlotName.c_str());
    std::size_t lastFind_ = pinName.find_last_of("_") +1;
    std::size_t length_of_Whole_string = pinName.length() - lastFind_;
    std::string theChanName = pinName.substr (lastFind_ , length_of_Whole_string);   
    int chan = std::atoi(theChanName.c_str());
    //cout<<" length_of_Whole_string= "<<length_of_Whole_string<<" lastFind_= "<<lastFind_<< " theChanName= " <<theChanName<< " chan= "<<chan<<endl;

	unsigned int numElements = pinZoneCounts.GetSize();
  double highLimit(600.0e-12), lowLimit(5e-12);
  double valInSec=numElements * DDSCLK_LSB * step_size;
  //datalog the linear search spread:
  bool stat =((valInSec < highLimit) && (valInSec > lowLimit));
  if ((! stat)&&(_enableSpreadLog)){
		// prints as                                "pinZoneCounts[12] = {0,0,0,1,2,13,23,30,30,30,30,30}"
       std::cout << "DcvSearchStep::AnalyzeSearch(): pinName= " <<pinName<<", Linear spread= "<<valInSec <<", pinZoneCounts[" << numElements << "] = {" << pinZoneCounts[0];
		for (unsigned int x = 1; x < numElements; ++x)
		{
			std::cout << ',' << pinZoneCounts[x];
		}
		std::cout << "}" << std::endl;

			std::vector<double> inputs(numElements);
			std::vector<double> outputs(numElements);
			unsigned int zone_idx;
			unsigned int linear_idx(0);
			double halfScale = (totalSamples / 2.0) * step_size;
      cout<< " halfScale= "<<halfScale<<" TodatSamples= "<<totalSamples<<" step_size= "<<step_size<< " inputs ; outputs["<<numElements<<"]= ";
			for (zone_idx = 0; zone_idx < numElements; ++zone_idx, ++linear_idx) {
				inputs[linear_idx] = zoneStart + ( (int)zone_idx *step_size );
				outputs[linear_idx] = (pinZoneCounts[zone_idx] * step_size) - halfScale;
        cout<<	inputs[linear_idx]<<";"<<outputs[linear_idx]<<", ";
			}
      cout<<endl;
      //print the gain and offset:
      double gain; /* not used */
			double offset;
			DCV::ComputeLinearRegression(outputs, inputs, gain, offset);
      
      cout<< " offset= "<<offset<< ", Gain= "<<gain<<endl;

     }

     int slotAndChan = (slot <<16) + chan;

     unsigned int xMin(0);
     unsigned int xMax(numElements-1);
     if (numElements ==2){
       xMin=0;
       xMax=1;
     } 
     else{
       // find the first 2% transision and call it the Min.
       // search from left to right and stop when found higher than 0% fails.
       for ( ;(xMin < numElements); ++xMin){
         if (pinZoneCounts[xMin] > 0){
           break;
         }
       }    
       
       if ((xMin <= numElements) && ((xMin-1) >=0) )// if not found higher than 0% fail.
         --xMin; // go back one. Because we have reached the end +1 of the "for loop".
       
       // find the last 98% transision and call it the Max
       // Search from right to left stopping at the min until less than 100% found     
       for ( ; (xMax > xMin); --xMax){
         if (pinZoneCounts[xMax] < TERM_COUNT){
           break;
         }
       }
       
       if ((xMax+1)<=(numElements-1)) // if not found less than 98% fail
         ++xMax;// advance one. Because we have reached the end -1 of the "for loop".
     }
     
     driveEarliest[slotAndChan]= (zoneStart + ( xMin *step_size ))* DDSCLK_LSB;
     driveLatest[slotAndChan]= (zoneStart + ( xMax *step_size ))* DDSCLK_LSB;
    
     if (driveLatest[slotAndChan] < driveEarliest[slotAndChan]){
       // prints as                                "pinZoneCounts[12] = {0,0,0,1,2,13,23,30,30,30,30,30}"
       std::cout << "Warning in DcvSearchStep::AnalyzeSearch(), Latest is LESS than Earliest not found : pinName= " <<pinName
                 <<", driveEarliest[slotAndChan]= "<< driveEarliest[slotAndChan]<<", driveLatest[slotAndChan]= "<<driveLatest[slotAndChan]
                 <<", Linear spread= "<<valInSec
                 <<", pinZoneCounts[" << numElements << "] = {" << pinZoneCounts[0];
       for (unsigned int x = 1; x < numElements; ++x)
         {
           std::cout << ',' << pinZoneCounts[x];
         }
       std::cout << "}" << std::endl;
     }

     if(_enableSpreadLog)
       GenericDlog::DLog( TEST_ID_LINEAR+20, slot, chan, valInSec,
                          ((highLimit - lowLimit)/2)+ lowLimit, lowLimit, highLimit, 
                          DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                          "Linear Spread ");

     GenericDlog::DLog( TEST_ID_LINEAR+30, slot, chan, driveEarliest[slotAndChan],
                        _transition_LimitExp, _transition_LimitLow, _transition_LimitHigh, 
                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                        "Earliest start of transition ");
     GenericDlog::DLog( TEST_ID_LINEAR+40, slot, chan, driveLatest[slotAndChan],
                        _transition_LimitExp, _transition_LimitLow, _transition_LimitHigh, 
                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                        "Latest end of transition ");
      }

    // Do the default analysis as per usual for regular searches. 
			result = DCV::DcvSearchStep::AnalyzeSearch(
				pinName,
				zoneStart,
				zoneStop,
				pinZoneCounts,
				step_size,
				totalSamples);
		}

		return result;

	}; // end AnalyzeSearch()

}; // end class DriveSearchStep

// DriveZoneSearch() - Perform the zone search for Drive Alignment
bool DriveZoneSearch(
	DriveSearchStep &searchStep,
	unsigned int       searchBegin,      // must result in the "lo" (minimum count) state
	unsigned int       searchEnd,        // must result in the "hi" (maximum count) state
	UTL::FloatS1D     &searchResults)
{
	bool Status(true);
	IntS1D zoneBottoms;
	IntS1D zoneTops;

	if (PHASE_ADJUST) {
#define	N_STEPS 32  
		// Should be a power of 2, like the step size is.
#define STEP_SIZE (0x3FFF +1) / N_STEPS
		const vector<utl_IPinML > &zoneList(searchStep.zoneList);
		unsigned int        numHotZones(zoneList.size());

		IntS1D searchBeginPA(numHotZones,searchBegin);// initialize with the searchBegin 
		IntS1D searchEndPA(numHotZones,searchEnd);// initialize with the searchEnd 
		// phase adjustment search
		// Skip over DcvSearchFindZoneBoundaries 
		// and call DcvLinearSearch but with a different parameters as follows:
#if DRV_APP_DEBUG_SRCH
std::cout << "\tPHASE: DriveZoneSearch - linear phase adjustment search:" << std::endl; 
std::cout << "\tPHASE: starting DDSCLK value= 0x" << std::hex << searchBeginPA << ", stopping DDSCLK value= " << searchEndPA << std::endl;
std::cout << "\tPHASE: number of steps= "         << std::dec << N_STEPS       << ", size of DDSCLK LSBs per step= " << STEP_SIZE   << std::endl;
#endif

 if (_enableStepLog){
   for (int i=0; i<numHotZones; i++){
     utl_IPinMLIter pinIter ( searchStep.searchPins.Begin()); // just get the first slot
     int slot = (*pinIter).GetBoardSlot();
     std::ostringstream logMsg;
     logMsg << " SRCH:PHASE_ADJUST LinearStep HotZone= "<< i <<" Start Zone= "<< searchBeginPA[i]<<", Stop Zone= "<<searchEndPA[i];
     GenericDlog::DLogPassMessage(slot, 0, TEST_ID_ERROR+7, " Before Phase Adjust Linear Search ", logMsg.str().c_str());
   }
 }

		Status &= DcvLinearSearch (
			/* DcvSearchStep    &search_step      */ searchStep,
			/* IntS1D            startValue       */ searchBeginPA,
			/* IntS1D            stopValue        */ searchEndPA,
			/* unsigned int      step_size        */ STEP_SIZE,
			/* unsigned int      num_samples      */ searchStep.samplesPerExec, // See NOTEA 
			/* FloatS1D         &result           */ searchResults);


   if (_enableStepLog){
      int aSliceIdx=0; 
      for (utl_IPinMLIter pinIter ( searchStep.searchPins.Begin()); !pinIter.End(); ++pinIter, ++aSliceIdx) {
        // Get slot number and the chan number for data access.
        int slot = (*pinIter).GetBoardSlot();
        int chan = (*pinIter).GetBoardChannel();
        std::ostringstream logMsg;
        logMsg << " SRCH:Phase Adjust LinearStep " << searchResults[aSliceIdx]; 
        //GenericDlog::DLogPassMessage(slot, chan, TEST_ID_ERROR+22, " After Linear Search ", logMsg.str().c_str());
        GenericDlog::DLog( TEST_ID_ERROR+22, slot, chan, searchResults[aSliceIdx],
							80.0e-9, 0.0e-9, 200.0e-9, 
							DLOG_SCALE_NANO, DLOG_UNIT_SEC,
							logMsg.str().c_str());
      }
    }



#if DRV_APP_DEBUG_SRCH
std::cout << "\tPHASE: Status as accumulated from DcvLinearSearch: " << Status << std::endl;
std::cout << "\tPHASE: Final result from DcvLinearSearch: " << searchResults << std::endl;
#endif
	} else {
		// regular calibration search	
		int binary_range(searchEnd - searchBegin + 1);
#if DRV_APP_DEBUG_SRCH
std::cout << "\tSRCH DriveZoneSearch - regular binary search..." << std::endl; 
std::cout << "\tSRCH: starting DDSCLK value= 0x" << std::hex << searchBegin << ", stopping DDSCLK value= 0x" << searchEnd << std::endl;
std::cout << "\tSRCH: size of binary search range= " << std::dec << binary_range << ", resolution = 1 DDSCLK LSB" << std::endl;
std::cout << "\tSRCH: number of samples per exec= "  << searchStep.samplesPerExec  << std::endl;
#endif

     if (_enableStepLog){
        utl_IPinMLIter pinIter ( searchStep.searchPins.Begin()); // just get the first slot
        int slot = (*pinIter).GetBoardSlot();
        std::ostringstream logMsg;
        logMsg << " SRCH: Range Size= "<< binary_range <<", Start Range= "<< searchBegin<<", Stop Range= "<<searchEnd;
        GenericDlog::DLogPassMessage(slot, 0, TEST_ID_ERROR+10, " Before Binary Search ", logMsg.str().c_str());
      }

//Cosmos::CpuTickTime start_DcvSearchFindZoneBoundaries;

		Status &= DcvSearchFindZoneBoundaries(
		/* DcvSearchStep    &search_step      */ searchStep,
		/* unsigned int      startValue       */ searchBegin,  // NOTE_LEW: unsigned int, not int
		/* unsigned int      stopValue        */ searchEnd,    // NOTE_LEW: unsigned int, not int
		/* unsigned int      resolution       */ 0x0001,
		/* unsigned int      num_samples      */ searchStep.samplesPerExec, // See NOTEA
		/* IntS1D           &bottom_result    */ zoneBottoms,
		/* IntS1D           &top_result       */ zoneTops);

		//double deltaDcvSearchFindZoneBoundaries(Cosmos::CpuTickTime().time(start_DcvSearchFindZoneBoundaries));
    //	std::cout<<" DcvSearchFindZoneBoundaries  Time is: "<< Cosmos::SecondsValue(deltaDcvSearchFindZoneBoundaries)<<std::endl;


#if DRV_APP_DEBUG_SRCH
std::cout << "\tSRCH: Status as accumulated from DcvSearchFindZoneBoundaries: " << Status << std::endl;
#endif
		// Even though the zone boundary search may have gone wrong, we need to formally perform a
		// linear search that searchResults is defined.
	//	if (Status == false) return Status;

#if DRV_APP_DEBUG_SRCH
 std::cout << "\tSRCH: DriveZoneSearch - regular cal linear search..." << std::endl; 
 std::cout << "\tSRCH: starting DDSCLK value= 0x" << std::hex << zoneBottoms << ", stopping DDSCLK value= 0x" << zoneTops << std::endl;
		IntS1D linear_range(1); 
		linear_range[0] = (zoneTops[0] - zoneBottoms[0]) + 1;
    std::cout << "\tSRCH: size of linear search range= " << std::dec << linear_range[0]  << ", step size = 1 DDSCLK LSB" << std::endl;
    std::cout << "\tSRCH: number of samples per exec= "  << searchStep.samplesPerExec  << std::endl;

#endif
    //Cosmos::CpuTickTime start_DcvLinearSearch;

    unsigned int  numHotZones(searchStep.zoneList.size());
    for (int i=0; i<numHotZones; i++){
      zoneBottoms[i]-=_addToStartStopLinearSearch;
      zoneTops[i]+=_addToStartStopLinearSearch;
	
      if (( 20000 < zoneTops[i]) || ( 20000 <zoneBottoms[i])){ //TODO GET THE RIGHT NUMBER
        utl_IPinMLIter pinIter ( searchStep.searchPins.Begin()); // just get the first slot
        int slot = (*pinIter).GetBoardSlot();
        std::ostringstream logMsg;
        logMsg << "  HotZone= "<< i <<" Start Zone= "<< zoneBottoms[i]<<", Stop Zone= "<<zoneTops[i];
        GenericDlog::DLogFailMessage(slot, 0, TEST_ID_ERROR+11, " Top or Bottom Zone is too large to do linear search resetting both to 0 ", logMsg.str().c_str());
        zoneTops[i]=0;
        zoneBottoms[i]=0;
      }
        

      if (_enableStepLog){
        utl_IPinMLIter pinIter ( searchStep.searchPins.Begin()); // just get the first slot
        int slot = (*pinIter).GetBoardSlot();
        std::ostringstream logMsg;
        logMsg << " SRCH: LinearStep HotZone= "<< i <<" Start Zone= "<< zoneBottoms[i]<<", Stop Zone= "<<zoneTops[i];
        GenericDlog::DLogPassMessage(slot, 0, TEST_ID_ERROR+12, " Before Linear Search ", logMsg.str().c_str());
      }
    }


		Status &= DcvLinearSearch (
		/* DcvSearchStep    &search_step      */ searchStep,
		/* IntS1D            startValue       */ zoneBottoms,
		/* IntS1D            stopValue        */ zoneTops,
		/* unsigned int      step_size        */ _linearStepSize,  //TODO Change to 1 when 
		/* unsigned int      num_samples      */ searchStep.samplesPerExec, // See NOTEA 
		/* FloatS1D         &result           */ searchResults);

    //	double delta(Cosmos::CpuTickTime().time(start_DcvLinearSearch));
		//std::cout<<" DcvLinearSearch Time is: "<< Cosmos::SecondsValue(delta)<<std::endl;

    if (_enableStepLog){
      int aSliceIdx=0; 
      for (utl_IPinMLIter pinIter ( searchStep.searchPins.Begin()); !pinIter.End(); ++pinIter, ++aSliceIdx) {
        // Get slot number and the chan number for data access.
        int slot = (*pinIter).GetBoardSlot();
        int chan = (*pinIter).GetBoardChannel();
        std::ostringstream logMsg;
        logMsg << " SRCH: LinearStep " << searchResults[aSliceIdx]; 
        //GenericDlog::DLogPassMessage(slot, chan, TEST_ID_ERROR+22, " After Linear Search ", logMsg.str().c_str());
        GenericDlog::DLog( TEST_ID_ERROR+22, slot, chan, searchResults[aSliceIdx],
                           _transition_LimitExp, _transition_LimitLow, _transition_LimitHigh,
							DLOG_SCALE_NANO, DLOG_UNIT_SEC,
							logMsg.str().c_str());
      }
    }

#if DRV_APP_DEBUG_SRCH
std::cout << "\tSRCH: Status as accumulated from DcvLinearSearch: " << Status << std::endl;
std::cout << "\tSRCH: Final result from DcvLinearSearch: " << searchResults[0] << std::endl;
#endif
	}
// NOTE_LEW - Ref: NOTEA - Why is searchStep.samplesPerExec called out as a separate parameter given that
//		there's a reference to the entire searchStep ?

	return Status;

}; // end DriveZoneSearch()

// GX1_TCal_DriveSearch()
//   - Sets the default parameters for DriveZoneSearch(),
//   - Finds the hotzone of one given FB slice using binary search;
//     which finds the hotzone using binary search,
//     then gets the per-pin values using linear search.
//   - Replaces the prototype, HybridSearch(), in previous GX1 timing cal code.  TODO
//
// Parameters
//   - theSlice    : in  : pins to be searched
//   - HWC         : in  : the hardware context that contains the I/O resources for the slice
// TODO - Can this contain the resources for all the pins as well as the slice subset?
// Yes, because the pattern burst uses this to support the searching and is therefore a function
// of the DPL API.  But it isn't used directly in the searching
//   - thePattern  : in  : which pattern is used
//   - sliceIndex  : in  : which slice of 16 is theSlice (each slice is 12 wide per board) 
//   - edgePolarity: in  : rising edge (0) or falling edge (1)
//   - theDrvMode  : in  : the drive edge mode: NL (normal), CK (clock mode), VT (terminated, OFF (tri-state)
//   - srch_result : out : per-pin values


bool GX1_TCal_DriveAlignment::GX1_TCal_DriveSearch(
		const utl_IPinML &theSlice,
		      LTXC::Core::HWContext &HWC,
		const std::string thePattern,
		const int sliceIndex,
		const bool edgePolarity,
		const int theDrvMode,
		      FloatS1D &srch_result)
{

#define HALF_DDSCLK_PERIOD  (double) (DDSCLK_PERIOD / 2.0)
#define WINDOW_MARGIN (double) 2.5e-9
	//  +/- 2.5 nsecs
#define FULL_VECTOR_PERIOD   (double) 100.0e-9
#define HALF_VECTOR_PERIOD   (double) 50.0e-9
  
  if (m_isVrfMode){ // only in vref mode.
    //initialize the earliest and latest numbers.
    for (utl_IPinMLIter pinIter ( theSlice.Begin()); !pinIter.End(); ++pinIter) {
      // Get slot number and the chan number for data access.
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      int slotAndChan = (slot <<16) + chan;
      driveEarliest[slotAndChan]=0.0;
      driveLatest[slotAndChan]=0.0;
    }
  }


#if DRV_APP_DEBUG
std::cout << "\tSRCH: GX1_TCal_DriveSearch:"

<< ", DDSCLK_PERIOD: "  << DDSCLK_PERIOD
<< ", HALF_VECTOR_PERIOD: "   << HALF_VECTOR_PERIOD
<< ", FULL_VECTOR_PERIOD: "   << FULL_VECTOR_PERIOD
<< ", N_DDSCLK_FINE_STEPS: "   << N_DDSCLK_FINE_STEPS
<< ", DDSCLK_LSB: "   << DDSCLK_LSB << std::endl;

std::cout << "\tSRCH: GX1_TCal_DriveSearch:"
<< ", HALF_DDSCLK_PERIOD: "   << HALF_DDSCLK_PERIOD
<< ", WINDOW_MARGIN: "   << WINDOW_MARGIN << std::endl;

#endif // DRV_APP_DEBUG


	// For any given edge type, this is 1 of 16 different patterns.
	// For the real generic search, use theSliceIdx instead of the parameter, sliceIndex
	std::ostringstream aPattern;
	aPattern << thePattern << std::setfill('0') << std::setw(2) << sliceIndex;
	// E.g. sliceIndex == 1 --> aPattern == "01";
	// Burst the pattern
	// After the first burst, this is a resume from KAP. The CPU flag is cleared GetSampleCounters where we collect the
	// fail counts.
	// TODO Do we need a wait here?
#if DRV_APP_DEBUG
std::cout << "\tSRCH: ExecuteStep: bursting from KAP pattern=" << aPattern.str() << std::endl; 
#endif
	GX1DiagPatternLoader::instance()->start(aPattern.str(), HWC, 0.0, true/*isSendTrigger*/, true/*disableUnregisterEvent*/);
#if BREAK_POINT
#endif
	// The time-out is zero because the StgPat pattern processor never stops for drive cal purposes.
	// Need to convert from ostringstream to std::string
#if DRV_APP_DEBUG
	std::cout << "\tSRCH: ExecuteStep: Waiting for pattern warm-up..." << std::endl;
#endif
	MicroSecDelay::wait(DELAY_VAL_startPat*4);
#if SCOPE_BREAK_POINT
	// GenericDlog::DLogTestMessage( DebugTestID++, "Main pattern is running (almost always from KAP...");
//	GenericDlog::DLogFailMessage(theSlot, 0, TEST_ID_ERROR, "ERROR", dLogOMsg.str().c_str()); 
	GenericDlog::DLogPassMessage(      -1, 0, DebugTestID,        "", "Main pattern is running (almost always from KAP...");
#endif

	// Instantiate the SearchStep object
	DriveSearchStep search_step(
		/* iPins               */ theSlice,
		/* pins_per_hotzone    */ (unsigned int) 1,     // One hotzone per board
		/* samples_per_exec    */ (unsigned int) TERM_COUNT,   // NOTE_LEW aka "numSamples"
		/* LSB                 */ DDSCLK_LSB,
		/* object extension parameters: */
		HWC,
		thePattern,
		sliceIndex,
		edgePolarity,
		theDrvMode
	);
#define SRCH_WINDOW_TARGET (unsigned int) (0x3fff >> 2)
	// 20 nsecs into an 80 nsec DSCLK period for GX1, i.e., 1/4 the entire range.
#define SRCH_WINDOW_SIZE (unsigned int) (0x3fff >> 2)
	// == 20 nsecs == 1/4 of an 80 nsec DDSCLK period for the GX1
#define SRCH_WINDOW_MARGIN (unsigned int) ( (SRCH_WINDOW_SIZE >> 1) + (SRCH_WINDOW_SIZE >> 2) )
	// == 15 nsecs == 3/4 of the window
#define SRCH_START		 (unsigned int) (SRCH_WINDOW_TARGET - SRCH_WINDOW_MARGIN)
	// Start of search time for a rising edge
#define SRCH_STOP		 (unsigned int) (SRCH_WINDOW_TARGET + SRCH_WINDOW_MARGIN)
// Note: There is *no* RTD factors here.

	// For phase adjust we are full range.
	unsigned int searchBegin(0x0);
	unsigned int searchEnd(0x3FFF);
	searchEnd += 0x400;		// Add 2 extra step.  The DDSCLK will wrap around.

	// However, for regular search we are 20nsec +/- 15 nsecs (> 4x the margin used in phase adjustment)
	if (PHASE_ADJUST == false) {
#if DRV_APP_DEBUG
std::cout << "\tSRCH: GX1_TCal_DriveSearch: regular search:"
<< std::hex
<< ", DDSCLK SRCH_WINDOW_TARGET (GX1 20ns equiv): 0x"  << SRCH_WINDOW_TARGET
<< ", DDSCLK SRCH_WINDOW_SIZE (GX1 20ns equiv): 0x"  << SRCH_WINDOW_SIZE
<< ", DDSCLK SRCH_WINDOW_MARGIN (GX1 15ns equiv): 0x"  << SRCH_WINDOW_MARGIN
<< std::dec << std::endl;
#endif
		searchBegin = (unsigned int) (SRCH_START);
		searchEnd   = (unsigned int) (SRCH_STOP);
	}

#if DRV_APP_DEBUG

std::cout 
<< "\tSRCH: GX1_TCal_DriveSearch: searchBegin= 0x" << std::hex << searchBegin  
							<< ", searchEnd= 0x"   << searchEnd << std::dec << std::endl; 
std::cout << "\tSRCH: SRCH_START: "  << SRCH_START  << ", SRCH_STOP: "   << SRCH_STOP  << std::endl;

#endif // DRV_APP_DEBUG

	bool ok = DriveZoneSearch(
		/* search_step             */ search_step,

		/* searchBegin             */ searchBegin, 
		/* searchBegin                static_cast<int>(-0.6 / CMP_TH_REF_VAL_LSB), */

		/* searchBegin             */ searchEnd,
		/* searchEnd                  static_cast<int>( 3.0 / CMP_TH_REF_VAL_LSB), */

		/* searchResult            */ srch_result);


	// Tell the pattern processor to stop this particular by clearing the CPU flag.
	// (This causes the pattern to return to KAP.)
	// Patterns must NOT be running, i.e., must be in KAP or stopped.
#if DRV_APP_DEBUG
std::cout << "\tSRCH: GetSampleCounts: clearing CPU flag for subsequent JMP TO KAP..." << std::endl; 
#endif
	GX1DiagPatternLoader::instance()->clearFlag(0x10, HWC);		// 0x10 = FLAGCPU
#if DRV_APP_DEBUG
std::cout << "\tSRCH: Waiting after clearing CPU flag to cause JMP KAP..." << std::endl;
#endif
#if BREAK_POINT
GenericDlog::DLogTestMessage(0, "KAP pattern is running...");
#endif
	MicroSecDelay::wait(DELAY_VAL_clearFlg);

  if (m_isVrfMode){ // only in vref mode.
    // fill in the earliest and latest numbers.
    for (utl_IPinMLIter pinIter ( search_step.searchPins.Begin()); !pinIter.End(); ++pinIter) {
      // Get slot number and the chan number for data access.
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      int slotAndChan = (slot <<16) + chan;
      DepaDataMapPerModePerPin[slotAndChan].driveEarliest=driveEarliest[slotAndChan];
      DepaDataMapPerModePerPin[slotAndChan].driveLatest=driveLatest[slotAndChan];
    }
  }

	return ok;

}; // end GX1_TCal_DriveSearch()


// GX1_TCal_PhaseAdjust
bool GX1_TCal_DriveAlignment::GX1_TCal_PhaseAdjust(
		const utl_IPinML &iPins,
		      LTXC::Core::HWContext &HWC,
    FloatS2D theFBC_CalVal,  int fbcCalValType )
{
// TODO - theFBC_CalVal should be a 1D array, one element per board !
	bool Error(false);
	DebugTestID = TEST_ID_BURST_DEBUG;
	PHASE_ADJUST = true;  // set global, private namespace variable.

	// Do the dynamic part of levels setup for phase adjustment.
    PinML  allPhaseAdjPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	FloatS1D	offsetResults;
		// raw skew search results from the generic search app expressed as DDSCLK offsets
		// This is the *first* rising edge

#if DRV_APP_DEBUG
std::cout << "\tPHASE:  Calling Drive Cal generic search app:" << std::endl;
#endif
	// Filter the iPins so that they refer to only the first channel on each slot.
	// Perform an iPin slot filter and get the first channel there in.

#define GX1_N_CHANS_PER_BRD     (int) 192		// chans per board
		// TODO put this into the support file

	PinGroupFilter filtGrpBySlot(iPins, GX1_N_CHANS_PER_BRD); // 3rd parameter not needed
	utl_IPinML     firstChans(filtGrpBySlot.PinMLGroup());
		// firstChans will look like a funny FB slice to the search app routines.
		// 0, 192, 384 ...
	// The hardware context needs to be setup for not only chan 0 but also chan 1 thru 15.
	// We will use all the pins and drive all the pins on the pattern as per usual.
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
		// Get the resources for the PinML.
	Core::HWContext::ResourcePusher myPush(HWC, rsrc);
		// And set them into the HWC. Note:  This is not a stack.

	// Second, filter the iPins by board so that each slot consists of:
	// 0..191, 192..383, 384..575 etc.

	// Filter the given pins by slot by creating a slot filter based on the iPins.
	PinGroupFilter filtGrpBySlotA(iPins, 1);  // <==1; filtGrpBy Slot==>
		//	A filter (map) of the pins by slot == slotFilter
	SlotIPinMLMap  slotPinGrpBySlotA(filtGrpBySlotA.SlotPinMLGroupMap()); 
		// <==FiltGrpBySlot; slotPinGrpBySlot==>
		// Map the attributes for all those pins  == attrOfPinsBySlot

  int iNode =0;
    int slotIdx(0);

	// Set the common, global (soft) frequency.
	//	This is a soft initialization.  The actual write to hdw occurs subsequently when phase
	//	chages are requested.

// std::cout << "Initialize DDSCLK to 25 MHz with a nominal phase of zero for the Stinger." << std::endl;
//	select_ddsclk_freq( 49900000UL, VERBOSE_IO);		// Useful debugging statement to force phase change in the DDSCLK
//	select_ddsclk_freq( 25000000UL, VERBOSE_IO);
//  select_ddsclk_freq( 12500000UL, VERBOSE_IO);
  select_ddsclk_freq( 5000000UL, VERBOSE_IO);

#if BREAK_POINT
		GenericDlog::DLogTestMessage(0, "just before initial pattern start in phase adjustment");
#endif

#if DRV_APP_DEBUG
std::cout << "\tPHASE: Calling GX1_TCal_DriveSearch() in Phase Adjustment Mode:" << std::endl;
printPins( firstChans, "\tPHASE: firstChans: ");
std::cout << "\tPHASE: the pattern: DL_H00 "
<< ", the slice index: 0 " 
<< ", the edge polarity: false (rising)" 
<< ", the drive mode: 0 (normal)" << std::endl; 
#endif

	bool ok = GX1_TCal_DriveSearch(
							 firstChans,
							 HWC, 
		/* thePattern */     "DL_H", 
		/* sliceIndex */     0, 
		/* edgePolarity */   false,
		/* theDriveMode */   0,
		                     offsetResults);
	if (ok == false) {
#if DRV_APP_DEBUG
std::cout << "\tPHASE: ERROR returned from GX1_TCal_DriveSearch()" << std::endl; 
#endif
		PHASE_ADJUST = false;
		return true;
	}
#if DRV_APP_DEBUG
std::cout << "\tPHASE: the raw phase offset results:" << offsetResults << std::endl; 
#endif

#if DRV_APP_DEBUG
std::cout << "\tPHASE: the phase offset results scaled up by step size of 512:" << offsetResults << std::endl; 
#endif

	if (offsetResults > DDSCLK_PERIOD){ // wrapped around
	  offsetResults -= DDSCLK_PERIOD;
	  std::cout << "\tPHASE: Clock has wrapped around Subtracting 200nS from offset: " << offsetResults << std::endl; 
	}

	// Apply the offsetResults per the design spec to the Drive markers.
	// See below at the bottom of the slot loop.

	// Convert the DDSCLK offset results to TG_DRV values, rounded to 2.5 nsecs.
	// See below near the bottom of the slot loop.

// The StgPat runs at 400 MHz on a master clock of 50 MHz and has a period of 2.5 ns
#define STG_PAT_PERIOD	(double) ( 1.0 / 400.0e6 )
// There are 256 fine steps == 2 to the 8th power
#define N_DRV_FINE_STEPS 	(int) (1 << 8)
// Each has a value of 9.7656250 psecs
#define DRV_LSB 		(double) (STG_PAT_PERIOD / N_DRV_FINE_STEPS)

	 slotIdx=0;
	// For each slot do:
#if DRV_APP_PHASE_DEBUG
std::cout << std::endl << std::endl << "\tPHASE ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
std::cout << "\tPHASE: Iterating on SLOTS..." << std::endl;
#endif
	for (SlotIPinMLMap::iterator slotItr = slotPinGrpBySlotA.begin(); slotItr!= slotPinGrpBySlotA.end(); ++slotItr, ++slotIdx ) {
		// Get the slot number a number of channels per that slot.
		int theSlot = (*slotItr).first;						// Get the slot number of the iPin.
		utl_IPinML ThisSlotPinMl =((*slotItr).second);		// List of all the pins in that slot.
		int nChansPerSlot = ThisSlotPinMl.GetNumPins(); 	// Get the number of pins in the slot.
#if DRV_APP_PHASE_DEBUG
std::cout << "\tPHASE: the slot number= " << theSlot << std::endl;
std::cout << "\tPHASE: status of the search result= " << STATUS_PHASE_ADJUST_SRCH_RSLT[theSlot] << std::endl;
#endif
		std::ostringstream dLogOMsg; 
		double theOffsetResult = offsetResults[slotIdx];
		switch(STATUS_PHASE_ADJUST_SRCH_RSLT[theSlot]) {
			case (2):	// phase adjustment failed
				PHASE_ADJUST = false;
				return true;	// indicate an error
			break;

			case (1):	// fence sitter - Advance to half a period.
				dLogOMsg << "\tPHASE: fence sitter!... set to 100 ns" << std::endl;
				theOffsetResult = HALF_DDSCLK_PERIOD;  // 100 nsecs for GX1
				GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str());
			// Now continue on as for a normal phase adjustment.

			case (0):	// Normal !
				{
				double delta = theOffsetResult - HALF_VECTOR_PERIOD ;
					// postive if the right; negative if to the left
				dLogOMsg << "\tPHASE: delta in nsecs: " << delta << " from desired location (80 ns): " << HALF_VECTOR_PERIOD << std::endl;
				if  (delta >=  0.0 ) {
					theOffsetResult = HALF_VECTOR_PERIOD  - delta; 	
				dLogOMsg << "\tPHASE: Far to the RIGHT!... set to 20ns - delta: " << theOffsetResult << std::endl;
					if (theOffsetResult < 0) {
					theOffsetResult += DDSCLK_PERIOD;
				dLogOMsg << "\tPHASE: that is < 0, add additional 200ns: " << theOffsetResult << std::endl;
					}
				} else { //   (delta < 0 )
					theOffsetResult =  HALF_VECTOR_PERIOD - delta;	
				dLogOMsg << "\tPHASE: Far to the LEFT!... set to 20ns - delta (adds a positive): " << theOffsetResult << std::endl;
				}
				GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str());
				}
			break;

			default:	// program error.
				dLogOMsg << "\tPHASE: PGM ERROR:  unknown phase adjustment search result: " << STATUS_PHASE_ADJUST_SRCH_RSLT << std::endl;
				GenericDlog::DLogFailMessage(theSlot, 0, TEST_ID_ERROR, "ERROR", dLogOMsg.str().c_str()); 
				PHASE_ADJUST = false;
				return true;	// indicate an error
			break;
		}

		dLogOMsg.str("");  // Reset the output stream to the data log.
		dLogOMsg << "\tPHASE: phase adjust marker value: "  << theOffsetResult << std::endl;
			GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); dLogOMsg.str("");
		// Round to the *nearest* 5.0 nsec in the binary drive marker value to avoid any issues with span adjustment
		// for each board of channels:
		// First, convert to the the nsec time domain in DDSCLK to the bit-weight delay time in the
		// drive marker:
		unsigned int drvMarkerValueTS1 = static_cast<unsigned int>(static_cast<int>(theOffsetResult / DRV_LSB));
		dLogOMsg << "\tPHASE: un-rounded drive marker value: 0x" << std::hex << drvMarkerValueTS1 << std::endl;
			GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); dLogOMsg.str("");
		// Secondly, perform the rounding itself in the drive marker binary by adding half 5.0
		// nsecs worth of bits and then truncating:
		drvMarkerValueTS1 += 0x7F;
		dLogOMsg << "\tPHASE: DRV marker value for TS1 added with half of 5.0 nsecs: 0x" << drvMarkerValueTS1 << std::endl;
			GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); dLogOMsg.str("");
		drvMarkerValueTS1 &= 0xFFFFFE00;
		dLogOMsg << "\tPHASE: DRV marker value for TS1 truncated by 5.0 nsecs: 0x" << drvMarkerValueTS1 << std::endl;
			GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); dLogOMsg.str("");

		// Now perform the "centering calculations" for TS2 and TS3 to support Clock Mode:
		double theDrvOffsetTS2(theOffsetResult + HALF_DDSCLK_PERIOD); // 60ns - 20ns + centering offset;
		double theDrvOffsetTS3(theOffsetResult + HALF_VECTOR_PERIOD); // 40ns - 20ns + centering offset;
		double theIoeOffsetTS2(theOffsetResult +  0.0e-9); // 20ns - 20ns + centering offset; not needed 

		double theIoeOffsetTS3(theOffsetResult +  0.0e-9); // 20ns - 20 ns + centering offset;  

		unsigned int drvMarkerValueTS2 =  static_cast<unsigned int>(static_cast<int>(theDrvOffsetTS2 / DRV_LSB));
		drvMarkerValueTS2 += 0x7F;
		dLogOMsg << "\tPHASE: DRV marker value for TS2 added with half of 5.0 nsecs: 0x" << drvMarkerValueTS2 << std::endl;
		GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); dLogOMsg.str("");
		drvMarkerValueTS2 &= 0xFFFFFE00;
		dLogOMsg << "\tPHASE: DRV marker value for TS2 truncated by 5.0 nsecs: 0x" << drvMarkerValueTS2 << std::endl;
			GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); dLogOMsg.str("");

		unsigned int drvMarkerValueTS3 =  static_cast<unsigned int>(static_cast<int>(theDrvOffsetTS3 / DRV_LSB));;
		drvMarkerValueTS3 += 0x7F;
#if	DRV_APP_PHASE_DEBUG
		dLogOMsg << "\tPHASE: DRV marker value for TS3 added with half of 5.0 nsecs: 0x" << drvMarkerValueTS3 << std::endl;
		GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); dLogOMsg.str("");
#endif
		drvMarkerValueTS3 &= 0xFFFFFE00;
#if	DRV_APP_PHASE_DEBUG
		dLogOMsg << "\tPHASE: DRV marker value for TS3 truncated by 5.0 nsecs: 0x" << drvMarkerValueTS3 << std::endl;
		GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); dLogOMsg.str("");
#endif

		unsigned int ioeMarkerValueTS1(drvMarkerValueTS1);
#if	DRV_APP_PHASE_DEBUG
		dLogOMsg << "\tPHASE: IOE marker value for TS1 truncated by 5.0 nsecs: 0x" << ioeMarkerValueTS1 << std::endl;
		GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); dLogOMsg.str("");
#endif
		unsigned int ioeMarkerValueTS2(drvMarkerValueTS1);
#if	DRV_APP_PHASE_DEBUG
		dLogOMsg << "\tPHASE: IOE marker value for TS2 truncated by 5.0 nsecs: 0x" << ioeMarkerValueTS2 << std::endl;
		GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); dLogOMsg.str("");
#endif

		unsigned int ioeMarkerValueTS3 =  static_cast<unsigned int>(static_cast<int>(theIoeOffsetTS3 / DRV_LSB));
		ioeMarkerValueTS3 += 0x7F;
#if	DRV_APP_PHASE_DEBUG
		dLogOMsg << "\tPHASE: IOE marker value for TS3 added with half of 5.0 nsecs: 0x" << ioeMarkerValueTS3 << std::endl;
		GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); dLogOMsg.str("");
#endif
		ioeMarkerValueTS3 &= 0xFFFFFE00;
#if	DRV_APP_PHASE_DEBUG
		dLogOMsg << "\tPHASE: IOE marker value for TS3 truncated by 5.0 nsecs: 0x" << ioeMarkerValueTS3 
				<< std::dec << std::endl;
		GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); dLogOMsg.str("");
#endif

		// NOTE: Be sure to turn off the phase adjustment mode before leaving.

		// Now let's write out the drive markers for TS1, TS2 and TS3
		using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat FPGA registers.
		// Skip TS0 (KAP's time set).
		// TS1. Make sure the address pointer is set to 1 for the first time set.
		DcvUtils::RegWrite(ThisSlotPinMl, TG_TIMESET_P, 1 | TG_TIMESET_P_ADR_WE , VERBOSE_IO , 0  /* no time out */);  
		// TS1: Set the drive marker.
		DcvUtils::RegWrite(ThisSlotPinMl, TG_DRV, drvMarkerValueTS1, VERBOSE_IO , 0  /* no time out */);  
		// TS2: Set the drive marker.
		DcvUtils::RegWrite(ThisSlotPinMl, TG_DRV, drvMarkerValueTS2, VERBOSE_IO , 0  /* no time out */);  

		// Now do it for IO Enable markers as well.
		// TS1. Make sure the address pointer is set to 1 for the first time set.
		DcvUtils::RegWrite(ThisSlotPinMl, TG_TIMESET_P, 1 | TG_TIMESET_P_ADR_WE , VERBOSE_IO , 0  /* no time out */);  
		// TS1: Set the IO enable marker.
		DcvUtils::RegWrite(ThisSlotPinMl, TG_IOE, ioeMarkerValueTS1, VERBOSE_IO , 0 /* no time out */);  
		// TS2: Set the IO enable marker.
		DcvUtils::RegWrite(ThisSlotPinMl, TG_IOE, ioeMarkerValueTS2, VERBOSE_IO , 0 /* no time out */);  

		// TS0. Set the address pointer back to zero, to be sure.
		DcvUtils::RegWrite(ThisSlotPinMl, TG_TIMESET_P, TG_TIMESET_P_ADR_WE , VERBOSE_IO , 0 /* no time out */);  
		MicroSecDelay::wait(DELAY_VAL);

#if PHASE_VERIFY
		// Now let's verify it.
		// Set the DDSCLK back to zero phase.
		Error |= set_ddsclk(theSlot, (unsigned int int) 0x0, false, 1);  // No DDS init; turn on verbosity
		MicroSecDelay::wait(DELAY_VAL);
std::cout << "\tPHASE: bursting pattern for verification..." << std::endl; 
		GX1DiagPatternLoader::instance()->start("DL_H00", HWC, 0.0, true/*isSendTrigger*/, true/*disableUnregisterEvent*/);
		GenericDlog::DLogTestMessage(0, "Main pattern is running...");
		MicroSecDelay::wait(DELAY_VAL);

		GenericDlog::DLogTestMessage(0, "Verification of phase adjustment - Is the edge crossing 20 nsec away from the rising edge of DDSCLK?");
std::cout << "\tPHASE: clearing CPU flag for last JUMP TO KAP..." << std::endl; 
		GX1DiagPatternLoader::instance()->clearFlag(0x10, HWC);		// 0x10 = FLAGCPU
		GenericDlog::DLogTestMessage(0, "KAP pattern is running...");
		MicroSecDelay::wait(DELAY_VAL);
#endif	// End of PHASE_VERIFY
	} // SlotItr
	PHASE_ADJUST = false;
	return Error;
}; // end GX1_TCal_PhaseAdjust()

// TODO: Remove this function and put all the flags as a private member in GX1_TCal_DriveAlignment.h
void GX1_TCal_DriveAlignment::GX1_TCal_SetupChars(int lnStep, int addToStartStopLinearSearch, bool enableStepLog,
                                                  bool enableSpreadLog, int ddsOffset){
  _linearStepSize = lnStep;
   _enableStepLog = enableStepLog;
  // will cause the linear-search to start earlier and later depending on the number given 
  _addToStartStopLinearSearch = addToStartStopLinearSearch;
  _enableSpreadLog=enableSpreadLog;
  _inVrfMode=m_isVrfMode;
  _ddsOffset=ddsOffset;

	DiagSupportLib::GetTaskLimits("DH normal raw skew", _transition_LimitExp, _transition_LimitLow, _transition_LimitHigh, 0, 0, 0);
}



