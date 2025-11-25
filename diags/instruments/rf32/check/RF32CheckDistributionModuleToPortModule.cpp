// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CheckDistributionModuleToPortModule.cpp
// Description: RF32 DCV source file
// 

#include "RF32CheckDistributionModuleToPortModule.h"
#include "RF32CheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;



void RF32CheckDistributionModuleToPortModule::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void RF32CheckDistributionModuleToPortModule::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32CheckDistributionModuleToPortModule::DCVTaskExecute() // Used to execute a Task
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
    BoolS           srcIsPresent;

    FloatS          frequency = 1e9;    // source frequency
    FloatS          level1;     // source level1 in dBm at mux input
    PinM            rfPin;

    StringS         commentString = "DLOGCOMMENT";           
    StringS         charString = "";           
    int             numDigits = 3;

    int numBricks = RFDIAG.GetNumBricks();

    StringS rfTestTitleStringArray[] = {
        "RF32CheckDistributionModuleToPortModule_J7", 
        "RF32CheckDistributionModuleToPortModule_J8",
        "RF32CheckDistributionModuleToPortModule_J5"
    };

    struct pathInfo
    {
        StringS           label;      // name
        RFPortSrcModeS    mode;       // mux input A/B
        RFPortMonitorS    detector;   // port detector to read
    } 
    pathInfo[] =
    {
        // label,         mode,                       port detector        
        { "J7 input",     RF_PORT_SRC_MODE_A,         RF_PORT_DETECTOR_1},
        { "J8 input",     RF_PORT_SRC_MODE_B,         RF_PORT_DETECTOR_2},
        { "J5 input",     RF_PORT_SRC_MODE_ISOLATED,  RF_PORT_DETECTOR_4},
    };


    for( int brickSrcNum = 1; brickSrcNum <= numBricks; brickSrcNum++ )
    {
        IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)brickSrcNum );

        brickSrcNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);

        for( int moduleSrcNum = 1; moduleSrcNum <= 4 ;moduleSrcNum++ )
        {
            for( int pathSrcNum = 0; pathSrcNum < sizeof(pathInfo)/sizeof(pathInfo[0]); ++pathSrcNum )
            {
                pDatalogger->DLogTestTitle( rfTestTitleStringArray[pathSrcNum] );

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Set the source mux input section based on the pathSrcNum
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // source power levels to program in dBm that are used to calibrate transfer function of the AD8318 power detectors
                level1 = 0.0;

                if( pathInfo[pathSrcNum].mode == RF_PORT_SRC_MODE_ISOLATED )
                {
                    srcIsPresent = RFDIAG.SetSourceMux( brickSrcNum, 3, frequency, level1, RF_MUX_INPUT_A);
                    RFDIAG.SetMuxInputDSA( brickSrcNum, 3, RF_MUX_INPUT_A, 0.0 );
                    RFDIAG.SetMuxOutput( brickSrcNum, 3, moduleSrcNum, 16.0, false);
                    RFDIAG.SetPortSrcInput( brickSrcNum, moduleSrcNum, RF_PORT_SRC_MODE_ISOLATED, 31.75, false);
                }
                else
                    srcIsPresent = RFDIAG.SetSourcePort( brickSrcNum, moduleSrcNum, frequency, level1, pathInfo[pathSrcNum].mode);

                if( srcIsPresent == true )
                {
                    TIME.Wait(SourceDelay);

                    testID = 10000*brickSrcNum + 1000*moduleSrcNum;

                    // measure all port input detectors
                    for( int brickMsrNum = 1; brickMsrNum <= numBricks; brickMsrNum++ )
                    {
                        for( int moduleMsrNum = 1; moduleMsrNum <= 4 ; moduleMsrNum++ )
                        {
                            for( int pathMsrNum = 0; pathMsrNum < sizeof(pathInfo)/sizeof(pathInfo[0]); ++pathMsrNum )
                            {
                                if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
                                v1 = RFDIAG.ReadPortMonitor( brickMsrNum, moduleMsrNum, pathInfo[pathMsrNum].detector );
                                if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);

                                if( RFDumpTrace )
                                {
                                    RFDIAG.Dump( 1);
                                    if( RFDIAG.GetNumBricks() == 2 ) RFDIAG.Dump( 2);
                                }

                                // Datalog
                                if( brickMsrNum==brickSrcNum && moduleMsrNum==moduleSrcNum && pathMsrNum==pathSrcNum )
                                    GetTaskLimits ("MuxToPortConnection", expected, loTol, hiTol, expected, loTol, hiTol);
                                else
                                    GetTaskLimits ("MuxToPortNoConnection", expected, loTol, hiTol, expected, loTol, hiTol);

                                loLimit = expected + loTol;         
                                hiLimit = expected + hiTol;         
                                IO.Print(commentString, "\tPortModule %i, %s, %.2f dBm, %.1f GHz, Brick%i", (UnsignedS)moduleMsrNum, pathInfo[pathMsrNum].label, level1, frequency/(FloatS)1e9, (UnsignedS)brickMsrNum );
                                TaskPass &= pDatalogger->DLog( testID++, rfPin, v1, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits );
                            } // for( int pathMsrNum
                        } // for( int moduleMsrNum
                    } // for( int brickMsrNum

                    // set source to a very low power level
                    if( pathInfo[pathSrcNum].mode == RF_PORT_SRC_MODE_ISOLATED )
                    {
                        srcIsPresent = RFDIAG.SetSourceMux( brickSrcNum, 3, offLOFrequency, minLOLevel, RF_MUX_INPUT_A);

                    }
                    else
                        RFDIAG.SetSourcePort( brickSrcNum, moduleSrcNum, offGeneratorFrequency, minGeneratorLevel, pathInfo[pathSrcNum].mode);

                    // terminate the source mux on all ports to avoid isolation problems
                    BoolS1D termMux(4,true);
                    RFDIAG.SetMuxOutputTerminated(brickSrcNum, 1, termMux);         
                    RFDIAG.SetMuxOutputTerminated(brickSrcNum, 2, termMux);      
                    RFDIAG.SetMuxOutputTerminated(brickSrcNum, 3, termMux);  
                    TIME.Wait(SourceDelay);
                }
                else
                {
                    pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
                }

                // Check each time through the loop to determine if the user has pressed Reset
                if( tr_sp->reset_flag != EVs_RUN_MODE )   throw std::exception();
            } // end for pathSrcNum

            // ResetPort - Resets the entire port module. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
            RFDIAG.ResetPort (brickSrcNum, moduleSrcNum);
            TIME.Wait(SourceDelay);

        } // for module
    } // for brick
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CheckDistributionModuleToPortModule::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( 3e-3 );
}

void RF32CheckDistributionModuleToPortModule::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and 
    // should be used to validate the input values for the characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RF32CheckDistributionModuleToPortModule)


