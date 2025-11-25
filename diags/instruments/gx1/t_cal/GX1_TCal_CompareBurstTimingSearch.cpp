/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_TCal_CompareBurstTimingSearch.cpp
//
// Purpose: Level Search function for use by GX1 Timing Calibration
//
// History:
//	20131112 Sam Kirk   Created
//	Based on:
//		/vobs/diags/instruments/mpt/common/MPT_ComparatorSearch.cpp
//			in {build_MPT_62d}
//		/vobs/diags/libdiags/DcvUtils/DcvRegisterBitSearch.h
//	and
//		/vobs/diags/instruments/gx1/common/DcvRegisterBitSearch.cpp
// 			in {build_MPT_62d}
//  as the timing search equivalent of that levels search.
//
//	The main differences in implementation is that:
//		- fail counters are used with pattern burst instead of iterative CPU measurement
//		- There is no register generalization
//		- There is only one {.h,.cpp} pair of files instead of two.
//		- The interpretation of pins_per_hotzone set to 1 actually applies to an FB
//			slice of each board, leaving the caller (the timing cal routine) to collate
//			the results of all slices thru iteration of its own.
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_TCal_CompareBurstTimingSearch.h"          // class definition (must be first #include)
#include "libdiags/DcvUtils/DcvZoneSearch.h"            // for DCV generic search
#include "UnisonDiag.h"                                 // for DIGITAL.SetVoh()
#include "libdiags/DcvUtils/DcvUtils.h"                 // for DmaRead() et al.
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"      // Register address definitions
#include "GX1_TCal_Support.h"							// my private [temporary?] support library
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
												        // for Stinger diagnostic pattern loader API
#include <string>                                       // for std::string

#include "core/testerbus/manager/TesterBusIf.h"			// TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"		// needed for hardware context
#include "core/testerbus/resource/SegmentRsrcIter.h"

#define ENABLE_PATTERN_START 1	// 0 == don't burst any patterns.

#define BREAK_POINT 0			// 0 == don't break right after a pattern burst during searching
								// TODO - doesn't work: needs to have a data logger defined.

#define VERBOSE_IO 0			// 1 == DCV RegWrite will produce their verbose output.

#define CMP_APP_DEBUG 0			// 1 == output useful debug messages to std::out.

using namespace DCV;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

// The StgPat runs at 400 MHz on a master clock of 50 MHz and has a period of 2.5 ns
#define STG_PAT_PERIOD	(double) ( 1.0 / 400.0e6 )
// There are 256 fine steps == 2 to the 8th power
#define N_FINE_STEPS 	(int) (1 << 8)
// Each has a value of 9.7656250 psecs
#define STB_LSB 		(double) (STG_PAT_PERIOD / N_FINE_STEPS)

// The following definitions are needed to make this search app representative of the patterns.
// The period defined in the pattern is 200 nsecs
#define PAT_PERIOD		 (double) 200.0e-9
// The driver marker is at 0 nsecs
#define DRV_POS			 (double) ( 20.0e-9 )
// Additional delay due to drive pattern in Drive Alignment Calibration
#define DRV_DLY			 (double) 24.0e-9	
// The estimated round-trip delay of the drive signal back to the comparator is 4 nsecs
#define RTD_DLY			 (double) 4e-9


namespace {
  bool _inVrfMode = false;
  double _transition_LimitLow=-1.0e-9, _transition_LimitHigh=1.0e-9;
  int _terminalCount=100;
  double _maskNoisePct=5.0; // 5 percent for cal and 3% for Vrf.

  // the following vars are used when in Vrf mode
  // keep track of the Depa data per channel and slot. This data will be used later on by the Compare task to print the OTA
  map<int, double>  compareEarliest; // int=slot#<<16 | chan#. ie: if slot=9 and chan=2 the value will be: 0x00090002
  map<int, double> compareLatest; // int=slot#<<16 | chan#. ie: if slot=9 and chan=2 the value will be: 0x00090002

}


//----------------------------------------------------------
// CompareSearchStep
//   Use this when searching for a specific register bit(s) to be high (or low).
//   Typically used for comparator search
// Notes:
//   This is an intermediate base class derived from DCV::DcvSearchStep
//   Derived class must implement the DcvSearchStep pure-virtual method:
//     SetupStep(utl_IPinML &iPins, int zoneVal)
//   

