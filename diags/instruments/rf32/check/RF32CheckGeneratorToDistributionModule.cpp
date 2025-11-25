// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CheckGeneratorToDistributionModule.cpp
// Description: RF32 DCV source file
// 

#include "RF32CheckGeneratorToDistributionModule.h"
#include "RF32CheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;



void RF32CheckGeneratorToDistributionModule::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void RF32CheckGeneratorToDistributionModule::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32CheckGeneratorToDistributionModule::DCVTaskExecute() // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( !(TaskSetupPassed==true || ContinueOnCheckSetupFail==true) ) return;

    // Basic task attributes
    if( DCVTrace )
    {
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    FloatS          v1;          
    FloatS          expected;        
    FloatS          loLimit;         
    FloatS          hiLimit;         
    FloatS          loTol;         
    FloatS          hiTol;         
    int             testID;
    UnsignedS       generatorID;

    FloatS          frequency = 1e9;    // source frequency
    FloatS          level1 = -10.0;     // source level1 in dBm at mux input
    PinM            rfPin;

    StringS         commentString = "DLOGCOMMENT";           
    StringS         charString = "";           
    int             numDigits = 3;

    int numBricks = RFDIAG.GetNumBricks();

    StringS rfTestTitleStringArray[] = {
        "RF32CheckGeneratorToDistributionModule_J5", 
        "RF32CheckGeneratorToDistributionModule_J8"
    };

    // Mux Info
    StringS     MuxLabel[3] = { "Mux A", "Mux B", "LO Mux"};

    struct pathInfo
    {
        StringS       label;      // name
        RFMuxModeS    mode;       // mux input A/B
        RFMuxMonitorS monitor;    // Detector 1 0r 2
    } 
    pathInfo[] =
    {
        // label,           mode,        
        { "J5 input",     RF_MUX_INPUT_A,     RF_MUX_DETECTOR_1},
        { "J8 input",     RF_MUX_INPUT_B,     RF_MUX_DETECTOR_2},
    };


    // set LO to a very low power level and check to see if source is present
    BoolS1D   srcIsPresentAtLOInput(2, false);
    srcIsPresentAtLOInput[0] = RFDIAG.SetSourceMux( 1, 3, frequency, -20, RF_MUX_INPUT_A);
    srcIsPresentAtLOInput[1] = RFDIAG.SetSourceMux( 1, 3, frequency, -20, RF_MUX_INPUT_B);

    for( int brickSrcNum = 1; brickSrcNum <= numBricks; brickSrcNum++ )
    {
        IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)brickSrcNum );

        brickSrcNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);

        for( int moduleSrcNum = 1; moduleSrcNum <= 3 ;moduleSrcNum++ )
        {
            for( int pathSrcNum = 0; pathSrcNum < sizeof(pathInfo)/sizeof(pathInfo[0]); ++pathSrcNum )
            {
                pDatalogger->DLogTestTitle( rfTestTitleStringArray[pathSrcNum] );

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Set the source mux input section based on the chosen mux input (pathSrcNum)
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // source power levels to program in dBm that are used to calibrate transfer function of the AD8318 power detectors
                level1 = 6.0;

                // Returns true if source is present
                if( RFDIAG.SetSourceMux( brickSrcNum, moduleSrcNum, frequency, level1, pathInfo[pathSrcNum].mode) == true )
                {
                    TIME.Wait(SourceDelay);

                    testID = 10000*brickSrcNum + 1000*moduleSrcNum;

                    // returns the generator IDs for the given brick # (1-2), mux # (1-3) and mux input
                    generatorID = RFDIAG.GetGeneratorID( brickSrcNum, moduleSrcNum, pathInfo[pathSrcNum].mode );

                    // measure all mux detectors
                    for( int brickMsrNum = 1; brickMsrNum <= numBricks; brickMsrNum++ )
                    {
                        for( int moduleMsrNum = 1; moduleMsrNum <= 3 ; moduleMsrNum++ )
                        {
                            for( int pathMsrNum = 0; pathMsrNum < sizeof(pathInfo)/sizeof(pathInfo[0]); ++pathMsrNum )
                            {
                                if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
                                v1 = RFDIAG.ReadMuxMonitor( brickMsrNum, moduleMsrNum, pathInfo[pathMsrNum].monitor );
                                if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);

                                if( RFDumpTrace )
                                {
                                    RFDIAG.Dump( 1);
                                    if( RFDIAG.GetNumBricks() == 2 ) RFDIAG.Dump( 2);
                                }

                                // Datalog
                                if( (brickMsrNum==brickSrcNum || moduleSrcNum==3) && moduleMsrNum==moduleSrcNum && pathMsrNum==pathSrcNum )
                                {
                                    if( moduleMsrNum==3 )
                                        GetTaskLimits ("GenToLOMuxConnection", expected, loTol, hiTol, expected, loTol, hiTol);
                                    else
                                        GetTaskLimits ("GenToMuxConnection", expected, loTol, hiTol, expected, loTol, hiTol);
                                }
                                else
                                {
                                    if( moduleMsrNum==3 && srcIsPresentAtLOInput[pathMsrNum] )
                                        GetTaskLimits ("GenToLOMuxNoConnection", expected, loTol, hiTol, expected, loTol, hiTol);
                                    else
                                        GetTaskLimits ("GenToMuxNoConnection", expected, loTol, hiTol, expected, loTol, hiTol);
                                }
                                loLimit = expected + loTol;         
                                hiLimit = expected + hiTol;         
                                IO.Print(commentString, "\tGen%i, %s, %s, %.2f dBm, %.1f GHz, Brick%i", generatorID, MuxLabel[moduleMsrNum-1], pathInfo[pathMsrNum].label, level1, frequency/(FloatS)1e9, (UnsignedS)brickMsrNum );
                                TaskPass &= pDatalogger->DLog( testID++, rfPin, v1, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits );

                                // Check each time through the loop to determine if the user has pressed Reset
                                if( tr_sp->reset_flag != EVs_RUN_MODE )   throw std::exception();

                            } // for( int pathMsrNum
                        } // for( int moduleMsrNum
                    } // for( int brickMsrNum

                    // set source to a very low power level
                    RFDIAG.SetSourceMux( brickSrcNum, moduleSrcNum, offGeneratorFrequency, (moduleSrcNum<3 ? minGeneratorLevel : minLOLevel), pathInfo[pathSrcNum].mode);
                    TIME.Wait(SourceDelay);
                }
                else
                {
                    pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
                }

            } // end for pathMsrNum

            // ResetMux - Resets the entire mux. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
            RFDIAG.ResetMux (brickSrcNum, moduleSrcNum);

        } // for mux
    } // for brick
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CheckGeneratorToDistributionModule::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( 3e-3 );
    //RFDIAG.SetDebug(RF_DEBUG_OFF);
}

void RF32CheckGeneratorToDistributionModule::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and 
    // should be used to validate the input values for the characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RF32CheckGeneratorToDistributionModule)


