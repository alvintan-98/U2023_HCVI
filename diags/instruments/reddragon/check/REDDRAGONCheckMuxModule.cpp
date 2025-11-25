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

#include <cmath>
#include "REDDRAGONCheckMuxModule.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "GNUplot.h"                      // for GNUPlot, SetGNUplotGraphLabels
#include "GNUplotSV.h"                    // for GNUPlotSV
#include "DcvDlogControl.h"

using namespace DCV;

namespace
{
FloatS extraSettleTime = 0;
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxModule::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckMuxModule::TaskSetup", "EXIT");
        return;
    }

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
}

///////////////////////////////////////////////////////////////////////////////
// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCheckMuxModule::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    //RFDIAG.SetDebug(RF_DEBUG_OFF);
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
}


///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxModule::InitParams() // Used to initialize Task data
{
    AddCharParameter("Extra Settle Time", "Extra Settle Time", extraSettleTime);
    //    AddCharParameter("Extra Settle Time", "Extra Settle Time", REDDRAGONBase::SourceDelay);
    AddCharParameter("EnableAllDSACodes", "TRUE = Enable All DSA Codes (0.25dB/Step), FALSE = DSA Steps on Major Carry.", BoolS(false));
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxModule::UpdateCharParams() // Used to update Char parameters
{
    GetCharParameter("Extra Settle Time", extraSettleTime);
    GetCharParameter("EnableAllDSACodes", EnableAllDSACodes);
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxModule::DCVTaskExecute() // Used to execute a Task
{
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckMuxModule::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    
    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    UpdateCharParams();

    CheckCPLD();
//    CheckPowerMonitors();
//    CheckTempMonitors();
    CheckMuxToMuxPaths();
    CheckMuxToPortPaths();
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxModule::CheckCPLD()
{
    //UTL_RFDIAG      RFDIAG;
    UnsignedS       regValue;
    int             testID = 1000;
    UnsignedS       expected;
    UnsignedS       loLimit;
    UnsignedS       hiLimit;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_INT;
    StringS         commentString = "DLOGCOMMENT";
    PinM            rfPin;
    int             moduleNum = 3;

    pDatalogger->DLogTestTitle("REDDRAGONCheckMuxModule_CPLD_Revision");

    for( int brickNum = 1; brickNum <= 2; ++brickNum )       
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;

        if(!isBrickSelected(brickNum))
            continue;

        rfPin = GetFirstPinForBrick(brickNum);

        for( moduleNum = 1; moduleNum <= 3; moduleNum++ )
        {
            // print column headings
            //cout << "TestID,Slot,Chan,Actual     Target      Lower       Upper,     Unit,   Description" << endl;

            testID = brickNum * 10000 + moduleNum * 1000;
            //CPLD Revision
            regValue = RFDIAG.GetMuxCPLDRevision(brickNum, moduleNum);
            //cout <<"CPLD Version"<< "\tBrick: "   << brickNum << "\t Mux Module: " << moduleNum <<  "\t\tCPLD Version: " << CPLD_Version <<  endl;
            expected = 1;
            loLimit = 1;
            hiLimit = 9999;
            GetTaskLimits("REDDRAGONCheckMuxModule_CPLD_Revision", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
            if(using_sim) regValue = expected;
            IO.Print(commentString, "CPLD Version %u, %s ", regValue, GetMuxLabel(moduleNum));
            TaskPass &= pDatalogger->DLog(testID, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString);

        } // For moduleNum

    } // For brickNum
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxModule::CheckPowerMonitors()
{
    //UTL_RFDIAG      RFDIAG;
    int             testID = 2000;
    FloatS          value;
    FloatS          expected;
    FloatS          loLimit;
    FloatS          hiLimit;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    StringS         commentString = "DLOGCOMMENT";
    int             numDigits = 3;
    PinM            rfPin;
    int             moduleNum = 3;

    struct monitors
    {
        StringS         name;
        RF_MUX_MONITOR  monitorEnum;
        DLOG_UNIT_ENUM  baseUnit;
    }
    monitors[] =
    {
        { "RF_MUX_DETECTOR_1",  RF_MUX_DETECTOR_1,      DLOG_UNIT_VOLT   },
        { "RF_MUX_DETECTOR_2",  RF_MUX_DETECTOR_2,      DLOG_UNIT_VOLT   },
        { "RF_MUX_P3_3V_B1",    RF_MUX_P3_3V_B1,        DLOG_UNIT_VOLT   },
        { "RF_MUX_P3_3V_B2",    RF_MUX_P3_3V_B2,        DLOG_UNIT_VOLT   },
        { "RF_MUX_P3_3V_B3",    RF_MUX_P3_3V_B3,        DLOG_UNIT_VOLT   },
        { "RF_MUX_P10V",        RF_MUX_P10V,            DLOG_UNIT_AMP    },
    };


    pDatalogger->DLogTestTitle("REDDRAGONCheckMuxModule_PowerSupplyMonitors");

    for( int brickNum = 1; brickNum <= 2; ++brickNum )       
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;
        if(!isBrickSelected(brickNum))
            continue;

        rfPin = GetFirstPinForBrick(brickNum);

        for( moduleNum = 1; moduleNum <= 3; moduleNum++ )
        {
            for( int monitorIndex = 0; monitorIndex < sizeof(monitors) / sizeof(monitors[0]); ++monitorIndex )
            {
                testID = 10000 * brickNum + 1000 * moduleNum + monitorIndex;
                //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
                value = RFDIAG.ReadMuxMonitor(brickNum, moduleNum, monitors[monitorIndex].monitorEnum);
                //RFDIAG.SetDebug(RF_DEBUG_OFF);
                GetTaskLimits(monitors[monitorIndex].name, expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
                if(using_sim) value = expected;
                if(moduleNum == 3) loLimit -= 0.4; // TODO: Need to lower limit, SMA100 generator does not go below -20dBm for LO
                IO.Print(commentString, "%s, %s", monitors[monitorIndex].name, GetMuxLabel(moduleNum));
                DcvDlogControl::SetStdfEnable(false);
                TaskPass &= pDatalogger->DLog(testID, rfPin, value, expected, loLimit, hiLimit, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits);
                DcvDlogControl::SetStdfEnable(true);
                TaskPass &= pDatalogger->DLog(testID, rfPin, value, expected, loLimit - 0.1, hiLimit + 0.1, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits);
            }
        }  // for( moduleNum
    } // for brick
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxModule::CheckTempMonitors()
{
    //UTL_RFDIAG      RFDIAG;
    int             testID = 2000;
    FloatS          value;
    FloatS          expected;
    FloatS          loLimit;
    FloatS          hiLimit;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    StringS         commentString = "DLOGCOMMENT";
    int             numDigits = 3;
    PinM            rfPin;
    int             moduleNum = 3;

    struct monitors
    {
        StringS         name;
        RF_MUX_MONITOR  monitorEnum;
        double          target;
        double          loLimit;
        double          hiLimit;
        DLOG_UNIT_ENUM  baseUnit;
    }
    monitors[] =
    {
        { "RF_MUX_TEMP_1",  RF_MUX_TEMP_1,  30.0,   15.0,   55.0,   DLOG_UNIT_DEGREE },
        { "RF_MUX_TEMP_2",  RF_MUX_TEMP_2,  30.0,   15.0,   55.0,   DLOG_UNIT_DEGREE },
    };


    pDatalogger->DLogTestTitle("REDDRAGONCheckMuxModule_TemperatureMonitors");

    for( int brickNum = 1; brickNum <= 2; ++brickNum )       
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;
        
        if(!isBrickSelected(brickNum))
            continue;

        rfPin = GetFirstPinForBrick(brickNum);

        for( moduleNum = 1; moduleNum <= 3; moduleNum++ )
        {
            for( int monitorIndex = 0; monitorIndex < sizeof(monitors) / sizeof(monitors[0]); ++monitorIndex )
            {
                testID = 10000 * brickNum + 1000 * moduleNum + monitorIndex;
                //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
                value = RFDIAG.ReadMuxMonitor(brickNum, moduleNum, monitors[monitorIndex].monitorEnum);
                //RFDIAG.SetDebug(RF_DEBUG_OFF);
                GetTaskLimits(monitors[monitorIndex].name, expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
                if(using_sim) value = expected;
                IO.Print(commentString, "%s, %s", monitors[monitorIndex].name, GetMuxLabel(moduleNum));
                TaskPass &= pDatalogger->DLog(testID, rfPin, value, expected, loLimit, hiLimit, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits);
            } // end for monitor
        } //for( moduleNum
    } // for brick
}


///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxModule::CalibratePortPowerDetector(int brickNum, int portModuleNo, RFPortMonitorS detector)
{
    RFDIAG.SetPortSrcInput(brickNum, portModuleNo, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);

    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
    TIME.Wait(extraSettleTime);

    double v = RFDIAG.ReadPortMonitor(brickNum, portModuleNo, detector);
    PortDetectorSlope = -40.0;     // slope  dBm/V
    PortDetectorOffset = 21.0;  // offset dBm

    PortDetectorOffset -= PortDetectorOffset + v * PortDetectorSlope;
}

///////////////////////////////////////////////////////////////////////////////
//
double REDDRAGONCheckMuxModule::ReadPortPowerDetector(int brickNum, int portModuleNo, RFPortMonitorS detector)
{
    //UTL_RFDIAG      RFDIAG;
    double v;
    double power = -INFINITY;

    RFDIAG.SetPortRcvRF(brickNum, portModuleNo, false, RF_PORT_DISCRIMINATOR_BYPASS, false, true, true);
    RFDIAG.SetPortSrcInput(brickNum, portModuleNo, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);

    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
    TIME.Wait(extraSettleTime);

    // calculate power
    v = RFDIAG.ReadPortMonitor(brickNum, portModuleNo, detector);

    if (v < 2.0)
    {
        power = PortDetectorOffset + v * PortDetectorSlope;
    }

    return (power);
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxModule::CheckMuxToPortPaths()
{
    double          refValue;
    double          relativePower;
    double          detRefPower;
    double          value;
    FloatS          expected;
    FloatS          loLimit;
    FloatS          hiLimit;
    FloatS          loTol;
    FloatS          hiTol;
    int             testID;

    FloatS          frequency = 1e9;    // source frequency
    FloatS          level = 0.0;       // source level1 in dBm at mux input
    FloatS          DSAvalue;


    UnsignedS       generatorID;
    UnsignedS       portModuleNo;
    double          timeDataArray[100000];
    char            plotNameString[256];
    const unsigned  NumBitsDSA = 128;
    double          xAxisDataArray[NumBitsDSA];
    double          yAxisDataArray[NumBitsDSA];
    double          y2AxisDataArray[NumBitsDSA];
    unsigned short  pointNum;
    PinM            rfPin;
    PinML           reddragonPins("ALL_RED_DRAGON");

    // Test Tool enables
    bool            dsaBitPerStepBool = false;
    bool            plotDsaLinearEnable = EnablePlotSave.GetScalarValue(); //true;
    bool            plotTimeEnable = true;
    bool            plotLogdbmEnable = true;
    bool            plotViewEnable = true;

    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE;
    StringS         commentString;
    int             numDigits = 3;
    StringS         charString;
    char            descriptionString[1024];
    char            hostnameString[16];

    // port detectors used for mux module measurements
    struct portDetector
    {
        StringS         label;
        RFPortMonitorS  detEn;
    }
    static portDetector[4] =
    {
        { "PORT_DET1",    RF_PORT_DETECTOR_1 },   // index not used
        { "PORT_DET1",    RF_PORT_DETECTOR_1 },   // used to measure mux module 1 (A)
        { "PORT_DET2",    RF_PORT_DETECTOR_2 },   // used to measure mux module 2 (B)
        { "PORT_DET4",    RF_PORT_DETECTOR_4 },   // used to measure mux module 3 (LO)
    };

    static vector<RFD_MUX_PORT_PATH> rfMuxPortPath =
    {
       RFD_MUX_PORT_PATH_J61B,
       RFD_MUX_PORT_PATH_J62B,
       RFD_MUX_PORT_PATH_J63B,
       RFD_MUX_PORT_PATH_J64B,

       RFD_MUX_PORT_PATH_J61G,
       RFD_MUX_PORT_PATH_J62G,
       RFD_MUX_PORT_PATH_J63G,
       RFD_MUX_PORT_PATH_J64G,

       RFD_MUX_PORT_PATH_J81G, RFD_MUX_PORT_PATH_J82G,
       RFD_MUX_PORT_PATH_J83G, RFD_MUX_PORT_PATH_J84G,
    };

    int             muxModuleNo = 3;

    gethostname(hostnameString, sizeof(hostnameString));


    for( int brickNo = 1; brickNo <= 2; ++brickNo )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNo) == -1)
            continue;

        if(!isBrickSelected(brickNo))
            continue;

        IsDigitizerSettled = false;
        rfPin = GetFirstPinForBrick(brickNo);

        for( muxModuleNo = 1; muxModuleNo <= 3 ;muxModuleNo++ )
        {
            for( auto it = rfMuxPortPath.begin(); it != rfMuxPortPath.end(); ++it)
            {
                RFD_MUX_PORT_PATH pathIndex = *it;
                UnsignedS portModuleNo = GetMuxPortPathPort(pathIndex);

                testID = 10000 * brickNo + 1000 * muxModuleNo + 100 *pathIndex;

                level = -10;

                bool srcIsPresent = false;
                if (muxModuleNo == 1)
                {
                    srcIsPresent = RFDIAG.SetSourceMux(brickNo, RF_MODULE_1, frequency, level, GetMuxPortPathMode(pathIndex));
                    RFDIAG.SetMuxInputDSA(brickNo, RF_MODULE_1, RF_MUX_INPUT_A, 0.0);
                    RFDIAG.SetMuxOutput(brickNo, RF_MODULE_1, portModuleNo, 0.0, false);
                    RFDIAG.SetPortSrcInput(brickNo, portModuleNo, RF_PORT_SRC_MODE_A, 0.0, false);
                    RFDIAG.SetPortSrcInput(brickNo, portModuleNo, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
                }
                else if (muxModuleNo == 2)
                {
                    srcIsPresent = RFDIAG.SetSourceMux(brickNo, RF_MODULE_2, frequency, level, GetMuxPortPathMode(pathIndex));
                    RFDIAG.SetMuxInputDSA(brickNo, RF_MODULE_2, RF_MUX_INPUT_A, 0.0);
                    RFDIAG.SetMuxOutput(brickNo, RF_MODULE_2, portModuleNo, 0.0, false);
                    RFDIAG.SetPortSrcInput(brickNo, portModuleNo, RF_PORT_SRC_MODE_B, 0.0, false);
                    RFDIAG.SetPortSrcInput(brickNo, portModuleNo, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);

                }
                else if (muxModuleNo == 3)
                {
                    srcIsPresent = RFDIAG.SetSourceMux(brickNo, RF_MODULE_3, frequency, level, RF_MUX_INPUT_A);
                    RFDIAG.SetMuxInputDSA(brickNo, RF_MODULE_3, RF_MUX_INPUT_A, 0.0);
                    RFDIAG.SetMuxOutput(brickNo, RF_MODULE_3, portModuleNo, 0.0, true);
                    RFDIAG.SetPortSrcInput(brickNo, portModuleNo, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
                }
                if(!srcIsPresent) continue;

                UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                TIME.Wait(extraSettleTime);

                CalibratePortPowerDetector(brickNo, portModuleNo,portDetector[muxModuleNo].detEn);

                detRefPower = ReadPortPowerDetector(brickNo, portModuleNo, portDetector[muxModuleNo].detEn);
                relativePower = ReadPortPowerDetector(brickNo, portModuleNo, portDetector[muxModuleNo].detEn) - detRefPower;

                if (!std::isfinite(relativePower)) relativePower = -120;


                generatorID = RFDIAG.GetGeneratorID(brickNo, muxModuleNo, GetMuxPortPathMode(pathIndex));

                rfPin = reddragonPins[GetMuxPortForPath(pathIndex, brickNo)-1];

                //-----------------------------------------------------------------------
                // Mux to Port Path Gain/Bypass and Output Switch Continuity Checks
                //-----------------------------------------------------------------------

                pDatalogger->DLogTestTitle((GetMuxPortPathGain(pathIndex) ? "REDDRAGONCheckMuxModule_OutputGainPath_Continuity" : "REDDRAGONCheckMuxModule_OutputBypassPath_Continuity"));

                // Datalog
                charString = "";
                for( int swIndex = 0; swIndex < 4; swIndex++ )
                {
                    if(GetMuxPortPathOutputSwitch(pathIndex, swIndex) == RFD_MUX_SW_NONE) continue;

                    charString += " " + GetMuxSwitchLabel(GetMuxPortPathOutputSwitch(pathIndex, swIndex), GetMuxPortPathOutputSwitchPos(pathIndex, swIndex));
                }
                // Datalog
                IO.Print(commentString, "%s, Switch-Pos%s, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathLabel(pathIndex), charString, generatorID, level, frequency / (FloatS)1e9, portDetector[muxModuleNo].label, GetMuxLabel(muxModuleNo));
                if(muxModuleNo < 3)
                {
                    if(GetMuxPortPathGain(pathIndex)) GetTaskLimits("MuxOutputGainPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
                    else GetTaskLimits("MuxOutputBypassPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
                }
                else
                {
                    if(GetMuxPortPathGain(pathIndex)) GetTaskLimits("MuxOutputGainPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
                    else GetTaskLimits("MuxOutputBypassPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
                }
                loLimit = expected + loTol;
                hiLimit = expected + hiTol;
                if(using_sim) relativePower = expected;
                TaskPass &= pDatalogger->DLog(testID++, rfPin, relativePower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DBM, commentString, numDigits);


                //-----------------------------------------------------------------------
                // Mux to Port Path Gain/Bypass and Output Switch Isolation Checks
                //-----------------------------------------------------------------------

                // skip test for mux input terminal J8
                if(RFD_MUX_PORT_PATH::RFD_MUX_PORT_PATH_J61G<=pathIndex and  pathIndex <= RFD_MUX_PORT_PATH::RFD_MUX_PORT_PATH_J64B)
                {
                    if (!(GetMuxPortPathGain(pathIndex) == false and muxModuleNo == 3)) //qqq skip bypass for LO_MUX -  hardware it is not set for bypass.
                    {
                        pDatalogger->DLogTestTitle((GetMuxPortPathGain(pathIndex) ? "REDDRAGONCheckMuxModule_OutputGainPath_SwitchesIsolation" : "REDDRAGONCheckMuxModule_OutputBypassPath_SwitchesIsolation"));

                        for (int swIndex = 0; swIndex < 4; swIndex++)
                        {
                            if (GetMuxPortPathOutputSwitch(pathIndex, swIndex) == RFD_MUX_SW_NONE)
                                continue;

                            // Turn off switch under test
                            RFDIAG.FlipMuxSwitches(brickNo, muxModuleNo, GetMuxSwitch(GetMuxPortPathOutputSwitch(pathIndex, swIndex)));

                            // Set up the input section of the port source path to read from the port input detector
                            relativePower =  ReadPortPowerDetector(brickNo, portModuleNo, portDetector[muxModuleNo].detEn)  - detRefPower;
                            if (!std::isfinite(relativePower)) relativePower = -120;


                            // Datalog
                            charString = GetMuxSwitchLabel(GetMuxPortPathOutputSwitch(pathIndex, swIndex), GetMuxPortPathOutputSwitchPos(pathIndex, swIndex) + 1);
                            IO.Print(commentString, "%s, Switch-Pos %s, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathLabel(pathIndex), charString, generatorID, level, frequency / (FloatS) 1e9, portDetector[muxModuleNo].label, GetMuxLabel(muxModuleNo));
                            GetTaskLimits("MuxOutputPath_Isolation", expected, loTol, hiTol, expected, loTol, hiTol);
                            if (using_sim)
                                relativePower = expected;
                            loLimit = loTol;
                            hiLimit = expected + hiTol;
                            DcvDlogControl::SetStdfEnable(false);
                            TaskPass &= pDatalogger->DLog(testID++, rfPin, relativePower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                            // Turn switch back on
                            RFDIAG.FlipMuxSwitches(brickNo, muxModuleNo, GetMuxSwitch(GetMuxPortPathOutputSwitch(pathIndex, swIndex)));

                        } // for swIndex
                    }
                } // skip test for mux input terminal J8

                //-----------------------------------------------------------------
                // Mux to Port Path Input DSA Check
                //-----------------------------------------------------------------

                // check input DSA once only in J5_to_J1_OutputGainPath and J8_to_J1_OutputGainPath
                if(pathIndex == RFD_MUX_PORT_PATH::RFD_MUX_PORT_PATH_J61G or (pathIndex == RFD_MUX_PORT_PATH::RFD_MUX_PORT_PATH_J81G and muxModuleNo != 3)) //qqq skip LO MUX for J8
                {
                    pDatalogger->DLogTestTitle("REDDRAGONCheckMuxModule_InputDSA");

                    // Sets the mux input dsa corresponding to the passed input.
                    DSAvalue = 0.0; // 0.25 dBm per bit
                    RFDIAG.SetMuxInputDSA(brickNo, muxModuleNo, GetMuxPortPathMode(pathIndex), DSAvalue);

                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    TIME.Wait(extraSettleTime);

                    // Set up the input section of the port source path to read from the port input detector
                    relativePower =  ReadPortPowerDetector(brickNo, portModuleNo, portDetector[muxModuleNo].detEn) - detRefPower;
                    relativePower = -relativePower;
                    if (!std::isfinite(relativePower)) relativePower = 60;

                    // Datalog
                    GetTaskLimits("Mux_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                    IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathInputDSALabel(pathIndex), DSAvalue, generatorID, level, frequency / (FloatS)1e9, portDetector[muxModuleNo].label, GetMuxLabel(muxModuleNo));
                    expected = DSAvalue;
                    loLimit = expected * 0.95 + loTol;
                    hiLimit = expected * 1.05 + hiTol;
                    if(using_sim) relativePower = expected;

                    TaskPass &= pDatalogger->DLog(testID++, rfPin, relativePower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                    pointNum = 0;
                    for( unsigned short bitVal = 1; bitVal < NumBitsDSA; (EnableAllDSACodes ? bitVal++ : bitVal <<= 1), pointNum++ )
                    {
                        // Sets the mux input dsa corresponding to the passed input.
                        DSAvalue = 0.25 * bitVal; // 0.25 dBm per bit
                        RFDIAG.SetMuxInputDSA(brickNo, muxModuleNo, GetMuxPortPathMode(pathIndex), DSAvalue);

                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                        TIME.Wait(extraSettleTime);

                        // Set up the input section of the port source path to read from the port input detector
                        relativePower =  ReadPortPowerDetector(brickNo, portModuleNo, portDetector[muxModuleNo].detEn) - detRefPower;
                        relativePower = -relativePower;

                        xAxisDataArray[pointNum] = DSAvalue;
                        if(IsTesterSimulated == false) yAxisDataArray[pointNum] = relativePower;
                        else yAxisDataArray[pointNum] = DSAvalue * (1 + 0.05 * (double)MATH.Rnd());

                        // Datalog
                        GetTaskLimits("Mux_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                        IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathInputDSALabel(pathIndex), DSAvalue, generatorID, level, frequency / (FloatS)1e9, portDetector[muxModuleNo].label, GetMuxLabel(muxModuleNo));
                        expected = DSAvalue;
                        loLimit = expected * 0.95 + loTol;
                        hiLimit = expected * 1.05 + hiTol;
                        if(using_sim) relativePower = expected;
                        TaskPass &= pDatalogger->DLog(testID++, rfPin, relativePower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);


                        // Check each time through the loop to determine if the user has pressed Reset
                        if(HasUserRequestedReset() == true) break;
                    } // for bitVal

                    // Set the mux dsa back to 0.0.
                    RFDIAG.SetMuxInputDSA(brickNo, muxModuleNo, GetMuxPortPathMode(pathIndex), 0.0);
                } // check input DSA once only

                //-----------------------------------------------------------------
                // Mux to Port Path Output DSA Check
                //-----------------------------------------------------------------

                // skip test for mux input terminal J8 and output gain paths
                if(pathIndex < RFD_MUX_PORT_PATH_J81G && GetMuxPortPathGain(pathIndex) == true && muxModuleNo != 3) //skip LO_MUX
                {
                    pDatalogger->DLogTestTitle("REDDRAGONCheckMuxModule_OutputDSA");

                    // Sets the mux input dsa corresponding to the passed input.
                    DSAvalue = 0.0; // 0.25 dBm per bit
                    RFDIAG.SetMuxOutputDSA(brickNo, muxModuleNo, portModuleNo, DSAvalue);

                    // Set up the input section of the port source path to read from the port input detector
                    relativePower =  ReadPortPowerDetector(brickNo, portModuleNo, portDetector[muxModuleNo].detEn) - detRefPower;
                    relativePower = -relativePower;
                    if (!std::isfinite(relativePower)) relativePower = 60;

                    // Datalog
                    GetTaskLimits("Mux_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                    IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathOutputDSALabel(pathIndex), DSAvalue, generatorID, level, frequency / (FloatS)1e9, portDetector[muxModuleNo].label, GetMuxLabel(muxModuleNo));
                    expected = DSAvalue;
                    loLimit = expected / 1.20 + loTol;
                    hiLimit = expected * 1.20 + hiTol;
                    if(using_sim) relativePower = expected;
                    TaskPass &= pDatalogger->DLog(testID++, rfPin, relativePower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                    pointNum = 0;
                    for( unsigned short bitVal = 1; bitVal < NumBitsDSA; (EnableAllDSACodes ? bitVal++ : bitVal <<= 1), pointNum++ )
                    {
                        // Sets the mux input dsa corresponding to the passed input.
                        DSAvalue = 0.25 * bitVal; // 0.25 dBm per bit
                        RFDIAG.SetMuxOutputDSA(brickNo, muxModuleNo, portModuleNo, DSAvalue);

                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                        TIME.Wait(extraSettleTime);

                        // Set up the input section of the port source path to read from the port input detector
                        relativePower =  ReadPortPowerDetector(brickNo, portModuleNo, portDetector[muxModuleNo].detEn) - detRefPower;
                        relativePower = -relativePower;

                        xAxisDataArray[pointNum] = DSAvalue;
                        if(IsTesterSimulated == false) yAxisDataArray[pointNum] = relativePower;
                        else yAxisDataArray[pointNum] = DSAvalue * (1 + 0.05 * (double)MATH.Rnd());


                        // Datalog
                        GetTaskLimits("Mux_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                        IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathOutputDSALabel(pathIndex), DSAvalue, generatorID, level, frequency / (FloatS)1e9, portDetector[muxModuleNo].label, GetMuxLabel(muxModuleNo));
                        expected = DSAvalue;
                        loLimit = expected / 1.20 + loTol;
                        hiLimit = expected * 1.20 + hiTol;
                        if(using_sim) relativePower = expected;
                        TaskPass &= pDatalogger->DLog(testID++, rfPin, relativePower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                        // Check each time through the loop to determine if the user has pressed Reset
                        if(HasUserRequestedReset() == true) break;
                    } // for bitVal

                    // Set the mux dsa back to 0.0.
                    RFDIAG.SetMuxOutputDSA(brickNo, muxModuleNo, portModuleNo, 0.0);
                } // skip test for mux input terminal J8 and output gain paths

                //---------------------------------------------------------------
                // Mux to Port Path Output Isolation Path Check
                //---------------------------------------------------------------

                // skip test for mux input terminal J8 and output gain paths
                if(pathIndex < RFD_MUX_PORT_PATH_J81G && GetMuxPortPathGain(pathIndex) == true)
                {
                    pDatalogger->DLogTestTitle("REDDRAGONCheckMuxModule_OutputGainPath_OutputSwitchTerminated");

                    // Terminates port. Output dsa will be set to 31.75dBm.
                    RFDIAG.SetMuxOutputTerminated(brickNo, muxModuleNo, portModuleNo);

                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    TIME.Wait(extraSettleTime);

                    // Set up the input section of the port source path to read from the port input detector
                    relativePower =  ReadPortPowerDetector(brickNo, portModuleNo, portDetector[muxModuleNo].detEn) - detRefPower;
                    if (!std::isfinite(relativePower)) relativePower = -120;

                    // Datalog
                    IO.Print(commentString, "%s, OutputTerminated, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathLabel(pathIndex), generatorID, level, frequency / (FloatS)1e9, portDetector[muxModuleNo].label, GetMuxLabel(muxModuleNo));
                    GetTaskLimits("MuxOutputPath_Isolation", expected, loTol, hiTol, expected, loTol, hiTol);
                    if(using_sim) relativePower = expected;
                    loLimit = loTol;
                    hiLimit = expected + hiTol;
                    DcvDlogControl::SetStdfEnable(false);
                    TaskPass &= pDatalogger->DLog(testID++, rfPin, relativePower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                } // skip test for mux input terminal J8 and output gain paths

                // set source to low level --TODO default freq src 12.75GHz, LO 8GHz?
                RFDIAG.SetSourceMux(brickNo, muxModuleNo, frequency, (muxModuleNo < 3 ? -120.0 : -20), GetMuxPortPathMode(pathIndex));

                UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                TIME.Wait(extraSettleTime);

                // ResetMux - Resets the entire mux. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
                RFDIAG.ResetMux(brickNo, muxModuleNo);

                // Check each time through the loop to determine if the user has pressed Reset
                if(HasUserRequestedReset() == true) break;
            } // end for pathIndex
        } // for( moduleNum

        // Check each time through the loop to determine if the user has pressed Reset
        if(HasUserRequestedReset() == true) break;
    } // for brick
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxModule::CheckMuxToMuxPaths()
{
    double refValue;
    double refPower;
    double relValue;
    double relPower;
    double power;
    FloatS expected;
    FloatS loLimit;
    FloatS hiLimit;
    FloatS loTol;
    FloatS hiTol;

    FloatS frequency = 1e9;    // source frequency
    FloatS level1 = 0.0;       // source level1 in dBm at mux input
    FloatS level2 = -20.0;     // source level2 in dBm at mux input
    FloatS DSAInput = 0.0;     // input DSA value (0.0dBm-31.75dBm). DSA corresponds to the passed input
    FloatS DSAOutput = 0.0;    // output DSA value (0.0dBm-31.75dBm). DSA corresponds to the passed port #
    FloatS DSAvalue;

    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_NONE;
    StringS commentString = "DLOGCOMMENT";
    StringS charString = "";
    int numDigits = 3;

    int numBricks = isBrickSelected(1)?1:0 + isBrickSelected(2)?1:0;


    struct PARAMS
    {
        StringS label;
        struct
        {
            RF_BRICK brick;        //
            RF_MODULE module;       //
            RFMuxModeS muxMode;      //
        } src;

        struct
        {
            RF_BRICK brick;        //
            RF_MODULE module;       //
            RFMuxModeS muxMode;
            RFMuxMonitorS detector;
        } msr;

        struct
        {
        RF_BRICK brick;        //
        RF_MODULE module;       //
        vector<RFD_MUX_SW> id;
        vector<int> position;
        } sw;
    };

    struct TEST
    {
        StringS title;
        vector<PARAMS> params;
    };

    static vector<TEST> tests =
    {
        { "REDDRAGONCheckMuxModule_J6toDetector1",
            {
                { "J6 to DET1", { RF_BRICK_1, RF_MODULE_1, RF_MUX_INPUT_A }, { RF_BRICK_1, RF_MODULE_1, RF_MUX_LO_MUX, RF_MUX_DETECTOR_1 }, { RF_BRICK_1, RF_MODULE_1, { RFD_MUX_SW_U11, RFD_MUX_SW_NONE, RFD_MUX_SW_NONE }, { 1, 1, 1 } } },
                { "J6 to DET1", { RF_BRICK_1, RF_MODULE_2, RF_MUX_INPUT_A }, { RF_BRICK_1, RF_MODULE_2, RF_MUX_LO_MUX, RF_MUX_DETECTOR_1 }, { RF_BRICK_1, RF_MODULE_2, { RFD_MUX_SW_U11, RFD_MUX_SW_NONE, RFD_MUX_SW_NONE }, { 1, 1, 1 } } },
                { "J6 to DET1", { RF_BRICK_1, RF_MODULE_3, RF_MUX_INPUT_A }, { RF_BRICK_1, RF_MODULE_3, RF_MUX_LO_MUX, RF_MUX_DETECTOR_1 }, { RF_BRICK_1, RF_MODULE_3, { RFD_MUX_SW_U11, RFD_MUX_SW_NONE, RFD_MUX_SW_NONE }, { 1, 1, 1 } } },
                { "J6 to DET1", { RF_BRICK_2, RF_MODULE_1, RF_MUX_INPUT_A }, { RF_BRICK_2, RF_MODULE_1, RF_MUX_LO_MUX, RF_MUX_DETECTOR_1 }, { RF_BRICK_2, RF_MODULE_1, { RFD_MUX_SW_U11, RFD_MUX_SW_NONE, RFD_MUX_SW_NONE }, { 1, 1, 1 } } },
                { "J6 to DET1", { RF_BRICK_2, RF_MODULE_2, RF_MUX_INPUT_A }, { RF_BRICK_2, RF_MODULE_2, RF_MUX_LO_MUX, RF_MUX_DETECTOR_1 }, { RF_BRICK_2, RF_MODULE_2, { RFD_MUX_SW_U11, RFD_MUX_SW_NONE, RFD_MUX_SW_NONE }, { 1, 1, 1 } } },
                { "J6 to DET1", { RF_BRICK_2, RF_MODULE_3, RF_MUX_INPUT_A }, { RF_BRICK_2, RF_MODULE_3, RF_MUX_LO_MUX, RF_MUX_DETECTOR_1 }, { RF_BRICK_2, RF_MODULE_3, { RFD_MUX_SW_U11, RFD_MUX_SW_NONE, RFD_MUX_SW_NONE }, { 1, 1, 1 } } },
            }
        },

        { "REDDRAGONCheckMuxModule_J6toJ8",
            {
                { "J6 to J8 ", { RF_BRICK_1, RF_MODULE_1, RF_MUX_OTHER_MUX }, { RF_BRICK_1, RF_MODULE_2, RF_MUX_ISOLATED, RF_MUX_DETECTOR_2 }, { RF_BRICK_1, RF_MODULE_1, { RFD_MUX_SW_U11, RFD_MUX_SW_U12, RFD_MUX_SW_U16 }, { 1, 1, 2 } } },
                { "J6 to J8 ", { RF_BRICK_1, RF_MODULE_2, RF_MUX_OTHER_MUX }, { RF_BRICK_1, RF_MODULE_1, RF_MUX_ISOLATED, RF_MUX_DETECTOR_2 }, { RF_BRICK_1, RF_MODULE_2, { RFD_MUX_SW_U11, RFD_MUX_SW_U12, RFD_MUX_SW_U16 }, { 1, 1, 2 } } },
                { "J6 to J8 ", { RF_BRICK_2, RF_MODULE_1, RF_MUX_OTHER_MUX }, { RF_BRICK_2, RF_MODULE_2, RF_MUX_ISOLATED, RF_MUX_DETECTOR_2 }, { RF_BRICK_2, RF_MODULE_1, { RFD_MUX_SW_U11, RFD_MUX_SW_U12, RFD_MUX_SW_U16 }, { 1, 1, 2 } } },
                { "J6 to J8 ", { RF_BRICK_2, RF_MODULE_2, RF_MUX_OTHER_MUX }, { RF_BRICK_2, RF_MODULE_1, RF_MUX_ISOLATED, RF_MUX_DETECTOR_2 }, { RF_BRICK_2, RF_MODULE_2, { RFD_MUX_SW_U11, RFD_MUX_SW_U12, RFD_MUX_SW_U16 }, { 1, 1, 2 } } },
            }
        },

        { "REDDRAGONCheckMuxModule_J6toJ7 ",
            {
                { "J6 to J7  ", { RF_BRICK_1, RF_MODULE_1, RF_MUX_OTHER_BRICK }, { RF_BRICK_2, RF_MODULE_1, RF_MUX_ISOLATED, RF_MUX_DETECTOR_2 }, { RF_BRICK_1, RF_MODULE_1, { RFD_MUX_SW_U11, RFD_MUX_SW_U12, RFD_MUX_SW_NONE }, { 1, 1, 1 } } },
                { "J6 to J7  ", { RF_BRICK_1, RF_MODULE_2, RF_MUX_OTHER_BRICK }, { RF_BRICK_2, RF_MODULE_2, RF_MUX_ISOLATED, RF_MUX_DETECTOR_2 }, { RF_BRICK_1, RF_MODULE_2, { RFD_MUX_SW_U11, RFD_MUX_SW_U12, RFD_MUX_SW_NONE }, { 1, 1, 1 } } },
                { "J6 to J7  ", { RF_BRICK_2, RF_MODULE_1, RF_MUX_OTHER_BRICK }, { RF_BRICK_1, RF_MODULE_1, RF_MUX_ISOLATED, RF_MUX_DETECTOR_2 }, { RF_BRICK_2, RF_MODULE_1, { RFD_MUX_SW_U11, RFD_MUX_SW_U12, RFD_MUX_SW_NONE }, { 1, 1, 1 } } },
                { "J6 to J7  ", { RF_BRICK_2, RF_MODULE_2, RF_MUX_OTHER_BRICK }, { RF_BRICK_1, RF_MODULE_2, RF_MUX_ISOLATED, RF_MUX_DETECTOR_2 }, { RF_BRICK_2, RF_MODULE_2, { RFD_MUX_SW_U11, RFD_MUX_SW_U12, RFD_MUX_SW_NONE }, { 1, 1, 1 } } },
            }
        },

        { "REDDRAGONCheckMuxModule_J8toDetector2",
            {
                { "J6 to J8 ", { RF_BRICK_1, RF_MODULE_1, RF_MUX_OTHER_MUX }, { RF_BRICK_1, RF_MODULE_2, RF_MUX_ISOLATED, RF_MUX_DETECTOR_2 }, { RF_BRICK_1, RF_MODULE_2, { RFD_MUX_SW_NONE, RFD_MUX_SW_NONE, RFD_MUX_SW_U16 }, { 1, 1, 1 } } },
                { "J6 to J8 ", { RF_BRICK_1, RF_MODULE_2, RF_MUX_OTHER_MUX }, { RF_BRICK_1, RF_MODULE_1, RF_MUX_ISOLATED, RF_MUX_DETECTOR_2 }, { RF_BRICK_1, RF_MODULE_1, { RFD_MUX_SW_NONE, RFD_MUX_SW_NONE, RFD_MUX_SW_U16 }, { 1, 1, 1 } } },
                { "J6 to J8 ", { RF_BRICK_2, RF_MODULE_1, RF_MUX_OTHER_MUX }, { RF_BRICK_2, RF_MODULE_2, RF_MUX_ISOLATED, RF_MUX_DETECTOR_2 }, { RF_BRICK_2, RF_MODULE_2, { RFD_MUX_SW_NONE, RFD_MUX_SW_NONE, RFD_MUX_SW_U16 }, { 1, 1, 1 } } },
                { "J6 to J8 ", { RF_BRICK_2, RF_MODULE_2, RF_MUX_OTHER_MUX }, { RF_BRICK_2, RF_MODULE_1, RF_MUX_ISOLATED, RF_MUX_DETECTOR_2 }, { RF_BRICK_2, RF_MODULE_1, { RFD_MUX_SW_NONE, RFD_MUX_SW_NONE, RFD_MUX_SW_U16 }, { 1, 1, 1 } } },
            }
        },
    };

    for (auto testIter = tests.cbegin(); testIter != tests.cend(); ++testIter)
    {

        const TEST& test = *testIter;

        pDatalogger->DLogTestTitle(test.title);

        for (auto paramsIter = test.params.cbegin(); paramsIter != test.params.cend(); ++paramsIter)
        {
            const PARAMS& params = *paramsIter;

            IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK) params.src.brick);
            PinM rfPin = GetFirstPinForBrick(params.src.brick);

            if (params.src.brick > numBricks or params.msr.brick > numBricks)
            {
                pDatalogger->DLogPassMessage((int) slotNum, 0, 0, "", "");
                continue;
            }

            //--------------------------------------------------------------------
            // Calibrate transfer function of the AD8318 power detectors
            //--------------------------------------------------------------------
            // Sets up the mux input section based on the pathIndex
            // Then calibrates the detector using the 2 levels. Leaves path set and souce set to level1.
            // Returns true if source is present
            if (CalibrateAndCheckRangeMuxPowerDetector(params.msr.brick, params.msr.module, params.msr.muxMode, params.msr.detector, params.src.brick, params.src.module, params.src.muxMode, level1, level2, frequency) == false)
            {
                pDatalogger->DLogPassMessage((int) slotNum, 0, 0, "", "");
                continue;
            }

            int testID = 10000 * params.src.brick + 1000 * params.src.module;

            // returns the generator IDs for the given brick # (1-2), mux # (1-3) and mux input
            UnsignedS generatorID = RFDIAG.GetGeneratorID(params.src.brick, params.src.module, params.src.muxMode);

            //--------------------------------------------------------------------
            // Mux to Mux Path Input Switch Continuity Checks
            //--------------------------------------------------------------------

            // measure mux detector
            RFDIAG.SetMuxInput(params.msr.brick, params.msr.module, params.msr.muxMode);
            refPower = ReadMuxPowerDetector(params.msr.brick, params.msr.module, params.msr.detector);
            if (!std::isfinite(refPower)) refPower = -120;

            // Datalog
            charString = "";
            for (int swIndex = 0; swIndex < params.sw.id.size(); swIndex++)
            {
                if ((params.sw.id[swIndex]) != RFD_MUX_SW_NONE)
                {
                    charString += " " + GetMuxSwitchLabel(params.sw.id[swIndex], params.sw.id[swIndex]);
                }
            }

            GetTaskLimits("MuxInputSwitch_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
            if (using_sim)
                refPower = expected;
            loLimit = expected + loTol;
            hiLimit = expected + hiTol;
            IO.Print(commentString, "\t%s, Continuity, Switch-Pos%s, Gen%i, %.2f dBm, %.1f GHz, %s", params.label, charString, generatorID, level1, frequency / (FloatS) 1e9, GetMuxLabel(params.src.module));
            TaskPass &= pDatalogger->DLog(testID++, rfPin, refPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DBM, commentString, numDigits);

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Mux to Mux Path Input Switch Isolation Checks
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            for (int swIndex = 0; swIndex < params.sw.id.size(); swIndex++)
            {
                if ((params.sw.id[swIndex]) != RFD_MUX_SW_NONE)
                {

                    RFDIAG.FlipMuxSwitches(params.sw.brick, params.sw.module, GetMuxSwitch(params.sw.id[swIndex])); // Flip switch under test
                    relPower = ReadMuxPowerDetector(params.msr.brick, params.msr.module, params.msr.detector) - refPower;// measure mux detector
                    if (!std::isfinite(relPower)) relPower = -120;

                    // Datalog
                    charString = GetMuxSwitchLabel(params.sw.id[swIndex], params.sw.id[swIndex] + 1);
                    GetTaskLimits("MuxInputSwitch_Isolation", expected, loTol, hiTol, expected, loTol, hiTol);
                    if (using_sim)
                        relPower = expected;
                    loLimit = loTol;
                    hiLimit = expected + hiTol;
                    IO.Print(commentString, "\t%s, Isolation , Switch-Pos %s, Gen%i, %.2f dBm, %.1f GHz, %s", params.label, charString, generatorID, level1, frequency / (FloatS) 1e9, GetMuxLabel(params.src.module));
                    TaskPass &= pDatalogger->DLog(testID++, rfPin, relPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                    RFDIAG.FlipMuxSwitches(params.sw.brick, params.sw.module, GetMuxSwitch(params.sw.id[swIndex])); // Flip back switch under test
                }
            }

            // set source to a very low power level
            RFDIAG.SetSourceMux(params.src.brick, params.src.module, frequency, (params.src.module < 3 ? -120.0 : -20), RF_MUX_INPUT_A);

            UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
            TIME.Wait(extraSettleTime);

            // Check each time through the loop to determine if the user has pressed Reset
            if (HasUserRequestedReset() == true)
                return;

            // ResetMux - Resets the entire mux. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
            RFDIAG.ResetMux(params.src.brick, params.src.module);
            RFDIAG.ResetMux(params.msr.brick, params.msr.module);

        } // ends params loop

        if (HasUserRequestedReset() == true)
            return;
    } // ends tests loop
}

///////////////////////////////////////////////////////////////////////////////
//
bool REDDRAGONCheckMuxModule::HasUserRequestedReset()
{
    bool rtnBool = false;
    if(tr_sp->reset_flag != EVs_RUN_MODE)
    {
        rtnBool = true;
    }
    else
    {
        rtnBool = false;
    }

    return( rtnBool );
} // REDDRAGONCheckMuxModule::HasUserRequestedReset()



///////////////////////////////////////////////////////////////////////////////
//
bool REDDRAGONCheckMuxModule::CalibrateAndCheckRangeMuxPowerDetector(int msrBrickNum, int msrModuleNum, RFMuxModeS msrMuxMode, RFMuxMonitorS detector, int srcBrickNum, int srcModuleNum, RFMuxModeS srcMuxMode, FloatS level1, FloatS level2, FloatS frequency)
{
    //-------------------------------------------------------------
    // Calibrate transfer function of the AD8318 power detectors
    //-------------------------------------------------------------
    // set source to first known power level

    if (ExpandedDatalog)
        cout << "\n----------------------Calibrate transfer function of the AD8318 Mux Power Detectors----------- " << endl;

    if (RFDumpTrace)
        RFDIAG.SetDebug(RF_DEBUG_INFO);

    // set source to first known power level
    if (!RFDIAG.SetSourceMux(srcBrickNum, srcModuleNum, frequency, level2, RF_MUX_INPUT_A)) return false;

    RFDIAG.SetMuxInput(srcBrickNum, srcModuleNum, srcMuxMode);
    RFDIAG.SetMuxInput(msrBrickNum, msrModuleNum, msrMuxMode);

    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
    TIME.Wait(extraSettleTime);

    double v2 = RFDIAG.ReadMuxMonitor(msrBrickNum, msrModuleNum, detector);
    if (RFDumpTrace)
        RFDIAG.SetDebug(RF_DEBUG_OFF);

    // set source to second known power level
    if (!RFDIAG.SetSourceMux(srcBrickNum, srcModuleNum, frequency, level1, RF_MUX_INPUT_A)) return false;

    RFDIAG.SetMuxInput(srcBrickNum, srcModuleNum, srcMuxMode);
    RFDIAG.SetMuxInput(msrBrickNum, msrModuleNum, msrMuxMode);

    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
    TIME.Wait(extraSettleTime);

    double v1 = RFDIAG.ReadMuxMonitor(msrBrickNum, msrModuleNum, detector);

    // calculate transfer function of the AD8318 for the port detectors - including path loss that detector sees

    double p1 = level1;
    double p2 = level2;

    // if detectors are saturated
    if (v1>2.1) { p1 = -60;}
    if (v2>2.1) { p2 = -61;}

    MuxDetectorSlope = (v1 - v2) / (p1 - p2);   // V/dBm
    MuxDetectorIntercept = p1 - v1 / MuxDetectorSlope;  // dBm


    if  (!using_sim and (!isnormal(MuxDetectorSlope) or !isnormal(MuxDetectorIntercept)))
    {
        cout << "\tDET_" << detector << " calibration fails.";
        cout << " Detector readings for levels " << level1 << " dBm" << " and " << level2 << " dBm" << " are" << v1 << "V" << " and " << v2 << "V." << endl;
    }

    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
    return true;

} // REDDRAGONCheckMuxModule::CalibrateAndCheckRangeMuxPowerDetector()


///////////////////////////////////////////////////////////////////////////////
//
double REDDRAGONCheckMuxModule::ReadMuxPowerDetector(int brickNum, int moduleNum, RFMuxMonitorS detector)
{
    FloatS          v1;
    double          power = -INFINITY;

    v1 = RFDIAG.ReadMuxMonitor(brickNum, moduleNum, detector);

    // calculate power
    if (v1 < 2.0)
        power = v1 / MuxDetectorSlope + MuxDetectorIntercept;
    return( power );
}

///////////////////////////////////////////////////////////////////////////////
//
UDSTASK_CLASS(REDDRAGONCheckMuxModule)


