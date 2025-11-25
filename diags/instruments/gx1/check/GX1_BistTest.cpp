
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
// Module: BistTest.cpp
//
// Purpose: BIST tests for memory and loopback
//
// History:
//    20130506 Lew Mullen
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"                                        // class definition (must be first #include)
#include "config/phx_gx1/GX1Globals.h"                          // for MAX_CHANNELS_PER_SECTION
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"              // GX1 registers
#include "GX1_Check_TestID_Registry.h"                          // for GX1_ck_Registry

#include <time.h>
#include <math.h>
#include <iomanip>                                              // for std::setfill()
#include <algorithm>                                            // for std::string.find()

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

bool DcvSdramBist::runTest(const utl_IPinML iPins)
{
	bool testPassed = true;

	//Map to store the slots and segments that has completed initialization, indexed by slot number and segment.
  std::map<int, std::map<int, bool> > statusMap;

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
 
  UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
  int hwTypeGX1_256 = PM->GetHardwareType(UTL_PHX_HWTYPE_GX1_256);

  for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
    {
      RegisterBus &regBus(segItr.getRegisterBus());
      reg.setRegisterBus(regBus);   
      int slot = segItr.getSlotId();
      const Resource &rsrc(*segItr);
      int chan = rsrc.getFirstResourceItem().getInstrRelativeId();
      statusMap[slot][chan] = ((reg.read(STATUS) & statusRdy) == statusRdy);
      if (verbose) std::cout << " Slot "<<slot << " Channel "<<chan<<" STATUS =0x" <<std::hex <<reg.read(STATUS) <<" statusRdy =0x" <<statusRdy<<std::dec<<std::endl;
      if (!statusMap[slot][chan]){
        DCV::GenericDlog::DLogFailMessage(slot, chan, 0, "Memory Controller Init did not complete. Skipping test on this Segment", fpgaName);
        testPassed = false;
        continue;
      }

      if ((dpthAddr == VMC_BIST_DPTH)){
        RsrcItemIter rItr(*segItr);
        utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
        int  hwTypeCur = pinRec.GetHardwareType(); // get HW type
        if (hwTypeGX1_256 == hwTypeCur){
             depthVal=0x7ffffffc;
        }
        else
          depthVal=0x3ffffffc;
      }
        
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
        int slot = segItr.getSlotId();
        const Resource &rsrc(*segItr);
        int chan = rsrc.getFirstResourceItem().getInstrRelativeId();
        if (!statusMap[slot][chan])
          continue;

        reg.write(csrAddr, patSel | patSelWe);
      }
		
		// Start BIST engine
		if (verbose) std::cout << " start" << std::endl;

    for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
      {
        RegisterBus &regBus(segItr.getRegisterBus());
        reg.setRegisterBus(regBus);   
        int slot = segItr.getSlotId();
        const Resource &rsrc(*segItr);
        int chan = rsrc.getFirstResourceItem().getInstrRelativeId();
        if (!statusMap[slot][chan])
          continue;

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
          int slot = segItr.getSlotId();
          const Resource &rsrc(*segItr);
          int chan = rsrc.getFirstResourceItem().getInstrRelativeId();
          if (!statusMap[slot][chan])
            continue;
          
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
        if (!statusMap[slot][chan])
          continue;
        
        RegisterBus &regBus(segItr.getRegisterBus());
        reg.setRegisterBus(regBus);   
        // This gives each slot one more chance to report not-busy
        int csr = reg.read(csrAddr);
        bool slot_busy = ((csr & bistStartVal) != 0);
        if (slot_busy) {
          char timeoutString[40];
          snprintf(timeoutString, sizeof(timeoutString), "Timeout (%usec)", timeout);
          DCV::GenericDlog::DLogFailMessage(slot, chan, (testID + (csrAddr&0xF)), timeoutString, BistTestMsg.c_str());
          testPassed = false;
          continue;
        }
        
        // Log the Error Flag (plus the DAT_SEL field, for reference)
        unsigned int expected = patSel; 
        bool segPassed = DCV::GenericDlog::DLog((testID+ (csrAddr&0xF)), slot, chan,
                                                csr, expected, expected, expected, DLOG_SCALE_NONE,
                                                (((expected | bistErrFlag) <= 0x0000FFFF) ? DLOG_UNIT_HEX16 : DLOG_UNIT_HEX32),
                                                BistTestMsg.c_str());
        if (segPassed) {
          continue;
        }
        
        // Get error address and failing bits from BIST engine
        int errAddr = reg.read(eadrAddr);
        reg.write(csrAddr, edatAddr_Ptr_WE | 0); // start with ptr 0
        int depth = (edatAddr_Ptr >> edatAddr_PtrOffset)+1; // 4 for CM, and 16 for VMC
        for (int iii=0; iii<depth; iii++){
          int failBits = reg.read(edatAddr);
          char addrString[64];
          snprintf(addrString, sizeof(addrString), "Fail @ Addr 0x%08x. Read# %2d", errAddr, iii);
          
          DCV::GenericDlog::DLog((testID + iii+ (csrAddr&0xF)), slot, chan,
                                 failBits, 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_HEX32, addrString);
        }
        testPassed = false;
      } // for (segment)
} // for (pattern)
  
	return testPassed;
  
} // end DcvSdramBist::runTest()


