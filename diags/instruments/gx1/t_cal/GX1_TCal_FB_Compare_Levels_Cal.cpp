/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_TCal_FB_Comparator_Levels_Cal.cpp
//
// Purpose: Primarily a Levels Search function for use by GX1 Drive Alignment
// 		Calibration for calibrating the Comparator levels on the FB only "on the fly."
// History:
//	20142706 Sam Kirk   Created
//	Based on:
//   	/vobs/diags/instruments/gx1/t_cal/GX1_TCal_CompareBurstTimingSearch.cpp
//   	/vobs/diags/instruments/gx1/t_cal/GX1_TCal_DriveBurstTimingSearch.cpp
//   		for the fail counters code
//   as the levels search equivalent of that timing search.
//
//////////////////////////////////////////////////////////////////////////

//#include "GX1_TCal_FB_Compare_Levels_Cal.h"			// class definition (must be first #include)
#include "GX1_TCal_DriveAlignment.h"			// class definition (must be first #include)
#include "genericDlog.h"							// for GenericDlog
#include "GX1_TCal_TestID_Registry.h"				// for GX1_TCal_Registry
#include "UDSDiagSupport.h"							// for DiagSupportLib::GetTaskParameter
													// and DiagSupportLib::GetTaskLimits
#include "libdiags/DcvUtils/DcvZoneSearch.h"		// for DCV generic search
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "UnisonDiag.h"								// for DIGITAL.SetVoh()
#include "libdiags/DcvUtils/DcvUtils.h"				// for DmaRead() et al.
#include "GX1_TCal_Support.h"						// my private [temporary?] support library
#include <string>									// for std::string
#include "../common/GX1_DiagUtil.h"  //for GX1DcvUtil

#define BREAK_POINT 0			// 0 == don't do any break points for debugging

#define VERBOSE_IO 0			// 1 == DCV RegWrite will produce their verbose output.

#define FB_CMP_APP_DEBUG		0	// 1 == output useful debug messages to std::out.

#define FB_CMP_APP_DEBUG_MAIN	0	// 1 == output useful debug messages to std::out.

#define FB_CMP_VERIFY			0	// 1 == write raw Vtt levels back to the hardware and
									//		The ensuing data log allows for a convenient with a volt meter.
									// Must be zero in order for Drive Alignment to *use* the
									// results of this FB spot cal.

#define TEST_ID_FBC_CAL		 7000	// Finger Board Comparator Calibration TODO - needs to be merged with Drive Alignment. 

#define NO_GX1_LVLS_CAL			0	// 1 == DC levels Cal not run nor applied to the GX1.  
									// 0 == default, i.e., users should run GX1 DC levels cal

using namespace DCV;
using namespace LTXC;
using namespace DCV::GX1;	// for private support functions
using namespace DCVAPI;		// for PinGroupFilter
using LTXC::Cosmos::MicroSecDelay;

namespace {
	utl_IPinML	allIPins;		// all iPins passed in from the caller.
	utl_IPinML	theSlice;		// FB node instrument channel representative
	PinML		allTCalPins;	// the PinML counterpart to allIPins 
	bool _enableStepLog=false; // to enable the log of the search steps.

	int _idxLvl=0; // save the delay value for the smiulation.

	int FB_CMP_TEST_ID;
  PartitionIPinMLMap _partitionPinGrpByNodeMap;
} // End of private namespace


//----------------------------------------------------------
// FB_CompareSearchStep
//   Use this when searching for a specific register bit(s) to be high (or low).
//   Typically used for comparator search
// Notes:
//   This is an intermediate base class derived from DCV::DcvSearchStep
//   Derived class must implement the DcvSearchStep pure-virtual method:
//     SetupStep(utl_IPinML &iPins, int zoneVal)
//   

class FB_CompareSearchStep : public DCV::DcvSearchStep
{
private:

	const utl_IPinML      &theSliceRef;
	int   samplesPerExecRef;
public:
	//----------------------------------
	// Constructor parameters:
	//   theSlice           - pins to be searched
	//   pins_per_hotzone   - pin grouping:
	//                          0 = all pins in one hotzone
	//                          non-zero = one zone per slot == 1 for timing cal purposes
	//   samples_per_exec   - set this to the register value which will occur
	//   lsb                - the LSB of the start/stop (searched) values