class CompareSearchStep : public DCV::DcvSearchStep
{
private:
	LTXC::Core::HWContext &HWC;
	std::string            thePattern;
	int                    sliceIndex;
	bool				           edgePolarity;
public:
	//----------------------------------
	// Constructor parameters:
	//   theSlice           - pins to be searched
	//   pins_per_hotzone   - pin grouping:
	//                          0 = all pins in one hotzone
	//                          non-zero = one zone per slot == 1 for timing cal purposes
	//   lsb                - the LSB of the start/stop (searched) values
	//   samples_per_exec   - set this to the register value which will occur

	CompareSearchStep(
		const utl_IPinML               &theSlice,
		unsigned int                    pins_per_hotzone,
		unsigned int                    samples_per_exec, // TODO - NOTE_LEW aka "expected_value" in DcvRegisterBitSearch.h
		double                          LSB,

		      LTXC::Core::HWContext    &HWC_content,
		const std::string               thePatternPrefix,
		const int                       sliceIndexValue,
    const bool                      edgePolarityValue
	)
	: DcvSearchStep(theSlice, pins_per_hotzone, samples_per_exec, LSB)
	, HWC(HWC_content)
	, thePattern(thePatternPrefix)
	, sliceIndex(sliceIndexValue)
	, edgePolarity(edgePolarityValue)
	{};

	//----------------------------------
	virtual ~CompareSearchStep() {};

	//----------------------------------
	// SetupStep() is called once per board to program the comparator's strobe value.
	// Implements the mandatory pure-virtual method of the base class.
	bool SetupStep(const utl_IPinML &theSlice, int zoneMarker)
	// theSlice.... formerly: zonePins
	// zoneMarker.. formerly: zoneVal - a marker value (not a level) here for timing purposes
	{
#if CMP_APP_DEBUG
std::cout << "\tSRCH: SetUpStep: strobe val (zone marker): " << zoneMarker << std::endl; 
#endif
	// Set the marker delay for all strobe markers on the current slice across all boards.
		using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat FPGA registers.

// TODO - migrate this code to Drive Alignment.
		// We are using only one time set, the zero-th one.
		// So,assume TSA == TG_LTSA == 0, via the DPPL. See Sec. 3.5.4 of REF1.
		//		TG_LTSA is indexed by TG_LTSA_P, which we assume is 0 via the DPL
		// TG_STB contains the expect markers (aka STrobe TimingGenerators). 
		// 		It is a that contains 64 markers per channel and is indexed by TG_TIMESET_P.
		// TG_TIMESET_P *must* be zeroed before writing because it may very well be non-zero due
		// to the previous write!
		DcvUtils::RegWrite(theSlice, TG_TIMESET_P, TG_TIMESET_P_ADR_WE , VERBOSE_IO , 4 /* time out, non-zero!! */);  

		// Now set the vector of ints to TG_STB with RegWrite
		DcvUtils::RegWrite(theSlice, TG_STB, zoneMarker /* * LSB? */, VERBOSE_IO /* verbose */, 4 /* time out, non-zero!! */);  
			// With verbose == 1, this call the cause of this debugging message:
			// SegBus: PHX_GX1:IMA0_Slot0.Seg1, Rsrc: PinML32895  Rsrcs:256-287, reg=0x824, wrData=0x2ff
			// The "wrData" field will show how the search routine goes about its business.

			// TODO - Remove the time out parameter if/when RegWrite() is changed 
		return false;
	}

	// ExecuteStep() - Burst the pattern on a given slice as given by the HWC field. 
	// Implements the non-mandatory plain-virtual method of the base class.
	bool ExecuteStep(void)
	{
#if CMP_APP_DEBUG
std::cout << "\tSRCH: ExecuteStep..." << std::endl; 
#endif
		// We do the waiting here as pre-amble to this routine, ExecuteStep(),
		// instead of as an epilog to the above routine, SetupStep(), since SetupStep() is
		// actually used on a per-segment basis (and we don't want to wait on every segment).
		DCV::DcvSearchStep::ExecuteStep(); // waits for posted delays, i.e., hwc.wait
				// Note: Same as GX1 TCal's WaitForTaggedDelay(HWC);

		// For any given edge type, this is 1 of 16 different patterns.
		// For the real generic search, use theSliceIdx instead of the parameter, sliceIndex
		std::ostringstream aPattern;
		aPattern << thePattern << std::setfill('0') << std::setw(2) << sliceIndex;
			// E.g. sliceIndex == 1 --> aPattern == "01";
		// Burst the pattern
#if ENABLE_PATTERN_START
		GX1DiagPatternLoader::instance()->start(aPattern.str(), HWC, 0.025);
#if CMP_APP_DEBUG
std::cout << "\tSRCH: Pattern burst!... with a 25 msec timeout." << std::endl; 
#endif
#if BREAK_POINT
		DCV::DcvDlogControl::SetBreakpointEnable(true);
		CompareDataLogger->DLog(
					0, 0, 0,
					0, 0, 0, 
					DLOG_SCALE_NANO, DLOG_UNIT_SEC,
					"single search burst debug breakpoint");
#endif

#endif
			// This is *not* a free-running pattern.
			// Need to convert from ostringstream to std::string

		// Call the base class method waits for posted delays, i.e., hwc.wait,
		// to make sure the pattern has started.
		DCV::DcvSearchStep::ExecuteStep();
			// NOTE_LEW - Shouldn't some part of the name suggest that a wait or delay is involved?

		return false;
	}

