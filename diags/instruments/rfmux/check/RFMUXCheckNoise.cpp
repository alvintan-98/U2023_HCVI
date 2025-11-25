// Copyright (C) COHU 2023
// All Rights Reserved
// Author: MC
// Date: June 14, 2023
// File: RFMUXCheckNoise.cpp
// Description: RFMUX DCV source file
#include "RFMUXCheckNoise.h"
#include "RFMUXCheckTestIDRegistry.h"    // for localRegistry[]
#include "GNUplotSV.h"                   // for GNUPlotSV
#include "DiagCommonSupport.h"           //For WriteSVArray
#include "DcvDlogControl.h"

using namespace DCV;
using namespace RFMUX;
using namespace REDDRAGON;


namespace
{
    const FloatS maxFreq(8.5e9);
    const FloatS minFreq(10e6);
    FloatS1D freqArray;

    //Char Parameters
    UnsignedS portNumber(0);
    BoolS  plotEnabled;
    BoolS  plotFFT;

    FloatS freqStart;
    FloatS freqStop;
    FloatS freqStep;

    RFLOModeS loMode;
    BoolS  hiSideLO;
    StringS loModeString;
    RFNOISEModeS noiseMode;
    IntS noiseModeInt;

    //Dlog 
    FloatS limitTarget,  limitLow,  limitHigh;
    StringS commentString;
    BoolS  DlogBool;
}//namespace


void RFMUXCheckNoise::InitParams()
{
    AddCharParameter("Port Number",     "0 = All Ports",        UnsignedS(portNumber));
    AddCharParameter("FrequencyStart", "Frequency Start",   FloatS(100e6));
    AddCharParameter("FrequencyStop",  "Frequency Stop",    FloatS(maxFreq));
    AddCharParameter("FrequencyStep",  "Frequency Step",    FloatS(100e6));
    AddCharParameter("PlotEnabled",    "Enable Plots",      BoolS(false));
    AddCharParameter("PlotFFT",    "Enable FFT Plots. Warning, 2 Plots per RF frequency",      BoolS(false));
    AddCharParameter("HiSide LO",      "Use High side LO",  BoolS(true));
    AddCharParameter("Noise Mode",     "Noise Mode(1..4)",  IntS(1));
}

void RFMUXCheckNoise::TaskSetup()
{
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        TaskPass = false;
        return;
    }

    GetCharParameters();

    msrAllPinList  = GetCheckerPinList();
    srcAllPinList  = GetCheckerBuddyPinList();

    RFDIAG.SetRFSystem (RF_SYSTEM_RFMUX);
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    TIME.Wait(InitializeDelay);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
}


void RFMUXCheckNoise::GetCharParameters()
{
    GetCharParameter("Port Number", portNumber);
    UnsignedS numBaseBricks = RFDIAG.GetNumModules(RF_BRICK_1) > 2? 2 : 1;
    UnsignedS numPorts = numBaseBricks * 16;
    if ( (portNumber !=0) && ((portNumber < 33) || (portNumber > 64) || ((portNumber%2 ==0) &&  (numPorts < 32))) )
    {
        cout<<"Invalid Port number"<<endl;
        portNumber = 0;
    }

    GetCharParameter("PlotEnabled", plotEnabled);
    GetCharParameter("PlotFFT", plotFFT);

    //Get the frequency List
    GetCharParameter("FrequencyStart", freqStart);
    GetCharParameter("FrequencyStop", freqStop);
    GetCharParameter("FrequencyStep", freqStep);
    GetCharParameter("HiSide LO", hiSideLO);
    GetCharParameter("Noise Mode", noiseModeInt);


    if (hiSideLO)
    {
        loMode  = RF_HIGH_SIDE_LO;
        loModeString = "High Side LO";
    }
    else
    {
        loMode  = RF_LOW_SIDE_LO;
        loModeString = "Low Side LO";
    }

    if ((noiseModeInt <1) || (noiseModeInt > 4))
        noiseModeInt = 1;
    else
        noiseMode = RFNOISEModeS(noiseModeInt-1);
    
    if (freqStep < 1e6)
        freqStep = 1e6;

    if (freqStart < minFreq)
        freqStart = minFreq;
    if (freqStop > maxFreq)
       freqStop = maxFreq;
    freqArray.Resize(int(((freqStop-freqStart)/freqStep) +1));
    int freqIndex = 0;
    for (FloatS freq = freqStart; freq <= freqStop; freq += freqStep, ++freqIndex)
        freqArray[freqIndex] = freq;
    freqArray.Resize(freqIndex);


}//GetCharParameters()


