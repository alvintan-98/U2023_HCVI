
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
/// \file     vis72_brd_Power_Monitor_chk.cpp
/// \brief    check if all main power-supplys are available by reading out the
///           Maxim-ic which checks the voltages of the system.
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include "vis72_brd_Power_Monitor_chk.h"
#include "dev/DcvPowerMonitor.h" 

using namespace LTXC; 
using namespace DCVAPI; 

namespace /*unnamed*/ { 

    // The limit values in this structure are initialized to at compile time. 
    // The XML limits are filled in during Execute() 
    dcvPwrMonChInfo mon1Channels[] = 
    { 
        {   /* channel  */ 0, 
            /* name     */ "SEQA_Ch1_P5V0", 
            /* expected */ 2.50, 
            /* loLim    */ 2.35, 
            /* hiLim    */ 2.65 
        }, 
        {   /* channel  */ 1, 
            /* name     */ "SEQA_Ch2_P0V9", 
            /* expected */ 0.90, 
            /* loLim    */ 0.75, 
            /* hiLim    */ 1.05 
        }, 
        {   /* channel  */ 2, 
            /* name     */ "SEQA_Ch3_P1V1", 
            /* expected */ 1.10, 
            /* loLim    */ 0.95, 
            /* hiLim    */ 1.25 
        }, 
        {   /* channel  */ 3, 
            /* name     */ "SEQA_Ch4_P1V2_DPS1", 
            /* expected */ 1.20, 
            /* loLim    */ 1.05, 
            /* hiLim    */ 1.35 
        }, 
        {   /* channel  */ 4, 
            /* name     */ "SEQA_Ch5_P1V2_DPS2", 
            /* expected */ 1.20, 
            /* loLim    */ 1.05, 
            /* hiLim    */ 1.35 
        }, 
        //
        // Channel 5 is not connected (Was TMU FPGA)
        //
        {   /* channel  */ 6, 
            /* name     */ "SEQA_Ch7_P1V5", 
            /* expected */ 1.50, 
            /* loLim    */ 1.35, 
            /* hiLim    */ 1.65 
        }, 
        {   /* channel  */ 7, 
            /* name     */ "SEQA_Ch8_P1V8", 
            /* expected */ 1.80, 
            /* loLim    */ 1.65, 
            /* hiLim    */ 1.95 
        }, 
        {   /* channel  */ 8, 
            /* name     */ "SEQA_Ch9_P2V5", 
            /* expected */ 2.50, 
            /* loLim    */ 2.35, 
            /* hiLim    */ 2.65 
        },
        //
        // Channel 9 is not connected 
        //
        {   /* channel  */ 10, 
            /* name     */ "SEQA_Ch11_P3V3", 
            /* expected */ 3.30, 
            /* loLim    */ 3.15, 
            /* hiLim    */ 3.45 
        }, 
        {   /* channel  */ 11, 
            /* name     */ "SEQA_Ch12_Seq_B_Pass", 
            /* expected */ 2.60, 
            /* loLim    */ 2.35, 
            /* hiLim    */ 2.75 
        } 
    }; 

