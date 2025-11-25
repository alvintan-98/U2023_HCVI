// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author:M Collins
// Date: July 20, 2020
// File: HPRF_DI_RFChkConnections.cpp
// Description: THOR DI Connections Check

#include <Unison.h>
#include "DCVBase.h"
#include "dev/DcvTaskBase.h"
#include "UDSDiagSupport.h"
#include "HPRF_DI_ChkIDRegistry.h"      // for localRegistry[]
#include "thor_driver/Support/HPRF_HWSupport.h"
#include "HPRF_DI_RFChkConnections.h"
#include "HPRF_DI_Utility.h"
#include "thor_driver/ThorDCVAuto/thordcvauto.h"

using namespace std;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace LTXC;
using namespace LTXC::HPRF_HWSUPPORT;


namespace
{

ThorDCVAuto::plotStruct connectCkPlot;
ThorDCVAuto::plotStruct connectCkTRXPlot;

const int     numSrcPorts = 4;
const int     numMsrPorts = 5;

static THOR_PORT ThorSrcPorts[numSrcPorts] = { HPRF1, HPRF2, HPRF3, HPRF4 };
static StringS ThorSrcPortNames[numSrcPorts] = { "HPRF1", "HPRF2", "HPRF3", "HPRF4" };

static THOR_PORT ThorMsrPorts[numSrcPorts][numMsrPorts] =
{
    { TRX1, RX1,  RX2,  RX9,  RX10 },
    { TRX2, RX13, RX14, RX3,  RX4  },
    { TRX3, RX5,  RX6,  RX15, RX16 },
    { TRX4, RX11, RX12, RX7,  RX8  },
};

static StringS  ThorMsrPortNames[numSrcPorts][numMsrPorts] =
{
    { "TRX1", "RX1",  "RX2",  "RX9",  "RX10" },
    { "TRX2", "RX13", "RX14", "RX3",  "RX4"  },
    { "TRX3", "RX5",  "RX6",  "RX15", "RX16" },
    { "TRX4", "RX11", "RX12", "RX7",  "RX8"  },
};

static  BoolS2D connectStatus(numSrcPorts, numMsrPorts,true);
DCV::GenericDlog *pDatalogger1;
DCV::UnisonDlog *pDatalogger;
LTXC::DCVAPI::DiagStatus DlogBool;

int slot = 232;
int rackNum;
int rackIndex;
int rackEncIndex;

int enclosureNum;
int sourceNum;
bool plotEnabled;
double startFreq = 100e6;
double stopFreq = 6e9;
double stepFreq = 100e6;
double MaxHPLevel = 20;
bool ManualMode = false;

static void PrintStatus(BoolS2D connectStatus)
{
    cout << "Rack: " << rackIndex << " Enclosure: " << rackEncIndex << endl;
    for (int srcPinIndex = 0; srcPinIndex < 4; srcPinIndex = srcPinIndex + 1)
    {
        BoolS hprfStatus = true;
        for (int msrPinIndex = 0; msrPinIndex < 5; msrPinIndex = msrPinIndex + 1) 
            if (!connectStatus[srcPinIndex][msrPinIndex])
                hprfStatus = false;

        if (hprfStatus)
            cout << "\tConnection Block For " << ThorSrcPortNames[srcPinIndex] << ": PASS." << endl;
        else
            cout << "\tConnection Block For " << ThorSrcPortNames[srcPinIndex] << ": FAIL." << endl;


        for (int msrPinIndex = 0; msrPinIndex < 5; msrPinIndex = msrPinIndex + 1)
        {
            if (connectStatus[srcPinIndex][msrPinIndex])
                cout << "\t\tConnection For " << ThorMsrPortNames[srcPinIndex][msrPinIndex] << ": PASS." << endl;
            else
                cout << "\t\tConnection For " << ThorMsrPortNames[srcPinIndex][msrPinIndex] << ": FAIL." << endl;
        }
        cout << endl;
    } //for src
} //PrintStatus

};

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void HPRF_DI_RFChkConnections::InitParams(const utl_IPinML& pins)
{
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void HPRF_DI_RFChkConnections::TaskSetup(const utl_IPinML& ipins)
{
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
LTXC::DCVAPI::DiagStatus HPRF_DI_RFChkConnections::Execute(const utl_IPinML&  ipins)
{
    pDatalogger->useRegistry(HPRF_DI_ck_Registry);
    pDatalogger->DLogTestTitle(DiagSupportAPI::GetExternalName());
    UpdateCharParams(ipins);

    utl_IPinMLIter piter;

    for (piter = ipins.Begin(); !piter.End(); piter++)
    {
        slot = (*piter).GetBoardSlot();
        break;
    }

    if (rackNum < 0 || rackNum > HPRF_HWSupport::MAX_RACKS)
    {
        std::stringstream errorMsg;
        errorMsg << "Invalid rack number (" << rackNum << "), valid range is 1.." << HPRF_HWSupport::MAX_RACKS;
        pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
        return DIAGSTATUS_FAIL;
    }

    if (enclosureNum < 0 || enclosureNum > HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK)
    {
        std::stringstream errorMsg;
        errorMsg << "Invalid enclosure number (" << enclosureNum << "), valid range is 1.." << HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK;
        pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
        return DIAGSTATUS_FAIL;
    }


    if (sourceNum < 0 || sourceNum > 4)
    {
        std::stringstream errorMsg;
        errorMsg << "Invalid source number (" << sourceNum << "), valid range is 1.."<< HPRF_HWSupport::MAX_SOURCES_PER_ENCLOSURE; 
        pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
        return DIAGSTATUS_FAIL;
    }

    ThorRF& THORRF(*ThorRF::getInstance());
    THORRF.setDcvCbitPins();

    for (rackIndex = 1; rackIndex <= HPRF_HWSupport::MAX_RACKS; ++rackIndex)
    {
        for (rackEncIndex = 1; rackEncIndex <= HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK; ++rackEncIndex)
        {
            if (((rackNum == 0) && (enclosureNum == 0)) || ((rackNum == 0) && (enclosureNum == rackEncIndex)) || ((enclosureNum == 0) && (rackNum == rackIndex)) || ((rackNum == rackIndex) && (enclosureNum == rackEncIndex)))
            {
                if (!HPRF_HWSupport::IsEnclosureAlive(rackIndex, rackEncIndex))
                {
                    StringS errorString;
                    errorString = "Rack: " + CONV.IntToString(rackIndex) + " Enclosure: " + CONV.IntToString(rackEncIndex) +  ". Missing. Skipping.";
                    pDatalogger->DLogPassMessage(slot, 0/*chan*/, 0/*testId*/, errorString, "");
                    continue;
                }
                ThorDCVAuto::SetDcvTestPins(THORRF, rackIndex, rackEncIndex);
                THORRF.Initialize();
                TIME.Wait(3);  // Give Thor Power Supply time to come up
                CheckConnections(THORRF);
                //Shutting Down Thor Module
                THORRF.ShutDown();
            } //if enclosure num
            else
            {
                StringS errorString;
                errorString = "Rack: " + CONV.IntToString(rackIndex) + " Enclosure: " + CONV.IntToString(rackEncIndex) +  ". Skipping.";
                pDatalogger->DLogPassMessage(slot, 0, 0, errorString, "");
            }
        } //for rackEncIndex
    } //for rack
    return DlogBool;
} //HPRF_DI_RFChkConnections::Execute


void HPRF_DI_RFChkConnections::CheckConnections(ThorRF& THORRF)
{
    bool DcvTrace = false;
    FloatS msrLevel = 0.0;
    FloatS srcLevel = 0.0;
    FloatS resbw = 1e3;
    IntS averages = 16;

    connectStatus = true;   //Reset connectStatus for enclosure

    int numFreqs = (stopFreq - startFreq)/stepFreq +1;


     if (sourceNum != 0) 
     {
         connectCkPlot.plotArray.Resize(19, numFreqs);     //IF a single Source selected then the number arraysize is index[0] = freqList,index[1] = low limit, index[2] = High Limit, Index [3..6] = result for Rx Pins 
         connectCkPlot.plotLables.Resize(19);
         connectCkTRXPlot.plotArray.Resize(4, numFreqs); //IF a single Source selected then the numb arraysize is index[0] = freqList,index[1] = low limit, index[2] = High Limit, Index [3] = result for TRx Pin
         connectCkTRXPlot.plotLables.Resize(4);
     }
     else
     {
         connectCkPlot.plotArray.Resize(19, numFreqs); //All Sources selected then the number arraysize is index[0] = freqList,index[1] = low limit, index[2] = High Limit, Index [3..18] = result for Rx Pins 
         connectCkPlot.plotLables.Resize(19);
         connectCkTRXPlot.plotArray.Resize(3 + 4, numFreqs); //All Sources selected then the number arraysize is index[0] = freqList,index[1] = low limit, index[2] = High Limit, Index [3..6] = result for TRx Pins 
         connectCkTRXPlot.plotLables.Resize(3 + 4);
     }
    connectCkPlot.plotLables[0] = "Frequency";
    connectCkPlot.plotLables[1] = "Low Limit";
    connectCkPlot.plotLables[2] = "High Limit";
    connectCkTRXPlot.plotLables[0] = "Frequency";
    connectCkTRXPlot.plotLables[1] = "Low Limit";
    connectCkTRXPlot.plotLables[2] = "High Limit";

    int freqIndex = 0;
    int plotIndex = 2;

    for (int srcPinIndex = 0; srcPinIndex < 4; srcPinIndex = srcPinIndex + 1)
    {

        if ((sourceNum != 0) && (sourceNum != srcPinIndex+1))   continue;
        if (DcvTrace)
            cout << "Set Thor Source: " << ThorSrcPortNames[srcPinIndex] << " to -100dB." << endl;
        THORRF.Source(ThorSrcPorts[srcPinIndex],  -100.0,  1e9, 0.01);
        TIME.Wait(0.02);
        for (int msrPinIndex = 0; msrPinIndex < 5; msrPinIndex = msrPinIndex + 1)
        {

            if (DcvTrace)
                cout << "Connect UILB Thor DI Check. Rack: " << rackIndex << ". Enclosure: " << rackEncIndex << ".\t" << ThorSrcPorts[srcPinIndex] << " to " <<  ThorMsrPorts[srcPinIndex][msrPinIndex] << endl;
            DI_UILB_Connect(ThorSrcPorts[srcPinIndex], ThorMsrPorts[srcPinIndex][msrPinIndex], rackIndex, rackEncIndex);  //TODO MC Need this driver call  active site(s)

            if (ManualMode)
            {
                //Prompt User connect
                StringS userMessage = "Please connect " + ThorSrcPortNames[srcPinIndex] + " to " + ThorMsrPortNames[srcPinIndex][msrPinIndex] + " for Rack: " + CONV.IntToString(rackIndex) + "Enclosure: " + CONV.IntToString(rackEncIndex);
                BoolS userResponse = ThorDCVAuto::PromptYesNo(userMessage);
                if (!userResponse)
                    break;
            }

            freqIndex = 0;
            bool firstFreq = true;
            for (double freq = startFreq; freq <= stopFreq; freq += stepFreq)
            {
                if (DcvTrace)
                    cout << "Set Thor Source: " << ThorSrcPorts[srcPinIndex] << ".Freq: " << freq <<  "\tLevel: " << srcLevel << endl;


                unsigned long rfFreqUnsigned = freq;

                bool rxCalFactorValid =  THORRF.isScalarCalFactorValid(rfFreqUnsigned, msrPinIndex, "Rx");
                bool trxCalFactorValid =  THORRF.isScalarCalFactorValid(rfFreqUnsigned, msrPinIndex, "TRx"); 
                bool hprfCalFactorValid =  THORRF.isScalarCalFactorValid(rfFreqUnsigned, msrPinIndex, "HPRF"); 
                if ((!rxCalFactorValid) || (!trxCalFactorValid) || (!hprfCalFactorValid))
                    continue;

                THORRF.Source(ThorSrcPorts[srcPinIndex],  srcLevel,  freq, 0.05);
                TIME.Wait(0.01);

                FloatM msrVal = THORRF.Measure(ThorMsrPorts[srcPinIndex][msrPinIndex], SCALAR, msrLevel, freq, resbw,  averages, RF_DATA_CALIBRATED);

                //Turn Source Off
                THORRF.Source(ThorSrcPorts[srcPinIndex],  -100,  freq, 0.01);

                if (msrPinIndex != 0)
                {              
                    if (firstFreq) 
                    {
                        firstFreq = false;        
                        ++plotIndex;
                    }

                    connectCkPlot.plotArray[plotIndex][freqIndex] = msrVal[SITE_1] - srcLevel;
                    if (DcvTrace)
                        cout << "Freq: " << freq << "\tMeasureVal: " <<   connectCkPlot.plotArray[plotIndex][freqIndex]<<"\tStatus: "<<  connectStatus[srcPinIndex][msrPinIndex]  << endl;

                    //Datalog
                    unsigned long testID = UnsignedS(freq / 1e6); //TODO MC Should be the same for all ports, enclosures and racks differ only for freq
                    StringS dLogComment = "Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(rackEncIndex)  +". SRC Port: " + ThorSrcPortNames[srcPinIndex] + ". MSR Port: " + ThorMsrPortNames[srcPinIndex][msrPinIndex] + ". Freq: " + CONV.FloatToString(freq / 1e6) + " MHz.";
                    double  limitTarget, limitLow, limitHigh;

                    DiagSupportLib::GetPWLTaskLimits("HPRF_DI_ChkCon", freq, limitTarget, limitLow, limitHigh,  0.0, -10.0, 10.0);
                    connectStatus[srcPinIndex][msrPinIndex] &=  pDatalogger1->DLog(int(testID), slot, srcPinIndex+1, connectCkPlot.plotArray[plotIndex][freqIndex], limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, dLogComment, 4);

                    connectCkPlot.plotLables[plotIndex] =   ThorSrcPortNames[srcPinIndex] + " to " + ThorMsrPortNames[srcPinIndex][msrPinIndex];
                    connectCkPlot.plotArray[0][freqIndex] = freq;
                    connectCkPlot.plotArray[1][freqIndex] = limitLow;
                    connectCkPlot.plotArray[2][freqIndex] = limitHigh;

                }
                else
                {
                    unsigned long testID = UnsignedS(10000 + freq / 1e6);
                    StringS dLogComment = "Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(rackEncIndex) + ". SRC Port: " + ThorSrcPortNames[srcPinIndex] + ". MSR Port: " + ThorMsrPortNames[srcPinIndex][msrPinIndex] + ". Freq: " + CONV.FloatToString(freq / 1e6) + " MHz.";
                    double  limitTarget, limitLow, limitHigh;
                    DiagSupportLib::GetPWLTaskLimits("HPRF_DI_ChkTRXCon", freq, limitTarget, limitLow, limitHigh,  0.0, -10.0, 10.0);
                    if (sourceNum != 0)
                    {                      
                         connectCkTRXPlot.plotArray[3][freqIndex] = msrVal[SITE_1] - srcLevel;
                         connectCkTRXPlot.plotLables[3] =   ThorSrcPortNames[srcPinIndex] + " to " + ThorMsrPortNames[srcPinIndex][msrPinIndex];
                         connectStatus[srcPinIndex][msrPinIndex] &=  pDatalogger1->DLog(int(testID), slot, srcPinIndex+1, double(connectCkTRXPlot.plotArray[3][freqIndex]), limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, dLogComment, 4);
                         if (DcvTrace) cout << "Freq: " << freq << "\tMeasureVal: " <<   connectCkTRXPlot.plotArray[3][freqIndex]<<"\tStatus: "<<  connectStatus[srcPinIndex][msrPinIndex]  << endl;
                    }
                    else
                    {
                        connectCkTRXPlot.plotArray[srcPinIndex + 3][freqIndex] = msrVal[SITE_1] - srcLevel;
                        connectCkTRXPlot.plotLables[srcPinIndex + 3] =   ThorSrcPortNames[srcPinIndex] + " to " + ThorMsrPortNames[srcPinIndex][msrPinIndex];
                        connectStatus[srcPinIndex][msrPinIndex] &=  pDatalogger1->DLog(int(testID), slot, srcPinIndex+1, double(connectCkTRXPlot.plotArray[srcPinIndex + 3][freqIndex]), limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, dLogComment, 4);
                        if (DcvTrace) cout << "Freq: " << freq << "\tMeasureVal: " <<   connectCkTRXPlot.plotArray[srcPinIndex + 3][freqIndex] <<"\tStatus: "<<  connectStatus[srcPinIndex][msrPinIndex] << endl; 
                    }

   
                    connectCkTRXPlot.plotArray[0][freqIndex] = freq;
                    connectCkTRXPlot.plotArray[1][freqIndex] = limitLow;
                    connectCkTRXPlot.plotArray[2][freqIndex] = limitHigh;
                }
                ++freqIndex;
            } //freq index
            connectCkPlot.plotArray.Resize(19, freqIndex);   
            connectCkTRXPlot.plotArray.Resize(7, freqIndex);   

             if (freqIndex !=0)
             {
                 if (sourceNum != 0)
                 {
                     connectCkPlot.plotArray.Resize(7, freqIndex);     
                     connectCkTRXPlot.plotArray.Resize(4, freqIndex);
                 }
                 else
                 {
                     connectCkPlot.plotArray.Resize(19, freqIndex);
                     connectCkTRXPlot.plotArray.Resize(3 + 4, freqIndex);  
                 }
             }


            //HP
            double hpMaxSrcLevel = MaxHPLevel;
            if (msrPinIndex == 0)
            {
                if (MaxHPLevel > 20)
                    hpMaxSrcLevel = 20;
                else
                    hpMaxSrcLevel = MaxHPLevel;
            }

            for (double hpSrcLevel = 10; hpSrcLevel <= hpMaxSrcLevel; hpSrcLevel = hpSrcLevel + 1)
            {
                THORRF.Source(ThorSrcPorts[srcPinIndex],  hpSrcLevel,  900e6, 0.05);
                TIME.Wait(0.01);
                FloatM msrVal = THORRF.Measure(ThorMsrPorts[srcPinIndex][msrPinIndex], SCALAR, hpSrcLevel, 900e6, resbw,  averages, RF_DATA_CALIBRATED);
                FloatS result = msrVal[SITE_1];
                unsigned long testID = UnsignedS(hpSrcLevel * 10000) + UnsignedS(900e6 / 1e6);
                StringS dLogComment = "Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(rackEncIndex)  + ". SRC Port: " + ThorSrcPortNames[srcPinIndex] + ". MSR Port: " + ThorMsrPortNames[srcPinIndex][msrPinIndex] + ". Freq: " + CONV.FloatToString(900.0) + " MHz.";
                double  limitTarget, limitLow, limitHigh;
                DiagSupportLib::GetTaskLimits("ThorDiChkConHP", limitTarget, limitLow, limitHigh, 0, -10, 10);
                connectStatus[srcPinIndex][msrPinIndex] &= pDatalogger1->DLog(int(testID), slot, srcPinIndex+1, double(result), hpSrcLevel, hpSrcLevel + limitLow, hpSrcLevel + limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, dLogComment, 4);
            }
            //Turn Source Off
            THORRF.Source(ThorSrcPorts[srcPinIndex],  -100,  900e6, 0.01);
        } //msrPinIndex
        pDatalogger->DLogTestMessage(1, "");
    } //srcPinIndex

    //Print Summary
    PrintStatus(connectStatus);

    if (plotEnabled)
    {
        connectCkPlot.xLabel = "Freq MHz";
        connectCkPlot.yLabel = "Error dB";
        connectCkPlot.name =  StringS("HPRF_DI_RX_Connections_Check. Rack: ")  + CONV.IntToString(rackIndex) + StringS(". Enclosure: ") + CONV.IntToString(rackEncIndex);
        ThorDCVAuto::PlotData(connectCkPlot);

        connectCkTRXPlot.xLabel = "Freq MHz";
        connectCkTRXPlot.yLabel = "Error dB";
        connectCkTRXPlot.name =  StringS("HPRF_TRX_Connections_Check. Rack: ") + CONV.IntToString(rackIndex) + StringS(". Enclosure: ") + CONV.IntToString(rackEncIndex);
        ThorDCVAuto::PlotData(connectCkTRXPlot);
    }
}


//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also callGNUplotSVed when user presses reset).
void HPRF_DI_RFChkConnections::TaskCleanup(const utl_IPinML& iPins)
{
    DI_UILB_DisConnect();
    ThorRF& THORRF(*ThorRF::getInstance());
    THORRF.ShutDown();
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void HPRF_DI_RFChkConnections::UpdateCharParams(const utl_IPinML& iPins)
{

    if (!DiagSupportLib::GetCharParameter("Rack", rackNum) || (rackNum < 0) || (rackNum > HPRF_HWSupport::MAX_RACKS))
    {
        cout << "ERROR: Getting Rack Number. Value: " << rackNum << ". Valid values are 0 (All), 1.." << HPRF_HWSupport::MAX_RACKS << "." << endl;
    }

    if (!DiagSupportLib::GetCharParameter("Enclosure", enclosureNum) || (enclosureNum < 0) || (enclosureNum > HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK))
    {
        cout << "ERROR: Getting Enclosure Number. Value: " << enclosureNum << ". Valid values are 0 (All), 1.." << HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK << "." <<  endl;
    }

    if (!DiagSupportLib::GetCharParameter("HPRFSource", sourceNum) || (sourceNum < 0) || (sourceNum > HPRF_HWSupport::MAX_SOURCES_PER_ENCLOSURE))
    {
        cout << "ERROR: Getting Source Number. Value: " << sourceNum << ". Valid values are 0 (All), 1.." << HPRF_HWSupport::MAX_SOURCES_PER_ENCLOSURE << "." <<  endl;
    }



    if (!DiagSupportLib::GetCharParameter("EnablePlots", plotEnabled))
    {
        cout << "ERROR: Getting Plot Parameter: "    <<  plotEnabled  << endl;
    }

    if (!DiagSupportLib::GetCharParameter("StartFreq", startFreq))
    {
        cout << "ERROR: Getting StartFreq ParameteManualMode " <<  startFreq  << ". Setting to 100Mhz." << endl;
        startFreq = 100e6;
    }

    if (!DiagSupportLib::GetCharParameter("StopFreq", stopFreq))
    {
        cout << "ERROR: Getting StopFreq Parameter: "    <<  stopFreq  << ". Setting to 6GHz." << endl;
        startFreq = 6e9;
    }

    if (!DiagSupportLib::GetCharParameter("StepFreq", stepFreq))
    {
        cout << "ERROR: Getting stepFreq Parameter: "    <<  stepFreq  << ". Setting to 100Mhz." << endl;
        stepFreq = 100e6;
    }
/*
    if (!DiagSupportLib::GetCharParameter("MaxHPLevel", MaxHPLevel) ||  (MaxHPLevel > 46))
    {
        cout << "ERROR: Getting MaxHPLevel Parameter: "    <<  MaxHPLevel  << ". Setting to 20." << endl;
        MaxHPLevel = 20;
    }
*/
    if (!DiagSupportLib::GetCharParameter("ManualMode", ManualMode))
    {
        cout << "ERROR: Getting ManualMode Parameter: "    <<   endl;
        ManualMode = true;
    }
}
