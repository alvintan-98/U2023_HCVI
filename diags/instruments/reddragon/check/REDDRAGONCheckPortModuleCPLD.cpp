/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
// Description: REDDRAGON DCV source file
#include <string.h>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>
#include <tuple>

#include "REDDRAGONBase.h"
#include "REDDRAGONCheckPortModuleCPLD.h"
#include "REDDRAGONCheckTestIDRegistry.h"
#include "DcvDlogControl.h"
#include "DiagCommonSupport.h"
#include "rf/diag/RFDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "reddragon.h" // for REDDRAGON_BRICK_PORT and REDDRAGON_PORT_MOD_PORT

using namespace std;
using namespace DCV;
using namespace UTL;

////////////////////////////////////////////////////////////////////////////////
// char parameters
namespace
{
BoolS DlogBool;
} // namespace


///////////////////////////////////////////////////////////////////////////////
// Hardware setup should be done here.
void PortModuleCPLD::TaskSetup()
{

    REDDRAGON_TRACE("PortModuleCPLD::TaskSetup", "ENTER")
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("PortModuleCPLD::TaskSetup", "EXIT");
        return;
    }
    
    REDDRAGON_TRACE("PortModuleCPLD::TaskSetup", "EXIT")
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void PortModuleCPLD::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("PortModuleCPLD::TaskCleanup", "ENTER")
    REDDRAGON_TRACE("PortModuleCPLD::TaskCleanup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Initialize Task data
void PortModuleCPLD::InitParams()
{
    // characterization parameters added here.
    REDDRAGON_TRACE("PortModuleCPLD::InitParams", "ENTER")
    REDDRAGON_TRACE("PortModuleCPLD::InitParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleCPLD::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    REDDRAGON_TRACE("PortModuleCPLD::UpdateCharParams", "ENTER")
    REDDRAGON_TRACE("PortModuleCPLD::UpdateCharParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleCPLD::DCVTaskExecute() // Used to execute a Task
{
    REDDRAGON_TRACE("PortModuleCPLD::DCVTaskExecute", "ENTER");

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("PortModuleCPLD::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    ///////////////////////////////////////////////////////////////////////////
    //Use generic datalogger
    DlogBool = true;
    pDatalogger->useRegistry(localRegistry);

    CheckCPLD();

    REDDRAGON_TRACE("PortModuleCPLD::DCVTaskExecute", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Port Module Check CPLD
void PortModuleCPLD::CheckCPLD()
{
    REDDRAGON_TRACE("REDDRAGONCheckPortModule::PortModule_CheckCPLD", "ENTER")

    IntS numDigitsToLog = 2;

    UnsignedS REDDRAGON_Port_CPLD_Version;
    UnsignedS REDDRAGON_Port_test_val_AAAA, REDDRAGON_Port_test_val_5555, REDDRAGON_Port_test_reg;
    UnsignedS limitTarget, limitLow, limitHigh;
    PinM datalogpin;

    StringS rfTitle = "REDDRAGONCheckPortModule_CPLD";
    pDatalogger->DLogTestTitle(rfTitle);
    StringS commentString;

    for (UnsignedS brickNum = 1; brickNum <= 2; ++brickNum)
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK) (unsigned) brickNum) == -1)
            continue;

        if(!isBrickSelected(brickNum))
            continue;

        //for datalogging only
        datalogpin = GetFirstPinForBrick(brickNum);

        for (UnsignedS PortmoduleIndex = 1; PortmoduleIndex <= 4; ++PortmoduleIndex)
        {
            //give same test ID to same measurements in each port

            int testID = 0;

            REDDRAGON_Port_CPLD_Version = RFDIAG.GetPortCPLDRevision(brickNum, PortmoduleIndex);
            GetTaskLimits("REDDRAGON_Port_CPLD_Version", limitTarget, limitLow, limitHigh, 1, 0, 100);
            IO.Print(commentString, "REDDRAGON_Port_CPLD_Version Brick %d,Module %d ", brickNum, PortmoduleIndex);

            if (using_sim)
                REDDRAGON_Port_CPLD_Version = limitTarget;
            DlogBool &= pDatalogger->DLog(testID++, datalogpin, REDDRAGON_Port_CPLD_Version, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_INT, commentString, numDigitsToLog);

            for( auto  const & testValue : vector<UnsignedS>{0x5555,0xAAAA})
            {
                RFDIAG.WritePortTestRegister(brickNum, PortmoduleIndex, testValue);
                UnsignedS readValue = RFDIAG.ReadPortTestRegister(brickNum, PortmoduleIndex);
                IO.Print(commentString, "Register write value: %d Brick %d, Module %d ", testValue, brickNum, PortmoduleIndex);
                if (using_sim)
                    readValue = testValue;
                DlogBool &= pDatalogger->DLog(testID++, datalogpin, readValue, testValue, testValue, testValue, DLOG_SCALE_NONE, DLOG_UNIT_INT, commentString, numDigitsToLog);
            }
        } // For moduleIndex
    } // For Brick

    REDDRAGON_TRACE("REDDRAGONCheckPortModule::PortModule_CheckCPLD", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
UDSTASK_CLASS(PortModuleCPLD)
