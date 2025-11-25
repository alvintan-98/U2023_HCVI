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

#include "REDDRAGONCheckMuxToPortModule.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;


////////////////////////////////////////////////////////////////////////////////
// char parameters
namespace
{
    FloatS extraSettleTime = 0;
} // namespace

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxToPortModule::TaskSetup() // Hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCheckMuxToPortModule::TaskSetup", "ENTER");

    // Hardware setup should be done here.
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckMuxToPortModule::TaskSetup", "EXIT");
        return;
    }

    ResetMuxesAndPorts();
    
    REDDRAGON_TRACE("REDDRAGONCheckMuxToPortModule::TaskSetup", "EXIT");
}

///////////////////////////////////////////////////////////////////////////////
// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCheckMuxToPortModule::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    REDDRAGON_TRACE("REDDRAGONCheckMuxToPortModule::TaskCleanup", "ENTER");
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if (!using_sim)
        TIME.Wait(3e-3);
    REDDRAGON_TRACE("REDDRAGONCheckMuxToPortModule::TaskCleanup", "EXIT");
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxToPortModule::InitParams() // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONCheckMuxToPortModule::InitParams", "ENTER");
    AddCharParameter("Extra Settle Time", "Extra Settle Time", extraSettleTime);
//    AddCharParameter("Extra Settle Time", "Extra Settle Time", REDDRAGONBase::SourceDelay);
    // characterization parameters added here.
    REDDRAGON_TRACE("REDDRAGONCheckMuxToPortModule::InitParams", "EXIT");
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxToPortModule::UpdateCharParams() // Used to update Char parameters
{
    REDDRAGON_TRACE("REDDRAGONCheckMuxToPortModule::UpdateCharParams", "ENTER");

    GetCharParameter("Extra Settle Time", extraSettleTime);

    REDDRAGON_TRACE("REDDRAGONCheckMuxToPortModule::UpdateCharParams", "EXIT");
}


