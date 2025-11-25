// Copyright (C) Cohu Corporation 2023
//               All Rights Reserved
// Author: HV
// Date: June 2023
// File: RFMUXCalNoise.h
// Description: RFMUX DCV source file

#include "RFMUXCalNoise.h"
using namespace DCV;
using namespace RFMUX;  // RFMUX idriver Namespace
using namespace REDDRAGON;

//TODO: Move to correct Location
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NOISE MEASURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
static const double RFMUX_NOISE_MEASURE_LEVEL =  -100;
const unsigned short RFMUX_NOISE_SETUPS =  4;


void RFMUXCalNoise::InitParams()
{
    RFMUX_TRACE("RFMUXCalNoise::InitParams", "ENTER")
    AddCharParameter("NOISE_CAL_PLOT", "Plot Cal Factors", BoolS(false));
    AddCharParameter("NOISE_CAL_RECEIVE", "Run Noise Receive Cal", BoolS(true));
    AddCharParameter("NOISE_CAL_SOURCE", "Run Noise Source Cal", BoolS(true));
    RFMUX_TRACE("RFMUXCalNoise::InitParams", "EXIT")
}

void RFMUXCalNoise::TaskSetup()
{
    RFMUX_TRACE("RFMUXCalNoise::TaskSetup", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalNoise::TaskSetup", "EXIT");
        return;
    }
    // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_BOOL( NOISE_CAL_PLOT, false)
    GET_CHAR_PARAM_BOOL( NOISE_CAL_RECEIVE, true)
    GET_CHAR_PARAM_BOOL( NOISE_CAL_SOURCE, true)

    RFMUX_TRACE("TaskPass",  TaskPass)

    RFMUX_TRACE("RFMUXCalNoise::TaskSetup", "EXIT")
}

