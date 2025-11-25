// Copyright (C) COHU 2023
// All Rights Reserved
// Author: MC
// Date: June 14, 2023
// File: RFMUXCheckSourcePath.cpp
// Description: RFMUX DCV source file

#include "RFMUXCheckSourcePath.h"
#include "RFMUXCheckTestIDRegistry.h"     // for localRegistry[]
#include "GNUplotSV.h"                    // for GNUPlotSV
#include "DiagCommonSupport.h"            //For WriteSVArray


using namespace DCV;
using namespace RFMUX;
using namespace REDDRAGON;


namespace
{
    const FloatS maxFreq(8.5e9);
    const FloatS minFreq(10e6);

    FloatS1D  freqArray;
    FloatS2D  plotArray;
    StringS1D plotLables;
    StringS   plotTitle;
    int       numPlots;

    //Char Parameters
    BoolS  plotEnabled;
    FloatS freqStart;
    FloatS freqStop;
    FloatS freqStep;

    FloatS  limitTarget,  limitLow,  limitHigh;
    StringS commentString;
    BoolS   DlogBool;

}
// **********************************************************************************************
void RFMUXCheckSourcePath::InitParams()
{
    AddCharParameter("FrequencyStart", "Frequency Start", FloatS(100e6));
    AddCharParameter("FrequencyStop",  "Frequency Stop",  FloatS(maxFreq));
    AddCharParameter("FrequencyStep",  "Frequency Step",  FloatS(100e6));
    AddCharParameter("PlotEnabled",    "Enable Plots",    BoolS(false));
}


// **********************************************************************************************
void RFMUXCheckSourcePath::TaskSetup()
{
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        TaskPass = false;
        return;
    }

    GetCharParameters();
    srcAllPinList = GetCheckerPinList();


    numPlots = srcAllPinList.GetNumPins() + 2 + 1; //+High and low limits +1 for freq
    plotArray.Resize(numPlots, freqArray.GetSize(),0 );
    plotLables.Resize(numPlots);
    plotLables[0] ="Freq";
    plotLables[1] ="High Limit";
    plotLables[2] ="Low Limit";
    plotTitle = "Source Path";

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    TIME.Wait(InitializeDelay);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
}


// **********************************************************************************************
void RFMUXCheckSourcePath::GetCharParameters()
{
    GetCharParameter("PlotEnabled", plotEnabled);

    //Get the frequency List
    GetCharParameter("FrequencyStart", freqStart);
    GetCharParameter("FrequencyStop", freqStop);
    GetCharParameter("FrequencyStep", freqStep);
    if (freqStep < 1e6)
        freqStep = 1e6;
    if (freqStart < minFreq)
        freqStart = minFreq;
    if (freqStop > maxFreq)
       freqStop = maxFreq;
    freqArray.Resize(int(((freqStop-freqStart)/freqStep +1)));
    int freqIndex = 0;
    for (FloatS freq = freqStart; freq <= freqStop; freq += freqStep, ++freqIndex)
        freqArray[freqIndex] = freq;
    freqArray.Resize(freqIndex);

}


// **********************************************************************************************
void RFMUXCheckSourcePath::DCVTaskExecute()
{
    StringS rfTitle = "RFMUXCheckSourcePath";
    pDatalogger->useRegistry(RFMUXCheckRegistry);
    pDatalogger->DLogTestTitle(rfTitle);
    CheckSource();
}


// **********************************************************************************************
void RFMUXCheckSourcePath::TaskCleanup(bool /*is_reset*/)
{
    RF.Initialize();
    TIME.Wait(InitializeDelay);
}


// **********************************************************************************************
void RFMUXCheckSourcePath::UpdateCharParams()
{
    GetCharParameters();
}