	FB_CompareSearchStep(
		const utl_IPinML               &theSlice,
		unsigned int                    pins_per_hotzone,
		unsigned int                    samples_per_exec,	// TODO - NOTE_LEW aka "expected_value" in DcvRegisterBitSearch.h
		double                          LSB
	)
	: DcvSearchStep(theSlice, pins_per_hotzone, samples_per_exec, LSB)
	, theSliceRef(theSlice)
	, samplesPerExecRef(samples_per_exec)
	{
#if FB_CMP_APP_DEBUG
printPins( theSlice, "\tFBC SRCH: DriveSearchStep: theSlice= ");
printPins( theSliceRef, "\tFBC SRCH: DriveSearchStep: the Slice Reference= ");
#endif
	};

	//----------------------------------
	virtual ~FB_CompareSearchStep() {};

	//----------------------------------
	// SetupStep() is called to set the Vtt levels on the pin drivers.
	// Implements the mandatory pure-virtual method of the base class.
	bool SetupStep(const utl_IPinML &theSlice, int VttLevel)
	{
		bool Error(false);
		_idxLvl= VttLevel;


#if FB_CMP_APP_DEBUG
std::cout << "\tFBC SRCH: SetUpStep: writing to STG::VTERM_REF this binary Vtt level value: " << std::hex << VttLevel <<std::dec << std::endl;
#endif

		// Set the VttLevel; Use the 16-bit channel register VTERM_REF on the StgPat

		using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat digital registers.
          for (utl_IPinMLIter pinIter (theSlice.Begin()); !pinIter.End(); ++pinIter){
            int iPart = getPartitionPins(_partitionPinGrpByNodeMap, pinIter);
            // And fetch that partition:
            utl_IPinML thatPartIPinML = _partitionPinGrpByNodeMap[iPart];

		DcvUtils::RegWrite(thatPartIPinML, VTERM_REF, VttLevel, VERBOSE_IO);
			// not just theSlice! must be the entire iPinML for selected nodes.
          }

// TODO - move this to Support.h
// #define DELAY_VAL_levels		100		// 100 uSecs
#define DELAY_VAL_levels		200		// 200 uSecs
		MicroSecDelay::wait(DELAY_VAL_levels);

#if BREAK_POINT
GenericDlog::DLogPassMessage(-1, 0, TEST_ID_ERROR, "STATUS: ", "levels set...");
#endif
		
		return Error;
	}

	// ExecuteStep() - Trigger the FB counters.
	// Implements the non-mandatory plain-virtual method of the base class.
	bool ExecuteStep(void)
	{
#if FB_CMP_APP_DEBUG
std::cout << "\tFBC SRCH: ExecuteStep..." << std::endl; 
#endif
		bool Error(false);
		// We do the waiting here as pre-amble to this routine, ExecuteStep(),
		// instead of as an epilog to the above routine, SetupStep(), since SetupStep() is
		// actually used on a per-segment basis (and we don't want to wait on every segment).
		DCV::DcvSearchStep::ExecuteStep(); // waits for posted delays, i.e., hwc.wait
				// Note: Same as GX1 TCal's WaitForTaggedDelay(HWC);
			// NOTE_LEW - Shouldn't some part of the name suggest that a wait or delay is involved?

		// Now tell the FB to collect 100 samples.

#if FB_CMP_APP_DEBUG
printPins( theSliceRef, "\tFBC SRCH: ExecuteStep: Pins in the Slice (Reference): ");
#endif
      Error |= GX1_TCal_startCounters(theSliceRef, samplesPerExecRef);
	  		// Assume that startCounter blocks and that the wait is done in startCounters.
		if (Error) {
std::cout << "\tFBC SRCH: ExecuteStep: ERROR returned from startCounters()" << std::endl; 
		}
		return Error;
	}

	// GetSampleCounts() reads the per-node fail counters, for all of the pins in theSlice.
	// Implements the mandatory pure-virtual method of the base class.
	void GetSampleCounts(const utl_IPinML &theSlice, UTL::UnsignedS1D &passCounts)
	{
#if FB_CMP_APP_DEBUG
std::cout << "\tFBC SRCH: GetSampleCounts..." << std::endl; 
#endif
	// theSlice.... formerly: zonePins
	// passCounts.. formerly: zoneCounts - per-pin fail counter values
	// _idxLvl..  - DDs delay value. Used for simulation and debugging.
	// The fail counters on the FB increment  their counters when the Shorted node voltage is higher than the DAC
	// This means they are compare HI comparators.  So they are pass counters for a rising edge.

		GX1_TCal_readCounters(theSlice, false /* "edge" [sic,., levels] Polarity */, passCounts, samplesPerExecRef, _idxLvl);
	// TODO Error handling
#if FB_CMP_APP_DEBUG
std::cout << "\tFBC SRCH: GetSampleCounts: pass counts: " << std::dec << passCounts << std::endl; 
#endif
#if BREAK_POINT
GenericDlog::DLogPassMessage(-1, 0, TEST_ID_ERROR, "STATUS: ", "pass counts...");
#endif

	}
}; // end class FB_CompareSearchStep


