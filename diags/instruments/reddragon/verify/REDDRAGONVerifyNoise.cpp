// Copyright (C) COHU 2010
//               All Rights Reserved
// Author: Michael Collins
// Date: Nov 2019
// File: REDDRAGONCalScalarMeasureIFFreq.h
// Description: REDDRAGON DCV source file

#include "REDDRAGONVerifyNoise.h"
using namespace DCV;
using namespace REDDRAGON;  // REDDRAGON idriver Namespace


void REDDRAGONVerifyNoise::InitParams()
{
    REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter("NOISE_VERIFY_PLOT", "Plot Verify Factors", BoolS(false));

}

void REDDRAGONVerifyNoise::TaskSetup()
{
    REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyNoise::TaskSetup", "EXIT");
        return;
    }

    REDDRAGON_TRACE("REDDRAGONVerifyNoise::TaskSetup", "EXIT")

}

void REDDRAGONVerifyNoise::DCVTaskExecute()
{
    REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyNoise::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    
    if (!GetCharParameter("NOISE_VERIFY_PLOT", bPlotData))
        cout << "Error Getting char Parameter NOISE_CAL_PLOT"   << endl;
    REDDRAGON_TRACE_COUT  << "bPlotData: " <<  bPlotData << endl;




    //Get The Cal Object
    PortFreqStructList = *pREDDRAGONCalObj->GetPortList(RF_SOURCE_NOISE, RF_AUTOCAL_NOISE_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow600MHzAbove8500MHz);

    RF.Initialize();
    TIME.Wait(0.05);



    VerifyNoise();


    // restore cal mode
    pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);

    // mark task end time
    EndTaskTimeTrace();
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONVerifyNoise::TaskCleanup(bool /*is_reset*/)
{
    REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
    // restore cal mode
    pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);
    REDDRAGON_TRACE_COUT  << endl << "Exiting -> " << GetInternalName() << "::TaskCleanup()" << endl;
}
// Used to update Char parameters
void REDDRAGONVerifyNoise::UpdateCharParams()
{
    REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//
//                          REDDRAGON Noise Verify
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyNoise::VerifyNoise()
{
    // Use generic datalogger
    StringS rfTitle = "REDDRAGONVerifyNoise";
    pDatalogger->DLogTestTitle(rfTitle);
    pDatalogger->useRegistry(localRegistry);

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);

    IntS freqArraySize =0;
    FloatS1D freqArray;
    for (PortFrequencyListIterator = PortFreqStructList.begin(); PortFrequencyListIterator != PortFreqStructList.end(); ++PortFrequencyListIterator)
    if (freqArraySize < (*PortFrequencyListIterator).FrequencyList.GetSize())
       {  
          freqArraySize = (*PortFrequencyListIterator).FrequencyList.GetSize();
          freqArray = (*PortFrequencyListIterator).FrequencyList[SITE_1];
       }
    REDDRAGON_TRACE_COUT  << "Num Freqs: " << freqArraySize << endl;

    UnsignedS numPorts = RFDIAG.GetNumBricks() * 16;
    int numPlots = numPorts + 2 + 1; //+High and low limits +1 for offset
    plotVerLables.Resize(numPlots);
    plotArrayRxCold.Resize(numPlots, freqArraySize);
    plotArrayRxHot.Resize(numPlots, freqArraySize);
    plotArrayYCal.Resize(numPlots, freqArraySize);
    plotArrayNFsysdB.Resize(numPlots, freqArraySize);
    plotArrayNFsysdBError.Resize(numPlots, freqArraySize);


    //Declare Arrays for holding data
    FloatS1D Cold(freqArraySize, 1e-12);
    FloatS1D Hot(freqArraySize, 10e-12);
    FloatS1D NFSysdB(freqArraySize, 0);
    FloatS1D NFSysdBError(freqArraySize, 0);

    FloatS1D GainArray(freqArraySize, 0);
    FloatS1D srcENR(freqArraySize, 30.0);
    FloatS1D RxYCal(freqArraySize, 10);
    FloatS1D LBLoss;
    FloatS1D receiverFsys;


    for (int LOIndex = 0; LOIndex <= 1; ++LOIndex)
    {
        for (int noiseMode = 0; noiseMode < REDDRAGON_NOISE_SETUPS; ++noiseMode)
        {
            if ((REDDRAGONBase::IsDIGHB) && (noiseMode > 0))
            {
              REDDRAGON_TRACE_COUT << "Skipping Bandwidth 2, 3, 4 for DIGHB testers." << endl;
              continue;
            }
            //Set PlotTitles
            InitalizeMsrPlotData(freqArray);
            StringS LOString = "HighSideLO";
            if (LOIndex == 1) LOString = "LowSideLO";
            StringS noiseModeString = "Noise BW " + CONV.IntToString(noiseMode +1);            
            structNoiseCold.name = structNoiseCold.name + LOString + noiseModeString;
            structNoiseHot.name = structNoiseHot.name + LOString  + noiseModeString;
            structYcal.name = structYcal.name + LOString  + noiseModeString;
            structNFSysdB.name = structNFSysdB.name + LOString  + noiseModeString;
            structNFSysdBError.name = structNFSysdBError.name + LOString  + noiseModeString;

            UnsignedS pinIndex = 1;
            for (PortFrequencyListIterator = PortFreqStructList.begin(); PortFrequencyListIterator != PortFreqStructList.end(); ++PortFrequencyListIterator)
            {
                PinM msrPin = (*PortFrequencyListIterator).Ports[0];
                PinM srcPin =  (*PortFrequencyListIterator).PairedPort[0];
                REDDRAGON_TRACE_COUT << "In Pin Loop.Frequency array: " <<  freqArray << endl;

                IntS port = RF_PORT(GetChanFromPinM(msrPin));
                plotVerLables[pinIndex] = "Port " + CONV.IntToString((pinIndex - 1) * 2 + 1);

                if (!isPortSelected(port)) {
                    cout << "Measure Port " << port << " not selected, skipping." << endl;
                    continue;
                }

                //Define Setup
                REDDRAGON_TRACE_COUT << "Define Setup." << endl;
                RF.DefineSetup("NoiseSetup", srcPin, RF_SOURCE_NOISE);
                RF.DefineSetup("NoiseSetup", msrPin, RF_MEASURE);
                RF.ResolveSetup("NoiseSetup");
                RF.SelectSetup("NoiseSetup");

                //------------------------------   Get LB, Source and Receiver Cal Factors  ------------------------
                LBLoss = GetLoadBoardLoss(freqArray, srcPin, msrPin);
                receiverFsys = GetReceiveFSys(freqArray, msrPin, LOIndex, noiseMode);
                srcENR = GetSrcENR(freqArray, srcPin);


                //------------------------------   Y-Factor Measurement  ---------------------------------------
                REDDRAGON_TRACE_COUT << "Starting Y-Factor Measurement." << endl;
                IF_TESTER RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU);
                TIME.Wait(0.05);

                for (int freqIndex = 0; freqIndex < freqArray.GetSize();  ++freqIndex)
                {
                    FloatM1D noiseSum(5,0),noise(5, 0), noiseSim(5, 0);
                    noiseSim[SITE_1][0] = 3.16;  // noise figure
                    noiseSim[SITE_1][1] = 5.0;   // 10 log of noise figure
                    noiseSim[SITE_1][2] = 10.0;   // gain
                    noiseSim[SITE_1][3] = 1.0e-8; // cold noise
                    noiseSim[SITE_1][4] = 1.0e-7; // hot noise

                    UnsignedS numAverages = 64;
                    if ((freqArray[freqIndex] >6e9) || (noiseMode<2))
                        numAverages = 128;


                    RF.SetTimeout(1);
                    RF.SetSourceNoise(srcPin, freqArray[freqIndex]);
                    RF.SetNoiseSource(srcPin, RF_NOISE_ON);
                    RF.SetMeasureNoiseYFactor(PinML(msrPin), FloatM(freqArray[freqIndex]), PinML(srcPin), numAverages, (RFLOModeS)(LOIndex), RF_NOISE_BW(noiseMode));  
                    RF.Prepare();
                    RF.SetNoiseSource(srcPin, RF_NOISE_ON);
                    TIME.Wait(0.01);
                    RF.StartMeasure(msrPin);
                    RF.Wait(msrPin);
                    RF.ReadNoise(msrPin, noise, noiseSim);
                    NFSysdB[freqIndex] = noise[SITE_1][1];
                    GainArray[freqIndex] = noise[SITE_1][2];
                    Cold[freqIndex] = noise[SITE_1][3];
                    Hot[freqIndex] = noise[SITE_1][4];
                }



                //------------------------------------------------------------------------------------------
                //--------------------------      Calculations And Dlog        -----------------------------
                //------------------------------------------------------------------------------------------
                FloatS Fsys(1e-10);
                REDDRAGON_TRACE_COUT << "Starting Calculations and Dlog." << endl;
                for (int freqIndex = 0; freqIndex < freqArray.GetSize(); freqIndex++)
                {
                    //------------------------------       Calculations      -----------------------------------
                    RxYCal[freqIndex] = Hot[freqIndex] / Cold[freqIndex];

                    FloatS fSys =  pow(10,NFSysdB[freqIndex]/10);
                
                    NFSysdBError[freqIndex] =  fSys -  1/LBLoss[freqIndex];   

                    IF_SIM NFSysdBError[freqIndex] = 0.0;
                    REDDRAGON_TRACE_COUT  << "Freq: " << freqArray[freqIndex] << "\tCold Noise: " << Cold[freqIndex] << "\tHot Noise: " << Hot[freqIndex] << "\tYCal: " << RxYCal[freqIndex] << "\tSource Enr(lin): " << srcENR[freqIndex] << "\tReciever NFSys: " << receiverFsys[freqIndex] << "\tNFsys(dB): " << NFSysdB[freqIndex] << "\tLBLoss: " << LBLoss[freqIndex] << "\tError: " <<  NFSysdBError[freqIndex] << endl;


                    //------------------------------     Dlog Measurement    -----------------------------------
                    BoolS rtnBool;
                    FloatS ExTarget, LoTarget, HiTarget;
                    FloatS limitLow, limitTarget, limitHigh;
                    StringS commentString;
                    IntS testID;
                    int numDigits = 3;

                    StringS ColdNoiseLimitString = "NoiseCold_Mode" + CONV.IntToString(noiseMode+1);
                    StringS HotNoiseLimitString = "NoiseHot_Mode" + CONV.IntToString(noiseMode+1);
           
                    testID  = 1000000 * (noiseMode+1)+ 100000*(LOIndex+1) + 10000  + int(freqArray[freqIndex] / 1e6);
                    rtnBool = GetPWLTaskLimits(ColdNoiseLimitString, freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    plotArrayRxCold[numPlots - 2][freqIndex] = limitLow;
                    plotArrayRxCold[numPlots - 1][freqIndex] = limitHigh;
                    IO.Print(commentString, "Receive Cold Noise,Msr Pin %s, Freq %.4eHz, %s , %s", msrPin.GetName(), FloatS(freqArray[freqIndex]), StringS(LOString), StringS(noiseModeString));
                    FloatS coldVal = IS_TESTER ? 10 * MATH.Log(Cold[freqIndex]) : double(limitTarget);
                    DlogBool &= pDatalogger->DLog(testID, msrPin,  coldVal,  limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, numDigits);

                    testID  = 1000000 * (noiseMode+1)+ 100000*(LOIndex+1)  + 20000  + int(freqArray[freqIndex] / 1e6);
                    rtnBool = GetPWLTaskLimits(HotNoiseLimitString, freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    plotArrayRxHot[numPlots - 2][freqIndex] =   limitLow;
                    plotArrayRxHot[numPlots - 1][freqIndex] =   limitHigh;
                    IO.Print(commentString, "Receive Hot Noise, Msr Pin %s, Freq %.4eHz, %s , %s", msrPin.GetName(), FloatS(freqArray[freqIndex]), StringS(LOString), StringS(noiseModeString));
                    FloatS hotVal = IS_TESTER ? 10 * MATH.Log(Hot[freqIndex]) : double(limitTarget);
                    DlogBool &= pDatalogger->DLog(testID, msrPin,  hotVal,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,   commentString, numDigits);

                    testID  = 1000000 * (noiseMode+1)+ 100000*(LOIndex+1)  + 30000  + int(freqArray[freqIndex] / 1e6);
                    rtnBool = GetPWLTaskLimits("YCal", freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    plotArrayYCal[numPlots - 2][freqIndex] = limitLow;
                    plotArrayYCal[numPlots - 1][freqIndex] = limitHigh;
                    IO.Print(commentString, "Receive RxYCal, Msr Pin %s, Freq %.4eHz, %s, %s", msrPin.GetName(), FloatS(freqArray[freqIndex]),StringS(LOString), StringS(noiseModeString));
                    DlogBool &= pDatalogger->DLog(testID, msrPin,  FloatS(RxYCal[freqIndex]),  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_NONE,  commentString);


                    testID  = 1000000 * (noiseMode+1)+ 100000*(LOIndex+1)  + 40000  + int(freqArray[freqIndex] / 1e6);
                    rtnBool = GetPWLTaskLimits("NFSysdB", freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    plotArrayNFsysdB[numPlots - 2][freqIndex] = limitLow;
                    plotArrayNFsysdB[numPlots - 1][freqIndex] = limitHigh;
                    IO.Print(commentString, "Receive NFSys, Msr Pin %s, Freq %.4eHz, %s, %s", msrPin.GetName(), FloatS(freqArray[freqIndex]), StringS(LOString), StringS(noiseModeString));
                    DlogBool &= pDatalogger->DLog(testID, msrPin,  FloatS(NFSysdB[freqIndex]),  limitTarget,  -INFINITY, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_DB,  commentString, numDigits);


                    testID  = 1000000 * (noiseMode+1)+ 100000*(LOIndex+1)  + 50000  + int(freqArray[freqIndex] / 1e6);
                    rtnBool = GetPWLTaskLimits("NFSysdBError", freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    plotArrayNFsysdBError[numPlots - 2][freqIndex] = limitLow;
                    plotArrayNFsysdBError[numPlots - 1][freqIndex] = limitHigh;
                    IO.Print(commentString, "Receive NFSys Error, Msr Pin %s, Freq %.4eHz, %s, %s", msrPin.GetName(), FloatS(freqArray[freqIndex]), StringS(LOString), StringS(noiseModeString));
                    DlogBool &= pDatalogger->DLog(testID, msrPin,  FloatS(NFSysdBError[freqIndex]),  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_DB,  commentString, numDigits);

                    pDatalogger->DLogTestMessage(0, "\n");


                    if (bPlotData == true)
                    {
                        plotArrayRxCold[pinIndex] = 10 * MATH.Log(Cold);
                        plotArrayRxHot[pinIndex] = 10 * MATH.Log(Hot);
                        plotArrayYCal[pinIndex] = RxYCal;
                        plotArrayNFsysdB[pinIndex] = NFSysdB;
                        plotArrayNFsysdBError[pinIndex] = NFSysdBError;
                    } //If Plot Data
                } //For freq index
                ++pinIndex;
            } //For Pin index

            if (bPlotData == true)
            {
                plotVerLables[plotVerLables.GetSize() - 2] = "Low Limit";
                plotVerLables[plotVerLables.GetSize() - 1] = "High Limit";
                plotResults(structNoiseCold, plotArrayRxCold, plotVerLables);
                plotResults(structNoiseHot, plotArrayRxHot, plotVerLables);
                plotResults(structYcal, plotArrayYCal, plotVerLables);
                plotResults(structNFSysdB, plotArrayNFsysdB, plotVerLables);
                plotResults(structNFSysdBError, plotArrayNFsysdBError, plotVerLables);
            }
        } //For noiseMode
    } //LoOption
} // end VerifyNoise






FloatS1D REDDRAGONVerifyNoise::GetSrcENR(FloatS1D freqArray, PinM srcPin)
{
    RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_NOISE_SOURCE;
    IntS port = GetChanFromPinM(srcPin);
    FloatS1D enrArray(freqArray.GetSize(), 0);

    for (int index = 0; index < freqArray.GetSize(); ++index)
    {
        double *dsaCF = pREDDRAGONCalObj->Get(factorTypeS, port, 0, 0, 0, 0, 0, 0, 0, freqArray[index]);
        if (dsaCF)
            enrArray[index] = pow(10, dsaCF[0] / 10);   //Calfile END(dB). Need to change to Linear
    }
    return enrArray;
} //GetSrcENR






FloatS1D REDDRAGONVerifyNoise::GetLoadBoardLoss(FloatS1D frequencyArray, PinM srcPin, PinM msrPin)
{
    FloatS1D LBLossArray(frequencyArray.GetSize(), 1);
    if (!using_sim)
    {
        for (int freqIndex = 0; freqIndex < frequencyArray.GetSize(); freqIndex++)
        {
            FloatM rfFreq(1);
            FloatM1D LB_NoiseCalFactors(13, 0);
            FloatM1D LBSimData(13, 0);
            rfFreq = frequencyArray[freqIndex];
            RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, rfFreq, LB_NoiseCalFactors, LBSimData);
            LBLossArray[freqIndex] = pow(LB_NoiseCalFactors[SITE_1][4], 2) + pow(LB_NoiseCalFactors[SITE_1][5], 2);

            REDDRAGON_TRACE_COUT  << "LB Loss. Frequency: " << rfFreq << "\tLB Loss(dB): " <<   LBLossArray[freqIndex] <<  endl;
        }
    }
    return LBLossArray;
}


FloatS1D REDDRAGONVerifyNoise::GetReceiveFSys(FloatS1D freqArray, PinM msrPin, int LOMode,int noiseMode)
{
    FloatS1D receiverFsys(freqArray.GetSize(), 12);
    double  *MeasureCalfactors;
    if (!using_sim)
    {
        for (int freqIndex = 0; freqIndex < freqArray.GetSize(); freqIndex++)
        {
            RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_NOISE_MEASURE;
            IntS msrPortNum = GetChanFromPinM(msrPin);
            REDDRAGON_TRACE_COUT  << "Receive Port. Get NFSys Cal Factors." << endl;

            int noiseModeKey = noiseMode * 2 + LOMode + 1; 
            if (REDDRAGONBase::IsDIGHB)
            {
              MeasureCalfactors = pREDDRAGONCalObj->Get(factorTypeS, msrPortNum, LOMode + 1, 0, 0, 0, 0, 0, 0, freqArray[freqIndex]);
            }
            else 
            {
              MeasureCalfactors = pREDDRAGONCalObj->Get(factorTypeS, msrPortNum, noiseModeKey, 0, 0, 0, 0, 0, 0, freqArray[freqIndex]);
            }
            receiverFsys[freqIndex] = MeasureCalfactors[3];
            REDDRAGON_TRACE_COUT  << "Receive Port Fsys. Frequency: " << freqArray[freqIndex] << "\tNFsys(dB): " << receiverFsys[freqIndex] << endl;
        }
    }
    return receiverFsys;
}


void REDDRAGONVerifyNoise::InitalizeMsrPlotData(FloatS1D FrequencyList)
{

    REDDRAGON_TRACE_COUT  << "Entering InitalisePlotData" << endl;

    if(FrequencyList.GetSize() == 0) return;
    
    StringS testerName = getenv("LTX_TESTER");
    plotVerLables[0] = "Frequency";

    structNoiseCold.xLabel = "Frequency";
    structNoiseCold.yLabel = "dBm";
    structNoiseCold.name = testerName + ".Rec Cold Noise.";
    plotArrayRxCold[0] = FrequencyList;

    structNoiseHot.xLabel = "Frequency";
    structNoiseHot.name = testerName + ".Rec Hot Noise.";
    structNoiseHot.yLabel = "dBm";
    plotArrayRxHot[0] = FrequencyList;

    structYcal.xLabel = "Frequency";
    structYcal.name = testerName + ".Rec RxYcal.";
    structYcal.yLabel = "";   //dimensionless
    plotArrayYCal[0] = FrequencyList;

    structNFSysdB.xLabel = "Frequency";
    structNFSysdB.name = testerName + ".Rec NFsys.";
    structNFSysdB.yLabel = "dB";
    plotArrayNFsysdB[0] = FrequencyList;

    structNFSysdBError.xLabel = "Frequency";
    structNFSysdBError.name = testerName + ".Rec NFsys Error.";
    structNFSysdBError.yLabel = "dB";
    plotArrayNFsysdBError[0] = FrequencyList;

} //InitalizeMsrPlotData

UDSTASK_CLASS(REDDRAGONVerifyNoise)