	// GetSampleCounts() reads the per-pin fail counters "samplesPerExec" times,
	// for all of the pins in theSlice.
	// Implements the mandatory pure-virtual method of the base class.
	// Note: the "samplesPerExec" is fixed in the pattern file at 100.
	void GetSampleCounts(const utl_IPinML &theSlice, UTL::UnsignedS1D &passCounts)
	{
#if CMP_APP_DEBUG
std::cout << "\tSRCH: GetSampleCounts..." << std::endl; 
#endif
	// theSlice.... formerly: zonePins
	// failCounts.. formerly: zoneCounts - per-pin fail counter values
		using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat FPGA registers.

		// Get resources - This local hwc is slot-oriented, specific to FBs
		Core::HWContext &	hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		const Core::Resource rsrc(theSlice.GetFilteredTesterBusResource());
		Core::Register &reg(hwc.getRegister());

		for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
				reg.setResource(sItr.getFirstResourceItem());
				Core::HwStatus::ItemPtr burstErr(reg.getStatusItem("BURST_ERR"));
				if (burstErr->isSet()) {
						int stat = reg.read(STATUS);
						int statVgen = reg.read(VGEN_CSR);
						cout << " GetSampleCounts: BURST_ERR Status Poller is not clear STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
        }
		}   


		// SEG1 is a proxy for all three segments since they are all identical.
			// Note: the size of failCounts == size of theSlice because DmaRead guarantees this.
			// So, no need to re-size failCounts here.
		DcvUtils::DmaRead(theSlice, PFC_FAIL_CNTA, passCounts);
			// Sorry: There is no verbose flag (4th parameter). Lew wanted it this way.

		// Reject the low duty cycle generated by 625khz noise bursts.
			for (int idx=0; idx < passCounts.GetSize(); ++idx) {
				if (passCounts[idx] <= (_terminalCount * (0.01 * _maskNoisePct))) //if the count is 3% or less then set to 0
				passCounts[idx] = 0;
				else if (passCounts[idx] >= (_terminalCount * (1-(0.01 * _maskNoisePct)))) //if the count is 97% or more then set to max
				passCounts[idx] = _terminalCount;
			}

		// What we get back a really fail counts.  We need to make them into pass counts.
			if (edgePolarity == false) { // rising edge
				// Invert the fail counts for a rising edge.
        for (int idx=0; idx < passCounts.GetSize(); ++idx) {
          passCounts[idx] = _terminalCount - passCounts[idx];
          //cout << " passCounts["<<idx<<"]"<<passCounts[idx]<<std::endl;
        }
			} 

