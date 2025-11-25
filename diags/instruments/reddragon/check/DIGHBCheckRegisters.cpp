/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DIGHBCheckRegisters.cpp
//
// Purpose: Checks the FPGA Registers on HB board.
//
// History:
//   20140113 - David Goddard
//
//////////////////////////////////////////////////////////////////////////

#include "DIGHBCheck.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "HBDIG_RegTest.h"           // Structures that show registers to test
#include "config/icpi_dighb/DIGHBGlobals.h"                     // for CHANNELS_PER_SEGMENT
#include "dev/DcvReg.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "system/diag/SYSTEMDiag.h"                             // for UTL_SYSTEMDIAG access
#include "testerbus/hwaccess/HWContext.h"                  // LTXC::Core::HWContext
#include "testerbus/hwaccess/Register.h"                   // LTXC::Core::Register

using namespace LTXC;
using namespace DCV;  //for DLOG
using namespace DCVAPI;
using namespace LTXC::HBDIG;
using namespace LTXC::HBDIG::SEG1;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

int REDDRAGONDIGHBCheckRegisters::m_verbose(0);

//------------------------------------------------------------------------
// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)
bool DIGHBdcvReg::recoverReg(int /*slot*/, LTXC::Core::Register& reg, Core::HWContext& hwc)
{
    // A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
    int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
    int errBits = reg.read(CPIN::SBUS_STAT) & CPIN::SBUS_STAT_SB_OFF;
    if(errBits != 0)
    {
        reg.write(CPIN::SBUS_CTL, CPIN::SBUS_CTL_RST);
        hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
        return true;
    }
    return false;
}

//------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus REDDRAGONDIGHBCheckRegisters::DIGHBRegisterTest(
   const utl_IPinML& iPins,
   int   max_channels_per_section,
   const struct phxRegInfo *phxInfo)
{
    using namespace UTL;
    bool dlogPassed(true);
    char strMsg[256];
    DIGHBdcvReg testDcvReg;
    int testCrossTalk;

//	DiagSupportLib::GetCharParameter("Verbose", m_verbose);
//	DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

    std::map<int, PinGroupFilter *> formatFilterMap;    // Pin filter map
    std::map<int, utl_IPinML *> pinInfoGrpMap;              // IPinML map

    for( int regCnt = 0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo )
    {
        if((phxInfo->wrMask == 0) ||
           (phxInfo->regNum == 0x78) || (phxInfo->regNum == 0x8C) || // do not test I2C_RD or SPI_RD registers per Bill Fritzsche
           (phxInfo->regNum == 0x8) || // do not test CPLD register SBUS_LFSR
           (phxInfo->regNum == 0xC) || // do not test CPLD register FPGA_DIAG
           (phxInfo->regNum == 0x20) || // do not test CPLD register SYN_INT_RCV
           (phxInfo->regNum == 0x24) || // do not test CPLD register SYN_EXT_RCV
           (phxInfo->regNum == 0x28) || // do not test CPLD register START_SEL
           (phxInfo->regNum == 0x2C) || // do not test CPLD register ARM_SEL
           (phxInfo->regNum == 0x30)    // do not test CPLD register STOP_SEL
           )
        {
            continue; // No bits to test
        }

        int testID = phxInfo->regNum;
        int regFmt = phxInfo->regFmt;
        int numChan = regFmt ? regFmt : max_channels_per_section; // One register per segment

        // Bus registers include all of Segment 0 plus Page 0 of all other segments.
        if((phxInfo->segNum == 0) || (phxInfo->regNum < 0x100))
        {
            regFmt = 0;                          // 0 = Bus register
        }
        else if(regFmt == 0)
        {
            // Promote others from per-slot (regFmt 0) to per-segment (regFmt 64)
            regFmt = max_channels_per_section;  // Non-zero = resourced register
        }

        if(formatFilterMap.count(regFmt) == 0)
        {
            formatFilterMap[regFmt] = new PinGroupFilter(iPins, numChan);
        }
        PinGroupFilter *filtGrp = formatFilterMap[regFmt];

        if(pinInfoGrpMap.count(regFmt) == 0)
        {
            pinInfoGrpMap[regFmt] = new utl_IPinML(filtGrp->PinMLGroup());
        }
        utl_IPinML *pinInfoGrp = pinInfoGrpMap[regFmt];

        dcvRegInfo regInfo = {
            pinInfoGrp,
            phxInfo->regName,
            phxInfo->regNum,
            phxInfo->wrMask,
            phxInfo->weMask,
            phxInfo->segNum,
            regFmt,
            testID,
            { true, true, true } };

        testDcvReg.addReg(regInfo);
    }

    if(m_verbose)
    {
        int cnt = 0;
        std::cout << "\n";
        struct phxRegInfo *phxInfo = &(REDDRAGONHBDIG_REGTEST[0]);
        for( int regCnt = 0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo )
        {
            if(phxInfo->wrMask == 0)
            {
                continue; // No bits to test
            }

            dcvRegInfo tmp = testDcvReg.getReg(cnt);

            snprintf(strMsg, sizeof(strMsg),
                     "RegId %3d: Pgid=%d, NumPins=%2d, Seg=%d, Fmt=%2d, Reg: %s",
                     cnt,
                     tmp.pinsToTest->GetPgid(),
                     tmp.pinsToTest->GetNumPins(),
                     tmp.segNum,
                     tmp.regFmt,
                     tmp.regName.c_str());

            std::cout << strMsg << std::endl;
            cnt++;
        }
    }

    // run register test

    dlogPassed = testDcvReg.doRegTest((LTXC::DCVAPI::testMethodEnum)testCrossTalk);

  // clean up the pgid's.
	std::map<int, PinGroupFilter *> ::iterator FilterIter(formatFilterMap.begin());
	while (FilterIter != formatFilterMap.end()) {
		delete (*FilterIter).second;
		++FilterIter;
	}

	std::map<int, utl_IPinML *>     ::iterator PinInfoIter(pinInfoGrpMap.begin());
	while (PinInfoIter != pinInfoGrpMap.end()) {
		delete (*PinInfoIter).second;
		++PinInfoIter;
	}

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

} // end DIGHBRegisterTest()