    /*const*/ dcvPwrMonChInfo mon2Channels[] = 
    { 
        {   /* channel  */ 0, 
            /* name     */ "SEQB_Ch1_P24V0 R1=8660 R2=1000", 
            /* expected */ 2.48, 
            /* loLim    */ 2.33, 
            /* hiLim    */ 2.63 
        }, 
        {   /* channel  */ 1, 
            /* name     */ "SEQB_Ch2_P9V6 R1=2800 R2=1000", 
            /* expected */ 2.52, 
            /* loLim    */ 2.37, 
            /* hiLim    */ 2.67 
        }, 
        {   /* channel  */ 2, 
            /* name     */ "SEQB_Ch3_P6V3 R1=1500 R2=1000", 
            /* expected */ 2.52, 
            /* loLim    */ 2.37, 
            /* hiLim    */ 2.67 
        }, 
        {   /* channel  */ 3, 
            /* name     */ "SEQB_Ch4_N9V0 R1=2150 R2=10000 VRef=P5V", 
            /* expected */ 2.52, 
            /* loLim    */ 2.37, 
            /* hiLim    */ 2.67 
        }, 
        {   /* channel  */ 4, 
            /* name     */ "SEQB_Ch5_N3V0 R1=4530 R2=10000 VRef=P5V", 
            /* expected */ 2.50, 
            /* loLim    */ 2.35, 
            /* hiLim    */ 2.65 
        }, 
        {   /* channel  */ 5, 
            /* name     */ "SEQB_Ch6_P5V0_RAIL", 
            /* expected */ 5.00, 
            /* loLim    */ 4.85, 
            /* hiLim    */ 5.15 
        }
        //
        // Channel 6 is not connected 
        // Channel 7 is not connected 
        // Channel 8 is not connected 
        // Channel 9 is not connected 
        // Channel 10 is not connected 
        // Channel 11 is not connected 
        //
    }; 
    
    size_t sizeof_mon1 = sizeof(mon1Channels) / sizeof(mon1Channels[0]); 
    size_t sizeof_mon2 = sizeof(mon2Channels) / sizeof(mon2Channels[0]); 
}; 

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_Power_Monitor_chk::RunTask()
{
    bool testPassed(true); 
    bool retrieveXmlParams( true );
    PinML pins;
    
    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );  

    DLOG::DLogTestTitle("Power Monitor Checker", XMLPARAM_tnStart, XMLPARAM_tnEnd);
     
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( pins );
        DLOG::DLogFailMessage( (*pins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    //retrieve the XML-limits for the powermonitor-1
    for(int i = 0; i < sizeof_mon1; i++ )
    {
        double expected = mon1Channels[i].voltageExpt;
        double lowLimit = mon1Channels[i].volLowLimit;
        double highLimit = mon1Channels[i].volHighLimit;
        DiagSupportAPI::GetTaskLimits( mon1Channels[i].voltageName.c_str() ,  mon1Channels[i].voltageExpt , mon1Channels[i].volLowLimit,mon1Channels[i].volHighLimit, expected , lowLimit, highLimit ); 
    }
    
    for(int i = 0; i < sizeof_mon2; i++ )
    {
        double expected = mon2Channels[i].voltageExpt;
        double lowLimit = mon2Channels[i].volLowLimit;
        double highLimit = mon2Channels[i].volHighLimit;
        DiagSupportAPI::GetTaskLimits( mon2Channels[i].voltageName.c_str() ,  mon2Channels[i].voltageExpt , mon2Channels[i].volLowLimit, mon2Channels[i].volHighLimit, expected , lowLimit, highLimit ); 
    }


    dcvPwrMonInfo pwrMonInfo1 = { 
        /* partName      */ "MAX16046", 
        /* busName       */ "CpiB2", 
        /* devAddr       */ 0xA0, 
        /* numOfChToTest */ sizeof_mon1, 
        /* channels      */ mon1Channels 
    }; 

    dcvPwrMonInfo pwrMonInfo2 = { 
        /* partName      */ "MAX16046", 
        /* busName       */ "CpiB2", 
        /* devAddr       */ 0xA4, 
        /* numOfChToTest */ sizeof_mon2, 
        /* channels      */ mon2Channels 
    }; 
    
    std::set<int> boards_done;
    
    // get the first pins of the selected boards
    DCVSelectMode(SELECT_SERIAL);
    while(DCVSelectNextPins(pins))
    {
        int slotnr = GetSlotNumber(pins[0]);
        if(boards_done.find(slotnr) == boards_done.end())
        {
            boards_done.insert(slotnr);
            utl_IPinML ipins = UTL_GetInternalPinML(pins[0]);
            testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo1, ipins); 
            testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo2, ipins);
        }
    }
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL; 
}
