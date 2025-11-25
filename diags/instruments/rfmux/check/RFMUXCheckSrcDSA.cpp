// Copyright (C) COHU 2023
// All Rights Reserved
// Author: MC
// Date: June 14, 2023
// File: RFMUXCheckDSA.cpp
// Description: RFMUX DCV source file

#include "RFMUXCheckSrcDSA.h"
#include "RFMUXCheckTestIDRegistry.h"     // for localRegistry[]
#include "GNUplotSV.h"                    // for GNUPlotSV
#include "DiagCommonSupport.h"            //For WriteSVArray
#include "DcvDlogControl.h"

using namespace DCV;
using namespace RFMUX;
using namespace REDDRAGON;

namespace
{
    const FloatS maxFreq(8.5e9);
    const FloatS minFreq(10e6);

    FloatS1D dsaArray(256,0);
    FloatS2D plotArray;
    StringS1D plotLables;
    FloatS2D plotArray1;
    StringS1D plotLables1;

    //Char Parameters
    FloatS freqS(1e9);
    BoolS  plotEnabled;
    FloatS limitTarget,  limitLow,  limitHigh;
    StringS commentString;
    BoolS  DlogBool;

}

void RFMUXCheckSrcDSA::InitParams()
{
    AddCharParameter("Test Frequency",    "Test Frequency",    FloatS(freqS));
    AddCharParameter("PlotEnabled",    "Enable Plots",    BoolS(false));
}

void RFMUXCheckSrcDSA::TaskSetup()
{
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        TaskPass = false;
        return;
    }

    GetCharParameter("PlotEnabled", plotEnabled);
    GetCharParameter("Test Frequency", freqS);
    if ((freqS<minFreq) || (freqS>maxFreq))
        freqS =1e9;

    srcPinList = GetCheckerPinList();
    msrPinList = GetCheckerBuddyPinList();

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    TIME.Wait(InitializeDelay);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    int dsaIndex = 0;
    for (FloatS dsaVal = 0; dsaVal < 32; dsaVal += 0.5, ++dsaIndex)
        dsaArray[dsaIndex] = dsaVal;
    dsaArray.Resize(dsaIndex);

}