// FB_CompareZoneSearch() - Perform the zone search for FB Compare Levels search
bool FB_CompareZoneSearch(
	FB_CompareSearchStep &searchStep,
	unsigned int       searchBegin,      // must result in the "lo" (minimum count) state
	unsigned int       searchEnd,        // must result in the "hi" (maximum count) state
	UTL::FloatS1D     &searchResults)
{
#if FB_CMP_APP_DEBUG
std::cout << "\tFBC SRCH: FB_CompareZoneSearch..." << std::endl; 
#endif
	IntS1D zoneBottoms;
	IntS1D zoneTops;
  if (_enableStepLog){
    int binary_range(searchEnd - searchBegin + 1);
    utl_IPinMLIter pinIter ( searchStep.searchPins.Begin()); // just get the first slot
    int slot = (*pinIter).GetBoardSlot();
    std::ostringstream logMsg;
    logMsg << " SRCH: Range Size= "<< binary_range <<", Start Range= "<< searchBegin<<", Stop Range= "<<searchEnd;
    GenericDlog::DLogPassMessage(slot, 0, TEST_ID_ERROR+7, " Before Binary Search ", logMsg.str().c_str());
  }

	bool status = DcvSearchFindZoneBoundaries(
		/* DcvSearchStep    &search_step      */ searchStep,
		/* unsigned int      startValue       */ searchBegin,  // NOTE_LEW: unsigned int, not int
		/* unsigned int      stopValue        */ searchEnd,    // NOTE_LEW: unsigned int, not int
		/* unsigned int      resolution       */ 0x0001,
		/* unsigned int      num_samples      */ searchStep.samplesPerExec, // See NOTEA
		/* IntS1D           &bottom_result    */ zoneBottoms,
		/* IntS1D           &top_result       */ zoneTops);

  #if FB_CMP_APP_DEBUG
std::cout << "\tFBC SRCH: FB_CompareZoneSearch: "
<< " zone bottom result: " << zoneBottoms 
<< ", zone top result: " << zoneTops << std::endl; 
#endif
      if (_enableStepLog){
        unsigned int  numHotZones(searchStep.zoneList.size());
        for (int i=0; i<numHotZones; i++){
          utl_IPinMLIter pinIter ( searchStep.searchPins.Begin()); // just get the first slot
          int slot = (*pinIter).GetBoardSlot();
          std::ostringstream logMsg;
          logMsg << " SRCH: LinearStep HotZone= "<< i <<" Start Zone= "<< zoneBottoms[i]<<", Stop Zone= "<<zoneTops[i];
          GenericDlog::DLogPassMessage(slot, 0, TEST_ID_ERROR+8, " Before Linear Search ", logMsg.str().c_str());
        }
      }



	status &= DcvLinearSearch (
		/* DcvSearchStep    &search_step      */ searchStep,
		/* IntS1D            startValue       */ zoneBottoms,
		/* IntS1D            stopValue        */ zoneTops,
		/* unsigned int      step_size        */ 1,
		/* unsigned int      num_samples      */ searchStep.samplesPerExec, // See NOTEA 
		/* FloatS1D         &result           */ searchResults);

  #if FB_CMP_APP_DEBUG
std::cout << "\tFBC SRCH: FB_CompareZoneSearch: "
<< " linear search results: " << searchResults << std::endl;
#endif

// NOTE_LEW - Ref: NOTEA - Why is searchStep.samplesPerExec called out as a separate parameter given that
//		there's a reference to the entire searchStep ?

	return status;

}; // end FB_CompareZoneSearch()


