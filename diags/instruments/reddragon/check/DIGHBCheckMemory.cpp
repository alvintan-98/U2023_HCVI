/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DIGHBCheckMemory.cpp
//
// Purpose: Checks the FPGA SoDimm Memory on HB board.
//
// History:
//   20140113 - David Goddard
//
//////////////////////////////////////////////////////////////////////////

#include "DIGHBCheck.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "XDB/Phoenix/derived/registers/HBDIG.h"                // HB registers
#include "config/icpi_dighb/DIGHBGlobals.h"                     // for CHANNELS_PER_SEGMENT
#include "dev/DcvMemory.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                                        // for DCV::GenericDlog::
#include "system/diag/SYSTEMDiag.h"                             // for UTL_SYSTEMDIAG
#include "testerbus/manager/TesterBusIf.h"                 // for TesterBusIf

using namespace LTXC;
using namespace DCV;                                            // for DCV::GenericDLog::
using namespace DCVAPI;


void REDDRAGONDIGHBCheckMemory::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void REDDRAGONDIGHBCheckMemory::TaskSetup() // Hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckMemory::TaskSetup", "EXIT");
        return;
    }

    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void REDDRAGONDIGHBCheckMemory::DCVTaskExecute() // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckMemory::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    GenericDlog::useRegistry(localRegistry);

    GenericDlog::DLogTestTitle("DIGHBCheckMemory");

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

    bool dlogPassed(true);

    utl_IPinML pinToTest;
    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board.
                                  //cout << dighbpins << endl;
    utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);

    // Get test mode
    bool sim_mode = Core::TesterBusIf::isSimMode();

    // Get parameters from SMC+
    int startAddr = 0x0;
    int length = 0x7ffffff;
    int memInc = 0x64000;
    //if ( !DiagSupportLib::GetCharParameter("StartAddr", startAddr)) {
    startAddr = 0x0;
    //}
    //if ( !DiagSupportLib::GetCharParameter("Length", length)) {
    length = 0xffffffff;
    //}
    //if ( !DiagSupportLib::GetCharParameter("Inc", memInc)) {
    //memInc = 1;
    //}

    //==================================================
    // Vector Memory SoDimm Test using testerbus
    //==================================================

    PinGroupFilter filtGrpBySegment(iPins, DIGHB::CHANNELS_PER_SEGMENT);
    utl_IPinML pinInfoGrpBySegment(filtGrpBySegment.PinMLGroup());

    dcvMemoryInfo sodimmMemInfo;
    sodimmMemInfo.memName               = "VMC memory segment1";
    sodimmMemInfo.regAddress            = LTXC::HBDIG::SEG1::HBDIG::MEMDAT_P;
    sodimmMemInfo.regData               = LTXC::HBDIG::SEG1::HBDIG::MEMDAT;
    sodimmMemInfo.testID                = 20000;
    sodimmMemInfo.pinsToTest            = pinInfoGrpBySegment;
    sodimmMemInfo.regAddress_Msk        = 0x7fffffff;
    sodimmMemInfo.regAddress_Wprtct     = 0x0;
    sodimmMemInfo.regData_Msk           = 0xffffffff;
    sodimmMemInfo.regData_Wprtct        = 0x0;
    sodimmMemInfo.segNum                = 1;
    sodimmMemInfo.regFmt                = 0; // DIGHB::CHANNELS_PER_SEGMENT;
    sodimmMemInfo.startAddrToTest       = startAddr;
    sodimmMemInfo.addressInc            = memInc;
    sodimmMemInfo.numberOfFailsToDlog   = 20;
    sodimmMemInfo.numberOfPassesToDlog  = 0;
    if(sim_mode)
    {
        sodimmMemInfo.lengthOfAddressToTest = 32;
    }
    else
    {
        sodimmMemInfo.lengthOfAddressToTest = length;
    }
    for( int i = 0; i < NUMOFPAT; i++ )
    {
        sodimmMemInfo.patternsToTest[i] = true;
    }
    dcvMemory testVmcMemory(sodimmMemInfo);
    dlogPassed = testVmcMemory.doMemTest();


    TaskPass &= (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

    sodimmMemInfo.memName               = "VMC memory segment2";
    sodimmMemInfo.regAddress            = LTXC::HBDIG::SEG2::HBDIG::MEMDAT_P;
    sodimmMemInfo.regData               = LTXC::HBDIG::SEG2::HBDIG::MEMDAT;
    sodimmMemInfo.testID                = 30000;
    sodimmMemInfo.pinsToTest            = pinInfoGrpBySegment;
    sodimmMemInfo.regAddress_Msk        = 0x7fffffff;
    sodimmMemInfo.regAddress_Wprtct     = 0x0;
    sodimmMemInfo.regData_Msk           = 0xffffffff;
    sodimmMemInfo.regData_Wprtct        = 0x0;
    sodimmMemInfo.segNum                = 2;
    sodimmMemInfo.regFmt                = 0; // DIGHB::CHANNELS_PER_SEGMENT;
    sodimmMemInfo.startAddrToTest       = startAddr;
    sodimmMemInfo.addressInc            = memInc;
    sodimmMemInfo.numberOfFailsToDlog   = 20;
    sodimmMemInfo.numberOfPassesToDlog  = 0;
    if(sim_mode)
    {
        sodimmMemInfo.lengthOfAddressToTest = 32;
    }
    else
    {
        sodimmMemInfo.lengthOfAddressToTest = length;
    }
    for( int i = 0; i < NUMOFPAT; i++ )
    {
        sodimmMemInfo.patternsToTest[i] = true;
    }
    dcvMemory testVmcMemory2(sodimmMemInfo);
    dlogPassed = testVmcMemory2.doMemTest();


    TaskPass &= (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;


    //==================================================
    // Vector Memory SoDimm Test using BIST
    //==================================================

    unsigned long ddrBistStatus;
    struct ddrBistDatSel
    {
        StringS   name;
        const int  mode;
    }
    ddrBistDatSel[] =
    {
        { "DDR BIST All ones",							0x6 },
        { "DDR BIST All zeros",							0x4 },
        { "DDR BIST LFSR32 - random shift register",	0x2 },
        { "DDR BIST Alternating Ones and Zeros",		0x0 },
    };


    for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += DIGHB::CHANNELS_PER_SEGMENT )
    {
        IntS slot = (*pinIter).GetSlotNumber()[SITE_1];
        IntS channel = (*pinIter).GetSlotChannel()[SITE_1];

        for( int bistIdx = 0; bistIdx < sizeof(ddrBistDatSel) / sizeof(ddrBistDatSel[0]); ++bistIdx )
        {
            DSPDIAG.Write(*pinIter, (const unsigned short)DDR_BIST_DPTH, DDR_BIST_DPTH_DEPTH_RESET); // reset memory depth = 0x3ffffff0
            DSPDIAG.Write(*pinIter, (const unsigned short)DDR_BIST_CSR, DDR_BIST_CSR_DAT_SEL_WE | ddrBistDatSel[bistIdx].mode | DDR_BIST_CSR_START_RESET);
            int cnt;
            for( cnt = 0; cnt < 1000; ++cnt )
            {
                ddrBistStatus = DSPDIAG.Read(*pinIter, (const unsigned short)DDR_BIST_CSR);
                if(~ddrBistStatus & DDR_BIST_CSR_START_RESET) break;
                TIME.Wait(1e-3); 
            }
            if(ReddragonTrace) cout << "\t cnt: " << cnt << "\t DDR_BIST_CSR: " << hex << uppercase << ddrBistStatus << nouppercase << dec << "\t" << ddrBistDatSel[bistIdx].name << endl;
            int bistResult = (ddrBistStatus & DDR_BIST_CSR_ERR) ? 1 : 0;
            int testID = bistIdx * 100 + 30;
            TaskPass &= GenericDlog::DLog(testID, slot, channel, bistResult, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, ddrBistDatSel[bistIdx].name);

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
    }
    TIME.Wait(10e-3);
}


void REDDRAGONDIGHBCheckMemory::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
}

void REDDRAGONDIGHBCheckMemory::UpdateCharParams() // Used to update Char parameters
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(REDDRAGONDIGHBCheckMemory)


