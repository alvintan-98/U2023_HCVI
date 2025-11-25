// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCheckMuxToPortModule.cpp
// Description: RAVEN DCV source file
//

#include "RAVENCheckMuxToPortModule.h"
#include "RAVENCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;


void RAVENCheckMuxToPortModule::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void RAVENCheckMuxToPortModule::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
} 

void RAVENCheckMuxToPortModule::DCVTaskExecute() // Used to execute a Task
{
    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(!(TaskSetupPassed == true || ContinueOnCheckSetupFail == true)) return;

    // Basic task attributes
    if(DCVTrace)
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

    FloatS          frequency = 4e9;           // programmed frequency
    FloatS          srcLevel = 15.0;          // source srcLevel in dBm at mux input
    PinM            rfPin;

    StringS         commentString = "DLOGCOMMENT";
    StringS         charString = "";
    int             numDigits = 3;

    int numBricks = RFDIAG.GetNumBricks();

    struct pathInfo
    {
        StringS           label;      // name
        RFPortSrcModeS    mode;       // mux input A/B
        RFPortMonitorS    detector;   // port detector to read
        RF_MUX_TYPE       muxType;    // quad_15g(src) or quad (LO)
    }
    pathInfo[] =
    {
        // label,                   mode,                       port detector,      RF_MUX_TYPE
        { "J7 input from SRC MUX",  RF_PORT_SRC_MODE_ISOLATED,  RF_PORT_DETECTOR_1, RF_MUX_TYPE_QUAD_15G  },
//        { "J6 input from LO MUX",   RF_PORT_SRC_MODE_ISOLATED,  RF_PORT_DETECTOR_4, RF_MUX_TYPE_QUAD    },
    };

    //for( UnsignedS brickIndex = 0, ravenBrickNum = 3-numBricks; brickIndex < numBricks; ++ravenBrickNum, ++brickIndex )
    for( int brickSrcNum = 1, ravenSrcBrick = 3-numBricks; brickSrcNum <= numBricks; ++brickSrcNum, ++ravenSrcBrick )
    {
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)ravenSrcBrick);

        for( int moduleSrcNum = 1; moduleSrcNum <= 4; moduleSrcNum++ )
        {
            for( int pathSrcIndex = 0; pathSrcIndex < sizeof(pathInfo) / sizeof(pathInfo[0]); ++pathSrcIndex )
            {
                pDatalogger->DLogTestTitle("RAVENCheckMuxToPortModule");

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Set the source input section based on the pathSrcIndex
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // source power levels to program in dBm that are used to calibrate transfer function of the AD8318 power detectors

                RFDIAG.SetMuxType(pathInfo[pathSrcIndex].muxType);
                srcIsPresent = RFDIAG.SetSourcePort(ravenSrcBrick, moduleSrcNum, frequency, srcLevel, pathInfo[pathSrcIndex].mode);

                if(srcIsPresent == true)
                {
                    TIME.Wait(SourceDelay);

                    testID = 10000 * ravenSrcBrick + 1000 * moduleSrcNum;

                    // measure all port input detectors check for both active and inactive signals
                    for( int brickMsrNum = 1, ravenMsrBrick = 3-numBricks; brickMsrNum <= numBricks; ++brickMsrNum, ++ravenMsrBrick )
                    {
                        rfPin = GetFirstPinForBrick(ravenMsrBrick);

                        for( int moduleMsrNum = 1; moduleMsrNum <= 4; moduleMsrNum++ )
                        {
                            for( int pathMsrIndex = 0; pathMsrIndex < sizeof(pathInfo) / sizeof(pathInfo[0]); ++pathMsrIndex )
                            {
                                if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
                                v1 = RFDIAG.ReadPortMonitor(ravenMsrBrick, moduleMsrNum, pathInfo[pathMsrIndex].detector);
                                if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);

                                if(RFDumpTrace)
                                {
                                    if(RFDIAG.GetNumBricks() == 2) RFDIAG.Dump(1);
                                    RFDIAG.Dump(2);
                                }

                                // Datalog
                                StringS connectStr;
                                if(ravenMsrBrick == ravenSrcBrick && moduleMsrNum == moduleSrcNum && pathMsrIndex == pathSrcIndex)
                                {
                                    connectStr = "MuxToPortConnection";
                                    GetTaskLimits(connectStr, expected, loTol, hiTol, expected, loTol, hiTol);
                                }
                                else
                                {
                                    connectStr = "MuxToPortNoConnection";
                                    GetTaskLimits(connectStr, expected, loTol, hiTol, expected, loTol, hiTol);
                                }

                                loLimit = expected + loTol;
                                hiLimit = expected + hiTol;
                                IO.Print(commentString, "\tPortModule %i, %s, %.2f dBm, %.1f GHz, Brick%i", (UnsignedS)moduleMsrNum, connectStr, srcLevel, frequency / (FloatS)1e9, (UnsignedS)ravenMsrBrick);
                                TaskPass &= pDatalogger->DLog(testID++, rfPin, using_sim ? expected : v1, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits);
                            } // for( int pathMsrIndex
                        } // for( int moduleMsrNum
                    } // for( int ravenMsrBrick

                    // set source to a very low power level
                    RFDIAG.SetMuxType(pathInfo[pathSrcIndex].muxType);
                    RFDIAG.SetSourcePort(ravenSrcBrick, moduleSrcNum, frequency, minGeneratorLevel, pathInfo[pathSrcIndex].mode);
                        RFDIAG.SetMuxInput(ravenSrcBrick, 1, RF_MUX_OTHER_MUX, 0.0); // sets source to other mux to cut off signal to port module
                    TIME.Wait(SourceDelay);
                }
                else
                {
                    pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
                }

                // Check each time through the loop to determine if the user has pressed Reset
                if(tr_sp->reset_flag != EVs_RUN_MODE)   throw std::exception();
            } // end for pathSrcIndex

            // Set RF Hardware to a know default condition
            //ResetMuxesAndPorts();
            if(true)
            {
                RFDIAG.SetMuxType(RF_MUX_TYPE_QUAD);
                RFDIAG.ResetMux(ravenSrcBrick, 1);
                RFDIAG.SetMuxType(RF_MUX_TYPE_QUAD_15G);
                RFDIAG.ResetMux(ravenSrcBrick, 1);
            }

            // ResetPort - Resets the entire port module. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
            RFDIAG.ResetPort(ravenSrcBrick, moduleSrcNum);
            //TIME.Wait(SourceDelay);

        } // for module
    } // for brick
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCheckMuxToPortModule::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
}

void RAVENCheckMuxToPortModule::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RAVENCheckMuxToPortModule)


