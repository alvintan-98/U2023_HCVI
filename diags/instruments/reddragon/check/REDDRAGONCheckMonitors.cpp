// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCheckMonitors.cpp
// Description: CARDINAL DCV source file
//

#include "REDDRAGONCheckMonitors.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                    // for GNUPlotSV
#include "DcvDlogControl.h"

using namespace DCV;


void REDDRAGONCheckMonitors::InitParams() // Used to initialize Task data
{

    // characterization parameters added here.
    REDDRAGON_TRACE("REDDRAGONCheckMonitors::InitParams", "ENTER")

    // Add Characterization Parameters
    AddCharParameter("PORT_MODULE_CALIBRATE_PA", "TRUE=Enable calibration of power amplifier on the TX source path", BoolS(false));

    REDDRAGON_TRACE("REDDRAGONCheckMonitors::InitParams", "EXIT")
}

void REDDRAGONCheckMonitors::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    REDDRAGON_TRACE("REDDRAGONCheckMonitors::TaskSetup", "ENTER")

    // Hardware setup should be done here.
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckMonitors::TaskSetup", "EXIT");
        return;
    }

    // Get Task Parameters
    GetCharParameters();

    REDDRAGON_TRACE("REDDRAGONCheckMonitors::TaskSetup", "EXIT")
}


void REDDRAGONCheckMonitors::DCVTaskExecute() // Used to execute a Task
{
    REDDRAGON_TRACE("REDDRAGONCheckMonitors::DCVTaskExecute", "ENTER")
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckMonitors::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    //Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Set source to a very low power level and mux and port modules to maximum isolation
    for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;

        if(!isBrickSelected(brickNum))
            continue;
        for( UnsignedS portModuleNum = 1; portModuleNum <= 4; ++portModuleNum )
        {
            RFDIAG.SetPortSrcInput(brickNum, portModuleNum, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
            RFDIAG.SetPortRcvRF(brickNum, portModuleNum, UTL_VOID, UTL_VOID, UTL_VOID, true, UTL_VOID);
        }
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

    REDDRAGON_TRACE("REDDRAGONCheckMonitors::DCVTaskExecute", "EXIT")
}




// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCheckMonitors::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCheckMonitors::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    // if (CARDINALBase::AutoCalLbStatus == RF_AUTOCAL_OK )
    // RF.SetAutoCalLoadBoardExternalSourceOff();

    REDDRAGON_TRACE("REDDRAGONCheckMonitors::TaskCleanup", "EXIT")
}

void REDDRAGONCheckMonitors::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    REDDRAGON_TRACE("REDDRAGONCheckMonitors::UpdateCharParams", "ENTER")

    GetCharParameters();

    REDDRAGON_TRACE("REDDRAGONCheckMonitors::UpdateCharParams", "EXIT")
}

