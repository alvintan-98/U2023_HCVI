/*************************************************************************\
* (c) Copyright 2018-2019, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Author : Sukhjot Bassi
// Module : PRISM_ImpedanceTest.cpp
// Created: 01/24/2019
// Purpose: Uses internal loopback to force a DC voltage into the Dig through
// different impedance selections.
//
//
///////////////////////////////////////////////////////////////////////////
#include "PRISM_ImpedanceTest.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"              // PRISM registers
#include "DcvPmu.h"
#include "PRISM_Check_TestID_Registry.h"                          // for PRISM_ck_Registry
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "../common/PRISM_DiagUtil.h"
#include "support_lib/prism/config/prismChannelIter.h"
#include "GNUplotSV.h"
#include <iomanip>
#include <math.h>
#include <cfloat>                                               // DBL_MAX
#include "DCVDatalog/genericDlog.h"
#include "../../../libdiags/DcvUtils/DcvSaveAwav.h"

//#define PRISM_DEBUG
#ifdef PRISM_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

using namespace std;
using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace PHX_PRISM;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;

// ---------------------------------------------------------------------------

namespace
{
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }
}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_ImpedanceTest::Execute(const utl_IPinML& iPins)
{
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));
    bool testPassed = true;
    int testID = 0;
    double vexpect = 0.0;
    double loLim  = 0.0;
    double hiLim  = 0.0;
    double expectPeakV[4] = { .800, .400, .600, .600 };
    bool   enablePlot  = false;
    bool   showGrid    = false;
    bool   savePlotPng = false;
    const char * _fname = "PrismImpedance";

    double freq = 100e3;
    int verbose = 0;
    int nSamples = 32768;
    double sampleRate = 400e6;
    bool saveAwav = false;
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("freq", freq);
    DiagSupportLib::GetCharParameter("SaveAwavFile", saveAwav);
    DiagSupportLib::GetCharParameter("enablePlot",  enablePlot);
    DiagSupportLib::GetCharParameter("showGrid",    showGrid);
    DiagSupportLib::GetCharParameter("savePlotPng", savePlotPng);
    DiagSupportLib::GetCharParameter("plotFileNamePrefix", _fname);
    // Workaround for temporary variable bug in GetCharParameter().
    std::string plotFileNamePrefix(_fname);

    DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Connect in differential loopback with DIG gain=1 and SRC range=Bypass
    PRISMDcvUtil::forceZero(iPins);
    DSP.SetDUTImpedance(digPins, 50.0);
    PRISMDcvUtil::closeCalRel(iPins);
    PRISMDcvUtil::shortHfToLf(iPins);
    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF);
    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_DIFF);
    PRISMDcvUtil::openHfToLf(iPins);
    PRISMDcvUtil::openCalRel(iPins);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    DSP.SetStaticDCOutput(srcPins, 0.0);  // set the AWG offset level
    DSP.SetCommonModeOffset(srcPins, 0.0);
    DSP.SetCommonModeOffset(digPins, 0.0);
    hwc.usDelay().wait(reg.getTag(settleTime).get());

    for (int term= PRISMDcvUtil::HiZ; term <= PRISMDcvUtil::termMinus; ++term) {
        // Following a meeting with Hoai Vo and Dave Leip on 5/7/2019, the
        // algorithm was changed to close both termination relays when
        // operating in SE+ or SE- config.  The change in termination will be
        // achieved by opening the plus or minus loopback path.
        PRISMDcvUtil::connectType conn = PRISMDcvUtil::differential;
        switch (term) {
            case PRISMDcvUtil::HiZ:
            case PRISMDcvUtil::LoZ:
                conn = PRISMDcvUtil::differential;
                break;
            case PRISMDcvUtil::termPlus:
                conn = PRISMDcvUtil::sePlus;
                break;
            case PRISMDcvUtil::termMinus:
                conn = PRISMDcvUtil::seMinus;
                break;
        }
        PRISMDcvUtil::shortHfToLf(iPins);
        PRISMDcvUtil::closeCalRel(iPins);
        PRISMDcvUtil::connectLoopback(iPins, true, conn, PRISMDcvUtil::fullLoop);
        PRISMDcvUtil::openCalRel(iPins);
        PRISMDcvUtil::openHfToLf(iPins);
        hwc.usDelay().wait(reg.getTag(settleTime).get());

        if (term == PRISMDcvUtil::HiZ)
            PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ );
        else
            PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ );
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        FloatM2D simData(digPins.GetNumPins() /*NumPins*/, nSamples, 0/*vexpect*/);
        // Calculate Sim Data only if in Simulation
        if(isSim())
        {
            FloatS1D sim(nSamples);
            // Load array with sine wave data
            for (int n=0; n<nSamples; ++n) {
                double rad = n*((2*3.14159)/nSamples);
                sim[n] = expectPeakV[term] *sin(rad);
            }
            for (int p = 0; p < digPins.GetNumPins(); ++p)
                simData[SITE_1][p] = sim;
        }
        const char *sinewave   = "SineWave";
        DSP.DefineSineWaveform(sinewave, srcPins, .400/*Amplitude=400mV P-P*/, 0.0 /*Offset*/, freq /*Frequency=100kHz*/, 0.0 /*Phase*/, UTL_VOID);
        DSP.SetRange(sinewave, 1.0);
        DSP.Select(sinewave, srcPins);

        const char *digcapture = "DigCapture";
        DSP.DefineWaveform(digcapture, digPins);
        DSP.SetSampleRate(digcapture, sampleRate);
        DSP.SetPoints(digcapture, nSamples);
        DSP.SetRange(digcapture,2.0);
        DSP.Select(digcapture, digPins);                                     // Select DIG waveform

        DSP.Prepare();
        DSP.Start(srcPins);                                                  // Start AWG
        hwc.usDelay().wait(reg.getTag(settleTime).get());                    // Wait for AWG to settle
        DSP.Start(digPins);                                                  // Start DIG
        DSP.Wait(digPins);                                                   // Wait for acquisition completion
        DSP.Stop(digPins);
        // Stop the src after datalog breakpoint

        // Read the acquired waveform and perform post-processing opeartion
        FloatM2D MeasData(digPins.GetNumPins(), nSamples);
        DSP.ReadWaveform(digcapture, digPins, MeasData, simData[SITE_1]);
        // Cannot average sine wave (the average will be zero!). Use RMS
        // computation instead.
        FloatS1D peakVal(1);
        for (int chan(0); chan < digPins.GetNumPins(); ++chan)
        {
            FloatM1D resultfft = MATH.DFTHarmonics(MeasData[SITE_1][chan], freq, sampleRate, IntS(6) /*numHarms*/);
            peakVal = resultfft[SITE_1][0];
            std::stringstream comment, limitName;
            comment << "SRC to DIG, " << PRISMDcvUtil::termNames[term];
            if(saveAwav)
            {
                std::stringstream fileName;
                fileName << comment.str() << "_Chan" << chan+1 << ".awav";
                saveToAwav(MeasData[SITE_1][chan], fileName.str(), comment.str(), sampleRate); //DCV utility
            }
            limitName << PRISMDcvUtil::termNames[term] << "_limits";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
            utl_IPinML digiPin = UTL_GetInternalPinML(digPins[chan]);
            testPassed &= PRISMDcvUtil::DLog(
                    /* testID    */ testID,
                    /* utl_IPinML*/ digiPin,
                    /* FloatS1D  */ peakVal,
                    /* expected  */ vexpect,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ comment.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
        } // for chan

        if (enablePlot) {
            ostringstream filename, title;
            // Create file in current directory.
            title << "Impedance_" << PRISMDcvUtil::termNames[term]
                << "_" << PRISMDcvUtil::connectNames[conn] << ".png";
            filename << plotFileNamePrefix
                << "_" << title.str() << ".png";
            GNUPlotSV   plotSV(StringS(filename.str().c_str()), StringS(title.str().c_str()));
            if (savePlotPng) {
                // gnuplot will use an x11 terminal to render
                // graphics - X11 is profiled to be ~15%
                // faster that wxt for large arrays ( > 1M )
                plotSV.SetTerminal(true);
            }
            else {
                // Default Terminal Mode will be wxt - wxt is
                // a better terminal with more control
                // functions in persist mode
                plotSV.SetPersist(true);
            }

            plotSV.SetXLabel("Time");
            plotSV.SetYLabel("Volts");
            plotSV.SetGrid(showGrid);
            // LinesPointsStyle, 0=line, 1=point, 2=linepoint
            int ySize = 1;
            //plotSV.SetLinesPointsStyle(1);
            StringS1D XYheader(ySize, "Header");

            int seriesIndex = 0;
            utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
            Core::Resource digPinsRsrc(digiPins.GetFilteredTesterBusResource());
            int chan = 0;
            for (LTXC::PHX_PRISM::DigChannelGroupIter dItr(digPinsRsrc); !dItr.atEnd(); ++dItr)
            {
                ostringstream buff;
                buff << "Chan " << chan ;
                plotSV.PlotYSeries(seriesIndex,
                    MeasData[SITE_1][chan],
                    (1.0 / sampleRate) ,  //X_Increment
                    StringS(buff.str().c_str()));
                ++chan;
            }

            if( savePlotPng )
                plotSV.DoPlot((filename.str().c_str()));
            else
                plotSV.DoPlot();
            plotSV.Close();
        }

        ++testID;

        DSP.Stop(srcPins);
        testID+=10;
    } // for term
    // Use LoZ term to keep DIG inputs close to 0V.
    DSP.SetDUTImpedance(digPins, 50);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    DSP.Disconnect(digPins, DSP_LOOPBACK); // disconnect internal loopback
    DSP.Disconnect(srcPins, DSP_LOOPBACK);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
} // end PRISM_ImpedanceTest::Execute

// ---------------------------------------------------------------------------

void PRISM_ImpedanceTest::TaskCleanup(const utl_IPinML& iPins)
{
    if (showDebug)
        std::cout << __PRETTY_FUNCTION__ << std::endl;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
}

// ---------------------------------------------------------------------------
