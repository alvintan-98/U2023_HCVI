/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : GX1InitDSS.cpp
// Purpose: GX1 Initialization of the DDSCLK (AD9912)
// History: 05/16/2013 Sam Kirk  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1BoardSection.h" // 1st include to assure can compile standalone.
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"              // Register address definitions
#include "core/testerbus/hwaccess/HWContext.h"

#include <iomanip>                                              // for setfill()
#include "cosmlib/autolog/AutoLog.h"

// #include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
// #include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"

// #include "registers/PHX_GX1.h"

using namespace LTXC;
using namespace std;
using Phoenix::GX1Instr::GX1BrdHwSection;

namespace {
/*	TODO 
	These routines needs to be moved to a more globally accessible area instead of being in a private namespace:
	ddsWait() is unique to Stinger.
	waitFor() however is far more global if the number of tries (2) and the hard wait of 25 usecs between polls is acceptable.
	waitDDSCSR() can easily be replaced.  (See attached Note below.)
*/
	int _ddsResetDly = 20000; 		// 20 msec  

	// Wait for bits in mdat to be at the correct state as defined by the value of isZero. Return true if desired state met
	// If more than one bit is set in mdat, then it waits for ALL bits to be at the correct state.
	// If timeout defined in hwc.usDelay occurs before the bits are at the desired state, then return false.
	//
	// Copied exactly as is from REF [5].
	
	//	TODO
	//	The wait looping here is probably not done correctly *and* unncessarily convoluted.
	//	It should have a structure more like:  
	//		read; loop {check timeout; read}
	//	instead of:
	//		loop { read; check timout}
	//	Hopefully the fixed delay between tries can be dropped (as well as the looping?).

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
	// Copied from REF [5] with some simplification by reducing the number of busy flags from 3 to 1
	//	and a corresponding change to the error message.
	
