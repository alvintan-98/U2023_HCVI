/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
// Description: REDDRAGON DCV source file
#include <algorithm>
#include <cmath>
#include "REDDRAGONBase.h"
#include "AWGKSCheckTriggers.h"
#include "REDDRAGONCheckTestIDRegistry.h"
#include "GNUplotSV.h"
#include "DcvDlogControl.h"
#include "DiagCommonSupport.h"
#include "UTL_CosmosExceptions.h"
#include "GNUplotSV.h"

#include <string.h>
#include <sstream>
#include <iostream>

#include <cmath>
#include <vector>
#include <map>
#include <tuple>
#include <set>
#include <vector>
#include <complex>
#include <algorithm>

#include "/vobs/lc-comp/cosmos/cap/area/CapArea.h" // to debug with cap area access
#include "XDB/Xseries/derived/registers/MMWBRICK.h"

#include </vobs/lc-comp/core/testerbus/hwaccess/HWContext.h>
#include </vobs/lc-comp/core/testerbus/manager/TesterBusIf.h>
#include </vobs/lc-comp/core/testerbus/resource/Resource.h>
#include </vobs/lc-comp/core/testerbus/manager/ThreadInfo.h>



using namespace DCV;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace Cosmos;
using namespace XDB;
using namespace XS_MMWBRICK::BIG::MMWSS;

namespace
{
    ////////////////////////////////////////////////////////////////////////////////
    // Debug and verbose macros
#define VERBOSE(text) \
    do \
    {\
        if (bEnableVerbose) \
            printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
        text;\
    } while (0)

#define BREAKPOINT(text)  if(bEnableDebug) pDatalogger->DLog(911, msrPin, 0, 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_NONE, (string("Break Point")+" at line "+ to_string(__LINE__) + text).c_str(), 1)
#define dout if(bEnableDebug) cout

    template<class M2D, typename T>
    class makeM2D: public M2D
    {
        public:
            makeM2D(int numPins, vector<T> samples) :
                    M2D(numPins, samples.size(), 0)
            {
                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
                    {
                        SITE siteNo = siteItr.GetValue();

                        for (uint32_t sampleNo = 0; sampleNo < samples.size(); sampleNo++)
                        {
                            (*this)[siteNo][pinNo][sampleNo] = samples[sampleNo];
                        }
                    }
                }
            }
    };

}
////////////////////////////////////////////////////////////////////////////////
// char parameters
namespace
{

    BoolS loadMarkers = true;
    BoolS enableTriggers = true;
    BoolS doPlots = false;

    FloatS rF = 1.0e9;
    FloatS iF = 288e6;
    FloatS IchannelFrequency = 450e3;
    FloatS QchannelFrequency = 720e3;
    FloatS IchannelGain = 0.65;
    FloatS QchannelGain = 0.25;
    FloatS triggerGain  = 0.66;
    FloatS resolution   = 100;
    FloatS genLevel = -30;


    BoolS bEnableVerbose = false;
    BoolS bEnableDebug = false;
    BoolS bEnableBreakPoints = true;


    ///////////////////////////////////////////////////////////////////////////////
    string toString(const char *format, ...)
    {
        char text[256];
        va_list arglist;
        va_start(arglist, format);
        vsnprintf(text, sizeof(text), format, arglist);
        va_end(arglist);
        return string(text);
    }

    ///////////////////////////////////////////////////////////////////////////////
    StringS toStringS(const char *format, ...)
    {
        char text[256];
        va_list arglist;
        va_start(arglist, format);
        vsnprintf(text, sizeof(text), format, arglist);
        va_end(arglist);
        return StringS(text);
    }