void REDDRAGONCheckMonitors::ModuleController_CheckMonitors()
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
    PinML	        reddragonPins("ALL_RED_DRAGON"); // All pins from adapter board. 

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

    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;
        if(!isBrickSelected(brickNum))
            continue;

        datalogpin = GetFirstPinForBrick(brickNum);

        pDatalogger->DLogTestTitle("REDDRAGONCheckModuleControllerMonitors");

        for( int monitorIndex = 0; monitorIndex < sizeof(monitors) / sizeof(monitors[0]); ++monitorIndex )
        {
            testID = 1000 * brickNum + 10 * monitorIndex;
            //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
            regValue = RFDIAG.ReadBrickMonitor(brickNum, (RF_BRICK_MONITOR)monitorIndex);
            //RFDIAG.SetDebug(RF_DEBUG_OFF);
            GetTaskLimits(monitors[monitorIndex].name, expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "%s, Brick%i ", monitors[monitorIndex].name, (UnsignedS)brickNum);
            if(using_sim) regValue = expected;
            
            //DcvDlogControl::SetStdfEnable(false);
            //TaskPass &= pDatalogger->DLog(testID, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits);
            //DcvDlogControl::SetStdfEnable(true);
            TaskPass &= pDatalogger->DLog(testID, datalogpin, regValue, expected, loLimit - 0.1, hiLimit + 0.1, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits);
        } // end for monitors
    } // for brick

} // REDDRAGONCheckMonitors::CheckMonitors()


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                  Mux module Monitor Check
//                  Read each monitor and datalog
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCheckMonitors::MuxModule_CheckMonitors() 
{
    REDDRAGON_TRACE("REDDRAGONCheckMonitors::MuxModule_CheckMonitors", "ENTER")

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
        { "RF_MUX_DETECTOR_1",  RF_MUX_DETECTOR_1,  "V",   DLOG_UNIT_VOLT   },
        { "RF_MUX_DETECTOR_2",  RF_MUX_DETECTOR_2,  "V",   DLOG_UNIT_VOLT   },
        { "RF_MUX_P3_3V_B1",    RF_MUX_P3_3V_B1,    "V",   DLOG_UNIT_VOLT   },
        { "RF_MUX_P3_3V_B2",    RF_MUX_P3_3V_B2,    "V",   DLOG_UNIT_VOLT   },
        { "RF_MUX_P3_3V_B3",    RF_MUX_P3_3V_B3,    "V",   DLOG_UNIT_VOLT   },
        { "RF_MUX_P10V",        RF_MUX_P10V,        "A",   DLOG_UNIT_AMP    },
    };
    const int MaxMonitors = sizeof(mon) / sizeof(mon[0]);

    //****************************************************************************************************
    //********************                     Check Mux Monitors                   *********************
    //****************************************************************************************************

    pDatalogger->DLogTestTitle("REDDRAGONCheckMuxMonitors");

    for( UnsignedS brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)(unsigned)brickNum) == -1)
            continue;

        if(!isBrickSelected(brickNum))
            continue;

        RFDIAG.SetSourceMux(brickNum, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(brickNum, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(brickNum, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

        datalogpin = GetFirstPinForBrick(brickNum);

        for( UnsignedS moduleNum = 1; moduleNum <= MAX_NUM_MUX_MODULES; ++moduleNum )
        {
            testID = baseTestId + brickNum*1000;
            for( int monIndex = 0; monIndex < MaxMonitors; ++monIndex )
            {
                monitorValue = RFDIAG.ReadMuxMonitor(brickNum, moduleNum, mon[monIndex].Enum);
                GetTaskLimits(mon[monIndex].name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                IO.Print(commentString,  "\t%s , Brick %d Module %d", mon[monIndex].name,  brickNum, moduleNum);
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
        }
    } //for brickNum
    REDDRAGON_TRACE("REDDRAGONCheckMonitors::MuxModule_CheckMonitors", "EXIT")
} //end of monitor test


void REDDRAGONCheckMonitors::PortModule_CalibratePA()
{
    REDDRAGON_TRACE("REDDRAGONCheckMonitors::PortModule_CalibratePA", "ENTER")
    PinM datalogpin;
    UnsignedS PACurrent = 180;
    UnsignedS moduleNum = 1;

    for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;
        if(!isBrickSelected(brickNum))
            continue;

        //for datalogging only
        datalogpin = GetFirstPinForBrick(brickNum);

        for( UnsignedS portModuleNum = 1; portModuleNum <= MAX_NUM_PORT_MODULES; ++portModuleNum )
        {
            cout << "Calibrating PortModule PA.\tBrick: " << brickNum << "\tModule: " << portModuleNum << ".\t PA Target Current =  " << PACurrent << "mA" << endl;
            RFDIAG.CalibratePA(brickNum, portModuleNum, RF_PORT_DIG_POT_1_CH_1);
        } //For module
    } //For Brick
    REDDRAGON_TRACE("REDDRAGONCheckMonitors::PortModule_CalibratePA", "EXIT")
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                  Port module Monitor Check
//                  Read each monitor and datalog
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCheckMonitors::PortModule_CheckMonitors() 
{
    REDDRAGON_TRACE("REDDRAGONCheckMonitors::PortModule_CheckMonitors", "ENTER")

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
        { "RF_PORT_DETECTOR_1"   , RF_PORT_DETECTOR_1   , "V", DLOG_UNIT_VOLT       }, //  0 RF_PORT_DETECTOR_1
        { "RF_PORT_DETECTOR_2"   , RF_PORT_DETECTOR_2   , "V", DLOG_UNIT_VOLT       }, //  1 RF_PORT_DETECTOR_1
        { "RF_PORT_DETECTOR_4"   , RF_PORT_DETECTOR_4   , "V", DLOG_UNIT_VOLT       }, //  3 RF_PORT_DETECTOR_4
        { "RF_PORT_DETECTOR_5"   , RF_PORT_DETECTOR_5   , "V", DLOG_UNIT_VOLT       }, //  4 RF_PORT_DETECTOR_5
        { "RF_PORT_VDD_PA_I"     , RF_PORT_VDD_PA_I     , "A", DLOG_UNIT_AMP        }, //  5 RF_PORT_VDD_PA_I
        { "RF_PORT_VDD_LO"       , RF_PORT_VDD_LO       , "A", DLOG_UNIT_AMP        }, //  6 RF_PORT_VDD_LO
        { "RF_PORT_TEMP_1"       , RF_PORT_TEMP_1       , "C", DLOG_UNIT_DEGREE     }, //  7 RF_PORT_TEMP_1  
        { "RF_PORT_TEMP_2"       , RF_PORT_TEMP_2       , "C", DLOG_UNIT_DEGREE     }, //  8 RF_PORT_TEMP_2  
        { "RF_PORT_TEMP_4"       , RF_PORT_TEMP_4       , "C", DLOG_UNIT_DEGREE     }, // 10 RF_PORT_TEMP_4  
        { "RF_PORT_TEMP_5"       , RF_PORT_TEMP_5       , "C", DLOG_UNIT_DEGREE     }, // 11 RF_PORT_TEMP_5  
        { "RF_PORT_P10V_LNA"     , RF_PORT_P10V_LNA     , "A", DLOG_UNIT_AMP        }, // 12 RF_PORT_P10V_LNA
        { "RF_PORT_P10V_IF"      , RF_PORT_P10V_IF      , "A", DLOG_UNIT_AMP        }, // 13 RF_PORT_P10V_IF 
        { "RF_PORT_P2_75V"       , RF_PORT_P2_75V       , "V", DLOG_UNIT_VOLT       }, // 14 RF_PORT_P2_75V      
        { "RF_PORT_P5V"          , RF_PORT_P5V          , "V", DLOG_UNIT_VOLT       }, // 15 RF_PORT_P5V         
        { "RF_PORT_P10V_LO"      , RF_PORT_P10V_LO      , "V", DLOG_UNIT_VOLT       }, // 16 RF_PORT_P10V_LO     
        { "RF_PORT_VDD_RF_PA_I"  , RF_PORT_P3_3V_B2     , "A", DLOG_UNIT_VOLT       }, // 17 RF PA I    
        { "RF_PORT_P3_3V_B3"     , RF_PORT_P3_3V_B3     , "V", DLOG_UNIT_VOLT       }, // 18 RF_PORT_P3_3V_B3    
        { "RF_PORT_P3_3V_B4"     , RF_PORT_P3_3V_B4     , "V", DLOG_UNIT_VOLT       }, // 19 RF_PORT_P3_3V_B4    
        { "RF_PORT_ANA_TEMP_LNA" , RF_PORT_ANA_TEMP_LNA , "C", DLOG_UNIT_DEGREE     }, // 20 RF_PORT_ANA_TEMP_LNA
        { "RF_PORT_VDD_PA_V"     , RF_PORT_VDD_PA_V     , "V", DLOG_UNIT_VOLT       }, // 21 RF_PORT_VDD_PA_V    
    };
    const int MaxMonitors = sizeof(mon) / sizeof(mon[0]);

    //****************************************************************************************************
    //********************                     Check Port Monitors                   *********************
    //****************************************************************************************************

    StringS rfTitle = "REDDRAGONCheckPortMonitors";
    pDatalogger->DLogTestTitle(rfTitle);

    for( UnsignedS brickNum = 1; brickNum <= 2; ++brickNum )
    {

        if (RFDIAG.GetBrickSlot((RF_BRICK)(unsigned)brickNum) == -1)
            continue;

        if(!isBrickSelected(brickNum))
            continue;
        datalogpin = GetFirstPinForBrick(brickNum);

        RFDIAG.SetSourceMux(brickNum, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(brickNum, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(brickNum, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

        for( UnsignedS moduleNum = 1; moduleNum <= MAX_NUM_PORT_MODULES; ++moduleNum )
        {

            testID = baseTestId + brickNum*1000;
            for( int monIndex = 0; monIndex < MaxMonitors; ++monIndex )
            {
                monitorValue = RFDIAG.ReadPortMonitor(brickNum, moduleNum, mon[monIndex].Enum);
                GetTaskLimits(mon[monIndex].name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                IO.Print(commentString,  "\t%s , Brick %d Module %d ", mon[monIndex].name,  brickNum, moduleNum);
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
        } //for moduleNum
    } //for brickNum
    REDDRAGON_TRACE("REDDRAGONCheckMonitors::PortModule_CheckMonitors", "EXIT")
} //end of monitor test

//------------------------------------------------------------------------------------------------------------------------------
//-------------------------        Get the Charaacterisation parameters           ----------------------------------------------
// -----------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCheckMonitors::GetCharParameters()
{

    // PORT_MODULE_CALIBRATE_PA
    EnablePortModuleCalibratePA = false;
    if(!GetCharParameter("PORT_MODULE_CALIBRATE_PA", EnablePortModuleCalibratePA))
    {
        cout << "Internal Error: Characaterization Parameter PORT_MODULE_CALIBRATE_PA not found" << endl;
    }
    REDDRAGON_TRACE("EnablePortModuleCalibratePA = ", EnablePortModuleCalibratePA)
}

void REDDRAGONCheckMonitors::GetTaskParameters()
{
    REDDRAGON_TRACE("REDDRAGONCheckMonitors::GetTaskParameters",  "ENTER")

    GetTaskParameter( "EnableModuleControllerMonitorsCheck", EnableModuleControllerMonitorsCheck, 0);
    REDDRAGON_TRACE("EnableModuleControllerMonitorsCheck = ",  EnableModuleControllerMonitorsCheck)

    GetTaskParameter( "EnableMuxMonitorsCheck", EnableMuxMonitorsCheck, 0);
    REDDRAGON_TRACE("EnableMuxMonitorsCheck = ",  EnableMuxMonitorsCheck)

    GetTaskParameter( "EnablePortMonitorsCheck", EnablePortMonitorsCheck, 0);
    REDDRAGON_TRACE("EnablePortMonitorsCheck = ",  EnablePortMonitorsCheck)

    REDDRAGON_TRACE("REDDRAGONCheckMonitors::GetTaskParameters",  "EXIT")
} // GetTaskParameters


UDSTASK_CLASS(REDDRAGONCheckMonitors)
