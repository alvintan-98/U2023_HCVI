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
// Module : PRISM_AmplitudeAccuracy.cpp
// Created: 02/01/2019
// Purpose: Verify Amplitude Accuracy and Flatness are within the instrument
// specification limits.
// Algorithm: Amplitude Accuracy and Flatness are two separate specifications
// in the SVM, but they are covered by a single test in Verify.  Accuracy is
// an absolute spec, and flatness is relative. This test will be designed to
// work with internal loopback as well as the external loopback fingerboard.
// The latter will be a factory-only test. Program the digitizer to take
// 2048 samples at the max rate (400 MHz).  Program the AWG to drive
// a 100 MHz sine wave, with 2.0V P-P amplitude, and connect the loopback
// path (internal loopback for the field, or external loopback for the
// factory mode test).  The connection path should be differential with
// 100ohm balanced term, DIG gain = 1x, and SRC attenuation = bypass.
// Read the captured waveform from the instrument, and use MATH.MagFFT()
// to compute the Peak amplitude (in volts) of the fundamental frequency
// (100 MHz).  Datalog this value with absolute limits.  This is the accuracy.
// Take two more measurements at 100 kHz and 200 MHz, and compute the peak
// amplitude for each.  Datalog these values, again with absolute limits.
// Compute the range (Vmax – Vmin) of the 3 measured values, and datalog
// that as the flatness value for the channel.
// The SVM spec (as of this writing) is +/- 0.5dB, which equates to +/- 5.6%
// in linear units. All channels will be tested in parallel.
// DC and AC cal values will be applied for SRC and DIG
///////////////////////////////////////////////////////////////////////////
#include "PRISM_AmplitudeAccuracy.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"         // PRISM registers
#include "../common/PRISM_Cal_Vrf_TestID_Registry.h"         // for PRISM_vrf_Registry
#include "UDSDiagSupport.h"                                  // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "../common/PRISM_DiagUtil.h"
#include "support_lib/prism/config/prismChannelIter.h"
#include "GNUplotSV.h"
#include <iomanip>
#include <math.h>
#include "DCVDatalog/genericDlog.h"
#include <cfloat>                                               // DBL_MAX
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