// **********************************************************************************************
void RFMUXCheckSourcePath::CheckSource()
{
    IntS averages = 1;
    FloatS aperture = 0.004;
    FloatS dutyCycle = 1;
    FloatS srcLevel(-15.0);
    FloatM msrPower(0.0);;
    RFDIAG.SetRFSystem (RF_SYSTEM_RFMUX);

    for (int splitMode =0; splitMode <=1; ++splitMode)    //0= non Split, 1 = split;  TODO MC reenable split mode
    {
        for (int pinIndex = 0; pinIndex < srcAllPinList.GetNumPins(); ++pinIndex)
        {
            if (splitMode ==1)
                RF.DefineSetup("Source_Setup", srcAllPinList, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
            else
                RF.DefineSetup("Source_Setup", srcAllPinList[pinIndex], RF_SOURCE_CW);
            RF.ResolveSetup("Source_Setup");
            RF.SelectSetup("Source_Setup");
            RF.ConnectAutoCalLoadBoard(srcAllPinList[pinIndex], RF_AUTOCAL_POWER_SENSOR);


            if (splitMode==1)
            {   
                //cout<<"Split Setting  Source Pin: " << srcAllPinList <<"\tLevel: "<< srcLevel   <<"\tFreq: " <<  100e6  <<endl;
                RF.SetSource (srcAllPinList, srcLevel, 100e6);     //Split Mode
                RF.SetPathMode (srcAllPinList, RF_PATH_LOCKED);
            }
            else
            {
                //cout<<"Non Split Setting  Source Pin: " << srcAllPinList[pinIndex] <<"\tLevel: "<< srcLevel   <<"\tFreq: " <<  100e6 <<endl;
                RF.SetSource (srcAllPinList[pinIndex], srcLevel, 100e6);     //Non Split Mode
                RF.SetPathMode (srcAllPinList[pinIndex], RF_PATH_LOCKED);
            }



            for (int freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
            {
                if (splitMode==1)
                {   
                    //cout<<"Split Setting  Source Pin: " << srcAllPinList <<"\tLevel: "<< srcLevel   <<"\tFreq: " << freqArray[freqIndex]  <<endl;
                    RF.SetSource (srcAllPinList, srcLevel, freqArray[freqIndex]);     //Split Mode
                }
                else
                {
                    //cout<<"Non Split Setting  Source Pin: " << srcAllPinList[pinIndex] <<"\tLevel: "<< srcLevel   <<"\tFreq: " << freqArray[freqIndex]  <<endl;
                    RF.SetSource (srcAllPinList[pinIndex], srcLevel, freqArray[freqIndex]);     //Non Split Mode
                }
                RF.MeasureAutoCalLoadBoardPower (srcAllPinList[pinIndex], srcLevel, freqArray[freqIndex], averages, aperture, dutyCycle, msrPower, msrPower);

                if (splitMode==1)
                {
                    UnsignedS testID =  20000000  + int(freqArray[freqIndex] / 1e6);
                    GetPWLTaskLimits("SrcPSSplit", freqArray[freqIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
                    commentString = "Source PS Split: Src Port: " + StringS(srcAllPinList[pinIndex].GetName()).Erase(0,8) + ". Freq: " +  CONV.FloatToString(freqArray[freqIndex]/1e6)  +  "MHz";
                    TaskPass &= pDatalogger->DLog(testID, srcAllPinList[pinIndex],  msrPower[SITE_1],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, 3);
                    plotTitle = StringS(getenv("LTX_TESTER")) + ". Source PS Split";
                }//splitMode
                else
                {
                    UnsignedS testID =  21000000  + int(freqArray[freqIndex] / 1e6);
                    GetPWLTaskLimits("SrcPSMux", freqArray[freqIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
                    commentString = "Source PS Mux. Source Port: " + StringS(srcAllPinList[pinIndex].GetName()).Erase(0,8) + ". Freq: " +  CONV.FloatToString(freqArray[freqIndex]/1e6)  +  "MHz";
                    TaskPass &= pDatalogger->DLog(testID, srcAllPinList[pinIndex],  msrPower[SITE_1],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, 3);
                    plotTitle =  StringS(getenv("LTX_TESTER")) + ". Source PS Mux";
                }//Non splitMode
                   
                if (plotEnabled)
                {  
                    plotLables[pinIndex +3] = StringS(srcAllPinList[pinIndex].GetName()).Erase(0,8);
                    plotArray[0][freqIndex] = freqArray[freqIndex];
                    plotArray[1][freqIndex] = limitHigh;
                    plotArray[2][freqIndex] = limitLow;
                    plotArray[pinIndex +3][freqIndex] = msrPower[SITE_1];
                }
            } //freq
           pDatalogger->DLogTestMessage(0, "\n");
        } //pin

        if (plotEnabled)
        {
            StringS fileName = "/tmp/SourcePS.txt";
            if (splitMode)
                fileName = "/tmp/SourcePSSplit.txt";
            GNUPlotSV  plotSV("SourcePS","Source to LoadBoard Power Sensor");
            plotSV.SetPersist(true);
            plotSV.SetXLabel("Freq Hz");
            plotSV.SetYLabel("dBm");
            plotSV.SetGrid(true);
            plotSV.SetLinesPointsStyle(0);
            plotSV.SetTitle(plotTitle);
            plotSV.PlotXY(plotArray, plotLables);
            WriteSVArray(plotArray, plotLables, fileName , ",");
            plotSV.Close();
        }//plotEnabled
    }//SplitMode 
}//CheckSource

UDSTASK_CLASS(RFMUXCheckSourcePath)
 
