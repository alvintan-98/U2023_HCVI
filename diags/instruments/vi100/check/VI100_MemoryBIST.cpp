
/***************************************************************************
 * (c) Copyright 2021-, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 **************************************************************************/
 
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_MemoryBIST.cpp
//
// Purpose: This test checks the DDR external memory integrity using
//          built-in self-test control interface with different data patterns
//         (all 0s, all 1s, alt 01, LFSR)
//
// History:
//          05/10/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_MemoryBIST.h"                        // class definition
#include "VI100_Check_TestID_Registry.h"             // for VI100_ck_Registry
#include "../common/VI100_DiagUtil.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h" // VI100 registers
#include "config/phx_vi100/VI100Globals.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "UDSDiagSupport.h" // ex:"DiagSupportLib::GetTaskParameter"
#include "genericDlog.h"                            // ex:"GenericDlog::"

#include <time.h>
#include <iomanip>                                  // for std::setfill()

using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_VI100::SEG1::VIC;

// -----------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_DdrBistTest::Execute(const utl_IPinML& iPins)
{

    GenericDlog::useRegistry(VI100_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    int verbose = 0;
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    bool testPassed = true;

    // Map to store the slots and segments that has completed initialization, 
    // indexed by slot number and segment.
    std::map<int, std::map<int, bool> > statusMap;

    const char *memoryName = "DDR External Memory"; 
    GenericDlog::DLogSubtitle(memoryName);

    // Pick put one resource per segment
    PinGroupFilter oneRsrcPerSegment(iPins, PHX_VI100::MAX_RESOURCES_PER_SEGMENT);
    utl_IPinML iPinsPerSegment(oneRsrcPerSegment.PinMLGroup());

    const Core::Resource gRsrc(iPinsPerSegment.GetFilteredTesterBusResource());

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    // Select maximum depth for the test
    // Use char parameters to enable the depth and set the timeout
    unsigned int timeout = 20; // seconds

    if (verbose) std::cout
        << memoryName << " BIST test"
        << " depth=0x" << std::hex << std::setfill('0') << std::setw(8) << DDR_BIST_DPTH_DEPTH_RESET << std::dec
        << '(' << DDR_BIST_DPTH_DEPTH_RESET << ')'
        << " timeout=" << timeout << " sec"
        << std::endl;
    // Set DDR_BIST_DPTH reg: Size of BIST operation in bytes
    for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr) {

        RegisterBus &regBus(segItr.getRegisterBus());
        reg.setRegisterBus(regBus);
        int slot = segItr.getSlotId();
        const Resource &rsrc(*segItr);
        int chan = (rsrc.getFirstResourceItem().getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1; // VI100 start from 1

        // DDR initialization: VIC_STAT[6] = 0(Not Complele), 1(Complele)
        statusMap[slot][chan] = (((reg.read(VIC_STAT) & VIC_STAT_DDR_INIT) == VIC_STAT_DDR_INIT) || VI100_DcvUtil::isSim());
        if (verbose) std::cout
            << " Slot " << slot 
            << " Channel " << chan
            << " VIC_STAT =0x" << std::hex << reg.read(VIC_STAT)
            << " VIC_STAT =0x" << VIC_STAT << std::dec
            << std::endl;

        if (!statusMap[slot][chan]) {
            DCV::GenericDlog::DLogFailMessage(
                /* slot    */   slot,
                /* channel */   chan,
                /* testId  */   0,
                /* msg1    */  "Memory Controller Init did not complete. Skipping test on this Segment",
                /* msg2    */   memoryName
                );
            testPassed = false;
            continue;
        }
        reg.write(DDR_BIST_DPTH, DDR_BIST_DPTH_DEPTH_RESET);
    }

    const char *patName[] = { "Alt 10", "LFSR", "All 0s", "All 1s", NULL };

    for (int pattern = 0; patName[pattern]; pattern++) {

        int testID = 100 * pattern;
        std::string BistTestMsg = memoryName ;

        BistTestMsg += " ";
        BistTestMsg += patName[pattern];

        // Select test patternd
        if (verbose) std::cout << "Pattern=" << '"' << patName[pattern] << '"';
        int patSel  = pattern << DDR_BIST_CSR_DAT_SEL_OFFSET;
        for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr) {

            RegisterBus &regBus(segItr.getRegisterBus());
            reg.setRegisterBus(regBus);
            int slot = segItr.getSlotId();
            const Resource &rsrc(*segItr);
            int chan = (rsrc.getFirstResourceItem().getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1; // VI100 start from 1
            if (!statusMap[slot][chan])
                continue;
            reg.write(DDR_BIST_CSR, patSel | DDR_BIST_CSR_DAT_SEL_WE);
        }

        // Start BIST engine
        if (verbose) std::cout << " start" << std::endl;
        for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr) {

            RegisterBus &regBus(segItr.getRegisterBus());
            reg.setRegisterBus(regBus);
            int slot = segItr.getSlotId();
            const Resource &rsrc(*segItr);
            int chan = (rsrc.getFirstResourceItem().getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1; // VI100 start from 1

            if (!statusMap[slot][chan])
                continue;
            reg.write(DDR_BIST_CSR, DDR_BIST_CSR_START);
        }

        // Wait for it (with timeout)
        time_t start_time = time(NULL);
        time_t elapsed = 0;

        bool busy= !VI100_DcvUtil::isSim();
        while (busy && (elapsed <= (time_t) timeout)) {

            time_t cur_time = time(NULL);
            elapsed = cur_time - start_time;
            busy = false;
            for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr) {

                RegisterBus &regBus(segItr.getRegisterBus());
                reg.setRegisterBus(regBus);
                int slot = segItr.getSlotId();
                const Resource &rsrc(*segItr);
                int chan = (rsrc.getFirstResourceItem().getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1; // VI100 start from 1
                if (!statusMap[slot][chan])
                    continue;

                int csr = reg.read(DDR_BIST_CSR);
                busy |= ((csr & DDR_BIST_CSR_START) != 0);
            }
        }

        if (verbose) std::cout
            << (busy ? "Timeout" : "Done")
            << ": Elapsed time = " << elapsed << " sec" << std::endl;

        // Log the results
        for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr) {

            const Resource &rsrc(*segItr);
            int slot = segItr.getSlotId();
            int chan = (rsrc.getFirstResourceItem().getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1; // VI100 start from 1
            if (!statusMap[slot][chan])
                continue;

            RegisterBus &regBus(segItr.getRegisterBus());
            reg.setRegisterBus(regBus);
            // This gives each slot one more chance to report not-busy
            int csr = reg.read(DDR_BIST_CSR);
            bool slot_busy = ((csr & DDR_BIST_CSR_START) != 0);
            if (slot_busy && !VI100_DcvUtil::isSim()) {
                char timeoutString[40];
                snprintf(timeoutString, sizeof(timeoutString), "Timeout (%usec)", timeout);
                DCV::GenericDlog::DLogFailMessage(
                    /* slot    */    slot,
                    /* channel */    chan, (
                    /* testId  */    testID + (DDR_BIST_CSR&0xF)),
                    /* msg1    */    timeoutString,
                    /* msg2    */    BistTestMsg.c_str());

                testPassed = false;
                continue;
            }

            // Log the Error Flag (plus the DAT_SEL field, for reference)
            unsigned int expected = patSel;
            if (VI100_DcvUtil::isSim())
                csr = expected;

            bool segPassed = DCV::GenericDlog::DLog(
                (testID+ (DDR_BIST_CSR&0xF)),
                slot,
                chan,
                csr,
                expected,
                expected,
                expected,
                DLOG_SCALE_NONE,
             (((expected | DDR_BIST_CSR_ERR) <= 0x0000FFFF) ? DLOG_UNIT_HEX16 : DLOG_UNIT_HEX32),
                BistTestMsg.c_str());

            if (segPassed) {
                continue;
            }

            // Get error address and failing bits from BIST engine
            int errAddr = reg.read(DDR_BIST_EADR);
            reg.write(DDR_BIST_CSR, DDR_BIST_CSR_EDAT_PTR_WE | 0); // start with ptr 0
            int depth = (DDR_BIST_CSR_EDAT_PTR >> DDR_BIST_CSR_EDAT_PTR_OFFSET)+1; // 4 for CM, and 16 for VMC
            for (int iii=0; iii<depth; iii++) {

                int failBits = reg.read(DDR_BIST_EDAT);
                if (VI100_DcvUtil::isSim())
                    failBits = 0;

                char addrString[64];
                snprintf(addrString, sizeof(addrString), "Fail @ Addr 0x%08x. Read# %2d", errAddr, iii);

                DCV::GenericDlog::DLog(
                    (testID + iii+ (DDR_BIST_CSR&0xF)),
                    slot,
                    chan,
                    failBits,
                    0,
                    0,
                    0,
                    DLOG_SCALE_NONE,
                    DLOG_UNIT_HEX32,
                    addrString);
            }
            testPassed = false;
        } // Log the results
    } // for (pattern)

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};