// Given an approximate source frequency (tone), determine what are the
// appropriate sample rate, sample size, and actual soure frequency to achieve
// coherent sampling with the PRISM digitizer.  The calculation is partly
// lookup tables, and partly algorithmic, and is based on a spreadsheet model
// provided by Rich Liggiero.  Note that Fs is the _effective_ sample rate;
// for values less than 200 MHz, the driver will automatically select the
// appropriate decimation ratio.
//
// Args
//   Fi - desired source frequency 
//   Fs - Effective digitizer sample rate  (return value)
//   N  - Sample count (power of 2)  (return value)
//   Fi_actual - calculated source frequency to use  (return value)
// All frequencies in Hz
void getSamplingParams(double const Fi, double &Fs, unsigned &N, double &Fi_actual)
{
    // Choose effective sample rate and sample size based on desired source
    // frequency.
    if (Fi >= 100e+3)
        Fs = 393216000.0;
    else
        Fs = 819200.0;

    if (Fi >= 100e+6)
        N = 65536;
    else if (Fi >= 10e+6)
        N = 131072;
    else if (Fi >= 1e+6)
        N = 65536;
    else if (Fi >= 100e+3)
        N = 131072;
    else if (Fi >= 10e+3)
        N = 1024;
    else
        N = 2048;

    // Effective frequency resolution.
    double Fres = (Fs / (1.0*N));
    // Number of waveform cycles
    // rint() rounds 0.5 down, this will round up
    double Mbin = static_cast<int>((Fi/Fres)+0.5);
    Fi_actual = Mbin * Fres;

    if (showDebug) {
        cout << " Fi requested = " << Fi;
        cout << " Fs = " << Fs;
        cout << " N = " << N;
        cout << " Fres = " << Fres;
        cout << " Mbin = " << Mbin;
        cout << " Fi_actual = " << Fi_actual;
        cout << endl;
        if (rint(Mbin) != Mbin)
            cout << "Warning:  Mbin is not integer" << endl;
        if (static_cast<int>((Mbin/2.0)+0.5) == (Mbin/2.0))
            cout << "Warning:  Mbin is not odd" << endl;
        if (Fs > 400e+6)
            cout << "Warning:  Fs is greater than 400 MHz" << endl;
        if (Fs <= (Fi_actual*2.0))
            cout << "Warning:  Fs is less than Nyquist minimum rate" << endl;
        if (rint(Fi_actual/0.25) != (Fi_actual/0.25))
            cout << "Warning:  Fi_actual is not a multiple of 0.25 Hz" << endl;
    }
}

}  // namespace

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_AmplitudeAccuracy::Execute(const utl_IPinML& iPins)
{
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));
    bool testPassed = true;
    int testID = 0;
    double vexpect = 0.0;
    double loLim  = 0.0;
    double hiLim  = 0.0;
    unsigned const MAX_FREQS = 8;
    double freq[MAX_FREQS];
    std::vector<double> freqExtended;
    double sampleRate[MAX_FREQS];
    bool   enablePlot  = false;
    bool   showGrid    = false;
    bool   savePlotPng = false;
    const char * _fname = "PrismAmplitude";

    int numOfTestFreq(4);
    int verbose = 0;
    int nSamples[MAX_FREQS];
    bool isExternalLoopback = false;
    bool saveAwav = false;
    bool useBPins = false;
    int settleTime = 1000;
    bool LoZTerm = false;
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("nSamples1", nSamples[0]);
    DiagSupportLib::GetCharParameter("nSamples2", nSamples[1]);
    DiagSupportLib::GetCharParameter("nSamples3", nSamples[2]);
    DiagSupportLib::GetCharParameter("nSamples4", nSamples[3]);
    DiagSupportLib::GetCharParameter("nSamples5", nSamples[4]);
    DiagSupportLib::GetCharParameter("nSamples6", nSamples[5]);
    DiagSupportLib::GetCharParameter("nSamples7", nSamples[6]);
    DiagSupportLib::GetCharParameter("nSamples8", nSamples[7]);
    DiagSupportLib::GetCharParameter("sampleRate1", sampleRate[0]);
    DiagSupportLib::GetCharParameter("sampleRate2", sampleRate[1]);
    DiagSupportLib::GetCharParameter("sampleRate3", sampleRate[2]);
    DiagSupportLib::GetCharParameter("sampleRate4", sampleRate[3]);
    DiagSupportLib::GetCharParameter("sampleRate5", sampleRate[4]);
    DiagSupportLib::GetCharParameter("sampleRate6", sampleRate[5]);
    DiagSupportLib::GetCharParameter("sampleRate7", sampleRate[6]);
    DiagSupportLib::GetCharParameter("sampleRate8", sampleRate[7]);
    DiagSupportLib::GetCharParameter("settleTime", settleTime);
    DiagSupportLib::GetTaskParameter("isExternalLoopback", isExternalLoopback, false /*default*/);
    DiagSupportLib::GetCharParameter("SaveAwavFile", saveAwav);
    DiagSupportLib::GetCharParameter("useBPins", useBPins);
    DiagSupportLib::GetCharParameter("numOfTestFreq", numOfTestFreq);
    DiagSupportLib::GetCharParameter("Freq1", freq[0]);
    DiagSupportLib::GetCharParameter("Freq2", freq[1]);
    DiagSupportLib::GetCharParameter("Freq3", freq[2]);
    DiagSupportLib::GetCharParameter("Freq4", freq[3]);
    DiagSupportLib::GetCharParameter("Freq5", freq[4]);
    DiagSupportLib::GetCharParameter("Freq6", freq[5]);
    DiagSupportLib::GetCharParameter("Freq7", freq[6]);
    DiagSupportLib::GetCharParameter("Freq8", freq[7]);
    DiagSupportLib::GetCharParameter("enablePlot",  enablePlot);
    DiagSupportLib::GetCharParameter("showGrid",    showGrid);
    DiagSupportLib::GetCharParameter("savePlotPng", savePlotPng);
    DiagSupportLib::GetCharParameter("plotFileNamePrefix", _fname);
    DiagSupportLib::GetCharParameter("LoZTerm", LoZTerm);
    // Workaround for temporary variable bug in GetCharParameter().
    std::string plotFileNamePrefix(_fname);

    if (enablePlot) {
        // Since the test freq's are different when plotting, use a different
        // sequence of test ID numbers.
        testID += 1000000;
        // Build the list of frequencies to test when doing a plot.
        for (int decade=4; decade<9; ++decade) {
            for (int i=0; i<3; ++i) {
                double freq = pow(10, decade);
                // Space the frequencies roughly logarithmically
                double step = 0;
                switch (i) {
                    case 0: step = 1; break;
                    case 1: step = 2; break;
                    case 2: step = 5; break;
                    default:
                        step = 1; break;
                }
                double val = freq * step;
                if (val >= 200e+6)
                    break;
                freqExtended.push_back(val);
            }
        }
        // Extra frequencies requested by Rich.
        freqExtended.push_back(133e6);
        freqExtended.push_back(167e6);
        // And, the 8 frequencies included in the production version of the
        // test.
        for (int i=0; i < numOfTestFreq; ++i)
            freqExtended.push_back(freq[i]);

        std::sort(freqExtended.begin(), freqExtended.end());
    }

    PinML ApDigPins;
    PinML ApSrcPins;
    PRISMDcvUtil::getSrcDigPins(iPins, ApSrcPins, ApDigPins);

    PinML srcPins;
    PinML digPins;
    // Need to filter out only AP pins for datalogging purposes, but for
    // external loopback, both P and N pins are required.
    //PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML digiPins = UTL_GetInternalPinML(ApDigPins);
    // Filter out A-Pins by default or B-Pins if characterization parameter is
    // selected
    if (useBPins)
    {
        PRISMDcvUtil::getSrcDigPins(iPins, PRISMDcvUtil::differential, PRISMDcvUtil::bPins, srcPins, digPins);
    }
    else
    {
        PRISMDcvUtil::getSrcDigPins(iPins, PRISMDcvUtil::differential, PRISMDcvUtil::aPins, srcPins, digPins);
    }

    if (verbose)
    {
        std::cout << "DigPins = " << digPins << std::endl;
        std::cout << "SrcPins = " << srcPins << std::endl;
    }

    double digRanges[] = {2.0, 1.0, 0.2};
    double vRanges[] = {1.0, 0.5, 0.1};
    unsigned const numVranges = sizeof(vRanges) / sizeof(vRanges[0]);
    double amplitude[] = {1.0, 0.5, 0.1};
    //double amplitude[] = {0.8, 0.5, 0.1};

    DCV::GenericDlog::useRegistry(PRISM_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    DSP.SetStaticDCOutput(srcPins, 0.0);  // set the AWG offset level
    DSP.SetCommonModeOffset(srcPins, 0.0);
    DSP.SetCommonModeOffset(digPins, 0.0);

    PRISMDcvUtil::shortHfToLf(iPins);
    PRISMDcvUtil::closeCalRel(iPins);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    if (isExternalLoopback){
        // Proto FB used for loopback does not have an eeprom, so fb check
        // is skipped, but dlog message will appear
        GenericDlog::DLogTestMessage(1,"Fingerboard Check Skipped, Required Fingerboard: LTXC_FB_PRISM_PROTO PN 974-1783");
        DSP.Connect(srcPins+digPins, DSP_TO_DUT, DSP_MODE_DIFF); // connect external loopback
    }
    else {
        DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF); // connect internal loopback
        DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_DIFF);
    }
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    PRISMDcvUtil::openCalRel(iPins);
    PRISMDcvUtil::openHfToLf(iPins);

    for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
        double vrange = vRanges[vrng];
        if (enablePlot)
            numOfTestFreq = freqExtended.size();
        FloatS2D rmsVal(numOfTestFreq,ApDigPins.GetNumPins());
        for (int testFreq = 0; testFreq < numOfTestFreq; ++testFreq)
        {
            // If extended Validation (freq sweep) is enabled, test a large
            // number of frequencies.  Otherwise, test the originally designed
            // 8 frequencies.

            // Sacrifice accuracy to achieve coherent sampling at higher frequencies.
            unsigned N = nSamples[testFreq];
            double Ff = 0.0;  // fundamental, or Fourier frequency (for SRC)
            double Fs = 0.0;  // Digitizer sample rate
            if (enablePlot) {
                getSamplingParams(freqExtended[testFreq], Fs, N, Ff);
                //cout << " #cycles = " << numCycles << " #samples = " << N << " Ff = " << Ff << "  Fs = " << Fs << endl;
            }
            else {
                Ff = freq[testFreq];
                Fs = sampleRate[testFreq];
            }
            FloatM2D simData(ApDigPins.GetNumPins(), N, 0.0);
            FloatS signalRms, nonHarmonicRms, dcVoltage;
            IntS numHarmonics(6);
            // Calculate Sim Data only if in Simulation
            if(isSim())
            {
                FloatS1D sim(N, 0.0);
                // Load array with sine wave data
                for (unsigned n=0; n<N; ++n) {
                    double rad = (Ff*n*(2*M_PI)/Fs);
                    sim[n] = vrange*sin(rad);
                }
                for (int p = 0; p < ApDigPins.GetNumPins(); ++p){
                    simData[SITE_1][p] = sim;
                }
#if 0
                for (int n=0; n<N; ++n) {
                    std::cout << simData[SITE_1][0][n] << ",";
                }
#endif
            }

            // Set up AWG
            const char *sinewave   = "SineWave";
            double amp = amplitude[vrng];
            double vrange_term = vrange;
            if (LoZTerm) {
                amp *= 0.5;
                vrange_term *= 0.5;
            }
            DSP.DefineSineWaveform(sinewave, srcPins, amp, 0.0 /*Offset*/, Ff /*Frequency*/, 0.0 /*Phase*/, UTL_VOID);
            //DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
            DSP.SetRange(sinewave, vrange_term);                                     // SRC attenuation
            DSP.Select(sinewave, srcPins);                                           // Select AWG waveform

            // Set up DIG
            const char *digcapture = "DigCapture";
            DSP.DefineWaveform(digcapture, ApDigPins);
            // TODO:  Set impedance for Source pins to match dig pins, and the
            // driver will scale the ASF accordingly.
            if (LoZTerm) {
                DSP.SetDUTImpedance(srcPins, 50.0);
                DSP.SetDUTImpedance(ApDigPins, 50.0);                                       // 100 ohm balanced term
            }
            else {
                DSP.SetDUTImpedance(srcPins, DBL_MAX);
                DSP.SetDUTImpedance(ApDigPins, DBL_MAX);                                       // High-impedance
            }
            DSP.SetSampleRate(digcapture, Fs);
            DSP.SetPoints(digcapture, N);
            DSP.SetRange(digcapture, digRanges[vrng]);                                        // DIG gain
            DSP.Select(digcapture, ApDigPins);                                         // Select DIG waveform

            // Prepare() and CPU Start()/Stop()
            DSP.Prepare();
            DSP.Start(srcPins);                                             // Start AWG
            hwc.usDelay().wait(reg.getTag(settleTime).get());               // Wait for AWG to settle
            hwc.usDelay().wait();                                           // Wait for all queued tag delays.
            DSP.Start(ApDigPins);                                           // Start DIG
            DSP.Wait(ApDigPins);                                            // Wait for acquisition completion
            DSP.Stop(ApDigPins);                                            // Stop the source AWG DDS and DIG Capture
            // Src is stopped after Dlog Breakpoint

            // Read the acquired waveform and perform post-processing operation
            FloatM2D MeasData(ApDigPins.GetNumPins(), N);
            DSP.ReadWaveform(digcapture, ApDigPins, MeasData, simData[SITE_1]);

            std::stringstream comment, limitName;
            comment << "AC Amplitude Accuracy," << Ff <<
                "Hz, Vrange = " << digRanges[vrng] << "V";
            // Set Dlog limits per frequency tested, unless operating in plot
            // mode, where the first limit set applies to all points tested.
            int limitIdx = 1;
            if (!enablePlot)
                limitIdx = (testFreq + 1);
            limitName << "amplitude_accuracy_" << limitIdx << "_"
                << digRanges[vrng] << "V";
            if (LoZTerm)
                limitName << "_LoZ";
            else
                limitName << "_HiZ";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);

            // Cannot average sine wave (the average will be zero!). Use RMS
            // computation instead.
            FloatS1D totalHarmonicsDistortion(ApDigPins.GetNumPins());
            FloatS1D THD_Vpeak(ApDigPins.GetNumPins());
            int chan(0);
            for (DigChannelGroupIter dItr(iPins.GetFilteredTesterBusResource()); !dItr.atEnd(); ++dItr, ++chan)
            {
                // Old way to compute THD. This causes issues at higher
                // frequencies (100MHz+) because the DFTHarmonics() API does
                // not apply aliasing
                FloatS1D DftHarmonics;
                DftHarmonics = MATH.DFTHarmonics(MeasData[SITE_1][chan],
                Ff, Fs, numHarmonics, signalRms,
                nonHarmonicRms, dcVoltage);
                rmsVal[testFreq][chan] = signalRms;

                double sumOfSquares = (DftHarmonics[3]*DftHarmonics[3]) + (DftHarmonics[6]*DftHarmonics[6]) +
                    (DftHarmonics[9]*DftHarmonics[9]) + (DftHarmonics[12]*DftHarmonics[12]) +
                    (DftHarmonics[15]*DftHarmonics[15]);
                double squareOfFirstHarm = (DftHarmonics[0]*DftHarmonics[0]);
                //double THD = 10 * log10(sumOfSquares/squareOfFirstHarm);
                double THD = (sumOfSquares/squareOfFirstHarm);
                totalHarmonicsDistortion[chan] = THD;
#if 1

                // Do not calculate THD when doing extended validation; it
                // requires coherent sampling at each point.
                if (!enablePlot) {
                    UnsignedS NumMeasHarms(6);
                    UnsignedS1D harmLocs(NumMeasHarms);
                    harmLocs = PRISMDcvUtil::Calculate_Harmonic_Locations(Fs, Ff, N,  NumMeasHarms);
                    FloatM SNR_Val, THD_Val, SINAD_Val, SFDR_Val, ENOB_Val, FundAmp_Val, THD_V;
                    FloatS FRes = Fs / N;
                    PRISMDcvUtil::CalcDynamicParams(MeasData[SITE_1][chan], IntS(0), harmLocs, UnsignedS(1), FRes, SNR_Val, THD_Val, SINAD_Val, SFDR_Val, ENOB_Val,FundAmp_Val, THD_V);
                    THD_Vpeak[chan] = THD_V[SITE_1];
                    if (verbose == 1)
                    {
                        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                        Core::Register &reg(hwc.getRegister());
                        reg.setResource(*dItr);
                        unsigned decim = (reg.read(GLBLMODE) & GLBLMODE_DEC) >> GLBLMODE_DEC_OFFSET;
                        std::cout << "CalcDynamicParams()\n";
                        std::cout << "chan " << chan << " rsrc " << (*dItr) << std::endl;
                        std::cout << "Sample Freq = " << Fs << std::endl;
                        std::cout << "Source Freq = " << Ff << std::endl;
                        std::cout << "nSamples    = " << N << std::endl;
                        std::cout << "decimation stages  = " << decim << std::endl;
                        std::cout << "Harmonic 1  = " << harmLocs[0] << std::endl;
                        std::cout << "Harmonic 2  = " << harmLocs[1] << std::endl;
                        std::cout << "Harmonic 3  = " << harmLocs[2] << std::endl;
                        std::cout << "Harmonic 4  = " << harmLocs[3] << std::endl;
                        std::cout << "Harmonic 5  = " << harmLocs[4] << std::endl;
                        std::cout << "Harmonic 6  = " << harmLocs[5] << std::endl;
                        std::cout << "FundAmp_Val   = " << FundAmp_Val  [SITE_1] << std::endl;
                        std::cout << "THD_Val       = " << THD_Val      [SITE_1] << std::endl;
                        std::cout << "SFDR_Val      = " << SFDR_Val     [SITE_1] << std::endl;
                        std::cout << "SNR_Val       = " << SNR_Val      [SITE_1] << std::endl;
                        std::cout << "SINAD_Val     = " << SINAD_Val    [SITE_1] << std::endl;
                        std::cout << "enob          = " << ENOB_Val     [SITE_1] << std::endl;
                        std::cout << "THD_Vpeak     = " << THD_V    [SITE_1] << std::endl;

                    }
                }
#endif

                if (verbose >= 2)
                {
                    std::cout << "Channel : " << chan + 1 << std::endl;
                    std::cout << "Source Freq = " << Ff << std::endl;
                    std::cout << "Sample Freq = " << Fs << std::endl;
                    std::cout << "Signal Vp = " << signalRms <<std::endl;
                    std::cout << "Non Harmonic RMS = " << nonHarmonicRms <<std::endl;
                    std::cout << "D.C. Voltage = " << dcVoltage <<std::endl;
                    std::cout << "Peak Amplitude of 1st harmonic (Ft) = " << DftHarmonics[0] <<std::endl;
                    std::cout << "Peak Amplitude of 2nd harmonic (Ft) = " << DftHarmonics[3] <<std::endl;
                    std::cout << "Peak Amplitude of 3rd harmonic (Ft) = " << DftHarmonics[6] <<std::endl;
                    std::cout << "Peak Amplitude of 4th harmonic (Ft) = " << DftHarmonics[9] <<std::endl;
                    std::cout << "Peak Amplitude of 5th harmonic (Ft) = " << DftHarmonics[12] <<std::endl;
                    std::cout << "Peak Amplitude of 6th harmonic (Ft) = " << DftHarmonics[15] <<std::endl;
                    std::cout << "THD (dB) = " << 10 * log10 (THD) <<std::endl;
                }
                if(saveAwav)
                {
                    std::stringstream fileName;
                    fileName << comment.str() << "_Chan" << chan+1 << ".awav";
                    saveToAwav(MeasData[SITE_1][chan], fileName.str(), comment.str(), sampleRate[testFreq]); //DCV utility
                }
            }

            testPassed &= PRISMDcvUtil::DLog(
                    /* testID    */ testID,
                    /* utl_IPinML*/ digiPins,
                    /* FloatS1D  */ rmsVal[testFreq],
                    /* expected  */ vexpect,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ comment.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
            testID+=100;

            if (!enablePlot) {
                std::stringstream comment1, limitName1;
                comment1 << "Total Harmonic Distortion (THD), " << Ff <<
                    ", Vrange = " << digRanges[vrng] << "V";
                limitName1 << "thd_limits_" << (testFreq+1);
                DiagSupportLib::GetTaskLimits(limitName1.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                testPassed &= PRISMDcvUtil::DLog(
                        /* testID    */ testID,
                        /* utl_IPinML*/ digiPins,
                        /* FloatS1D  */ THD_Vpeak/*totalHarmonicsDistortion*/,
                        /* expected  */ vexpect,
                        /* loLim     */ TR_NO_FLOAT,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ comment1.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR
                        );
            }
            DSP.Stop(srcPins);
            testID+=100;
        } // for testFreq

        if ((enablePlot)) {
            // int seriesIndex = 0;
            int chan = 0;
            utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
            Core::Resource digPinsRsrc(digiPins.GetFilteredTesterBusResource());
            StringS1D headers(ApDigPins.GetNumPins()+1, "");
            headers[0] = "X";
            double lowerLimitdB = 20 * log10(loLim * 0.707) - 3.0;
            double upperLimitdB = 20 * log10(hiLim * 0.707) + 1.0;
            FloatS2D data(ApDigPins.GetNumPins() + 1, numOfTestFreq, 0.0);
            for (LTXC::PHX_PRISM::DigChannelGroupIter dItr(digPinsRsrc); !dItr.atEnd(); ++dItr) {
                ostringstream buff;
                buff << "Chan " << chan ;
                headers[chan+1] = buff.str().c_str();
                for (int f = 0; f < numOfTestFreq; ++f) {
                    // index 0 (of major dimention) is always the x-axis data
                    data[0][f] = freqExtended[f];
                    // rmsVal[] is really Vpeak.  Convert to dB volts RMS
                    data[chan+1][f] = 20*log10(0.707 * rmsVal[f][chan]);
                }
                ++chan;
            }  // for dItr

            // write data to text file
            std::string outFileName("/tmp/Amplitude_vs_Freq.txt");
            PRISMDcvUtil::WriteSVArray(data, headers, outFileName, "\t");
            std::string cmd = PRISMDcvUtil::composePlotCmd(data, outFileName, 0 /*lines*/,
                0.9 * freqExtended[0], 1.1 * freqExtended[numOfTestFreq-1],   // xMin and xMax, Hz
                lowerLimitdB, upperLimitdB);      // yMin and yMax in dB

            ostringstream buff;
            buff << "Amplitude Accuracy, Vrange " << digRanges[vrng] ;
            PRISMDcvUtil::xyPlot(cmd.c_str(),
                outFileName.c_str(),
                "Freq, Hz",          // x-axis label
                "dB",                // y-axis label
                buff.str().c_str(),  // title
                true,                // logarithmic scale for X
                false);              // logarithmic scale for Y
        }  // enablePlot

        // Calculate flatness for collected data
        FloatS1D Vmax(ApDigPins.GetNumPins(), -1);
        FloatS1D Vmin(ApDigPins.GetNumPins(), 999);
        FloatS1D flatness(ApDigPins.GetNumPins());
        for (int chan(0); chan < ApDigPins.GetNumPins(); ++chan)
        {
            for (int i = 0; i < numOfTestFreq; ++i)
            {
                if (rmsVal[i][chan] < Vmin[chan])
                    Vmin[chan] = rmsVal[i][chan];
                if (rmsVal[i][chan] > Vmax[chan])
                    Vmax[chan] = rmsVal[i][chan];
            }
            flatness[chan] = Vmax[chan] - Vmin[chan];
            if (showDebug) {
                std::cout << "Max[Chan" << chan << "] = " << Vmax[chan] << std::endl;
                std::cout << "Min[Chan" << chan << "] = " << Vmin[chan] << std::endl;
                std::cout << "Range[Chan" << chan << "] = " << flatness[chan] << std::endl;
            }
        }

        std::stringstream comment2, limitName2;
        comment2 << "Amplitude Flatness, Vrange = " << digRanges[vrng] << "V";
        limitName2 << "amplitude_flatness_limits_" << digRanges[vrng] << "V";
        DiagSupportLib::GetTaskLimits(limitName2.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
        testPassed &= PRISMDcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ digiPins,
                /* FloatS1D  */ flatness,
                /* expected  */ vexpect,
                /* loLim     */ TR_NO_FLOAT,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ comment2.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR
                );
        testID+=1000;
    } // for vrng

    // Use LoZ term to keep DIG inputs close to 0V.
    DSP.SetDUTImpedance(srcPins, DBL_MAX);
    DSP.SetDUTImpedance(digPins, 50);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    if (isExternalLoopback)
        DSP.Disconnect(srcPins+digPins, DSP_TO_DUT); // disconnect external loopback
    else {
        DSP.Disconnect(digPins, DSP_LOOPBACK); // disconnect internal loopback
        DSP.Disconnect(srcPins, DSP_LOOPBACK);
    }
    hwc.usDelay().wait(reg.getTag(settleTime).get());

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
} // end PRISM_ImpedanceTest::Execute

// ---------------------------------------------------------------------------

void PRISM_AmplitudeAccuracy::TaskCleanup(const utl_IPinML& iPins)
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



