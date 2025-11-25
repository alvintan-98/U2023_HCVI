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
// Module : PRISM_PeakExcursion.cpp
// Purpose: Verify AC peak excursion of the PRISM source.
// For detailed description, see
// http://pdeng.ltx.com/projects/Mockingbird/Phase_3_-_Design/DCV/PRISM_DCV_Design.docx
///////////////////////////////////////////////////////////////////////////
#include "PRISM_PeakExcursion.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"         // PRISM registers
#include "../common/PRISM_Cal_Vrf_TestID_Registry.h"
#include "UDSDiagSupport.h"                                  // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "../common/PRISM_DiagUtil.h"
#include "support_lib/prism/config/prismChannelIter.h"
#include <iomanip>
#include <math.h>
#include "DCVDatalog/genericDlog.h"
#include <cfloat>                                               // DBL_MAX
#include "../../../libdiags/DcvUtils/DcvSaveAwav.h"
//#include "dev/UTLPropertyManager.h"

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


}  // namespace

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_PeakExcursion::Execute(const utl_IPinML& iPins)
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
    double freq = 146484.0;
    double sampleRate = 393.216e+6;

    int verbose = 0;
    int nSamples = 131072;  // 2^17 = 128K
    bool saveAwav = false;
    int settleTime = 1000;
    bool LoZTerm = false;
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("settleTime", settleTime);
    DiagSupportLib::GetCharParameter("SaveAwavFile", saveAwav);
    DiagSupportLib::GetCharParameter("Freq1", freq);
    DiagSupportLib::GetCharParameter("LoZTerm", LoZTerm);
    // Workaround for temporary variable bug in GetCharParameter().


    PinML ApDigPins;
    PinML ApSrcPins;
    PRISMDcvUtil::getSrcDigPins(iPins, ApSrcPins, ApDigPins);

    PinML srcPins;
    PinML digPins;
    // Need to filter out only AP pins for datalogging purposes, but for
    // external loopback, both P and N pins are required.
    //PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML digiPins = UTL_GetInternalPinML(ApDigPins);
    PRISMDcvUtil::getSrcDigPins(iPins, PRISMDcvUtil::differential, PRISMDcvUtil::aPins, srcPins, digPins);

    if (verbose)
    {
        std::cout << "DigPins = " << digPins << std::endl;
        std::cout << "SrcPins = " << srcPins << std::endl;
    }

    double const digRanges[] = {2.0, 1.0, 0.2};
    double const vRanges[] = {1.0, 0.5, 0.1};
    unsigned const numVranges = sizeof(vRanges) / sizeof(vRanges[0]);
    double const amplitude[] = {0.500, 0.50, 0.100};
    // Source VCM test points are the same regardless of src / dig voltage range.
    double const srcVcmValues[] = {0.0, 3.3, -1.2};
    unsigned const numSrcVcmValues = sizeof(srcVcmValues) / sizeof(srcVcmValues[0]);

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
    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF); // connect internal loopback
    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_DIFF);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    PRISMDcvUtil::openCalRel(iPins);
    PRISMDcvUtil::openHfToLf(iPins);

    for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
        double vrange = vRanges[vrng];
        for (int term = PRISMDcvUtil::HiZ; term <= PRISMDcvUtil::LoZ; ++term) {
            for (unsigned srcVcmIdx = 0; srcVcmIdx < numSrcVcmValues; ++srcVcmIdx) {
                double srcVcm = srcVcmValues[srcVcmIdx];
                FloatS1D rmsVal(ApDigPins.GetNumPins());
                unsigned N = nSamples;
                double Ff = freq;       // fundamental, or Fourier frequency (for SRC)
                double Fs = sampleRate;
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

                // Set impedance for Source pins to match dig pins, and the
                // driver will scale the ASF accordingly.
                if (term == PRISMDcvUtil::LoZ) {
                    if (showDebug)
                        cout << "SetDUTImpedance = 50" << endl;
                    DSP.SetDUTImpedance(srcPins, 50.0);
                    DSP.SetDUTImpedance(ApDigPins, 50.0);            // 100 ohm unbalanced term
                }
                else {
                    if (showDebug)
                        cout << "SetDUTImpedance = DBL_MAX" << endl;
                    DSP.SetDUTImpedance(srcPins, DBL_MAX);
                    DSP.SetDUTImpedance(ApDigPins, DBL_MAX);
                }

                // Set up AWG
                const char *sinewave   = "SineWave";
                double amp = amplitude[vrng];
                double vr = vrange;
                if (term == PRISMDcvUtil::LoZ) {
                    amp *= 0.5;
                    vr *= 0.5;
                }
                if (showDebug)
                    cout << "sinewave amplitude = " << amp << ", vrange = " << vr << endl;
                DSP.DefineSineWaveform(sinewave, srcPins, amp,
                    0.0 /*Offset*/, Ff /*Frequency*/, 0.0 /*Phase*/, UTL_VOID);
                DSP.SetRange(sinewave, vr);                     // SRC attenuation
                DSP.Select(sinewave, srcPins);                  // Select AWG waveform

                const char *digcapture = "DigCapture";
                DSP.DefineWaveform(digcapture, ApDigPins);
                DSP.SetSampleRate(digcapture, Fs);
                DSP.SetPoints(digcapture, N);
                DSP.SetRange(digcapture, digRanges[vrng]);           // DIG gain
                DSP.Select(digcapture, ApDigPins);

                // Program the source VCM test level, and then program the DIG VCM to buck that
                // voltage, in order to keep the voltage within the digitizer's allowed range.
                double digVal = 0.5 * srcVcm;
                if (term == PRISMDcvUtil::LoZ) {
                    // When term == LoZ, the driver will double the requested
                    // voltage.
                    // TODO:  confirm with scope that source VCM really = 3.3V
                    srcVcm *= 0.5;
                    // Do NOT divide the DIG VCM val by 2 in LoZ term.  The
                    // driver will multiply SRC VCM values by 2, but it does
                    // not re-scale DIG VCM values.
                    //digVal *= 0.5;
                }
                if (showDebug)
                    cout << "src VCM val = " << srcVcm << endl;
                DSP.SetCommonModeOffset(srcPins, srcVcm);
                if (showDebug)
                    cout << "dig VCM val = " << digVal << endl;
                // Disable validation so we can set Digitizer VCM to -3.3V.
                //UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
                //drvMgr->GetDriver("digprism")->GetPropertyManager()->SetPropertyValidation(false);
                DSP.SetCommonModeOffset(digPins, digVal);
                //DSP.SetCommonModeOffset(digPins, 0.0);
                //drvMgr->GetDriver("digprism")->GetPropertyManager()->SetPropertyValidation(true);

                // Prepare() and CPU Start()/Stop()
                DSP.Prepare();
                DSP.Start(srcPins);                                 // Start AWG
                hwc.usDelay().wait(reg.getTag(settleTime).get());   // Wait for AWG to settle
                hwc.usDelay().wait();                               // Wait for all queued tag delays.
                DSP.Start(ApDigPins);                               // Start DIG
                DSP.Wait(ApDigPins);                                // Wait for acquisition completion
                DSP.Stop(ApDigPins);                                // Stop the source AWG DDS and DIG Capture
                // Src will be stopped after Dlog Breakpoint

                // Read the acquired waveform and perform post-processing operation
                FloatM2D MeasData(ApDigPins.GetNumPins(), N);
                DSP.ReadWaveform(digcapture, ApDigPins, MeasData, simData[SITE_1]);

                std::stringstream comment, limitName;
                comment << "VCM = " << srcVcm << "V, "
                    << "Source freq " << Ff
                    << "Hz, Vrange = " << digRanges[vrng] << "V, "
                    << "term = " << PRISMDcvUtil::termNames[term];
                limitName << "PeakExcursion_" << digRanges[vrng] << "V";
                if (term == PRISMDcvUtil::LoZ)
                    limitName << "_LoZ";
                else
                    limitName << "_HiZ";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);

                // Cannot average sine wave (the average will be zero!). Use RMS
                // computation instead.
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
                    rmsVal[chan] = signalRms;

#if 1

                    // Do not calculate THD when doing extended validation; it
                    // requires coherent sampling at each point.
                    UnsignedS NumMeasHarms(6);
                    UnsignedS1D harmLocs(NumMeasHarms);
                    harmLocs = PRISMDcvUtil::Calculate_Harmonic_Locations(Fs, Ff, N,  NumMeasHarms);
                    FloatM SNR_Val, THD_Val, SINAD_Val, SFDR_Val, ENOB_Val, FundAmp_Val, THD_V;
                    FloatS FRes = Fs / N;
                    PRISMDcvUtil::CalcDynamicParams(MeasData[SITE_1][chan], IntS(0), harmLocs,
                        UnsignedS(1), FRes, SNR_Val, THD_Val, SINAD_Val, SFDR_Val,
                        ENOB_Val, FundAmp_Val, THD_V);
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
                        for (unsigned i=0; i<6; ++i)
                            std::cout << "Harmonic " << i+1 << "  = " << harmLocs[i] << std::endl;
                        std::cout << "FundAmp_Val   = " << FundAmp_Val  [SITE_1] << std::endl;
                        std::cout << "THD_Val       = " << THD_Val      [SITE_1] << std::endl;
                        std::cout << "SFDR_Val      = " << SFDR_Val     [SITE_1] << std::endl;
                        std::cout << "SNR_Val       = " << SNR_Val      [SITE_1] << std::endl;
                        std::cout << "SINAD_Val     = " << SINAD_Val    [SITE_1] << std::endl;
                        std::cout << "enob          = " << ENOB_Val     [SITE_1] << std::endl;
                        std::cout << "THD_Vpeak     = " << THD_V    [SITE_1] << std::endl;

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
                        //std::cout << "THD (dB) = " << 10 * log10 (THD) <<std::endl;
                    }
                    if(saveAwav)
                    {
                        std::stringstream fileName;
                        fileName << comment.str() << "_Chan" << chan+1 << ".awav";
                        saveToAwav(MeasData[SITE_1][chan], fileName.str(), comment.str(), sampleRate); //DCV utility
                    }
                }  // for dItr

                testPassed &= PRISMDcvUtil::DLog(
                        /* testID    */ testID,
                        /* utl_IPinML*/ digiPins,
                        /* FloatS1D  */ rmsVal,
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

                {
                    std::stringstream comment1, limitName1;
                    comment1 << "THD, freq = " << Ff <<
                        ", Vrange = " << digRanges[vrng] << "V";
                    limitName1 << "thd_1" ;
                    DiagSupportLib::GetTaskLimits(limitName1.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                    testPassed &= PRISMDcvUtil::DLog(
                            /* testID    */ testID,
                            /* utl_IPinML*/ digiPins,
                            /* FloatS1D  */ THD_Vpeak,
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
            } // for srcVcmIdx
        } // for term
    } // for vrng

    // Use LoZ term to keep DIG inputs close to 0V.
    DSP.SetCommonModeOffset(srcPins, 0.0);
    DSP.SetCommonModeOffset(digPins, 0.0);
    DSP.SetDUTImpedance(srcPins, DBL_MAX);
    DSP.SetDUTImpedance(digPins, 50.0);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    {
        DSP.Disconnect(digPins, DSP_LOOPBACK); // disconnect internal loopback
        DSP.Disconnect(srcPins, DSP_LOOPBACK);
    }
    hwc.usDelay().wait(reg.getTag(settleTime).get());

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
} // end PRISM_ImpedanceTest::Execute

// ---------------------------------------------------------------------------

void PRISM_PeakExcursion::TaskCleanup(const utl_IPinML& iPins)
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

