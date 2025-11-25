// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCheckGeneratorToMux.cpp
// Description: RAVEN DCV source file
//

#include "RAVENCheckGeneratorToMux.h"
#include "RAVENCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;



void RAVENCheckGeneratorToMux::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void RAVENCheckGeneratorToMux::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
} 

void RAVENCheckGeneratorToMux::DCVTaskExecute() // Used to execute a Task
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
    unsigned int    generatorID;

    FloatS          frequency = 1e9;           // programmed frequency
    FloatS          srcLevel = 15.0;                 // source level in dBm at mux input
    FloatS          LOLevel = 0.0;                 // LO level in dBm at mux input
    PinM            rfPin;

    StringS         commentString = "DLOGCOMMENT";
    StringS         charString = "";
    int             numDigits = 3;

    // Mux Info
    struct pathInfo
    {
        StringS       muxLabel;   
        StringS       inputLabel; 
        RFMuxModeS    mode;       // mux input A/B
        RFMuxMonitorS monitor;    // Detector 1 0r 2
        RF_MUX_TYPE   muxType;    // quad_15g(src) or quad (LO)
        BoolS         isRFoff;    // used to test detector voltage when RF is off 
    }
    pathInfo[] =
    {
        //               muxLabel,  inputLabel,              mode,            monitor,               muxType,  isRFoff
        { "SrcMuxConnectionRfON" ,  "J5 input",   RF_MUX_ISOLATED,  RF_MUX_DETECTOR_1,  RF_MUX_TYPE_QUAD_15G,   false },
        { "SrcMuxConnectionRfOFF",  "J5 input",   RF_MUX_ISOLATED,  RF_MUX_DETECTOR_1,  RF_MUX_TYPE_QUAD_15G,   true  },
        {  "LOMuxConnectionRfON" ,  "J5 input",   RF_MUX_INPUT_A,   RF_MUX_DETECTOR_1,  RF_MUX_TYPE_QUAD    ,   false },
        {  "LOMuxConnectionRfOFF",  "J5 input",   RF_MUX_INPUT_A,   RF_MUX_DETECTOR_1,  RF_MUX_TYPE_QUAD    ,   true  },
    };


    pDatalogger->DLogTestTitle("RAVENCheckGeneratorToMux");  

    int numBricks = RFDIAG.GetNumBricks();

    for( int brickSrcNum = 1, ravenSrcBrick = 3-numBricks; brickSrcNum <= numBricks; ++brickSrcNum, ++ravenSrcBrick )
    {
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)ravenSrcBrick);

        rfPin = GetFirstPinForBrick(ravenSrcBrick);

        int moduleSrcNum = 1;
        int moduleMsrNum = 1;

        for( int pathIndex = 0; pathIndex < 4; ++pathIndex )
        {
            RFDIAG.SetMuxType(pathInfo[pathIndex].muxType);

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Set the source mux input section based on the chosen mux input (pathIndex)
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

            //BoolS srcIsPresent = RFDIAG.SetSourceMux(ravenSrcBrick, moduleSrcNum, frequency, level, pathInfo[pathIndex].mode);    
            BoolS srcIsPresent = true;  // Set true for now until SetSourceMux return value is fixed
            FloatS level;
            if(pathInfo[pathIndex].muxType==RF_MUX_TYPE_QUAD_15G)
            {
                // returns the generator IDs for the given brick # (1-2), single or quad mux and mux input
                generatorID = RFDIAG.GetGeneratorID(ravenSrcBrick, moduleSrcNum, pathInfo[pathIndex].mode);

                level = srcLevel;
                RFDIAG.SetSourceMux(ravenSrcBrick, moduleSrcNum, frequency, level, pathInfo[pathIndex].mode);
            }
            else
            {
                generatorID = RF_GENERATOR_5; // LO generator
                level = LOLevel;
                RFDIAG.SetLO(ravenSrcBrick, moduleSrcNum, frequency, level, RF_PORT_SRC_MODE_ISOLATED);
            }

            // Returns true if source is present
            if(srcIsPresent == true)
            {
                // Turn generator off if isRFoff bool is set
                if(pathInfo[pathIndex].isRFoff)
                {
                    RFDIAG.SendGeneratorCommand( (RF_GENERATOR) generatorID, RF_GENERATOR_OUTPUT_OFF);
                }
                TIME.Wait(SourceDelay);

                testID = 10000 * ravenSrcBrick + 1000 * (pathIndex+1);

                if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
                v1 = RFDIAG.ReadMuxMonitor(ravenSrcBrick, moduleMsrNum, pathInfo[pathIndex].monitor);
                if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);

                // Turn generator back on if it was turned off
                if(pathInfo[pathIndex].isRFoff)
                {
                    RFDIAG.SendGeneratorCommand( (RF_GENERATOR) generatorID, RF_GENERATOR_OUTPUT_ON);
                    TIME.Wait(SourceDelay);
                }

                if(RFDumpTrace)
                {
                    if(RFDIAG.GetNumBricks() == 2) RFDIAG.Dump(1);
                    RFDIAG.Dump(2);
                }

                // Datalog
                GetTaskLimits(pathInfo[pathIndex].muxLabel, expected, loTol, hiTol, expected, loTol, hiTol);
                loLimit = expected + loTol;
                hiLimit = expected + hiTol;
                IO.Print(commentString, "\t%s, Gen%i, %s, %.2f dBm, %.1f GHz, Brick%i", pathInfo[pathIndex].muxLabel, (UnsignedS)generatorID, pathInfo[pathIndex].inputLabel, level, frequency / (FloatS)1e9, (UnsignedS)ravenSrcBrick);
                TaskPass &= pDatalogger->DLog(testID++, rfPin, using_sim ? expected : v1, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits);

                // Check each time through the loop to determine if the user has pressed Reset
                if(tr_sp->reset_flag != EVs_RUN_MODE)   throw std::exception();


                // set source to a very low power level
                RFDIAG.SetSourceMux(ravenSrcBrick, moduleSrcNum, frequency, minGeneratorLevel, pathInfo[pathIndex].mode);
                TIME.Wait(SourceDelay);
            }
            else
            {
                pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
            }

            // ResetMux - Resets the entire mux. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
            RFDIAG.ResetMux(ravenSrcBrick, moduleSrcNum);

        } // for mux
    } // for brick
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCheckGeneratorToMux::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
    //RFDIAG.SetDebug(RF_DEBUG_OFF);
}

void RAVENCheckGeneratorToMux::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RAVENCheckGeneratorToMux)