// GX1_TCal_FB_Compare_Levels_Search()
//   -	Sets the default parameters for FB_CompareZoneSearch(),
//   -	The levels on the output on *all* channels are to be adjusted by the caller using the search result
//		However, there is only FB comparator for every 16 nodes,
//		and, only one FB DAC for the entire FB per slot.
//		So, the utility maintains that 1:16 association at all times mainly using HWC ???
//		by creating a representative 1/16-th slice, viz., the first pin on every
//		FB node: 0, 16, 32, etc.
//   -	To support multiple boards, we create a 2D result array.
//		The search still continues in parallel with 1 hotzone per board.
//   -	We could relax this requirement and make one big [universal] hotzone, but  this would
//		make dealing with bad channels/boards difficult to maintain robustness.
//   	So, as per usual, we finds the hotzone of one given FB slice using binary search;
//    	which finds the hotzone using binary search,
//		then gets the per-pin values using linear search.

bool GX1_TCal_DriveAlignment::GX1_TCal_FB_Compare_Levels_Search(
		const utl_IPinML		&iPins,
    FloatS2D			&FBC_Values,
    int           numOfPinsToGrpForParallel,
    bool vrfMode,
    bool enableStepLog)
{
	bool Error(false);


	if (LTXC::Core::TesterBusIf().isSimMode()){ // Make it pass in sim to continue with the test.
		FBC_Values.Resize(nTypesFBC_CalValTypes, (12*40), 0);
		return Error;
	}
  _enableStepLog = enableStepLog;
	// Save a global copy for the support routines

	allIPins = iPins;

	// Get the test limits from the .xml file limitName).

	double LimitsAdjustLo(-0.40);
	double LimitsAdjustHi(+0.40);
	double Expected(0.0);

	std::string limitName = "TCal FB Compare";
	PinGroupFilter filtGrpBy1(iPins, 1);
	SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());

  	bool foundLimit = DiagSupportLib::GetTaskLimits(limitName.c_str(),
		Expected, LimitsAdjustLo, LimitsAdjustHi, 0.0, 0.0, 0.0);
	if (!foundLimit) {
		std::string errMsg = "Could not find limit " + limitName + " in XML file.";
		for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){
				int slot = (*slotItr).first;
        GenericDlog::DLogFailMessage(slot, 0, TEST_ID_ERROR, "ERROR ", errMsg.c_str());
    }
		return true;	// return an Error to the caller.
		}
  

#if FB_CMP_APP_DEBUG_MAIN
printPins( iPins, "\tFBC SRCH: GX1_TCal_FB_Compare_Levels_Search: iPins: ");
printPins( allIPins, "\tFBC SRCH: GX1_TCal_FB_Compare_Levels_Search: allIPins: ");
#endif
	
	// Create the representive subset, theSlice, so that generic search thinks it's only
	// dealing with 12 channels (corresponding to 12 nodes) per board.

	// Initialize the slice using the first (zeroth) index.
	PinGroupFilter filtGrpBySlice(iPins, GX1_N_CHANS_PER_FBNODE, 0 /* slice index */);
	utl_IPinML     theSlice(filtGrpBySlice.PinMLGroup());

#if FB_CMP_APP_DEBUG_MAIN
printPins( theSlice, "\tFBC SRCH: GX1_TCal_FB_Compare_Levels_Search: theSlice: ");
#endif

	// Note:  Support routines such as readCounters and startCounters use HWC on their own
	// based on theSlice.

#if FB_CMP_APP_DEBUG_MAIN
std::cout << "\tFBC SRCH: GX1_TCal_FB_CompareSearch:";
#endif
	unsigned int searchBegin = static_cast<unsigned int>(static_cast<int>((0.0 + VTT_OFFSET_EXACT)/ VTT_LSB_EXACT));	// 0 V
	unsigned int searchEnd   = static_cast<unsigned int>(static_cast<int>((3.0 + VTT_OFFSET_EXACT)/ VTT_LSB_EXACT));	// 3 V

	// Generic search will report this as 1.4 and 4.4 volts, resp.
// TODO - narrow the search range to just a few millivolts for greater speed, but only with levels cal.

#if FB_CMP_APP_DEBUG_MAIN
std::cout << "\tFBC SRCH: GX1_TCal_FB_CompareSearch:"
<< std::hex
<< " searchBegin (0.0V): " << searchBegin  
<< ", searchEnd (3.0V): "   << searchEnd
<< std::dec << std::endl; 
#endif

	// Global conditions

