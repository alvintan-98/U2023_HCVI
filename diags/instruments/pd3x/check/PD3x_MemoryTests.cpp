
/*************************************************************************\
 * (c) Copyright 2020, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_MemoryTests.cpp
//
// Purpose: Test DDR memory with BIST and register-level memory access.
//
// History:
//          03/27/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////



#include "PD3x_MemoryTests.h"                                     // class definition (must be first #include)
#include "dev/PinGroupFilter.h"
#include "PD3x_Chk_TestID_Registry.h"                          // for PD3x_ck_Registry
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/instrument_generic/generic/Instrument.h"         // for LTXC::Core::Instrument
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"              // PD3x registers
#include "config/phx_pd3x/PD3xGlobals.h"
#include "dev/DcvMemory.h"

#include <time.h>
#include <math.h>
#include <iomanip>                                              // for std::setfill()
#include <algorithm>                                            // for std::string.find()

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using namespace LTXC::PHX_PD3x::SEG0::CPIN;


bool DcvDdrBist::runTest(const utl_IPinML iPins, int verbose)
{
    bool testPassed = true;
    bool isSim(TesterBusIf::isSimMode());

    //Map to store the slots and segments that has completed initialization, indexed by slot number and segment.
    std::map<int, std::map<int, bool> > statusMap;

    GenericDlog::DLogSubtitle(fpgaName);

    // Pick put one resource per segment
    PinGroupFilter oneRsrcPerSegment(iPins, PHX_PD3x::MAX_RESOURCES_PER_SEGMENT);
    utl_IPinML iPinsPerSegment(oneRsrcPerSegment.PinMLGroup());

    const Core::Resource gRsrc(iPinsPerSegment.GetFilteredTesterBusResource());

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    // Select maximum depth for the test
    // Use char parameters to enable the depth and set the timeout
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
        int slot = segItr.getSlotId();
        const Resource &rsrc(*segItr);
        int chan = rsrc.getFirstResourceItem().getInstrRelativeId();
        //statusMap[slot][chan] = (((reg.read(STATUS) & statusDdrInit) == statusDdrInit) || isSim);
        if (statusDdrInit == STATUS_DDR_INIT) {
            statusMap[slot][chan] = (reg.getStatusItem("DDR_INIT")->isSet() || isSim); 
            if (verbose) std::cout << " Slot "<<slot << " Channel "<<chan<<" STATUS =0x" <<std::hex <<reg.read(STATUS) <<" statusDdrInit =0x" <<statusDdrInit<<std::dec<<std::endl;
        }
        if (!statusMap[slot][chan]){
            DCV::GenericDlog::DLogFailMessage(slot, chan, 0, "Memory Controller Init did not complete. Skipping test on this Segment", fpgaName);
            testPassed = false;
            continue;
        }
        reg.write(dpthAddr, depthVal);      
    }

    const char *patName[] = { "Alt 10", "LFSR", "All 0s", "All 1s", NULL };

    for (int pattern=0; patName[pattern]; pattern++) {
        // Use a char parameter to enable the pattern(s)
        // bool enable = patName.find...
        // if (!enabled)
        //     continue;

        int testID = 100 * pattern;
        std::string BistTestMsg = fpgaName;

        BistTestMsg += " ";
        BistTestMsg += patName[pattern];

        if (verbose) std::cout << "Pattern=" << '"' << patName[pattern] << '"';
        int patSel  = pattern << patSelOffset;

        for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr) {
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

        bool busy= !isSim;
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
            if (slot_busy && !isSim) {
                char timeoutString[40];
                snprintf(timeoutString, sizeof(timeoutString), "Timeout (%usec)", timeout);
                DCV::GenericDlog::DLogFailMessage(slot, chan, (testID + (csrAddr&0xF)), timeoutString, BistTestMsg.c_str());
                testPassed = false;
                continue;
            }

            // Log the Error Flag (plus the DAT_SEL field, for reference)
            unsigned int expected = patSel;
            if (isSim)
                csr = expected;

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
                if (isSim)
                    failBits = 0;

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



LTXC::DCVAPI::DiagStatus PD3x_DdrBistTest::Execute(const utl_IPinML& iPins)
{
    bool status(true);

    GenericDlog::useRegistry(PD3x_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("Verbose", verbose);

    DcvDdrBist ddrBist = {
        "DDR External Memory",       // Memory name
        DDR_BIST_CSR,                // BIST Control and Status register
        DDR_BIST_DPTH,               // BIST Depth register
        DDR_BIST_EADR,               // BIST Error Address register
        DDR_BIST_EDAT,               // BIST Error Bits register
        DDR_BIST_DPTH_DEPTH_RESET,   // number of bytes to run BIST test
        DDR_BIST_CSR_DAT_SEL_WE,     // data select write enable
        DDR_BIST_CSR_DAT_SEL_OFFSET, // data select shift count
        DDR_BIST_CSR_START,          // start BIST test
        DDR_BIST_CSR_ERR,            // BIST error flag
        DDR_BIST_CSR_EDAT_PTR,       // The hydrant pointer for edatAddr.
        DDR_BIST_CSR_EDAT_PTR_WE,    // The hydrant pointer write-enable for edatAddr.
        DDR_BIST_CSR_EDAT_PTR_OFFSET,// The hymemory controller errordrant pointer. To determine the depth.
        STATUS_DDR_INIT              // memory controller init complete. This belongs in the STATUS Register
    };
    status &= ddrBist.runTest(iPins, verbose); 

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};



LTXC::DCVAPI::DiagStatus PD3x_DdrMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int memInc(0x64000);
    int numOfPrints(5);
    unsigned startAddr(0x0);
    unsigned length(0x3fffffff);

    utl_IPinML pinToTest;
    dcvMemoryInfo ddrMemInfo;

    GenericDlog::useRegistry(PD3x_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("StartAddr", startAddr);
    DiagSupportLib::GetCharParameter("Length", length);
    DiagSupportLib::GetCharParameter("Inc", memInc);
    DiagSupportLib::GetCharParameter("NumOfPrints", numOfPrints);

    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, PHX_PD3x::MAX_RESOURCES_PER_SEGMENT);
    utl_IPinML pinInfoGrpBy0(filtGrpBy0.PinMLGroup());

    ddrMemInfo.memName               = "PD3x DDR";
    ddrMemInfo.regAddress            = DDRDAT_P;
    ddrMemInfo.regData               = DDRDAT;
    ddrMemInfo.testID                = 20000;    
    ddrMemInfo.pinsToTest            = pinInfoGrpBy0;    
    ddrMemInfo.regAddress_Msk        = DDRDAT_P_ADR;  // test both DC and FC sections
    ddrMemInfo.regAddress_Wprtct     = 0;    
    ddrMemInfo.regData_Msk           = DDRDAT_VAL;    
    ddrMemInfo.regData_Wprtct        = 0x0;    
    ddrMemInfo.segNum                = -1;    
    ddrMemInfo.regFmt                = 1;    
    ddrMemInfo.startAddrToTest       = startAddr; 
    ddrMemInfo.addressInc            = memInc; 
    ddrMemInfo.numberOfFailsToDlog   = 10; 
    ddrMemInfo.numberOfPassesToDlog  = numOfPrints;  

    if (isSim)
        ddrMemInfo.lengthOfAddressToTest = 1;    
    else
        ddrMemInfo.lengthOfAddressToTest = length;

    for (int i=0; i<NUMOFPAT; i++) {
        ddrMemInfo.patternsToTest[i] = true;  
    }

    dcvMemory testMemory(ddrMemInfo);
    testMemory.doMemTest();

    return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
