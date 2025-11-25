// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCheckMonitors.cpp
// Description: CARDINAL DCV source file
//

#include "RAVENCheckMonitors.h"
#include "RAVENCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;


void RAVENCheckMonitors::InitParams() // Used to initialize Task data
{

    // characterization parameters added here.
    RAVEN_TRACE("RAVENCheckMonitors::InitParams", "ENTER")

    // Add Characterization Parameters
    AddCharParameter("PORT_MODULE_CALIBRATE_PA", "TRUE=PORT_MODULE_CALIBRATE_PA", BoolS(false));

    RAVEN_TRACE("RAVENCheckMonitors::InitParams", "EXIT")
}

void RAVENCheckMonitors::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    RAVEN_TRACE("RAVENCheckMonitors::TaskSetup", "ENTER")

    // Hardware setup should be done here.

    // Get Task Parameters
    GetCharParameters();

    RAVEN_TRACE("RAVENCheckMonitors::TaskSetup", "EXIT")
}


void RAVENCheckMonitors::DCVTaskExecute() // Used to execute a Task
{
    RAVEN_TRACE("RAVENCheckMonitors::DCVTaskExecute", "ENTER")

    //Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Set source to a very low power level and mux and port modules to maximum isolation
    int numBricks = RFDIAG.GetNumBricks();
    for( UnsignedS brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        RFDIAG.SetMuxType(RF_MUX_TYPE_QUAD_15G);
        for( UnsignedS portModuleNum = 1; portModuleNum <= 4; ++portModuleNum )
        {
            RFDIAG.SetSourcePort(ravenBrick, portModuleNum, 11e9, minGeneratorLevel, RF_PORT_SRC_MODE_ISOLATED);
        }
        RFDIAG.SetSourceMux(ravenBrick, 1, 11e9, minGeneratorLevel, RF_MUX_ISOLATED);
        TIME.Wait(SourceDelay);
    }

    // Get Task Parameters
    GetCharParameters();

    // Get Task Parameters
    GetTaskParameters();

    if(EnablePortModuleCalibratePA)  PortModule_CalibratePA();

    if(EnableModuleControllerMonitorsCheck) ModuleController_CheckMonitors();   // Check the ModuleController module monitors
    if(EnableMuxMonitorsCheck)              MuxModule_CheckMonitors();          // Check the Mux module monitors
    if(EnablePortMonitorsCheck)             PortModule_CheckMonitors();         // Check the Port module monitors

    RAVEN_TRACE("RAVENCheckMonitors::DCVTaskExecute", "EXIT")
}




// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCheckMonitors::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RAVEN_TRACE("RAVENCheckMonitors::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    RAVEN_TRACE("RAVENCheckMonitors::TaskCleanup", "EXIT")
}

void RAVENCheckMonitors::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    RAVEN_TRACE("RAVENCheckMonitors::UpdateCharParams", "ENTER")

    GetCharParameters();

    RAVEN_TRACE("RAVENCheckMonitors::UpdateCharParams", "EXIT")
}

