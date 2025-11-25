
/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_brd_Port_Expander_Chain_chk.cpp
/// \brief    check if the IO-expander serial chain is complete and that a pattern
///           clocked in at the input can be read back at the output after a few
///           clockcycles. 
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_Port_Expander_Chain_chk.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_Port_Expander_Chain_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int Port1,Port2,BitNo;
    IntM1D PortExp1,PortExp2,PortExp3;
    UTL::PinML mypins = UTL_VOID;

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );

    DLOG::DLogTestTitle("Port Expander Chain Checker",  XMLPARAM_tnStart, XMLPARAM_tnEnd);

    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    int testId=0;

    // Create array for the Number of Fails counter to log
    FloatM1D numberOfFailsToLog(DCVTaskPins().GetNumPins(), XMLPARAM_nrErrorLogs );

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    FloatM1D measPassFail(mypins.GetNumPins(), 0);

    //Clear Chain
    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x3F0000);
    VI_DIAGS().RegWrite(mypins,PCL0_CONFIG, 0xFFFF0000);
    VI_DIAGS().RegWrite(mypins,PCL1_CONFIG, 0xFFFF0000);

    DCVSelectMode(SELECT_PER_PVM);
    DCVSelectFirstPins(mypins);
    //Test PCL0 Connect Bits Check
    for (BitNo=0; BitNo<14; BitNo++)
    {
        VI_DIAGS().RegWrite(mypins,PCL0_CONFIG, 0xFFFF0000 + (1<<BitNo));

        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

        switch(BitNo)
        {
            case 0:  Port1 = 0x00000002; Port2 = 0x00000000; break;
            case 1:  Port1 = 0x00020000; Port2 = 0x00000000; break;
            case 2:  Port1 = 0x00040000; Port2 = 0x00000000; break;
            case 3:  Port1 = 0x00010000; Port2 = 0x00000000; break;
            case 4:  Port1 = 0x00000008; Port2 = 0x00000000; break;
            case 5:  Port1 = 0x00000010; Port2 = 0x00000000; break;
            case 6:  Port1 = 0x00000040; Port2 = 0x00000000; break;
            case 7:  Port1 = 0x00000020; Port2 = 0x00000000; break;
            case 8:  Port1 = 0x00000100; Port2 = 0x00000000; break;
            case 9:  Port1 = 0x00200000; Port2 = 0x00000000; break;
            case 10: Port1 = 0x00000080; Port2 = 0x00000000; break;
            case 11: Port1 = 0x00080000; Port2 = 0x00000000; break;
            case 12: Port1 = 0x00000004; Port2 = 0x00000000; break;
            default: Port1 = 0x00000000; Port2 = 0x00000000; break;
        }
        PortExp1 = VI_DIAGS().RegRead(mypins, PORT_EXP1, 0);
        PortExp2 = VI_DIAGS().RegRead(mypins, PORT_EXP2, 0);

        PinMLIter pItr = mypins.Begin();
        PinM pin(*pItr);
        int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;
            
        if ((PortExp1[SITE_1][0] != Port1) && (PortExp2[SITE_1][0] != Port2))
        {
            measPassFail[SITE_1][GetPinMLIndex(pin)]=1.0;
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(pin)] > 0)
            {
                DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "PORT EXPANDER CHAIN ERROR" , "");
                --numberOfFailsToLog[SITE_1][GetPinMLIndex(pin)];
            }    
        }
    }

    //Test PCL1 Connect Bits Check
    for (BitNo=0; BitNo<14; BitNo++)
    {
        VI_DIAGS().RegWrite(mypins,PCL1_CONFIG, 0xFFFF0000 + (1<<BitNo));

        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

        switch(BitNo)
        {
            case 0:  Port1 = 0x00800000; Port2 = 0x00000000; break;
            case 1:  Port1 = 0x00008000; Port2 = 0x00000000; break;
            case 2:  Port1 = 0x00004000; Port2 = 0x00000000; break;
            case 3:  Port1 = 0x00000400; Port2 = 0x00000000; break;
            case 4:  Port1 = 0x00001000; Port2 = 0x00000000; break;
            case 5:  Port1 = 0x00002000; Port2 = 0x00000000; break;
            case 6:  Port1 = 0x00000800; Port2 = 0x00000000; break;
            case 7:  Port1 = 0x00000200; Port2 = 0x00000000; break;
            case 8:  Port1 = 0x02000000; Port2 = 0x00000000; break;
            case 9:  Port1 = 0x00000001; Port2 = 0x00000000; break;
            case 10: Port1 = 0x00100000; Port2 = 0x00000000; break;
            case 11: Port1 = 0x01000000; Port2 = 0x00000000; break;
            case 12: Port1 = 0x00400000; Port2 = 0x00000000; break;
            default: Port1 = 0x00000000; Port2 = 0x00000000; break;
        }
        PortExp1 = VI_DIAGS().RegRead(mypins, PORT_EXP1, 0);
        PortExp2 = VI_DIAGS().RegRead(mypins, PORT_EXP2, 0);

        PinMLIter pItr = mypins.Begin();
        PinM pin(*pItr);
        int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;
            
        if ((PortExp1[SITE_1][0] != Port1) && (PortExp2[SITE_1][0] != Port2))
        {
            measPassFail[SITE_1][GetPinMLIndex(pin)]=1.0;
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(pin)] > 0)
            {
                DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "PORT EXPANDER CHAIN ERROR" , "");
                --numberOfFailsToLog[SITE_1][GetPinMLIndex(pin)];
            }    
        }
    }
       
    //Test Connect PVM Check
    DCVSelectMode(SELECT_PER_PVM);
    while(DCVSelectNextPins(mypins))
    {
        VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x20002);

        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

        PinMLIter pItr = mypins.Begin();
        PinM pin(*pItr);
        int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;
        
        switch(PinIndex)
        {
            case 0:  Port1 = 0x00000000; Port2 = 0x00000004; break;
            case 1:  Port1 = 0x00000000; Port2 = 0x00000008; break;
            case 2:  Port1 = 0x00000000; Port2 = 0x00000002; break;
            case 3:  Port1 = 0x00000000; Port2 = 0x00000080; break;
            case 4:  Port1 = 0x00000000; Port2 = 0x00000020; break;
            case 5:  Port1 = 0x00000000; Port2 = 0x00000001; break;
            case 6:  Port1 = 0x00000000; Port2 = 0x00000040; break;
            case 7:  Port1 = 0x00000000; Port2 = 0x00000010; break;
            default: Port1 = 0x00000000; Port2 = 0x00000000; break;
        }
        PortExp1 = VI_DIAGS().RegRead(mypins, PORT_EXP1, 0);
        PortExp2 = VI_DIAGS().RegRead(mypins, PORT_EXP2, 0);
        
        VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x10000);
        
        if ((PortExp1[SITE_1][0] != Port1) && (PortExp2[SITE_1][0] != Port2))
        {
            measPassFail[SITE_1][GetPinMLIndex(pin)]=1.0;
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(pin)] > 0)
            {
                DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "CONNECT PVM PORT EXPANDER CHAIN ERROR" , "");
                --numberOfFailsToLog[SITE_1][GetPinMLIndex(pin)];
            }
        }
    }

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    //Clear Chain
    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x3F0000);

    LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

    //Test Connect Force pin to the Calbus
    DCVSelectMode(SELECT_PER_PVM);
    while(DCVSelectNextPins(mypins))
    {
        VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x80008);

        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

        PinMLIter pItr = mypins.Begin();
        PinM pin(*pItr);
        int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;
        
        switch(PinIndex)
        {
            case 0:  Port1 = 0x00000000; Port2 = 0x00000100; break;
            case 1:  Port1 = 0x00000000; Port2 = 0x00000200; break;
            case 2:  Port1 = 0x00000000; Port2 = 0x00000400; break;
            case 3:  Port1 = 0x00000000; Port2 = 0x00000800; break;
            case 4:  Port1 = 0x00000000; Port2 = 0x00001000; break;
            case 5:  Port1 = 0x00000000; Port2 = 0x00002000; break;
            case 6:  Port1 = 0x00000000; Port2 = 0x00004000; break;
            case 7:  Port1 = 0x00000000; Port2 = 0x00008000; break;
            default: Port1 = 0x00000000; Port2 = 0x00000000; break;
        }
        PortExp1 = VI_DIAGS().RegRead(mypins, PORT_EXP1, 0);
        PortExp2 = VI_DIAGS().RegRead(mypins, PORT_EXP2, 0);
        
        VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x80000);
        
        if ((PortExp1[SITE_1][0] != Port1) && (PortExp2[SITE_1][0] != Port2))
        {
            measPassFail[SITE_1][GetPinMLIndex(pin)]=1.0;
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(pin)] > 0)
            {
                DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "CONNECT FORCE PIN PORT EXPANDER CHAIN ERROR" , "");
                --numberOfFailsToLog[SITE_1][GetPinMLIndex(pin)];
            }
        }
    }

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    //Clear Chain
    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x3F0000);

    LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

    //Test Connect CBIT switch
    DCVSelectMode(SELECT_PER_PVM);
    while(DCVSelectNextPins(mypins))
    {
        VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x100010);

        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

        PinMLIter pItr = mypins.Begin();
        PinM pin(*pItr);
        int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;
        
        switch(PinIndex)
        {
            case 0:  Port1 = 0x00000000; Port2 = 0x00010000; break;
            case 1:  Port1 = 0x00000000; Port2 = 0x00020000; break;
            case 2:  Port1 = 0x00000000; Port2 = 0x00040000; break;
            case 3:  Port1 = 0x00000000; Port2 = 0x00080000; break;
            case 4:  Port1 = 0x00000000; Port2 = 0x00100000; break;
            case 5:  Port1 = 0x00000000; Port2 = 0x00200000; break;
            case 6:  Port1 = 0x00000000; Port2 = 0x00400000; break;
            case 7:  Port1 = 0x00000000; Port2 = 0x00800000; break;
            default: Port1 = 0x00000000; Port2 = 0x00000000; break;
        }
        PortExp1 = VI_DIAGS().RegRead(mypins, PORT_EXP1, 0);
        PortExp2 = VI_DIAGS().RegRead(mypins, PORT_EXP2, 0);
        
        VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x100000);
        
        if ((PortExp1[SITE_1][0] != Port1) && (PortExp2[SITE_1][0] != Port2))
        {
            measPassFail[SITE_1][GetPinMLIndex(pin)]=1.0;
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(pin)] > 0)
            {
                DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "CBIT PORT EXPANDER CHAIN ERROR" , "");
                --numberOfFailsToLog[SITE_1][GetPinMLIndex(pin)];
            }
        }
    }

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    //Clear Chain
    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x3F0000);

    LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

    //Test Connect BYPASS switch
    DCVSelectMode(SELECT_PER_PVM);
    while(DCVSelectNextPins(mypins))
    {
        VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x200020);

        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

        PinMLIter pItr = mypins.Begin();
        PinM pin(*pItr);
        int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;
        
        switch(PinIndex)
        {
            case 0:  Port1 = 0x00000000; Port2 = 0x01000000; break;
            case 1:  Port1 = 0x00000000; Port2 = 0x02000000; break;
            case 2:  Port1 = 0x00000000; Port2 = 0x04000000; break;
            case 3:  Port1 = 0x00000000; Port2 = 0x08000000; break;
            case 4:  Port1 = 0x00000000; Port2 = 0x10000000; break;
            case 5:  Port1 = 0x00000000; Port2 = 0x20000000; break;
            case 6:  Port1 = 0x00000000; Port2 = 0x40000000; break;
            case 7:  Port1 = 0x00000000; Port2 = 0x80000000; break;
            default: Port1 = 0x00000000; Port2 = 0x00000000; break;
        }
        PortExp1 = VI_DIAGS().RegRead(mypins, PORT_EXP1, 0);
        PortExp2 = VI_DIAGS().RegRead(mypins, PORT_EXP2, 0);
        
        VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x100000);
        
        if ((PortExp1[SITE_1][0] != Port1) && (PortExp2[SITE_1][0] != Port2))
        {
            measPassFail[SITE_1][GetPinMLIndex(pin)]=1.0;
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(pin)] > 0)
            {
                DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "BYPASS PORT EXPANDER CHAIN ERROR" , "");
                --numberOfFailsToLog[SITE_1][GetPinMLIndex(pin)];
            }
        }
    }
    
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    //Clear Chain
    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, 0x3F0000);

    LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measPassFail,
                                    0,
                                    0,
                                    DLOG::DLOG_SCALE_NONE,
                                    DLOG::DLOG_UNIT_NONE,
                                    "Port Expander Chain Checker"  );

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
