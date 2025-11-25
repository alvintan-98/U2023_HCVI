/*************************************************************************\
* (c) Copyright 2018-2019, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_Loopback.cpp
//
// Purpose: This file contains the source code for the AWG-DIG internal
// loopback check/verify and the external loopback using the PRISM loopback
// fingercard. The test will drive 100 kHz sine wave from SRC into the
// DIG (all channels in parallel), with source range = bypass, DIG gain = 1,
// and Hi-Z termination.  The waveform amplitude will be unique per channel
// (within a single board), to help detect cross-talk problems, ranging
// from 50mV to 150mV P-P. The verify tasks will have tighter limits since
// they will run with calibrated values.
//
//
// Author: Sukhjot Bassi
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_Loopback.h"
#include "config/phx_prism/PRISMGlobals.h"                      // for MAX_CHANNELS_PER_SEGMENT
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"            // PRISM registers
#include "../check/PRISM_Check_TestID_Registry.h"                        // for PRISM_ck_Registry
#include "PRISM_Cal_Vrf_TestID_Registry.h"                        // for PRISM_ck_Registry
#include "PRISM_DiagUtil.h"
#include "UnisonDiag.h"
#include "support_lib/prism/config/prismChannelIter.h"
#include "support_lib/prism/config/prismBoardCalData.h"
#include "support_lib/prism/config/prismConfigSupport.h"        // for getPairChannelRsrcItem()
#include "GNUplotSV.h"
#include "../../../libdiags/DcvUtils/DcvSaveAwav.h"
#include <iomanip>
#include <math.h>
#include <cfloat>                                               // DBL_MAX

//#define PRISM_DEBUG
// #ifdef PRISM_DEBUG
// static int showDebug(1);
// #else
// static int showDebug(0);
// #endif

using namespace LTXC;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace PHX_PRISM;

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

LTXC::DCVAPI::DiagStatus PRISM_Loopback::Execute(const utl_IPinML& iPins)
{
    int nSamples = 65536;
    int testID = 0;
    bool testPassed = true;
    int verbose = 0;
    int dcvMode = 0;
    bool isExternalLoopback = false;
    bool saveAwav = false;
    double amplitude[3] = { 0.80, 0.40, 0.08};
    double frequency = 100853.34;


    double sampleRate = 1.00007936e+6;

    bool   enablePlot  = false;
    bool   showGrid    = false;
    bool   savePlotPng = false;
    const char * _fname = "PrismLoopback";
    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Ch1Freq", frequency);
    DiagSupportLib::GetCharParameter("SaveAwavFile", saveAwav);
    DiagSupportLib::GetCharParameter("enablePlot",  enablePlot);
    DiagSupportLib::GetCharParameter("showGrid",    showGrid);
    DiagSupportLib::GetCharParameter("savePlotPng", savePlotPng);
    DiagSupportLib::GetCharParameter("plotFileNamePrefix", _fname);
    // Workaround for temporary variable bug in GetCharParameter().
    std::string plotFileNamePrefix(_fname);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetTaskParameter("isExternalLoopback", isExternalLoopback, false /*default*/);

    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(PRISM_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    if (isExternalLoopback)
    {
            // Proto FB used for loopback does not have an eeprom, so fb check
            // is skipped, but dlog message will appear
            GenericDlog::DLogTestMessage(1,"Fingerboard Check Skipped, Required Fingerboard: LTXC_FB_PRISM_PROTO PN 974-1783");
    }

    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource awgPinsRsrc("AWGPRISM");
    awgPinsRsrc &= allPinsRsrc;
    Core::Resource digPinsRsrc("DIGPRISM");
    digPinsRsrc &= allPinsRsrc;

    for (int conn=PRISMDcvUtil::sePlus; conn <= PRISMDcvUtil::differential; ++conn) {
        PRISMDcvUtil::connectType _conn = static_cast<PRISMDcvUtil::connectType>(conn);
        UTL::PinML srcPins;
        UTL::PinML digPins;
        PRISMDcvUtil::getSrcDigPins(iPins, _conn, PRISMDcvUtil::aPins, srcPins, digPins);
        // Set AWG VCM to 0V and DIG VCM to 0V.  Call generic driver APIs first,
        // and diag utils second, because diag utils write directly to hdw and may
        // invalidate the driver cache.
        DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
        DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
        DSP.SetStaticDCOutput(srcPins, 0.0);  // set the AWG offset level
        DSP.SetCommonModeOffset(srcPins, 0.0);
        DSP.SetCommonModeOffset(digPins, 0.0);
        PRISMDcvUtil::forceZero(iPins);
        hwc.usDelay().wait(reg.getTag(settleTime).get());

        if (!isExternalLoopback)
        {
            // For internal loopback, it is required to connect the SRC
            // loopback path before the DIG loopback path.  Using two
            // sequential driver calls ensures this.
            PRISMDcvUtil::shortHfToLf(iPins);
            PRISMDcvUtil::closeCalRel(iPins);
            switch (conn) {
                case PRISMDcvUtil::sePlus:
                    // Connect loopback path (AWG to DIG SE+ via MEMS relays) for all selected pins.
                    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_SE);
                    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_SE);
                    break;
                case PRISMDcvUtil::seMinus:
                    // Connect loopback path (AWG to DIG SE- via MEMS relays) for all selected pins.
                    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_SE);
                    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_SE);
                    break;
                case PRISMDcvUtil::differential:
                    // Connect loopback path (AWG to DIG DIFF via MEMS relays) for all selected pins.
                    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    break;
                default: break;
            }
            PRISMDcvUtil::openCalRel(iPins);
            PRISMDcvUtil::openHfToLf(iPins);
        }
        else
        {
            // External loopback path can be connected all at once, with a
            // single driver call.
            switch (conn) {
                case PRISMDcvUtil::sePlus:
                    // Connect loopback path (AWG to DIG SE+ via loopback fingerboard) for all selected pins.
                    DSP.Connect(srcPins+digPins, DSP_TO_DUT, DSP_MODE_SE);
                    break;
                case PRISMDcvUtil::seMinus:
                    // Connect loopback path (AWG to DIG SE- via loopback fingerboard) for all selected pins.
                    DSP.Connect(srcPins+digPins, DSP_TO_DUT, DSP_MODE_SE);
                    break;
                case PRISMDcvUtil::differential:
                    // Connect loopback path (AWG to DIG DIFF via loopback fingerboard) for all selected pins.
                    DSP.Connect(srcPins+digPins, DSP_TO_DUT, DSP_MODE_DIFF);
                    break;
                default: break;
            }
        }
        hwc.usDelay().wait(reg.getTag(settleTime).get());

        double digRanges[] = {2.0, 1.0, 0.2};
        double vRanges[] = {1.0, 0.5, 0.1};
        unsigned const numVranges = sizeof(vRanges) / sizeof(vRanges[0]);

        DSP.SetDUTImpedance(digPins, DBL_MAX);  // Hi-z impedance
        for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
            double vrange = vRanges[vrng];
            //PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);
            double vexpect = 0.0;
            double loLim  = 0.0;
            double hiLim  = 0.0;
            stringstream limitName;
            limitName << PRISMDcvUtil::connectNames[conn] << "_vrng" << vrange << "V";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);

            // Set up Awg
            StringS swave("SineWave100kHz");
            DSP.DefineSineWaveform(swave, srcPins, amplitude[vrng] /*80% Fullscale Amplitude*/, 0, frequency, 0, UTL_VOID);
            DSP.SetRange(swave, vRanges[vrng]);
            DSP.Select(swave, srcPins);

            // Set up Dig
            StringS const digWaveform("DIGCapture");
            DSP.DefineWaveform(digWaveform, digPins);
            DSP.SetRange(digWaveform,digRanges[vrng]);
            DSP.SetSampleRate(digWaveform, sampleRate);
            DSP.SetPoints(digWaveform, nSamples);
            DSP.Select(digWaveform, digPins);   // associate waveform with pins

            // Prepare and start execution
            DSP.Prepare();
            DSP.Start(srcPins);
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            hwc.usDelay().wait();
            DSP.Start(digPins);
            DSP.Wait(digPins);
            DSP.Stop(digPins);
            // Src is stopped after datalog breakpoint
            hwc.usDelay().wait(reg.getTag(settleTime).get());

            FloatM2D digData(digPins.GetNumPins() /*NumPins*/, nSamples);
            FloatM2D simData(digPins.GetNumPins() /*NumPins*/, nSamples, vexpect);
            DSP.ReadWaveform(digWaveform, digPins, digData, simData[SITE_1]);

            // While the comment text will vary per pin, the limits are the same, so test ID is the same.
            int index = -1;
            for (LTXC::PHX_PRISM::DigChannelGroupIter dItr(digPinsRsrc); !dItr.atEnd(); ++dItr)
            {
                //std::cout << "*dItr = " << *dItr <<std::endl;
                stringstream comment;
                int chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId(dItr.getFirstResourceItem());
                int slot = dItr.getFirstResourceItem().getSlotId();
                comment << "Frequency =" << frequency << "Hz, " << PRISMDcvUtil::connectNames[conn] << ", Vrange = " << vrange*2 << "V";
                ++index;
                if (conn == PRISMDcvUtil::differential)
                    ++index;

                if(saveAwav)
                {
                    stringstream fileName;
                    fileName << comment.str() << "_Slot" << slot << "_Chan" << chan+1 << ".awav";                    
                    saveToAwav(digData[SITE_1][index], fileName.str(), comment.str(), sampleRate); //DCV utility
                }

                FloatM1D resultfft = MATH.DFTHarmonics(digData[SITE_1][index], frequency, sampleRate, IntS(6) /*numHarms*/);
                if (isSim())
                  resultfft[SITE_1][0] = simData[SITE_1][0][0];

                if (verbose == 2)
                {
                    std::cout << "DFTHarmonics[0] = " << resultfft[0] << std::endl;
                    std::cout << "DFTHarmonics[1] = " << resultfft[1] << std::endl;
                    std::cout << "DFTHarmonics[2] = " << resultfft[2] << std::endl;
                    std::cout << "DFTHarmonics[3] = " << resultfft[3] << std::endl;
                    std::cout << "DFTHarmonics[4] = " << resultfft[4] << std::endl;
                }
                /*bool testPassed =*/ DCV::GenericDlog::DLog(
                                                         testID,
                                                         slot,
                                                         chan+1,
                                                         resultfft[SITE_1][0],
                                                         vexpect,
                                                         loLim,
                                                         hiLim,
                                                         DCV::DLOG_SCALE_AUTO,
                                                         DCV::DLOG_UNIT_VOLT,
                                                         comment.str().c_str());
            }  // for DigChannelGroupIter 

            if (enablePlot) {
                ostringstream filename, title;
                // Create file in current directory.
                title << vrange*2.0 << "V"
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
                int chan = 0;
                for (LTXC::PHX_PRISM::DigChannelGroupIter dItr(digPinsRsrc); !dItr.atEnd(); ++dItr)
                {
                    ostringstream buff;
                    buff << " Chan " << chan ;
                    plotSV.PlotYSeries(seriesIndex,
                        digData[SITE_1][chan],
                        (1.0 / sampleRate) ,  //X_Increment
                        StringS(buff.str().c_str()));
                    if (conn == PRISMDcvUtil::differential)
                        chan += 2;
                    else
                        ++chan;
                }

                if( savePlotPng )
                    plotSV.DoPlot((filename.str().c_str()));
                else
                    plotSV.DoPlot();
                plotSV.Close();
            } // enablePlot
            ++testID;
            DSP.Stop(srcPins);
            // Test all three Vranges for diff connect path only
            if (conn == PRISMDcvUtil::differential)
                continue;
            break;
        } // vrng loop

        // Use LoZ term to keep DIG inputs close to 0V.
        DSP.SetDUTImpedance(digPins, 50);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        // Open all loopback and cal bus switches
        if (isExternalLoopback) {
            DSP.Disconnect(digPins, DSP_TO_DUT);
            DSP.Disconnect(srcPins, DSP_TO_DUT);
        }
        else {
            DSP.Disconnect(digPins, DSP_LOOPBACK);
            DSP.Disconnect(srcPins, DSP_LOOPBACK);
        }
        hwc.usDelay().wait(reg.getTag(settleTime).get());
    } // Conn loop
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void PRISM_Loopback::TaskCleanup(const utl_IPinML& iPins)
{
    // Open all loopback and cal bus switches, stop DDS tone.
    PRISMDcvUtil::disconnectAll(iPins);
}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_FreqSweep::Execute(const utl_IPinML& iPins)
{
    int nSamples = 131072;
    int testID = 0;
    bool testPassed = true;
    int verbose = 0;
    int dcvMode = 0;
    bool isExternalLoopback = false;
    double amplitude[3] = { 0.80, 0.40, 0.08};
    double testFreq[12] = { 100e3, 200e3, 500e3, 1e6, 2e6, 5e6, 10e6, 20e6, 50e6, 100e6, 150e6, 200e6};

    double sampleRate = 400e6;
    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetTaskParameter("isExternalLoopback", isExternalLoopback, false /*default*/);

    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(PRISM_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    if (isExternalLoopback)
    {
            // Proto FB used for loopback does not have an eeprom, so fb check
            // is skipped, but dlog message will appear
            GenericDlog::DLogTestMessage(1,"Fingerboard Check Skipped, Required Fingerboard: LTXC_FB_PRISM_PROTO PN 974-1783");
    }

    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource awgPinsRsrc("AWGPRISM");
    awgPinsRsrc &= allPinsRsrc;
    Core::Resource digPinsRsrc("DIGPRISM");
    digPinsRsrc &= allPinsRsrc;

    for (int conn=PRISMDcvUtil::sePlus; conn <= PRISMDcvUtil::differential; ++conn) {
        PRISMDcvUtil::connectType _conn = static_cast<PRISMDcvUtil::connectType>(conn);
        if (conn != PRISMDcvUtil::differential)
            continue;
        UTL::PinML srcPins;
        UTL::PinML digPins;
        PRISMDcvUtil::getSrcDigPins(iPins, _conn, PRISMDcvUtil::aPins, srcPins, digPins);
        // Set AWG VCM to 0V and DIG VCM to 0V.  Call generic driver APIs first,
        // and diag utils second, because diag utils write directly to hdw and may
        // invalidate the driver cache.
        DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
        DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
        DSP.SetStaticDCOutput(srcPins, 0.0);  // set the AWG offset level
        DSP.SetCommonModeOffset(srcPins, 0.0);
        DSP.SetCommonModeOffset(digPins, 0.0);
        PRISMDcvUtil::forceZero(iPins);
        hwc.usDelay().wait(reg.getTag(settleTime).get());

        if (!isExternalLoopback)
        {
            switch (conn) {
                case PRISMDcvUtil::sePlus:
                    // Connect loopback path (AWG to DIG SE+ via MEMS relays) for all selected pins.
                    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_SE);
                    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_SE);
                    break;
                case PRISMDcvUtil::seMinus:
                    // Connect loopback path (AWG to DIG SE- via MEMS relays) for all selected pins.
                    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_SE);
                    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_SE);
                    break;
                case PRISMDcvUtil::differential:
                    // Connect loopback path (AWG to DIG DIFF via MEMS relays) for all selected pins.
                    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    break;
                default: break;
            }
        }
        else // External Loopback
        {
            switch (conn) {
                case PRISMDcvUtil::sePlus:
                    // Connect loopback path (AWG to DIG SE+ via loopback fingerboard) for all selected pins.
                    DSP.Connect(srcPins+digPins, DSP_TO_DUT, DSP_MODE_SE);
                    break;
                case PRISMDcvUtil::seMinus:
                    // Connect loopback path (AWG to DIG SE- via loopback fingerboard) for all selected pins.
                    DSP.Connect(srcPins+digPins, DSP_TO_DUT, DSP_MODE_SE);
                    break;
                case PRISMDcvUtil::differential:
                    // Connect loopback path (AWG to DIG DIFF via loopback fingerboard) for all selected pins.
                    DSP.Connect(srcPins+digPins, DSP_TO_DUT, DSP_MODE_DIFF);
                    break;
                default: break;
            }
        }
        hwc.usDelay().wait(reg.getTag(settleTime).get());

        double digRanges[] = {2.0, 1.0, 0.2};
        double vRanges[] = {1.0, 0.5, 0.1};
        unsigned const numVranges = sizeof(vRanges) / sizeof(vRanges[0]);

        DSP.SetDUTImpedance(digPins, DBL_MAX);  // Hi-z impedance
        for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
            double vrange = vRanges[vrng];
            //PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);
            double vexpect = 0.0;
            double loLim  = 0.0;
            double hiLim  = 0.0;
            stringstream limitName;
            limitName << PRISMDcvUtil::connectNames[conn] << "_vrng" << vrange*2.0 << "V";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);

            for (int test = 0; test < 12; ++test)
            {
                std::stringstream waveformName;
                waveformName << "TestSweep";
                DSP.DefineSineWaveform(waveformName.str().c_str(), srcPins, amplitude[vrng] /*80% Fullscale Amplitude*/, 0, testFreq[test], 0, UTL_VOID);
                DSP.SetRange(waveformName.str().c_str(),vRanges[vrng]);
                DSP.Select(waveformName.str().c_str(), srcPins);

                // Set up Dig
                StringS const digWaveform("DIGCapture");
                DSP.DefineWaveform(digWaveform, digPins);
                DSP.SetRange(digWaveform,digRanges[vrng]);
                DSP.SetSampleRate(digWaveform, sampleRate);
                DSP.SetPoints(digWaveform, nSamples);
                DSP.Select(digWaveform, digPins);   // associate waveform with pins

                // Prepare and start execution
                DSP.Prepare();
                DSP.Start(srcPins);
                hwc.usDelay().wait(reg.getTag(settleTime).get());
                hwc.usDelay().wait();
                DSP.Start(digPins);
                DSP.Wait(digPins);
                DSP.Stop(digPins);
                // Src is stopped after datalog breakpoint
                hwc.usDelay().wait(reg.getTag(settleTime).get());

                FloatM2D digData(digPins.GetNumPins() /*NumPins*/, nSamples);
                FloatM2D simData(digPins.GetNumPins() /*NumPins*/, nSamples, vexpect);
                DSP.ReadWaveform(digWaveform, digPins, digData, simData[SITE_1]);

                // While the comment text will vary per pin, the limits are the same, so test ID is the same.
                for (LTXC::PHX_PRISM::DigChannelGroupIter dItr(digPinsRsrc); !dItr.atEnd(); ++dItr)
                {
                    //std::cout << "*dItr = " << *dItr <<std::endl;
                    stringstream comment;
                    int chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId(dItr.getFirstResourceItem());
                    comment << "Frequency =" << testFreq[test] << "Hz, " << PRISMDcvUtil::connectNames[conn] << " Vrange = " << vrange*2 << "V";
                    int index(chan);
                    if (conn == PRISMDcvUtil::differential)
                        ++index;

                    FloatM1D resultfft = MATH.DFTHarmonics(digData[SITE_1][index], testFreq[test], sampleRate, IntS(6) /*numHarms*/);
                    if (isSim())
                        resultfft[SITE_1][0] = simData[SITE_1][0][0];

                    if (verbose == 2)
                    {
                        std::cout << "DFTHarmonics[0] = " << resultfft[0] << std::endl;
                        std::cout << "DFTHarmonics[1] = " << resultfft[1] << std::endl;
                        std::cout << "DFTHarmonics[2] = " << resultfft[2] << std::endl;
                        std::cout << "DFTHarmonics[3] = " << resultfft[3] << std::endl;
                        std::cout << "DFTHarmonics[4] = " << resultfft[4] << std::endl;
                    }
                    int slot = dItr.getFirstResourceItem().getSlotId();
                    /*bool testPassed =*/ DCV::GenericDlog::DLog(
                            testID,
                            slot,
                            chan+1,
                            resultfft[SITE_1][0],
                            vexpect,
                            loLim,
                            hiLim,
                            DCV::DLOG_SCALE_AUTO,
                            DCV::DLOG_UNIT_VOLT,
                            comment.str().c_str());
                }
                ++testID;
                DSP.Stop(srcPins);
                // Test all three Vranges for diff connect path only
                if (conn == PRISMDcvUtil::differential)
                    continue;
                break;
            }
        } // vrng loop

        // Use LoZ term to keep DIG inputs close to 0V.
        DSP.SetDUTImpedance(digPins, 50);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        // Open all loopback and cal bus switches
        if (isExternalLoopback) {
            DSP.Disconnect(digPins, DSP_TO_DUT);
            DSP.Disconnect(srcPins, DSP_TO_DUT);
        }
        else {
            DSP.Disconnect(digPins, DSP_LOOPBACK);
            DSP.Disconnect(srcPins, DSP_LOOPBACK);
        }
        hwc.usDelay().wait(reg.getTag(settleTime).get());
    } // Conn loop
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void PRISM_FreqSweep::TaskCleanup(const utl_IPinML& iPins)
{
    // Open all loopback and cal bus switches, stop DDS tone.
    PRISMDcvUtil::disconnectAll(iPins);
}

// ---------------------------------------------------------------------------
