// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: David Goddard
// Date: Apr 1, 2019
// File: RAVENCheckLOMuxModule.cpp
// Description: RAVEN DCV source file
//
 
#include "RAVENCheckLOMuxModule.h"
//#include <UDIAGS_ControlLayer.h>
//#include <unistd.h>
#include "RAVENCheckTestIDRegistry.h"      // for localRegistry[]
#include "GNUplot.h"                      // for GNUPlot, SetGNUplotGraphLabels
#include "DcvDlogControl.h"

using namespace DCV;



void RAVENCheckLOMuxModule::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter("EnableCheckPowerMonitors", "TRUE=Enable CheckPowerMonitors.", BoolS(true));
    AddCharParameter("EnableCheckTempMonitors", "TRUE=Enable CheckTempMonitors.", BoolS(true));
    AddCharParameter("EnableCheckMuxToPortPaths", "TRUE=Enable CheckMuxToPortPaths.", BoolS(true));
    AddCharParameter("SelectedLOFrequency", "LOFrequency in Hz.", FloatS(5e9));
    AddCharParameter("EnableCheckPathsIsolation", "TRUE=Enable EnableCheckPathsIsolation.", BoolS(true));
    AddCharParameter("EnableCheckInputDSA", "TRUE=Enable EnableCheckInputDSA.", BoolS(true));
    AddCharParameter("EnableCheckOutputDSAs", "TRUE=Enable EnableCheckOutputDSAs.", BoolS(true));
    AddCharParameter("EnableDSAPlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnableDSAPlotSave", "TRUE=Enable Plot Save.", BoolS(false));
    AddCharParameter("EnableAllDSACodes", "TRUE = Enable All DSA Codes (0.25dB/Step), FALSE = DSA Steps on Major Carry.", BoolS(false));
}

void RAVENCheckLOMuxModule::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
}

void RAVENCheckLOMuxModule::DCVTaskExecute() // Used to execute a Task
{
    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(!(TaskSetupPassed == true || ContinueOnCheckSetupFail == true)) return;

    // Set to LO Mux (RF32)
    RFDIAG.SetMuxType(RF_MUX_TYPE_QUAD);

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get Characterization Parameters
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    GetCharParameters();

    CheckCPLD();
    if (EnableCheckPowerMonitors)   CheckPowerMonitors();
    if (EnableCheckTempMonitors)    CheckTempMonitors();
    //CheckMuxToMuxPaths();
    if (EnableCheckMuxToPortPaths)  CheckMuxToPortPaths();
    
    // Set back to Src Mux (Raven)
    RFDIAG.SetMuxType(RF_MUX_TYPE_QUAD_15G);

}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCheckLOMuxModule::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
}

void RAVENCheckLOMuxModule::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}



void RAVENCheckLOMuxModule::CheckCPLD()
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

    int numBricks = RFDIAG.GetNumBricks();
  
    pDatalogger->DLogTestTitle("RAVENCheckLOMuxModule_CPLD_Revision");

    for( int brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )       
    {
        rfPin = GetFirstPinForBrick(ravenBrick);

        for( moduleNum = 3; moduleNum <= 3; moduleNum++ )
        {
            // print column headings
            //cout << "TestID,Slot,Chan,Actual     Target      Lower       Upper,     Unit,   Description" << endl;

            testID = ravenBrick * 10000 + moduleNum * 1000;
            //CPLD Revision
            regValue = RFDIAG.GetMuxCPLDRevision(ravenBrick, moduleNum);
            //cout <<"CPLD Version"<< "\tBrick: "   << ravenBrick << "\t Mux Module: " << moduleNum <<  "\t\tCPLD Version: " << CPLD_Version <<  endl;
            expected = 1;
            loLimit = 1;
            hiLimit = 9999;
            GetTaskLimits("RAVENCheckLOMuxModule_CPLD_Revision", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
            IO.Print(commentString, "CPLD Version %u, %s ", regValue, GetMuxLabel(moduleNum));
            TaskPass &= pDatalogger->DLog(testID, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString);

        } // For moduleNum

    } // For brickNum
}



void RAVENCheckLOMuxModule::CheckPowerMonitors()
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

    int numBricks = RFDIAG.GetNumBricks();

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


    pDatalogger->DLogTestTitle("RAVENCheckLOMuxModule_PowerSupplyMonitors");

    for( int brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )       
    {
        rfPin = GetFirstPinForBrick(ravenBrick);

        for( int monitorIndex = 0; monitorIndex < sizeof(monitors) / sizeof(monitors[0]); ++monitorIndex )
        {
            testID = 10000 * ravenBrick + 1000 * moduleNum + monitorIndex;
            value = RFDIAG.ReadMuxMonitor(ravenBrick, moduleNum, monitors[monitorIndex].monitorEnum);
            GetTaskLimits(monitors[monitorIndex].name, expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            if(moduleNum == 3) loLimit -= 0.4; // TODO: Need to lower limit, SMA100 generator does not go below -20dBm for LO
            IO.Print(commentString, "%s, %s", monitors[monitorIndex].name, GetMuxLabel(moduleNum));
            DcvDlogControl::SetStdfEnable(false);
            TaskPass &= pDatalogger->DLog(testID, rfPin, value, expected, loLimit, hiLimit, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits);
            DcvDlogControl::SetStdfEnable(true);
            TaskPass &= pDatalogger->DLog(testID, rfPin, value, expected, loLimit - 0.1, hiLimit + 0.1, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits);
        }
    } // for brick
}

void RAVENCheckLOMuxModule::CheckTempMonitors()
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

    int numBricks = RFDIAG.GetNumBricks();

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


    pDatalogger->DLogTestTitle("RAVENCheckLOMuxModule_TemperatureMonitors");

    for( int brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )       
    {
        rfPin = GetFirstPinForBrick(ravenBrick);

        for( int monitorIndex = 0; monitorIndex < sizeof(monitors) / sizeof(monitors[0]); ++monitorIndex )
        {
            testID = 10000 * ravenBrick + 1000 * moduleNum + monitorIndex;
            value = RFDIAG.ReadMuxMonitor(ravenBrick, moduleNum, monitors[monitorIndex].monitorEnum);
            GetTaskLimits(monitors[monitorIndex].name, expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "%s, %s", monitors[monitorIndex].name, GetMuxLabel(moduleNum));
            TaskPass &= pDatalogger->DLog(testID, rfPin, value, expected, loLimit, hiLimit, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits);
        } // end for monitor
    } // for brick
}