//=======================================================================
// BistTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus GX1_BistTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    
    // Log test title
    GenericDlog::useRegistry(GX1_ck_Registry);
    GenericDlog::DLogTestTitle("VMC and CM BIST Chk"); 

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
 
	DcvSdramBist cmBist = {
		"Capture Memory",         // Memory name
		CM_BIST_CSR,              // BIST Control and Status register
		CM_BIST_DPTH,             // BIST Depth register
		CM_BIST_EADR,             // BIST Error Address register
		CM_BIST_EDAT,             // BIST Error Bits register
		CM_BIST_DPTH_DEPTH_RESET, // number of bytes to run BIST test
		CM_BIST_CSR_DAT_SEL_WE,   // data select write enable
		CM_BIST_CSR_DAT_SEL_OFFSET,   // data select shift count
		CM_BIST_CSR_START,        // start BIST test
		CM_BIST_CSR_ERR,           // BIST error flag
		CM_BIST_CSR_EDAT_PTR,      // The hydrant pointer for edatAddr.
		CM_BIST_CSR_EDAT_PTR_WE,   // The hydrant pointer write-enable for edatAddr.
		CM_BIST_CSR_EDAT_PTR_OFFSET, // The hydrant pointer. To determine the depth.
		STATUS_DCRDY                  // memory controller init completed. This belongs in the STATUS Register
	};
	if (CM_enable) {
		status &= cmBist.runTest(iPins); 
	}

	DcvSdramBist vmc_Bist = {
		"Vector Memory",           // Memory name
		VMC_BIST_CSR,              // BIST Control and Status register
		VMC_BIST_DPTH,             // BIST Depth register
		VMC_BIST_EADR,             // BIST Error Address register
		VMC_BIST_EDAT,             // BIST Error Bits register
		VMC_BIST_DPTH_DEPTH_RESET, // number of bytes to run BIST test
		VMC_BIST_CSR_DAT_SEL_WE,   // data select write enable
		VMC_BIST_CSR_DAT_SEL_OFFSET,   // data select shift count
		VMC_BIST_CSR_START,        // start BIST test
		VMC_BIST_CSR_ERR,           // BIST error flag
		VMC_BIST_CSR_EDAT_PTR,     // The hydrant pointer for edatAddr.
		VMC_BIST_CSR_EDAT_PTR_WE,    // The hydrant pointer write-enable for edatAddr.
		VMC_BIST_CSR_EDAT_PTR_OFFSET,// The hydrant pointer for edatAddr. To determine the depth.
		STATUS_VMRDY                  // memory controller init completed. This belongs in the STATUS Register
	};
	if (VMC_enable) {
		status &= vmc_Bist.runTest(iPins); 
	}

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}; // end GX1_BistTest::Execute()

