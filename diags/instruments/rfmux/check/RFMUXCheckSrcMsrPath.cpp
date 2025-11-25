// Copyright (C) COHU 2023
// All Rights Reserved
// Author: MC
// Date: June 14, 2023
// File: RFMUXCheckSrcMsrPath.cpp
// Description: RFMUX DCV source file

#include "RFMUXCheckSrcMsrPath.h"
#include "RFMUXCheckTestIDRegistry.h"   // for localRegistry[]
#include "GNUplotSV.h"                  // for GNUPlotSV
#include "DiagCommonSupport.h"          //For WriteSVArray


using namespace DCV;
using namespace RFMUX;
using namespace REDDRAGON;


namespace
{
    const FloatS maxFreq(8.5e9);
    const FloatS minFreq(10e6);

    FloatS1D freqArray;
    FloatS2D plotArray;
    StringS1D plotLables;

    //Char Parameters
    BoolS  plotEnabled;
    FloatS freqStart;
    FloatS freqStop;
    FloatS freqStep;

}

void RFMUXCheckSrcMsrPath::InitParams()
{
    AddCharParameter("FrequencyStart", "Frequency Start", FloatS(100e6));
    AddCharParameter("FrequencyStop",  "Frequency Stop",  FloatS(maxFreq));
    AddCharParameter("FrequencyStep",  "Frequency Step",  FloatS(100e6));
    AddCharParameter("PlotEnabled",    "Enable Plots",    BoolS(false));
}

void RFMUXCheckSrcMsrPath::TaskSetup()
{
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        TaskPass = false;
        return;
    }

    GetCharParameters();

    srcAllPinList = GetCheckerPinList();
    msrAllPinList = GetCheckerBuddyPinList();

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    TIME.Wait(InitializeDelay);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

}


void RFMUXCheckSrcMsrPath::GetCharParameters()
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
    freqArray.Resize(10000);
    int freqIndex = 0;
    for (FloatS freq = freqStart; freq <= freqStop; freq += freqStep, ++freqIndex)
        freqArray[freqIndex] = freq;
    freqArray.Resize(freqIndex);
}


void RFMUXCheckSrcMsrPath::DCVTaskExecute()
{
    StringS rfTitle = "RFMUXCheckSrcMsrPath";
    pDatalogger->useRegistry(RFMUXCheckRegistry);
    pDatalogger->DLogTestTitle(rfTitle);
    CheckSourceMeasure();
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXCheckSrcMsrPath::TaskCleanup(bool /*is_reset*/)
{
    RF.Initialize();
    TIME.Wait(InitializeDelay);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUXCheckSrcMsrPath::UpdateCharParams()
{
    GetCharParameters();
}

void RFMUXCheckSrcMsrPath::CheckSourceMeasure()
{
    RFDIAG.SetRFSystem (RF_SYSTEM_RFMUX);
    int numPlots = srcAllPinList.GetNumPins() + 2 + 1; //+High and low limits +1 for freq
    plotArray.Resize(numPlots, freqArray.GetSize() );
    plotLables.Resize(numPlots);
    plotLables[0] ="Freq";
    plotLables[1] ="High Limit";
    plotLables[2] ="Low Limit";

    FloatS limitTarget,  limitLow,  limitHigh;
    StringS commentString;
    BoolS  DlogBool;
    UnsignedS testID;
    int averages = 8;
    double resBand = 1000;
    FloatM msrPower = 0.0;
    FloatS srcLevel = -15.0;
    FloatS msrLevel = 0.0;

    for (int pinIndex = 0; pinIndex < msrAllPinList.GetNumPins(); ++pinIndex)
    {

        RF.DefineSetup("SrcMsr_Setup", srcAllPinList[pinIndex], RF_SOURCE_CW);
        RF.DefineSetup("SrcMsr_Setup", msrAllPinList[pinIndex], RF_MEASURE);
        RF.ResolveSetup("SrcMsr_Setup");
        RF.SelectSetup("SrcMsr_Setup");

        if(!using_sim) RF.ConnectAutoCalLoadBoard(srcAllPinList[pinIndex], msrAllPinList[pinIndex], RF_AUTOCAL_THRU);

        RF.SetSource(srcAllPinList[pinIndex], -30, 600e6);   //Lock Source Path
        RF.SetPathMode (srcAllPinList[pinIndex], RF_PATH_LOCKED);

        for (int freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
        {
            RF.SetSource(srcAllPinList[pinIndex], -30, freqArray[freqIndex]);   //Lock Source Path
            RF.SetPathMode (srcAllPinList[pinIndex], RF_PATH_LOCKED);
            RF.SetSource(srcAllPinList[pinIndex], srcLevel, freqArray[freqIndex]);

            RF.SetMeasure(msrAllPinList[pinIndex], RF_SCALAR, msrLevel, freqArray[freqIndex], resBand, averages);
            RF.SetPathMode (msrAllPinList[pinIndex], RF_PATH_LOCKED); //Lock Measure Path
            RF.Prepare();
            RF.StartMeasure(msrAllPinList[pinIndex]);
            RF.Wait(msrAllPinList[pinIndex]);
            CheckOverRange(msrAllPinList[pinIndex]);
            RF.ReadPower(msrAllPinList[pinIndex], msrPower, msrPower);

            //Dlog
            testID =  35000000  + int(freqArray[freqIndex] / 1e6);
            GetPWLTaskLimits("SrcMsr", freqArray[freqIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
            commentString = "Source Port: " + StringS(srcAllPinList[pinIndex].GetName()).Erase(0,8)+", Measure Port: " + StringS(msrAllPinList[pinIndex].GetName()).Erase(0,8) + ". Freq: " +  CONV.FloatToString(freqArray[freqIndex]/1e6)  +  "MHz";
            TaskPass &= pDatalogger->DLog(testID, msrAllPinList[pinIndex],  msrPower[SITE_1],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, 3);
                
            if (plotEnabled)
            {  
                plotLables[pinIndex +3] = StringS(srcAllPinList[pinIndex].GetName()).Erase(0,8) + ", " + StringS(msrAllPinList[pinIndex].GetName()).Erase(0,8);
                plotArray[0][freqIndex] = freqArray[freqIndex];
                plotArray[1][freqIndex] = limitHigh;
                plotArray[2][freqIndex] = limitLow;
                plotArray[pinIndex +3][freqIndex] = msrPower[SITE_1];
            }
        } //freq

        RF.SetSource(srcAllPinList[pinIndex], -120, 1e9);
        RF.SetPathMode (srcAllPinList[pinIndex], RF_PATH_NORMAL);
        RF.SetPathMode (msrAllPinList[pinIndex], RF_PATH_NORMAL);

        pDatalogger->DLogTestMessage(0, "\n");
    } //PinIndex

    if (plotEnabled)
    {        
        if (numPlots > 3)
        {
            GNUPlotSV  plotSV("SrcMsr","Source to Measure");
            plotSV.SetTitle( StringS(getenv("LTX_TESTER"))  + ". Source to Measure.");
            plotSV.SetPersist(true);
            plotSV.SetXLabel("Freq Hz");
            plotSV.SetYLabel("dBm");
            plotSV.SetGrid(true);
            plotSV.SetLinesPointsStyle(0);
            plotSV.PlotXY(plotArray, plotLables);
            WriteSVArray(plotArray, plotLables, "/tmp/SourceMeasure.txt" , ",");
            plotSV.Close();
        }
    }

} //CheckSourceMeasure

UDSTASK_CLASS(RFMUXCheckSrcMsrPath)

