// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: May 10, 2010
// File: RF32CheckDistributionModule.cpp
// Description: RF32 DCV source file
//

#include "RF32CheckDistributionModule.h"
//#include <UDIAGS_ControlLayer.h>
//#include <unistd.h>
#include "RF32CheckTestIDRegistry.h"      // for localRegistry[]
#include "GNUplot.h"                      // for GNUPlot, SetGNUplotGraphLabels
#include "GNUplotSV.h"                    // for GNUPlotSV
#include "DcvDlogControl.h"

using namespace DCV;
using namespace std;



void RF32CheckDistributionModule::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter( "SelectedModule", "0=All Modules, 1=MuxA, 2=MuxB, 3=LOMux.", IntS(0));
    AddCharParameter( "EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter( "EnablePlotSave", "TRUE=Enable Plot Save.", BoolS(false));
    AddCharParameter( "EnableAllDSACodes", "TRUE = Enable All DSA Codes (0.25dB/Step), FALSE = DSA Steps on Major Carry.", BoolS(false));
}

void RF32CheckDistributionModule::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( 3e-3 );
}

void RF32CheckDistributionModule::DCVTaskExecute() // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( !(TaskSetupPassed==true || ContinueOnCheckSetupFail==true) ) return;

    // Basic task attributes
    if( DCVTrace )
    {
        //cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
        //cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        //cout << "\tInternalName: " << GetInternalName() << endl;
        //cout << "\tExternalName: " << GetExternalName() << endl;
        //cout << "\tDescription: " << GetDescription() << endl;
        //cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    // Determine tester mode (using tester or using simulator)
    IsTesterSimulated = SYS.TesterSimulated();

	// Use generic datalogger
	pDatalogger->useRegistry(localRegistry);

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get Characterization Parameters
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    GetCharParameters();

    CheckCPLD();
    CheckPowerMonitors();
    CheckTempMonitors();
    CheckMuxToMuxPaths();
    CheckMuxToPortPaths();

}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CheckDistributionModule::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    //RFDIAG.SetDebug(RF_DEBUG_OFF);
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( 3e-3 );
}

void RF32CheckDistributionModule::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}



void RF32CheckDistributionModule::CheckCPLD()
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

    int numBricks = RFDIAG.GetNumBricks();

    pDatalogger->DLogTestTitle( "RF32CheckDistributionModule_CPLD_Revision" );

    for( BrickNum = 1; BrickNum <= numBricks; BrickNum++ )
    {
        BrickNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);

        for( ModuleNum = 1; ModuleNum <= 3 ;ModuleNum++ )
        {
            // print column headings
            //cout << "TestID,Slot,Chan,Actual     Target      Lower       Upper,     Unit,   Description" << endl;

            testID = BrickNum*10000 + ModuleNum*1000;
            //CPLD Revision
            regValue = RFDIAG.GetMuxCPLDRevision (BrickNum, ModuleNum);
            //cout <<"CPLD Version"<< "\tBrick: "   << BrickNum << "\t Mux Module: " << ModuleNum <<  "\t\tCPLD Version: " << CPLD_Version <<  endl;
            expected = 1;
            loLimit = 1;
            hiLimit = 9999;
            GetTaskLimits ("RF32CheckDistributionModule_CPLD_Revision", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
            IO.Print(commentString, "CPLD Version %u, %s ", regValue, GetMuxLabel(ModuleNum ) );
            TaskPass &= pDatalogger->DLog( testID, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString );

        }// For ModuleNum

    }// For BrickNum
}



void RF32CheckDistributionModule::CheckPowerMonitors()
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

    int numBricks = RFDIAG.GetNumBricks();

    struct monitors
    {
        StringS         name;
        RF_MUX_MONITOR  monitorEnum;
        DLOG_UNIT_ENUM  baseUnit;
    }
    monitors [] =
    {
        { "RF_MUX_DETECTOR_1",  RF_MUX_DETECTOR_1,      DLOG_UNIT_VOLT   },
        { "RF_MUX_DETECTOR_2",  RF_MUX_DETECTOR_2,      DLOG_UNIT_VOLT   },
        { "RF_MUX_P3_3V_B1",    RF_MUX_P3_3V_B1,        DLOG_UNIT_VOLT   },
        { "RF_MUX_P3_3V_B2",    RF_MUX_P3_3V_B2,        DLOG_UNIT_VOLT   },
        { "RF_MUX_P3_3V_B3",    RF_MUX_P3_3V_B3,        DLOG_UNIT_VOLT   },
        { "RF_MUX_P10V",        RF_MUX_P10V,            DLOG_UNIT_AMP    },
    };


    pDatalogger->DLogTestTitle( "RF32CheckDistributionModule_PowerSupplyMonitors" );

    for( BrickNum = 1; BrickNum <= numBricks; BrickNum++ )
    {
        BrickNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);

        for( ModuleNum = 1; ModuleNum <= 3 ;ModuleNum++ )
        {

            for( int monitorIndex = 0; monitorIndex < sizeof(monitors)/sizeof(monitors[0]); ++monitorIndex )
            {
                testID = 10000*BrickNum + 1000*ModuleNum + monitorIndex;
                //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
                value = RFDIAG.ReadMuxMonitor (BrickNum, ModuleNum, monitors[monitorIndex].monitorEnum);
                //RFDIAG.SetDebug(RF_DEBUG_OFF);
                GetTaskLimits (monitors[monitorIndex].name, expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
                if( ModuleNum == 3)
                    loLimit -= 0.4; // TODO: Need to lower limit, SMA100 generator does not go below -20dBm for LO
                IO.Print(commentString, "%s, %s", monitors[monitorIndex].name, GetMuxLabel(ModuleNum ) );
                DcvDlogControl::SetStdfEnable(false);
                TaskPass &= pDatalogger->DLog( testID, rfPin, value, expected, loLimit, hiLimit, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits );
                DcvDlogControl::SetStdfEnable(true);
                TaskPass &= pDatalogger->DLog( testID, rfPin, value, expected, loLimit-0.1, hiLimit+0.1, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits );
            } // end for monitor
        }// for mux
    }// for brick
}

void RF32CheckDistributionModule::CheckTempMonitors()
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
    monitors [] =
    {
        { "RF_MUX_TEMP_1",  RF_MUX_TEMP_1,  30.0,   15.0,   55.0,   DLOG_UNIT_DEGREE },
        { "RF_MUX_TEMP_2",  RF_MUX_TEMP_2,  30.0,   15.0,   55.0,   DLOG_UNIT_DEGREE },
    };


    pDatalogger->DLogTestTitle( "RF32CheckDistributionModule_TemperatureMonitors" );

    for( BrickNum = 1; BrickNum <= numBricks; BrickNum++ )
    {
        BrickNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);

        for( ModuleNum = 1; ModuleNum <= 3 ;ModuleNum++ )
        {

            for( int monitorIndex = 0; monitorIndex < sizeof(monitors)/sizeof(monitors[0]); ++monitorIndex )
            {
                testID = 10000*BrickNum + 1000*ModuleNum + monitorIndex;
                //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
                value = RFDIAG.ReadMuxMonitor (BrickNum, ModuleNum, monitors[monitorIndex].monitorEnum);
                //RFDIAG.SetDebug(RF_DEBUG_OFF);
                GetTaskLimits (monitors[monitorIndex].name, expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
                IO.Print(commentString, "%s, %s", monitors[monitorIndex].name, GetMuxLabel(ModuleNum ) );
                TaskPass &= pDatalogger->DLog( testID, rfPin, value, expected, loLimit, hiLimit, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits );
            } // end for monitor
        }// for mux
    }// for brick
}