	bool ddsWait(Core::HWContext &hwc) {
		Core::Register &reg(hwc.getRegister());
		using namespace LTXC::PHX_GX1::SEG1::STG;	// StgPat registers on the first segment
		hwc.usDelay() |= reg.getTag(250).get();		// Use a 250us time-out delay
		unsigned int rdata(0);
		if (!waitFor(hwc, rdata, DDSCSR, (DDSCSR_BSYM_OFFSET), true)) {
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
	
	static int verbose(0);
}

// Reset and initialize the GX1's DDS to its default state.
void GX1BrdHwSection::initDDS(Core::HWContext &hwc)
/*
PROCEDURE
	1. Temporarily select REFCLK50 as LJC input to SPEAR 
	(to avoid garbage to the SPEAR during this setup procedure).
	2. Reset the DDS by pulsing the reset line. (20 msec delay.)
	3. Select the "main DDS"" for as the LJC clock source.
	4. Set the serial port config for proper serial communication.
	5. Power down unused sections of logic.
	6. Set the frequency tuning word to the software default value  (8-byte xfr)
	   (value = 2^18 * frequency in Hertz [not MHz]; also: not 2^19 as published in StgPat)
	7. Now select DDSCLK as LJC input to SPEAR

This initialization routine does a thorough job of checking for time-outs and also checking
busy flags on the DDS.  All such errors are reported thru std::cout.

However, any such error does not cause the initialization flow to stop (nor does it cause
an exception of any kind to be thrown).

NOTE:  Because it was derived from THC [see below] it does not slice thru the DDS on all
GX1 on the test head.  I.e., it does only one DDS.  However, this seems to be appropriate
for the purposes of initialization at system startup.

REFERENCES
[1] StgPat, v0.17, Sec. 6.2.1 "STGPAT External Interface  Registers"
	http://pdeng.ltx.com/projects/Stinger/phase3/fpga/STGPAT_FS_DOCX.docx
[2] AD9912 Data Sheet
	http://www.analog.com/en/digital-to-analog-converters/direct-digital-synthesis-dds/ad9912/products/product.html
	or here:
	\\cafsrv2\Phoenix\Stinger\SW Development\Reference\Data_Sheets\AD9912.pdf
[3] Phoenix Test Head Control FPGA (THC)
	http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/FPGA/THCTL/thc_fpga_spec.pdf
	See especially Sec. 7.1.1 "Suggested DDS Software Model" wherein it talks about the AD9912.
	Ye ol' THCTL has both the AD9956 and the AD9912.  Much of the specification is only about the
	AD9956, so ignore it for Stinger purposes.
	==> This doc has the traditional rain dance !!
	3/17/2013 - Howard tried my extraction of it on the prototype with peek and poke and it worked!!
[4] /vobs/idrivers/config/phx_mp1/MP1Module.cpp :: MP1Module::initDDS
	This is the "evil twin" of initDDS() here
	because MP1 uses the AD9956, whereas GX1 uses the AD9912.
	They are similar, but considerably different in detail to essentially require very different code.
[5] /vobs/idrivers/config/phx_thctl/ThctlImaFabric.cpp :: resetDDS()
	See also the very important support routines: ddsWait() and waitFor() which are largely duplicated here.
	The resetDDS() there does both the AD9956 and the AD9912 
	and is the inspiration for iniDDS() here.

Note:  There is a version of the HSIO that uses the AD9912.
*/
{
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1BrdHwSection::initDDS begin"));
    unsigned int cntl_spec(0);
	unsigned int data(0);
	
	Core::Register &reg(hwc.getRegister());

	using namespace LTXC::PHX_GX1::SEG1::STG;  // StgPat registers on the first segment
	
	hwc.usDelay().wait(); // Assure all writes are done to segment 1 of the StgPat

	// 1. Temporarily select REFCLK50 as LJC input to SPEAR.
	// Ensures that there are no garbage clocks to the SPEAR while the DDSCLK is programmed.
	data = ( DDSCSR_EN_WE | ( 0 << DDSCSR_EN_OFFSET ) );
	if (verbose) { std::cout << "initDDS: DDSCSR  w 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" LJC input = REFCLK50" << std::endl; };
	reg.write(DDSCSR, data);
	waitDDSCSR(hwc);

	// 2. Reset the DDS by pulsing the reset line.  (20 msec delay.)
	// (It doesn't need to be written back to zero because the AD9912 pulls it back down.)
	data = ( 1 << DDSCSR_RST_OFFSET );
	if (verbose) { std::cout << "initDDS: DDSCSR  w 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" Reset DDS" << std::endl; };
	reg.write(DDSCSR, data);
	ddsWait(hwc);				// Wait for Shifter Busy.
	hwc.usDelay().wait(reg.getTag(_ddsResetDly).get());  // Wait for the soft reset to happen.
	// Note: This is just a fixed delay. There's no checking done here for this.
	
	// 3. Select the "main DDS" for as the LJC clock source.
	// Note: This is an awkward carry over from the THC register interface
	// and a vacuous (but necessary) option (at least for now).
	data = ( DDSINST_SEL_WE  | ( 1 << DDSINST_SEL_OFFSET ) );
	if (verbose) { std::cout << "initDDS: DDSINST w 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" Select main DDS" << std::endl; };
	reg.write(DDSINST, data);
	ddsWait(hwc);				// Wait for Shifter Busy.

	/////////////// Now let's start talking the AD9912 itself /////////////////

	// Prepare to write-enable both the INST and RW fields.
	// Because we're writing, we'll specify all that right now.

	cntl_spec = ( (0 << DDSINST_RW_OFFSET) | DDSINST_INST_WE );
	// Note:  INST_WE enables *both* RW and INST.
		
	// 4. Set the serial port config for proper serial communication.

	if (verbose) { std::cout<<"initDDS: DDSDAT0 w 0x09020099 Set serial port config"<<std::endl; };
	reg.write(DDSDAT0, 0x09020099);
	if (verbose) { std::cout<<"initDDS: DDSDAT1 w 0x00000000 Set serial port config"<<std::endl; };
	reg.write(DDSDAT1, 0x00000000);
	data = ( cntl_spec | (0x10 << DDSINST_INST_OFFSET ) );
	if (verbose) { std::cout << "initDDS: DDSINST w 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" Set serial port config" << std::endl; };
	reg.write(DDSINST, data );
	ddsWait(hwc);				// Wait for Shifter Busy.
	
	// 5. Power down unused sections of logic.

	if (verbose) { std::cout<<"initDDS: DDSDAT0 w 0x00000090 Power down unused sections" << std::endl; };
	reg.write(DDSDAT0, 0x00000090);
	if (verbose) { std::cout<<"initDDS: DDSDAT1 w 0x00000000 Power down unused sections" << std::endl; };
	reg.write(DDSDAT1, 0x00000000);
	data = ( cntl_spec | ( 0x11 << DDSINST_INST_OFFSET ) );
	if (verbose) { std::cout << "initDDS: DDSINST w 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" Power down unused sections" << std::endl; };
	reg.write(DDSINST, data );
	ddsWait(hwc);				// Wait for Shifter Busy.

	// 6. Set the frequency tuning word to the software default value  (8-byte xfr)
	// (value = 2^18 * frequency in Hertz [not MHz]; also: not 2^19 as published in StgPat)

	if (verbose) { std::cout << "initDDS: DDSDAT0 w 0x00000BEB Set frequency tuning word for 50MHz" << std::endl; };
	reg.write(DDSDAT1, 0x00000BEB);
	if (verbose) { std::cout << "initDDS: DDSDAT1 w 0xC2000000 Set frequency tuning word for 50MHz" << std::endl; };
	reg.write(DDSDAT0, 0xC2000000);
	data = ( cntl_spec | ( 0x14 << DDSINST_INST_OFFSET ) );
	if (verbose) { std::cout << "initDDS: DDSINST w 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" Set frequency tuning word for 50MHz" << std::endl; };
	reg.write(DDSINST, data );
	ddsWait(hwc);				// Wait for Shifter Busy.
	
	// 7. Now select DDSCLK as LJC input to SPEAR
	// This is ordinarily how the customers will want to use this.
	data = ( DDSCSR_EN_WE | ( 1 << DDSCSR_EN_OFFSET ) );
	if (verbose) { std::cout << "initDDS: DDSCSR  w 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" LJC input = DDSCLK" << std::endl; };
	reg.write(DDSCSR, data);
	waitDDSCSR(hwc);

	data = reg.read(DDSCSR);
	if (verbose) { std::cout << "initDDS: DDSCSR  r 0x"<<std::hex<<setw(8)<<setfill('0')<<data<<std::dec<<" LJC input = DDSCLK" << std::endl; };
													
	// Note: There are *no* derived clock signals (by way of dividers) that feed into the
	// other circuits (such as FPGAs) on the GX1 (as there are on the MP1).
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1BrdHwSection::initDDS end"));
}