void RAVENCheckMonitors::ModuleController_CheckMonitors()
{

    //UTL_RFDIAG      RFDIAG;
    int             testID = 2000;
    FloatS          regValue;
    FloatS          expected;
    FloatS          loLimit;
    FloatS          hiLimit;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    StringS         commentString = "DLOGCOMMENT";
    int             numDigits = 3;
    PinM            datalogpin;
    PinML	        ravenPins("ALL_RAVEN"); // All pins from adapter board. 

    struct monitors
    {
        StringS   name;
        DLOG_UNIT_ENUM  baseUnit;
    }
    monitors[] =
    {
        { "RF_BRICK_P3_3V",         DLOG_UNIT_VOLT },
        { "RF_BRICK_P2_5V_FPGA",    DLOG_UNIT_VOLT },
        { "RF_BRICK_P1_2V_FPGA",    DLOG_UNIT_VOLT },
        { "RF_BRICK_P10V_GALI",     DLOG_UNIT_AMP },
    };


    int numBricks = RFDIAG.GetNumBricks();

    for( int brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        datalogpin = GetFirstPinForBrick(ravenBrick);

        pDatalogger->DLogTestTitle("RAVENCheckModuleControllerMonitors");

        for( int monitorIndex = 0; monitorIndex < sizeof(monitors) / sizeof(monitors[0]); ++monitorIndex )
        {
            testID = 1000 * ravenBrick + 10 * monitorIndex;
            //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
            regValue = RFDIAG.ReadBrickMonitor(ravenBrick, (RF_BRICK_MONITOR)monitorIndex);
            //RFDIAG.SetDebug(RF_DEBUG_OFF);
            GetTaskLimits(monitors[monitorIndex].name, expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "%s, Brick%i ", monitors[monitorIndex].name, (UnsignedS)ravenBrick);
            //DcvDlogControl::SetStdfEnable(false);
            //TaskPass &= pDatalogger->DLog(testID, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits);
            //DcvDlogControl::SetStdfEnable(true);
            TaskPass &= pDatalogger->DLog(testID, datalogpin, using_sim ? expected : regValue, expected, loLimit - 0.1, hiLimit + 0.1, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits);
        } // end for monitors
    } // for brick

} // RAVENCheckMonitors::CheckMonitors()


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                  Mux module Monitor Check
//                  Read each monitor and datalog
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCheckMonitors::MuxModule_CheckMonitors() 
{
    RAVEN_TRACE("RAVENCheckMonitors::MuxModule_CheckMonitors", "ENTER")

    UnsignedS  MaxBricks = RFDIAG.GetNumBricks();
    IntS baseTestId = 0;
    FloatS WaitTime = 10e-3;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE;
    IntS testID;
    UnsignedS RFModuleIndex;
    IntS numDigits = 3;
    PinM datalogpin;

    FloatS limitTarget, limitLow, limitHigh;
    StringS commentString;
    FloatS    monitorValue;
    struct monitors
    {
        StringS         name;
        RFMuxMonitorS  Enum;
        StringS         units;
        DLOG_UNIT_ENUM  Dlogunits;
    }
    mon[] =
    {
        { "RF_MUX_TEMP_1"           ,  RF_MUX_TEMP_1           ,  "C", DLOG_UNIT_DEGREE },
        { "RF_MUX_VDD_AMP1"         ,  RF_MUX_VDD_AMP1         ,  "A", DLOG_UNIT_AMP   },
        { "RF_MUX_VDD_AMP2"         ,  RF_MUX_VDD_AMP2         ,  "A", DLOG_UNIT_AMP   },
    };
    const int MaxMonitors = sizeof(mon) / sizeof(mon[0]);

    //****************************************************************************************************
    //********************                     Check Mux Monitors                   *********************
    //****************************************************************************************************

    pDatalogger->DLogTestTitle("RAVENCheckMuxMonitors");

    int numBricks = RFDIAG.GetNumBricks();

    for( UnsignedS brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        datalogpin = GetFirstPinForBrick(ravenBrick);

        testID = baseTestId; // + ravenBrick*1000 + moduleIndex*100;
        for( int monIndex = 0; monIndex < MaxMonitors; ++monIndex )
        {
            monitorValue = RFDIAG.ReadMuxMonitor(ravenBrick, 0, mon[monIndex].Enum);
            GetTaskLimits(mon[monIndex].name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
            IO.Print(commentString,  "\t%s , Brick %d ", mon[monIndex].name,  ravenBrick);
            if(using_sim) monitorValue = limitTarget;

            //disable log to stdf file
            //DcvDlogControl::SetStdfEnable(false);
            TaskPass &= pDatalogger->DLog(testID, datalogpin, monitorValue, limitTarget, limitLow, limitHigh, displayScaling, mon[monIndex].Dlogunits, commentString, numDigits);
            //++testID;
            //Enable Log to stdf file.
            //DcvDlogControl::SetStdfEnable(true);
            //Enable Log to stdf file.
            //TaskPass &= pDatalogger->DLog(testID, datalogpin, monitorValue, limitTarget, -500.0, 500.0, displayScaling, mon[monIndex].Dlogunits, commentString, numDigits);
            ++testID;
        } //for monIndex
        pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer
    } //for ravenBrick
    RAVEN_TRACE("RAVENCheckMonitors::MuxModule_CheckMonitors", "EXIT")
} //end of monitor test


void RAVENCheckMonitors::PortModule_CalibratePA()
{
    RAVEN_TRACE("RAVENCheckMonitors::PortModule_CalibratePA", "ENTER")
    PinM datalogpin;
    UnsignedS PACurrent = 180;
    UnsignedS moduleIndex = 1;

    int numBricks = RFDIAG.GetNumBricks();

    for( UnsignedS brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        //for datalogging only
        datalogpin = GetFirstPinForBrick(ravenBrick);

        for( UnsignedS portModuleNum = 1; portModuleNum <= 4; ++portModuleNum )
        {
            cout << "Calibrating PortModule PA.\tBrick: " << ravenBrick << "\tModule: " << portModuleNum << ".\t PA Target Current =  " << PACurrent << "mA" << endl;
            RFDIAG.CalibratePA(ravenBrick, portModuleNum, RF_PORT_DIG_POT_1_CH_1);
        } //For module
    } //For Brick
    RAVEN_TRACE("RAVENCheckMonitors::PortModule_CalibratePA", "EXIT")
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                  Port module Monitor Check
//                  Read each monitor and datalog
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCheckMonitors::PortModule_CheckMonitors() 
{
    RAVEN_TRACE("RAVENCheckMonitors::PortModule_CheckMonitors", "ENTER")

    UnsignedS  MaxBricks = RFDIAG.GetNumBricks();
    IntS baseTestId = 0;
    FloatS WaitTime = 10e-3;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE;
    IntS testID;
    UnsignedS RFModuleIndex;
    IntS numDigits = 3;
    PinM datalogpin;

    FloatS limitTarget, limitLow, limitHigh;
    StringS commentString;
    FloatS    monitorValue;
    struct monitors
    {
        StringS         name;
        RFPortMonitorS  Enum;
        StringS         units;
        DLOG_UNIT_ENUM  Dlogunits;
    }
    mon[] =
    {
        { "RF_PORT_P7V_IF_AMP1_U88" ,  RF_PORT_P7V_IF_AMP1_U88 ,  "V", DLOG_UNIT_VOLT   },
        { "RF_PORT_P5V"             ,  RF_PORT_P5V             ,  "V", DLOG_UNIT_VOLT   },
        { "RF_PORT_P2_7V"           ,  RF_PORT_P2_7V           ,  "V", DLOG_UNIT_VOLT   },
        { "RF_PORT_P3_3V_B2"        ,  RF_PORT_P3_3V_B2        ,  "V", DLOG_UNIT_VOLT   },
        { "RF_PORT_P3_3V_B3"        ,  RF_PORT_P3_3V_B3        ,  "V", DLOG_UNIT_VOLT   },
        { "RF_PORT_LO_AMP1_U91"     ,  RF_PORT_LO_AMP1_U91     ,  "A", DLOG_UNIT_AMP    },
        { "RF_PORT_LO_AMP2_U99"     ,  RF_PORT_LO_AMP2_U99     ,  "A", DLOG_UNIT_AMP    },
        { "RF_PORT_IF_AMP1_U88"     ,  RF_PORT_IF_AMP1_U88     ,  "A", DLOG_UNIT_AMP    },
        { "RF_PORT_IF_AMP2_U89"     ,  RF_PORT_IF_AMP2_U89     ,  "A", DLOG_UNIT_AMP    },
        { "RF_PORT_VDD_AMP2"        ,  RF_PORT_VDD_AMP2        ,  "A", DLOG_UNIT_AMP    },
        { "RF_PORT_VDD_U93"         ,  RF_PORT_VDD_U93         ,  "A", DLOG_UNIT_AMP    },
        { "RF_PORT_TEMP_4"          ,  RF_PORT_TEMP_4          ,  "C", DLOG_UNIT_DEGREE },
        { "RF_PORT_TEMP_5"          ,  RF_PORT_TEMP_5          ,  "C", DLOG_UNIT_DEGREE },
        { "RF_PORT_DET_1"           ,  RF_PORT_DETECTOR_1      ,  "V", DLOG_UNIT_VOLT   },
        { "RF_PORT_DET_4"           ,  RF_PORT_DETECTOR_4      ,  "V", DLOG_UNIT_VOLT   },
        { "RF_PORT_DET_5"           ,  RF_PORT_DETECTOR_5      ,  "V", DLOG_UNIT_VOLT   },
    };
    const int MaxMonitors = sizeof(mon) / sizeof(mon[0]);

    //****************************************************************************************************
    //********************                     Check Port Monitors                   *********************
    //****************************************************************************************************

    StringS rfTitle = "RAVENCheckPortMonitors";
    pDatalogger->DLogTestTitle(rfTitle);

    int numBricks = RFDIAG.GetNumBricks();

    for( UnsignedS brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        datalogpin = GetFirstPinForBrick(ravenBrick);

       for( UnsignedS moduleIndex = 1; moduleIndex <= 4; ++moduleIndex )
        {

            testID = baseTestId; // + ravenBrick*1000 + moduleIndex*100;
            for( int monIndex = 0; monIndex < MaxMonitors; ++monIndex )
            {
                monitorValue = RFDIAG.ReadPortMonitor(ravenBrick, moduleIndex, mon[monIndex].Enum);
                GetTaskLimits(mon[monIndex].name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                IO.Print(commentString,  "\t%s , Brick %d Module %d ", mon[monIndex].name,  ravenBrick, moduleIndex);
                if(using_sim) monitorValue = limitTarget;

                //disable log to stdf file
                //DcvDlogControl::SetStdfEnable(false);
                TaskPass &= pDatalogger->DLog(testID, datalogpin, monitorValue, limitTarget, limitLow, limitHigh, displayScaling, mon[monIndex].Dlogunits, commentString, numDigits);
                //++testID;
                //Enable Log to stdf file.
                //DcvDlogControl::SetStdfEnable(true);
                //Enable Log to stdf file.
                //TaskPass &= pDatalogger->DLog(testID, datalogpin, monitorValue, limitTarget, -500.0, 500.0, displayScaling, mon[monIndex].Dlogunits, commentString, numDigits);
                ++testID;
            } //for monIndex
            pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer
        } //for moduleIndex
    } //for ravenBrick
    RAVEN_TRACE("RAVENCheckMonitors::PortModule_CheckMonitors", "EXIT")
} //end of monitor test

//------------------------------------------------------------------------------------------------------------------------------
//-------------------------        Get the Charaacterisation parameters           ----------------------------------------------
// -----------------------------------------------------------------------------------------------------------------------------
void RAVENCheckMonitors::GetCharParameters()
{

    // PORT_MODULE_CALIBRATE_PA
    EnablePortModuleCalibratePA = false;
    if(!GetCharParameter("PORT_MODULE_CALIBRATE_PA", EnablePortModuleCalibratePA))
    {
        cout << "Internal Error: Characaterization Parameter PORT_MODULE_CALIBRATE_PA not found" << endl;
    }
    RAVEN_TRACE("EnablePortModuleCalibratePA = ", EnablePortModuleCalibratePA)
}

void RAVENCheckMonitors::GetTaskParameters()
{
    RAVEN_TRACE("RAVENCheckMonitors::GetTaskParameters",  "ENTER")

    GetTaskParameter( "EnableModuleControllerMonitorsCheck", EnableModuleControllerMonitorsCheck, 0);
    RAVEN_TRACE("EnableModuleControllerMonitorsCheck = ",  EnableModuleControllerMonitorsCheck)

    GetTaskParameter( "EnableMuxMonitorsCheck", EnableMuxMonitorsCheck, 0);
    RAVEN_TRACE("EnableMuxMonitorsCheck = ",  EnableMuxMonitorsCheck)

    GetTaskParameter( "EnablePortMonitorsCheck", EnablePortMonitorsCheck, 0);
    RAVEN_TRACE("EnablePortMonitorsCheck = ",  EnablePortMonitorsCheck)

    RAVEN_TRACE("RAVENCheckMonitors::GetTaskParameters",  "EXIT")
} // GetTaskParameters


UDSTASK_CLASS(RAVENCheckMonitors)
