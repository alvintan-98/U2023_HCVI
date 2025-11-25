// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Michael Collins
// Date: Oct 30, 2019
// File: REDDRAGONVerifyScalarMeasureHarmonic.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONVerifyScalarMeasureHarmonic.h"
#include "REDDRAGONVerifyTestIDRegistry.h"      // for localRegistry[]
#include "../REDDRAGONCommonFunctions.h"
#include "reddragon_cal_object.h"
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"
#include "GNUplotSV.h"

using namespace DCV;
using namespace REDDRAGON;  // REDDRAGON idriver Namespace





void REDDRAGONVerifyScalarMeasureHarmonic::InitParams()
{               // Used to initialize Task data
    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::InitParams", "ENTER")
    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::InitParams", "EXIT")
}

void REDDRAGONVerifyScalarMeasureHarmonic::TaskSetup() {                // Hardware setup
    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::TaskSetup", "ENTER")

    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::TaskSetup", "EXIT");
        return;
    }

    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::TaskSetup", "EXIT")
}

void REDDRAGONVerifyScalarMeasureHarmonic::DCVTaskExecute() {        // Used to execute a Task



    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::DCVTaskExecute", "ENTER")

    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    if (!using_sim)
        RF.Initialize();
    TIME.Wait(InitializeDelay);

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);


    // Open the AutoCalLoadBoard for use if it is not open
    REDDRAGON_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
    if (AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        REDDRAGON_TRACE("OpenAutoCalLoadBoard", "")
        if (!using_sim)
            AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if (ReddragonTrace)
            cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if ((AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim)
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "REDDRAGONVerifyScalarMeasureHarmonic Could Not Open Autocal Loadboard", "");

    pDatalogger->DLogTestTitle("REDDRAGONVerifyScalarMeasureHarmonic");
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    
    if(REDDRAGON_SUPPORT::isRD6())
        pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &REDDRAGONFunctions::MapFFFRemoveNonRD6Ports); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
    else
        pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, NULL); // fffMap (*myFuncPtr) (fffMap myFFFMaps) 
    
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
    BoolS DlogBool;

    double maxSrcFreq = 6e9;
    IF_TESTER maxSrcFreq = RFDIAG.GetMaxSourceFrequency();
    if (maxSrcFreq > 6e9)
        maxSrcFreq = 8.5e9;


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

                //    cout << "Fund Freq: " << fundFreq << "\tHarmonic Freq: " <<  harmFreq   << "\tFundamental Power: " <<  fundPowerM[SITE_1] << "\tFund Bin: " << fundBinNumber[SITE_1] << "\tFund Bin Power: " <<  fundBinPower << "\tHarmonic Power:  " << harmPowerM[SITE_1] << "\tHarm Bin: " << harmBinNumber[SITE_1] << "\tHarmonic Bin Power: "  << harmBinPower   <<  endl;

                GetTaskLimits("Harmonic", limitTarget, limitLow, limitHigh,  0.0, -2, 2);
                testID =  100000 * harmonic +   unsigned(fundFreq / 1e6);
                commentString =  StringS("RD Harmonic Verify . Harmonic: ") +    CONV.IntToString(harmonic) + StringS(". Fund Freq: ") + CONV.FloatToString(fundFreq / 1e6) +  StringS(" MHz. Harmonic Freq: ") + CONV.FloatToString(harmFreq / 1e6) + StringS(" MHz.");
                DlogBool &= pDatalogger->DLog(testID, msrPin,  harmPowerM[SITE_1],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, 3);


                RF.SetSource(srcPin, -100, fundFreq);
            } //For harmonic

        } //for RFFreq

        for (int rfFreqIndex = 0; rfFreqIndex < rfFreqsM1D[SITE_1].GetSize(); ++rfFreqIndex)
        {
            double fundFreq = rfFreqsM1D[SITE_1][rfFreqIndex];
            if (fundFreq < 600e6)  continue;   //Dont check Fund suppression if Fund < 600e6
            FloatM fundPowerM = 0.0;
            FloatM discPowerM = 0.0;


            for (int harmonic = 2; harmonic <= 2; ++harmonic)
            {
                if ((fundFreq * harmonic > maxSrcFreq))
                    continue;

               
                RF_PORT_DISCRIMINATOR disc  = REDDRAGON_SUPPORT::GetRcvPortDiscriminator(fundFreq,harmonic);
                double discFreq = 0;
                switch(disc)
                {
                  case 0:
                  { discFreq = 3.2e9; break;  }
                  case 1:
                  { discFreq = 1.5e9; break; }
                  case 2:
                  { discFreq = 0; break; }
                  case 3:
                  { discFreq = 5e9; break; }
                  default: 
                  {  discFreq = 0; break; }
                }

                //Measure Disc Response
                RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);             
                RF.SetMeasureHarmonic(msrPin, harmLevel, fundFreq, harmonic, resBand, averages);
                RF.Prepare();
                RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);


                FloatM loOffset = RF.GetMeasureLOOffset(msrPin);
                RF.SetMeasureLOFrequency(msrPin, discFreq, loOffset);
                RF.SetSource(srcPin, harmLevel, discFreq);
                TIME.Wait(0.030);
                RF.StartMeasure(msrPin);
                RF.Wait(msrPin);
                RF.ReadPower(msrPin, discPowerM, simM);
                RF.SetSource(srcPin, -100, 600e6);


                RF.SetMeasureLOFrequency(msrPin, fundFreq, loOffset);
                RF.SetSource(srcPin, harmLevel, fundFreq);
                TIME.Wait(0.030);
                RF.StartMeasure(msrPin);
                RF.Wait(msrPin);
                RF.ReadPower(msrPin, fundPowerM, simM);
                RF.SetSource(srcPin, -100, 600e6);


                RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, fundFreq, autoCalLBFactors, simData);
                fundLBLoss = (!using_sim) ? (10.0 * MATH.Log((FloatS)(autoCalLBFactors[SITE_1][2] * autoCalLBFactors[SITE_1][2] + autoCalLBFactors[SITE_1][3] * autoCalLBFactors[SITE_1][3]))) : (FloatS)0.0;
                RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, discFreq, autoCalLBFactors, simData);
                double discLBLoss = (!using_sim) ? (10.0 * MATH.Log((FloatS)(autoCalLBFactors[SITE_1][2] * autoCalLBFactors[SITE_1][2] + autoCalLBFactors[SITE_1][3] * autoCalLBFactors[SITE_1][3]))) : (FloatS)0.0;

                GetTaskLimits("Fundamental", limitTarget, limitLow, limitHigh,  -40.0, -INFINITY, -6);
                FloatM discAtten  = (!using_sim) ? -((discPowerM + discLBLoss) - (fundPowerM + fundLBLoss)) : limitTarget; 
               // cout <<"Disc: " << disc <<"\tdiscPowerM: " <<discPowerM[SITE_1] <<"\tdiscLBLoss: "<<discLBLoss<<"\tfundPowerM: "<<fundPowerM[SITE_1] << "\tfundLBLoss: " <<  fundLBLoss <<  "\tdiscAtten: " << discAtten <<endl;
                // Dlog


                //SPR185093  Dont test the Fund within 10% of the Discriminator Cutoff Frequency 
                if (fundFreq > 0.8 * discFreq) 
                    continue;




                if (fundFreq < 0.75 * discFreq) 
                   limitHigh = -20;
                else 
                   limitHigh = -6;

                testID =  100000  +  unsigned(fundFreq / 1e6);
                commentString =  StringS("RD Harmonic Verify . Fundamental ") + StringS(". Fund Freq: ") + CONV.FloatToString(fundFreq / 1e6) + StringS(". Harmonic ") + +CONV.IntToString(harmonic);
                DlogBool &= pDatalogger->DLog(testID, msrPin,  discAtten[SITE_1],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, 3);
            }
        }









        pDatalogger->DLogTestMessage(0, "\n");
    } //for pin iter

    EndTaskTimeTrace();
    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::DCVTaskExecute", "EXIT")

} // DCVTaskExecute


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONVerifyScalarMeasureHarmonic::TaskCleanup(bool is_reset) { // Cleanup hardware setup
    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::TaskCleanup", "ENTER")
    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::TaskCleanup", "EXIT")
}

void REDDRAGONVerifyScalarMeasureHarmonic::UpdateCharParams() {         // Used to update Char parameters
    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::UpdateCharParams", "EXIT")
}

void REDDRAGONVerifyScalarMeasureHarmonic::GetCharParameters()
{
    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::GetCharParameters", "ENTER")

    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::GetCharParameters", "EXIT")
} // GetCharParameters()

void REDDRAGONVerifyScalarMeasureHarmonic::GetTaskParameters() {    // Encapsulates getting all of the Task Parameters used in this task
    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::GetTaskParameters", "ENTER")

    REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureHarmonic::GetTaskParameters", "EXIT")
} // GetTaskParameters()



UDSTASK_CLASS(REDDRAGONVerifyScalarMeasureHarmonic)


