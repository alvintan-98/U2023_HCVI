// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author:M Collins
// Date: July 20, 2020
// File: HPRF_DI_RFChkEVM.cpp
// Description: HPRF DI Connections Check

#include <Unison.h>
#include "DCVBase.h"
#include "dev/DcvTaskBase.h"
#include "DiagCommonSupport.h"        // for WriteSVArray
#include "GNUplotSV.h"
#include "UDSDiagSupport.h"
#include "HPRF_DI_ChkIDRegistry.h"      // for localRegistry[]
#include "thor_driver/Support/HPRF_HWSupport.h"
#include "HPRF_DI_RFChkEVM.h"
#include "HPRF_DI_Utility.h"
#include "thor_driver/ThorDCVAuto/thordcvauto.h"

using namespace std;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace LTXC;
using namespace LTXC::HPRF_HWSUPPORT;

namespace
{
GNUPlotSV* plotRefData(0);
GNUPlotSV* plotConstellation(0);
GNUPlotSV* plotSampledData(0);
GNUPlotSV* plotTimeDomain(0);
GNUPlotSV* plotFreqDomain(0);



DCV::GenericDlog *pDatalogger1;
DCV::UnisonDlog *pDatalogger;
LTXC::DCVAPI::DiagStatus DlogBool;


static StringS ThorPortNames[24]{"HPRF1", "HPRF2", "HPRF3", "HPRF4", "RX1", "RX2", "RX3", "RX4", "RX5", "RX6", "RX7", "RX8", "RX9", "RX10", "RX11", "RX12", "RX13", "RX14", "RX15", "RX16", "TRX1", "TRX2", "TRX3", "TRX4"};
//Char parameters
int rackNum;
int enclosureNum;
int sourceNum;
bool plotEnabled;
int rackIndex;
int rackEncIndex;
int slot = 232;

//optimal levels for best EVM
double evmFreq = 5e9;
bool firstPass = true;
};

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void HPRF_DI_RFChkEVM::InitParams(const utl_IPinML& pins)
{

}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void HPRF_DI_RFChkEVM::TaskSetup(const utl_IPinML& ipins)
{
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
LTXC::DCVAPI::DiagStatus HPRF_DI_RFChkEVM::Execute(const utl_IPinML&  ipins)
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


    if (sourceNum < 0 || sourceNum > HPRF_HWSupport::MAX_SOURCES_PER_ENCLOSURE)
    {
        std::stringstream errorMsg;
        errorMsg << "Invalid source number (" << sourceNum << "), valid range is 1.." << HPRF_HWSupport::MAX_SOURCES_PER_ENCLOSURE;
        pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
        return DIAGSTATUS_FAIL;
    }

    ThorRF& THORRF(*ThorRF::getInstance());
    THORRF.setDcvCbitPins();
    for (rackIndex = 1; rackIndex <= HPRF_HWSupport::MAX_RACKS; ++rackIndex)
    {
        for (rackEncIndex = 1; rackEncIndex <= HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK; ++rackEncIndex)
        {
            //Redo Skew if new rack
            firstPass = true;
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
                CheckEVM(THORRF);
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
} //HPRF_DI_RFChkEVM::Execute


void HPRF_DI_RFChkEVM::CheckEVM(ThorRF& THORRF)
{
    bool DcvTrace = false;

    const int     numSrcPorts = 4;
    const int     numMsrPorts = 5;
    static THOR_PORT ThorSrcPorts[numSrcPorts] = { HPRF1, HPRF2, HPRF3, HPRF4 };
    static THOR_PORT ThorMsrPorts[numSrcPorts][numMsrPorts] =
    {
        { TRX1, RX1,  RX2,  RX9,  RX10 },
        { TRX2, RX13, RX14, RX3,  RX4  },
        { TRX3, RX5,  RX6,  RX15, RX16 },
        { TRX4, RX11, RX12, RX7,  RX8  },
    };

    double bestSrcLevel(0);
    double bestMsrLevel(0);
    double bestRxSrcLevel(0);
    double bestTRxSrcLevel(0);
    double bestRxMsrLevel(0);
    double bestTRxMsrLevel(0);
    double bestTimeSkew(0);
    double bestRxTimeSkew(0);
    double bestTRxTimeSkew(0);
    double bestPhaseSkew(0);
    double bestRxPhaseSkew(0);
    double bestTRxPhaseSkew(0);
    double bestGainSkew(0);
    double bestRxGainSkew(0);
    double bestTRxGainSkew(0);

    // Read Waveform Files
    FloatM1D iDataM1D, qDataM1D, refDataM1D;
    ReadDataFile(iDataM1D, "/ltx/unison/dcv/misc/rf32/iData.bin");
    ReadDataFile(qDataM1D, "/ltx/unison/dcv/misc/rf32/qData.bin");
    ReadDataFile(refDataM1D, "/ltx/unison/dcv/misc/rf32/refData.bin");

    StringS plotTitleString =  "Ref Data. Rack: " +  CONV.IntToString(rackIndex) +  ". Enclosure: " + CONV.IntToString(rackEncIndex);
    StringS fileName =  "_Reference_Data_Rack:" +  CONV.IntToString(rackIndex) +  "_Enclosure:" + CONV.IntToString(rackEncIndex);
    plotRefData = new GNUPlotSV(fileName, plotTitleString);

    plotTitleString =  "Constellation Data. Rack: " +  CONV.IntToString(rackIndex) +  ". Enclosure: " + CONV.IntToString(rackEncIndex);
    fileName =  "ConstellationData_Rack:" +  CONV.IntToString(rackIndex) +  "_Enclosure:" + CONV.IntToString(rackEncIndex);
    plotConstellation = new GNUPlotSV(fileName, plotTitleString);

    plotTitleString =  "Sampled Data Rack: " +  CONV.IntToString(rackIndex) +  ". Enclosure: " + CONV.IntToString(rackEncIndex);
    fileName =  "SampleData_Rack:" +  CONV.IntToString(rackIndex) +  "_Enclosure:" + CONV.IntToString(rackEncIndex);
    plotSampledData = new GNUPlotSV(fileName, plotTitleString);

    plotTitleString =  "Time Domain Rack: " +  CONV.IntToString(rackIndex) +  ". Enclosure: " + CONV.IntToString(rackEncIndex);
    fileName =  "TimeData_Rack:" +  CONV.IntToString(rackIndex) +  "_Enclosure:" + CONV.IntToString(rackEncIndex);
    plotTimeDomain = new GNUPlotSV(fileName, plotTitleString);

    plotTitleString =  "Frequency Domain. Rack: " +  CONV.IntToString(rackIndex) +  ". Enclosure: " + CONV.IntToString(rackEncIndex);
    fileName =  "FreqData_Rack:" +  CONV.IntToString(rackIndex) +  "_Enclosure:" + CONV.IntToString(rackEncIndex);
    plotFreqDomain = new GNUPlotSV(fileName, plotTitleString);


    plotRefData->SetPersist();
    plotConstellation->SetPersist();
    plotConstellation->SetLinesPointsStyle(1); // 0=line, 1=point, 2=linepoint(default)
    plotSampledData->SetPersist();
    plotTimeDomain->SetPersist();
    plotFreqDomain->SetPersist();
    plotFreqDomain->SetTitle("EVM. Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(rackEncIndex) + ".");
    plotFreqDomain->SetXLabel("Freq [Hz]");
    plotFreqDomain->SetYLabel("Power Level [dBm]");


    for (int srcPinIndex = 0; srcPinIndex < 4; ++srcPinIndex)
    {
        if ((sourceNum != 0) && (sourceNum != srcPinIndex + 1))
            continue;
        if (DcvTrace)
            cout << "Setting Thor Source: " << ThorPortNames[int(ThorSrcPorts[srcPinIndex])] << " to -100dB." << endl;
        THORRF.Source(ThorSrcPorts[srcPinIndex],  -100.0,  1e9, 0.01);

        for (int msrPinIndex = 0; msrPinIndex < 5; ++msrPinIndex)
        {
            if (DcvTrace)
                cout << "Connect UILB Thor DI Check. Rack: " << rackIndex << ". Enclosure: " << rackEncIndex << ".\t" << ThorPortNames[int(ThorSrcPorts[srcPinIndex])] << " to " <<  ThorPortNames[int(ThorMsrPorts[srcPinIndex][msrPinIndex])] << endl;
            DI_UILB_Connect(ThorSrcPorts[srcPinIndex], ThorMsrPorts[srcPinIndex][msrPinIndex], rackIndex, rackEncIndex);
            TIME.Wait(0.1);


            //The EVM has different Skew numbers for Rx and Trx
            if (msrPinIndex > 0)
            {
                bestSrcLevel =   bestRxSrcLevel;
                bestMsrLevel =   bestRxMsrLevel;
                bestTimeSkew = bestRxTimeSkew;
                bestPhaseSkew = bestRxPhaseSkew;
                bestGainSkew = bestRxGainSkew;
            } else
            {
                bestSrcLevel =   bestTRxSrcLevel;
                bestSrcLevel =   bestTRxMsrLevel;
                bestTimeSkew = bestTRxTimeSkew;
                bestPhaseSkew = bestTRxPhaseSkew;
                bestGainSkew = bestTRxGainSkew;
            }

            double bestEVM = 100000;
            FloatS EVM;

            //If first time through on this rack redo the TRx and RX skews
            //Find optimal Source and measure levels
            double srcLevelStart = -10;
            double srcLevelStop = 8;
            double msrLevelStart = -20;
            double msrLevelStop = 10;
            if (msrPinIndex < 2)
            {
                for (double srcLevel = srcLevelStart; srcLevel <= srcLevelStop; srcLevel = srcLevel + 2)
                {
                    for (double msrLevel = msrLevelStart; msrLevel <= msrLevelStop; msrLevel = msrLevel + 5)
                    {
                        EVM = MeasureEvm(THORRF,  ThorSrcPorts[srcPinIndex],  ThorMsrPorts[srcPinIndex][msrPinIndex], iDataM1D, qDataM1D, refDataM1D, srcLevel, msrLevel, 0.0, 0.0, 0.0, false);
                        if (EVM < bestEVM)
                        {
                            bestEVM = EVM;
                            bestSrcLevel = srcLevel;
                            bestMsrLevel = msrLevel;
                            if (DcvTrace)
                                cout << "Finding best levels. Best EVM: " << bestEVM  << "\tSrc Level: " << srcLevel   <<   "\tMsr Level: " << msrLevel  << endl;
                        }
                    }
                }
            }

            if (firstPass)
            {
                 //Time Skew
                double timeSkew = 0;
                double timeSkewStart = -800e-12;
                double timeSkewStop = 800e-12;
                double timeSkewStep = 5e-12;
                bestEVM = 100000;
                for (timeSkew = timeSkewStart; timeSkew <= timeSkewStop; timeSkew = timeSkew + timeSkewStep)
                {
                    EVM = MeasureEvm(THORRF,  ThorSrcPorts[srcPinIndex],  ThorMsrPorts[srcPinIndex][msrPinIndex], iDataM1D, qDataM1D, refDataM1D, bestSrcLevel, bestMsrLevel, timeSkew, 0.0, 0.0, false);
                    if (EVM < bestEVM)
                    {
                        bestEVM = EVM;
                        bestTimeSkew = timeSkew;
                        if (DcvTrace)
                            cout << "SrcLvl: " <<  bestSrcLevel      << "\tMsrLvl: " << bestMsrLevel  << "\tbestTimeSkew: " << bestTimeSkew << "\tBestEVM: " << bestEVM   << endl;
                    }
                }

                //Phase Skew
                double phaseSkew = 0;
                double phaseSkewStart = -1;
                double phaseSkewStop = 1;
                double phaseSkewStep = 0.005;
                bestEVM = 100000;
                for (phaseSkew = phaseSkewStart; phaseSkew <= phaseSkewStop; phaseSkew = phaseSkew + phaseSkewStep)
                {
                    EVM = MeasureEvm(THORRF,  ThorSrcPorts[srcPinIndex],  ThorMsrPorts[srcPinIndex][msrPinIndex], iDataM1D, qDataM1D, refDataM1D, bestSrcLevel, bestMsrLevel, bestTimeSkew, phaseSkew, 0.0, false);
                    if (EVM < bestEVM)
                    {
                        bestEVM = EVM;
                        bestPhaseSkew = phaseSkew;
                        if (DcvTrace)
                            cout << "SrcLvl: " <<  bestSrcLevel      << "\tMsrLvl: " << bestMsrLevel  << "\tbestTimeSkew: " << bestTimeSkew << "\tbestPhaseSkew: " << bestPhaseSkew << "\tBestEVM: " << bestEVM   << endl;
                    }
                }

                //Waveform Gain Skew
                double gainSkew = 0;
                double gainSkewStart = -5;
                double gainSkewStop = +5;
                double gainSkewStep = 0.05;
                bestEVM = 100000;
                for (gainSkew = gainSkewStart; gainSkew <= gainSkewStop; gainSkew = gainSkew + gainSkewStep)
                {
                    EVM = MeasureEvm(THORRF,  ThorSrcPorts[srcPinIndex],  ThorMsrPorts[srcPinIndex][msrPinIndex], iDataM1D, qDataM1D, refDataM1D, bestSrcLevel, bestMsrLevel, bestTimeSkew, bestPhaseSkew, gainSkew, false);
                    if (EVM < bestEVM)
                    {
                        bestEVM = EVM;
                        bestGainSkew = gainSkew;
                        if (DcvTrace)
                            cout << "SrcLvl: " <<  bestSrcLevel      << "\tMsrLvl: " << bestMsrLevel  << "\tbestTimeSkew: " << bestTimeSkew << "\tbestPhaseSkew: " << bestPhaseSkew << "\tGain Skew: " << gainSkew << "\tBestEVM: " << bestEVM   << endl;
                    }
                }
            } //if first pass

            //If first measure port save the TRX Skews
            if (msrPinIndex == 0)
            {
                bestTRxSrcLevel = bestSrcLevel;
                bestTRxMsrLevel = bestMsrLevel;
                bestTRxTimeSkew = bestTimeSkew;
                bestTRxPhaseSkew = bestPhaseSkew;
                bestTRxGainSkew = bestGainSkew;

            } else //save the RX Skews and kill the Skew calculation for the rest of the rack
            {
                firstPass =   false;
                bestRxSrcLevel = bestSrcLevel;
                bestRxMsrLevel = bestMsrLevel;
                bestRxTimeSkew = bestTimeSkew;
                bestRxPhaseSkew = bestPhaseSkew;
                bestRxGainSkew = bestGainSkew;
            }

            EVM = MeasureEvm(THORRF,  ThorSrcPorts[srcPinIndex],  ThorMsrPorts[srcPinIndex][msrPinIndex], iDataM1D, qDataM1D, refDataM1D, bestSrcLevel, bestMsrLevel, bestTimeSkew, bestPhaseSkew, bestGainSkew, plotEnabled);
            if (DcvTrace)
                cout << "SrcLvl: " <<  bestSrcLevel      << "\tMsrLvl: " << bestMsrLevel  << "\tbestTimeSkew: " << bestTimeSkew << "\tbestPhaseSkew: " << bestPhaseSkew << "\tBest Gain Skew: " << bestGainSkew << "\tBestEVM: " << EVM   << endl;

            double limitTarget, limitLow, limitHigh;
            unsigned int testID = 1000;

            DiagSupportLib::GetTaskLimits("HPRF_DI_ChkEVM", limitTarget, limitLow, limitHigh, 0.0, -10, 10.0);
            StringS dLogComment = "EVM. Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(rackEncIndex) + ". SRC Port: " + ThorPortNames[int(ThorSrcPorts[srcPinIndex])] + ". MSR Port: " + ThorPortNames[int(ThorMsrPorts[srcPinIndex][msrPinIndex])] + ". Freq: " + CONV.FloatToString(evmFreq);
            pDatalogger1->DLog(int(testID), slot, srcPinIndex + 1, double(EVM), limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_NONE, dLogComment, 4);

            //Turn Source Off
            THORRF.Source(ThorSrcPorts[srcPinIndex],  -100.0,  1e9, 0.01);
        } //For measure Pin
    } //For source pin

    plotRefData->Close();
    plotConstellation->Close();
    plotSampledData->Close();
    plotTimeDomain->Close();
    plotFreqDomain->Close();

    delete plotRefData;
    delete plotConstellation;
    delete plotSampledData;
    delete plotTimeDomain;
    delete plotFreqDomain;

} //CheckEVM


FloatS HPRF_DI_RFChkEVM::MeasureEvm(ThorRF& THORRF, const ThorPortS& sourcePort, const ThorPortS& measurePort, FloatM1D& iDataM1D, FloatM1D& qDataM1D, FloatM1D& refDataM1D, double srcLevel, double msrLevel, double timeSkew, double phaseSkew, double amplitudeSkew, bool doPlot)
{
    double sampleRate = 80.0e6;  //based on loaded waveforms. do not change
    double sampleRateMsr = 80.0e6;
    int numSamples = 8192;

    FloatS freq = evmFreq;
    FloatS resBW = 500;
    IntS averages = 512;
    double ifFreq = -20.0e6;
    FloatM1D timeDomain(numSamples);

    StringS waveName = "EVMWave";
    IntS loops = 1024;
    FloatS evm;
/*
   //If the waveform is not deleted it will reuse the old waveform.
    PinML rf32Pins  =  "Slot228_RF_1 + Slot228_RF_5 + Slot228_RF_11 + Slot228_RF_15 + Slot229_RF_26 + Slot229_RF_18 + Slot229_RF_28 + Slot229_RF_20";
    StringS1D waveNames = RF.GetWaveforms(rf32Pins);
    for (int index = 0; index < waveNames.GetSize(); ++index) {
        RF.DeleteWaveform(waveNames[index]);
    }
*/

    //Delete the waveform
    ThorDCVAuto::TestPins testPins = ThorDCVAuto::GetDcvTestPins(rackIndex, rackEncIndex);
    PinML rf32SrcPin(testPins.srcHp.c_str());
    StringS1D waveNames = RF.GetWaveforms(rf32SrcPin);
    for (int index = 0; index < waveNames.GetSize(); ++index) {
        RF.DeleteWaveform(waveNames[index]);
    }

    FloatM1D iDataSkewedM1D = iDataM1D;
    FloatM1D qDataSkewedM1D = qDataM1D;

    // deskew
    SkewIQ(iDataSkewedM1D, qDataSkewedM1D, sampleRate, timeSkew);
    QuadraturePhaseCorrection(iDataSkewedM1D, qDataSkewedM1D, phaseSkew);
    qDataSkewedM1D *=   (100.0 + amplitudeSkew) / 100.0;

    THORRF.SourceMod(sourcePort, srcLevel, freq, waveName, iDataSkewedM1D, qDataSkewedM1D, sampleRate, loops);
    TIME.Wait(0.005);
    timeDomain = THORRF.MeasureUser(measurePort, SCALAR, msrLevel, freq, ifFreq, sampleRateMsr, numSamples, averages, RF_DATA_CALIBRATED);
    if (doPlot)
    {
        THORRF.SourceMod(sourcePort, srcLevel, freq, waveName, iDataSkewedM1D, qDataSkewedM1D, sampleRate, loops);
        timeDomain = THORRF.MeasureUser(measurePort, SCALAR, msrLevel, freq, ifFreq, sampleRateMsr, numSamples, averages, RF_DATA_CALIBRATED);
    }
    FloatS1D SampleDataS1D(timeDomain[SITE_1]);

    //Calculate EVM
    FloatS SymbolsS = 16;
    FloatS1D RefIdealS1D(refDataM1D[SITE_1]);
    FloatS2D ConstellationS2D(SymbolsS * 52, 2);
    FloatS1D rDataS1D(refDataM1D[SITE_1]);

    evm = EVM.OfdmEvm(SampleDataS1D, RefIdealS1D, sampleRateMsr, SymbolsS, ConstellationS2D);
    if (doPlot)
    {
        StringS plotString =  ThorPortNames[int(sourcePort)] + " -> " + ThorPortNames[int(measurePort)] + ". Freq: " +  CONV.FloatToString(freq);
        //plotRefData->PlotYSeries(0, RefIdealS1D);
        //plotSampledData->PlotYSeries(0, SampleDataS1D);
        //plotTimeDomain->PlotTimeDomain(0, SampleDataS1D, sampleRateMsr, plotString)
        //plotFreqDomain->PlotdBm(0, SampleDataS1D, sampleRateMsr, plotString);
        //Frequency Domain
        int numPoints = SampleDataS1D.GetSize();
        FloatS1D FreqDomainData(numPoints / 2);
        double lArray[numPoints];
        double lArray2[numPoints / 2];
        svFloatS1D2dArray(SampleDataS1D, lArray);
        LogdBm(numPoints, 50.0, lArray, lArray2);
        dArray2svFloatS1D(lArray2, FreqDomainData);
        plotFreqDomain->PlotYSeries(0, FreqDomainData, 1 / sampleRateMsr, plotString);
        plotConstellation->PlotXYSeries(0, ConstellationS2D,  plotString);
    }

    //Delete the waveform, before exit
    waveNames = RF.GetWaveforms(rf32SrcPin);
    for (int index = 0; index < waveNames.GetSize(); ++index) {
        RF.DeleteWaveform(waveNames[index]);
    }

    return evm;
}

void HPRF_DI_RFChkEVM::SkewIQ(const FloatM1D& i_ary, FloatM1D& q_ary, const FloatM& sample_rate, const FloatM& skew_seconds)
{
    UnsignedS array_size = i_ary.GetSize();
    FloatM slope = skew_seconds * (sample_rate / FloatM((unsigned)array_size)) * 2.0 * MATH.Rad(FloatM(180.0));
    FloatM offset = 0.0;  //slope;
    FloatM1D phase_ramp(array_size / 2);

    phase_ramp = MATH.GenerateRamp(array_size / 2, offset, slope * array_size / 2 + offset);

    FloatM1D cos_ary = MATH.Cos(phase_ramp);
    FloatM1D sin_ary = MATH.Sin(phase_ramp);
    FloatM1D cplx_ary(array_size);

    VP.Pick(cos_ary, 0, 1, cplx_ary, 0, 2, array_size / 2);
    VP.Pick(sin_ary, 0, 1, cplx_ary, 1, 2, array_size / 2);

    q_ary = MATH.FFT(q_ary);
    FloatM1D dc_nyq(2);
    dc_nyq.Slice(0, 1) = FloatM1D(q_ary.Slice(0, 1));

    q_ary = MATH.ComplexMultiply(q_ary, cplx_ary);
    q_ary.Slice(0, 1) = dc_nyq;
    q_ary = MATH.InverseFFT(q_ary);
} //  HPRF_DI_RFChkEVM::SkewIQ

void HPRF_DI_RFChkEVM::QuadraturePhaseCorrection(FloatM1D& i_ary, FloatM1D& q_ary, FloatM phasedeg)
{
    if (phasedeg != 0.0)
    {
        i_ary = i_ary - q_ary * MATH.Sin(MATH.Rad(phasedeg));
        q_ary = q_ary * MATH.Cos(MATH.Rad(phasedeg));
    }
} // HPRF_DI_RFChkEVM::QuadraturePhaseCorrection

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also callGNUplotSVed when user presses reset).
void HPRF_DI_RFChkEVM::TaskCleanup(const utl_IPinML& iPins)
{
    DI_UILB_DisConnect();
    ThorRF& THORRF(*ThorRF::getInstance());
    THORRF.ShutDown();
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void HPRF_DI_RFChkEVM::UpdateCharParams(const utl_IPinML& iPins)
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
        cout << "ERROR: Getting Source Number. Value: " << sourceNum << ". Valid values are 0 (All), 1.." << HPRF_HWSupport::MAX_SOURCES_PER_ENCLOSURE << endl;
    }

    if (!DiagSupportLib::GetCharParameter("EVMFreq", evmFreq) || (evmFreq < 100e6) || (evmFreq > 6e9))
    {
        cout << "ERROR: Getting EVM Frequency. Value: "    <<  evmFreq  << endl;
        cout << "\tSetting EVM Frequency to 5.0GHz." << endl;
        evmFreq = 5.0e9;
    }

    if (!DiagSupportLib::GetCharParameter("EnablePlots", plotEnabled))
    {
        cout << "ERROR: Getting Plot Parameter: "    <<  plotEnabled  << endl;
        cout << "\tSetting Plot Enabled False." << endl;
        plotEnabled = false;
    }
}


BoolS HPRF_DI_RFChkEVM::ReadDataFile(FloatM1D& dataM1D, StringS const& dataFileNameS)
{
    BoolS statusS = true;
    FloatS1D dataS1D;

    IntS FileHandle = IO.Open(dataFileNameS, "r");
    if (!FileHandle)
    {
        cout << "ERROR: Unable To Open File " << dataFileNameS << endl;
        throw TaskIncompleteException("Unable to Open Data File", __FILE__, __LINE__);
        statusS = false;
    } else
    {
        ConvertFromS conversion_type = NO_CONVERT;
        IntS bytesS = IO.Inquire(FileHandle);

        conversion_type = BIG_ENDIAN_FLOAT;
        IntS elements = bytesS / 4;

        dataS1D.Resize(elements);
        statusS = IO.Read(FileHandle, dataS1D, conversion_type);
        IO.Close(FileHandle);

        dataM1D = dataS1D;
        statusS = true;
    }
    return statusS;
}