void RFMUXCalNoise::DCVTaskExecute()
{
    RFMUX_TRACE("RFMUXCalNoise::DCVTaskExecute",  "ENTER") 

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalNoise::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
 pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);

    //Get The Cal Object
    PortFreqStructList = *pRFMUXCalObj->GetPortList(RF_SOURCE_NOISE, RF_AUTOCAL_NOISE_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &RFMUXFunctions::MapFFFRemoveNonRFMUXPorts);//TODO: Different from reddragon
    RF.Initialize();
    IF_TESTER TIME.Wait(0.05);

    if (NOISE_CAL_RECEIVE)
    {
        CalNoiseRecieve();
    }

    RF.Initialize();
    IF_TESTER TIME.Wait(0.05);

    if (NOISE_CAL_SOURCE)
    {
        CalNoiseSource();
    }

    // restore cal mode
    pRFMUXCalObj->LoadEngineeringCalMode(PreviousCalMode);

    // mark task end time
    EndTaskTimeTrace();
    RFMUX_TRACE("RFMUXCalNoise::DCVTaskExecute",  "EXIT")
    return;
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXCalNoise::TaskCleanup(bool /*is_reset*/)
{
    RFMUX_TRACE("RFMUXCalNoise::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    // restore cal mode
    pRFMUXCalObj->LoadEngineeringCalMode(PreviousCalMode);

    RFMUX_TRACE("RFMUXCalNoise::TaskCleanup", "EXIT")
}
// Used to update Char parameters
void RFMUXCalNoise::UpdateCharParams()
{
    RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::UpdateCharParams", "EXIT")
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//
//                          RFMUX Noise Receive Calibration
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUXCalNoise::CalNoiseRecieve()
{
    // Use generic datalogger
    StringS rfTitle = "RFMUXCalNoise";
    pDatalogger->DLogTestTitle(rfTitle);
    pDatalogger->useRegistry(localRegistry);

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    IntS freqArraySize =0;
    FloatS1D freqArray;
    for (PortFrequencyListIterator = PortFreqStructList.begin(); PortFrequencyListIterator != PortFreqStructList.end(); ++PortFrequencyListIterator)
    {
      if (freqArraySize < (*PortFrequencyListIterator).FrequencyList.GetSize())
      {  
         freqArraySize = (*PortFrequencyListIterator).FrequencyList.GetSize();
         freqArray = (*PortFrequencyListIterator).FrequencyList[SITE_1];
      }
    }

    if (DCVTrace)
        cout << "Num Freqs: " << freqArraySize << endl;
        
    if (freqArraySize == 0)
        NOISE_CAL_PLOT = false;
    
    // if more than 2 PORTEXP modules installed, then it's a dual base brick config
    UnsignedS numBaseBricks = RFDIAG.GetNumModules(RF_BRICK_1) > 2? 2 : 1; 
    UnsignedS numPorts = numBaseBricks * 16;

    int numPlots = numPorts + 2 + 1; //+High and low limits +1 for offset
    plotLables.Resize(numPlots);

    plotArrayCold.Resize(numPlots, freqArraySize);
    plotArrayHot.Resize(numPlots, freqArraySize);
    plotArrayRxYCal.Resize(numPlots, freqArraySize);
    plotArrayNFsys.Resize(numPlots, freqArraySize);
    plotArrayGBW.Resize(numPlots, freqArraySize);


    //Declare Arrays for holding data
    FloatS1D LBCold(freqArraySize, 1e-12);
    FloatS1D LBHot(freqArraySize, 10e-12);
    FloatS1D NFSysdB(freqArraySize, 12);
    FloatS1D LBEnr(freqArraySize, 30.0);
    FloatS1D RxYCal(freqArraySize, 10);
    FloatS1D GainBw(freqArraySize, 1e-12);

    for (int LOMode = 0; LOMode <= 1; ++LOMode)
    {
        for (int noiseMode = 0; noiseMode < RFMUX_NOISE_SETUPS; ++noiseMode)
        {
            //Only do Low Side LO for original mode 0
           //if ((noiseMode > 0) && (LOMode > 0)) continue; 
            if ((RFMUXBase::IsDIGHB) && (noiseMode > 0))
            {
              RFMUX_TRACE_COUT << "Skipping Bandwidth 2, 3, 4 for DIGHB testers." << endl;
              continue;
            }
           

            StringS LOString = "HighSideLO";
            if (LOMode == 1)  LOString = "LowSideLO";
            StringS noiseModeString = ".NoiseBW" + CONV.IntToString(noiseMode+1);

            InitalizeMsrPlotData(freqArray);
            structRxNoiseCold.name = structRxNoiseCold.name + LOString + "_" + noiseModeString;
            structRxNoiseHot.name = structRxNoiseHot.name + LOString + "_" + noiseModeString;
            structRxYcal.name = structRxYcal.name + LOString + "_" + noiseModeString;
            structNFSys.name = structNFSys.name + LOString + "_" + noiseModeString;
            structGBW.name = structGBW.name + LOString + "_" + noiseModeString;

            UnsignedS pinIndex = 1;
            for (PortFrequencyListIterator = PortFreqStructList.begin(); PortFrequencyListIterator != PortFreqStructList.end(); ++PortFrequencyListIterator)
            {
                PinML msrPin = (*PortFrequencyListIterator).Ports[0];
                PinML srcPin = (*PortFrequencyListIterator).PairedPort[0];

                if (DCVTrace)
                    std::cout << "Pin Loop. Pin: " <<  msrPin[0] << endl;
                int port = GetChanFromPinM(msrPin[0]);

                plotLables[pinIndex] = StringS(msrPin[0].GetName()).Erase(0, 8);

                //Only run selected Ports
                if(!RFMUXBase::isPortSelected(port)){
                    cout << "Measure port " << port << " not selected, skipping." << endl;
                    continue;
                }


                if (DCVTrace)
                    std::cout << "In Pin Loop.Frequency array: " <<  freqArray << endl;

                LBEnr = GetLoadBoardENRs(msrPin[0], freqArray);

                //Define Setup
                if (DCVTrace)
                    std::cout << "Define Setup." << endl;


                RF.SetTimeout(1);
                RF.DefineSetup("MeasureNoiseSetupSource", srcPin, RF_SOURCE_NOISE);
                RF.ResolveSetup("MeasureNoiseSetupSource");
                RF.SelectSetup("MeasureNoiseSetupSource");

                RF.DefineSetup("MeasureNoiseSetupMeasure", msrPin, RF_MEASURE);
                RF.ResolveSetup("MeasureNoiseSetupMeasure");
                RF.SelectSetup("MeasureNoiseSetupMeasure");

                //------------------------------------------------------------------------------------------
                //------------------------------   Cold Measurement  ---------------------------------------
                //------------------------------------------------------------------------------------------
                if (DCVTrace)
                    std::cout << "Starting LB Noise Off." << endl;
                IF_TESTER RF.ConnectAutoCalLoadBoard(msrPin, RF_AUTOCAL_NOISE_SOURCE);
                IF_TESTER RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_OFF);
                FloatS dutGain = 1;
                IF_TESTER TIME.Wait(1.0);
                for (int freqIndex = 0; freqIndex < freqArray.GetSize();  ++freqIndex)
                {
                    UnsignedS numofAverages = 64;
                    if ((freqArray[freqIndex] >6e9) && (noiseMode<2))
                        numofAverages = 128;

                    FloatM1D noise(5, 0);
                    FloatM1D noiseSim(5, 0);
                    RF.SetMeasureNoiseTermination(msrPin, freqArray[freqIndex], srcPin, dutGain, numofAverages, RF_LO_MODE(LOMode), RF_NOISE_BW(noiseMode));
                    RF.Prepare();
                    RF.StartMeasure(msrPin);
                    IF_TESTER RF.Wait(msrPin);
                    RF.ReadNoise(msrPin[0], noise, noiseSim);
                    LBCold[freqIndex] = noise[SITE_1][3];
                    if (DCVTrace)
                        cout << "Receive Cold Noise: " << LBCold[freqIndex] << endl;
                }

                //------------------------------------------------------------------------------------------
                //------------------------------   Hot Measurement   ---------------------------------------
                //------------------------------------------------------------------------------------------
                if (DCVTrace)
                    std::cout << "Starting LB Noise On." << endl;
                IF_TESTER RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_ON);
                IF_TESTER TIME.Wait(1.0); //Let the noise Source Warm Up
                for (IntS freqIndex = 0; freqIndex < freqArray.GetSize();  ++freqIndex)
                {
                    UnsignedS numofAverages = 64;
                    if ((freqArray[freqIndex] >6e9) || (noiseMode<2))
                        numofAverages = 128;

                    FloatM1D noise(5, 0);
                    FloatM1D noiseSim(5, 0);
                    noiseSim[SITE_1][0] = 10.0;
                    noiseSim[SITE_1][1] = 10.0;
                    noiseSim[SITE_1][2] = 10.0;
                    noiseSim[SITE_1][3] = 1.0e-8;
                    noiseSim[SITE_1][4] = 1.0e-7;
                    FloatS dutGain = 1;
                    RF.SetMeasureNoiseTermination(msrPin, freqArray[freqIndex], srcPin, dutGain, numofAverages, RF_LO_MODE(LOMode), RF_NOISE_BW(noiseMode));
                    RF.Prepare();
                    RF.StartMeasure(msrPin);
                    IF_TESTER RF.Wait(msrPin);
                    RF.ReadNoise(msrPin[0], noise, noiseSim);
                    LBHot[freqIndex] = noise[SITE_1][3];

                    if (DCVTrace)
                        cout << "Receive Hot Noise: " << LBHot[freqIndex] << endl;

                }
                IF_TESTER RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_OFF);

                //------------------------------------------------------------------------------------------
                //--------------------------      Calculations And Dlog        -----------------------------
                //------------------------------------------------------------------------------------------
                FloatS Fsys(1e-10);

                if (DCVTrace)
                    std::cout << "Starting Calculations and Dlog." << endl;
                for (int freqIndex = 0; freqIndex < freqArray.GetSize(); freqIndex++)
                {
                    RFMUX_TRACE_COUT << "freqArray [" << freqIndex << "]=" << freqArray[freqIndex] << endl;
                    RFMUX_TRACE_COUT << "LBHot [" << freqIndex << "]=" << LBHot[freqIndex] << endl;
                    RFMUX_TRACE_COUT << "LBCold[" << freqIndex << "]=" << LBCold[freqIndex] << endl;

                    //------------------------------       Calculations      -----------------------------------
                    RxYCal[freqIndex] = LBHot[freqIndex] / LBCold[freqIndex];
                    RFMUX_TRACE_COUT << "RxYCal[" << freqIndex << "]=" << RxYCal[freqIndex] << endl;

                    if (RxYCal[freqIndex] > 1)
                        Fsys  = LBEnr[freqIndex] / (RxYCal[freqIndex] - 1.0);
                    RFMUX_TRACE_COUT << "Fsys=" << Fsys << endl;


                    IF_TESTER NFSysdB[freqIndex] = 10 * MATH.Log(Fsys);
                    RFMUX_TRACE_COUT << "NFSysdB[" << freqIndex << "]=" << NFSysdB[freqIndex] << endl;

                    FloatS Te = 290.0 * (Fsys - 1.0);
                    FloatS Tsys = 290 + Te;
                    GainBw[freqIndex] = LBCold[freqIndex] / Tsys;
                    RFMUX_TRACE_COUT << "GainBw[" << freqIndex << "]=" << GainBw[freqIndex] << endl;

                    //------------------------------     Dlog Measurement    -----------------------------------
                    BoolS rtnBool;
                    FloatS ExTarget, LoTarget, HiTarget;
                    FloatS limitLow, limitTarget, limitHigh;
                    StringS commentString;
                    IntS testID;
                    int numDigits = 3;
                    StringS ColdNoiseLimitString = "NoiseCold_Mode" + CONV.IntToString(noiseMode+1) + "_" + LOString;
                    StringS HotNoiseLimitString = "NoiseHot_Mode" + CONV.IntToString(noiseMode+1) + "_" + LOString;
                    StringS NFSysdBLimitString = "RX_NFSys_AllModes";

                   
                     
                    testID  =  1000000 * (noiseMode +1)+ 100000 *(LOMode+1) + 10000  + int(freqArray[freqIndex] / 1e6);
                    rtnBool = GetPWLTaskLimits(ColdNoiseLimitString, freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    plotArrayCold[numPlots - 2][freqIndex] = limitLow;
                    plotArrayCold[numPlots - 1][freqIndex] = limitHigh;
                    IO.Print(commentString, "Receive Cold Noise. Msr Pin %s. %s. %s. Freq %.3eHz", StringS(msrPin[0].GetName()).Erase(0,8), LOString, noiseModeString,  FloatS(freqArray[freqIndex]));
                    FloatS lbCold = IS_TESTER ? 10 * MATH.Log(LBCold[freqIndex]) : double(limitTarget);
                    DlogBool &= pDatalogger->DLog(testID, msrPin[0], lbCold, limitTarget,  limitLow, limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, numDigits);

                    testID  =  1000000 * (noiseMode +1)+ 100000*(LOMode+1) + 20000  + int(freqArray[freqIndex] / 1e6);
                    rtnBool = GetPWLTaskLimits(HotNoiseLimitString, freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    plotArrayHot[numPlots - 2][freqIndex] = limitLow;
                    plotArrayHot[numPlots - 1][freqIndex] = limitHigh;
                    IO.Print(commentString, "Receive Hot Noise. Msr Pin %s. %s. %s. Freq %.3eHz", StringS(msrPin[0].GetName()).Erase(0,8), LOString, noiseModeString, FloatS(freqArray[freqIndex]));
                    FloatS lbHot = IS_TESTER ? 10 * MATH.Log(LBHot[freqIndex]) : double(limitTarget);
                    DlogBool &= pDatalogger->DLog(testID, msrPin[0], lbHot, limitTarget,  limitLow, limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, numDigits);

                    testID  =  1000000 * (noiseMode +1)+ 100000*(LOMode+1) + 30000  + int(freqArray[freqIndex] / 1e6);
                    rtnBool = GetPWLTaskLimits("RX_YCal", freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    plotArrayRxYCal[numPlots - 2][freqIndex] = limitLow;
                    plotArrayRxYCal[numPlots - 1][freqIndex] = limitHigh;
                    IO.Print(commentString, "Receive RxYCal. Msr Pin %s. %s. %s. Freq %.3eHz", StringS(msrPin[0].GetName()).Erase(0,8), LOString, noiseModeString, FloatS(freqArray[freqIndex]));
                    FloatS rxYCal = IS_TESTER ? RxYCal[freqIndex] : double(limitTarget);
                    DlogBool &= pDatalogger->DLog(testID, msrPin[0],  rxYCal,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_NONE,  commentString, numDigits);

                    testID  = 1000000 * (noiseMode +1)+ 100000*(LOMode+1) + 40000  + int(freqArray[freqIndex] / 1e6);
                    rtnBool = GetPWLTaskLimits(NFSysdBLimitString, freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    plotArrayNFsys[numPlots - 2][freqIndex] = limitLow;
                    plotArrayNFsys[numPlots - 1][freqIndex] = limitHigh;    //From SVM
                    IO.Print(commentString, "Receive NFSys. Msr Pin %s. %s. %s. Freq %.3eHz", StringS(msrPin[0].GetName()).Erase(0,8), LOString, noiseModeString, FloatS(freqArray[freqIndex]));
                    FloatS nfSysdB = IS_TESTER ? NFSysdB[freqIndex] : double(limitTarget);
                    DlogBool &= pDatalogger->DLog(testID, msrPin[0],  nfSysdB,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_DB,  commentString, numDigits);

                    testID  = 1000000 * (noiseMode +1)+ 100000*(LOMode+1) + 50000 + int(freqArray[freqIndex] / 1e6);
                    rtnBool = GetPWLTaskLimits("GainBW", freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    plotArrayGBW[numPlots - 2][freqIndex] =  0; //limitLow;
                    plotArrayGBW[numPlots - 1][freqIndex] =  0; //limitHigh;
                    IO.Print(commentString, "Receive GBW. Msr Pin %s. %s. %s. Freq %.3eHz", StringS(msrPin[0].GetName()).Erase(0,8), LOString, noiseModeString, FloatS(freqArray[freqIndex]));
                    FloatS gainBw = IS_TESTER ? GainBw[freqIndex] : double(limitTarget);
                    DlogBool &= pDatalogger->DLog(testID, msrPin[0],  gainBw,  limitTarget,  TR_NO_FLOAT, 1, DLOG_SCALE_PICO,  DLOG_UNIT_HZ,  commentString, numDigits);

                    pDatalogger->DLogTestMessage(0, "\n");

                    //------------------------------------------------------------------------------------------
                    //-------------------------------   Set Cal Factors ----------------------------------------
                    //------------------------------------------------------------------------------------------

                    int msrPortNum = GetChanFromPinM(msrPin[0]);
                    double rfFreq = freqArray[freqIndex];
                    RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_NOISE_MEASURE;


                    double CalFactorArray[4];
                    CalFactorArray[0] = LBCold[freqIndex];
                    CalFactorArray[1] = GainBw[freqIndex];
                    CalFactorArray[2] = RxYCal[freqIndex];
                    CalFactorArray[3] = NFSysdB[freqIndex];
                    int noiseModeKey = noiseMode * 2 + LOMode + 1;
                    if (DCVTrace)
                    {
                        cout << "Saving cal Data. Measure port number: " << msrPortNum <<"\tKey: "<<noiseModeKey    <<"\tFrequncy: " << rfFreq  << endl;
                        cout << "Cold Noise: " <<    CalFactorArray[0] <<  endl;
                        cout << "GBW: " <<   CalFactorArray[1] <<  endl;
                        cout << "RxYCal: " <<   CalFactorArray[2] <<  endl;
                        cout << "NFsys: " <<   CalFactorArray[3] <<  endl;
                    }

                    

                    pRFMUXCalObj->Set(factorTypeS, msrPortNum, noiseModeKey, 0, 0, 0, 0, 0, 0, rfFreq, CalFactorArray);

                    if (NOISE_CAL_PLOT == true)
                    {
                        plotArrayCold[pinIndex] = 10 * MATH.Log(LBCold);
                        plotArrayHot[pinIndex] = 10 * MATH.Log(LBHot);
                        plotArrayRxYCal[pinIndex] = RxYCal;
                        plotArrayNFsys[pinIndex] = NFSysdB;
                        plotArrayGBW[pinIndex] = GainBw;
                    } //If Plot Data
                } //For freq index
                ++pinIndex;
                RF.Terminate(srcPin);
                RF.Terminate(msrPin);
                RF.DeleteSetup("MeasureNoiseSetupSource");
                RF.DeleteSetup("MeasureNoiseSetupMeasure");
            } //For Pin index

            if (NOISE_CAL_PLOT == true)
            {
                plotLables[plotLables.GetSize() - 2] = "Low Limit";
                plotLables[plotLables.GetSize() - 1] = "High Limit";
                plotResults(structRxNoiseCold, plotArrayCold, plotLables);
                plotResults(structRxNoiseHot, plotArrayHot, plotLables);
                plotResults(structRxYcal, plotArrayRxYCal, plotLables);
                plotResults(structNFSys, plotArrayNFsys, plotLables);
                plotResults(structGBW, plotArrayGBW, plotLables);
            }
        } //For noise mode
    } //For LOMode
} // end CalNoiseRecieve





void RFMUXCalNoise::CalNoiseSource()
{
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    PortFreqStructList = *pRFMUXCalObj->GetPortList(RF_SOURCE_NOISE, RF_AUTOCAL_NOISE_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &RFMUXFunctions::MapFFFRemoveNonRFMUXPorts);
    IntS freqArraySize =0;
    FloatS1D freqArray;
    for (PortFrequencyListIterator = PortFreqStructList.begin(); PortFrequencyListIterator != PortFreqStructList.end(); ++PortFrequencyListIterator)
    {
      if (freqArraySize < (*PortFrequencyListIterator).FrequencyList.GetSize())
      {  
        freqArraySize = (*PortFrequencyListIterator).FrequencyList.GetSize();
        freqArray = (*PortFrequencyListIterator).FrequencyList[SITE_1];
      }
    }

    if (DCVTrace)
        cout << "Num Freqs: " << freqArraySize << endl;
    if (freqArraySize == 0)
        NOISE_CAL_PLOT = false;

    // if more than 2 PORTEXP modules installed, then it's a dual base brick config
    UnsignedS numBaseBricks = RFDIAG.GetNumModules(RF_BRICK_1) > 2? 2 : 1;
    UnsignedS numPorts = numBaseBricks * 16;

    int numPlots = numPorts + 2 + 1; //+High and low limits +1 for offset
    plotLables.Resize(numPlots);

    plotArraySrcCold.Resize(numPlots, freqArraySize);
    plotArraySrcHot.Resize(numPlots, freqArraySize);
    plotArraySrcEnr.Resize(numPlots, freqArraySize);
    plotArraySrcPortDSA.Resize(numPlots, freqArraySize);

    InitalizeSrcPlotData(freqArray);

    //Declare Arrays for holding data
    FloatS1D SrcCold(freqArraySize, 1e-12);
    FloatS1D SrcHot(freqArraySize, 10e-12);
    FloatS1D SrcEnr(freqArraySize, 30.0);
    FloatS1D PortDSA(freqArraySize, 31);
    FloatS1D receiverFsys(freqArraySize, 12);
    FloatS1D LBLoss(freqArraySize, 1);

    UnsignedS pinIndex = 1;
    for (PortFrequencyListIterator = PortFreqStructList.begin(); PortFrequencyListIterator != PortFreqStructList.end(); ++PortFrequencyListIterator)
    {
        PinML srcPin = (*PortFrequencyListIterator).Ports[0];
        PinML msrPin =  (*PortFrequencyListIterator).PairedPort[0];

        int port = GetChanFromPinM(msrPin[0]);
        plotLables[pinIndex] =  StringS(srcPin[0].GetName()).Erase(0, 8);
        //Only run selected Ports
        if( !RFMUXBase::isPortSelected(port) ) {
            cout << "Port " << port << " not selected, skipping." << endl;
            continue;
        }

        //Make the loadboard connection
        IF_TESTER RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU);
        IF_TESTER TIME.Wait(0.1); //ALB wait

        RF.DefineSetup("SourceNoiseSourceSetup", srcPin, RF_SOURCE_NOISE);
        RF.ResolveSetup("SourceNoiseSourceSetup");
        RF.SelectSetup("SourceNoiseSourceSetup");

        RF.DefineSetup("SourceNoiseMeasureSetup", msrPin, RF_MEASURE);
        RF.ResolveSetup("SourceNoiseMeasureSetup");
        RF.SelectSetup("SourceNoiseMeasureSetup");

        //------------------------------   Get LB and Receiver Cal Factors  ------------------------
        FloatS1D LBLoss = GetLoadBoardLoss(srcPin[0], msrPin[0], freqArray);
        FloatS1D receiverFsys = GetReceiveFSys(msrPin[0], freqArray, 0, 3); //using High SideLO and Noise Mode 4

        //--------------------------------------   Calibrate  ------------------------------------------
        PortDSA = 15;
        for (int dsaLoop = 0; dsaLoop < 2; ++dsaLoop) //dsaLoop 2
        {

            //------------------------------   Cold Measurement  ---------------------------------------

            for (IntS freqIndex = 0; freqIndex < freqArray.GetSize();  ++freqIndex)
            {
                UnsignedS numofAverages = 64;
                if (freqArray[freqIndex] >6e9)
                   numofAverages = 512;

                //Estimate the DSA level for the first pass
                if (dsaLoop == 0)
                    PortDSA[freqIndex] = -2.23e-9 * freqArray[freqIndex] + 28; //HUssain +3
                
                FloatM1D noise(5, 0), noiseSim(5, 0);

                //Using The User API. We need it to set the correct calfactor so we will set the calfactor. enable the calfactors
                //in the driver and then run the yfactor. Then set back to use Nominals
                RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_NOISE_SOURCE;
                int srcPortNum = GetChanFromPinM(srcPin[0]);
                double calArray[2];
                calArray[0] = 0;
                calArray[1] = PortDSA[freqIndex];
                pRFMUXCalObj->Set(factorTypeS, srcPortNum, 0, 0, 0, 0, 0, 0, 0,  freqArray[freqIndex], calArray);
                RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
                RF.SetSourceNoise(srcPin, freqArray[freqIndex]);
                RF.SetNoiseSource(srcPin, RF_NOISE_ON);

                RF.SetMeasureNoiseYFactor(msrPin, freqArray[freqIndex], srcPin, numofAverages, RF_HIGH_SIDE_LO, RF_NOISE_BW_4);
                RF.Prepare();
                RF.SetNoiseSource(srcPin, RF_NOISE_ON);
                IF_TESTER TIME.Wait(0.01); // device settling
                RF.StartMeasure(msrPin);
                RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

                RF.Wait(msrPin);
                RF.ReadNoise(msrPin[0], noise, noiseSim);

                SrcCold[freqIndex] = noise[SITE_1][3];
                SrcHot[freqIndex] = noise[SITE_1][4];

                if (DCVTrace)
                    std::cout << "RD Noise Source Cal. Source Noise YFactor. Frequency: " << freqArray[freqIndex] << "\tCold Noise: " << SrcCold[freqIndex] << "\tHot Noise: " <<  SrcHot[freqIndex] << endl;
            }

            //-----------------------------      CALCULATIONS    ---------------------------------------
            for (UnsignedS freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
            {

                // Get Modified System Noise Factor:
                FloatS  Fsys_wALB = LBLoss[freqIndex] * receiverFsys[freqIndex];

                FloatS Yport = SrcHot[freqIndex] / SrcCold[freqIndex];

                FloatS ENRSrcPort = Fsys_wALB * (Yport - 1);
                
                SrcEnr[freqIndex] = 10 * log10(ENRSrcPort + 1.0e-21);

                if (dsaLoop == 0)
                {
                    PortDSA[freqIndex] =  PortDSA[freqIndex] - (15 - SrcEnr[freqIndex]);
                    if (PortDSA[freqIndex] < 0)
                        PortDSA[freqIndex] = 0;
                    if (PortDSA[freqIndex] > 31.75)
                        PortDSA[freqIndex] = 31.75;
                }
            } //For freqIndex
        } //dsaLoop
        
        //-------------------------------------      dLog  and save calfactors  ---------------------------------------
        for (UnsignedS freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
        {
            StringS commentString;
            FloatS ExTarget, LoTarget, HiTarget;
            BoolS rtnBool;
            IntS numDigits = 4;
            FloatS limitTarget, limitLow, limitHigh;
            UnsignedS testID;

            // if more than 2 PORTEXP modules installed, then it's a dual base brick config
            UnsignedS numBaseBricks = RFDIAG.GetNumModules(RF_BRICK_1) > 2? 2 : 1;          
            UnsignedS numPorts = numBaseBricks * 16;

            int numPlots = numPorts + 2 + 1; //+High and low limits +1 for offset
            plotLables.Resize(numPlots);

            plotArraySrcCold.Resize(numPlots, freqArraySize);
            plotArraySrcHot.Resize(numPlots, freqArraySize);
            plotArraySrcEnr.Resize(numPlots, freqArraySize);
            plotArraySrcPortDSA.Resize(numPlots, freqArraySize);

            testID  =  600000 + int(freqArray[freqIndex] / 1e6);
            if (RFMUXBase::IsDIGHB)
              rtnBool = GetPWLTaskLimits("NoiseCold_DIGHB", freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
            else
              rtnBool = GetPWLTaskLimits("NoiseCold", freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
            plotArraySrcCold[numPlots - 2][freqIndex] =  limitLow;
            plotArraySrcCold[numPlots - 1][freqIndex] =  limitHigh;
            IO.Print(commentString, "Noise Cal Source Cold. Src Pin %s.  Msr Pin %s. Freq %.3eHz",  StringS(srcPin[0].GetName()).Erase(0,8), StringS(msrPin[0].GetName()).Erase(0,8), FloatS(freqArray[freqIndex]));
            FloatS src_coldNoise = IS_TESTER ? 10 * MATH.Log(SrcCold[freqIndex]) : double(limitTarget);
            DlogBool &= pDatalogger->DLog(testID, srcPin[0], src_coldNoise, limitTarget,  limitLow, limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, numDigits);


            testID  =  700000 +  int(freqArray[freqIndex] / 1e6);
            if (RFMUXBase::IsDIGHB)
              rtnBool = GetPWLTaskLimits("NoiseHot_DIGHB", freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
            else
              rtnBool = GetPWLTaskLimits("NoiseHot", freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
            plotArraySrcHot[numPlots - 2][freqIndex] = limitLow;
            plotArraySrcHot[numPlots - 1][freqIndex] = limitHigh;
            IO.Print(commentString, "Noise Cal Source Hot. Src Pin %s. Msr Pin %s. Freq %.3eHz", StringS(srcPin[0].GetName()).Erase(0,8), StringS(msrPin[0].GetName()).Erase(0,8), FloatS(freqArray[freqIndex]));
            FloatS src_hotNoise = IS_TESTER ? 10 * MATH.Log(SrcHot[freqIndex]) : double(limitTarget);
            DlogBool &= pDatalogger->DLog(testID, srcPin[0],  src_hotNoise,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, numDigits);


            testID  = 800000 + int(freqArray[freqIndex] / 1e6);
            rtnBool = GetPWLTaskLimits("SrcENRdB", freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
            plotArraySrcEnr[numPlots - 2][freqIndex] = limitLow;
            plotArraySrcEnr[numPlots - 1][freqIndex] = limitHigh;
            FloatS src_enr = IS_TESTER ? SrcEnr[freqIndex] : (double)limitTarget;
            IO.Print(commentString, "Noise Cal Source ENR. Src Pin %s. Msr Pin %s. Freq %.3eHz", StringS(srcPin[0].GetName()).Erase(0,8), StringS(msrPin[0].GetName()).Erase(0,8), FloatS(freqArray[freqIndex]));
            DlogBool &= pDatalogger->DLog(testID, srcPin[0],  src_enr,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits);

            testID  = 900000 +  int(freqArray[freqIndex] / 1e6);
            rtnBool = GetPWLTaskLimits("SrcDSA", freqArray[freqIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
            plotArraySrcPortDSA[numPlots - 2][freqIndex] = limitLow;
            plotArraySrcPortDSA[numPlots - 1][freqIndex] = limitHigh;
            IO.Print(commentString, "Noise Cal Source DUT DSA. Src Pin %s. Msr Pin %s. Freq %.3eHz",  StringS(srcPin[0].GetName()).Erase(0,8), StringS(msrPin[0].GetName()).Erase(0,8), FloatS(freqArray[freqIndex]));
            FloatS portdsa = IS_TESTER ? PortDSA[freqIndex] : (double)limitTarget;
            DlogBool &= pDatalogger->DLog(testID, srcPin[0],  portdsa,  limitTarget, TR_NO_FLOAT, limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits);

            pDatalogger->DLogTestMessage(0, "\n");

            //-------------------------------------   Save the cal Factors      ------------------------
            double calFactorArray[2];
            double rfFreq = freqArray[freqIndex];
            int msrPortNum = GetChanFromPinM(msrPin[0]);
            int srcPortNum = GetChanFromPinM(srcPin[0]);

            calFactorArray[0] = SrcCold[freqIndex];
            calFactorArray[1] = SrcHot[freqIndex];
            RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_NOISE_SOURCE_AND_MEASURE;
            pRFMUXCalObj->Set(factorTypeS, srcPortNum, msrPortNum, 0, 0, 0, 0, 0, 0, rfFreq, calFactorArray);

            factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_NOISE_SOURCE;
            calFactorArray[0] = SrcEnr[freqIndex];
            calFactorArray[1] = PortDSA[freqIndex];
            pRFMUXCalObj->Set(factorTypeS, srcPortNum, 0, 0, 0, 0, 0, 0, 0,  rfFreq, calFactorArray);
        } //For freqIndex


        //Save The data for plotting
        if(NOISE_CAL_PLOT == true)
        {
            plotArraySrcCold[pinIndex] = 10 * MATH.Log(SrcCold);
            plotArraySrcHot[pinIndex] = 10 * MATH.Log(SrcHot);
            plotArraySrcEnr[pinIndex] = SrcEnr;
            plotArraySrcPortDSA[pinIndex] = PortDSA;
        } //If Plot Data
        ++pinIndex;
        RF.SetNoiseSource(srcPin, RF_NOISE_OFF);
        RF.Terminate(srcPin);
        RF.Terminate(msrPin);
        RF.DeleteSetup("SourceNoiseSourceSetup");
        RF.DeleteSetup("SourceNoiseMeasureSetup");
    } //for Pin index

    if(NOISE_CAL_PLOT == true)
    {
        plotLables[plotLables.GetSize() - 2] = "Low Limit";
        plotLables[plotLables.GetSize() - 1] = "High Limit";
        plotResults(structSrcCold, plotArraySrcCold, plotLables);
        plotResults(structSrcHot, plotArraySrcHot, plotLables);
        plotResults(structSrcENR, plotArraySrcEnr, plotLables);
        plotResults(structPortDSA, plotArraySrcPortDSA, plotLables);
    }

} //end Source Noise


FloatS1D RFMUXCalNoise::GetLoadBoardENRs(PinM msrPin, FloatS1D frequencyArray)
{
    FloatS1D LB_ENR_Array(frequencyArray.GetSize(), 38);
    IF_TESTER
    {
        for (int frequencyIndex = 0; frequencyIndex < frequencyArray.GetSize(); frequencyIndex++)
        {
            FloatM rfFreq(1);
            FloatM1D LB_NoiseCalFactors(13, 0);
            FloatM1D LBSimData(13, 0);
            rfFreq = frequencyArray[frequencyIndex];

            RF.ReadAutoCalLoadBoardFactors(msrPin, RF_AUTOCAL_NOISE_SOURCE, rfFreq, LB_NoiseCalFactors, LBSimData);
            FloatS LBLinearENR  = LB_NoiseCalFactors[SITE_1][8];
            FloatS NS_to_MsrPin_loss = LB_NoiseCalFactors[SITE_1][4] * LB_NoiseCalFactors[SITE_1][4] + LB_NoiseCalFactors[SITE_1][5] * LB_NoiseCalFactors[SITE_1][5];

            LB_ENR_Array[frequencyIndex] = LBLinearENR * NS_to_MsrPin_loss;
            if (DCVTrace)
                cout << "LB ENR (Linear) =" << LB_ENR_Array[frequencyIndex] << "\tNS to pin S21 Loss= " << NS_to_MsrPin_loss <<   endl;
        }
    }

    return LB_ENR_Array;
}

FloatS1D RFMUXCalNoise::GetLoadBoardLoss(PinM srcPin, PinM  msrPin, FloatS1D frequencyArray)
{
    FloatS1D LBLossArray(frequencyArray.GetSize(), 1);
    IF_TESTER
    {
        for (int freqIndex = 0; freqIndex < frequencyArray.GetSize(); freqIndex++)
        {
            FloatM rfFreq(1);
            FloatM1D LB_NoiseCalFactors(13, 0);
            FloatM1D LBSimData(13, 0);
            rfFreq = frequencyArray[freqIndex];
            RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, rfFreq, LB_NoiseCalFactors, LBSimData);
            LBLossArray[freqIndex] = 1 /( pow(LB_NoiseCalFactors[SITE_1][4], 2) + pow(LB_NoiseCalFactors[SITE_1][5], 2) );
            if (DCVTrace)
                cout << "LB Loss. Frequency: " << rfFreq << "\tLB Loss: " <<   LBLossArray[freqIndex] <<  endl;
        }
    }
    return LBLossArray;
}


FloatS1D RFMUXCalNoise::GetReceiveFSys(PinM msrPin, FloatS1D freqArray, int LOMode , int noiseMode)
{
    FloatS1D receiverFsys(freqArray.GetSize(), 12);
    double  *MeasureCalfactors;
    IF_TESTER                                      
    {
        for (int freqIndex = 0; freqIndex < freqArray.GetSize(); freqIndex++)
        {
            double currFreq = freqArray[freqIndex];
            RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_NOISE_MEASURE;
            int msrPortNum = GetChanFromPinM(msrPin);
            
            UTL_CAL_OBJECT * pBaseCalObj = (UTL_CAL_OBJECT *)pRFMUXCalObj;
            int noiseModeKey = noiseMode * 2 + LOMode + 1; 
            if (DCVTrace)
                cout << "Receive Port. Get NFSys Cal Factors. Key: " << noiseModeKey << endl;
            if (RFMUXBase::IsDIGHB)
            {
                MeasureCalfactors = pBaseCalObj->Get(factorTypeS, msrPortNum, 1, 0, 0, 0, 0, 0, 0,currFreq);
            }                                                                             
            else //WDSP
            {
                MeasureCalfactors = pBaseCalObj->Get(factorTypeS, msrPortNum, noiseModeKey, 0, 0, 0, 0, 0, 0, currFreq);
            } 
            if (MeasureCalfactors)
                receiverFsys[freqIndex] = pow(10.0, MeasureCalfactors[3] / 10.0); //[3] is NFSys(dB)
            else
            {
                DlogBool &= pDatalogger->DLogFailMessage(RFDIAG.GetBrickSlot((RF_BRICK)1), 0, 0, "FAILED: Get Receive NFSys Cal Factor", "");
                receiverFsys[freqIndex] = 999;
            }

            if (DCVTrace)
                cout << "Receive Port Fsys. Frequency: " << freqArray[freqIndex] << "\tFsys: " << receiverFsys[freqIndex] << endl;
        }
    }
    return receiverFsys;
}


void RFMUXCalNoise::InitalizeMsrPlotData(FloatS1D FrequencyList)
{
    if (DCVTrace)
        cout << "Entering InitalisePlotData" << endl;
    
    if(FrequencyList.GetSize() == 0) return;
    
    StringS testerName = getenv("LTX_TESTER");
    plotLables[0] = "Frequency";

    structRxNoiseCold.xLabel = "Frequency";
    structRxNoiseCold.yLabel = "mW";
    structRxNoiseCold.name = testerName + ".CalReceiverColdNoise.";
    plotArrayCold[0] = FrequencyList;

    structRxNoiseHot.xLabel = "Frequency";
    structRxNoiseHot.name = testerName + ".CalReceiverHotNoise.";
    structRxNoiseHot.yLabel = "mW";
    plotArrayHot[0] = FrequencyList;

    structRxYcal.xLabel = "Frequency";
    structRxYcal.name = testerName + ".CalReceiverRxYcal.";
    structRxYcal.yLabel = "";   //dimensionless
    plotArrayRxYCal[0] = FrequencyList;

    structNFSys.xLabel = "Frequency";
    structNFSys.name = testerName + ".CalReceiverNFsys.";
    structNFSys.yLabel = "dB";
    plotArrayNFsys[0] = FrequencyList;

    structGBW.xLabel = "Frequency";
    structGBW.name = testerName + ".CalReceiverGBW.";
    structGBW.yLabel = "Hz";
    plotArrayGBW[0] = FrequencyList;

} //InitalizeMsrPlotData


void RFMUXCalNoise::InitalizeSrcPlotData(FloatS1D FrequencyList)
{

    if (DCVTrace)
        cout << "Entering InitaliseSrcPlotData" << endl;
    
    if(FrequencyList.GetSize() == 0) return;

    StringS testerName = getenv("LTX_TESTER");
    plotLables[0] = "Frequency";

    structSrcCold.xLabel = "Frequency";
    structSrcCold.yLabel = "dBm";
    structSrcCold.name = testerName + ".CalSourceColdNoise.";
    plotArraySrcCold[0] = FrequencyList;

    structSrcHot.xLabel = "Frequency";
    structSrcHot.name = testerName + ".CalSourceHotNoise.";
    structSrcHot.yLabel = "dBm";
    plotArraySrcHot[0] = FrequencyList;

    structSrcENR.xLabel = "Frequency";
    structSrcENR.name = testerName + ".CalSourceENR.";
    structSrcENR.yLabel = "";   //dimensionless
    plotArraySrcEnr[0] = FrequencyList;

    structPortDSA.xLabel = "Frequency";
    structPortDSA.name = testerName + ".CalSourceDSA.";
    structPortDSA.yLabel = "dB";
    plotArraySrcPortDSA[0] = FrequencyList;


} //InitalizeMsrPlotData


UDSTASK_CLASS(RFMUXCalNoise)

