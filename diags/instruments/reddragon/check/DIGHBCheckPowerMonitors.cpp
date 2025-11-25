/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DIGHBCheckPowerMonitors.cpp
//
// Purpose: Checks the power supply monitors on HB board.
//
// History:
//   20140113 - David Goddard
//
//////////////////////////////////////////////////////////////////////////

#include "DIGHBCheck.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "genericDlog.h"      // for GenericDlog::
#include "dev/DcvPowerMonitor.h"
#include "core/testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using namespace DCV;                                            // for DCV::GenericDLog::
using namespace DCVAPI;

namespace /*unnamed*/
{

    // The limit values in this structure are initialized to at compile time.
    // The XML limits are filled in during Execute()
    
    // Xseries DIGHB     
    dcvPwrMonChInfo mon1Channels[] =
    {
        {   /* channel  */ 0,
            /* name     */ "P0V9_CPIN_MON",
            /* expected */ 0.9,
            /* loLim    */ 0.75,
            /* hiLim    */ 1.05
        },
        {   /* channel  */ 1,
            /* name     */ "P1V5_MON",
            /* expected */ 1.5,
            /* loLim    */ 1.4,
            /* hiLim    */ 1.65
        },
        {   /* channel  */ 2,
            /* name     */ "P2V5_CPIN_MON",
            /* expected */ 2.5,
            /* loLim    */ 2.25,
            /* hiLim    */ 2.75
        },
        {   /* channel  */ 3,
            /* name     */ "P1V8_MON",
            /* expected */ 1.8,
            /* loLim    */ 1.6,
            /* hiLim    */ 2.0
        },
        {   /* channel  */ 4,
            /* name     */ "P1V1_CPIN_MON",
            /* expected */ 1.1,
            /* loLim    */ 0.95,
            /* hiLim    */ 1.2
        },
        // Channel 5 is not used.
        {   /* channel  */ 6,
            /* name     */ "P1V35_MON",
            /* expected */ 1.35,
            /* loLim    */ 1.25,
            /* hiLim    */ 1.6
        },
        {   /* channel  */ 7,
            /* name     */ "P1V0_MON",
            /* expected */ 1.0,
            /* loLim    */ 0.85,
            /* hiLim    */ 1.15
        },
        // Channels 8 and 9 not used.
        {   /* channel  */ 10,
            /* name     */ "P1V2_MON",
            /* expected */ 1.2,
            /* loLim    */ 1.1,
            /* hiLim    */ 1.35
        },
        {   /* channel  */ 11,
            /* name     */ "SEQ_B_MON",
            /* expected */ 2.6,
            /* loLim    */ 1.4,
            /* hiLim    */ 5.5
        }
    };

    const dcvPwrMonChInfo mon2Channels[] =
    {
        // Channel 0 is not used.
        {   /* channel  */ 1,
            /* name     */ "P2V0_FPGA1_MON",
            /* expected */ 2.00,
            /* loLim    */ 1.80,
            /* hiLim    */ 2.20
        },
        {   /* channel  */ 2,
            /* name     */ "P2V0_FPGA2_MON",
            /* expected */ 2.00,
            /* loLim    */ 1.80,
            /* hiLim    */ 2.20
        },
        {   /* channel  */ 3,
            /* name     */ "P2V5_FPGA_MON",
            /* expected */ 2.5,
            /* loLim    */ 2.25,
            /* hiLim    */ 2.75
        },
        {   /* channel  */ 4,
            /* name     */ "P3V3_FPGA1_MON",
            /* expected */ 3.3,
            /* loLim    */ 3.15,
            /* hiLim    */ 3.45
        },
        {   /* channel  */ 5,
            /* name     */ "P3V3_FPGA2_MON",
            /* expected */ 3.3,
            /* loLim    */ 3.15,
            /* hiLim    */ 3.45
        }
        // Channels 6 thru 11 not used.
    };
    unsigned int sizeof_mon1 = static_cast<unsigned int>(sizeof(mon1Channels) / sizeof(mon1Channels[0]));
    unsigned int sizeof_mon2 = static_cast<unsigned int>(sizeof(mon2Channels) / sizeof(mon2Channels[0]));