    ///////////////////////////////////////////////////////////////////////////////
    //
    FloatM1D mkSine(double offset, double magnitude, double phase, double numSamples)
    {
        FloatM1D waveform(numSamples, 0);

        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE siteNo = *siteItr;
            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                double sample = offset + magnitude * sin(phase + sampleNo * 2 * M_PI / numSamples);
                waveform[siteNo][sampleNo] = sample;
            }
        }
        return waveform;
    }

    ///////////////////////////////////////////////////////////////////////////////
    // Wrapper over PlotSV
    struct Plot
    {
            std::map<string, vector<std::complex<double>>> series;

            void append(const string &id, double x, double y)
            {
                series[id].push_back( { x, y });
            }

            void show(StringS title, StringS xLabel, StringS yLabel, int lineStyle = 0)
            {
                GNUPlotSV plot(title, title);
                plot.SetBinaryDataFileMode(false);
                plot.SetPersist(true);
                plot.SetGrid(true);
                plot.SetXLabel(xLabel);
                plot.SetYLabel(yLabel);
                plot.SetLinesPointsStyle(lineStyle);
                bool empty = true;

                for (const auto &serie : series)
                {
                    auto &data = serie.second;

                    int numSamples = data.size();

                    if (numSamples > 1)
                    {
                        empty &= false;

                        StringS1D headers(2, serie.first.c_str());
                        FloatS2D S2D(numSamples, 2);

                        int i = 0;

                        for (auto &point : data)
                        {
                            S2D[i][0] = point.real();
                            S2D[i][1] = point.imag();
                            i += 1;
                        }

                        plot.WriteToPipe("set autoscale y;");
                        plot.PlotXY(S2D, headers);
                    }
                }
                if (!empty)
                {
                    //plot.DoPlot(StringS("tmp") + "/" + title + ".png");
                    plot.DoPlot("");
                    plot.Close();
                }
            }
    };

}

////////////////////////////////////////////////////////////////////////////////
// Hardware setup
void AWGKSCheckTriggers::TaskSetup()
{
    // Hardware setup should be done here.
    REDDRAGON_TRACE("AWGKSCheckTriggers::TaskSetup", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("AWGKSCheckTriggers::TaskSetup", "EXIT");
        return;
    }

    RF.Initialize(RF_INITIALIZE_PARTIAL);
//    if (!using_sim)
//        TIME.Wait(3e-3);

    REDDRAGON_TRACE("AWGKSCheckTriggers::TaskSetup", "EXIT")
}

////////////////////////////////////////////////////////////////////////////////
// Cleanup hardware setup
void AWGKSCheckTriggers::TaskCleanup(bool /*is_reset*/)
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    REDDRAGON_TRACE("AWGKSCheckTriggers::TaskCleanup", "ENTER")

    RF.Initialize(RF_INITIALIZE_PARTIAL);
//    if (!using_sim)
//        TIME.Wait(3e-3);

    REDDRAGON_TRACE("AWGKSCheckTriggers::TaskCleanup", "EXIT")
}

////////////////////////////////////////////////////////////////////////////////
//
void AWGKSCheckTriggers::InitParams()    // Used to initialize Task data
{
    REDDRAGON_TRACE("AWGKSCheckTriggers::InitParams", "ENTER")

    AddCharParameter("Radio Frequency", "Hz, 600MHz - 4GHz", rF);
    AddCharParameter("Intermediate Frequency", "Hz, 100MHz - 288Mhz", iF);
    AddCharParameter("I Waveform Frequency", "Hz, 50KHz - 1MHz", IchannelFrequency);
    AddCharParameter("Q Waveform Frequency", "Hz, 50KHz - 1MHz", QchannelFrequency);
    AddCharParameter("I Waveform Gain", "0.22 - 0.66", IchannelGain);
    AddCharParameter("Q Waveform Gain", "0.22 - 0.66", QchannelGain);
    AddCharParameter("Generator Level", "dBm, -10dBm - -40dBm", genLevel);
    AddCharParameter("Frequency Resolution", "Hz, 1Hz- 1000Hz", resolution);

    AddCharParameter("Do Plots", "", doPlots);
    AddCharParameter("Load Markers", "EXT2 connection test should fail if is not set", loadMarkers);
    AddCharParameter("Enable Triggers","EXT1 connection test should fail if is not set", enableTriggers);
    AddCharParameter("Enable Debug","", bEnableDebug);


    REDDRAGON_TRACE("AWGKSCheckTriggers::InitParams", "EXIT")
}