void REDDRAGONDIGHBCheckRegisters::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void REDDRAGONDIGHBCheckRegisters::TaskSetup() // Hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckRegisters::TaskSetup", "EXIT");
        return;
    }

    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void REDDRAGONDIGHBCheckRegisters::DCVTaskExecute() // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckRegisters::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    GenericDlog::useRegistry(localRegistry);

    GenericDlog::DLogTestTitle("DIGHBCheckRegisters");

    if(!REDDRAGONBase::IsDIGHB)
    {
        for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
        {
            UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
            if (slot != -1)
            {
                if(!isBrickSelected(brickNum))
                    continue;

                StringS dlogMessage;
                dlogMessage = "DSP is not DIGHB. Skipping.";
                TaskPass &= DCV::GenericDlog::DLogPassMessage(slot, 0/*chan*/, 0/*testId*/, dlogMessage, "");
            }
        }
        return;
    }

    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board.
                                  //cout << dighbpins << endl;
    utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);

    TaskPass &= DIGHBRegisterTest(iPins, DIGHB::CHANNELS_PER_SEGMENT, &(REDDRAGONHBDIG_REGTEST[0]));

    // adding pass/fail report to the brick slot, otherwise the pass/fail count will not appear in summary
    for (int brickNum = 1; brickNum <= 2; ++brickNum)
    {
        UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK) brickNum);
        if (RFDIAG.GetBrickSlot((RF_BRICK) brickNum) != -1)
        {
            if(!isBrickSelected(brickNum))
                continue;

            if (TaskPass)
                pDatalogger->DLogPassMessage(slot, 0, 0, "", "");
            else
                pDatalogger->DLogFailMessage(slot, 0, 0, "", "");
        }
    }
}


void REDDRAGONDIGHBCheckRegisters::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
}

void REDDRAGONDIGHBCheckRegisters::UpdateCharParams() // Used to update Char parameters
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(REDDRAGONDIGHBCheckRegisters)


