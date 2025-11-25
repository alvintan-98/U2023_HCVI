#pragma once

/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "support_lib/gx_digital/cal_support/GXModesCache.h"	// for Timing Cal Applicator
#include "dev/PinGroupFilter.h"									// PinGroupFilter; PinML filters

// Forward declarations of classes and typedefs used in this header file.  The
// idea is to avoid dependencies on other header files whenever possible.

#define DELAY_VAL				1000*3	// 1 msecs
#define DELAY_VAL_ddsClk		100		// 100 uSecs. Howard suggest using 100uS DDS settling time.
#define DELAY_VAL_startPat		1000	// 1.0 mSecs
#define DELAY_VAL_startFbCntr	200		// 200 uSecs. 200nS *1000cnts= 200uS
#define DELAY_VAL_clearFlg		500 		// 500 uSecs

// There are 16,383 fine steps:
#define N_DDSCLK_FINE_STEPS 	0x3fff

										// Test ID's have an offset of 0..3
#define TEST_ID_ERROR			10000	// Errors - not limit check failures
										//		always followed by an immediate cessation of this task with return DIAGSTATUS_FAIL
#define TEST_ID_DEBUG			20000	// For debugging GX1_TCal_[Drive,Compare]Alignment.cpp
#define TEST_ID_BURST_DEBUG		30000	// For debugging GX1_TCal_[Drive,Compare]BurstTimingSearch.cpp
#define TEST_ID_SUPPORT_DEBUG	40000	// For debugging GX1_TCal_Support.cpp

#define TEST_ID_LINEAR			40000	// For checking the linear errors spread.

#define GX1_N_CHANS_PER_SPEAR  (int) 8	// == number of slices per Spear
#define GX1_N_CHANS_PER_FBNODE  (int) 16	// == number of slices per FB
#define GX1_N_NODES_PER_FB		(int) 12	// == slice width per board
#define GX1_N_CHANS_PER_BRD     (int) 192	// chans per board
#define GX1_MAX_N_BRDS		    (int) 64	// max number of boards per system
#define TERM_COUNT 1000


class utl_IPinML;

namespace UTL {}

namespace LTXC {
	namespace Core {
		class HWContext;
	}
}