void RFMUXCheckSrcDSA::DCVTaskExecute()
{
    // Use generic datalogger
    StringS rfTitle = "RFMUXCheckSrcDSA";
    pDatalogger->useRegistry(RFMUXCheckRegistry); 
    pDatalogger->DLogTestTitle(rfTitle);
    CheckDSA();
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXCheckSrcDSA::TaskCleanup(bool /*is_reset*/)
{
    RF.Initialize();
    TIME.Wait(InitializeDelay);
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUXCheckSrcDSA::UpdateCharParams()
{
    GetCharParameter("PlotEnabled", plotEnabled);
    GetCharParameter("Test Frequency", freqS);
    if ((freqS<minFreq) || (freqS>maxFreq))
        freqS =1e9;
}

void RFMUXCheckSrcDSA::CheckDSA()
{
    int numPlots = srcPinList.GetNumPins() + 2 + 1; //+High and low limits +1 for freq
    plotArray.Resize(numPlots, dsaArray.GetSize() );
    plotLables.Resize(numPlots);
    plotLables[0] ="Freq";
    plotLables[1] ="High Limit";
    plotLables[2] ="Low Limit";

    plotArray1.Resize(numPlots, dsaArray.GetSize() );
    plotLables1.Resize(numPlots);
    plotLables1[0] ="Freq";
    plotLables1[1] ="High Limit";
    plotLables1[2] ="Low Limit";

    FloatS srcLevel = -15.0;
    FloatS msrLevel = 0.0;
    double resBand = 1000;
    int averages = 8;
    FloatM msrPower;
    FloatS refValue(0.0);

    for (int pinIndex = 0; pinIndex < srcPinList.GetNumPins(); ++pinIndex)
    {  
        RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
        RF.DefineSetup("DSA_Setup", srcPinList[pinIndex], RF_SOURCE_CW);
        RF.DefineSetup("DSA_Setup", msrPinList[pinIndex], RF_MEASURE);
        RF.ResolveSetup("DSA_Setup");
        RF.SelectSetup("DSA_Setup");
        RF.ConnectAutoCalLoadBoard(srcPinList[pinIndex], msrPinList[pinIndex], RF_AUTOCAL_THRU);

        RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        RF_BRICK brickNum = RFDIAG.GetBrick( srcPinList[pinIndex]);
        RF_MODULE muxModuleNum = RFDIAG.GetMuxModule( srcPinList[pinIndex]);
        RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
        int rfport = GetChanFromPinM(srcPinList[pinIndex]);

        RF.SetSource(srcPinList[pinIndex], -30, freqS);  //Set and lock the source path
        RF.SetPathMode (srcPinList[pinIndex], RF_PATH_LOCKED);
        RF.SetSource(srcPinList[pinIndex], srcLevel, freqS);
        RF.SetMeasure(msrPinList[pinIndex], RF_SCALAR, msrLevel, freqS, resBand, averages);
        RF.Prepare();
        TIME.Wait(0.02);

        for (int dsaIndex = 0; dsaIndex < dsaArray.GetSize(); ++dsaIndex)
        {
            RFDIAG.SetMuxOutputDSA( brickNum, muxModuleNum, rfport, dsaArray[dsaIndex]);     
            RF.StartMeasure(msrPinList[pinIndex]);
            RF.Wait(msrPinList[pinIndex]);
            CheckOverRange(msrPinList[pinIndex]);
            RF.ReadPower(msrPinList[pinIndex], msrPower, msrPower);

            if (dsaIndex==0)//Ref Value
            {
                refValue = msrPower[SITE_1];
                UnsignedS testID =  41000000  + int(dsaIndex);
                GetPWLTaskLimits("DSARef", freqS, limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
                commentString = "DSA Reference: Src Port: " + StringS(srcPinList[pinIndex].GetName()).Erase(0,8) + ". DSA: " +  CONV.FloatToString( dsaArray[dsaIndex])   + " dB. Freq: " +  CONV.FloatToString(freqS/1e6)  +  "MHz";
                TaskPass &= pDatalogger->DLog(testID, srcPinList[pinIndex],  msrPower[SITE_1],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, 3);
            }

            DcvDlogControl::SetStdfEnable(false);//Disable STDF file logging
            UnsignedS testID =  40000000  + int(dsaIndex);
            GetPWLTaskLimits("DSA", dsaArray[dsaIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
            commentString = "DSA: Source Port: " + StringS(srcPinList[pinIndex].GetName()).Erase(0,8)+ ". DSA: " +  CONV.FloatToString( dsaArray[dsaIndex])   + " dB. Freq: " +  CONV.FloatToString(freqS/1e6)  +  "MHz";
            TaskPass &= pDatalogger->DLog(testID, srcPinList[pinIndex],  msrPower[SITE_1] - refValue,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, 3);
            if (plotEnabled)
            {  
                plotLables[pinIndex +3] = StringS(srcPinList[pinIndex].GetName()).Erase(0,8);
                plotArray[0][dsaIndex] = dsaArray[dsaIndex];
                plotArray[1][dsaIndex] = limitHigh;
                plotArray[2][dsaIndex] = limitLow;
                plotArray[pinIndex +3][dsaIndex] = msrPower[SITE_1] - refValue;
            }
            DcvDlogControl::SetStdfEnable(true); //Enable STDF file logging

            //Dlog error
            testID =  41000000  + int(dsaIndex);
            GetPWLTaskLimits("DSAError", dsaArray[dsaIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
            commentString = "DSA Error: Source Port: " + StringS(srcPinList[pinIndex].GetName()).Erase(0,8)+ ". DSA: " +  CONV.FloatToString( dsaArray[dsaIndex])   + " dB. Freq: " +  CONV.FloatToString(freqS/1e6)  +  "MHz";
            TaskPass &= pDatalogger->DLog(testID, srcPinList[pinIndex],  msrPower[SITE_1] - refValue + dsaArray[dsaIndex],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, 3);
            if (plotEnabled)
            {  
                plotLables1[pinIndex +3] = StringS(srcPinList[pinIndex].GetName()).Erase(0,8);
                plotArray1[0][dsaIndex] = dsaArray[dsaIndex];
                plotArray1[1][dsaIndex] = limitHigh;
                plotArray1[2][dsaIndex] = limitLow;
                plotArray1[pinIndex +3][dsaIndex] = msrPower[SITE_1] - refValue + dsaArray[dsaIndex] ;
            }
        }//dsaIndex
        
        RF.SetSource(srcPinList[pinIndex], -120, 1e9);
        RF.SetPathMode (srcPinList[pinIndex], RF_PATH_NORMAL);
        RF.SetPathMode (msrPinList[pinIndex], RF_PATH_NORMAL);
        pDatalogger->DLogTestMessage(0, "\n");
    } //PinIndex

    if (plotEnabled)
    {        
        GNUPlotSV  plotSV("DSA","DSA. Freq: " + CONV.FloatToString(freqS));
        plotSV.SetTitle( StringS(getenv("LTX_TESTER")) + ". DSA. Freq: " + CONV.FloatToString(freqS) + ".");
        plotSV.SetPersist(true);
        plotSV.SetYLabel("dB");
        plotSV.SetXLabel("dB");
        plotSV.SetGrid(true);
        plotSV.SetLinesPointsStyle(0);
        plotSV.PlotXY(plotArray, plotLables);
        WriteSVArray(plotArray, plotLables, "/tmp/DSA.txt" , ",");
        plotSV.Close();

        GNUPlotSV  plotSV1("DSAError","DSA Error. Step Size: 0.5dB. Freq: " + CONV.FloatToString(freqS));
        plotSV.SetTitle( StringS(getenv("LTX_TESTER")) + ".  DSA Error. Freq: " + CONV.FloatToString(freqS) + ".");
        plotSV1.SetPersist(true);
        plotSV1.SetYLabel("dB");
        plotSV1.SetXLabel("dB");
        plotSV1.SetGrid(true);
        plotSV1.SetLinesPointsStyle(0);
        plotSV1.PlotXY(plotArray1, plotLables1);
        WriteSVArray(plotArray1, plotLables1, "/tmp/DSAError.txt" , ",");
        plotSV1.Close();

    }
} //CheckMSBDSA

UDSTASK_CLASS(RFMUXCheckSrcDSA)

