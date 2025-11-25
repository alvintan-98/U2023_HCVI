/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : GX1_TCal_Support.cpp
// Purpose: GX1 Timing Calibration Support Routines
// History: 05/14/2013 Sam Kirk  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <cmath>
#include "GX1_TCal_Support.h"						// class definition - must be the first #include
#include "utl_PinML.h"								// creation of a singleton IPinMLs.
#include "UnisonDlog.h"								// for UnisonD/log::
#include "GX1_TCal_TestID_Registry.h"				// for GX1_TCal_Registry
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"	// Register address definitions
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/manager/ThreadInfo.h"		// needed for hardware context
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"

#include "config/phx_lbrd_mainstreet/GX1_TcalFB.h"	// for the GX1_TcalFB::startCounters()
													// and for GX1_TcalFB::readCounter()
#include "PHX_GX1_DriveSimVals.h" // for sim.


#define SUPPORT_DEBUG2			0

// TODO - Refactor the following into a common file.
#define TEST_ID_DEBUG			20000	// For debugging GX1_TCal_[Drive,Compare]Alignment.cpp
#define TEST_ID_BURST_DEBUG		30000	// For debugging GX1_TCal_[Drive,Compare]BurstTimingSearch.cpp
#define TEST_ID_SUPPORT_DEBUG	40000	// For debugging GX1_TCal_Support.cpp

using namespace LTXC;
using namespace UTL;						// for UnsignedS1D
using namespace Core;
using namespace DCV;						// for Dlog
using namespace DCV::GX1;					// for the support functions
using namespace PHX_GX1;					// general Phoenix registers
// using namespace LTXC::PHX_GX1::SEG1::PE;	// SPEAR registers

using namespace DCVAPI;		// for PinGroupFilter

using namespace UTL;

using LTXC::Cosmos::MicroSecDelay;         // for MicroSecDelay

/* For multiple, parallel board usage.
The use model for the register write routines is that of a consecutive, overlapped I/O
with a small preamble.

This is done in order to get the best possible thruput.  The scheme is:

		select_ddsclk_freq()		// The preamble [optional]

		set_ddsclk();   // for 1st board
		...				// for 2nd thru last-1 boards
		set_ddsclk();	// for last board

Other code may be interleaved between the above calls.
However, no use of DDSCLK (the AN9912 on the board) may be performed until
the above sequence completes.

The idea is that in a large number of boards, most of the initial instances of
set_ddsclk() will actually be complete by the time that last instance is even requested.

In this way only one wait is needed for all boards, rather than having a separate waits for all boards.

Note: there is NO need to perform a wait at the end of the above chain for a single board.
*/

namespace {
	static unsigned long long int FREQUENCY = 0x0BEBC2000000ULL;  // Default to 50 MHz
	int _ddsResetDly = 20000; 		// 20 msec
	bool _enableStepLog=false; // to enable stepsearch execution data.
  double _maskNoisePct=0;

}  // end of private namespace

namespace DCV {
namespace GX1 {

	// TODO
	// The following private code is taken nearly verbatim from REF[1] except for deletion of the REFerences from there.
	// This duplicate code needs dropped by moving the copy in REF[1].
	// See REF[1] for suggestions on how to arrange this.

	// Wait for bits in mdat to be at the correct state as defined by the value of isZero. Return true if desired state met
	// If more than one bit is set in mdat, then it waits for ALL bits to be at the correct state.
	// If timeout defined in hwc.usDelay occurs before the bits are at the desired state, then return false.

	bool waitFor(Core::HWContext &hwc, unsigned int &rdata, int func, unsigned int mdat, bool isZero) {
		Core::Register &reg(hwc.getRegister());
		bool tout(false);
		int trys(2);
		while(trys > 0) {
			rdata = reg.read(func);
			unsigned int ldat(mdat & ((isZero) ? rdata : ~rdata));
			if (ldat == 0) return true; // Wait condition met.
			if (!tout) {
				tout = hwc.usDelay().isDone(); // Assure we do 1 extra try after timeout.
				if (!tout) Cosmos::MicroSecDelay::wait(25); // Do a hard wait between polls.
			}
			else --trys;
		}
		return false; 			// Timeout.
	}
  /*  Note: The following is apparently an older, but simpler version of the above from the same source:

	bool waitFor(Core::HWContext &hwc, unsigned int &rdata, int func, unsigned int mdat, bool isZero) {
		Core::Register &reg(hwc.getRegister());
		bool tout(false);
		int trys(2);
		while(trys > 0) {
			rdata = reg.read(func);
		        unsigned int ldat(mdat & rdata);
			if ((ldat == 0) == isZero) return true; // Wait condition meet.
			if (!tout) {
				tout = hwc.usDelay().isDone(); // Assure we do 1 extra try after timeout.
				if (!tout) Cosmos::MicroSecDelay::wait(25); // Do a hard wait between polls.
			}
			else --trys;
		}
		return false; 			// Timeout.
	}
  */

