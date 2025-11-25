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
// Created: 02/11/2019
// Purpose:
// Algorithm:
///////////////////////////////////////////////////////////////////////////
#include "PRISM_NoiseDensity.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"         // PRISM registers
#include "../check/PRISM_Check_TestID_Registry.h"            // for PRISM_ck_Registry
#include "UDSDiagSupport.h"                                  // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "../common/PRISM_DiagUtil.h"
#include "DcvPmu.h"
#include "libdiags/phx_DcvUtil/phx_thctl.h"
#include "libdiags/thc_DcvPmu/thc_DcvPmu.h"                     // for get_thc_for_slot()
#include "support_lib/prism/config/prismChannelIter.h"
#include "GNUplotSV.h"
#include <iomanip>
#include <math.h>
#include "DCVDatalog/genericDlog.h"
#include "../../../libdiags/DcvUtils/DcvSaveAwav.h"

//#define PRISM_DEBUG
#ifdef PRISM_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace PHX_PRISM;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;
using namespace LTXC::PHX_PRISM::SEG0::CPIN;  // for CALBUS
using namespace LTXC::PHX_PRISM::SEG1::CPIN;  // for GPIO
using namespace std;

// ---------------------------------------------------------------------------

namespace
{
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

   double calculateSNR(double nonHarmonicRms, double Vp)
   {
       return 20*log10(Vp/nonHarmonicRms);
   }