#if FB_CMP_APP_DEBUG_MAIN
std::cout << "Initialize DDSCLK to 12.5 MHz with a nominal phase of zero for the Stinger." << std::endl;
#endif

	// Set the DDSCLK on all boards to 12.5 MHz.

	// But first, to be sure, *un*-by-pass the DDSCLK on this slot using master clock from the main street test head controller.
	using namespace LTXC::PHX_GX1::SEG1::STG;  // StgPat registers on the first segment
	DcvUtils::RegWrite(iPins, DDSCSR, DDSCSR_EN_WE | ( 1 << DDSCSR_EN_OFFSET ), 0);

	// Set the base frequency in the support routine.
	//select_ddsclk_freq( 12500000UL, VERBOSE_IO);
  select_ddsclk_freq( 5000000UL, VERBOSE_IO);

	// Now set the frequency on the DDSCLK on each board.

	// Filter theSlice by slot by creating a slot filter based on theSlice.
	PinGroupFilter filtGrpBySlot(theSlice, 1);  // <==1; filtGrpBy Slot==>
		//	A filter (map) of the pins by slot == slotFilter
	SlotIPinMLMap  slotPinGrpBySlot(filtGrpBySlot.SlotPinMLGroupMap()); 
		// <==FiltGrpBySlot; slotPinGrpBySlot==>

//	TODO - Would it be useful to create a global HWC here? 
//		...or to make slotPinGrpBySlot global in my private namespace?

	int nSlots(0); // Count the number slots.
	for (SlotIPinMLMap::iterator slotItr = slotPinGrpBySlot.begin(); slotItr!= slotPinGrpBySlot.end(); ++slotItr, ++nSlots ) {
		// Get slot number.
		int theSlot = (*slotItr).first;

		// Set Frequency on that slot.
		Error |= set_ddsclk(theSlot, (unsigned int) 0x0, false, VERBOSE_IO);  // No DDS init; no need for a phase delay.
		MicroSecDelay::wait(DELAY_VAL_ddsClk);
	}
#if FB_CMP_APP_DEBUG_MAIN
std::cout << "Number of slots= " << nSlots << std::endl;
#endif
	if (Error) {
		std::string errMsg = "DDSCLK Frequency not set on all boards.";
		GenericDlog::DLogFailMessage(-1, 0, TEST_ID_ERROR, "ERROR: ", errMsg.c_str());
		return(Error);
	}

	allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	DIGITAL.SetVoh(allTCalPins, -1.0); // So that the Comparator stays silent
	DIGITAL.SetVol(allTCalPins, -1.0); // So that the Comparator stays silent

	// Set the pin drivers so that the driver is forced to an OFF state (Hi-Z or Vtt)
	DIGITAL.Connect(allTCalPins, DIGITAL_DCL_TO_DUT);	
	DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_LOW);  //FORCE_LOW. All pins to force Low	


  //#if USE_DEVICE_DRIVER_WORK		// TODO - NOT just "USE_DEVICE_DRIVER" - This needs to be corrected in Drive Alignment itself !!!
#if 0
	DIGITAL.SetLoadMode(allTCalPins, DIGITAL_LD_MODE_VTT);
#else
	using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat registers  
// TODO also fix these comments in Drive Alignment, too.
	DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_TERM_VTT_WE    | (1 << TG_MODE_DRV_TERM_VTT_OFFSET), VERBOSE_IO);
						// When driver is off, use Vtt
	DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_TERM_RLOAD_WE | (0 << TG_MODE_DRV_TERM_RLOAD_OFFSET), VERBOSE_IO);
						// Don't use PMU term mode
#endif

#if FB_CMP_APP_DEBUG_MAIN
std::cout << "\tFBC SRCH: GX1_TCal_FB_CompareSearch:";
#endif

	int nChans = iPins.GetNumPins();
	int nNodes = 12 * nSlots;// there are 12 nodes per slot and max of 40 slots 

#if FB_CMP_APP_DEBUG_MAIN
std::cout << "\tFBC SRCH: GX1_TCal_FB_CompareSearch: nChans= " << nChans
		<< " ,nNodes= " << nNodes << std::endl;
#endif
	FBC_Values.Resize(nTypesFBC_CalValTypes, nNodes, SV_CONTENT_LOSE);
		// Resize user's parameter; normally, this is how we do it: [row][col] == [major][minor]

#if FB_CMP_APP_DEBUG_MAIN
std::cout << "\tFBC SRCH: GX1_TCal_FB_CompareSearch: size of FBC_Values= " << FBC_Values.GetSize() << std::endl;
#endif

	FloatS1D FBC_ValuesSingleType;
		// Note: Generic search will resize this to accommodate the pin list it's given.