    dcvPwrMonInfo pwrMonInfo1 = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA0,
        /* numOfChToTest */ static_cast<unsigned long>(sizeof_mon1),
        /* channels      */ mon1Channels
    };

    dcvPwrMonInfo pwrMonInfo2 = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA4,
        /* numOfChToTest */ static_cast<unsigned long>(sizeof_mon2),
        /* channels      */ mon2Channels
    };

    // DMDx DIGHB     
    dcvPwrMonChInfo mon1ChannelsDMDx[] =
    {
        {   /* channel  */ 0,
            /* name     */ "48V_I_SENSE",
            /* expected */ 0.072,
            /* loLim    */ 0.0,
            /* hiLim    */ 0.420
        },
        {   /* channel  */ 1,
            /* name     */ "INST_PWR_GOOD",
            /* expected */ 2.5,
            /* loLim    */ 2.25,
            /* hiLim    */ 2.75
        },
        // Channel 2 is not used.
        {   /* channel  */ 3,
            /* name     */ "N5V0BI_MON",
            /* expected */ 3.0,
            /* loLim    */ 2.75,
            /* hiLim    */ 3.25
        },
        {   /* channel  */ 4,
            /* name     */ "P10V5BI_MON",
            /* expected */ 3.4,
            /* loLim    */ 3.15,
            /* hiLim    */ 3.65
        },
        {   /* channel  */ 5,
            /* name     */ "P5VBI_MON",
            /* expected */ 5.0,
            /* loLim    */ 4.75,
            /* hiLim    */ 5.25
        },
        {   /* channel  */ 6,
            /* name     */ "P0V9BI_MON",
            /* expected */ 0.9,
            /* loLim    */ 0.75,
            /* hiLim    */ 1.05
        },
        {   /* channel  */ 7,
            /* name     */ "P2V5BI_MON", 
            /* expected */ 2.5,
            /* loLim    */ 2.25,
            /* hiLim    */ 2.75
        },
        {   /* channel  */ 8,
            /* name     */ "P1V8BI_MON",
            /* expected */ 1.8,
            /* loLim    */ 1.55,
            /* hiLim    */ 2.05
        },
        {   /* channel  */ 9,
            /* name     */ "P1V5BI_MON",
            /* expected */ 1.5,
            /* loLim    */ 1.25,
            /* hiLim    */ 1.75
        },
        {   /* channel  */ 10,
            /* name     */ "P1V1BI_MON",
            /* expected */ 1.1,
            /* loLim    */ 0.85,
            /* hiLim    */ 1.35
        },
        {   /* channel  */ 11,
            /* name     */ "P3V3BI_MON",
            /* expected */ 3.3,
            /* loLim    */ 3.05,
            /* hiLim    */ 3.55
        }
    };

    const dcvPwrMonChInfo mon2ChannelsDMDx[] =
    {
        // Channel 0 is not used.
        {   /* channel  */ 0,
            /* name     */ "P1V0_MON",
            /* expected */ 1.00,
            /* loLim    */ 0.80,
            /* hiLim    */ 1.20
        },
        {   /* channel  */ 1,
            /* name     */ "P1V5_MON",
            /* expected */ 1.50,
            /* loLim    */ 1.25,
            /* hiLim    */ 1.75
        },
        {   /* channel  */ 2,
            /* name     */ "P1V8_MON",
            /* expected */ 1.8,
            /* loLim    */ 1.55,
            /* hiLim    */ 2.05
        },
        {   /* channel  */ 3,
            /* name     */ "P2V5_FPGA_MON",
            /* expected */ 2.5,
            /* loLim    */ 2.25,
            /* hiLim    */ 2.75
        },
        {   /* channel  */ 4,
            /* name     */ "P2V0_FPGA1_MON",
            /* expected */ 2.0,
            /* loLim    */ 1.75,
            /* hiLim    */ 2.25
        },
        {   /* channel  */ 5,
            /* name     */ "P2V0_FPGA2_MON",
            /* expected */ 2.0,
            /* loLim    */ 1.75,
            /* hiLim    */ 2.25
        },
        {   /* channel  */ 6,
            /* name     */ "P3V3_FPGA1_MON",
            /* expected */ 3.30,
            /* loLim    */ 3.05,
            /* hiLim    */ 3.55
        },
        {   /* channel  */ 7,
            /* name     */ "P3V3_FPGA2_MON",
            /* expected */ 3.30,
            /* loLim    */ 3.05,
            /* hiLim    */ 3.55
        }
        // Channels 8 thru 11 not used.
    };
    size_t sizeof_mon1_DMDx = sizeof(mon1ChannelsDMDx) / sizeof(mon1ChannelsDMDx[0]);
    size_t sizeof_mon2_DMDx = sizeof(mon2ChannelsDMDx) / sizeof(mon2ChannelsDMDx[0]);

    dcvPwrMonInfo pwrMonInfo1DMDx = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA0,
        /* numOfChToTest */ sizeof_mon1_DMDx,
        /* channels      */ mon1ChannelsDMDx
    };

    dcvPwrMonInfo pwrMonInfo2DMDx = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA4,
        /* numOfChToTest */ sizeof_mon2_DMDx,
        /* channels      */ mon2ChannelsDMDx
    };

};