///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMuxToPortModule::DCVTaskExecute() // Used to execute a Task
{
    REDDRAGON_TRACE("REDDRAGONCheckMuxToPortModule::DCVTaskExecute", "ENTER");

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckMuxToPortModule::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    FloatS v1;
    FloatS expected;
    FloatS loLimit;
    FloatS hiLimit;
    FloatS loTol;
    FloatS hiTol;
    int testID;
    UnsignedS generatorID;
    BoolS srcIsPresent;

    FloatS frequency = 1e9;           // programmed frequency
    FloatS srcLevel = 0.0;            // source srcLevel in dBm at mux input
    PinM rfPin;

    StringS commentString = "DLOGCOMMENT";
    StringS charString = "";
    int numDigits = 3;

    struct pathInfo
    {
        string testTitle;
        StringS label;      // name
        RFMuxModeS mode;       // mux input A/B
        RFPortMonitorS detector;   // port detector to read
    }

    pathInfo[] =
    {
        // label,                                        mode,      port detector
        { "MUX_A_ToPortModule", "MUX_A  - J7", RF_MUX_INPUT_A, RF_PORT_DETECTOR_1 },
        { "MUX_B_ToPortModule", "MUX_B  - J8", RF_MUX_INPUT_A, RF_PORT_DETECTOR_2 },
        { "   LO_ToPortModule", "LO     - J6", RF_MUX_INPUT_A, RF_PORT_DETECTOR_4 },
    };

    pDatalogger->DLogTestTitle("REDDRAGONCheckMuxToPortModule");
    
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

    ///////////////////////////////////////////////////////////////////////////
    //
    for (int srcBrick = 1; srcBrick <= 2; ++srcBrick)
    {
        unsigned int subtestCount = 0;
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK) srcBrick);
        if (slotNum < 0)
            continue;
        if(!isBrickSelected(srcBrick))
            continue;

        rfPin = GetFirstPinForBrick(srcBrick);

        for (int srcModule = 1; srcModule <= MAX_NUM_PORT_MODULES; srcModule++)
        {
            for (int srcPathIndex = 0; srcPathIndex < sizeof(pathInfo) / sizeof(pathInfo[0]); ++srcPathIndex)
            {

                //pDatalogger->DLogTestTitle((pathInfo[srcPathIndex].testTitle + to_string(srcModule)).c_str());
                pDatalogger->DLogSubtitle((char *)(pathInfo[srcPathIndex].testTitle + to_string(srcModule)).c_str());

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Set the source input section based on the srcPathIndex
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                if (pathInfo[srcPathIndex].detector == RF_PORT_DETECTOR_1)
                {
                    srcIsPresent = RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, frequency, 0.0, pathInfo[srcPathIndex].mode);
                    RFDIAG.SetMuxInputDSA(srcBrick, RF_MODULE_1, RF_MUX_INPUT_A, 0.0);
                    RFDIAG.SetMuxOutput(srcBrick, RF_MODULE_1, srcModule, 0.0, false);
                    RFDIAG.SetPortSrcInput(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 0.0, false);
                    RFDIAG.SetPortSrcInput(srcBrick, srcModule, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
                }
                else if (pathInfo[srcPathIndex].detector == RF_PORT_DETECTOR_2)
                {
                    srcIsPresent = RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, frequency, 0.0, pathInfo[srcPathIndex].mode);
                    RFDIAG.SetMuxInputDSA(srcBrick, RF_MODULE_2, RF_MUX_INPUT_A, 0.0);
                    RFDIAG.SetMuxOutput(srcBrick, RF_MODULE_2, srcModule, 0.0, false);
                    RFDIAG.SetPortSrcInput(srcBrick, srcModule, RF_PORT_SRC_MODE_B, 0.0, false);
                    RFDIAG.SetPortSrcInput(srcBrick, srcModule, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);

                }
                else if (pathInfo[srcPathIndex].detector == RF_PORT_DETECTOR_4)
                {
                    //srcIsPresent = RFDIAG.SetLO( srcBrick, srcModule, frequency, -15.0, RF_PORT_SRC_MODE_A);
                    srcIsPresent = RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, frequency, -15.0, pathInfo[srcPathIndex].mode);
                    RFDIAG.SetMuxInputDSA(srcBrick, RF_MODULE_3, RF_MUX_INPUT_A, 0.0);
                    RFDIAG.SetMuxOutput(srcBrick, RF_MODULE_3, srcModule, 0.0, true);
                    RFDIAG.SetPortSrcInput(srcBrick, srcModule, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
                }

                if (srcIsPresent == true)
                {
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    TIME.Wait(extraSettleTime);

                    // measure all port input detectors check for both active and inactive signals
                    for (int msrBrick = 1; msrBrick <= 2; ++msrBrick)
                    {
                        if (RFDIAG.GetBrickSlot((RF_BRICK) msrBrick) == -1)
                            continue;

                        if(!isBrickSelected(msrBrick))
                            continue;

                        for (int msrModule = 1; msrModule <= MAX_NUM_PORT_MODULES; msrModule++)
                        {
                            for (int msrPathIndex = 0; msrPathIndex < sizeof(pathInfo) / sizeof(pathInfo[0]); ++msrPathIndex)
                            {
                                testID = GetDlogTestID(0, 0, 0, subtestCount, srcBrick, srcModule, msrBrick, msrModule, msrPathIndex);

                                v1 = RFDIAG.ReadPortMonitor(msrBrick, msrModule, pathInfo[msrPathIndex].detector);

                                // Datalog
                                StringS limitStr;
                                StringS connectStr;
                                if (msrBrick == srcBrick && msrModule == srcModule && msrPathIndex == srcPathIndex)
                                {
                                    limitStr = "MuxToPortConnection";
                                    connectStr = "CONNECTION  ";
                                    GetTaskLimits(limitStr, expected, loTol, hiTol, expected, loTol, hiTol);
                                }
                                else
                                {
                                    limitStr = "MuxToPortNoConnection";
                                    connectStr = "NoConnection";
                                    GetTaskLimits(limitStr, expected, loTol, hiTol, expected, loTol, hiTol);
                                }

                                loLimit = expected + loTol;
                                hiLimit = expected + hiTol;
                                if (using_sim)
                                    v1 = expected;
                                IO.Print(commentString, "\tBrick %i Module %i, %s, %s, %.2f dBm, %.1f GHz, Brick%i", (UnsignedS) msrBrick, (UnsignedS) msrModule, pathInfo[msrPathIndex].label, connectStr, srcLevel, frequency / (FloatS) 1e9,
                                        (UnsignedS) msrBrick);
                                TaskPass &= pDatalogger->DLog(testID++, rfPin, v1, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits);
                            } // end of  msrPathIndex
                        } // end of  msrModule
                    } // end of msrBrick

                    if (pathInfo[srcPathIndex].detector == RF_PORT_DETECTOR_1)
                    {
                        srcIsPresent = RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, offGeneratorFrequency, minGeneratorLevel, pathInfo[srcPathIndex].mode);
                        RFDIAG.SetMuxOutput(srcBrick, RF_MODULE_1, srcModule, 31.75, false);
                    }
                    else if (pathInfo[srcPathIndex].detector == RF_PORT_DETECTOR_2)
                    {
                        srcIsPresent = RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, offGeneratorFrequency, minGeneratorLevel, pathInfo[srcPathIndex].mode);
                        RFDIAG.SetMuxOutput(srcBrick, RF_MODULE_2, srcModule, 31.75, false);
                    }
                    else if (pathInfo[srcPathIndex].detector == RF_PORT_DETECTOR_4)
                    {
                        srcIsPresent = RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, offLOFrequency, minLOLevel, pathInfo[srcPathIndex].mode);
                        RFDIAG.SetMuxOutput(srcBrick, RF_MODULE_3, srcModule, 31.75, false);
                    }

                    // terminate the source mux on all ports to avoid isolation problems
                    BoolS1D termMux(4, true);
                    RFDIAG.SetMuxOutputTerminated(srcBrick, RF_MODULE_1, termMux);
                    RFDIAG.SetMuxOutputTerminated(srcBrick, RF_MODULE_2, termMux);
                    RFDIAG.SetMuxOutputTerminated(srcBrick, RF_MODULE_3, termMux);

                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    TIME.Wait(extraSettleTime);
                }
                else
                {
                    pDatalogger->DLogPassMessage((int) slotNum, 0, 0, "", "");
                }
                subtestCount++;

            } // end of srcPathIndex

            ///////////////////////////////////////////////////////////////////
            // ResetPort - Resets the entire port module. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
            RFDIAG.ResetPort(srcBrick, srcModule);

            UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
            TIME.Wait(extraSettleTime);

        } // end of srcModule

        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, frequency, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, frequency, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, frequency, -20, RF_MUX_INPUT_A);
    } // end of srcBrick

    REDDRAGON_TRACE("REDDRAGONCheckMuxToPortModule::DCVTaskExecute", "EXIT");
}

UDSTASK_CLASS(REDDRAGONCheckMuxToPortModule)