			// Don't invert the fail count for falling edge.


	}

	// This AnalyzeSearch method overrides the default method
	// returns NAN if: 
	// - no rising edge is found, i.e., a zero sample value was found,
	//		but not ensuing max-valued sample was found.
	// - if the linear regression failed. (This should never occur).
	// In Vrf mode we intercept the Linear results which contain the data for the linear search.
  // we will extract the earliest transition value and latest transition value per pin.

	double AnalyzeSearch(
                       const std::string &pinName,
                       int zoneStart,
                       int zoneStop,
                       UTL::UnsignedS1D &pinZoneCounts,  // aka perPinCounts
                       unsigned int       step_size,
                       size_t totalSamples)
	{
		double result;

    if(_inVrfMode){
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
      int slotAndChan = (slot <<16) + chan;

      unsigned int xMin(0);
      unsigned int xMax(numElements-1);
      if (numElements ==2){
        xMin=0;
        xMax=1;
      } 
      else{
        // find the first 3% transision and call it the Min.
        // search from left to right and stop when found a 0% fails or higher found.
        for ( ;(xMin < numElements); ++xMin){
          if (pinZoneCounts[xMin] > 0){
            break;
          }
        }
        if ((xMin <= numElements) && ((xMin-1) >=0) )// if not found higher than 0% fail.
          --xMin; // go back one. Because we have reached the end +1 of the "for loop".    
        
        
        // find the last 97% transition and call it the Max
        // Search from right to left stopping at the min until less than 100% found
        for ( ; (xMax > xMin); --xMax){
          if (pinZoneCounts[xMax] < _terminalCount){
            break;
          }
        }
        
        if ( (xMax+1)<=(numElements-1) )// if not found less than 100% fail
          ++xMax;// advance one. Because we have reached the end -1 of the "for loop".
     }
     
      //cout << " xmin = "<<xMin << " xMax= "<<xMax <<std::endl;

      compareEarliest[slotAndChan]= ((zoneStart + ( xMin *step_size ))* STB_LSB) - DRV_POS;
      compareLatest[slotAndChan]= ((zoneStart + ( xMax *step_size ))* STB_LSB) - DRV_POS;
      
     if (compareLatest[slotAndChan] < compareEarliest[slotAndChan]){
       unsigned int numElements = pinZoneCounts.GetSize();
       double valInSec=numElements * STB_LSB * step_size;
       // prints as                                "pinZoneCounts[12] = {0,0,0,1,2,13,23,30,30,30,30,30}"
       std::cout << " *** Warning in Compare AnalyzeSearch(), Latest is LESS than Earliest, not found : pinName= " <<pinName
                 <<", compareEarliest[slotAndChan]= "<< compareEarliest[slotAndChan]<<", compareLatest[slotAndChan]= "<<compareLatest[slotAndChan]
                 <<", Linear spread= "<<valInSec
                 <<", pinZoneCounts[" << numElements << "] = {" << pinZoneCounts[0];
       for (unsigned int x = 1; x < numElements; ++x)
         {
           std::cout << ',' << pinZoneCounts[x];
         }
       std::cout << "}" << std::endl;
     }

    } //if(_inVrfMode)


    // Do the default analysis as per usual for regular searches. 
    result = DCV::DcvSearchStep::AnalyzeSearch(
                                               pinName,
                                               zoneStart,
                                               zoneStop,
                                               pinZoneCounts,
                                               step_size,
                                               totalSamples);     
		return result;

  }
}; // end class CompareSearchStep


// CompareZoneSearch() - Perform the zone search for Compare Alignment
bool CompareZoneSearch(
	CompareSearchStep &searchStep,
	unsigned int       searchBegin,      // must result in the "lo" (minimum count) state
	unsigned int       searchEnd,        // must result in the "hi" (maximum count) state
	UTL::FloatS1D     &searchResults)
{
#if CMP_APP_DEBUG
std::cout << "\tSRCH: CompareZoneSearch..." << std::endl; 
#endif
	IntS1D zoneBottoms;
	IntS1D zoneTops;

	bool status = DcvSearchFindZoneBoundaries(
		/* DcvSearchStep    &search_step      */ searchStep,
		/* unsigned int      startValue       */ searchBegin,  // NOTE_LEW: unsigned int, not int
		/* unsigned int      stopValue        */ searchEnd,    // NOTE_LEW: unsigned int, not int
		/* unsigned int      resolution       */ 0x0001,
		/* unsigned int      num_samples      */ searchStep.samplesPerExec, // See NOTEA
		/* IntS1D           &bottom_result    */ zoneBottoms,
		/* IntS1D           &top_result       */ zoneTops);
#if CMP_APP_DEBUG
std::cout << "\tSRCH: CompareZoneSearch: "
<< " zone bottom result: " << zoneBottoms 
<< ", zone top result: " << zoneTops << std::endl; 
#endif
	status &= DcvLinearSearch (
		/* DcvSearchStep    &search_step      */ searchStep,
		/* IntS1D            startValue       */ zoneBottoms,
		/* IntS1D            stopValue        */ zoneTops,
		/* unsigned int      step_size        */ 1,
		/* unsigned int      num_samples      */ searchStep.samplesPerExec, // See NOTEA 
		/* FloatS1D         &result           */ searchResults);

#if CMP_APP_DEBUG
std::cout << "\tSRCH: CompareZoneSearch: "
<< " linear search results: " << searchResults << std::endl;
#endif

// NOTE_LEW - Ref: NOTEA - Why is searchStep.samplesPerExec called out as a separate parameter given that
//		there's a reference to the entire searchStep ?

	return status;

}; // end CompareZoneSearch()