void RF32CheckDistributionModule::CheckMuxToPortPaths()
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
    FloatS          frequency = 1e9;    // source frequency
    FloatS          level1 = 0.0;       // source level1 in dBm at mux input
    FloatS          level2 = -20.0;     // source level2 in dBm at mux input
    FloatS          DSAvalue;
    const unsigned  NumBitsDSA = 128;
    double          xAxisDataArray[NumBitsDSA];
    double          yAxisDataArray[NumBitsDSA];
    double          y2AxisDataArray[NumBitsDSA];
    unsigned short  pointNum;
    PinM            rfPin;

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

    double          slope = -0.0245;            // detector slope (V/dB)
    double          intercept = 22.0;           // detector intercept (dBm)

    // port detectors used for mux module measurements
    struct portDetector
    {
        StringS         label;
        RFPortMonitorS  detEn;
    }
    portDetector [4] =
    {
        { "PORT_DET1",    RF_PORT_DETECTOR_1 },   // index not used
        { "PORT_DET1",    RF_PORT_DETECTOR_1 },   // used to measure mux module 1 (A)
        { "PORT_DET2",    RF_PORT_DETECTOR_2 },   // used to measure mux module 2 (B)
        { "PORT_DET4",    RF_PORT_DETECTOR_4 },   // used to measure mux module 3 (LO)
    };

    int numBricks = RFDIAG.GetNumBricks();

    gethostname( hostnameString, sizeof(hostnameString) );


    for( BrickNum = 1; BrickNum <= numBricks; BrickNum++ )
    {
        IsDigitizerSettled = false;
        BrickNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);

        for( ModuleNum = 1; ModuleNum <= 3 ;ModuleNum++ )
        {
            // allow for skipping non-selected modules
            if( SelectedModule!=0 && SelectedModule!=IntS((int)ModuleNum)) continue;

            for( RFD_MUX_PORT_PATH pathIndex = RFD_MUX_PORT_PATH_J51G; pathIndex < RFD_MUX_PORT_PATH_NUM; pathIndex = RFD_MUX_PORT_PATH(pathIndex + 1) )
            {
                // Get source power levels that are used to calibrate transfer function of the AD8318 power detectors
                if(ModuleNum < 3)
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
                if( CalibratePortPowerDetector(pathIndex, portDetector[ModuleNum].detEn, level1, level2, frequency) == false)
                    continue;
                //TIME.Wait(0.01);

                // returns the generator IDs for the given brick # (1-2), mux # (1-3) and mux input
                generatorID = RFDIAG.GetGeneratorID( BrickNum, ModuleNum, GetMuxPortPathMode(pathIndex) );

                // Get mux to port path info
                portModuleIndex = GetMuxPortPathPort(pathIndex);
                rfPin = GetGabPin( GetMuxPortPathPortNum( pathIndex, BrickNum ));

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Mux to Port Path Gain/Bypass and Output Switch Continuity Checks
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                pDatalogger->DLogTestTitle( (GetMuxPortPathGain(pathIndex) ? "RF32CheckDistributionModule_OutputGainPath_Continuity":"RF32CheckDistributionModule_OutputBypassPath_Continuity") );

                testID = 10000*BrickNum + 1000*ModuleNum;

                // Set up the input section of the port source path to read from the port input detector
                detRefPower = ReadPortPowerDetector( pathIndex, portDetector[ModuleNum].detEn);

                // Datalog
                charString = "";
                for(int swIndex = 0; swIndex < 4; swIndex++)
                {
                    if(GetMuxPortPathOutputSwitch(pathIndex, swIndex)==RFD_MUX_SW_NONE)
                        continue;

                    charString += " "+GetMuxSwitchLabel(GetMuxPortPathOutputSwitch(pathIndex, swIndex), GetMuxPortPathOutputSwitchPos(pathIndex, swIndex) );
                }
                // Datalog
                IO.Print(commentString, "%s, Switch-Pos%s, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathLabel(pathIndex), charString, generatorID, level1, frequency/(FloatS)1e9, portDetector[ModuleNum].label, GetMuxLabel(ModuleNum ) );
                //GetTaskLimits ("MuxOutputGainPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
                if(ModuleNum<3)
                {
                    if(GetMuxPortPathGain(pathIndex))
                        GetTaskLimits ("MuxOutputGainPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
                    else
                        GetTaskLimits ("MuxOutputBypassPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
                }
                else
                {
                    if(GetMuxPortPathGain(pathIndex))
                        GetTaskLimits ("LOMuxOutputGainPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
                    else
                        GetTaskLimits ("LOMuxOutputBypassPath_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
                }
                loLimit = expected + loTol;
                hiLimit = expected + hiTol;
                TaskPass &= pDatalogger->DLog( testID++, rfPin, detRefPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DBM, commentString, numDigits );

                // Setup to measure from digitizer
                measBool = Measure( pathIndex, level1, frequency, RFD_RESBW_1K, digRefPower );
                if( measBool==true )
                {
                    // Datalog
                    IO.Print(commentString, "%s, Switch-Pos%s, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathLabel(pathIndex), charString, generatorID, level1, frequency/(FloatS)1e9, DigInfoString, GetMuxLabel(ModuleNum ) );
                    TaskPass &= pDatalogger->DLog( testID++, rfPin, digRefPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DBM, commentString, numDigits );

                    // Plot time and logdbm captures on Mux modules 1 & 2 only
                    snprintf( plotNameString, sizeof(plotNameString), "%s", (const char *)((GetMuxPortPathGain(pathIndex) ? "OutputGainPath_Continuity_":"OutputBypassPath_Continuity_")+GetMuxPortPathLabel(pathIndex)+(ModuleNum==1?"_MuxA_":"_MuxB_")+rfPin.GetName() ) );
                    PlotTimeFreqData( plotTimeEnable, plotLogdbmEnable, plotViewEnable, plotNameString);
                }//if( measBool==true )

                // plot time
                //for (int n = 0; n < TimeDataM1D.GetSize(); n++)
                //    timeDataArray[n] = TimeDataM1D[SITE_1][n];
                //GNUplot_time( timeDataArray, TimeDataM1D.GetSize() );
                //GNUplot_dBm( timeDataArray, TimeDataM1D.GetSize() );



                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Mux to Port Path Gain/Bypass and Output Switch Isolation Checks
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                // skip test for mux input terminal J8
                if(pathIndex < RFD_MUX_PORT_PATH_J81G)
                {
                    pDatalogger->DLogTestTitle( (GetMuxPortPathGain(pathIndex) ? "RF32CheckDistributionModule_OutputGainPath_SwitchesIsolation":"RF32CheckDistributionModule_OutputBypassPath_SwitchesIsolation") );

                    testID = 10000*BrickNum + 1000*ModuleNum;

                    for(int swIndex = 0; swIndex < 4; swIndex++)
                    {
                        if(GetMuxPortPathOutputSwitch(pathIndex, swIndex)==RFD_MUX_SW_NONE)
                            continue;

                        // Turn off switch under test
                        RFDIAG.FlipMuxSwitches( BrickNum, ModuleNum, GetMuxSwitch(GetMuxPortPathOutputSwitch(pathIndex, swIndex)) );

                        // Set up the input section of the port source path to read from the port input detector
                        power = ReadPortPowerDetector( pathIndex, portDetector[ModuleNum].detEn);

                        // Turn switch back on
                        RFDIAG.FlipMuxSwitches( BrickNum, ModuleNum, GetMuxSwitch(GetMuxPortPathOutputSwitch(pathIndex, swIndex)) );

                        // Datalog
                        charString = GetMuxSwitchLabel(GetMuxPortPathOutputSwitch(pathIndex, swIndex), GetMuxPortPathOutputSwitchPos(pathIndex, swIndex)+1 );
                        IO.Print(commentString, "%s, Switch-Pos %s, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathLabel(pathIndex), charString, generatorID, level1, frequency/(FloatS)1e9, portDetector[ModuleNum].label, GetMuxLabel(ModuleNum ) );
                        GetTaskLimits ("MuxOutputPath_Isolation", expected, loTol, hiTol, expected, loTol, hiTol);
                        loLimit = loTol;
                        hiLimit = expected + hiTol;
                        DcvDlogControl::SetStdfEnable(false);
                        TaskPass &= pDatalogger->DLog( testID++, rfPin, power-detRefPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                        DcvDlogControl::SetStdfEnable(true);
                        TaskPass &= pDatalogger->DLog( testID++, rfPin, power-detRefPower, expected, loLimit, -loLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                    } // for swIndex
                }// skip test for mux input terminal J8

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Mux to Port Path Input DSA Check
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                // check input DSA once only in J5_to_J1_OutputGainPath and J8_to_J1_OutputGainPath
                if( pathIndex == RFD_MUX_PORT_PATH_J51G || pathIndex == RFD_MUX_PORT_PATH_J81G)
                {
                    pDatalogger->DLogTestTitle( "RF32CheckDistributionModule_InputDSA" );

                    testID = 10000*BrickNum + 1000*ModuleNum;

                    // Sets the mux input dsa corresponding to the passed input.
                    DSAvalue = 0.0; // 0.25 dBm per bit
                    RFDIAG.SetMuxInputDSA (BrickNum, ModuleNum, GetMuxPortPathMode(pathIndex), DSAvalue);

                    // Set up the input section of the port source path to read from the port input detector
                    dsa0DetPower = ReadPortPowerDetector( pathIndex, portDetector[ModuleNum].detEn);

                    // Datalog
                    GetTaskLimits ("Mux_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                    IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathInputDSALabel(pathIndex), DSAvalue, generatorID, level1, frequency/(FloatS)1e9, portDetector[ModuleNum].label, GetMuxLabel(ModuleNum ) );
                    expected = DSAvalue;
                    loLimit = expected*0.95 + loTol;
                    hiLimit = expected*1.05 + hiTol;
                    TaskPass &= pDatalogger->DLog( testID++, rfPin, detRefPower-dsa0DetPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                    // Setup to measure from digitizer
                    measBool = Measure( pathIndex, level1, frequency, RFD_RESBW_1K, dsa0DigPower );
                    if( measBool==true )
                    {
                        // Datalog
                        IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathInputDSALabel(pathIndex), DSAvalue, generatorID, level1, frequency/(FloatS)1e9, DigInfoString, GetMuxLabel(ModuleNum ) );
                        TaskPass &= pDatalogger->DLog( testID++, rfPin, digRefPower-dsa0DigPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                    }//if( measBool==true )

                    pointNum = 0;
                    //for(unsigned short bitVal = 1; bitVal < NumBitsDSA; bitVal <<= 1, pointNum++ )
                    for(unsigned short bitVal = 1; bitVal < NumBitsDSA; (EnableAllDSACodes ? bitVal++ : bitVal<<=1), pointNum++ )
                    {
                        // Sets the mux input dsa corresponding to the passed input.
                        DSAvalue = 0.25*bitVal; // 0.25 dBm per bit
                        RFDIAG.SetMuxInputDSA (BrickNum, ModuleNum, GetMuxPortPathMode(pathIndex), DSAvalue);

                        // Set up the input section of the port source path to read from the port input detector
                        power = ReadPortPowerDetector( pathIndex, portDetector[ModuleNum].detEn);

                        // calculate attenuated power
                        attenuatedPower = dsa0DetPower - power;

                        xAxisDataArray[pointNum] = DSAvalue;
                        if(IsTesterSimulated == false)
                            yAxisDataArray[pointNum] = attenuatedPower;
                        else
                            yAxisDataArray[pointNum] = DSAvalue * (1 + 0.05 * (double)MATH.Rnd() );

                        // Datalog
                        GetTaskLimits ("Mux_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                        IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathInputDSALabel(pathIndex), DSAvalue, generatorID, level1, frequency/(FloatS)1e9, portDetector[ModuleNum].label, GetMuxLabel(ModuleNum ) );
                        expected = DSAvalue;
                        loLimit = expected*0.95 + loTol;
                        hiLimit = expected*1.05 + hiTol;
                        TaskPass &= pDatalogger->DLog( testID++, rfPin, attenuatedPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                        // Setup to measure from digitizer
                        measBool = Measure( pathIndex, level1, frequency, RFD_RESBW_1K, power );
                        if( measBool==true )
                        {
                            // calculate attenuated power
                            attenuatedPower = dsa0DigPower - power;

                            if(IsTesterSimulated == false)
                                y2AxisDataArray[pointNum] = attenuatedPower;
                            else
                                y2AxisDataArray[pointNum] = DSAvalue * (1 + 0.05 * (double)MATH.Rnd() );

                            IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathInputDSALabel(pathIndex), DSAvalue, generatorID, level1, frequency/(FloatS)1e9, DigInfoString, GetMuxLabel(ModuleNum ) );
                            // Datalog
                           TaskPass &= pDatalogger->DLog( testID++, rfPin, attenuatedPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                        }//if( measBool==true )

                        // Check each time through the loop to determine if the user has pressed Reset
                        if( HasUserRequestedReset()==true ) break;
                    } // for bitVal

                    if( EnablePlot)
                    {
                    if( ModuleNum < 3 )
                    {
                        if(EnableAllDSACodes)
                        {
                            snprintf( descriptionString, sizeof(descriptionString), "InputDSA, 0.25dB Step, DET vs DIG Measure, Mux%i, %s", (int)ModuleNum, (const char *)GetMuxPortPathLabel(pathIndex) );
                            snprintf( plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_InputDSA_025dB_AttenvsAttenState_DETvsDIG_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)BrickNum, (int)ModuleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString );
                        }
                        else
                        {
                            snprintf( descriptionString, sizeof(descriptionString), "InputDSA, Major Carry Step, DET vs DIG Measure, Mux%i, %s", (int)ModuleNum, (const char *)GetMuxPortPathLabel(pathIndex) );
                            snprintf( plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_InputDSA_MajorCarry_AttenvsAttenState_DETvsDIG_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)BrickNum, (int)ModuleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString );
                        }
                        SetGNUplotGraphLabels( descriptionString, "Attenuation State", "Attenuation dBm", true );
                        GNUplot( xAxisDataArray, yAxisDataArray, y2AxisDataArray, pointNum, plotNameString, plotDsaLinearEnable );
                    }
                    else
                    {
                        if(EnableAllDSACodes)
                        {
                            snprintf( descriptionString, sizeof(descriptionString), "InputDSA, 0.25dB Step, DET Measure, Mux%i, %s", (int)ModuleNum, (const char *)GetMuxPortPathLabel(pathIndex) );
                            snprintf( plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_InputDSA_025dB_AttenvsAttenState_DET_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)BrickNum, (int)ModuleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString );
                        }
                        else
                        {
                            snprintf( descriptionString, sizeof(descriptionString), "InputDSA, Major Carry Step, DET Measure, Mux%i, %s", (int)ModuleNum, (const char *)GetMuxPortPathLabel(pathIndex) );
                            snprintf( plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_InputDSA_MajorCarry_AttenvsAttenState_DET_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)BrickNum, (int)ModuleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString );
                        }
                        SetGNUplotGraphLabels( descriptionString, "Attenuation State", "Attenuation dBm", true );
                        GNUplot( xAxisDataArray, yAxisDataArray, pointNum, plotNameString, plotDsaLinearEnable );
                    }
                    } // if( EnablePlot

                    // Set the mux dsa back to 0.0.
                    RFDIAG.SetMuxInputDSA (BrickNum, ModuleNum, GetMuxPortPathMode(pathIndex), 0.0 );
                } // check input DSA once only

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Mux to Port Path Output DSA Check
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                // skip test for mux input terminal J8 and output gain paths
                if(pathIndex < RFD_MUX_PORT_PATH_J81G && GetMuxPortPathGain(pathIndex) == true)
                {
                    pDatalogger->DLogTestTitle( "RF32CheckDistributionModule_OutputDSA" );

                    testID = 10000*BrickNum + 1000*ModuleNum + 100*pathIndex;

                    // Sets the mux input dsa corresponding to the passed input.
                    DSAvalue = 0.0; // 0.25 dBm per bit
                    RFDIAG.SetMuxOutputDSA( BrickNum, ModuleNum, portModuleIndex, DSAvalue);

                    // Set up the input section of the port source path to read from the port input detector
                    dsa0DetPower = ReadPortPowerDetector( pathIndex, portDetector[ModuleNum].detEn);

                    // Datalog
                    GetTaskLimits ("Mux_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                    IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathOutputDSALabel(pathIndex), DSAvalue, generatorID, level1, frequency/(FloatS)1e9, portDetector[ModuleNum].label, GetMuxLabel(ModuleNum ) );
                    expected = DSAvalue;
                    loLimit = expected*0.95 + loTol;
                    hiLimit = expected*1.05 + hiTol;
                    TaskPass &= pDatalogger->DLog( testID++, rfPin, detRefPower-dsa0DetPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                    // Setup to measure from digitizer
                    measBool = Measure( pathIndex, level1, frequency, RFD_RESBW_1K, dsa0DigPower );
                    if( measBool==true )
                    {
                        // Datalog
                        IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathOutputDSALabel(pathIndex), DSAvalue, generatorID, level1, frequency/(FloatS)1e9, DigInfoString, GetMuxLabel(ModuleNum ) );
                        TaskPass &= pDatalogger->DLog( testID++, rfPin, digRefPower-dsa0DigPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                    }//if( measBool==true )

                    pointNum = 0;
                    //for(unsigned short bitVal = 1; bitVal < NumBitsDSA; bitVal <<= 1, pointNum++ )
                    for(unsigned short bitVal = 1; bitVal < NumBitsDSA; (EnableAllDSACodes ? bitVal++ : bitVal<<=1), pointNum++ )
                    {
                        // Sets the mux input dsa corresponding to the passed input.
                        DSAvalue = 0.25*bitVal; // 0.25 dBm per bit
                        RFDIAG.SetMuxOutputDSA (BrickNum, ModuleNum, portModuleIndex, DSAvalue);

                        // Set up the input section of the port source path to read from the port input detector
                        power = ReadPortPowerDetector( pathIndex, portDetector[ModuleNum].detEn);

                        // calculate attenuated power
                        attenuatedPower = dsa0DetPower - power;

                        xAxisDataArray[pointNum] = DSAvalue;
                        if(IsTesterSimulated == false)
                            yAxisDataArray[pointNum] = attenuatedPower;
                        else
                            yAxisDataArray[pointNum] = DSAvalue * (1 + 0.05 * (double)MATH.Rnd() );


                        // Datalog
                        GetTaskLimits ("Mux_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                        IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathOutputDSALabel(pathIndex), DSAvalue, generatorID, level1, frequency/(FloatS)1e9, portDetector[ModuleNum].label, GetMuxLabel(ModuleNum ) );
                        expected = DSAvalue;
                        loLimit = expected*0.95 + loTol;
                        hiLimit = expected*1.05 + hiTol;
                        TaskPass &= pDatalogger->DLog( testID++, rfPin, attenuatedPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                        // Setup to measure from digitizer
                        measBool = Measure( pathIndex, level1, frequency, RFD_RESBW_1K, power );
                        if( measBool==true )
                        {
                            // calculate attenuated power
                            attenuatedPower = dsa0DigPower - power;

                            if(IsTesterSimulated == false)
                                y2AxisDataArray[pointNum] = attenuatedPower;
                            else
                                y2AxisDataArray[pointNum] = DSAvalue * (1 + 0.05 * (double)MATH.Rnd() );

                            // Datalog
                            IO.Print(commentString, "%s, %.2f dBm, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathOutputDSALabel(pathIndex), DSAvalue, generatorID, level1, frequency/(FloatS)1e9, DigInfoString, GetMuxLabel(ModuleNum ) );
                            TaskPass &= pDatalogger->DLog( testID++, rfPin, attenuatedPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                        }//if( measBool==true )

                        //pointNum++;

                        // Check each time through the loop to determine if the user has pressed Reset
                        if( HasUserRequestedReset()==true ) break;
                    } // for bitVal

                    if( EnablePlot)
                    {
                    if( ModuleNum < 3 )
                    {
                        if(EnableAllDSACodes)
                        {
                            snprintf( descriptionString, sizeof(descriptionString), "OutputDSA, 0.25dB Step, DET vs DIG Measure, Mux%i, %s", (int)ModuleNum, (const char *)GetMuxPortPathLabel(pathIndex) );
                            snprintf( plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_OutputDSA_025dB_AttenvsAttenState_DETvsDIG_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)BrickNum, (int)ModuleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString );
                        }
                        else
                        {
                            snprintf( descriptionString, sizeof(descriptionString), "OutputDSA, Major Carry Step, DET vs DIG Measure, Mux%i, %s", (int)ModuleNum, (const char *)GetMuxPortPathLabel(pathIndex) );
                            snprintf( plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_OutputDSA_MajorCarry_AttenvsAttenState_DETvsDIG_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)BrickNum, (int)ModuleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString );
                        }
                        SetGNUplotGraphLabels( descriptionString, "Attenuation State", "Attenuation dBm", true );
                        GNUplot( xAxisDataArray, yAxisDataArray, y2AxisDataArray, pointNum, plotNameString, plotDsaLinearEnable );
                    }
                    else
                    {
                        if(EnableAllDSACodes)
                        {
                            snprintf( descriptionString, sizeof(descriptionString), "OutputDSA, 0.25dB Step, DET Measure, Mux%i, %s", (int)ModuleNum, (const char *)GetMuxPortPathLabel(pathIndex) );
                            snprintf( plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_OutputDSA_025dB_AttenvsAttenState_DET_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)BrickNum, (int)ModuleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString );
                        }
                        else
                        {
                            snprintf( descriptionString, sizeof(descriptionString), "OutputDSA, Major Carry Step, DET Measure, Mux%i, %s", (int)ModuleNum, (const char *)GetMuxPortPathLabel(pathIndex) );
                            snprintf( plotNameString, sizeof(plotNameString), "/tmp/Mux_%s_OutputDSA_MajorCarry_AttenvsAttenState_DET_B%iM%iPM%i%s_%s.jpg", (const char *)GetMuxPortPathLabel(pathIndex), (int)BrickNum, (int)ModuleNum, (int)portModuleIndex, (const char *)rfPin.GetName(), hostnameString );
                        }
                        SetGNUplotGraphLabels( descriptionString, "Attenuation State", "Attenuation dBm", true );
                        GNUplot( xAxisDataArray, yAxisDataArray, pointNum, plotNameString, plotDsaLinearEnable );
                    }
                    } // if( EnablePlot

                    // Set the mux dsa back to 0.0.
                    RFDIAG.SetMuxOutputDSA (BrickNum, ModuleNum, portModuleIndex, 0.0 );
                }// skip test for mux input terminal J8 and output gain paths

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Mux to Port Path Output Isolation Path Check
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                // skip test for mux input terminal J8 and output gain paths
                if(pathIndex < RFD_MUX_PORT_PATH_J81G && GetMuxPortPathGain(pathIndex) == true)
                {
                    pDatalogger->DLogTestTitle( "RF32CheckDistributionModule_OutputGainPath_OutputSwitchTerminated" );

                    testID = 10000*BrickNum + 1000*ModuleNum;

                    // Terminates port. Output dsa will be set to 31.75dBm.
                    RFDIAG.SetMuxOutputTerminated( BrickNum, ModuleNum, portModuleIndex );
                    TIME.Wait(SourceDelay);

                    // Set up the input section of the port source path to read from the port input detector
                    power = ReadPortPowerDetector( pathIndex, portDetector[ModuleNum].detEn);

                    //cout << "power = " << power << "\tdetRefPower = " << detRefPower << endl;

                    // calculate attenuated power
                    relativePower = power - detRefPower;

                    // Datalog
                    IO.Print(commentString, "%s, OutputTerminated, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathLabel(pathIndex), generatorID, level1, frequency/(FloatS)1e9, portDetector[ModuleNum].label, GetMuxLabel(ModuleNum ) );
                    GetTaskLimits ("MuxOutputPath_Isolation", expected, loTol, hiTol, expected, loTol, hiTol);
                    loLimit = loTol;
                    hiLimit = expected + hiTol;
                    DcvDlogControl::SetStdfEnable(false);
                    TaskPass &= pDatalogger->DLog( testID++, rfPin, relativePower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                    DcvDlogControl::SetStdfEnable(true);
                    TaskPass &= pDatalogger->DLog( testID++, rfPin, relativePower, expected, loLimit, -loLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                    // Setup to measure from digitizer
                    measBool = Measure( pathIndex, level1, frequency, RFD_RESBW_1K, power );
                    if( measBool==true )
                    {
                        // calculate attenuated power
                        relativePower = power - digRefPower;
                        // Datalog
                        IO.Print(commentString, "%s, OutputTerminated, Gen%i, %.2f dBm, %.1f GHz, %s, %s", GetMuxPortPathLabel(pathIndex), generatorID, level1, frequency/(FloatS)1e9, DigInfoString, GetMuxLabel(ModuleNum ) );
                        DcvDlogControl::SetStdfEnable(false);
                        TaskPass &= pDatalogger->DLog( testID++, rfPin, relativePower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                        DcvDlogControl::SetStdfEnable(true);
                        TaskPass &= pDatalogger->DLog( testID++, rfPin, relativePower, expected, loLimit, -loLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                        // Plot time and logdbm captures on Mux modules 1 & 2 only
                        snprintf( plotNameString, sizeof(plotNameString), "%s", (const char *)((GetMuxPortPathGain(pathIndex) ? "OutputGainPath_OutputTerminated_":"OutputBypassPath_OutputTerminated_")+GetMuxPortPathLabel(pathIndex)+(ModuleNum==1?"_MuxA_":"_MuxB_")+rfPin.GetName() ) );
                        PlotTimeFreqData( plotTimeEnable, plotLogdbmEnable, plotViewEnable, plotNameString);
                    }//if( measBool==true )
                }// skip test for mux input terminal J8 and output gain paths

                // set source to low level
                RFDIAG.SetSourceMux( BrickNum, ModuleNum, frequency, (ModuleNum<3 ? -100.0 : -20), GetMuxPortPathMode(pathIndex));
                TIME.Wait(SourceDelay);

                // ResetMux - Resets the entire mux. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
                RFDIAG.ResetMux (BrickNum, ModuleNum);

                // Check each time through the loop to determine if the user has pressed Reset
                if( HasUserRequestedReset()==true ) break;
            } // end for pathIndex

            // Check each time through the loop to determine if the user has pressed Reset
            if( HasUserRequestedReset()==true ) break;
        } // for mux

        // Check each time through the loop to determine if the user has pressed Reset
        if( HasUserRequestedReset()==true ) break;
    } // for brick
}

void RF32CheckDistributionModule::CheckMuxToMuxPaths()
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

    FloatS          frequency = 1e9;    // source frequency
    FloatS          level1 = -10.0;     // source level1 in dBm at mux input
    FloatS          level2 = -30.0;     // source level2 in dBm at mux input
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
    int numBricks = RFDIAG.GetNumBricks();

    StringS rfTestTitleStringArray[RFD_MUX_PATH_NUM] = {
        "RF32CheckDistributionModule_J5toDetector1",
        "RF32CheckDistributionModule_J5toJ6",
        "RF32CheckDistributionModule_J5toJ7",
        "RF32CheckDistributionModule_J5toJ8",
        "RF32CheckDistributionModule_J8toDetector2"
    };


    for( BrickNum = 1; BrickNum <= numBricks; BrickNum++ )
    {
      IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)BrickNum );

      BrickNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);

        for( ModuleNum = 1; ModuleNum <= 3 ;ModuleNum++ )
        {
            // allow for skipping non-selected modules
            if( SelectedModule!=0 && SelectedModule!=IntS((int)ModuleNum)) continue;

            for( RFD_MUX_PATH pathIndex = RFD_MUX_PATH_J5DET; pathIndex < RFD_MUX_PATH_NUM; pathIndex = RFD_MUX_PATH(pathIndex + 1) )
            {
                // source power levels to program in dBm that are used to calibrate transfer function of the AD8318 power detectors
                level1 = 0.0;
                level2 = -20.0; //(ModuleNum < 3 ? -30.0 : -20.0);

                pDatalogger->DLogTestTitle( rfTestTitleStringArray[pathIndex] );

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Calibrate transfer function of the AD8318 power detectors
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Sets up the mux input section based on the pathIndex
                // Then calibrates the detector using the 2 levels. Leaves path set and souce set to level1.
                // Returns true if source is present
                if( CalibrateAndCheckRangeMuxPowerDetector(pathIndex, level1, level2, frequency) == false )
                {
                  pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
                  continue;
                }
                //TIME.Wait(0.01);

                testID = 10000*BrickNum + 1000*ModuleNum;

                // returns the generator IDs for the given brick # (1-2), mux # (1-3) and mux input
                generatorID = RFDIAG.GetGeneratorID( BrickNum, ModuleNum, GetMuxPathMode(pathIndex) );

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Mux to Mux Path Input Switch Continuity Checks
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                // measure mux detector
                refPower = ReadMuxPowerDetector(pathIndex);

                // Datalog
                charString = "";
                for( int swIndex = 0; swIndex < 4; swIndex++ )
                {
                    if( GetMuxPathInputSwitch(pathIndex, swIndex)==RFD_MUX_SW_NONE )
                    {
                        continue;
                    }
                    charString += " "+GetMuxSwitchLabel(GetMuxPathInputSwitch(pathIndex, swIndex), GetMuxPathInputSwitchPos(pathIndex, swIndex) );
                }
                //cout << "Name : "<< commentString <<"\t\tBrick: "   << BrickNum << "\t Mux Module: " << ModuleNum <<  "\t\tValue: " << v1 << " Volts" << "\tPower: " << power << " dBm" << endl;
                GetTaskLimits ("MuxInputSwitch_Continuity", expected, loTol, hiTol, expected, loTol, hiTol);
                loLimit = expected + loTol;
                hiLimit = expected + hiTol;
                IO.Print(commentString, "\t%s, Continuity, Switch-Pos%s, Gen%i, %.2f dBm, %.1f GHz, %s", GetMuxPathLabel(pathIndex), charString, generatorID, level1, frequency/(FloatS)1e9, GetMuxLabel(ModuleNum ) );
                TaskPass &= pDatalogger->DLog( testID++, rfPin, refPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DBM, commentString, numDigits );

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Mux to Mux Path Input Switch Isolation Checks
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                for( int swIndex = 0; swIndex < 4; swIndex++ )
                {
                    if( GetMuxPathInputSwitch(pathIndex, swIndex)==RFD_MUX_SW_NONE )
                    {
                        continue;
                    }

                    // Turn off switch under test
                    RFDIAG.FlipMuxSwitches( BrickNum, ModuleNum, GetMuxSwitch(GetMuxPathInputSwitch(pathIndex, swIndex)) );
                    // measure mux detector
                    power = ReadMuxPowerDetector(pathIndex);
                    // Turn switch back on
                    RFDIAG.FlipMuxSwitches( BrickNum, ModuleNum, GetMuxSwitch(GetMuxPathInputSwitch(pathIndex, swIndex)) );

                    // Datalog
                    charString = GetMuxSwitchLabel(GetMuxPathInputSwitch(pathIndex, swIndex), GetMuxPathInputSwitchPos(pathIndex, swIndex)+1 );
                    //cout << "Name : "<< commentString <<"\t\tBrick: "   << BrickNum << "\t Mux Module: " << ModuleNum <<  "\t\tValue: " << v1 << " Volts" << "\tPower: " << power << " dBm" << endl;
                    GetTaskLimits ("MuxInputSwitch_Isolation", expected, loTol, hiTol, expected, loTol, hiTol);
                    loLimit = loTol;
                    hiLimit = expected + hiTol;
                    IO.Print(commentString, "\t%s, Isolation, Switch-Pos %s, Gen%i, %.2f dBm, %.1f GHz, %s", GetMuxPathLabel(pathIndex), charString, generatorID, level1, frequency/(FloatS)1e9, GetMuxLabel(ModuleNum ) );
                    TaskPass &= pDatalogger->DLog( testID++, rfPin, power-refPower, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                }

                // set source to a very low power level
                RFDIAG.SetSourceMux( BrickNum, ModuleNum, frequency, (ModuleNum<3 ? -100.0 : -20), GetMuxPathMode(pathIndex));
                TIME.Wait(SourceDelay);

                // Check each time through the loop to determine if the user has pressed Reset
                if( HasUserRequestedReset()==true ) break;
            } // end for pathIndex
            // ResetMux - Resets the entire mux. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
            RFDIAG.ResetMux (BrickNum, ModuleNum);

            // Check each time through the loop to determine if the user has pressed Reset
            if( HasUserRequestedReset()==true ) break;
        } // for mux
        // Check each time through the loop to determine if the user has pressed Reset
        if( HasUserRequestedReset()==true ) break;
    } // for brick
}

bool RF32CheckDistributionModule::Measure(RFD_MUX_PORT_PATH pathIndex, FloatS level, FloatS frequency, RFD_RESBW resbw, double &power )
{
    //printf("Measure(pathIndex=%i, level=%f, frequency=%f)\n", (int)pathIndex, (double)level, (double)frequency);

    if(ModuleNum>2)
        return ( false);

    FloatM1D    logdbm;

    PinM        pin = GetGabPin( GetMuxPortPathPortNum( pathIndex, BrickNum ));
    UnsignedS   portModuleIndex = GetMuxPortPathPort(pathIndex);
    BoolS       gainBool = !GetMuxPortPathGain(pathIndex);

    UnsignedS   numSamples = GetResBwSamples(resbw);
    UnsignedS   bin = GetResBwBin(resbw);
    FloatS      offset = GetResBwOffset(resbw);

    SampleRate = GetResBwSampleRate(resbw);

    if(IsTesterSimulated == false)
    {
        bool LOLowFreqBool = true;
        if( frequency+offset > 4e9 )
            LOLowFreqBool = false;

        RF.DefineSetup("MySetup", pin, RF_MEASURE);
        RF.ResolveSetup("MySetup");
        if(!GetDigitizerInfoString(pin, DigInfoString) )
            return ( false);

        //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
        RF.SetMeasureUser(pin, RF_INCIDENT, level, frequency, offset, RF_FILTER_BAND_PASS, 1.0e6, 200.0e6);
        //RFDIAG.SetDebug(RF_DEBUG_OFF);
        RFDIAG.SetPortSrcInput( BrickNum, portModuleIndex, (ModuleNum==2 ? RF_PORT_SRC_MODE_B : RF_PORT_SRC_MODE_A), 0.0,  false);
        // sets up the output section of the source path to port 1
        RFDIAG.SetPortSrcOutput( BrickNum, portModuleIndex, 1, 19.0);
        RFDIAG.SetPortRcv( BrickNum, portModuleIndex, 1, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, false, RF_PORT_DISCRIMINATOR_BYPASS, false, false, LOLowFreqBool, RF_PORT_DIPLEXER_200MHZ, 0.0, RF_PORT_FILTER_BP_1MHZ);
        TIME.Wait(SourceDelay);

        RF.SetDigitizer(pin, SampleRate, numSamples, 50e6, RF_HIGH_PRECISION, 100, RF_AVERAGE_UTP, 1, false);
        RF.Prepare();
        if(IsDigitizerSettled==false)
        {
             TIME.Wait(DigitizerDelay);
             IsDigitizerSettled = true;
        }
        else
            TIME.Wait(10e-3);
        RF.StartMeasure(pin);
        TIME.Wait(SourceDelay);
        RF.ReadTimeDomain(pin, RF_DATA_RAW, TimeDataM1D, UTL_VOID);
        RF.ReadFrequencyDomain(pin, RF_LOG_DBM, RF_DATA_RAW, logdbm, UTL_VOID); // RF.ReadFrequencyDomain has the added offset (10log(1e-21)) to prevent a log answer to go lower than -210dBm
        FreqDataM1D = logdbm;
        power = (double)logdbm[SITE_1][(int)bin];
    } // if(IsTesterSimulated == false)
    else // Tester is simulated
    {
        //TimeDataM1D = MATH.SineFrequency(SampleRate, numSamples, PosFullScale, Frequency, Phase, DoSinx);
        TimeDataM1D = MATH.SineFrequency(SampleRate, numSamples, 0.5, offset, 0.0, false);

        FreqDataM1D = MATH.PowerFFT(TimeDataM1D);
        logdbm = FreqDataM1D;

        for (unsigned int n = 0 ; n < FreqDataM1D.GetSize() ; n++)
          logdbm.SetValue(n, 10.0 * ( MATH.Log(10.0 * FreqDataM1D[n] + 1e-21)) ); // wattsPerMilliwattScale = 1000.0/(impedance*2.0) = (Vrms^2/impedance)/1mW = 10.0 for impedance = 50 Ohms
        FreqDataM1D = logdbm;
        power = (double)level;
    }

    return ( true );
}// RF32CheckDistributionModule::Measure()


void RF32CheckDistributionModule::PlotTimeFreqData( bool plotTimeEnable, bool plotLogdbmEnable, bool bview, const char *plotNameString )
{
    double  timeDataArray[100000]; // largest number of samples will be 32769 for 100Hz resband
    char    fileNameString[256];


    if( TimeDataM1D.GetSize()==0 || TimeDataM1D.GetSize()>100000)
        return;

    StringS     SeriesName = plotNameString;
    FloatS1D    TimeDataS1D = TimeDataM1D[SITE_1];
    FloatS1D    FreqDataS1D = FreqDataM1D[SITE_1];

    // Plot time and logdbm captures on Mux modules 1 & 2 only
    if( ModuleNum<3)
    {
        if( EnablePlot)
        {

            BoolS Persist_Mode = true;


            GNUPlotSV  my1stPlot("timeDomaindata", SeriesName + " Time Domain");
            my1stPlot.SetPersist(Persist_Mode);
            IntS mySeries = 0;
            my1stPlot.PlotTimeDomain(mySeries, TimeDataS1D, SampleRate, SeriesName);
            my1stPlot.Close();

            GNUPlotSV  my2ndPlot("logdBmdata", SeriesName + " Freq Domain");
            my2ndPlot.SetPersist(Persist_Mode);
            my2ndPlot.PlotdBm(mySeries, TimeDataS1D, SampleRate, SeriesName);
            //my2ndPlot.DoPlot("/tmp/AWGToGen_"+SeriesName+".png");
            my2ndPlot.Close();
        }
/* TODO use GNUPlotSV
        // plot time
        for (int n = 0; n < TimeDataM1D.GetSize(); n++)
            timeDataArray[n] = TimeDataM1D[SITE_1][n];

        // plot time
        if(plotTimeEnable==true)
        {
            snprintf( fileNameString, sizeof(fileNameString), "/tmp/%s_time.jpg", plotNameString ); //, int(frequency/FloatS(1e9)) );
            GNUplot_time( timeDataArray, TimeDataM1D.GetSize(), SampleRate, fileNameString, bview );
        }
        //TIME.Wait(0.01); // allow GNUplot to save and plot data

        // plot Log dBm
        if(plotLogdbmEnable==true)
        {
            snprintf( fileNameString, sizeof(fileNameString), "/tmp/%s_logdbm.jpg", plotNameString ); //, int(frequency/FloatS(1e9)) );
            GNUplot_dBm( timeDataArray, TimeDataM1D.GetSize(), SampleRate, fileNameString, bview );
        }
        //TIME.Wait(0.01); // allow GNUplot to save and plot data
*/
    }//if ModuleNum<3

}// RF32CheckDistributionModule::PlotTimeFreqData()

//------------------------------------------------------------------------------
// Method: 			HasUserRequestedReset
// Description:		Determines if the user has pressed reset button
// Preconditions:
// Inputs:
// Return:			true= reset has been pressed
// 					false= reset has not been pressed
// Notes:
//------------------------------------------------------------------------------
bool RF32CheckDistributionModule::HasUserRequestedReset()
{
    bool rtnBool = false;
    if( tr_sp->reset_flag != EVs_RUN_MODE )
    {
        rtnBool=true;
    }
    else
    {
        rtnBool=false;
    }

    return( rtnBool);
}// RF32CheckDistributionModule::HasUserRequestedReset()
bool RF32CheckDistributionModule::CalibratePortPowerDetector(RFD_MUX_PORT_PATH pathIndex, RFPortMonitorS detector, FloatS level1, FloatS level2, FloatS frequency)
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
    if( RFDIAG.SetSourceMux( BrickNum, ModuleNum, frequency, level2, GetMuxPortPathMode(pathIndex)) )
    {
        if( ExpandedDatalog )  cout << "\n----------------------Calibrate transfer function of the AD8318 Port Power Detectors----------- " << endl;

        TIME.Wait(SourceDelay);

        // returns the generator IDs for the given brick # (1-2), mux # (1-3) and mux input
        generatorID = RFDIAG.GetGeneratorID( BrickNum, ModuleNum, GetMuxPortPathMode(pathIndex) );

        // Set up the mux input DSA and one mux output section based on the port # (1-4). DSA values of 0.0dBm and gain mode (true or false) will be used.
        RFDIAG.SetMuxInputDSA( BrickNum, ModuleNum, GetMuxPortPathMode(pathIndex), 0.0 );
        RFDIAG.SetMuxOutput( BrickNum, ModuleNum, GetMuxPortPathPort(pathIndex), 0.0, GetMuxPortPathGain(pathIndex));

        // Terminate the input section of the port and take level2 reading from the port input detector
        RFDIAG.SetPortRcvRF( BrickNum, GetMuxPortPathPort(pathIndex), false, RF_PORT_DISCRIMINATOR_BYPASS, false, true, true);
        RFDIAG.SetPortSrcInput( BrickNum, GetMuxPortPathPort(pathIndex), RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
        TIME.Wait(SourceDelay);
        v2 = RFDIAG.ReadPortMonitor( BrickNum, GetMuxPortPathPort(pathIndex), detector);

        // Setup to measure from digitizer
        measBool = Measure( pathIndex, level2, frequency, RFD_RESBW_1K, power );
        if( measBool==true && ExpandedDatalog )
        {
            IO.Print(commentString, "\tDigitizer Measure level2 power = %.2f dBm, %s, Generator%i, level2 %.2f dBm, freq %.1f GHz, Brick%i, %s", (FloatS)power, GetMuxPortPathLabel(pathIndex), generatorID, level2, frequency/(FloatS)1e9, (UnsignedS)BrickNum, GetMuxLabel(ModuleNum ) );
            cout << commentString << endl;
        }

        // set source to second known power level
        RFDIAG.SetSourceMux( BrickNum, ModuleNum, frequency, level1, GetMuxPortPathMode(pathIndex));
        TIME.Wait(SourceDelay);

        // Set up the mux input DSA and one mux output section based on the port # (1-4). DSA values of 0.0dBm and gain mode (true or false) will be used.
        RFDIAG.SetMuxInputDSA( BrickNum, ModuleNum, GetMuxPortPathMode(pathIndex), 0.0 );
        RFDIAG.SetMuxOutput( BrickNum, ModuleNum, GetMuxPortPathPort(pathIndex), 0.0, GetMuxPortPathGain(pathIndex));

        // Set up the input section of the port source path and read from the port input detector
        RFDIAG.SetPortRcvRF( BrickNum, GetMuxPortPathPort(pathIndex), false, RF_PORT_DISCRIMINATOR_BYPASS, false, true, true);
        RFDIAG.SetPortSrcInput( BrickNum, GetMuxPortPathPort(pathIndex), RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
        TIME.Wait(SourceDelay);
        v1 = RFDIAG.ReadPortMonitor( BrickNum, GetMuxPortPathPort(pathIndex), detector);

        // Setup to measure from digitizer
        measBool = Measure( pathIndex, level1, frequency, RFD_RESBW_1K, power );
        if( measBool==true && ExpandedDatalog )
        {
            IO.Print(commentString, "\tDigitizer Measure level1 power = %.2f dBm, %s, Generator%i, level1 %.2f dBm, freq %.1f GHz, Brick%i, %s", (FloatS)power, GetMuxPortPathLabel(pathIndex), generatorID, level1, frequency/(FloatS)1e9, (UnsignedS)BrickNum, GetMuxLabel(ModuleNum ) );
            cout << commentString << endl;
        }

        // calculate transfer function of the AD8318 for the port detectors - including path loss that detector sees
        p1 = level1 - GetMuxPortPathLoss(pathIndex);
        p2 = level2 - GetMuxPortPathLoss(pathIndex);
        PortDetectorSlope = (v1-v2)/(p1-p2) + 1e-21;    // V/dBm - added offset (1e-21) to prevent divide by zero
        PortDetectorIntercept = p1 - v1/PortDetectorSlope;  // dBm

        if( RFDumpTrace )
        {
            RFDIAG.Dump( 1);
            if( RFDIAG.GetNumBricks() == 2) RFDIAG.Dump( 2);
        }

        if( ExpandedDatalog )
        {
            // port power detector debug prints
            cout << "\tCalculate transfer function of the AD8318 for the port detector" << endl;
            cout << "\tPortDetectorSlope = (v1-v2)/(p1-p2)" << endl;
            cout << "\tPortDetectorIntercept = p1 - v1/PortDetectorSlope" << endl;
            cout << "\tPower Levels at Detector     p1 : "<< p1 <<" dBm" << "\tp2: " << p2 << " dBm" << endl;
            cout << "\tVoltage Measured by Detector v1 : "<< v1 <<" V" << "\tv2: " << v2 << " V" << endl;
            cout << "\tPortDetectorSlope: "<< PortDetectorSlope <<" V/dBm" << "\tPortDetectorIntercept: " << PortDetectorIntercept << " dBm" << endl;
        }
        rtnBool = true;
    }
    else
    {
        rtnBool = false;
    }
    return ( rtnBool);

}// RF32CheckDistributionModule::CalibratePortPowerDetector()


double RF32CheckDistributionModule::ReadPortPowerDetector(RFD_MUX_PORT_PATH pathIndex, RFPortMonitorS detector)
{
    //UTL_RFDIAG      RFDIAG;
    double          v1;
    double          power;

    if( TaskTrace )  cout << "----------------------ReadPortPowerDetector "<< detector <<" ----------- " << endl;

    // Set up the input section of the port source path and read from the port input detector
    RFDIAG.SetPortRcvRF( BrickNum, GetMuxPortPathPort(pathIndex), false, RF_PORT_DISCRIMINATOR_BYPASS, false, true, true);
    RFDIAG.SetPortSrcInput( BrickNum, GetMuxPortPathPort(pathIndex), RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
    TIME.Wait(SourceDelay);
    v1 = RFDIAG.ReadPortMonitor( BrickNum, GetMuxPortPathPort(pathIndex), detector);

    // calculate power
    power = v1/PortDetectorSlope + PortDetectorIntercept;
    //power = MATH.Log(MATH.Pow(10.0,v1/PortDetectorSlope/10.0)+MATH.Pow(10.0,PortDetectorIntercept/10.0)+1e-21) * 10.0;  // added offset (10log(1e-21)) to prevent a log answer to go lower than -210dBm

    return( power);
}


bool RF32CheckDistributionModule::CalibrateAndCheckRangeMuxPowerDetector(RFD_MUX_PATH pathIndex, FloatS level1, FloatS level2, FloatS frequency)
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
    if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
    if( RFDIAG.SetSourceMux( BrickNum, ModuleNum, frequency, level2, GetMuxPathMode(pathIndex)) )
    {
        if( ExpandedDatalog )  cout << "\n----------------------Calibrate transfer function of the AD8318 Mux Power Detectors----------- " << endl;

        TIME.Wait(SourceDelay);

        // measure mux detector
        //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
        v2 = RFDIAG.ReadMuxDetector( BrickNum, ModuleNum, GetMuxPathMode(pathIndex) );
        if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);

        // set source to second known power level
        RFDIAG.SetSourceMux( BrickNum, ModuleNum, frequency, level1, GetMuxPathMode(pathIndex));
        TIME.Wait(SourceDelay);

        // measure mux detector
        //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
        v1 = RFDIAG.ReadMuxDetector( BrickNum, ModuleNum, GetMuxPathMode(pathIndex) );
        //RFDIAG.SetDebug(RF_DEBUG_OFF);

        // calculate transfer function of the AD8318 for the port detectors - including path loss that detector sees
        p1 = level1; // - GetMuxPathLoss(pathIndex);
        p2 = level2; // - GetMuxPathLoss(pathIndex);
        MuxDetectorSlope = (v1-v2)/(p1-p2) + 1e-21;    // V/dBm - added offset (1e-21) to prevent divide by zero
        MuxDetectorIntercept = p1 - v1/MuxDetectorSlope;  // dBm

        if( RFDumpTrace )
        {
            RFDIAG.Dump( 1);
            if( RFDIAG.GetNumBricks() == 2) RFDIAG.Dump( 2);
        }

        if( ExpandedDatalog )
        {
            // mux power detector debug prints
            cout << "\tCalculate transfer function of the AD8318 for the mux detector" << endl;
            cout << "\tMuxDetectorSlope = (v1-v2)/(p1-p2)" << endl;
            cout << "\tMuxDetectorIntercept = p1 - v1/MuxDetectorSlope" << endl;
            cout << "\tPower Levels at Detector     p1 : "<< p1 <<" dBm" << "\tp2: " << p2 << " dBm" << endl;
            cout << "\tVoltage Measured by Detector v1 : "<< v1 <<" V" << "\tv2: " << v2 << " V" << endl;
            cout << "\tMuxDetectorSlope: "<< MuxDetectorSlope <<" V/dBm" << "\tMuxDetectorIntercept: " << MuxDetectorIntercept << " dBm" << endl;
        }
        rtnBool = true;
    }
    else
    {
        rtnBool = false;
    }
    if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);
    return ( rtnBool);

}// RF32CheckDistributionModule::CalibrateAndCheckRangeMuxPowerDetector()


double RF32CheckDistributionModule::ReadMuxPowerDetector(RFD_MUX_PATH pathIndex)
{
    FloatS          v1;
    double          power;

    if( TaskTrace )  cout << "----------------------ReadMuxPowerDetector "<< GetMuxPathMode(pathIndex) <<" ----------- " << endl;

    // ReadMuxDetector _ Reads back the voltage from the detector based on the mode.
    v1 = RFDIAG.ReadMuxDetector( BrickNum, ModuleNum, GetMuxPathMode(pathIndex) );

    // calculate power
    power = v1/MuxDetectorSlope + MuxDetectorIntercept;

    return( power);
}

void RF32CheckDistributionModule::GetCharParameters()
{
    // SelectedModule
    SelectedModule = 0;
    if( !GetCharParameter ("SelectedModule", SelectedModule))
        cout<<"Internal Error: Characaterization Parameter SelectedModule not found" << endl;
    if( UseOpToolOpVars ) {OpVarName = "DISTRIBUTION_MODULE_RF_SELECTED_MODULE"; SelectedModule = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedModule<0 || SelectedModule>3 ) SelectedModule = 0;
    if( TaskTrace )	cout << "SelectedModule = " << SelectedModule <<  endl;

    // EnablePlot
    EnablePlot = false;
    if( !GetCharParameter ("EnablePlot", EnablePlot))
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlot not found" << endl;
    }
    if( UseOpToolOpVars ) {OpVarName = "DISTRIBUTION_MODULE_RF_ENABLE_PLOT"; EnablePlot = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.

    if( TaskTrace ) cout << "EnablePlot = " << EnablePlot <<  endl;

    // EnablePlot
    EnablePlotSave = false;
    if( !GetCharParameter ("EnablePlotSave", EnablePlotSave))
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlotSave not found" << endl;
    }
    if( UseOpToolOpVars ) {OpVarName = "DISTRIBUTION_MODULE_RF_ENABLE_PLOT_SAVE"; EnablePlotSave = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.

    if( TaskTrace ) cout << "EnablePlotSave = " << EnablePlotSave <<  endl;

    // EnableAllDSACodes
    EnableAllDSACodes = false;
    if( !GetCharParameter ("EnableAllDSACodes", EnableAllDSACodes))
    {
        cout<<"Internal Error: Characaterization Parameter EnableAllDSACodes not found" << endl;
    }
    if( UseOpToolOpVars ) {OpVarName = "DISTRIBUTION_MODULE_RF_ENABLE_ALL_DSA_CODES"; EnableAllDSACodes = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.

    if( TaskTrace ) cout << "EnableAllDSACodes = " << EnableAllDSACodes <<  endl;

} // GetCharParameters()

bool RF32CheckDistributionModule::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{
    bool rtnBool = true;

    if( RFDIAG.GetSetupResolved() )
    {
        PinML digPin = RFDIAG.GetDIGPins(rfPin);
        utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
        utl_IPinMLIter ipinsIter = internal_pin.Begin();
        if( !ipinsIter.End() )
        {
            UnsignedS slot = (*ipinsIter).GetBoardSlot();
            UnsignedS channel = (*ipinsIter).GetBoardChannel();
			BoolS IsSysCoax = RFDIAG.GetDIGSystemCoax(rfPin)[SITE_1][0];
			StringS coaxS;
			if( RFDIAG.IsHummingbird() )
			{
				coaxS = IsSysCoax ? "A" : "B";
			}
			else
			{
				coaxS = IsSysCoax ? "Sys" : "Usr";
			}
            IO.Print(digInfoString, "DigSlot%iCh%i%s", slot, channel, coaxS );
            rtnBool = true;
        }
        else
        {
            rtnBool = false;
        } //if( !ipinsIter.End())
    }
    else
    {
        rtnBool = false;
    } // if( RFDIAG.GetSetupResolved())

    return( rtnBool);
}

UDSTASK_CLASS(RF32CheckDistributionModule)