	// Check the Busy flag in the AD99912 using a CPIQ-guaranteed 250 usec delay on one try.
	// A total of two attempts are made before giving up with a timeout error message.
	// In between each attempt a hard 25 usec CPU delay is performed.

	bool ddsWait(Core::HWContext &hwc) {
		Core::Register &reg(hwc.getRegister());
		using namespace LTXC::PHX_GX1::SEG1::STG;	// StgPat registers on the first segment
// unsigned int content = reg.read(DDSCSR);
// std::cout<<"**DDSCSR=0x"<<std::hex<<content<<std::endl;
		hwc.usDelay() |= reg.getTag(250).get();		// Use a 250us time-out delay
		unsigned int rdata(0);
	//	if (!waitFor(hwc, rdata, DDSCSR, (DDSCSR_BSYM_OFFSET), true)) {
		if (!waitFor(hwc, rdata, DDSCSR, (DDSCSR_BSYM), true)) {
			std::cout<<"**DDSCLK Busy error: DDSCSR=0x"<<std::hex<<rdata<<std::dec<<" (BSYM) "<<std::endl;
			return false;
		}
		hwc.usDelay() = 0; // Clear remaining timeout.
		return true;
	}

	// Check whether the access to the register DDSCSR is finished.
	// This routine is derived form ddsWait() above.
	// This routine also wait 250 usecs but doesn't check for Shifter Busy
	// because the intended action involves only the StgPat, not the DDS itself.