void REDDRAGONDIGHBCheckPowerMonitors::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void REDDRAGONDIGHBCheckPowerMonitors::TaskSetup() // Hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckPowerMonitors::TaskSetup", "EXIT");
        return;
    }

    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void REDDRAGONDIGHBCheckPowerMonitors::DCVTaskExecute() // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckPowerMonitors::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    GenericDlog::useRegistry(localRegistry);

    GenericDlog::DLogTestTitle("DIGHBCheckPowerMonitors");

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

    std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

    // Get the limits from the .xml file
    dcvPwrMonChInfo *info = (systemType.compare("PHX")==0 ? mon1ChannelsDMDx : mon1Channels);

    for( unsigned int i = 0; i < sizeof_mon1; i++, info++ )
    {
        std::string limitName("Limit");
        limitName += info->voltageName;
        StringS VoltageName = limitName.c_str();
        FloatS Expected = info->voltageExpt;
        FloatS LoLim = info->volLowLimit;
        FloatS HiLim = info->volHighLimit;
        FloatS VoltageExpt = info->voltageExpt;
        FloatS VolLowLimit = info->volLowLimit;
        FloatS VolHighLimit = info->volHighLimit;

        bool foundLimit = GetTaskLimits(
           VoltageName, Expected, LoLim, HiLim,
           VoltageExpt, VolLowLimit, VolHighLimit);

        REDDRAGON_TRACE( "limitName", limitName)
        REDDRAGON_TRACE( "foundLimit", foundLimit)
        if(!foundLimit)
        {
#if 0
            std::cout << "Error in REDDRAGONDIGHBCheckPowerMonitors: Could not find limit " << '"' << limitName << '"' << " in XML file." << std::endl;
#endif
        }
    }

    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board.
    REDDRAGON_TRACE( "dighbpins", dighbpins)

    utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);

    if( systemType.compare("PHX") == 0 )
    {
        TaskPass &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo1DMDx, iPins);
        TaskPass &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo2DMDx, iPins);
    }
    else // Xseries 
    {
        TaskPass &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo1, iPins);
        TaskPass &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo2, iPins);
    }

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


void REDDRAGONDIGHBCheckPowerMonitors::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
}

void REDDRAGONDIGHBCheckPowerMonitors::UpdateCharParams() // Used to update Char parameters
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(REDDRAGONDIGHBCheckPowerMonitors)