void RFMUXCheckNoise::DCVTaskExecute()
{
    StringS rfTitle = "RFMUXCheckNoise";
    pDatalogger->useRegistry(RFMUXCheckRegistry);
    pDatalogger->DLogTestTitle(rfTitle);
    CheckNoise();
}//DCVTaskExecute()


void RFMUXCheckNoise::TaskCleanup(bool /*is_reset*/)
{
    RF.Initialize();
    TIME.Wait(InitializeDelay);
}//TaskCleanup

void RFMUXCheckNoise::UpdateCharParams()
{
    GetCharParameters();
}//UpdateCharParams

void RFMUXCheckNoise::CheckNoise ()
{
    int numPlots = msrAllPinList.GetNumPins() + 2 + 1;

    if (portNumber!=0)  //Single port selected.
        numPlots = 1 + 2 + 1;

    FloatS2D ColdS2D(numPlots, freqArray.GetSize() );
    StringS1D ColdLables(numPlots);
    ColdLables[0] ="Freq";
    ColdLables[1] ="High Limit";
    ColdLables[2] ="Low Limit";

    FloatS2D  HotS2D(numPlots, freqArray.GetSize() );;
    StringS1D HotLables(ColdLables);
    FloatS2D  RxYCalS2D(numPlots, freqArray.GetSize(), 0);
    StringS1D RxYCalLables( ColdLables);
    FloatS2D  NFSysdBS2D(numPlots, freqArray.GetSize() ,0);
    StringS1D NFSysdBLables( ColdLables);
    FloatS2D  NoiseGBWS2D(numPlots, freqArray.GetSize(), 0);
    StringS1D NoiseGBWlLables( ColdLables);

    FloatM1D noise(5, 0);
    FloatM1D noiseSim(5, 0);
    int averages = 32;
    FloatS dutGain = 1;

    int plotIndex = 0;
    for (int pinIndex = 0; pinIndex < msrAllPinList.GetNumPins(); ++pinIndex)
    {
        if((portNumber != 0) &&  (portNumber != RF_PORT(GetChanFromPinM(msrAllPinList[pinIndex])))) continue;   //Single Port?

        RF.DefineSetup("Noise_Setup", srcAllPinList[pinIndex], RF_SOURCE_NOISE);
        RF.DefineSetup("Noise_Setup", msrAllPinList[pinIndex], RF_MEASURE);
        RF.ResolveSetup("Noise_Setup");
        RF.SelectSetup("Noise_Setup");
        RF.ConnectAutoCalLoadBoard(msrAllPinList[pinIndex], RF_AUTOCAL_NOISE_SOURCE);
        RF.SetAutoCalLoadBoardNoiseSource (RF_NOISE_OFF);
        TIME.Wait(0.02);
        //Cold Noise
        for (int freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
        {
            RF.SetMeasureNoiseTermination(msrAllPinList[pinIndex], freqArray[freqIndex], srcAllPinList[pinIndex], dutGain, averages, loMode, noiseMode);
            RF.Prepare();
            RF.StartMeasure(msrAllPinList[pinIndex]);
            RF.Wait(msrAllPinList[pinIndex]);
            RF.ReadNoise(msrAllPinList[pinIndex], noise, noiseSim);
            ColdS2D[plotIndex + 3][freqIndex] =noise[SITE_1][3];
            
            if (plotFFT)
                PlotFFT_TimeDomain(msrAllPinList[pinIndex], noiseMode, loMode, freqArray[freqIndex]);
        } //freq

        //Hot Noise
        RF.SetAutoCalLoadBoardNoiseSource (RF_NOISE_ON);
        TIME.Wait(0.02);
        for (int freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
        {
            RF.SetMeasureNoiseTermination(msrAllPinList[pinIndex], freqArray[freqIndex], srcAllPinList[pinIndex], dutGain, averages, loMode, noiseMode);
            RF.Prepare(); 
            RF.StartMeasure(msrAllPinList[pinIndex]);
            RF.Wait(msrAllPinList[pinIndex]);
            RF.ReadNoise(msrAllPinList[pinIndex], noise, noiseSim);
            HotS2D[plotIndex + 3][freqIndex] =noise[SITE_1][3]; //10 * MATH.Log(noise[SITE_1][3]);
        } //freq


        //Calculations
        for (int freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
        {
            FloatS Fsys(1);
            FloatS LBEnr(GetLoadBoardENR(msrAllPinList[pinIndex], freqArray[freqIndex]));
            RxYCalS2D[plotIndex + 3][freqIndex] = HotS2D[plotIndex + 3][freqIndex] / ColdS2D[plotIndex + 3][freqIndex];     //RxYCal
            if (RxYCalS2D[plotIndex + 3][freqIndex] > 1)
                Fsys  = LBEnr / (RxYCalS2D[plotIndex + 3][freqIndex] - 1.0);
            NFSysdBS2D[plotIndex + 3][freqIndex] = 10 * MATH.Log(Fsys);        //NFSysdB
            FloatS Te = 290.0 * (Fsys - 1.0);
            FloatS Tsys = 290 + Te;
            NoiseGBWS2D[plotIndex + 3][freqIndex] = ColdS2D[plotIndex + 3][freqIndex] / Tsys;    //GBW
        }//For Freq

        //Dlog
        for (int freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
        {
            ColdS2D[plotIndex + 3][freqIndex] = 10 * MATH.Log(ColdS2D[plotIndex + 3][freqIndex] );
            HotS2D[plotIndex + 3][freqIndex]  = 10 * MATH.Log(HotS2D[plotIndex + 3][freqIndex] );

            UnsignedS testID =  55000000  + int(freqArray[freqIndex] / 1e6);
            GetPWLTaskLimits( "NoiseCold" + CONV.IntToString(int(noiseMode) +1), freqArray[freqIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
            commentString = "Noise Cold. Measure Port: " + StringS(msrAllPinList[pinIndex].GetName()).Erase(0,8) + ". Freq: " +  CONV.FloatToString(freqArray[freqIndex]/1e6)  +  "MHz";
            TaskPass &= pDatalogger->DLog(testID, msrAllPinList[pinIndex],  ColdS2D[plotIndex + 3][freqIndex],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, 3);  
            ColdLables[plotIndex + 3] = StringS(msrAllPinList[pinIndex].GetName()).Erase(0,8);
            ColdS2D[0][freqIndex] = freqArray[freqIndex];
            ColdS2D[1][freqIndex] = limitHigh;
            ColdS2D[2][freqIndex] = limitLow;
                

            testID =  56000000  + int(freqArray[freqIndex] / 1e6);
            GetPWLTaskLimits("NoiseHot" + CONV.IntToString(int(noiseMode) +1), freqArray[freqIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
            commentString = "Noise Hot. Measure Port: " + StringS(msrAllPinList[pinIndex].GetName()).Erase(0,8) + ". Freq: " +  CONV.FloatToString(freqArray[freqIndex]/1e6)  +  "MHz";
            TaskPass &= pDatalogger->DLog(testID, msrAllPinList[pinIndex],   HotS2D[plotIndex + 3][freqIndex],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, 3);
            HotLables[plotIndex + 3] = StringS(msrAllPinList[pinIndex].GetName()).Erase(0,8);
            HotS2D[0][freqIndex] = freqArray[freqIndex];
            HotS2D[1][freqIndex] = limitHigh;
            HotS2D[2][freqIndex] = limitLow;


            DcvDlogControl::SetStdfEnable(false);
            testID =  57000000  + int(freqArray[freqIndex] / 1e6);
            GetPWLTaskLimits("RxYCal", freqArray[freqIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
            commentString = "RxyCal. Measure Port: " + StringS(msrAllPinList[pinIndex].GetName()).Erase(0,8) + ". Freq: " +  CONV.FloatToString(freqArray[freqIndex]/1e6)  +  "MHz";
            TaskPass &= pDatalogger->DLog(testID, msrAllPinList[pinIndex],  RxYCalS2D[plotIndex + 3][freqIndex],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_NONE,  commentString, 3);
            RxYCalLables[plotIndex + 3] = StringS(msrAllPinList[pinIndex].GetName()).Erase(0,8);
            RxYCalS2D[0][freqIndex] = freqArray[freqIndex];
            RxYCalS2D[1][freqIndex] = limitHigh;
            RxYCalS2D[2][freqIndex] = limitLow;
            DcvDlogControl::SetStdfEnable(true);

            testID =  58000000  + int(freqArray[freqIndex] / 1e6);
            GetPWLTaskLimits("NFSysdB", freqArray[freqIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
            commentString = "NFSysdB. Measure Port: " + StringS(msrAllPinList[pinIndex].GetName()).Erase(0,8) + ". Freq: " +  CONV.FloatToString(freqArray[freqIndex]/1e6)  +  "MHz";
            TaskPass &= pDatalogger->DLog(testID, msrAllPinList[pinIndex],  NFSysdBS2D[plotIndex + 3][freqIndex],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_NONE,  commentString, 3);
            NFSysdBLables[plotIndex + 3] = StringS(msrAllPinList[pinIndex].GetName()).Erase(0,8);
            NFSysdBS2D[0][freqIndex] = freqArray[freqIndex];
            NFSysdBS2D[1][freqIndex] = limitHigh;
            NFSysdBS2D[2][freqIndex] = limitLow;

            DcvDlogControl::SetStdfEnable(false);
            testID =  59000000  + int(freqArray[freqIndex] / 1e6);
            GetPWLTaskLimits("NoiseGBW" + CONV.IntToString(int(noiseMode) +1), freqArray[freqIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
            commentString = "NoiseGBW. Measure Port: " + StringS(msrAllPinList[pinIndex].GetName()).Erase(0,8) + ". Freq: " +  CONV.FloatToString(freqArray[freqIndex]/1e6)  +  "MHz";
            TaskPass &= pDatalogger->DLog(testID, msrAllPinList[pinIndex],  NoiseGBWS2D[plotIndex + 3][freqIndex],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_PICO,  DLOG_UNIT_HZ,  commentString, 3);
            NoiseGBWlLables[plotIndex + 3] = StringS(msrAllPinList[pinIndex].GetName()).Erase(0,8);
            NoiseGBWS2D[0][freqIndex] = freqArray[freqIndex];
            NoiseGBWS2D[1][freqIndex] = limitHigh;
            NoiseGBWS2D[2][freqIndex] = limitLow;
            DcvDlogControl::SetStdfEnable(true);

            pDatalogger->DLogTestMessage(0, "\n");
        }//for freq
        pDatalogger->DLogTestMessage(0, "\n");
        ++plotIndex;
    } //PinIndex
    if (plotEnabled)
    {         
        if (numPlots > 3)   //Check for data
        {
            StringS testerName = getenv("LTX_TESTER");
            testerName +=  StringS(". ");
            GNUPlotSV  plotSV("NoiseCold","NoiseCold");
            plotSV.SetTitle(testerName + "Cold Noise. Noise Mode " + CONV.IntToString(noiseModeInt) + ". " + loModeString + ".");
            plotSV.SetPersist(true);
            plotSV.SetXLabel("Freq Hz");
            plotSV.SetYLabel("dBm");
            plotSV.SetGrid(true);
            plotSV.SetLinesPointsStyle(0);
            plotSV.PlotXY(ColdS2D, ColdLables);
            WriteSVArray(ColdS2D, ColdLables, "/tmp/ColdNoise.txt" , ",");
            plotSV.Close();

            GNUPlotSV  plotSV1("NoiseHot","NoiseHot");
            plotSV1.SetTitle(testerName + "Hot Noise. Noise Mode " + CONV.IntToString(noiseModeInt) + ". " + loModeString + ".");
            plotSV1.SetPersist(true);
            plotSV1.SetXLabel("Freq Hz");
            plotSV1.SetYLabel("dBm");
            plotSV1.SetGrid(true);
            plotSV1.SetLinesPointsStyle(0);
            plotSV1.PlotXY(HotS2D, HotLables);
            WriteSVArray(HotS2D, HotLables, "/tmp/HotNoise.txt" , ",");
            plotSV1.Close();

            GNUPlotSV  plotSV2("RxYCal","RxYCal");
            plotSV2.SetTitle(testerName + "RxYCal. Noise Mode " + CONV.IntToString(noiseModeInt) + ". " + loModeString + ".");
            plotSV2.SetPersist(true);
            plotSV2.SetXLabel("Freq Hz");
            plotSV2.SetYLabel("");
            plotSV2.SetGrid(true);
            plotSV2.SetLinesPointsStyle(0);
            plotSV2.PlotXY(RxYCalS2D, RxYCalLables);
            WriteSVArray(RxYCalS2D, RxYCalLables, "/tmp/RxYCal.txt" , ",");
            plotSV2.Close();

            GNUPlotSV  plotSV3("NFSysdB","NFSysdB");
            plotSV3.SetTitle(testerName + "NFSysdB. Noise Mode " + CONV.IntToString(noiseModeInt) + ". " + loModeString + ".");
            plotSV3.SetPersist(true);
            plotSV3.SetXLabel("Freq Hz");
            plotSV3.SetYLabel("");
            plotSV3.SetGrid(true);
            plotSV3.SetLinesPointsStyle(0);
            plotSV3.PlotXY(NFSysdBS2D, NFSysdBLables);
            WriteSVArray(NFSysdBS2D, NFSysdBLables, "/tmp/NFSysdB.txt" , ",");
            plotSV3.Close();

            GNUPlotSV  plotSV4("GBw","GBw");
            plotSV4.SetTitle(testerName + "GBw. Noise Mode " + CONV.IntToString(noiseModeInt) + ". " + loModeString + ".");
            plotSV4.SetPersist(true);
            plotSV4.SetXLabel("Freq Hz");
            plotSV4.SetYLabel("");
            plotSV4.SetGrid(true);
            plotSV4.SetLinesPointsStyle(0);
            plotSV4.PlotXY(NoiseGBWS2D, NoiseGBWlLables);
            WriteSVArray(NoiseGBWS2D, NoiseGBWlLables, "/tmp/GBW.txt" , ",");
            plotSV4.Close();
        }
    }//plotEnabled

} //CheckNoise

FloatS RFMUXCheckNoise::GetLoadBoardENR(PinM msrPin, FloatS freq)
{
    FloatS LBEnr(15);
    IF_TESTER
    {
            FloatM1D LB_NoiseCalFactors(13, 0);
            FloatM1D LBSimData(13, 0);
            RF.ReadAutoCalLoadBoardFactors(msrPin, RF_AUTOCAL_NOISE_SOURCE, freq, LB_NoiseCalFactors, LBSimData);
            FloatS LBLinearENR  = LB_NoiseCalFactors[SITE_1][8];
            FloatS NS_to_MsrPin_loss = LB_NoiseCalFactors[SITE_1][4] * LB_NoiseCalFactors[SITE_1][4] + LB_NoiseCalFactors[SITE_1][5] * LB_NoiseCalFactors[SITE_1][5];
            LBEnr = LBLinearENR * NS_to_MsrPin_loss;
    }
    return LBEnr;
}



 void RFMUXCheckNoise::PlotFFT_TimeDomain(PinM msrPin, RFNOISEModeS noiseMode, RFLOModeS loMode, FloatS freq)
 {

    UnsignedM numSamples = RF.GetMeasureSamples (msrPin);
    FloatM1D tdData(numSamples[SITE_1]*2);

    RF.ReadTimeDomain(msrPin, RF_DATA_RAW, tdData, tdData);
    FloatS2D plotTDData(2, tdData.GetSize()/2);

    int plotIndex =0;
    for (int index = 0; index < tdData.GetSize(); index = index+2)
    {
        plotTDData[0][plotIndex] = index;
        plotTDData[1][plotIndex] = MATH.Sqrt(tdData[SITE_1][index] * tdData[SITE_1][index]  + tdData[SITE_1][index+1] * tdData[SITE_1][index+1]);
        ++plotIndex;
    }

    StringS testerName = getenv("LTX_TESTER");
    GNUPlotSV  plotSVTD("ColdNoiseTD","ColdNoiseTD");
    plotSVTD.SetTitle(testerName + "ColdNoise TimeDomain. Noise Mode " + CONV.IntToString(noiseModeInt) + ". " + loModeString + ". Freq: " +  CONV.FloatToString(freq));
    plotSVTD.SetPersist(true);
    plotSVTD.SetXLabel("Samples");
    plotSVTD.SetYLabel("V");
    plotSVTD.SetGrid(true);
    plotSVTD.SetLinesPointsStyle(0);
    StringS1D tdLables(2);
    tdLables = msrPin.GetName();
    plotSVTD.PlotXY(plotTDData, tdLables);
    plotSVTD.Close();


    //FFT
    FloatS1D spectrum = MATH.ComplexPowerFFT(tdData[SITE_1]);
    FloatS1D fftdBm = CONV.VoltsTodBm(MATH.Sqrt(spectrum/2.0), 50.0);
    FloatS2D plotFFTData(2, fftdBm.GetSize());
    for (int index = 0; index < fftdBm.GetSize(); index = index + 1)
    {
       // cout<<"Stuffing PlotFFT. Index: " <<  index <<"\tPlotIndex: " << plotIndex <<endl;
        plotFFTData[0][index] = index;
        plotFFTData[1][index] = fftdBm[index];
    }
    GNUPlotSV  plotSVFFT("ColdNoiseFFT","ColdNoiseFFT");
    plotSVFFT.SetTitle(testerName + ". ColdNoise FFT. Noise Mode " + CONV.IntToString(noiseModeInt) + ". " + loModeString + ". Freq: " +  CONV.FloatToString(freq));
    plotSVFFT.SetPersist(true);
    plotSVFFT.SetXLabel("Freq Hz");
    plotSVFFT.SetYLabel("dBm");
    plotSVFFT.SetGrid(true);
    plotSVFFT.SetLinesPointsStyle(0);
    StringS1D fftLables(2);
    fftLables = msrPin.GetName();
    plotSVFFT.PlotXY(plotFFTData, fftLables);
    plotSVFFT.Close();

}//Plot FFT_TimeDomain









UDSTASK_CLASS(RFMUXCheckNoise)
