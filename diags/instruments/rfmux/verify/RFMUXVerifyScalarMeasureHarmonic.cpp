// Copyright (C) LTX-Credence Corporation 2023
//               All Rights Reserved
// Author: Xucheng You
// Date: May 22, 2023
// File: RFMUXVerifyScalarMeasureHarmonic.cpp
// Description: RFMUX DCV source file

#include "RFMUXVerifyScalarMeasureHarmonic.h"
#include "RFMUXVerifyTestIDRegistry.h"      // for localRegistry[]
#include "rfmux_cal_object.h"
#include "GNUplotSV.h"

using namespace DCV;
using namespace REDDRAGON;

void RFMUXVerifyScalarMeasureHarmonic::InitParams()
{               // Used to initialize Task data
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::InitParams", "ENTER")
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::InitParams", "EXIT")
}

void RFMUXVerifyScalarMeasureHarmonic::TaskSetup() 
{                // Hardware setup
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::TaskSetup", "ENTER")

    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::TaskSetup", "EXIT");
        return;
    }

    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::TaskSetup", "EXIT")
}

void RFMUXVerifyScalarMeasureHarmonic::DCVTaskExecute() 
{        // Used to execute a Task
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::DCVTaskExecute", "ENTER")

    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    if (!using_sim)
        RF.Initialize();
    TIME.Wait(InitializeDelay);

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Open the AutoCalLoadBoard for use if it is not open
    RFMUX_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
    if (AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RFMUX_TRACE("OpenAutoCalLoadBoard", "")
        if (!using_sim)
            AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if (RfmuxTrace)
            cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if ((AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim)
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "RFMUXVerifyScalarMeasureHarmonic Auto Cal Loadboard Not Open", "");

    pDatalogger->DLogTestTitle("RFMUXVerifyScalarMeasureHarmonic");
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    
    RFMUX::RFMUX_CAL_OBJECT *pRFMUXCalObj = (RFMUX::RFMUX_CAL_OBJECT *)RFDIAG.GetCalObject(RF_SYSTEM_RFMUX);
    pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time
    
    RFCalPortFreqList *pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, NULL); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
    
    RFCalPortFreqList::iterator calListIter;

    FloatM harmPowerM;
    FloatM simM;
    FloatM1D simDataM1D;

    double harmLBLoss, fundLBLoss;
    FloatM1D autoCalLBFactors(13), simData(13);

    double harmLevel = 0;
    double resBand = 1e3;
    int averages = 32;

    UnsignedS testID;
    StringS commentString;
    FloatS limitTarget, limitLow, limitHigh;
    BoolS dlogBool;

    double maxSrcFreq = 8.5e9;
    for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
    {
        //frequency list
        FloatM1D rfFreqsM1D = (*calListIter).FrequencyList;

        PinM srcPin = (*calListIter).PairedPort[0];
        PinM msrPin = (*calListIter).Ports[0];
        IF_TESTER RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU);
        TIME.Wait(0.1);

        RF.DefineSetup("MsrHarm_Setup_CW", srcPin, RF_SOURCE_CW);
        RF.DefineSetup("MsrHarm_Setup_CW", msrPin, RF_MEASURE);
        RF.ResolveSetup("MsrHarm_Setup_CW");
        if (RFDIAG.GetSetupResolved() == false)
        {
            cout << "Resolve Failed. Port: " << srcPin  << endl;
            return;
        }
        
        IntS msrPortNum = IntS(GetChanFromPinM(msrPin));
        if (!isPortSelected(msrPortNum)) {
            cout << "Measure Port " << msrPortNum << " not selected, skipping." << endl;
            continue;
        }
        
        RF.SelectSetup("MsrHarm_Setup_CW");

        for (int rfFreqIndex = 0; rfFreqIndex < rfFreqsM1D[SITE_1].GetSize(); ++rfFreqIndex)
        {

            double fundFreq = rfFreqsM1D[SITE_1][rfFreqIndex];
            if (fundFreq < 10e6)  continue;

            FloatM fundPowerM = 0.0;
            for (int harmonic = 2; harmonic <= 10; ++harmonic)
            {
                double harmFreq = rfFreqsM1D[SITE_1][rfFreqIndex] * harmonic;
                if ((harmFreq < 20e6) || (harmFreq > maxSrcFreq))
                    continue;

                bool foundFreq = false;
                for (int rfTmpIndex = 0; rfTmpIndex < rfFreqsM1D[SITE_1].GetSize(); ++rfTmpIndex)
                {
                   if (harmFreq == rfFreqsM1D[SITE_1][rfTmpIndex]) 
                   {
                      foundFreq = true;
                      continue;
                   }
                }
                if (foundFreq== false) continue;

                //Measure Harmonic
                RF.SetMeasureHarmonic(msrPin, harmLevel, fundFreq, harmonic, resBand, averages);
                RF.Prepare();
                RF.SetSource(srcPin, harmLevel, harmFreq);
                TIME.Wait(0.03);
                RF.StartMeasure(msrPin);
                RF.Wait(msrPin);
                CheckOverRange(msrPin);
                RF.ReadPower(msrPin, harmPowerM, simM);

                RF.SetSource(srcPin, -100, 600e6);

                RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, harmFreq, autoCalLBFactors, simData);
                harmLBLoss = (!using_sim) ? (10.0 * MATH.Log((FloatS)(autoCalLBFactors[SITE_1][2] * autoCalLBFactors[SITE_1][2] + autoCalLBFactors[SITE_1][3] * autoCalLBFactors[SITE_1][3]))) : (FloatS)0.0;

                harmPowerM = harmPowerM - harmLBLoss - harmLevel;

                GetTaskLimits("Harmonic", limitTarget, limitLow, limitHigh,  0.0, -2, 2);
                testID =  100000 * harmonic +   unsigned(fundFreq / 1e6);
                commentString =  StringS("RFMux Harmonic Verify . Harmonic: ") +    CONV.IntToString(harmonic) + StringS(". Fund Freq: ") + CONV.FloatToString(fundFreq / 1e6) +  StringS(" MHz. Harmonic Freq: ") + CONV.FloatToString(harmFreq / 1e6) + StringS(" MHz.");
                dlogBool &= pDatalogger->DLog(testID, msrPin,  harmPowerM[SITE_1],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, 3);

                RF.SetSource(srcPin, -100, fundFreq);
            } //For harmonic

        } //for RFFreq
        pDatalogger->DLogTestMessage(0, "\n");
    } //for pin iter

    EndTaskTimeTrace();
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::DCVTaskExecute", "EXIT")
} // DCVTaskExecute


// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXVerifyScalarMeasureHarmonic::TaskCleanup(bool is_reset) 
{ // Cleanup hardware setup
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::TaskCleanup", "ENTER")
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::TaskCleanup", "EXIT")
}

void RFMUXVerifyScalarMeasureHarmonic::UpdateCharParams() 
{         // Used to update Char parameters
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::UpdateCharParams", "ENTER")
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::UpdateCharParams", "EXIT")
}

void RFMUXVerifyScalarMeasureHarmonic::GetCharParameters()
{
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::GetCharParameters", "ENTER")
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::GetCharParameters", "EXIT")
} // GetCharParameters()

void RFMUXVerifyScalarMeasureHarmonic::GetTaskParameters() 
{    // Encapsulates getting all of the Task Parameters used in this task
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::GetTaskParameters", "ENTER")
    RFMUX_TRACE("RFMUXVerifyScalarMeasureHarmonic::GetTaskParameters", "EXIT")
} // GetTaskParameters()

UDSTASK_CLASS(RFMUXVerifyScalarMeasureHarmonic)