////////////////////////////////////////////////////////////////////////////////
//
void AWGKSCheckTriggers::UpdateCharParams()    // Used to update Char parameters
{
    REDDRAGON_TRACE("AWGKSCheckTriggers::UpdateCharParams", "ENTER")

    GetCharParameter("Radio Frequency", rF);
    GetCharParameter("Intermediate Frequency", iF);
    GetCharParameter("I Waveform Frequency", IchannelFrequency);
    GetCharParameter("Q Waveform Frequency", QchannelFrequency);
    GetCharParameter("I Waveform Gain", IchannelGain);
    GetCharParameter("Q Waveform Gain", QchannelGain);
    GetCharParameter("Generator Level", genLevel);
    GetCharParameter("Frequency Resolution", resolution);
    GetCharParameter("Do Plots",  doPlots);
    GetCharParameter("Load Markers", loadMarkers);
    GetCharParameter("Enable Triggers", enableTriggers);
    GetCharParameter("Enable Debug", bEnableDebug);


    REDDRAGON_TRACE("AWGKSCheckTriggers::UpdateCharParams", "EXIT")
}

void AWGKSCheckTriggers::DCVTaskExecute()    // Used to execute a Task
{
    REDDRAGON_TRACE("AWGKSCheckTriggers::DCVTaskExecute", "ENTER")
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("AWGKSCheckTriggers::DCVTaskSetup", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Get Characterization Parameters

    UpdateCharParams();

    pDatalogger->DLogTestTitle("AWGKSCheckTriggers");

    DoCheckTrigger();
    REDDRAGON_TRACE("AWGKSCheckTriggers::DCVTaskExecute", "EXIT")
}    // AWGKSCheckTriggers::DCVTaskExecute

///////////////////////////////////////////////////////////
//


void AWGKSCheckTriggers::DoCheckTrigger()
{

    const Cosmos::Token actToken("Destination");
    const Cosmos::Token genToken("Generator");
    const Cosmos::Token rsrcToken("Hwcontext.Resource");
    const Cosmos::Token syncToken("ITA.Connect.Sync");

    bool resourcesAreVaid;
    Core::Resource resources("AWGKS", &resourcesAreVaid);
    Core::Resource ksRsrc("KSAWG" + std::to_string(resources.getFirstResourceItem().getInstrInfo().getSlotId()) + "_EXT1");
    Cosmos::CapArea::Pointer cap;
    if (ksRsrc.any()) cap = Cosmos::CapArea::rootArea(syncToken);  // Re-create capon each initialize.  Prior cap will auto destroy.
    else
    {
        printf ("This check requires Trigger Board (LTX_MMW_SLOT) installed and cabled to K/S awg connectors EXTI and EXT2\n");
        return;
    }


    PinM srcPin = PinML("ALL_RED_DRAGON")[0];
    PinM msrPin = PinML("ALL_RED_DRAGON")[0];

    // The waveform names intentionally start from digit and special character.
    // Since the KS awg software does not support special characters in the waveform name,
    // as well as names that start with digit, our driver modifies the name by adding "W"
    // at the beginning and re-encoding non alpha-numerical symbols with theirs ASCII decimal representation.
    // That can be seen in the tcp dump, which can be enable by setting environment variable:
    // setenv  TCP_SOCKET_VERBOSE 1
    StringS IQwave = "IQwave";
    StringS setup = "setup";

    int waveformSamples = 1000;
    double IchannelRate = waveformSamples * IchannelFrequency;
    double QchannelRate = waveformSamples * QchannelFrequency;

    int Ibin = IchannelFrequency / resolution;
    int Qbin = QchannelFrequency / resolution;

    FloatM1D IchannlelWaveform = mkSine(0, 1, 0.0, waveformSamples);
    FloatM1D QchannlelWaveform = mkSine(0, 1, M_PI / 2, waveformSamples);

    RF.Initialize();
    RFDIAG.SetRFSystem (RF_SYSTEM_REDDRAGON);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    BoolS DlogBool = true;

    for (UnsignedS generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++generatorOption)
    {
        int testID = 0;

        if (PinML("ALL_AWGKS").GetNumPins() < 6 * generatorOption) continue;

        PinM pinI = PinML("ALL_AWGKS")[6 * generatorOption - 6]; // results in "Slot131_AWG_1_P" or "Slot132_AWG_1_P"
        PinM pinQ = PinML("ALL_AWGKS")[6 * generatorOption - 4]; // results in "Slot131_AWG_2_P" or "Slot132_AWG_2_P"

        RFDIAG.DefineSetup(setup, srcPin, RF_SOURCE_MOD, (RF_RESOURCE_MODE)(RF_DEFAULT_MODE | RF_EXTERNAL | RF_GEN_SHARED), generatorOption);
        RF.DefineSetup(setup, msrPin, RF_MEASURE);
        RF.ResolveSetup(setup);
        if (not RFDIAG.GetSetupResolved()) continue;
        RF.SelectSetup(setup);

        RF.DefineWaveform(IQwave, srcPin, IchannelRate, 10e9, RF_MODULATION_I_Q);
        RF.LoadWaveform(IQwave, IchannlelWaveform, QchannlelWaveform, false, RF_TONE_1);
        RF.SetWaveformSampleRate(IQwave, IchannelRate, RF_MODULATION_I, RF_TONE_1);
        RF.SetWaveformSampleRate(IQwave, QchannelRate, RF_MODULATION_Q, RF_TONE_1);

        UnsignedM2D markerData = makeM2D<UnsignedM2D, unsigned int>(PinML(srcPin).GetNumPins(), { 0 });
        if (loadMarkers)
            RF.LoadAWGMarkers(IQwave, PinML(srcPin), DSP_MARKER_2, markerData, RF_MODULATION_I, RF_TONE_1);

        RF.SelectWaveform(IQwave, srcPin, RF_MODULATION_I_Q);
        RF.EnableModulation(srcPin);


        Plot waveformPlot, timeDomainPlot, frequencyDomainPlot1, frequencyDomainPlot2;

        for (int i = 0; i < waveformSamples; i++)
        {
            waveformPlot.append(toString("(I, AWG_1) %6.2fMHz", (double) IchannelFrequency / 1e6), i, IchannlelWaveform[SITE_1][i] * IchannelGain * 2);
            waveformPlot.append(toString("(Q, AWG_2) %6.2fMHz", (double) QchannelFrequency / 1e6), i, QchannlelWaveform[SITE_1][i] * QchannelGain * 2);
        }

        RF.SetSource(srcPin, genLevel, rF);

        //RF.SetDigitizer(PinML(msrPin), 384e6, 128, 3000, DSP_FILTER_BANDPASS, 300e6, RF_LOW_PRECISION, 1, RF_AVERAGE_UTP, 1, iF, RF_LO_FREQUENCY, iF, false, false));
        RF.SetDigitizer(PinML(msrPin), 2.048e9, 1024, 2000000 / resolution, DSP_FILTER_BYPASS, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, iF, RF_LO_FREQUENCY, iF, false, false);
        RF.SetMeasureUser(msrPin, RF_INCIDENT, -10, rF, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6);
        RF.ConnectAWG(srcPin, RF_MODULATION_I_Q, RF_TONE_1);


        ///////////////////////////////////////////////////////////////////////////
        // AWG immediate start
        RF.ConnectDUTTrigger(srcPin, DSP_TRIGGER_MARKER_2, DSP_TRIGGER_RISING, RF_MODULATION_I, RF_TONE_1);

        if (cap.valid())
        {
            int slot = UTL_GetInternalPinML(pinI).GetPinRec(SITE_1, 0).GetBoardSlot();
            cap->setS(rsrcToken, std::string("KSAWG" + std::to_string(slot) + "_EXT1"));
            cap->setI(actToken, 0);    //line 0
            cap->setS(rsrcToken, std::string("KSAWG" + std::to_string(slot) + "_EXT2"));
            cap->setI(genToken, 2);    //line 2
        }

        RF.Prepare();
        RF.StartAWG(srcPin, RF_MODULATION_I_Q);
        RF.SetAWGGain(srcPin, IchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
        RF.SetAWGGain(srcPin, QchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);
        TIME.Wait(0.010);

        ///////////////////////////////////////////////////////////////////////
        // Do measurements and datalog them
        {
            Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
            Resource rsrc("PXI_SYNC_CONTROL");
            reg.setResource(rsrc);

            reg.write(PXIE12_CSR, PXIE12_CSR_P2_DET | PXIE12_CSR_P1_DET);
            reg.write(PXIE34_CSR, PXIE34_CSR_P4_DET | PXIE34_CSR_P3_DET);
            if(bEnableDebug)    printf("PXIE12_CSR = 0x%04x\n", reg.read(PXIE12_CSR));
            if(bEnableDebug)    printf("PXIE34_CSR = 0x%04x\n", reg.read(PXIE34_CSR));
            BREAKPOINT("");

            FloatM1D spectrum;

            RF.StartMeasure(msrPin);
            RF.Wait(msrPin);

            RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID);

            double Ipower = genLevel - 7.0 + 20 * log10(IchannelGain / 0.5);
            double Qpower = genLevel - 7.0 + 20 * log10(QchannelGain / 0.5);

            if (!using_sim)
            {
                DlogBool &= pDatalogger->DLog(testID++, pinI, spectrum[SITE_1][Ibin], Ipower, Ipower - 6, Ipower + 6, DLOG_SCALE_NONE, DLOG_UNIT_DBM, "AWG is free running, I channel capture", 3);
                DlogBool &= pDatalogger->DLog(testID++, pinI, spectrum[SITE_1][Qbin], Qpower, Qpower - 6, Qpower + 6, DLOG_SCALE_NONE, DLOG_UNIT_DBM, "AWG is free running, Q channel capture", 3);
            }
            else
            {
                DlogBool &= pDatalogger->DLog(testID++, pinI, Ipower, Ipower, Ipower - 6, Ipower + 6, DLOG_SCALE_NONE, DLOG_UNIT_DBM, "AWG is free running, I channel capture", 3);
                DlogBool &= pDatalogger->DLog(testID++, pinI, Qpower, Qpower, Qpower - 6, Qpower + 6, DLOG_SCALE_NONE, DLOG_UNIT_DBM, "AWG is free running, Q channel capture", 3);
            }


            bool markerDetected = false;

            reg.setResource(rsrc);
            if (generatorOption == 1) markerDetected = reg.read(PXIE12_CSR) & PXIE12_CSR_P2_DET;
            else markerDetected = reg.read(PXIE34_CSR) & PXIE34_CSR_P4_DET;

            if (using_sim) markerDetected = true;

            if (bEnableDebug) printf("PXIE12_CSR = 0x%04x, markerDetected = %d\n", reg.read(PXIE12_CSR), markerDetected);
            if (bEnableDebug) printf("PXIE34_CSR = 0x%04x, markerDetected = %d\n", reg.read(PXIE34_CSR), markerDetected);
            BREAKPOINT("");

            if (markerDetected)
                DlogBool &= pDatalogger->DLog(testID++, pinI, markerDetected, 1, 1, 1, DLOG_SCALE_NONE, DLOG_UNIT_NONE, "EXT2 check: EXT2 is connected:  marker was detected by MMW_SLOT", 1);
            else
                DlogBool &= pDatalogger->DLog(testID++, pinI, markerDetected, 1, 1, 1, DLOG_SCALE_NONE, DLOG_UNIT_NONE, "EXT2 check: EXT2 isn't connected:  marker wasn't detected by MMW_SLOT", 1);
        }
        RF.StopAWG(srcPin, RF_MODULATION_I_Q);



        ///////////////////////////////////////////////////////////////////////////
        // Connect DUT trigger
        if (1)
        {
            RF.ConnectDUTTrigger(srcPin, DSP_TRIGGER_START, DSP_TRIGGER_RISING, RF_MODULATION_I, RF_TONE_1);
            RF.ConnectDUTTrigger(srcPin, DSP_TRIGGER_START, DSP_TRIGGER_RISING, RF_MODULATION_Q, RF_TONE_1);
        }


        ///////////////////////////////////////////////////////////////////////////
        // AWG triggered start

        RF.Prepare();
        RF.StartAWG(srcPin, RF_MODULATION_I_Q);
        RF.SetAWGGain(srcPin, IchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
        RF.SetAWGGain(srcPin, QchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);
        TIME.Wait(0.010);

        ///////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            FloatM1D samples;
            FloatM1D spectrum;

            RF.StartMeasure(msrPin);
            RF.Wait(msrPin);
            RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID);

            if (!using_sim)
            {
                DlogBool &= pDatalogger->DLog(testID++, pinI, spectrum[SITE_1][Ibin], spectrum[SITE_1][Ibin], FloatS(-INFINITY), -70, DLOG_SCALE_NONE, DLOG_UNIT_DBM, "AWG is armed, awaiting trigger, I channel capture", 3);
                DlogBool &= pDatalogger->DLog(testID++, pinI, spectrum[SITE_1][Qbin], spectrum[SITE_1][Qbin], FloatS(-INFINITY), -70, DLOG_SCALE_NONE, DLOG_UNIT_DBM, "AWG is armed, awaiting trigger, Q channel capture", 3);
            }
            else
            {
                DlogBool &= pDatalogger->DLog(testID++, pinI, -120, -120, FloatS(-INFINITY), -70, DLOG_SCALE_NONE, DLOG_UNIT_DBM, "AWG is armed, awaiting trigger, I channel capture", 3);
                DlogBool &= pDatalogger->DLog(testID++, pinI, -120, -120, FloatS(-INFINITY), -70, DLOG_SCALE_NONE, DLOG_UNIT_DBM, "AWG is armed, awaiting trigger, Q channel capture", 3);
            }

            for (int i = 0; i < spectrum.GetSize() / 2; i++)
            {
                frequencyDomainPlot1.append("", (double) i * 2000 / spectrum.GetSize(), (double) spectrum[SITE_1][i]);
            }

        }


        ///////////////////////////////////////////////////////////////////////
        // Trigger AWG, do measurements and datalog them
        {
            Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
            Resource rsrc("PXI_SYNC_CONTROL");

            reg.setResource(rsrc);

            if(bEnableDebug) printf("PXIE12_CSR = 0x%04x\n", reg.read(PXIE12_CSR));
            if(bEnableDebug) printf("PXIE34_CSR = 0x%04x\n", reg.read(PXIE34_CSR));
            BREAKPOINT("");

            reg.write(PXIE12_CSR, PXIE12_CSR_P2_DET | PXIE12_CSR_P1_DET);
            reg.write(PXIE34_CSR, PXIE34_CSR_P4_DET | PXIE34_CSR_P3_DET);

            if(bEnableDebug) printf("PXIE12_CSR = 0x%04x\n", reg.read(PXIE12_CSR));
            if(bEnableDebug) printf("PXIE34_CSR = 0x%04x\n", reg.read(PXIE34_CSR));
            BREAKPOINT("");

            if (enableTriggers)
            {
                if (generatorOption == 1) reg.write(PXIE12_CSR, PXIE12_CSR_P1_GENTRIG | PXIE12_CSR_P2_DET);
                else reg.write(PXIE34_CSR, PXIE34_CSR_P3_GENTRIG | PXIE34_CSR_P4_DET);

                if (bEnableDebug) printf("PXIE12_CSR = 0x%04x\n", reg.read(PXIE12_CSR));
                if (bEnableDebug) printf("PXIE34_CSR = 0x%04x\n", reg.read(PXIE34_CSR));
                BREAKPOINT("");
            }

            FloatM1D samples;
            FloatM1D spectrum;

            RF.StartMeasure(msrPin);
            RF.Wait(msrPin);

            RF.ReadTimeDomain(msrPin, RF_DATA_RAW, samples, UTL_VOID);

            for (int i = 0; i < 100; i++)
            {
                timeDomainPlot.append("", i, (double) samples[SITE_1][i]);
            }

            RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID);

            double Ipower = genLevel - 7.0 + 20 * log10(IchannelGain / 0.5);
            double Qpower = genLevel - 7.0 + 20 * log10(QchannelGain / 0.5);

            if (!using_sim)
            {
                DlogBool &= pDatalogger->DLog(testID++, pinI, spectrum[SITE_1][Ibin], Ipower, Ipower - 6, Ipower + 6, DLOG_SCALE_NONE, DLOG_UNIT_DBM, "Trigger is issued, I channel capture", 3);
                DlogBool &= pDatalogger->DLog(testID++, pinI, spectrum[SITE_1][Qbin], Qpower, Qpower - 6, Qpower + 6, DLOG_SCALE_NONE, DLOG_UNIT_DBM, "Trigger is issued, Q channel capture", 3);
            }
            else
            {
                DlogBool &= pDatalogger->DLog(testID++, pinI, Ipower, Ipower, Ipower - 6, Ipower + 6, DLOG_SCALE_NONE, DLOG_UNIT_DBM, "Trigger is issued, I channel capture", 3);
                DlogBool &= pDatalogger->DLog(testID++, pinI, Qpower, Qpower, Qpower - 6, Qpower + 6, DLOG_SCALE_NONE, DLOG_UNIT_DBM, "Trigger is issued, Q channel capture", 3);
            }

            if (using_sim or (spectrum[SITE_1][Ibin] > Ipower- 3 and spectrum[SITE_1][Qbin] > Qpower- 3))
                DlogBool &= pDatalogger->DLog(testID++, pinI, 1, 1, 1, 1, DLOG_SCALE_NONE, DLOG_UNIT_NONE, "EXT1 check: EXT1 is connected: AWG received trigger, DSP capture passes", 1);
            else
                DlogBool &= pDatalogger->DLog(testID++, pinI, 0, 1, 1, 1, DLOG_SCALE_NONE, DLOG_UNIT_NONE, "EXT1 check: EXT1 isn't connected: AWG didn't receive trigger, DSP capture fails", 1);

            for (int i = 0; i < spectrum.GetSize() / 2; i++)
            {
                frequencyDomainPlot2.append("", (double) i * 2000 / spectrum.GetSize(), (double) spectrum[SITE_1][i]);
            }
        }


        if (doPlots)
        {
            int slot = UTL_GetInternalPinML(pinI).GetPinRec(SITE_1, 0).GetBoardSlot();
            timeDomainPlot.show(toStringS("Time Domain with triggering (slot %d)", slot), "Sample No", "Magnitude", 0);
            frequencyDomainPlot1.show(toStringS("Frequency Domain without triggering (slot %d)", slot), "Frequency, MHz", "Power, dBm", 0);
            frequencyDomainPlot2.show(toStringS("Frequency Domain with triggering (slot %d)", slot), "Frequency, MHz", "Power, dBm", 0);
        }


        ///////////////////////////////////////////////////////////////////////////
        // Cleanup
        RF.DisconnectTrigger(srcPin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
        RF.DisconnectTrigger(srcPin, DSP_TRIGGER_MARKER_2, RF_MODULATION_I);

        if (cap.valid())
        {
            int slot = UTL_GetInternalPinML(pinI).GetPinRec(SITE_1, 0).GetBoardSlot();
            cap->setS(rsrcToken, std::string("KSAWG" + std::to_string(slot) + "_EXT1"));
            cap->setI(actToken, ~0);    //line 0
            cap->setS(rsrcToken, std::string("KSAWG" + std::to_string(slot) + "_EXT2"));
            cap->setI(genToken, ~2);    //line 2
        }

        RF.DeleteWaveform(IQwave);
        RF.StopAWG(srcPin, RF_MODULATION_I_Q);
        RF.DeleteSetup(setup);

        pDatalogger->DLogTestMessage(0, "");
    }

    if (DlogBool)
    {
        pDatalogger->DLogPassMessage(UTL_GetInternalPinML("ALL_RED_DRAGON").GetPinRec(SITE_1, 0).GetBoardSlot(), 0, 0, "", "");
        pDatalogger->DLogPassMessage(UTL_GetInternalPinML("ALL_RED_DRAGON").GetPinRec(SITE_1, 1).GetBoardSlot(), 0, 0, "", "");
    }
    else
    {
        pDatalogger->DLogFailMessage(UTL_GetInternalPinML("ALL_RED_DRAGON").GetPinRec(SITE_1, 0).GetBoardSlot(), 0, 0, "", "");
        pDatalogger->DLogFailMessage(UTL_GetInternalPinML("ALL_RED_DRAGON").GetPinRec(SITE_1, 1).GetBoardSlot(), 0, 0, "", "");
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void AWGKSCheckTriggers::ShowPlots()
{
}

UDSTASK_CLASS(AWGKSCheckTriggers)