namespace DCV {
namespace GX1 {

// DESCRIPTION:
// select_ddsclk_freq - set the frequency for the DDSCLK.
// Note: This routine has no effect upon the DDSCLK until setddsclk() is called.
// Assumes that the same frequency is used on the DDSCLKs on all GX1's.
// PARAMETERS:
// freqHz - the frequency in Hz expressed as a long, unsigned int.
// - verbose - useful debug messages
bool select_ddsclk_freq( unsigned int freqHz, int verbose=0);

// DESCRIPTION:
// setddsclk - set the phase offset in the DDSCLK specified by Step.
// Must be preceded by a call to select_ddsclk_freq.
// PARAMETERS:
// - Slot - the slot of the GX1 in which the DDSCLK resides.
// - Step - the incremental phase adjustment;  must between 0x0 and 0x3FFF, inc.
// - init - true if complete inialization of the DDSCLK is desired;
// 			false if only setting the phase offset step once the DDSCLK is initialized.
// - verbose - useful debug messages
bool set_ddsclk(int Slot, unsigned int Step, bool init, int verbose=0);

// The following routines are intended to be used after the invocation of any number
// of instances of RegWrite() and RegWriteVector() and/or any other writes each of which
// are followed by:
//		hwc.usDelay() |= reg.getTag(<Delay in usecs>).get();
// NOTE:
// If you need to create a hdw context, you can do so from the implicit thread running your process:
// 		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

// DESCRIPTION:
// WaitForTaggedDelay - Wait for completion of tagged delay in the given hardware context
// to assure that completion of the delays at the FPGA or board device has taken place.
// PARAMETERS:
// - hwc - your current hardware context
// - ClearTO - clears any remaining time-out. Done by default.
void WaitForTaggedDelay(LTXC::Core::HWContext & hwc, bool ClearTO = true);

// DESCRIPTION:
// CheckForTaggedTO - true is returned if a tagged time-out has occurred
bool CheckForTaggedTO(LTXC::Core::HWContext & hwc );

// DESCRIPTION:
// Print out the slot number and channels in the given iPinML with a label.
//
// EXAMPLE:
// theSlice:  Slot =19 chan = 12, 28, 44, 60, 76, 92, 108, 124,
// DESCRIPTION:
// GX1_TCal_CheckForTCalFBs - check for an FB on the slots associated with the given IPiML.
// Optionally turn the power from the GX1 instrument to the FB on or off.
// PARAMETERS:
// - theSlice - the given IPinML
// - ON - true to turn the power; false to turn the power off
bool GX1_TCal_CheckForTCalFBs(const utl_IPinML &theSlice, bool ON);

// GX1_LoadTimingCal - Load Timing Cal
// It is a support method for the methods in this class.
// It is also a support method for the Timing Cal tasks themselves (Span Adjust, Drive and Compare Alignment)
// in it is called:
// a. at the beginning of the task for that task's specific *default* values to be loaded into hardware and
// b. at the end of the task for that task's specific *real* values of each Timing Cal.
// (a) allows the Timing Cal task to start the calibration from a known place.
// (b) allows the Timing Cal task to load the values (from the Cal Container) that it has just
// calculated and stored (into the Cal Container) for any subsequent Timing Cal (or Verify Cal)
// task that may need them in the course of its job run.
//
// In all invocations it sets the timing cal register for the given mode and default status:
// 1. a master clock frequency of 50 MHz
// 2. a High Speed power mode
// 3. a swing of 3.0V based at 0.0V
// 4. a termination level of 1.5V (the middle of the swing's range)
//
// The user is reponsible for his desired power mode and exact levels.
//
// Parameters:
// - iPins - all channels whose timing cal is to be set
// - typeFactor - Select which kind of values for the Timing Cal Applicator to load:
// 		Span Adjustment, Drive Alignment, Compare Alignment values or all 3
// - DefaultCalValues: true == default values; false == really calibrated values
// - DefaultPowerModeAndLevels:
// 			true == default power mode (HS) and default levels: vil= 0.0V, vtt= 1.5V, vih= 3.0V
// 			false == the power mode (HS or HV) and the levels must set by the user
// 				prior to calling this method.
bool GX1_LoadTimingCal(const utl_IPinML& iPins,
			LTXC::PHX_GX1::GX1CalApplicator::GX1_CAL_DCV_MODES typeFactor,
			bool defaultCalValues, bool defaultPowerModeAndLevels);

// GX1_TCal_startCounters() - starts the fail counters on all FBs belonging to channel on theSlice
//			used by ExecuteStep()
bool GX1_TCal_startCounters(const utl_IPinML &theSlice, const unsigned int terminalCount);

// GX1_TCal_readCounters() - reads the fail counters on all FBs belonging to channels on theSlice
//			used by GetSampleCounts()
void GX1_TCal_readCounters(const utl_IPinML &theSlice, const bool edgePolarity, UTL::UnsignedS1D &failCounts, const unsigned int terminalCount, int idxDly /*tracking the idx dly*/);

//*************************************************************************
// GX1_TCal_setComparatorLevel()
//		sets *the* DAC level (i.e., *the* Comparator level) on all the FBs belonging to channels on theSlice
//		There is only one DAC (Comparator) level per FB and is shared by all 12 nodes per FB.
//
// Parameters
//   - theSlice     : pins associated with the FBs of interest
//   - voltage		: voltage level
// All parameters are const inputs.

bool GX1_TCal_setComparatorLevel(const utl_IPinML &theSlice, const double voltage);
//			used in GX1_TCal_DriveAlignment.cpp in GX1_TCal_FB_Comparator_Levels_Cal.cpp

//	The above three routines provide a translation layer between the needs of the generic search app
//	which are expressed as
//	- an input of iPinML (slices)..... for all three: startCounters, readCounters, setComparatorLevel
//	- a result of UnsignedS1D's....... only for for readCounters
//	and the support provided by the FB object in TX1_TcalFB.h
//	which are expressed as
//	- an input of a hardware context (a single FB) for all three counterpart suppporting routines
//	- a result of vector of shorts - for start and read
//
//	Other parameters such as:
//	- an input of a scalar double - for setComparatorLevel()
//	  representing the desired voltage level to be set on the FB comparator's ADC source
//	and
//	- an input of an unsigned int - for startCounters()
//	  representing the desired number of cycles over which the FB should perform the fail counting
//	are happily common to both this translation layer and the FB object.
//
//	The function names in this translation layer are the same as the methods in the supporting FB object.
//	So, this translation layer is essentially an overloaded version of the supporting FB object.
//

// getPartitionPins() - Return the index of in the given partition, partitionPinGrpByNodeMap,
// of the pin whose given PinSRec, pinIterReq, belongs to that partition.
// Returns a negative number, -1, if the partition is not found.
// Otherwise, a non-negative number is returned.
//
// For GX1 purposes, the given partition is defined in the application as 16 wide,
// i.e., 16 nodes per TCal Finger Board node.
// So, there can be as many as 16 different pin iterators that will return the same index
// for a given partition.
int  getPartitionPins(LTXC::DCVAPI::PartitionIPinMLMap partitionPinGrpByNodeMap, utl_IPinMLIter pinIterReq);

//	GX1_TCal_Calculate_HyperVttLevels
//	To use this routine when needed for TCal Verify purposes with Vtt:
//	1. Call this routine.
//	2. Set the levels to *the*Vih, *the*Vil etc.
//	3. Call the TCal Applicator
//	4. Set the levels again to Vih, Vil etc.
//	5. Proceed with the verification.
//	This is how you "lie" to the TCal Applicator for Vtt verification purposes.
	void GX1_TCal_Calculate_HyperVttLevels(
		double Vih,         double Vil,     double Vtt,     double Voh_and_Vol,
		double &theVih, double &theVil, double &theVtt, double &theVoh_and_Vol );

//*************************************************************************
// GX1_TCal_SetupChars()
//	setup the linearStep param for the searches
//
// Parameters
//   -   enableStepLog to enable step result searches.

void GX1_TCalSupport_SetupChars( bool enableStepLog, double maskNoisePct);


}; // end namespace DCV::GX1
}; // end namespace DCV

