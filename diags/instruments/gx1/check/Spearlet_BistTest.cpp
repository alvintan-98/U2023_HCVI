
/*************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: Spearlet_BistTest.cpp
//
// Purpose: BIST tests for memory and loopback
//
// History:
//    20130702 Lew Mullen
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"                                        // class definition (must be first #include)
#include "config/phx_gx1/GX1Globals.h"                          // for MAX_CHANNELS_PER_SECTION
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/ThreadInfo.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"              // GX1 registers
#include "GX1_Check_TestID_Registry.h"                          // for GX1_ck_Registry
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/resource/SegmentRsrcIter.h"

#include <time.h>
#include <math.h>
#include <algorithm>                                            // for std::string.find()
#include <iomanip>                                              // for std::setfill()

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace PHX_GX1;
using namespace PHX_GX1::SEG1::STG;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {
    // verbosity level for debugging
    int verbose=0;
}


//=======================================================================
// Spearless version of the BIST Test, for VMC memory only
// Tests Seg2 only (VMC does not work on Seg1 and Seg3)
//=======================================================================

class Spearlet_VmcDcvSdramBist
{
public:
    const char *fpgaName;            // fpga name (also the subtitle)
    int csrAddr;                     // BIST Control and Status (CSR register)
    int dpthAddr;                    // BIST Depth register
    int eadrAddr;                    // BIST Error Address register
    int edatAddr;                    // BIST Error Bits register
    unsigned int depthVal;           // size (e.g. number of bytes) to be tested
    unsigned int patSelWe;           // pattern select enable in CSR register
    unsigned int patSelOffset;       // pattern select shift offset in CSR register
    unsigned int bistStartVal;       // writing this to CSR starts the BIST test
    unsigned int bistErrFlag;        // BIST error flag in CSR register

	bool runTest(const utl_IPinML iPins);

};

class Spearlet_DcvSdramBist
{
public:
    const char *fpgaName;            // fpga name (also the subtitle)
    int csrAddr;                     // BIST Control and Status (CSR register)
    int dpthAddr;                    // BIST Depth register
    int eadrAddr;                    // BIST Error Address register
    int edatAddr;                    // BIST Error Bits register
    unsigned int depthVal;           // size (e.g. number of bytes) to be tested
    unsigned int patSelWe;           // pattern select enable in CSR register
    unsigned int patSelOffset;       // pattern select shift offset in CSR register
    unsigned int bistStartVal;       // writing this to CSR starts the BIST test
    unsigned int bistErrFlag;        // BIST error flag in CSR register

	bool runTest(const utl_IPinML iPins);

};


bool Spearlet_VmcDcvSdramBist::runTest(const utl_IPinML iPins)
{
	bool testPassed = true;

    GenericDlog::DLogSubtitle(fpgaName);

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);

	// Pick put one resource per segment
	PinGroupFilter oneRsrcPerSegment(iPins, MAX_CHANNELS_PER_SECTION);
	utl_IPinML iPinsPerSegment(oneRsrcPerSegment.PinMLGroup());

	const Core::Resource gRsrc(iPinsPerSegment.GetFilteredTesterBusResource());

	HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
	Register &reg(hwc.getRegister());

	// Select maximum depth for the test
	// TODO: Use char parameters to enable the depth and set the timeout
	unsigned int timeout = 20; // seconds
	if (verbose) std::cout
		<< fpgaName << " BIST test"
		<< " depth=0x" << std::hex << std::setfill('0') << std::setw(8) << depthVal << std::dec
		<< '(' << depthVal << ')'
		<< " timeout=" << timeout << " sec"
		<< std::endl;

	for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
	{
		RegisterBus &regBus(segItr.getRegisterBus());
		std::string rsrcSegName(regBus.getName(false));
		reg.setRegisterBus(regBus);   
		reg.write(dpthAddr, depthVal);
	}

	const char *patName[] = { "Alt 10", "LFSR", "All 0s", "All 1s", NULL };

	for (int pattern=0; patName[pattern]; pattern++)
	{
		// TODO: Use a char parameter to enable the pattern(s)
		// bool enable = patName.find...
		// if (!enabled)
		// 	continue;

		int testID = 100 * pattern;
		std::string BistTestMsg = fpgaName;

		BistTestMsg += " ";
		BistTestMsg += patName[pattern];

		if (verbose) std::cout << "Pattern=" << '"' << patName[pattern] << '"';
		int patSel  = pattern << patSelOffset;

		for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
		{
			RegisterBus &regBus(segItr.getRegisterBus());
			std::string rsrcSegName(regBus.getName(false));
			reg.setRegisterBus(regBus);   
			reg.write(csrAddr, patSel | patSelWe);
		}

		
		// Start BIST engine
		if (verbose) std::cout << " start" << std::endl;

		for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
		{
			RegisterBus &regBus(segItr.getRegisterBus());
			std::string rsrcSegName(regBus.getName(false));
			reg.setRegisterBus(regBus);   
			reg.write(csrAddr, bistStartVal);
		}

		// Wait for it (with timeout)
		time_t start_time = time(NULL);
		time_t elapsed = 0;

		bool busy=true;
		while (busy && (elapsed <= (time_t) timeout))
		{
			time_t cur_time = time(NULL);
			elapsed = cur_time - start_time;
			busy = false;
			for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
			{
				RegisterBus &regBus(segItr.getRegisterBus());
				std::string rsrcSegName(regBus.getName(false));
				reg.setRegisterBus(regBus);   

				int csr = reg.read(csrAddr);
				busy |= ((csr & bistStartVal) != 0);
			}
		}
		if (verbose) std::cout << (busy ? "Timeout" : "Done") << ": Elapsed time = " << elapsed << " sec" << std::endl;

		// Log the results
		for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
		{
			const Resource &rsrc(*segItr);
			int slot = segItr.getSlotId();
			int chan = rsrc.getFirstResourceItem().getInstrRelativeId();
			RegisterBus &regBus(segItr.getRegisterBus());
			std::string rsrcSegName(regBus.getName(false));
			reg.setRegisterBus(regBus);   
			// This gives each slot one more chance to report not-busy
			int csr = reg.read(csrAddr);
			bool slot_busy = ((csr & bistStartVal) != 0);
			if (slot_busy) {
				char timeoutString[40];
				snprintf(timeoutString, sizeof(timeoutString), "Timeout (%usec)", timeout);
				DCV::GenericDlog::DLogFailMessage(slot, chan, testID, timeoutString, BistTestMsg.c_str());
				testPassed = false;
				continue;
			}

			// Log the Error Flag (plus the DAT_SEL field, for reference)
			unsigned int expected = patSel; 
			bool segPassed = DCV::GenericDlog::DLog(testID, slot, chan,
				csr, expected, expected, expected, DLOG_SCALE_NONE,
				(((expected | bistErrFlag) <= 0x0000FFFF) ? DLOG_UNIT_HEX16 : DLOG_UNIT_HEX32),
				BistTestMsg.c_str());
			if (segPassed) {
				continue;
			}

			// Get error address and failing bits from BIST engine
			int errAddr = reg.read(eadrAddr);
			int failBits = reg.read(edatAddr);

			char addrString[32];
			snprintf(addrString, sizeof(addrString), "Fail @ Addr 0x%08x", errAddr);

			DCV::GenericDlog::DLog(testID + 1, slot, chan,
				failBits, 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_HEX32, addrString);
			testPassed = false;

		} // for (segment)
	} // for (pattern)

	return testPassed;

} // end Spearlet_VmcDcvSdramBist::runTest()


bool Spearlet_DcvSdramBist::runTest(const utl_IPinML iPins)
{
	bool testPassed = true;

    GenericDlog::DLogSubtitle(fpgaName);

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);

	// Pick put one resource per segment
	PinGroupFilter oneRsrcPerSegment(iPins, MAX_CHANNELS_PER_SECTION);
	utl_IPinML iPinsPerSegment(oneRsrcPerSegment.PinMLGroup());

	const Core::Resource gRsrc(iPinsPerSegment.GetFilteredTesterBusResource());

	HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
	Register &reg(hwc.getRegister());

	// Select maximum depth for the test
	// TODO: Use char parameters to enable the depth and set the timeout
	unsigned int timeout = 20; // seconds
	if (verbose) std::cout
		<< fpgaName << " BIST test"
		<< " depth=0x" << std::hex << std::setfill('0') << std::setw(8) << depthVal << std::dec
		<< '(' << depthVal << ')'
		<< " timeout=" << timeout << " sec"
		<< std::endl;

	for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
	{
		RegisterBus &regBus(segItr.getRegisterBus());
		reg.setRegisterBus(regBus);   
		reg.write(dpthAddr, depthVal);
	}

	const char *patName[] = { "Alt 10", "LFSR", "All 0s", "All 1s", NULL };

	for (int pattern=0; patName[pattern]; pattern++)
	{
		// TODO: Use a char parameter to enable the pattern(s)
		// bool enable = patName.find...
		// if (!enabled)
		// 	continue;

		int testID = 100 * pattern;
		std::string BistTestMsg = fpgaName;

		BistTestMsg += " ";
		BistTestMsg += patName[pattern];

		if (verbose) std::cout << "Pattern=" << '"' << patName[pattern] << '"';
		int patSel  = pattern << patSelOffset;

		for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
		{
			RegisterBus &regBus(segItr.getRegisterBus());
			reg.setRegisterBus(regBus);   
			reg.write(csrAddr, patSel | patSelWe);
		}

		
		// Start BIST engine
		if (verbose) std::cout << " start" << std::endl;

		for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
		{
			RegisterBus &regBus(segItr.getRegisterBus());
			reg.setRegisterBus(regBus);   
			reg.write(csrAddr, bistStartVal);
		}

		// Wait for it (with timeout)
		time_t start_time = time(NULL);
		time_t elapsed = 0;

		bool busy=true;
		while (busy && (elapsed <= (time_t) timeout))
		{
			time_t cur_time = time(NULL);
			elapsed = cur_time - start_time;
			busy = false;
			for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
			{
				RegisterBus &regBus(segItr.getRegisterBus());
				reg.setRegisterBus(regBus);   

				int csr = reg.read(csrAddr);
				busy |= ((csr & bistStartVal) != 0);
			}
		}
		if (verbose) std::cout << (busy ? "Timeout" : "Done") << ": Elapsed time = " << elapsed << " sec" << std::endl;

		// Log the results
		for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
		{
			const Resource &rsrc(*segItr);
			int slot = segItr.getSlotId();
			int chan = rsrc.getFirstResourceItem().getInstrRelativeId();
			RegisterBus &regBus(segItr.getRegisterBus());
			reg.setRegisterBus(regBus);   
			// This gives each slot one more chance to report not-busy
			int csr = reg.read(csrAddr);
			bool slot_busy = ((csr & bistStartVal) != 0);
			if (slot_busy) {
				char timeoutString[40];
				snprintf(timeoutString, sizeof(timeoutString), "Timeout (%usec)", timeout);
				DCV::GenericDlog::DLogFailMessage(slot, chan, testID, timeoutString, BistTestMsg.c_str());
				testPassed = false;
				continue;
			}

			// Log the Error Flag (plus the DAT_SEL field, for reference)
			unsigned int expected = patSel; 
			bool segPassed = DCV::GenericDlog::DLog(testID, slot, chan,
				csr, expected, expected, expected, DLOG_SCALE_NONE,
				(((expected | bistErrFlag) <= 0x0000FFFF) ? DLOG_UNIT_HEX16 : DLOG_UNIT_HEX32),
				BistTestMsg.c_str());
			if (segPassed) {
				continue;
			}

			// Get error address and failing bits from BIST engine
			int errAddr = reg.read(eadrAddr);
			int failBits = reg.read(edatAddr);

			char addrString[32];
			snprintf(addrString, sizeof(addrString), "Fail @ Addr 0x%08x", errAddr);

			DCV::GenericDlog::DLog(testID + 1, slot, chan,
				failBits, 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_HEX32, addrString);
			testPassed = false;

		} // for (segment)
	} // for (pattern)

	return testPassed;

} // end Spearlet_DcvSdramBist::runTest()


//=======================================================================
// BistTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus Spearlet_BistTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(GX1_ck_Registry);
    GenericDlog::DLogTestTitle("BIST"); 

	bool VMC_enable(true);
	bool CM_enable(true);
    if ( !DiagSupportLib::GetCharParameter("VMC_enable", VMC_enable)) {
		VMC_enable = true;
	}

    if ( !DiagSupportLib::GetCharParameter("CM_enable", CM_enable)) {
		CM_enable = true;
	}

	if (!CM_enable && !VMC_enable) {
		// Make it impossible to 'do nothing'
		std::cout
			<< "GX1_BistTest notice: Ignoring VMC_enable and CM_enable parameters because both are false"
			<< std::endl;
		CM_enable = true;
		VMC_enable = true;
	}

	Spearlet_DcvSdramBist cmBist = {
		"Capture Memory",         // Memory name
		CM_BIST_CSR,              // BIST Control and Status register
		CM_BIST_DPTH,             // BIST Depth register
		CM_BIST_EADR,             // BIST Error Address register
		CM_BIST_EDAT,             // BIST Error Bits register
		CM_BIST_DPTH_DEPTH_RESET, // number of bytes to run BIST test
		CM_BIST_CSR_DAT_SEL_WE,   // data select write enable
		CM_BIST_CSR_DAT_SEL_OFFSET,   // data select shift count
		CM_BIST_CSR_START,        // start BIST test
		CM_BIST_CSR_ERR           // BIST error flag
	};
	if (CM_enable) {
		status &= cmBist.runTest(iPins); 
	}

	Spearlet_VmcDcvSdramBist vmc_Bist = {
		"Vector Memory",           // Memory name
		VMC_BIST_CSR,              // BIST Control and Status register
		VMC_BIST_DPTH,             // BIST Depth register
		VMC_BIST_EADR,             // BIST Error Address register
		VMC_BIST_EDAT,             // BIST Error Bits register
		VMC_BIST_DPTH_DEPTH_RESET, // number of bytes to run BIST test
		VMC_BIST_CSR_DAT_SEL_WE,   // data select write enable
		VMC_BIST_CSR_DAT_SEL_OFFSET,   // data select shift count
		VMC_BIST_CSR_START,        // start BIST test
		VMC_BIST_CSR_ERR           // BIST error flag
	};
	if (VMC_enable) {
		status &= vmc_Bist.runTest(iPins); 
	}

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; // end Spearlet_BistTest::Execute()