	// TODO There is probably a more general routine that could easily replace this one.
	// In that case, observe that the error message might not refer to the register by name.
	bool waitDDSCSR(Core::HWContext &hwc) {
		Core::Register &reg(hwc.getRegister());
		using namespace LTXC::PHX_GX1::SEG1::STG;	// StgPat registers on the first segment
		hwc.usDelay() |= reg.getTag(250).get();		// Use a 250us time-out delay
		// See if there was a time-out.
		if ( hwc.usDelay().isDone() ) {
			std::cout<<"**DDSCSR timeout!"<<std::endl;
			return false;
		}
		// Clear any remaining time.
		hwc.usDelay() = 0; // Clear remaining timeout.
		return true;
	}

bool select_ddsclk_freq( unsigned int freqHz, int verbose) {

//	Note:  verbose is ignored.

/* This routine selects the desired frequency given as Hz [Not MHz] as an exact integer
	The frequency is not set on the AD9912 until set_ddsclk() below is called.
	For the purposes of timing calibration:
	- The frequency is the same on all slots.
	- The phase adjustment, i.e., the Step parameter in set_ddsclk(), is changed far
	  more frequently than than the frequency is.  [No pun intended. ;-]
 */
	char dLogMsg[256];

// TODO - remove this after Drive Alignment is done.
#if 0
// Check whether the frequency is between 49,000,000 and 50,000,000 MHz, inclusive.

	if ( ( freqHz > 50000000UL ) || ( freqHz < 49000000UL ) ) {
		snprintf(dLogMsg, sizeof(dLogMsg),
			"ERROR: Selected frequency = % llu not between 49MHz and 50MHz, inclusive", freqHz);
        GenericDlog::DLogTestMessage(0, dLogMsg);
		return false;
	}

	/*  Calculations for 50 MHz and 49 MHz are:
	2 ^ 18 = 262144 * 50,000,000 Hz = 26214400000000. = 0x0BEBC2000000
	            ... * 49,000,000 Hz                   = 0x0BAEB9000000
	*/
#endif

	if (verbose) { std::cout << "Given frequency in dec= "   << std::dec<<setw(8) << freqHz << std::endl; };
	if (verbose) { std::cout << "Given frequency in hex= 0x" << std::hex<<setw(8)<<setfill('0') << freqHz << std::endl; };
	FREQUENCY = 262144ULL * (unsigned long long int) freqHz;
	if (verbose) { std::cout << "Frequency in the FTW= 0x" << std::hex<<setw(16)<<setfill('0') << FREQUENCY << std::endl; };

	return true;
}

bool set_ddsclk(int Slot, unsigned int Step, bool init, int verbose) {
/*

REFERENCES
[1] /vobs/idrivers/config/phx_gx1/GX1InitDDS.cpp

TODO - Merge this code with [1].

FUTURE ENHANCEMENT
We would like to do broadcast set_ddsclk() this over all slots in one call.
So we need a slot list rather than a single slot.
See Ben's code for how to do this:
public build:
location: /vobs/idrivers/support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.cpp
Ben's view:   bwhite_MPT_148056
location: /vobs/idrivers/support_lib/mp_digital/waveform_compiler_support/MP1SetPeriod.cpp
Given the slot, refer to the register on segment 1 of that slot.
So, consider an overloaded version of this routine that takes a SlotML of step values.
How do we define (or build up) such a list?  Do we use a SlotIPinMLMap to get a SlotMLMap?
*/
	unsigned int cntl_spec(0);
	unsigned int data(0);  // All int's are 32 bits.
	char dLogMsg[256];

	if (verbose) { std::cout << "set_ddsclk: slot=" << std::dec << Slot << std::endl; };

	// Check for a max value of 14 bits:  The upper 2 bit of the Step value must be zero.

	if ( 0xC000 & Step) {
		std::cout<<"**ERROR: DDSCLK Step size too large (not 14-bit): 0x"<<std::hex<<Step<<std::dec<<std::endl;
		return true;
	}

// Determine which on which bus the register resides.
// See also: MPT_RefClockTest::Execute() in mpt/check/MPT_RefClockTest.cpp
	Core::Instrument *instr(Core::TesterBus::InstrumentTable::
							getInstrumentTable()
							.getInstrument(Slot));	// <==Slot; instr==>
	Core::RegisterBus &regBus(instr->getRegisterBusByIndex(1));  // <===instr; 0,1,2,3 - we want <==1 for SEG1; regBus==>

	// Define the register context
	// See  MPT_RefClockTest::setRefClock()
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());  // hwc==>
	Core::Register &reg(hwc.getRegister());  // <==hwc; reg==>
	reg.setRegisterBus(regBus); // <== reg, regBus==>

	using namespace LTXC::PHX_GX1::SEG1::STG;  // StgPat registers on the first segment