#if 1 //def UNUSED_CODE
void RAVENCheckLOMuxModule::CheckMuxToPortPaths()
{
    bool            measBool = false;
    //UTL_RFDIAG      RFDIAG;
    double          v1;
    double          v2;
    double          p1;             // source level1 in dBm at mux input
    double          p2;             // source level2 in dBm at mux input
    double          refValue;
    int             measDetAvgNum;
    double          dsa0DetPower;
    double          relativePower;
    double          attenuatedPower;
    double          dsa0DigPower;
    double          power;
    double          detRefPower;
    double          digRefPower;
    double          value;
    FloatS          expected;
    FloatS          loLimit;
    FloatS          hiLimit;
    FloatS          loTol;
    FloatS          hiTol;
    int             testID;
    UnsignedS       generatorID;
    UnsignedS       portModuleIndex;
    double          timeDataArray[100000];
    char            plotNameString[256];
    FloatS          frequency = 1.0e9;    // source frequency
    FloatS          level1 = 0.0;       // source level1 in dBm at mux input
    FloatS          level2 = -20.0;     // source level2 in dBm at mux input
    FloatS          DSAvalue;
    const unsigned  NumBitsDSA = 128;
    double          xAxisDataArray[NumBitsDSA];
    double          yAxisDataArray[NumBitsDSA];
    double          y2AxisDataArray[NumBitsDSA];
    unsigned short  pointNum;
    PinM            rfPin;
    PinML           ravenPins("ALL_RAVEN");

    // Test Tool enables
    bool            dsaBitPerStepBool = false;
    bool            plotDsaLinearEnable = EnableDSAPlotSave.GetScalarValue(); //true;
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

    double          slope = -0.0245;            // detector slope (V/dB)
    double          intercept = 22.0;           // detector intercept (dBm)

    // port detectors used for mux module measurements
    struct portDetector
    {
        StringS         label;
        RFPortMonitorS  detEn;
    }
    portDetector[4] =
    {
        { "PORT_DET1",    RF_PORT_DETECTOR_1 },   // index not used
        { "PORT_DET1",    RF_PORT_DETECTOR_1 },   // used to measure mux module 1 (A)
        { "PORT_DET2",    RF_PORT_DETECTOR_2 },   // used to measure mux module 2 (B)
        { "PORT_DET4",    RF_PORT_DETECTOR_4 },   // used to measure mux module 3 (LO)
    };

    int             moduleNum = 3;
    int numBricks = RFDIAG.GetNumBricks();

    gethostname(hostnameString, sizeof(hostnameString));


    for( int brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )       
    {
        IsDigitizerSettled = false;
        rfPin = GetFirstPinForBrick(ravenBrick);

        for( RFD_MUX_PORT_PATH pathIndex = RFD_MUX_PORT_PATH_J51G; pathIndex <= RFD_MUX_PORT_PATH_J54B; pathIndex = RFD_MUX_PORT_PATH(pathIndex + 1) )
        {
            // Get source power levels that are used to calibrate transfer function of the AD8318 power detectors
            if(moduleNum < 3)
            {
                GetMuxPortPathGain(pathIndex) ? GetTaskParameter("MuxGainPathSourceLevel1_dBm", level1, -15.0) : GetTaskParameter("MuxBypassPathSourceLevel1_dBm", level1, 0.0);
                GetMuxPortPathGain(pathIndex) ? GetTaskParameter("MuxGainPathSourceLevel2_dBm", level2, -31.0) : GetTaskParameter("MuxBypassPathSourceLevel2_dBm", level2, -16.0);
            }
            else // LO Mux
            {
                GetMuxPortPathGain(pathIndex) ? GetTaskParameter("LOMuxGainPathSourceLevel1_dBm", level1, 0.0) : GetTaskParameter("LOMuxBypassPathSourceLevel1_dBm", level1, 10.0);
                GetMuxPortPathGain(pathIndex) ? GetTaskParameter("LOMuxGainPathSourceLevel2_dBm", level2, -10.0) : GetTaskParameter("LOMuxBypassPathSourceLevel2_dBm", level2, -6.0);
            }
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Calibrate transfer function of the AD8318 power detectors
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Sets up the mux input DSA and one mux output section based on the pathIndex
            // (port # (1-4), DSA values of 0.0dBm, and gain mode (true or false) will be used).
            // Then calibrates the detector using the 2 levels. Leaves path set to level1.
            // Returns true if source is present
            if(CalibratePortPowerDetector(ravenBrick, moduleNum, pathIndex, portDetector[moduleNum].detEn, level1, level2, frequency) == false) continue;
            //TIME.Wait(0.01);

            // returns the generator IDs for the given brick # (1-2), mux # (1-3) and mux input
            generatorID = RFDIAG.GetGeneratorID(ravenBrick, moduleNum, GetMuxPortPathMode(pathIndex));

            // Get mux to port path info
            portModuleIndex = GetMuxPortPathPort(pathIndex);
            rfPin = ravenPins[GetMuxPortForPath(pathIndex, ravenBrick)-1];

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Mux to Port Path Gain/Bypass and Output Switch Continuity Checks
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

            pDatalogger->DLogTestTitle((GetMuxPortPathGain(pathIndex) ? "RAVENCheckLOMuxModule_OutputGainPath_Continuity" : "RAVENCheckLOMuxModule_OutputBypassPath_Continuity"));

            testID = 10000 * ravenBrick + 1000 * moduleNum;

            // Set up the input section of the port source path to read from the port input detector
            detRefPower = ReadPortPowerDetector(ravenBrick, moduleNum, pathIndex, portDetector[moduleNum].detEn);

            // Datalog
            charString = "";
            for( int swIndex = 0; swIndex < 4; swIndex++ )
            {
                if(GetMuxPortPathOutputSwitch(pathIndex, swIndex) == RFD_MUX_SW_NONE) continue;

                charString += " " + GetMuxSwitchLabel(GetMuxPortPathOutputSwitch(pathIndex, swIndex), GetMuxPortPathOutputSwitchPos(pathIndex, swIndex));
            }
            // Datalog
            IO.Print(commentString, "%s, Switch-Pos%s, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathLabel(pathIndex), charString, generatorID, level1, frequency / (FloatS)1e9, portDetector[moduleNum].label, GetMuxLabel(moduleNum));
            //GetTaskLimits ("MuxOutputGainPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
            if(moduleNum < 3)
            {
                if(GetMuxPortPathGain(pathIndex)) GetTaskLimits("MuxOutputGainPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
                else GetTaskLimits("MuxOutputBypassPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
            }
            else
            {
                if(GetMuxPortPathGain(pathIndex)) GetTaskLimits("LOMuxOutputGainPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
                else GetTaskLimits("LOMuxOutputBypassPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
            }
            loLimit = expected + loTol;
            hiLimit = expected + hiTol;
            TaskPass &= pDatalogger->DLog(testID++, rfPin, detRefPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DBM, commentString, numDigits);


            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Mux to Port Path Gain/Bypass and Output Switch Isolation Checks
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

            // skip test for mux input terminal J8
            if(EnableCheckPathsIsolation && pathIndex <= RFD_MUX_PORT_PATH_J51G)
            {
                pDatalogger->DLogTestTitle((GetMuxPortPathGain(pathIndex) ? "RAVENCheckLOMuxModule_OutputGainPath_SwitchesIsolation" : "RAVENCheckLOMuxModule_OutputBypassPath_SwitchesIsolation"));

                testID = 10000 * ravenBrick + 1000 * moduleNum;

                for( int swIndex = 0; swIndex < 4; swIndex++ )
                {
                    if(GetMuxPortPathOutputSwitch(pathIndex, swIndex) == RFD_MUX_SW_NONE) continue;

                    // Turn off switch under test
                    RFDIAG.FlipMuxSwitches(ravenBrick, moduleNum, GetMuxSwitch(GetMuxPortPathOutputSwitch(pathIndex, swIndex)));

                    // Set up the input section of the port source path to read from the port input detector
                    power = ReadPortPowerDetector(ravenBrick, moduleNum, pathIndex, portDetector[moduleNum].detEn);

                    // Turn switch back on
                    RFDIAG.FlipMuxSwitches(ravenBrick, moduleNum, GetMuxSwitch(GetMuxPortPathOutputSwitch(pathIndex, swIndex)));

                    // Datalog
                    charString = GetMuxSwitchLabel(GetMuxPortPathOutputSwitch(pathIndex, swIndex), GetMuxPortPathOutputSwitchPos(pathIndex, swIndex) + 1);
                    IO.Print(commentString, "%s, Switch-Pos %s, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathLabel(pathIndex), charString, generatorID, level1, frequency / (FloatS)1e9, portDetector[moduleNum].label, GetMuxLabel(moduleNum));
                    GetTaskLimits("MuxOutputPath_Isolation", expected, loTol, hiTol, expected, loTol, hiTol);
                    loLimit = loTol;
                    hiLimit = expected + hiTol;
                    DcvDlogControl::SetStdfEnable(false);
                    TaskPass &= pDatalogger->DLog(testID++, rfPin, power - detRefPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
                    DcvDlogControl::SetStdfEnable(true);
                    TaskPass &= pDatalogger->DLog(testID++, rfPin, power - detRefPower, expected, loLimit, -loLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
                } // for swIndex
            } // skip test for mux input terminal J8

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Mux to Port Path Input DSA Check
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

            // check input DSA once only in J5_to_J1_OutputGainPath and J8_to_J1_OutputGainPath
            if(EnableCheckInputDSA && pathIndex == RFD_MUX_PORT_PATH_J51B)
            {
                pDatalogger->DLogTestTitle("RAVENCheckLOMuxModule_InputDSA");

                testID = 10000 * ravenBrick + 1000 * moduleNum;

                // Sets the mux input dsa corresponding to the passed input.
                DSAvalue = 0.0; // 0.25 dBm per bit
                RFDIAG.SetMuxInputDSA(ravenBrick, moduleNum, GetMuxPortPathMode(pathIndex), DSAvalue);

                // Set up the input section of the port source path to read from the port input detector
                dsa0DetPower = ReadPortPowerDetector(ravenBrick, moduleNum, pathIndex, portDetector[moduleNum].detEn);

                // Datalog
                GetTaskLimits("Mux_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathInputDSALabel(pathIndex), DSAvalue, generatorID, level1, frequency / (FloatS)1e9, portDetector[moduleNum].label, GetMuxLabel(moduleNum));
                expected = DSAvalue;
                loLimit = expected * 0.85 + loTol;
                hiLimit = expected * 1.15 + hiTol;
                TaskPass &= pDatalogger->DLog(testID++, rfPin, detRefPower - dsa0DetPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                pointNum = 0;
                for( unsigned short bitVal = 1; bitVal < NumBitsDSA; (EnableAllDSACodes ? bitVal++ : bitVal <<= 1), pointNum++ )
                {
                    // Sets the mux input dsa corresponding to the passed input.
                    DSAvalue = 0.25 * bitVal; // 0.25 dBm per bit
                    RFDIAG.SetMuxInputDSA(ravenBrick, moduleNum, GetMuxPortPathMode(pathIndex), DSAvalue);

                    // Set up the input section of the port source path to read from the port input detector
                    power = ReadPortPowerDetector(ravenBrick, moduleNum, pathIndex, portDetector[moduleNum].detEn);

                    // calculate attenuated power
                    attenuatedPower = dsa0DetPower - power;

                    xAxisDataArray[pointNum] = DSAvalue;
                    if(IsTesterSimulated == false) yAxisDataArray[pointNum] = attenuatedPower;
                    else yAxisDataArray[pointNum] = DSAvalue * (1 + 0.05 * (double)MATH.Rnd());

                    // Datalog
                    GetTaskLimits("Mux_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                    IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathInputDSALabel(pathIndex), DSAvalue, generatorID, level1, frequency / (FloatS)1e9, portDetector[moduleNum].label, GetMuxLabel(moduleNum));
                    expected = DSAvalue;
                    loLimit = expected * 0.85 + loTol;
                    hiLimit = expected * 1.15 + hiTol;
                    TaskPass &= pDatalogger->DLog(testID++, rfPin, attenuatedPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);


                    // Check each time through the loop to determine if the user has pressed Reset
                    if(HasUserRequestedReset() == true) break;
                } // for bitVal

                if(EnableDSAPlot)
                {
                    if(moduleNum < 3)
                    {
                        if(EnableAllDSACodes)
                        {
                            snprintf(descriptionString, sizeof(descriptionString), "InputDSA, 0.25dB Step, DET vs DIG Measure, Mux%i, %s", (int)moduleNum, (const char *)GetMuxPortPathLabel(pathIndex));
                            snprintf(plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_InputDSA_025dB_AttenvsAttenState_DETvsDIG_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)ravenBrick, (int)moduleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString);
                        }
                        else
                        {
                            snprintf(descriptionString, sizeof(descriptionString), "InputDSA, Major Carry Step, DET vs DIG Measure, Mux%i, %s", (int)moduleNum, (const char *)GetMuxPortPathLabel(pathIndex));
                            snprintf(plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_InputDSA_MajorCarry_AttenvsAttenState_DETvsDIG_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)ravenBrick, (int)moduleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString);
                        }
                        SetGNUplotGraphLabels(descriptionString, "Attenuation State", "Attenuation dBm", true);
                        GNUplot(xAxisDataArray, yAxisDataArray, y2AxisDataArray, pointNum, plotNameString, plotDsaLinearEnable);
                    }
                    else
                    {
                        if(EnableAllDSACodes)
                        {
                            snprintf(descriptionString, sizeof(descriptionString), "InputDSA, 0.25dB Step, DET Measure, Mux%i, %s", (int)moduleNum, (const char *)GetMuxPortPathLabel(pathIndex));
                            snprintf(plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_InputDSA_025dB_AttenvsAttenState_DET_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)ravenBrick, (int)moduleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString);
                        }
                        else
                        {
                            snprintf(descriptionString, sizeof(descriptionString), "InputDSA, Major Carry Step, DET Measure, Mux%i, %s", (int)moduleNum, (const char *)GetMuxPortPathLabel(pathIndex));
                            snprintf(plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_InputDSA_MajorCarry_AttenvsAttenState_DET_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)ravenBrick, (int)moduleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString);
                        }
                        SetGNUplotGraphLabels(descriptionString, "Attenuation State", "Attenuation dBm", true);
                        GNUplot(xAxisDataArray, yAxisDataArray, pointNum, plotNameString, plotDsaLinearEnable);
                    }
                } // if( EnableDSAPlot

                // Set the mux dsa back to 0.0.
                RFDIAG.SetMuxInputDSA(ravenBrick, moduleNum, GetMuxPortPathMode(pathIndex), 0.0);
            } // check input DSA once only

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Mux to Port Path Output DSA Check
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

            // Test Output DSAs on Bypass paths
            if( EnableCheckOutputDSAs
                && ( pathIndex == RFD_MUX_PORT_PATH_J51B
                    || pathIndex == RFD_MUX_PORT_PATH_J52B
                    || pathIndex == RFD_MUX_PORT_PATH_J53B
                    || pathIndex == RFD_MUX_PORT_PATH_J54B )
               )
            {
                pDatalogger->DLogTestTitle("RAVENCheckLOMuxModule_OutputDSA");

                testID = 10000 * ravenBrick + 1000 * moduleNum + 100 * pathIndex;

                // Sets the mux input dsa corresponding to the passed input.
                DSAvalue = 0.0; // 0.25 dBm per bit
                RFDIAG.SetMuxOutputDSA(ravenBrick, moduleNum, portModuleIndex, DSAvalue);

                // Set up the input section of the port source path to read from the port input detector
                dsa0DetPower = ReadPortPowerDetector(ravenBrick, moduleNum, pathIndex, portDetector[moduleNum].detEn);

                // Datalog
                GetTaskLimits("Mux_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathOutputDSALabel(pathIndex), DSAvalue, generatorID, level1, frequency / (FloatS)1e9, portDetector[moduleNum].label, GetMuxLabel(moduleNum));
                expected = DSAvalue;
                loLimit = expected * 0.85 + loTol;
                hiLimit = expected * 1.15 + hiTol;
                TaskPass &= pDatalogger->DLog(testID++, rfPin, detRefPower - dsa0DetPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                pointNum = 0;
                for( unsigned short bitVal = 1; bitVal < NumBitsDSA; (EnableAllDSACodes ? bitVal++ : bitVal <<= 1), pointNum++ )
                {
                    // Sets the mux input dsa corresponding to the passed input.
                    DSAvalue = 0.25 * bitVal; // 0.25 dBm per bit
                    RFDIAG.SetMuxOutputDSA(ravenBrick, moduleNum, portModuleIndex, DSAvalue);

                    // Set up the input section of the port source path to read from the port input detector
                    power = ReadPortPowerDetector(ravenBrick, moduleNum, pathIndex, portDetector[moduleNum].detEn);

                    // calculate attenuated power
                    attenuatedPower = dsa0DetPower - power;

                    xAxisDataArray[pointNum] = DSAvalue;
                    if(IsTesterSimulated == false) yAxisDataArray[pointNum] = attenuatedPower;
                    else yAxisDataArray[pointNum] = DSAvalue * (1 + 0.05 * (double)MATH.Rnd());


                    // Datalog
                    GetTaskLimits("Mux_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                    IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathOutputDSALabel(pathIndex), DSAvalue, generatorID, level1, frequency / (FloatS)1e9, portDetector[moduleNum].label, GetMuxLabel(moduleNum));
                    expected = DSAvalue;
                    loLimit = expected * 0.85 + loTol;
                    hiLimit = expected * 1.15 + hiTol;
                    TaskPass &= pDatalogger->DLog(testID++, rfPin, attenuatedPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                    // Check each time through the loop to determine if the user has pressed Reset
                    if(HasUserRequestedReset() == true) break;
                } // for bitVal

                if(EnableDSAPlot)
                {
                    if(EnableAllDSACodes)
                    {
                        snprintf(descriptionString, sizeof(descriptionString), "OutputDSA, 0.25dB Step, DET Measure, Mux%i, %s", (int)moduleNum, (const char *)GetMuxPortPathLabel(pathIndex));
                        snprintf(plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_OutputDSA_025dB_AttenvsAttenState_DET_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)ravenBrick, (int)moduleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString);
                    }
                    else
                    {
                        snprintf(descriptionString, sizeof(descriptionString), "OutputDSA, Major Carry Step, DET Measure, Mux%i, %s", (int)moduleNum, (const char *)GetMuxPortPathLabel(pathIndex));
                        snprintf(plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_OutputDSA_MajorCarry_AttenvsAttenState_DET_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)ravenBrick, (int)moduleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString);
                    }
                    SetGNUplotGraphLabels(descriptionString, "Attenuation State", "Attenuation dBm", true);
                    GNUplot(xAxisDataArray, yAxisDataArray, pointNum, plotNameString, plotDsaLinearEnable);
                } // if( EnableDSAPlot

                // Set the mux dsa back to 0.0.
                RFDIAG.SetMuxOutputDSA(ravenBrick, moduleNum, portModuleIndex, 0.0);
            } // skip test for mux input terminal J8 and output gain paths

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Mux to Port Path Output Isolation Path Check
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

            // Test Output Isolation on Gain paths
            if( EnableCheckPathsIsolation
                && (pathIndex == RFD_MUX_PORT_PATH_J51G
                    || pathIndex == RFD_MUX_PORT_PATH_J52G
                    || pathIndex == RFD_MUX_PORT_PATH_J53G
                    || pathIndex == RFD_MUX_PORT_PATH_J54G)
               )
               
            {
                pDatalogger->DLogTestTitle("RAVENCheckLOMuxModule_OutputGainPath_OutputSwitchTerminated");

                testID = 10000 * ravenBrick + 1000 * moduleNum;

                // Terminates port. Output dsa will be set to 31.75dBm.
                RFDIAG.SetMuxOutputTerminated(ravenBrick, moduleNum, portModuleIndex);
                TIME.Wait(SourceDelay);

                // Set up the input section of the port source path to read from the port input detector
                power = ReadPortPowerDetector(ravenBrick, moduleNum, pathIndex, portDetector[moduleNum].detEn);

                //cout << "power = " << power << "\tdetRefPower = " << detRefPower << endl;

                // calculate attenuated power
                relativePower = power - detRefPower;

                // Datalog
                IO.Print(commentString, "%s, OutputTerminated, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathLabel(pathIndex), generatorID, level1, frequency / (FloatS)1e9, portDetector[moduleNum].label, GetMuxLabel(moduleNum));
                GetTaskLimits("MuxOutputPath_Isolation", expected, loTol, hiTol, expected, loTol, hiTol);
                loLimit = loTol;
                hiLimit = expected + hiTol;
                DcvDlogControl::SetStdfEnable(false);
                TaskPass &= pDatalogger->DLog(testID++, rfPin, relativePower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
                DcvDlogControl::SetStdfEnable(true);
                TaskPass &= pDatalogger->DLog(testID++, rfPin, relativePower, expected, loLimit, -loLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

            } // skip test for mux input terminal J8 and output gain paths

            // set source to low level
            RFDIAG.SetSourceMux(ravenBrick, moduleNum, frequency, (moduleNum < 3 ? -100.0 : -20), GetMuxPortPathMode(pathIndex));
            TIME.Wait(SourceDelay);

            // ResetMux - Resets the entire mux. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
            RFDIAG.ResetMux(ravenBrick, moduleNum);

            // Check each time through the loop to determine if the user has pressed Reset
            if(HasUserRequestedReset() == true) break;
        } // end for pathIndex

        // Check each time through the loop to determine if the user has pressed Reset
        if(HasUserRequestedReset() == true) break;
    } // for brick
}

void RAVENCheckLOMuxModule::CheckMuxToMuxPaths()
{
    //UTL_RFDIAG      RFDIAG;
    double          v1;
    double          v2;
    double          p1;             // source level1 in dBm at mux input
    double          p2;             // source level2 in dBm at mux input
    double          refValue;
    double          refPower;
    double          relValue;
    double          relPower;
    double          power;
    double          value;
    FloatS          expected;
    FloatS          loLimit;
    FloatS          hiLimit;
    FloatS          loTol;
    FloatS          hiTol;
    int             testID;
    UnsignedS       generatorID;

    FloatS          frequency = SelectedLOFrequency; //5e9;    // source frequency
    FloatS          level1 = 0.0;     // source level1 in dBm at mux input
    FloatS          level2 = -20.0;     // source level2 in dBm at mux input
    FloatS          DSAInput = 0.0;     // input DSA value (0.0dBm-31.75dBm). DSA corresponds to the passed input
    FloatS          DSAOutput = 0.0;    // output DSA value (0.0dBm-31.75dBm). DSA corresponds to the passed port #
    FloatS          DSAvalue;
    PinM            rfPin;

    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE;
    StringS         commentString = "DLOGCOMMENT";
    StringS         charString = "";
    int             numDigits = 3;

    double          slope = -0.0245;            // detector slope (V/dB)
    double          intercept = 22.0;           // detector intercept (dBm)
                                                //
    int             moduleNum = 3;
    int numBricks = RFDIAG.GetNumBricks();

    StringS rfTestTitleStringArray[RFD_MUX_PATH_NUM] = {
        "RAVENCheckLOMuxModule_J5toDetector1",
        "RAVENCheckLOMuxModule_J5toJ6",
        "RAVENCheckLOMuxModule_J5toJ7",
        "RAVENCheckLOMuxModule_J5toJ8",
        "RAVENCheckLOMuxModule_J8toDetector2"
    };

    for( int brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)ravenBrick);

        rfPin = GetFirstPinForBrick(ravenBrick);

        for( RFD_MUX_PATH pathIndex = RFD_MUX_PATH_J5DET; pathIndex < RFD_MUX_PATH_NUM; pathIndex = RFD_MUX_PATH(pathIndex + 1) )
        {
            // source power levels to program in dBm that are used to calibrate transfer function of the AD8318 power detectors
            level1 = 0.0;
            level2 = -20.0; //(moduleNum < 3 ? -30.0 : -20.0);

            pDatalogger->DLogTestTitle(rfTestTitleStringArray[pathIndex]);

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Calibrate transfer function of the AD8318 power detectors
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Sets up the mux input section based on the pathIndex
            // Then calibrates the detector using the 2 levels. Leaves path set and souce set to level1.
            // Returns true if source is present
            if(CalibrateAndCheckRangeMuxPowerDetector(ravenBrick, moduleNum, pathIndex, level1, level2, frequency) == false)
            {
                pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
                continue;
            }
            //TIME.Wait(0.01);

            testID = 10000 * ravenBrick + 1000 * moduleNum;

            // returns the generator IDs for the given brick # (1-2), mux # (1-3) and mux input
            generatorID = RFDIAG.GetGeneratorID(ravenBrick, moduleNum, GetMuxPathMode(pathIndex));

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Mux to Mux Path Input Switch Continuity Checks
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

            // measure mux detector
            refPower = ReadMuxPowerDetector(ravenBrick, moduleNum, pathIndex);

            // Datalog
            charString = "";
            for( int swIndex = 0; swIndex < 4; swIndex++ )
            {
                if(GetMuxPathInputSwitch(pathIndex, swIndex) == RFD_MUX_SW_NONE)
                {
                    continue;
                }
                charString += " " + GetMuxSwitchLabel(GetMuxPathInputSwitch(pathIndex, swIndex), GetMuxPathInputSwitchPos(pathIndex, swIndex));
            }
            //cout << "Name : "<< commentString <<"\t\tBrick: "   << ravenBrick << "\t Mux Module: " << moduleNum <<  "\t\tValue: " << v1 << " Volts" << "\tPower: " << power << " dBm" << endl;
            GetTaskLimits("MuxInputSwitch_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
            loLimit = expected + loTol;
            hiLimit = expected + hiTol;
            IO.Print(commentString, "\t%s, Continuity, Switch-Pos%s, Gen%i, %.2f dBm, %.1f GHz, %s", GetMuxPathLabel(pathIndex), charString, generatorID, level1, frequency / (FloatS)1e9, GetMuxLabel(moduleNum));
            TaskPass &= pDatalogger->DLog(testID++, rfPin, refPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DBM, commentString, numDigits);

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Mux to Mux Path Input Switch Isolation Checks
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            for( int swIndex = 0; swIndex < 4; swIndex++ )
            {
                if(GetMuxPathInputSwitch(pathIndex, swIndex) == RFD_MUX_SW_NONE)
                {
                    continue;
                }

                // Turn off switch under test
                RFDIAG.FlipMuxSwitches(ravenBrick, moduleNum, GetMuxSwitch(GetMuxPathInputSwitch(pathIndex, swIndex)));
                // measure mux detector
                power = ReadMuxPowerDetector(ravenBrick, moduleNum, pathIndex);
                // Turn switch back on
                RFDIAG.FlipMuxSwitches(ravenBrick, moduleNum, GetMuxSwitch(GetMuxPathInputSwitch(pathIndex, swIndex)));

                // Datalog
                charString = GetMuxSwitchLabel(GetMuxPathInputSwitch(pathIndex, swIndex), GetMuxPathInputSwitchPos(pathIndex, swIndex) + 1);
                //cout << "Name : "<< commentString <<"\t\tBrick: "   << ravenBrick << "\t Mux Module: " << moduleNum <<  "\t\tValue: " << v1 << " Volts" << "\tPower: " << power << " dBm" << endl;
                GetTaskLimits("MuxInputSwitch_Isolation", expected, loTol, hiTol, expected, loTol, hiTol);
                loLimit = loTol;
                hiLimit = expected + hiTol;
                IO.Print(commentString, "\t%s, Isolation, Switch-Pos %s, Gen%i, %.2f dBm, %.1f GHz, %s", GetMuxPathLabel(pathIndex), charString, generatorID, level1, frequency / (FloatS)1e9, GetMuxLabel(moduleNum));
                TaskPass &= pDatalogger->DLog(testID++, rfPin, power - refPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
            }

            // set source to a very low power level
            RFDIAG.SetSourceMux(ravenBrick, moduleNum, frequency, (moduleNum < 3 ? -100.0 : -20), GetMuxPathMode(pathIndex));
            TIME.Wait(SourceDelay);

            // Check each time through the loop to determine if the user has pressed Reset
            if(HasUserRequestedReset() == true) break;
        } // end for pathIndex

          // ResetMux - Resets the entire mux. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
        RFDIAG.ResetMux(ravenBrick, moduleNum);

        // Check each time through the loop to determine if the user has pressed Reset
        if(HasUserRequestedReset() == true) break;
    } // for brick
}

//------------------------------------------------------------------------------
// Method: 			HasUserRequestedReset
// Description:		Determines if the user has pressed reset button
// Preconditions:
// Inputs:
// Return:			true= reset has been pressed
// 					false= reset has not been pressed
// Notes:
//------------------------------------------------------------------------------
bool RAVENCheckLOMuxModule::HasUserRequestedReset()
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
} // RAVENCheckLOMuxModule::HasUserRequestedReset()


bool RAVENCheckLOMuxModule::CalibratePortPowerDetector(int ravenBrick, int moduleNum, RFD_MUX_PORT_PATH pathIndex, RFPortMonitorS detector, FloatS level1, FloatS level2, FloatS frequency)
{
    bool            rtnBool = false;
    bool            measBool = false;
    //UTL_RFDIAG      RFDIAG;
    double          v1;
    double          v2;
    double          p1;             // source level1 in dBm at mux input
    double          p2;             // source level2 in dBm at mux input
    double          power;
    UnsignedS       generatorID;
    StringS         commentString = "";

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Calibrate transfer function of the AD8318 power detectors
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // set source to first known power level
    RFDIAG.SetLO(ravenBrick, moduleNum, frequency, level2, RF_PORT_SRC_MODE_A);
//    RFDIAG.SetSourceMux(ravenBrick, moduleNum, frequency, level2, GetMuxPortPathMode(pathIndex));
//    if(RFDIAG.SetSourceMux(ravenBrick, moduleNum, frequency, level2, GetMuxPortPathMode(pathIndex)))
    {
        if(ExpandedDatalog)  cout << "\n----------------------Calibrate transfer function of the AD8318 Port Power Detectors----------- " << endl;

        TIME.Wait(SourceDelay);

        // returns the generator IDs for the given brick # (1-2), mux # (1-3) and mux input
        generatorID = RFDIAG.GetGeneratorID(ravenBrick, moduleNum, GetMuxPortPathMode(pathIndex));

        // Set up the mux input DSA and one mux output section based on the port # (1-4). DSA values of 0.0dBm and gain mode (true or false) will be used.
        RFDIAG.SetMuxInputDSA(ravenBrick, moduleNum, GetMuxPortPathMode(pathIndex), 0.0);
        RFDIAG.SetMuxOutput(ravenBrick, moduleNum, GetMuxPortPathPort(pathIndex), 0.0, GetMuxPortPathGain(pathIndex));

        // Terminate the input section of the port and take level2 reading from the port input detector
        RFDIAG.SetPortRcvRF(ravenBrick, GetMuxPortPathPort(pathIndex), false, RF_PORT_DISCRIMINATOR_BYPASS, false, true, true);
        RFDIAG.SetPortSrcInput(ravenBrick, GetMuxPortPathPort(pathIndex), RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
        TIME.Wait(SourceDelay);
        v2 = RFDIAG.ReadPortMonitor(ravenBrick, GetMuxPortPathPort(pathIndex), detector);

        // set source to second known power level
        RFDIAG.SetLO(ravenBrick, moduleNum, frequency, level1, RF_PORT_SRC_MODE_A);
        RFDIAG.SetSourceMux(ravenBrick, moduleNum, frequency, level1, GetMuxPortPathMode(pathIndex));
        TIME.Wait(SourceDelay);

        // Set up the mux input DSA and one mux output section based on the port # (1-4). DSA values of 0.0dBm and gain mode (true or false) will be used.
        RFDIAG.SetMuxInputDSA(ravenBrick, moduleNum, GetMuxPortPathMode(pathIndex), 0.0);
        RFDIAG.SetMuxOutput(ravenBrick, moduleNum, GetMuxPortPathPort(pathIndex), 0.0, GetMuxPortPathGain(pathIndex));

        // Set up the input section of the port source path and read from the port input detector
        RFDIAG.SetPortRcvRF(ravenBrick, GetMuxPortPathPort(pathIndex), false, RF_PORT_DISCRIMINATOR_BYPASS, false, true, true);
        RFDIAG.SetPortSrcInput(ravenBrick, GetMuxPortPathPort(pathIndex), RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
        TIME.Wait(SourceDelay);
        v1 = RFDIAG.ReadPortMonitor(ravenBrick, GetMuxPortPathPort(pathIndex), detector);

        // calculate transfer function of the AD8318 for the port detectors - including path loss that detector sees
        p1 = level1 - GetMuxPortPathLoss(pathIndex);
        p2 = level2 - GetMuxPortPathLoss(pathIndex);
        PortDetectorSlope = (v1 - v2) / (p1 - p2) + 1e-21;    // V/dBm - added offset (1e-21) to prevent divide by zero
        PortDetectorIntercept = p1 - v1 / PortDetectorSlope;  // dBm

        if(RFDumpTrace)
        {
            RFDIAG.Dump(1);
            if(RFDIAG.GetNumBricks() == 2) RFDIAG.Dump(2);
        }

        if(ExpandedDatalog)
        {
            // port power detector debug prints
            cout << "\tCalculate transfer function of the AD8318 for the port detector" << endl;
            cout << "\tPortDetectorSlope = (v1-v2)/(p1-p2)" << endl;
            cout << "\tPortDetectorIntercept = p1 - v1/PortDetectorSlope" << endl;
            cout << "\tPower Levels at Detector     p1 : " << p1 << " dBm" << "\tp2: " << p2 << " dBm" << endl;
            cout << "\tVoltage Measured by Detector v1 : " << v1 << " V" << "\tv2: " << v2 << " V" << endl;
            cout << "\tPortDetectorSlope: " << PortDetectorSlope << " V/dBm" << "\tPortDetectorIntercept: " << PortDetectorIntercept << " dBm" << endl;
        }
        rtnBool = true;
    }
    //else
    //{
    //    rtnBool = false;
    //}
    return( rtnBool );

} // RAVENCheckLOMuxModule::CalibratePortPowerDetector()


double RAVENCheckLOMuxModule::ReadPortPowerDetector(int ravenBrick, int moduleNum, RFD_MUX_PORT_PATH pathIndex, RFPortMonitorS detector)
{
    //UTL_RFDIAG      RFDIAG;
    double          v1;
    double          power;

    RAVEN_TRACE( "----------------------ReadPortPowerDetector " , detector )

    // Set up the input section of the port source path and read from the port input detector
    RFDIAG.SetPortRcvRF(ravenBrick, GetMuxPortPathPort(pathIndex), false, RF_PORT_DISCRIMINATOR_BYPASS, false, true, true);
    RFDIAG.SetPortSrcInput(ravenBrick, GetMuxPortPathPort(pathIndex), RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
    TIME.Wait(SourceDelay);
    v1 = RFDIAG.ReadPortMonitor(ravenBrick, GetMuxPortPathPort(pathIndex), detector);

    // calculate power
    power = v1 / PortDetectorSlope + PortDetectorIntercept;
    //power = MATH.Log(MATH.Pow(10.0,v1/PortDetectorSlope/10.0)+MATH.Pow(10.0,PortDetectorIntercept/10.0)+1e-21) * 10.0;  // added offset (10log(1e-21)) to prevent a log answer to go lower than -210dBm

    return( power );
}


bool RAVENCheckLOMuxModule::CalibrateAndCheckRangeMuxPowerDetector(int ravenBrick, int moduleNum, RFD_MUX_PATH pathIndex, FloatS level1, FloatS level2, FloatS frequency)
{
    bool            rtnBool = false;
    bool            measBool = false;
    //UTL_RFDIAG      RFDIAG;
    double          v1;
    double          v2;
    double          p1;             // source level1 in dBm at mux input
    double          p2;             // source level2 in dBm at mux input
    double          power;

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Calibrate transfer function of the AD8318 power detectors
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // set source to first known power level
    //if(RFDIAG.SetSourceMux(ravenBrick, moduleNum, frequency, level2, GetMuxPathMode(pathIndex)))
    RFDIAG.SetSourceMux(ravenBrick, moduleNum, frequency, level2, GetMuxPathMode(pathIndex));
    {
        if(ExpandedDatalog)  cout << "\n----------------------Calibrate transfer function of the AD8318 Mux Power Detectors----------- " << endl;

        TIME.Wait(SourceDelay);

        // measure mux detector
        v2 = RFDIAG.ReadMuxDetector(ravenBrick, moduleNum, GetMuxPathMode(pathIndex));

        // set source to second known power level
        RFDIAG.SetSourceMux(ravenBrick, moduleNum, frequency, level1, GetMuxPathMode(pathIndex));
        TIME.Wait(SourceDelay);

        // measure mux detector
        v1 = RFDIAG.ReadMuxDetector(ravenBrick, moduleNum, GetMuxPathMode(pathIndex));

        // calculate transfer function of the AD8318 for the port detectors - including path loss that detector sees
        p1 = level1; // - GetMuxPathLoss(pathIndex);
        p2 = level2; // - GetMuxPathLoss(pathIndex);
        MuxDetectorSlope = (v1 - v2) / (p1 - p2) + 1e-21;    // V/dBm - added offset (1e-21) to prevent divide by zero
        MuxDetectorIntercept = p1 - v1 / MuxDetectorSlope;  // dBm

        if(RFDumpTrace)
        {
            RFDIAG.Dump(1);
            if(RFDIAG.GetNumBricks() == 2) RFDIAG.Dump(2);
        }

        if(ExpandedDatalog)
        {
            // mux power detector debug prints
            cout << "\tCalculate transfer function of the AD8318 for the mux detector" << endl;
            cout << "\tMuxDetectorSlope = (v1-v2)/(p1-p2)" << endl;
            cout << "\tMuxDetectorIntercept = p1 - v1/MuxDetectorSlope" << endl;
            cout << "\tPower Levels at Detector     p1 : " << p1 << " dBm" << "\tp2: " << p2 << " dBm" << endl;
            cout << "\tVoltage Measured by Detector v1 : " << v1 << " V" << "\tv2: " << v2 << " V" << endl;
            cout << "\tMuxDetectorSlope: " << MuxDetectorSlope << " V/dBm" << "\tMuxDetectorIntercept: " << MuxDetectorIntercept << " dBm" << endl;
        }
        rtnBool = true;
    }
    //else
    //{
    //    rtnBool = false;
    //}
    return( rtnBool );

} // RAVENCheckLOMuxModule::CalibrateAndCheckRangeMuxPowerDetector()


double RAVENCheckLOMuxModule::ReadMuxPowerDetector(int ravenBrick, int moduleNum, RFD_MUX_PATH pathIndex)
{
    FloatS          v1;
    double          power;

    RAVEN_TRACE( "----------------------ReadMuxPowerDetector " , GetMuxPathMode(pathIndex) )

    // ReadMuxDetector _ Reads back the voltage from the detector based on the mode.
    v1 = RFDIAG.ReadMuxDetector(ravenBrick, moduleNum, GetMuxPathMode(pathIndex));

    // calculate power
    power = v1 / MuxDetectorSlope + MuxDetectorIntercept;

    return( power );
}
#endif //UNUSED_CODE
void RAVENCheckLOMuxModule::GetCharParameters()  
{
    // EnableCheckPowerMonitors
    EnableCheckPowerMonitors = false;
    if(!GetCharParameter("EnableCheckPowerMonitors", EnableCheckPowerMonitors))
    {
        cout << "Internal Error: Characaterization Parameter EnableCheckPowerMonitors not found" << endl;
    }
    RAVEN_TRACE("EnableCheckPowerMonitors = ",  EnableCheckPowerMonitors)

    // EnableCheckTempMonitors
    EnableCheckTempMonitors = false;
    if(!GetCharParameter("EnableCheckTempMonitors", EnableCheckTempMonitors))
    {
        cout << "Internal Error: Characaterization Parameter EnableCheckTempMonitors not found" << endl;
    }
    RAVEN_TRACE("EnableCheckTempMonitors = ",  EnableCheckTempMonitors)

    // EnableCheckMuxToPortPaths 
    EnableCheckMuxToPortPaths = false;
    if(!GetCharParameter("EnableCheckMuxToPortPaths", EnableCheckMuxToPortPaths))
    {
        cout << "Internal Error: Characaterization Parameter EnableCheckMuxToPortPaths not found" << endl;
    }
    RAVEN_TRACE("EnableCheckMuxToPortPaths = ",  EnableCheckMuxToPortPaths)

    // SelectedLOFrequency 
    SelectedLOFrequency = 5e9;
    if(!GetCharParameter("SelectedLOFrequency", SelectedLOFrequency))
    {
        cout << "Internal Error: Characaterization Parameter SelectedLOFrequency not found" << endl;
    }
    if(SelectedLOFrequency < 1e9 || SelectedLOFrequency > 6e9) SelectedLOFrequency = 5e9;
    RAVEN_TRACE("SelectedLOFrequency = ",  SelectedLOFrequency)

    // EnableCheckPathsIsolation
    EnableCheckPathsIsolation = false;
    if(!GetCharParameter("EnableCheckPathsIsolation", EnableCheckPathsIsolation))
    {
        cout << "Internal Error: Characaterization Parameter EnableCheckPathsIsolation not found" << endl;
    }
    RAVEN_TRACE("EnableCheckPathsIsolation = ",  EnableCheckPathsIsolation)

    // EnableCheckInputDSA
    EnableCheckInputDSA = false;
    if(!GetCharParameter("EnableCheckInputDSA", EnableCheckInputDSA))
    {
        cout << "Internal Error: Characaterization Parameter EnableCheckInputDSA not found" << endl;
    }
    RAVEN_TRACE("EnableCheckInputDSA = ",  EnableCheckInputDSA)

    // EnableCheckOutputDSAs
    EnableCheckOutputDSAs = false;
    if(!GetCharParameter("EnableCheckOutputDSAs", EnableCheckOutputDSAs))
    {
        cout << "Internal Error: Characaterization Parameter EnableCheckOutputDSAs not found" << endl;
    }
    RAVEN_TRACE("EnableCheckOutputDSAs = ",  EnableCheckOutputDSAs)

    // EnableDSAPlot
    EnableDSAPlot = false;
    if(!GetCharParameter("EnableDSAPlot", EnableDSAPlot))
    {
        cout << "Internal Error: Characaterization Parameter EnableDSAPlot not found" << endl;
    }
    RAVEN_TRACE("EnableDSAPlot = ",  EnableDSAPlot)

    // EnableDSAPlot
    EnableDSAPlotSave = false;
    if(!GetCharParameter("EnableDSAPlotSave", EnableDSAPlotSave))
    {
        cout << "Internal Error: Characaterization Parameter EnableDSAPlotSave not found" << endl;
    }
    RAVEN_TRACE("EnableDSAPlotSave = ",  EnableDSAPlotSave)

    // EnableAllDSACodes
    EnableAllDSACodes = false;
    if(!GetCharParameter("EnableAllDSACodes", EnableAllDSACodes))
    {
        cout << "Internal Error: Characaterization Parameter EnableAllDSACodes not found" << endl;
    }
    RAVEN_TRACE("EnableAllDSACodes = ",  EnableAllDSACodes)

} // GetCharParameters()

UDSTASK_CLASS(RAVENCheckLOMuxModule)