// create the partition map.  Each partition is 16 wide.
PinGroupFilter filtGrpByNode(iPins, GX1_N_CHANS_PER_FBNODE);
PartitionIPinMLMap partitionPinGrpByNodeMap(filtGrpByNode.PartitionPinMLGroupMap());

 _partitionPinGrpByNodeMap = partitionPinGrpByNodeMap;

//It is available to change to 0..16 (will be 12 at a time), 0..32(will be 6 at a time),..
const	int nSlices( numOfPinsToGrpForParallel  );



//	enum FBC_CAL_VAL_TYPE {HS_1_5V=0, HS_3_0V, nTypesFBC_CalValTypes};
 bool levelsToTest[nTypesFBC_CalValTypes];
 // bool levelsToTest_cal[]={true, true}; //this is used to skip over the lo swing for vrf only.
 bool levelsToTest_cal[]={false, true}; //this is used to skip over the lo swing for vrf only.
 bool levelsToTest_vrf[]={false, true}; //this is used to skip over the lo swing for vrf only.


	for (int idx=0; idx < nTypesFBC_CalValTypes; ++idx) {
    if (vrfMode)
      levelsToTest[idx]=levelsToTest_vrf[idx];
    else
      levelsToTest[idx]=levelsToTest_cal[idx];
      
    }


	for (int iTypeFBC_Cal=0; iTypeFBC_Cal < nTypesFBC_CalValTypes; ++iTypeFBC_Cal) {
    if (!levelsToTest[iTypeFBC_Cal])
      continue;

    //	Error = setFBC_Conditions(iPins, (FBC_CAL_VAL_TYPE) iTypeFBC_Cal);
		if (Error) {
			std::string errMsg = "FB Comparator condition setup failed.";
			GenericDlog::DLogFailMessage(-1, 0, TEST_ID_ERROR, "ERROR: ", errMsg.c_str());
			return(Error);
		}

			for (int theSliceIdx = 0; theSliceIdx < nSlices; theSliceIdx+=16) {

        PinGroupFilter filtGrpBySlice(iPins, nSlices, theSliceIdx);
				utl_IPinML     theSlicesIpins(filtGrpBySlice.PinMLGroup());
				SlotIPinMLMap  slotPinGrpBySlot(filtGrpBySlice.SlotPinMLGroupMap()); 

				// Note:  HWC is constant because the pattern operates over all pins.
        int widthOf1Slice = theSlicesIpins.GetNumPins();
        if (widthOf1Slice==0)
          continue; // skip if no pins selected

	        // turnOff this grp of pins by setting the drive to off 
				// Get the index of the parition from the partition map
				// by calling the helper routine in GX1_TCal_Support.cpp:
          for (utl_IPinMLIter pinIter (theSlicesIpins.Begin()); !pinIter.End(); ++pinIter){
            int iPart = getPartitionPins(partitionPinGrpByNodeMap, pinIter);
            // And fetch that partition:
            utl_IPinML thatPartIPinML = partitionPinGrpByNodeMap[iPart];
            PinML thatPartIPinM = UTL_GetPinMLFromPgid(thatPartIPinML.GetPgid());
           DIGITAL.SetDriveMode(thatPartIPinM,DIGITAL_DRV_MODE_OFF );//turnoff the pins	
          }


	// Instantiate the SearchStep object
	FB_CompareSearchStep search_step(
                                   /* iPins               */ theSlicesIpins,
		/* pins_per_hotzone    */ (unsigned int) 1,     // One hotzone per board
		/* samples_per_exec    */ (unsigned int) 4095,   // NOTE_LEW aka "numSamples"
		/* LSB                 */ VTT_LSB_EXACT
	);


		bool ok = FB_CompareZoneSearch(
			/* search_step             */ search_step,

			/* searchBegin             */ searchBegin, 
			/* searchBegin                static_cast<int>(-0.6 / CMP_TH_REF_VAL_LSB), */

			/* searchBegin             */ searchEnd,
			/* searchEnd                  static_cast<int>( 3.0 / CMP_TH_REF_VAL_LSB), */

			/* searchResult            */ FBC_ValuesSingleType);

#if FB_CMP_APP_DEBUG_MAIN
std::cout << "\tFBC SRCH: GX1_TCal_FB_CompareSearch: size of FBC_ValuesSingleType= " << FBC_ValuesSingleType.GetSize() << std::endl;
#endif
		Error |= !ok;
#if FB_CMP_APP_DEBUG_MAIN
std::cout << "Error= " << Error << std::endl;
std::cout << "\tFBC SRCH: FBC type= " << iTypeFBC_Cal << std::endl;
std::cout << "\tFBC SRCH: raw FBC cal values: " <<  FBC_ValuesSingleType << std::endl;
#endif
		if (ok) {
			FBC_ValuesSingleType -= VTT_OFFSET_EXACT;  // Generic search already multiplies by the LSB
#if FB_CMP_APP_DEBUG_MAIN
std::cout << "\tFBC SRCH: corrected FBC cal values: " <<  FBC_ValuesSingleType << std::endl;
#endif
 int aSliceIdx=0; // Simultaneously iterate through the search results and pinIter for just one slice
			int iNode(0);
      int slotIdx(0);
			//loop on every slot and then every node in that slot and write the calibrated levels
			for (SlotIPinMLMap::iterator slotItr = slotPinGrpBySlot.begin(); slotItr!= slotPinGrpBySlot.end(); ++slotItr, ++slotIdx ) {
						// Get slot number.
						int theSlot = (*slotItr).first;

			// Iterate through the iPins with an FB node slice, incrementing the node index, iNode, as we go.
			// For each position on the slice, write only those 16 channels corresponding to the current node.
			// All power to the iPins !!
        for (utl_IPinMLIter pinIter ((*slotItr).second.Begin()); !pinIter.End(); ++pinIter, ++aSliceIdx) {
              int chan = (*pinIter).GetBoardChannel();
              iNode = (chan/16) + (12*slotIdx); // there are 12 nodes per slot and max of 40 slots 
              FBC_Values[iTypeFBC_Cal][iNode] = FBC_ValuesSingleType[aSliceIdx];
#if FB_CMP_APP_DEBUG_MAIN
std::cout << "\tFBC SRCH: GX1_TCal_FB_CompareSearch: iNode= " << iNode
				<< " , FBC_Values[iTypeFBC_Cal][iNode]= " << FBC_Values[iTypeFBC_Cal][iNode]
				<< std::endl;
#endif
#if FB_CMP_VERIFY
				std::cout << "NOTE: Finger Board Compare Levels Calibration enabled for scope verification.  Use break points." << std::endl;
				// Convert the floating point value back to binary.
				int VttLvl = (int)( ( FBC_Values[iTypeFBC_Cal][iNode] + VTT_OFFSET_EXACT )/ VTT_LSB_EXACT);

				// Now write only those 16 channels, theNodeIPins, corresponding to the current node.

				// Second, iterate over all the 16-wide partitions in iPins as referenced by theSlice.
				for (utl_IPinMLIter pinIter (theSlice.Begin()); !pinIter.End(); ++pinIter){
					int theSlot = (*pinIter).GetBoardSlot();
					int theChan = (*pinIter).GetBoardChannel();
#if FB_CMP_APP_DEBUG_MAIN
std::cout << "the slot=" << theSlot << ", the reference channel= " << theChan;
#endif
					// Get the index of the parition from the partition map
					// by calling the helper routine in GX1_TCal_Support.cpp:
					int iPart = getPartitionPins(partitionPinGrpByNodeMap, pinIter);
					// And fetch that partition:
					utl_IPinML thatPartition = partitionPinGrpByNodeMap[iPart];
#if FB_CMP_APP_DEBUG_MAIN
std::cout << ", the partition index= " << iPart << ", channels= ";
#endif
#if 0
					// Now iterate on all the pins in that partition.
					for (utl_IPinMLIter pinPartIter (thatPartition.Begin()); !pinPartIter.End(); ++pinPartIter){
						int aChan = (*pinPartIter).GetBoardChannel();
#if FB_CMP_APP_DEBUG_MAIN
std::cout << ", " << aChan << endl;
#endif
					}
#else
#if FB_CMP_APP_DEBUG_MAIN
std::cout << endl;
#endif
					// Now write the blinkin' Vtt levels to that blessed pin partition.
					// When running this code for FB_CMP_VERIFY, use the ensuing data log with
					// 		break-points to check the levels with a scope.
					using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat digital registers.
					DcvUtils::RegWrite(thatPartition, VTERM_REF, VttLvl, VERBOSE_IO);
					// Note: For scope verification here, there's no need to write Vih and Vil.
#endif
				}
#endif // FB_CMP_VERIFY
				
				// Data log a record of the level calibration measurement made.
				std::string dLogOMsg;

				double ExpVttLvl;
				switch(iTypeFBC_Cal) {
					case(HS_1_5V):
						ExpVttLvl = 1.5 / 2.0;
						dLogOMsg = "Vtt at 0.75";
						FB_CMP_TEST_ID = TEST_ID_FBC_CAL + HS_1_5V;
						break;
					case(HS_3_0V):
						dLogOMsg = "Vtt at 1.5";
						ExpVttLvl = 3.0 / 2.0;
						FB_CMP_TEST_ID = TEST_ID_FBC_CAL + HS_3_0V;
						break;
				}
				double HiLimit = ExpVttLvl + LimitsAdjustHi;
				double LoLimit = ExpVttLvl + LimitsAdjustLo;
				bool ok = GenericDlog::DLog(FB_CMP_TEST_ID, theSlot, chan, FBC_ValuesSingleType[aSliceIdx], ExpVttLvl, LoLimit, HiLimit,
						// actual, expect, lower, upper
					DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT, dLogOMsg.c_str());
				// Before returning, return Actual - Target where:
				//		Actual == FBC_ValuesSingleType[aSliceIdx] == FBC_Values[iTypeFBC_Cal][iNode]
				//		Target == ExpVttLvl
				// In the actual Drive Alignment, these must be added as an adjust to not only Vtt, but also Vih and Vil
				// on each channel per Type FBC Cal and the particular FB node within which it
				// resides as has been done above for FB_CMP_VERIFY.
				FBC_Values[iTypeFBC_Cal][iNode] -= ExpVttLvl;

#if FB_CMP_APP_DEBUG_MAIN
std::cout << "iTypeFBC_Cal= " << iTypeFBC_Cal
		  << ", iNode= " << iNode
		  << ", FBC_Values= " << FBC_Values[iTypeFBC_Cal][iNode] << std::endl;
std::cout << "Error= " << Error << " ,ok= " << ok;
#endif
				Error |= !ok;
#if FB_CMP_APP_DEBUG_MAIN
std::cout << " ,Error= " << Error << std::endl;
#endif
				} // for pinIter (theSlicesIpins
      } // for SlotIPinMLMap::iterator slotItr
			} // if (ok)
    else{
      int aSliceIdx=0; // Simultaneously iterate through the search results and pinIter for just one slice
			//int iNode(0);
      int slotIdx(0);
			//loop on every slot and then every node in that slot and write the calibrated levels
			for (SlotIPinMLMap::iterator slotItr = slotPinGrpBySlot.begin(); slotItr!= slotPinGrpBySlot.end(); ++slotItr, ++slotIdx ) {
        // Get slot number.
        int theSlot = (*slotItr).first;
        
        // Iterate through the iPins with an FB node slice, incrementing the node index, iNode, as we go.
        // For each position on the slice, write only those 16 channels corresponding to the current node.
        // All power to the iPins !!
        for (utl_IPinMLIter pinIter ((*slotItr).second.Begin()); !pinIter.End(); ++pinIter, ++aSliceIdx) {
          int chan = (*pinIter).GetBoardChannel();
          //iNode = (chan/16) + (12*slotIdx); // there are 12 nodes per slot and max of 40 slots 
 
          GenericDlog::DLog(FB_CMP_TEST_ID, theSlot, chan, 0.0, 1.5, 1.5 + LimitsAdjustLo, 1.5 + LimitsAdjustHi,
                            // actual, expect, lower, upper
                            DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT, " Failed to make a measurement. Vtt at 1.5");
          
        }//for (utl_IPinMLIter pinIter ((*slotItr)
      }	//for (SlotIPinMLMap::iterator slotItr 
    } // else if(Ok)


	        // turn on Low this grp of pins by setting the drive to off low
				// Get the index of the parition from the partition map
				// by calling the helper routine in GX1_TCal_Support.cpp:
          for (utl_IPinMLIter pinIter (theSlicesIpins.Begin()); !pinIter.End(); ++pinIter){
            int iPart = getPartitionPins(partitionPinGrpByNodeMap, pinIter);
            // And fetch that partition:
            utl_IPinML thatPartIPinML = partitionPinGrpByNodeMap[iPart];
            PinML thatPartIPinM = UTL_GetPinMLFromPgid(thatPartIPinML.GetPgid());
           DIGITAL.SetDriveMode(thatPartIPinM,DIGITAL_DRV_MODE_LOW );//turn LOW ON the pins	
          }
        
   }    //for (utl_IPinMLIter pinIter (theSlice.Begin())
		} // for iTypeFBC_Cal
	return Error;

}; // end GX1_TCal_FB_CompareSearch()