	hwc.usDelay().wait(); // Assure all writes are done to segment 1 of the StgPat
if (init) {
	// 1. Temporarily select REFCLK50 as LJC input to SPEAR.
	// Ensures that there are no garbage clocks to the SPEAR while the DDSCLK is programmed.
	data = DDSCSR_EN_WE | ( 1 << DDSCSR_EN_OFFSET );
	if (verbose) { std::cout << "set_ddsclk: DDSCSR  w 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" LJC input = REFCLK50" << std::endl; };
	reg.write(DDSCSR, data);
	waitDDSCSR(hwc);

	// 2. Reset the DDS by pulsing the reset line.  (20 msec delay.)
	// (It doesn't need to be written back to zero because the AD9912 pulls it back down.)
	data = ( 1 << DDSCSR_RST_OFFSET );
	if (verbose) { std::cout << "set_ddsclk: DDSCSR  w 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" Reset DDS" << std::endl; };
	reg.write(DDSCSR, data);
	ddsWait(hwc);				// Wait for Shifter Busy.
	hwc.usDelay().wait(reg.getTag(_ddsResetDly).get());  // Wait for the soft reset to happen.
	// Note: This is just a fixed delay. There's no checking done here for this.

	// 3. Select the "main DDS" for as the LJC clock source.
	// Note: This is an awkward carry over from the THC register interface
	// and a vacuous (but necessary) option (at least for now).
	data = ( DDSINST_SEL_WE  | ( 1 << DDSINST_SEL_OFFSET ) );
	if (verbose) { std::cout << "set_ddsclk: DDSINST w 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" Select main DDS" << std::endl; };
	reg.write(DDSINST, data);
	ddsWait(hwc);				// Wait for Shifter Busy.

	/////////////// Now let's start talking the AD9912 itself /////////////////

	// Prepare to write-enable both the INST and RW fields.
	// Because we're writing, we'll specify all that right now.

	cntl_spec = ( (0 << DDSINST_RW_OFFSET) | DDSINST_INST_WE );
	// Note:  INST_WE enables *both* RW and INST.

	// 4. Set the serial port config for proper serial communication.

	if (verbose) { std::cout<<"set_ddsclk: DDSDAT0 w 0x09020099 Set serial port config"<<std::endl; };
	reg.write(DDSDAT0, 0x09020099);
	if (verbose) { std::cout<<"set_ddsclk: DDSDAT1 w 0x00000000 Set serial port config"<<std::endl; };
	reg.write(DDSDAT1, 0x00000000);
	data = ( cntl_spec | (0x10 << DDSINST_INST_OFFSET ) );
	if (verbose) { std::cout << "set_ddsclk: DDSINST w 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" Set serial port config" << std::endl; };
	reg.write(DDSINST, data );
	ddsWait(hwc);				// Wait for Shifter Busy.

	// 5. Power down unused sections of logic.

	if (verbose) { std::cout<<"set_ddsclk: DDSDAT0 w 0x00000090 Power down unused sections" << std::endl; };
	reg.write(DDSDAT0, 0x00000090);
	if (verbose) { std::cout<<"set_ddsclk: DDSDAT1 w 0x00000000 Power down unused sections" << std::endl; };
	reg.write(DDSDAT1, 0x00000000);
	data = ( cntl_spec | ( 0x11 << DDSINST_INST_OFFSET ) );
	if (verbose) { std::cout << "set_ddsclk: DDSINST w 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" Power down unused sections" << std::endl; };
	reg.write(DDSINST, data );
	ddsWait(hwc);				// Wait for Shifter Busy.
} // if (init)
	// Set the phase offset and frequency.  Assume that all other registers are set.

	// First setup DDSDAT0 and DDSDAT1 with the pre-selected clock rate and the 14-bit phase offset.

	// Create a long long (64-bit) unsigned int and format it as per spec.

	// Set the phase offset (DDSCLK strobe) as given by the Step value.
    unsigned long long int FTW = Step;
	if (verbose) { std::cout << "set_ddsclk:  given step value in FTW= " << std::hex<<setw(16)<<setfill('0') << FTW << std::endl; };

	// Invert the given Step phase for the desired, actual phase because of the DDSCLK.
	// This is that we search the given drive edge on the FB in increasing time rather than backwards.
	FTW =  ( (unsigned long long int) 0x4000 ) - FTW;
	FTW &= 0x3FFF;  // for the zero case
	if (verbose) { std::cout << "set_ddsclk: actual step value in FTW= " << std::hex<<setw(16)<<setfill('0') << FTW << std::endl; };

	FTW <<= (6 * 8);  // Shift it to the upper word of the 8 byte FTW.

	FTW += FREQUENCY; // Add frequency to the lower part of the 8-byte FTW.

	// Divide the FTW into its lower and upper 32-bit word portions.
	unsigned int FTW_lo = (unsigned int)   FTW;
	unsigned int FTW_hi = (unsigned int) ( FTW  >> 32 );
	if (verbose) { std::cout << "set_ddsclk: Complete FTW=      " << std::hex<<setw(16)<<setfill('0') << FTW << std::endl; };

	// 6. Set the frequency tuning word to the software default value  (8-byte xfr)
	// (value = 2^18 * frequency in Hertz [not MHz]; also: not 2^19 as published in StgPat)

	if (verbose) { std::cout << "set_ddsclk: DDSDAT1 w 0x"<<std::hex<<setw(8)<<setfill('0')
		<< FTW_hi << ". Set upper part of FTW" << std::endl; };
	reg.write(DDSDAT1, FTW_hi);
	if (verbose) { std::cout << "set_ddsclk: DDSDAT0 w 0x"<<std::hex<<setw(8)<<setfill('0')
		<< FTW_lo << ". Set lower part of FTW" << std::endl; };
	reg.write(DDSDAT0, FTW_lo);
	data = ( cntl_spec | ( 0x14 << DDSINST_INST_OFFSET ) );
	if (verbose) { std::cout << "set_ddsclk: DDSINST w 0x"<<std::hex<<setw(8)<<setfill('0')
		<<data   <<". Prepare for write." << std::endl; };
	reg.write(DDSINST, data );
	ddsWait(hwc);				// Wait for Shifter Busy.
	// Note:  DDSDAT<0:1> do not have have _WE.

if (init) {
	data = reg.read(DDSCSR);
	if (verbose) { std::cout << "set_ddsclk: DDSCSR  r 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" LJC input = DDSCLK" << std::endl; };
}
	// Note: There are *no* derived clock signals (by way of dividers) that feed into the
	// other circuits (such as FPGAs) on the GX1 (as there are on the MP1).

#if 0
	if (verbose) {    // Again see  MPT_RefClockTest::setRefClock()
        snprintf(dLogMsg, sizeof(dLogMsg), "Slot = %3d, Step = 0x%04X, Freq = 0x%012llX, FTW_hi = 0x%08X, FTW_lo = 0x%08X",
											Slot, Step, FREQUENCY, FTW_hi, FTW_lo);
        GenericDlog::DLogTestMessage(0, dLogMsg);
		// This is just a debug message.  There is no channel number.
		// So, the Test ID, Channel will NOT print along with the message.
		// Nor will the Actual, Target, and Lower and Upper test limits.
	}
#endif

std::cout << std::dec;

	return false;
}

void WaitForTaggedDelay(Core::HWContext & hwc, bool ClearTO ) {
	// Note: hwc can't be a const.
	// Wait for all segments to complete before return.
	hwc.usDelay().wait();
	if (ClearTO) {
		hwc.usDelay() = 0;
	}
}

bool CheckForTaggedTO(Core::HWContext & hwc ) {
	// Note: hwc can't be a const.
	if (hwc.usDelay().isDone()) return( true );
	return (false);
}


	// GX1_TCal_CheckForTCalFBs() - returns true if all GX1s have an FB.
	// Note: This is *always* true in simulation.
	// TODO - If turning OFF, then the routine need only turn the power OFF w/o checking for the FB's	presence.
	bool GX1_TCal_CheckForTCalFBs(const utl_IPinML &theSlice, bool ON) {
		bool Error(false);

		// Iterate through each board represented in the pin list.
		// Translate utl_IPinML to Core::Resource
		const Core::Resource groupRsrc(theSlice.GetFilteredTesterBusResource());

		// Define HWContext and register once, before writing to registers.
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::Register &reg(hwc.getRegister());
    for(Core::SlotRsrcIter sltItr(groupRsrc); !sltItr.atEnd(); ++sltItr){
      int theSlot = (*sltItr).getSlotId();
      
			// First turn on the power to the FB from the Stinger instrument.
			// This turns on power only to the Comparator.
			// All other components of the finger board are powered separately from the Mainstreet.

			// Get the register resource
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(theSlot));
			Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
			reg.setRegisterBus(regBus);
			using namespace LTXC::PHX_GX1::SEG1::STG;  // StgPat registers on the first segment
			// We don't a need a read/modify write here because there are separate WE bits.
			unsigned int data(0);
			if (ON) {
				data = (1 << RLYCTRL1_R27_OFFSET) | RLYCTRL1_R27_WE | RLYCTRL1_DIRTY;
			} else {
				data = (0 << RLYCTRL1_R27_OFFSET) | RLYCTRL1_R27_WE | RLYCTRL1_DIRTY;
			}
			reg.write(RLYCTRL1, data);
			// Do a read, then start a timer to give the shifter enough time to finish.
			data = reg.read(RLYCTRL1);
			// TODO: Use a tagged delay.
			MicroSecDelay::wait(10000); // 3/12/2014 - Howard says to wait 10 msec

			//	See if there's a an FB on that slot-indexed resource
			char dLogMsg[256];
			snprintf(dLogMsg, sizeof(dLogMsg), "GX1_TCal_CheckForTCalFBs: Checking slot: %2d for an FB", theSlot);
			GenericDlog::DLogTestMessage(0, dLogMsg);
			GX1_TcalFB *FBptr;
			FBptr = GX1_TcalFB::instance(theSlot);
			if (FBptr == 0) {
				std::cout << "FATAL ERROR: The GX1 instrument in slot " << theSlot << " has no Timing Cal Finger Board." << std::endl;
				Error = true;
			} else {
        Core::HWContext::ResourcePusher pushit(hwc, *sltItr);
				// Set the reference level on the DAC to 2.5V.
				GX1_TcalFB::instance(theSlot)-> setDAC_ReferenceLevel(hwc);
					// TODO - seems odd to have both a slot and a hwc parameter...
			}
		}
		return(Error);
}


bool GX1_LoadTimingCal(const utl_IPinML& iPins,
			LTXC::PHX_GX1::GX1CalApplicator::GX1_CAL_DCV_MODES typeFactor,
			bool defaultValues, bool defaultPowerModeAndLevels)
{
	// Global setup for Timing Cal loading.
	double master_clock =50e6;
	Core::TesterBusIf().setMasterClockFreq(master_clock, static_cast<int64_t>(0));

	if (defaultPowerModeAndLevels == true) {
		// Set default conditions: power mode and levels
		// Otherwise, the user is reponsible for the desired power mode and exact levels.
		PinML allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

		// NOTE: Set the Power Mode first, and *then* levels.
		DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");

		DIGITAL.SetVil(allTCalPins, 0.0);
		DIGITAL.SetVih(allTCalPins, 3.0);
		DIGITAL.SetVref(allTCalPins, 1.5);
	}

	GXModesCache *calCache(GXModesCache::instance());

	// Convert iPins into hwc resources to interface correctly to the Timing Cal Applicator in gx1_digital_support
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
    //	    std::cout<<"GX1_LoadTimingCal - creating hdw resources for slot = " <<  (*slotItr).getSlotId() << std::endl;

	calCache -> DCV_Update(hwc, typeFactor, defaultValues);
		// Call the Timing Cal Applicator method to load Timing Cal into hardware.
	DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  //For SMC+ status
	}

//	TODO return ???
	return true;
}


bool GX1_TCal_startCounters(const utl_IPinML &theSlice, const unsigned int terminalCount)
{
#if SUPPORT_DEBUG2
#endif

	bool Error(false);

	if (LTXC::Core::TesterBusIf().isSimMode()) // Make it return true in sim to continue with the test.
		return Error;

	// Get resources - This local hwc is slot-oriented, specific to FBs
	Core::HWContext &	hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	const Core::Resource rsrc(theSlice.GetFilteredTesterBusResource());
	// Get the resources for the PinML.

#if SUPPORT_DEBUG2
std::cout << std::endl << std::endl << "\tSUPPORT: ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
std::cout << "\tSUPPORT: startCounters: Iterating on SLOTS to start counters on each..." << std::endl;
#endif


  for (SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
  {
    HWContext::ResourcePusher pushit(hwc,*slotItr );
		// Get the slot number a number of channels per that slot.
    int theSlot   = slotItr.getSlotId();
#if SUPPORT_DEBUG2
std::cout << "\tSUPPORT: startCounters: THE SLOT: " << theSlot << std::endl;
#endif
// Cosmos::CpuTickTime start_startCounters;

		int status = GX1_TcalFB::instance(theSlot)->startCounters(hwc);

    //	double delta_startCounters(Cosmos::CpuTickTime().time(start_startCounters));
    //	std::cout<<"  startCounters1 Time is: "<< Cosmos::SecondsValue(delta_startCounters)<<std::endl;
		if (status == false){
#if SUPPORT_DEBUG2
std::cout << "\tSUPPORT: startCounters: ERROR: counters not started FB::startCounters" << std::endl;
#endif
		Error |= true;
		}
#if SUPPORT_DEBUG2
std::cout << "\tSUPPORT: startCounters..." << std::endl;
#endif
		// The wait is  200nS *(1/1000) * Num of cnts. 
		double waitMult = terminalCount/1000;
		MicroSecDelay::wait(DELAY_VAL_startFbCntr * waitMult);
			// TODO - Remove when the status-poller (tagged waits) with FB (above) check out.
		}

	return Error;
}

// GX1_TCal_readCounters() - reads all the fail counters on the FBs belonging to channels on theSlice
void GX1_TCal_readCounters(const utl_IPinML &theSlice, const bool edgePolarity, UTL::UnsignedS1D &failCounts, const unsigned int terminalCount, int idxDly /*tracking the idx dly*/)
{
#if SUPPORT_DEBUG2
std::cout << "\tSUPPORT: readCounters..." << std::endl;
#endif
	// Converts the iPinML slice, theSlice, to hwc, a Core::HWContext
	// that represents all the finger boards (NOT channels; and ALL FB's not just one) attached to the current slice.
	// It uses the readCounters FB method to get the counter values
	// and then converts the vector of unsigned shorts, counterValues, to a UTL::UnsignedS1D, failCounts

	// For now (11/25/2013), see /vobs/diags/instruments/mpt/calMPT_DriveAlign.cpp in lmullen_MPT_1457757.

	// To apply readCounters from the FB object:
	// Get the resources
	// Size the fail counts
	// For each slot do:
	//		Call readCounters with correct FB, slot-indexed resource
	// 		Store the fail counts into the callers argument, failCounters,
	// 		converting the unsigned shorts to UnsignedS1D.

	// Get resources - This local hwc is slot-oriented, specific to FBs
	Core::HWContext	hwc;
	const Core::Resource rsrc(theSlice.GetFilteredTesterBusResource());

	// Size the fail counts
	unsigned int nPins = theSlice.GetNumSRecs();
		// number of pins for the entire slice (goes across all slots (all FBs))
	failCounts.Resize(nPins, SV_CONTENT_LOSE);

	int chanIdx(0);		// channel index for storing fail counts into failCounts
  for (SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
  {
    HWContext::ResourcePusher pushit(hwc,*slotItr );
		// Get the slot number a number of channels per that slot.
    int theSlot   = slotItr.getSlotId();

    RsrcItemIter rItr(*slotItr);
		// Typically this is 12.
		// == number of fail counters from this FB's read.
		//	There might have been a bad channel that requires an entire node to be
		//	dropped.  So, the number of channels per slot could be less than 12 !
		//	Call readCounters with correct FB, slot-indexed resource
		//	std::vector<unsigned int> counterValues;
		// TODO - at least for now, we'll just fix this at 12 as a standard C vector.
		// This routine will re-size counterValues.
		std::vector<short unsigned int> counterValues;
    bool readStatus=true;
		if (LTXC::Core::TesterBusIf().isSimMode()) {
      counterValues.resize(12, 0);
      //loop on all resources:
      for (; !rItr.atEnd(); ++rItr)
      {
        int chNum   = rItr.getInstrRelativeId();
						int port=chNum/16;
						counterValues[port]=getSimValsFromIdx(idxDly/*requestedIdx*/, chNum, edgePolarity /*isDirectionHi*/); // sim value
				}
		}
		else{
         readStatus= GX1_TcalFB::instance(theSlot)->readCounters(hwc, counterValues);
		}
		if (_enableStepLog){
		for (RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
				int chNum= rItr.getInstrRelativeId();
				int port=chNum/16;
				cout<<"readCounters: slot= "<<theSlot<<" chNum= "<<chNum<< " edgePolarity= "<<edgePolarity <<" Dly= " <<idxDly<<" Cntr= "<< counterValues[port]<<endl;
		}
		}

    if (!readStatus)
      GenericDlog::DLogFailMessage(theSlot, 0, 1136, " Read Counters Error ", "");
      

		// Store the fail counts into the callers argument, failCounters
		// converting the unsigned shorts to UnsignedS1D.
		for (RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
				int chNum= rItr.getInstrRelativeId();
				int port=chNum/16;

// The counter read should not be higher than the terminal count.
 if (counterValues[port] > terminalCount){
   int slot = rItr.getSlotId();
   std::ostringstream logMsg;
   logMsg << " Count value is bigger than the terminal count. Counter read= "<<counterValues[port]  <<" terminalCount = "<<terminalCount;
   GenericDlog::DLogFailMessage(slot, chNum, 1137, " Read Counter Error ", logMsg.str().c_str());
 }

 // Reject the low duty cycle generated by 625khz noise bursts.
 if (counterValues[port] <= (terminalCount * (0.01 * _maskNoisePct))) //if the count is 4% or less then set to 0
     counterValues[port] = 0;
 else if (counterValues[port] >= (terminalCount * (1-(0.01 * _maskNoisePct)))) //if the count is 96% or more then set to max
     counterValues[port] = terminalCount;
   

			if (edgePolarity == false) { // rising edge
				// Invert the fail counts for a rising edge.
				failCounts[chanIdx++] = terminalCount - counterValues[port];
			} else {					// falling edge
				failCounts[chanIdx++] = counterValues[port];
			// Don't invert the fail count for falling edge.
			}
		}
	}
#if SUPPORT_DEBUG2
std::cout << "\tSUPPORT: readCounters: FAIL COUNTS: " << std::dec << failCounts << std::endl;
#endif
}


bool GX1_TCal_setComparatorLevel(const utl_IPinML &theSlice, const double voltage)
{
#if SUPPORT_DEBUG2
std::cout << "\tSUPPORT: GX1_TCal_setComparatorLevel..." << std::endl;
std::cout << "\tSUPPORT: GX1_TCal_setComparatorLevel: voltage level: " << voltage << std::endl;
#endif
	bool Error(false);

	if (LTXC::Core::TesterBusIf().isSimMode()) // Make it return pass (no error) in sim to continue with the test.
		return Error;

	// Get resources - This local hwc is slot-oriented, specific to FBs
	Core::HWContext	hwc;
	const Core::Resource rsrc(theSlice.GetFilteredTesterBusResource());
	// Get the resources for the PinML.
	Core::HWContext::ResourcePusher myPush(hwc, rsrc);

	// Filter the given pins by slot by creating a slot filter based on theSlice.
	PinGroupFilter filtGrpBySlot(theSlice, 1);  // <==1; filtGrpBy Slot==>
		//	A filter (map) of the pins by slot == slotFilter
	SlotIPinMLMap  slotPinGrpBySlot(filtGrpBySlot.SlotPinMLGroupMap());
		// <==FiltGrpBySlot; slotPinGrpBySlot==>
		// Map the attributes for all those pins  == attrOfPinsBySlot

  for(Core::SlotRsrcIter sltItr(rsrc); !sltItr.atEnd(); ++sltItr){
    int theSlot = (*sltItr).getSlotId();
    
    // Get the resources for the PinML.
    Core::HWContext::ResourcePusher myPush(hwc, *sltItr);
    
		//	Call setComparatorLevel with correct FB, slot-indexed resource
    Error |= GX1_TcalFB::instance(theSlot)->setComparatorLevel(hwc, voltage);
	}
	return Error;
}

// getPartitionPins() - Return the index of in the given partition, partitionPinGrpByNodeMap,
// of the pin whose given PinSRec, pinIterReq, belongs to that partition.
int  getPartitionPins (PartitionIPinMLMap partitionPinGrpByNodeMap, utl_IPinMLIter pinIterReq){

	int slotReq = (*pinIterReq).GetBoardSlot();
	int channelReq = (*pinIterReq).GetBoardChannel();
//	cout << "getPartitionPins: slotReq= " << slotReq << ", channelReq= " << channelReq << endl;

	PartitionIPinMLMap::iterator partitionItr;
	for (partitionItr = partitionPinGrpByNodeMap.begin(); partitionItr!= partitionPinGrpByNodeMap.end(); partitionItr++ ) {
		int thisPartition = (*partitionItr).first; // partition number of this group
// cout << "getPartitionPins: thisPartition= " << thisPartition << endl;
		utl_IPinML ThisPartitionPinMl =((*partitionItr).second); // this contains all the pins for this partition
		//this will iterate on all the pins in this partition.
		for (utl_IPinMLIter pinIter (ThisPartitionPinMl.Begin()); !pinIter.End(); ++pinIter){

			// TODO - HACK until Adel finds out how to compare pinSrec is equal
			int slot = (*pinIter).GetBoardSlot();
			int channel = (*pinIter).GetBoardChannel();
//	cout << "getPartitionPins: slot =" << slot << ", channel= " << channel << endl;
			if ((slot == slotReq) && (channel==channelReq)){
//	cout << "getPartitionPins: slot =" << slot << ", channel= " << channel << endl;
				return thisPartition; // found it. it is in this partition
			}
		}
	}
	return -1; // error
}


void GX1_TCal_Calculate_HyperVttLevels(
	double Vih,         double Vil,     double Vtt,     double Voh_and_Vol,
	double &theVih, double &theVil, double &theVtt, double &theVoh_and_Vol ) {

	theVih = 2.0 * Vih;
	theVil = 2.0 * Vil;
	theVtt = 2.0 * Vtt;
	theVoh_and_Vol = 2.0 * Voh_and_Vol;
	if ( (theVih - theVil) > 5.0 ) {  // 5.5 V is the hard limit.
		theVih += -0.5;
		theVil += -0.5;
		theVtt += -0.5;
		theVoh_and_Vol += -0.5;
	}
}

void GX1_TCalSupport_SetupChars( bool enableStepLog, double maskNoisePct){
  _enableStepLog = enableStepLog;
  _maskNoisePct=  maskNoisePct;
}

}; // end namespace DCV::GX1
}; // end namespace DCV