   double calculateNoise(FloatS1D digCapt, double sampleFreq, double vRange, double &nonHarmonicsRMS)
   {
       FloatS1D dftHarmonics = MATH.DFTHarmonics(digCapt, FloatS(10.0065e6), sampleFreq, IntS(1)/*Num of Harmon*/);
       //std::cout << "DC Voltage = " << dftHarmonics[2] << std::endl;
       nonHarmonicsRMS = dftHarmonics[1];
       double SNR = calculateSNR(dftHarmonics[1], (vRange/sqrt(2.0)));
       return ((-10 * log10(sampleFreq/2)) - SNR);
   }
}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_NoiseDensity::Execute(const utl_IPinML& iPins)
{
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource digPinsRsrc(digiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));
    bool testPassed = true;
    int testID = 0;
    int verbose = 0;
    double vexpect = 0.0;
    double loLim  = 0.0;
    double hiLim  = 0.0;
    double sampleRate(400e6);
    int nSamples(65536);
    double awgOffset[3] = {0.9, 0.45, 0.09};
    double awgAmplitude[3] = {0.9, 0.45, 0.09};
    bool enableLowerVranges = false;
    bool saveAwav = false;
    bool   enablePlot  = false;
    bool   showGrid    = false;
    bool   savePlotPng = false;
    const char * _fname = "PrismLoopback";

    // Get Char Params here
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("enableLowerVranges", enableLowerVranges);  // enable cal for the 0.2V range
    DiagSupportLib::GetCharParameter("SaveAwavFile", saveAwav);
    DiagSupportLib::GetCharParameter("enablePlot",  enablePlot);
    DiagSupportLib::GetCharParameter("showGrid",    showGrid);
    DiagSupportLib::GetCharParameter("savePlotPng", savePlotPng);
    DiagSupportLib::GetCharParameter("plotFileNamePrefix", _fname);
    // Workaround for temporary variable bug in GetCharParameter().
    std::string plotFileNamePrefix(_fname);

    DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    int minPrismSlot(999);
    int maxPrismSlot(-1);
    bool prismCage0Present(false);
    bool prismCage1Present(false);
    // Determine first and last PRISM slot, first and second cage presence, and
    // initialize all cal values to default.
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        using namespace LTXC::PHX_PRISM;
        int const slot = sItr.getSlotId();
        if (slot < minPrismSlot)
            minPrismSlot = slot;
        if (slot > maxPrismSlot)
            maxPrismSlot = slot;
        if (minPrismSlot < 30)
            prismCage0Present = true;
        if (maxPrismSlot > 30)
            prismCage1Present = true;
    }
    Core::Resource thc0("IMA0_THC");
    Core::Resource thc1("IMA1_THC");
    int thc0Slot(-1);
    int thc1Slot(-1);
    if (! thc0.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
        thc0Slot = thc0.getFirstResourceItem().getSlotId();
        g_pmu->init(thc0Slot);
    }
    if (! thc1.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
        thc1Slot = thc1.getFirstResourceItem().getSlotId();
        g_pmu->init(thc1Slot);
    }

    FloatM2D simData(digPins.GetNumPins() /*NumPins*/, nSamples, 0/*vexpect*/);
    // Calculate Sim Data only if in Simulation
    if(isSim())
    {
        srand((unsigned)time(NULL));
        FloatS1D sim(nSamples, 0);
        // Load array with sine wave data
        for (int n=0; n<nSamples; ++n) {
            sim[n] =10e-6 * rand() / (RAND_MAX * 1.0);
        }
        for (int p = 0; p < digPins.GetNumPins(); ++p)
            simData[SITE_1][p] = sim;

#if 0
        for (int n=0; n<nSamples; ++n) {
            std::cout << simData[SITE_1][0][n] << ",";
        }
#endif

    }
    double vRanges[] = {2.0, 1.0, 0.2};
    unsigned const numVranges = sizeof(vRanges) / sizeof(vRanges[0]);
    for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
        double vrange = vRanges[vrng];
        if ((vrng > 0) && !enableLowerVranges)
            continue; // skip 1V and 0.2V ranges
        FloatS2D noise(6, digPins.GetNumPins());
        // Test 0: DIG Common Mode Noise
        // Test 1: THCTL Mode Noise
        // Test 2: Reference Mode Noise
        // Test 3: SRC-DIG Common Mode Noise
        //FloatS3D noise(numVranges, 6, digPins.GetNumPins());
        for (int test = 0; test < 6; ++test)
        {
            stringstream comment;
            unsigned int state(0);
            bool useSrc(false);
            const char *sinewave   = "SineWave";
            unsigned int vosDacVal = 0;
            PRISMDcvUtil::forceZero(iPins);
            switch (test) {
                case 0: // Connect DIG VCM Dac and force 0V
                    //PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
                    //PRISMDcvUtil::setTermination(iPins,PRISMDcvUtil::LoZ);
                    PRISMDcvUtil::setDigGain(iPins, PRISMDcvUtil::gain1);
                    DSP.SetDUTImpedance(digPins, 50); // Termination set to 50ohms
                    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
                    DSP.SetCommonModeOffset(digPins, 0.0);
                    comment << "Common Mode Noise (Vrms), Vrange = " << vrange << " V";
                    // PRISM safe state is to have cal bus relays connected to
                    // MEMS switches, but for noise measurement, we want it
                    // open.  For the same reason, open the MEMS switches.
                    PRISMDcvUtil::shortHfToLf(iPins);
                    for (Core::SegmentRsrcIter sItr(digPinsRsrc); !sItr.atEnd(); ++sItr) {
                        reg.setResource(*sItr);
                        reg.write(CAL_REL, CAL_REL_CAL_LO_WE | 0
                                         | CAL_REL_CAL_HI_WE | 0);
                        reg.write(DBG_DUT_CONNECT_1,
                            DBG_DUT_CONNECT_1_MB_N_WE | 0 |
                            DBG_DUT_CONNECT_1_MB_P_WE | 0 );
                    }
                    // This test does not require a waveform, but we set the amplitude and
                    // frequency to zero, to minimize noise left from any previous setup.
                    PRISMDcvUtil::openHfToLf(iPins);
                    DSP.DefineSineWaveform(sinewave, srcPins, 0.0 /*-1dbFS Amplitude*/, 0.0 /*Offset*/, 0.0 /*Frequency*/, 0.0 /*Phase*/, UTL_VOID);
                    DSP.Select(sinewave, srcPins);
                    DSP.Prepare();
                    DSP.Start(srcPins);
                    DSP.Wait(srcPins);
                    DSP.Stop(srcPins);
                    break;
                case 1: // Connect THCTL and force 0V
                case 2:
                    PRISMDcvUtil::connectCalBusToBackplane(iPins, CALBUS, PRISMDcvUtil::CAL_BUS_CONNECT);
                    PRISMDcvUtil::shortHfToLf(iPins);
                    // connect internal loopback for dig pins
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
                    DSP.SetDUTImpedance(digPins, 50.0);
                    for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
                        reg.setResource(*sItr);
                        reg.write(CAL_REL, CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO
                                         | CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                    }
                    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_DIFF);

                    // Force 0V with THCTL
                    if (prismCage0Present) {
                        g_pmu->force(thc0Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                        g_pmu->close_relay_cal_bus(thc0Slot, 1);
                        g_pmu->gate_on(thc0Slot, 1);
                    }
                    if (prismCage1Present) {
                        g_pmu->force(thc1Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                        g_pmu->close_relay_cal_bus(thc1Slot, 1);
                        g_pmu->gate_on(thc1Slot, 1);
                    }

                    // The reason for disconnecting immediately after connect is to satisfy the
                    // PRISM driver requirement to connnect AWG before DIG.  In this case, the 50
                    // ohm termination prevents the DIG inputs from floating.
                    PRISMDcvUtil::connectLoopback(srciPins, false /*disconnect*/,
                        PRISMDcvUtil::differential, PRISMDcvUtil::awgLoop);
                    PRISMDcvUtil::checkAllBusy(iPins);
                    // This is in lieu of PRISMDcvUtil::openHfToLf
                    state = PRISMDcvUtil::GPIO_DISCONNECT |
                            PRISMDcvUtil::KHF_PHF_CONNECT |
                            PRISMDcvUtil::KLF_PLF_CONNECT;
                    PRISMDcvUtil::connectCalBusToBackplane(iPins, GPIO, state);
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
                    comment << "THCTL Mode Noise (Vrms), Vrange = " << vrange << " V";
                    if (test == 2) {
                        // Force -1dBFS with THCTL
                        if (prismCage0Present) {
                            g_pmu->force(thc0Slot, 1, awgAmplitude[vrng] /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->close_relay_cal_bus(thc0Slot, 1);
                            g_pmu->gate_on(thc0Slot, 1);
                        }
                        if (prismCage1Present) {
                            g_pmu->force(thc1Slot, 1, awgAmplitude[vrng] /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->close_relay_cal_bus(thc1Slot, 1);
                            g_pmu->gate_on(thc1Slot, 1);
                        }
                        comment.str("");
                        comment << "Reference Mode Noise (Vrms), Vrange = " << vrange << " V";
                    }
                    break;
                case 3: // Force 0V with DDS and SRC VCM Dac
                    // Disconnect THCTL and calbus relays
                    if (prismCage0Present)
                        g_pmu->gate_off(thc0Slot, 1 /*thc  chan*/);
                    if (prismCage1Present)
                        g_pmu->gate_off(thc1Slot, 1 /*thc  chan*/);
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
                    PRISMDcvUtil::connectCalBusToBackplane(iPins, GPIO, PRISMDcvUtil::GPIO_DISCONNECT);
                    PRISMDcvUtil::connectCalBusToBackplane(iPins, CALBUS, PRISMDcvUtil::CAL_BUS_DISCONNECT);
                    for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
                        reg.setResource(*sItr);
                        reg.write(CAL_REL, CAL_REL_CAL_LO_WE | CAL_REL_CAL_HI_WE);
                    }
                    // Connect in differential loopback
                    //PRISMDcvUtil::connectLoopback(iPins, true /*connect*/, PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);
                    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    // Connect AWG VCM DAC
                    //PRISMDcvUtil::connectAwgVcm(iPins, PRISMDcvUtil::awgVcmDacOnly);
                    DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
                    DSP.SetCommonModeOffset(srcPins, 0.0);
                    // Set up AWG
                    DSP.DefineSineWaveform(sinewave, srcPins, 0 /*Amplitude*/, 0.0 /*Offset*/, 0 /*Frequency*/, 0.0 /*Phase*/, UTL_VOID);
                    DSP.SetRange(sinewave, vrange/2.0); // SRC attenuation
                    DSP.Select(sinewave, srcPins);// Select AWG waveform
                    useSrc = true;
                    comment << "Src-Dig Common Mode Noise (Vrms), Vrange = " << vrange << " V";
                    break;
                case 4: // Set DDS offset to -1dBFS
                    for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
                        reg.setResource(*sItr);
                        reg.write(CAL_REL,
                            CAL_REL_CAL_LO_WE | 0 |
                            CAL_REL_CAL_HI_WE | 0 );
                    }
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
                    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    // API will not allow user to program offset volatge >
                    // 350mV for Hi-Z impedance. Need to write to dac
                    // directly.
                    DSP.DefineSineWaveform(sinewave, srcPins, 0 /*Amplitude*/, 0/*Offset*/, 0 /*Frequency*/, 0.0 /*Phase*/, UTL_VOID);
                    DSP.SetRange(sinewave, vrange/2.0);  // SRC attenuation
                    DSP.Select(sinewave, srcPins); // Select AWG waveform
                    useSrc = true;
                    comment << "Src-Dig Reference Mode Noise (Vrms), Vrange = " << vrange << " V";
                    break;
                case 5: // Force -1dBFS at 10MHz with DDS
                    for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
                        reg.setResource(*sItr);
                        reg.write(CAL_REL,
                            CAL_REL_CAL_LO_WE | 0 |
                            CAL_REL_CAL_HI_WE | 0 );
                    }
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
                    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    DSP.DefineSineWaveform(sinewave, srcPins, awgAmplitude[vrng] /*-1dbFS Amplitude*/, 0.0 /*Offset*/, 10.0065e6 /*Frequency*/, 0.0 /*Phase*/, UTL_VOID);
                    DSP.SetRange(sinewave, vrange/2.0);     // SRC attenuation
                    DSP.Select(sinewave, srcPins);      // Select AWG waveform
                    useSrc = true;
                    comment << "Src-Dig Dynamic Mode Noise (Vrms), Vrange = " << vrange << " V";
            }  // switch(test)

            hwc.usDelay().wait(reg.getTag(settleTime).get());
            const char *digcapture = "DigCapture";
            DSP.DefineWaveform(digcapture, digPins);
            DSP.SetPoints(digcapture, nSamples);
            DSP.SetSampleRate(digcapture, sampleRate);
            DSP.SetRange(digcapture, vrange);
            DSP.Select(digcapture, digPins);       // Select DIG waveform
            DSP.Prepare();                         // Prepare for DIG

            if (test == 4) {
                // Program -1 dBFS offset.  Must do this after DSP.Prepare, because the driver will
                // try to program SRC_VOS_DAC_REF to zero.
                vosDacVal = round(awgOffset[vrng] / SRC_VOS_DAC_REF_VAL_LSB);
                for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
                    reg.setResource(*sItr);
                    reg.write(SRC_VOS_DAC_REF, vosDacVal);
                }
            }

            if (useSrc)
            {
                DSP.Start(srcPins);                                    // Start AWG
                hwc.usDelay().wait(reg.getTag(1000).get());            // Wait for AWG to settle
            }
            DSP.Start(digPins);                    // Start  DIG
            DSP.Wait(digPins);                     // Wait for acquisition completion
            DSP.Stop(digPins);                     // Stop the DIG Capture
            FloatM2D MeasData;
            DSP.ReadWaveform(digcapture, digPins, MeasData, simData);
            FloatS1D nonHarmonicsRMS(digPins.GetNumPins());
            FloatS1D noiseVrms(digPins.GetNumPins());
            for (int chan(0); chan < digPins.GetNumPins(); ++chan)
            {
                noise[test][chan] = calculateNoise(MeasData[SITE_1][chan], sampleRate, vrange, nonHarmonicsRMS[chan]);
                noiseVrms[chan] = pow(10, (noise[test][chan]/20.0)) ;
                if(saveAwav)
                {
                    std::stringstream fileName;
                    fileName << comment.str() << "_Chan" << chan+1 << ".awav";
                    saveToAwav(MeasData[SITE_1][chan], fileName.str(), comment.str(), sampleRate); //DCV utility
                }
                if (verbose)
                {
                    std::cout << comment.str().c_str() << " Chan= " << chan+1 << ", NonHarmonicRMS= "
                        << nonHarmonicsRMS[chan] <<  " V, Noise= " << noise[test][chan] << " dB\n";
                }
            }
            std::stringstream limitName;
            limitName << vrange << "V_range";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
            testPassed &= PRISMDcvUtil::DLog(
                    /* testID    */ testID,
                    /* utl_IPinML*/ digiPins,
                    /* FloatS1D  */ noiseVrms,//noise[vrng][test],
                    /* expected  */ vexpect,
                    /* loLim     */ TR_NO_FLOAT,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_NANO, //DLOG_SCALE_PICO
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ comment.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
            testID+=10;
            // Stop Src after Dlog Breakpoint
            DSP.Stop(srcPins);

            // Clean up test-specific settings before beginning the next test.
            switch (test) {
            case 0:
                {
                    PRISMDcvUtil::shortHfToLf(iPins);
                    for (Core::SegmentRsrcIter sItr(digPinsRsrc); !sItr.atEnd(); ++sItr) {
                        reg.setResource(*sItr);
                        reg.write(CAL_REL, CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO |
                                           CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI );
                        reg.write(DBG_DUT_CONNECT_1,
                            DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N |
                            DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P );
                    }
                    PRISMDcvUtil::openHfToLf(iPins);
                }
                break;
            case 2:
                {
                    // Force 0V with THCTL before opening switches.  Do this only for the tests that
                    // forced a non-zero voltage.
                    if (prismCage0Present) {
                        g_pmu->force(thc0Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                        g_pmu->close_relay_cal_bus(thc0Slot, 1);
                        g_pmu->gate_on(thc0Slot, 1);
                    }
                    if (prismCage1Present) {
                        g_pmu->force(thc1Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                        g_pmu->close_relay_cal_bus(thc1Slot, 1);
                        g_pmu->gate_on(thc1Slot, 1);
                    }
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
                }
                break;
            case 4:
                {
                    // Writing directly to the offset dac will invalidate the driver
                    // cache. Need to revert back to what was programmed by the
                    // API(0V) to sync the cache and hw.
                    for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
                        reg.setResource(*sItr);
                        reg.write(SRC_VOS_DAC_REF, 0);
                    }
                }
                break;
            case 1:
            case 3:
            case 5:
                // all others -- do nothing
                break;
            }  // switch test

            DSP.Disconnect(digPins, DSP_LOOPBACK); // disconnect internal loopback
            DSP.Disconnect(srcPins, DSP_LOOPBACK);
            PRISMDcvUtil::connectLoopback(iPins, false /*connect*/, PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);

            PRISMDcvUtil::shortHfToLf(iPins);
            for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
                reg.setResource(*sItr);
                reg.write(CAL_REL, CAL_REL_CAL_LO_WE | 0
                                 | CAL_REL_CAL_HI_WE | 0);
            }
            PRISMDcvUtil::openHfToLf(iPins);
            // connect internal loopback for dig pins
            hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay

            // Do not plot test 4 (Src-Dig Dynamic mode), because under normal
            // conditions it is one solid block of data points.
            if ((enablePlot) && (test != 4)) {
                ostringstream filename, title;
                // Create file in current directory.
                title << "Test_" << test << "_" << comment.str();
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
                utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
                Core::Resource digPinsRsrc(digiPins.GetFilteredTesterBusResource());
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

        } // for test

        // Post capture processing
        FloatS1D THCTLCommonModeDiff(digPins.GetNumPins(),0);
        FloatS1D THCTLReferenceModeDiff(digPins.GetNumPins(),0);
        FloatS1D THCTLSrcDigModeDiff(digPins.GetNumPins(),0);
        FloatS1D SrcNoise(digPins.GetNumPins(),0);
        FloatS1D DynamicSrcNoise(digPins.GetNumPins(),0);

        // noise[0] = Common Mode Noise
        // noise[1] = THCTL Mode Noise
        // noise[2] = Reference Mode Noise
        // noise[3] = Src-Dig Common Mode Noise
        // noise[4] = Src-Dig Reference Mode Noise
        // noise[5] = Src-Dig Dynamic Mode Noise
        for (int chan(0); chan < digPins.GetNumPins(); ++chan)
        {
            THCTLCommonModeDiff[chan] = noise[0][chan] - noise[1][chan];
            THCTLReferenceModeDiff[chan] = noise[2][chan] - noise[1][chan];
            THCTLSrcDigModeDiff[chan] = noise[3][chan] - noise[1][chan];
            // RSS subtraction.  Multiply by 2, because the source Vrange is 1/2 the dig range, and
            // the figures in the noise[] array are scaled for the dig range.
            SrcNoise[chan] = 2.0 * sqrt(fabs(pow(pow(10,(noise[3][chan]/20)),2) - pow(pow(10,(noise[0][chan]/20)),2)));
            DynamicSrcNoise[chan] = 2.0 * sqrt(fabs(pow(pow(10,(noise[5][chan]/20)),2) - pow(pow(10,(noise[2][chan]/20)),2)));

            if (verbose)
            {
                std::cout << "THCTLModeNoise and CommonModeNoise delta(dB)    = " << THCTLCommonModeDiff[chan] << std::endl;
                std::cout << "THCTLModeNoise and ReferenceModeNoise delta(dB) = " << THCTLReferenceModeDiff[chan] << std::endl;
                std::cout << "THCTLModeNoise and SRC_DIG_ModeNoise delta(dB)  = " << THCTLSrcDigModeDiff[chan] << std::endl;
                std::cout << "Src Noise (dB)= " << 20*log10(SrcNoise[chan]) << std::endl;
                std::cout << "Dynamic Src Noise (dB) = " << 20*log10(DynamicSrcNoise[chan]) << std::endl;
            }
        }

        std::ostringstream comment1;
        comment1 << "Src Noise, Vrange = " << vrange << " V";;
        testPassed &= PRISMDcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ digiPins,
                /* FloatS1D  */ SrcNoise,
                /* expected  */ vexpect,
                /* loLim     */ TR_NO_FLOAT,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_NANO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ comment1.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR
                );
        testID+=10;
        comment1.str("");
        comment1 << "Dynamic Src Noise, Vrange = " << vrange << " V";;
        testPassed &= PRISMDcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ digiPins,
                /* FloatS1D  */ DynamicSrcNoise,
                /* expected  */ vexpect,
                /* loLim     */ TR_NO_FLOAT,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_NANO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ comment1.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR
                );
        testID+=100;
    } // for vrange

    // Use LoZ term to keep DIG inputs close to 0V.
    DSP.SetDUTImpedance(digPins, 50);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    DSP.Disconnect(digPins, DSP_LOOPBACK); // disconnect internal loopback
    DSP.Disconnect(srcPins, DSP_LOOPBACK);
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
} // end PRISM_NoiseDensity::Execute

// ---------------------------------------------------------------------------

void PRISM_NoiseDensity::TaskCleanup(const utl_IPinML& iPins)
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