// GX1_TCal_CompareSearch()
//   - Sets the default parameters for CompareZoneSearch(),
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
//   - srch_result : out : per-pin values
//	
bool GX1_TCal_CompareSearch(
		const utl_IPinML &theSlice,
		      LTXC::Core::HWContext &HWC,
		const std::string thePattern,
		const int sliceIndex,
		const bool calOrVfy,
		const bool edgePolarity,
		      FloatS1D &srch_result)
{

#if CMP_APP_DEBUG
std::cout << "\tSRCH: GX1_TCal_CompareSearch:"
<< ", STG_PAT_PERIOD: "  << STG_PAT_PERIOD
<< ", N_FINE_STEPS: "   << N_FINE_STEPS
<< ", STB_LSB: "   << STB_LSB << std::endl; 
#endif

 _inVrfMode=(!calOrVfy); // keep track if we are in Vref mode or Cal mode.

  if (_inVrfMode){ // only in vref mode.
    _maskNoisePct=3.0; //  3 percent 
    //initialize the earliest and latest numbers.
    for (utl_IPinMLIter pinIter ( theSlice.Begin()); !pinIter.End(); ++pinIter) {
      // Get slot number and the chan number for data access.
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      int slotAndChan = (slot <<16) + chan;
      compareEarliest[slotAndChan]=0.0;
      compareLatest[slotAndChan]=0.0;
    }
  }


	// Instantiate the SearchStep object
	CompareSearchStep search_step(
		/* iPins               */ theSlice,
		/* pins_per_hotzone    */ (unsigned int) 1,     // One hotzone per board
		/* samples_per_exec    */ (unsigned int) _terminalCount,   // NOTE_LEW aka "numSamples"
		/* LSB                 */ STB_LSB,

		/* object extension parameters: */
		HWC,
		thePattern,
		sliceIndex,
		edgePolarity
	);

// Adjust the drive markers's position by the round-trip delay.
	double DRV_POS_RTD;
	if (calOrVfy == true) {
		DRV_POS_RTD		 = (double) (DRV_POS + RTD_DLY + DRV_DLY);
	} else {
		DRV_POS_RTD		 = (double) (DRV_POS); 
	}
// We'll set the search window size to half the pattern period.
// Note: Only 1 edge per period. Must avoid touching the edge in the previous or next period.
#define SRCH_WINDOW_SIZE (double) ( DRV_POS_RTD ) 
// Start of search time for a rising edge (EH and EH2)
	double SRCH_START	 = (double) (DRV_POS_RTD - ( SRCH_WINDOW_SIZE/ 2.0) );
// Start of search time for a rising edge (EH and EH2)
	double SRCH_STOP	 = (double) (DRV_POS_RTD + ( SRCH_WINDOW_SIZE/ 2.0) );
// NOTE: For falling edge cases (EL and EL2), the startF and stop times are reversed.
// For EH and EL, the search is done by the odd cycles as directed by the placement of the strobe marker in the pattern.
// Likewise for EH2 and EL2.

	unsigned int searchBegin = static_cast<unsigned int>(static_cast<int>(SRCH_START / STB_LSB));
	unsigned int searchEnd   = static_cast<unsigned int>(static_cast<int>(SRCH_STOP  / STB_LSB));

#if CMP_APP_DEBUG
std::cout << "\tSRCH: GX1_TCal_CompareSearch:"
<< "DRV_POS_RTD: "  << DRV_POS_RTD  
<< ", SRCH_START: "  << SRCH_START  
<< ", SRCH_STOP: "   << SRCH_STOP  << std::endl
<< "\tSRCH: searchBegin: " << searchBegin  
<< ", searchEnd: "   << searchEnd  << std::endl; 
#endif
	bool ok = CompareZoneSearch(
		/* search_step             */ search_step,

		/* searchBegin             */ searchBegin, 
		/* searchBegin                static_cast<int>(-0.6 / CMP_TH_REF_VAL_LSB), */

		/* searchBegin             */ searchEnd,
		/* searchEnd                  static_cast<int>( 3.0 / CMP_TH_REF_VAL_LSB), */

		/* searchResult            */ srch_result);

  FloatS1D theAdjustedOffsetResults(srch_result - DRV_POS);
  srch_result=theAdjustedOffsetResults;

	return ok;

}; // end GX1_TCal_CompareSearch()

void GX1_TCal_GetEarliestAndLatestData(const utl_IPinML &iPins, transitionData &cmpEarliest, transitionData &cmpLatest){
    // fill in the earliest and latest numbers.
    for (utl_IPinMLIter pinIter ( iPins.Begin()); !pinIter.End(); ++pinIter) {
      // Get slot number and the chan number for data access.
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      int slotAndChan = (slot <<16) + chan;
      cmpEarliest[slotAndChan]=compareEarliest[slotAndChan];
      cmpLatest[slotAndChan]=compareLatest[slotAndChan];
    }


}

