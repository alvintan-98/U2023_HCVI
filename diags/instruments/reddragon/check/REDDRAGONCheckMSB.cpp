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

#include "REDDRAGONBase.h"
#include "REDDRAGONCheckMSB.h"
#include "REDDRAGONCheckTestIDRegistry.h"
#include "GNUplotSV.h"
#include "DcvDlogControl.h"
#include "support_lib/rf/rf_math.h"
#include "rf/diag/RFDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "reddragon.h" // for REDDRAGON_BRICK_PORT and REDDRAGON_PORT_MOD_PORT
#include <string.h>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>
#include <tuple>
using namespace std;
using namespace DCV;
using namespace UTL;
using namespace REDDRAGON;

////////////////////////////////////////////////////////////////////////////////
// char parameters
namespace
{
BoolS DlogBool;

FloatS refFrequency = 1.0e9;
FloatS genLevel = -25;
FloatS loOffset = 1.1010e6;
FloatS loLevel  = 0;

BoolS bCheckFilters = true;
BoolS bCheckDSA = true;

BoolS bFrequencyGridEnable = false;
FloatS frequencyGridStart = 0.6e9;
FloatS frequencyGridStop = 8.5e9;
FloatS frequencyGridStep = 0.1e9;

BoolS1D bEnableModule(5);
BoolS bEnableModule1 = true;
BoolS bEnableModule2 = true;
BoolS bEnableModule3 = true;
BoolS bEnableModule4 = true;

BoolS1D bEnablePort(5);
BoolS bEnablePort1 = true;
BoolS bEnablePort2 = true;
BoolS bEnablePort3 = true;
BoolS bEnablePort4 = true;

BoolS bUseDigitizer = false;

BoolS bShowPlots = false;
BoolS bPlotSpectrum = false;
BoolS bPlotSamples = false;
BoolS bEnableVerbose = false;
BoolS bEnableDebug = false;
BoolS bEnableBreakPoints = false;
BoolS bEnableFrequencyDomainMeasurements = false;
FloatS extraSettleTime = 0;
FloatS detectorWaitTime = 0;
}

///////////////////////////////////////////////////////////////////////////////
// Support Functions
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

#define BREAKPOINT(text)  if(bEnableBreakPoints) pDatalogger->DLog(911, msrPin, 0, 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_NONE, (string("Break Point")+" at line "+ to_string(__LINE__) + text).c_str(), 1)

#define dout if(bEnableDebug) cout

////////////////////////////////////////////////////////////////////////////////
//
void PinToBrickModulePort(PinML pin, RF_BRICK& brick, RF_MODULE& module, RF_PORT& port)
{
    RF_PORT instance = (RF_PORT) UTL_GetInternalPinML(pin).GetPinRec(SITE_1, 0).GetBoardChannel();
    brick = (RF_BRICK) REDDRAGON::REDDRAGON_BRICK_PORT(instance);
    module = (RF_MODULE) REDDRAGON::REDDRAGON_PORT_MOD(instance);
    port = (RF_PORT) REDDRAGON::REDDRAGON_PORT_MOD_PORT(instance);
}

///////////////////////////////////////////////////////////////////////////////
//
    auto pinPairs(RF_MEASURE_MODE measureMode, bool oddSelected, bool evenSelected)
{

    vector<tuple<PinM, RF_BRICK, RF_MODULE, RF_PORT, PinM, RF_BRICK, RF_MODULE, RF_PORT>> pinPairs;

    int brickPorts = 32;

    static IntS msrIdxs[] =
            { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    static IntS srcIdxs[] =
            { 3, 4, 1, 2, 7, 8, 5, 6, 11, 12, 9, 10, 15, 16, 13, 14, 19, 20, 17, 18, 23, 24, 21, 22, 27, 28, 25, 26, 31, 32, 29, 30 };

    bool isPhx = !LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX");
    StringS oddBrickPinPrefix = (isPhx) ? StringS("Slot20_RF_") : StringS("Slot228_RF_");
    StringS evenBrickPinPrefix = (isPhx) ? StringS("Slot21_RF_") : StringS("Slot229_RF_");

    int start = (evenSelected && !oddSelected)? 1:0;
    int step =  (evenSelected && oddSelected)?  1:2;

    for (int i = start; i < brickPorts; i += step)
    {
        if(REDDRAGON_SUPPORT::isRD6() && !REDDRAGON_SUPPORT::isRD6Port(srcIdxs[i], msrIdxs[i]))
            continue;
    
        PinM srcPin = (((int) (srcIdxs[i]) % 2) ? oddBrickPinPrefix : evenBrickPinPrefix) + srcIdxs[i].GetText();
        PinM msrPin = (((int) (msrIdxs[i]) % 2) ? oddBrickPinPrefix : evenBrickPinPrefix) + msrIdxs[i].GetText();

        RF_BRICK srcBrick, msrBrick;
        RF_MODULE srcModule, msrModule;
        RF_PORT srcPort, msrPort;
        PinToBrickModulePort(srcPin, srcBrick, srcModule, srcPort);
        PinToBrickModulePort(msrPin, msrBrick, msrModule, msrPort);

        if ( RFDIAG.GetBrickSlot(srcBrick) < 0 or RFDIAG.GetBrickSlot(msrBrick) < 0) continue;
        if (!bEnableModule[msrModule] or !bEnablePort[msrPort]) continue;

        switch (measureMode)
        {
            case RF_SCALAR:
                pinPairs.push_back(make_tuple(srcPin, srcBrick, srcModule, srcPort, msrPin, msrBrick, msrModule, msrPort));
                break;
            default:
                pinPairs.push_back(make_tuple(msrPin, msrBrick, msrModule, msrPort, msrPin, msrBrick, msrModule, msrPort));
                break;
        };
    }
    return pinPairs;
}

///////////////////////////////////////////////////////////////////////////////
//
vector<double> linspace(double start, double stop, double step)
{
    vector<double> data;

    int numIntervals = max(1, int((stop - start) / step));
    data.resize(numIntervals + 1);
    data[0] = start;
    start = int(start / step) * step;
    for (int i = 1; i < numIntervals; ++i)
    {
        data[i] = start + step * i;
    }
    data[numIntervals] = stop;
    return data;
}

///////////////////////////////////////////////////////////////////////////////
// Data container for plotting XY
struct PlotXY
{
    std::map<double, std::map<StringS, double> > xy;

    void append(const StringS& id, double x, double y)
    {
        xy[x][id] = y;
    }

    void show(StringS title, StringS x_label, StringS y_label)
    {
        int numSamples = xy.size();
        int numSeries = xy.begin()->second.size();
        if (numSamples > 1 and numSeries)
        {

            GNUPlotSV plot(title, title);
            plot.SetBinaryDataFileMode(false);
            plot.SetPersist(true);
            plot.SetGrid(true);
            plot.SetXLabel(x_label);
            plot.SetYLabel(y_label);
            StringS1D headers(numSeries + 1, "");
            FloatS2D data(numSamples, numSeries + 1);

            int i = 0;

            for (auto const & x : xy)
            {
                data[i][0] = x.first;

                int j = 0;
                for (auto const & y : x.second)
                {
                    headers[j + 1] = y.first;
                    data[i][j + 1] = y.second;
                    j += 1;
                }
                i += 1;
            }

            plot.WriteToPipe("set autoscale y;");
            plot.PlotXY(data, headers);
            plot.DoPlot("/tmp/" + title + ".png");
            plot.Close();
            WriteSVArray(data, headers, "/tmp/" + title + ".txt");
        }
    }
};

///////////////////////////////////////////////////////////////////////////////
//
FloatS ReadPortDetector5(const UnsignedS& brick, const UnsignedS& module, const FloatS& detectorWaitTime = 50e-3)
{
    FloatS voltage = RFDIAG.ReadPortMonitor(brick, module, RF_PORT_DETECTOR_5, detectorWaitTime);
    FloatS power = -voltage * 40 + 25;
    dout << "DETECTOR_5" << " : " << voltage << "V, " << power << " dBm" << endl;
    return power;
}

    struct DigGenLevelParams {
        StringS hwTypeName;
        FloatS genLevel;
        ;
    };
    DigGenLevelParams digGenLevelParams[] {
        // hwType      genLevel 
        { "WDSPDIG",       -25 },
        { "DIGHB"  ,       -20 },
    };

    struct DigMsbParams {
        StringS hwTypeName;
        unsigned int sampleRateDiv;
    };
    DigMsbParams digMsbParams[] {
        // hwType   sampleRateDiv 
        { "WDSPDIG",        15 },
        { "DIGHB"  ,       300 },
    };

} // namespace


///////////////////////////////////////////////////////////////////////////////
// Hardware setup should be done here.
void REDDRAGONCheckMSB::TaskSetup()
{

    REDDRAGON_TRACE("REDDRAGONCheckMSB::TaskSetup", "ENTER")
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckMSB::TaskSetup", "EXIT");
        return;
    }
    
    ResetMuxesAndPorts();
    REDDRAGON_TRACE("REDDRAGONCheckMSB::TaskSetup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCheckMSB::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCheckMSB::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    // if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK )
    //RF.SetAutoCalLoadBoardExternalSourceOff();
    ResetMuxesAndPorts();
    REDDRAGON_TRACE("REDDRAGONCheckMSB::TaskCleanup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Initialize Task data
void REDDRAGONCheckMSB::InitParams()
{
    // characterization parameters added here.
    REDDRAGON_TRACE("REDDRAGONCheckMSB::InitParams", "ENTER")
    AddCharParameter("Reference Frequency", "Reference Frequency", refFrequency);
    AddCharParameter("Generator Level", "Generator Level", genLevel);
    AddCharParameter("LO offset", "LO offset", loOffset);
    AddCharParameter("LO Level", "LO Level", loLevel);

    AddCharParameter("Frequency GridEnable", "Frequency GridEnable", bFrequencyGridEnable);
    AddCharParameter("Frequency GridStart", "Frequency GridStart", frequencyGridStart);
    
    //get real GridStop / Max Source Freq
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    frequencyGridStop = RFDIAG.GetMaxSourceFrequency() < FloatS(8.5e9) ? RFDIAG.GetMaxSourceFrequency() : FloatS(8.5e9);

    AddCharParameter("Frequency GridStop", "Frequency GridStop", frequencyGridStop);
    AddCharParameter("Frequency GridStep", "Frequency GridStep", frequencyGridStep);

    AddCharParameter("Enable Module 1", "Enable Module 1", bEnableModule1);
    AddCharParameter("Enable Module 2", "Enable Module 2", bEnableModule2);
    AddCharParameter("Enable Module 3", "Enable Module 3", bEnableModule3);
    AddCharParameter("Enable Module 4", "Enable Module 4", bEnableModule4);

    AddCharParameter("Enable Port 1", "Enable Port 1", bEnablePort1);
    AddCharParameter("Enable Port 2", "Enable Port 2", bEnablePort2);
    AddCharParameter("Enable Port 3", "Enable Port 3", bEnablePort3);
    AddCharParameter("Enable Port 4", "Enable Port 4", bEnablePort4);

    AddCharParameter("Enable Breakpoints", "Enable Breakpoints", bEnableBreakPoints);
    AddCharParameter("Enable Plots", "Enable Plots", bShowPlots);
    AddCharParameter("Plot DSP Samples", "Plot DSP Samples", bPlotSamples);
    AddCharParameter("Plot DSP Spectrum", "Plot DSP Spectrum", bPlotSpectrum);
    AddCharParameter("Enable Verbose", "Enable Verbose", bEnableVerbose);
    AddCharParameter("Enable Debug", "Enable Debug", bEnableDebug);
    AddCharParameter("Extra Settle Time", "Extra Settle Time", extraSettleTime);
    AddCharParameter("Extra DET Wait Time", "Extra DET Wait Time", detectorWaitTime);

    AddCharParameter("Enable Filter Checks", "Enable Filter Checks", bCheckFilters);
    AddCharParameter("Enable DSA Check", "Enable DSA Check", bCheckDSA);
    AddCharParameter("Enable Frequency Domain Measurements","Enable Frequency Domain Measurements", bEnableFrequencyDomainMeasurements);

    REDDRAGON_TRACE("REDDRAGONCheckMSB::InitParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMSB::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    REDDRAGON_TRACE("REDDRAGONCheckMSB::UpdateCharParams", "ENTER")

    GetCharParameter("Frequency GridEnable", bFrequencyGridEnable);
    GetCharParameter("Frequency GridStart", frequencyGridStart);
    GetCharParameter("Frequency GridStop", frequencyGridStop);
    GetCharParameter("Frequency GridStep", frequencyGridStep);

    frequencyGridStart = max(FloatS(10e6), frequencyGridStart);
    frequencyGridStart = min(FloatS(8.5e9), frequencyGridStart);

    GetCharParameter("Enable Module 1", bEnableModule1);
    GetCharParameter("Enable Module 2", bEnableModule2);
    GetCharParameter("Enable Module 3", bEnableModule3);
    GetCharParameter("Enable Module 4", bEnableModule4);
    bEnableModule[1] = bEnableModule1;
    bEnableModule[2] = bEnableModule2;
    bEnableModule[3] = bEnableModule3;
    bEnableModule[4] = bEnableModule4;

    GetCharParameter("Enable Port 1", bEnablePort1);
    GetCharParameter("Enable Port 2", bEnablePort2);
    GetCharParameter("Enable Port 3", bEnablePort3);
    GetCharParameter("Enable Port 4", bEnablePort4);
    bEnablePort[1] = bEnablePort1;
    bEnablePort[2] = bEnablePort2;
    bEnablePort[3] = bEnablePort3;
    bEnablePort[4] = bEnablePort4;

    GetCharParameter("Enable Filter Checks", bCheckFilters);
    GetCharParameter("Enable DSA Check", bCheckDSA);

    GetCharParameter("Generator Level", genLevel);
    GetCharParameter("LO offset", loOffset);
    GetCharParameter("LO Level",  loLevel);

    GetCharParameter("Enable Plots", bShowPlots);
    GetCharParameter("Plot DSP Samples",  bPlotSamples);
    GetCharParameter("Plot DSP Spectrum", bPlotSpectrum);
    GetCharParameter("Enable Verbose", bEnableVerbose);
    GetCharParameter("Enable Breakpoints", bEnableBreakPoints);
    GetCharParameter("Enable Debug", bEnableDebug);
    GetCharParameter("Extra Settle Time", extraSettleTime);
    GetCharParameter("Enable Frequency Domain Measurements", bEnableFrequencyDomainMeasurements);

    REDDRAGON_TRACE("REDDRAGONCheckMSB::UpdateCharParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckMSB::DCVTaskExecute()
{
    REDDRAGON_TRACE("REDDRAGONCheckMSB::DCVTaskExecute", "ENTER");

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckMSB::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    UpdateCharParams();

    ///////////////////////////////////////////////////////////////////////////
    //Use generic datalogger
    DlogBool = true;
    pDatalogger->useRegistry(localRegistry);

    ///////////////////////////////////////////////////////////////////////////
    //Check if LB present
    if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK or using_sim)
    {
        if (bCheckDSA)
            CheckDSA();
        if (bCheckFilters)
            CheckFilters();
    }

    REDDRAGON_TRACE("REDDRAGONCheckMSB::DCVTaskExecute", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Port Module Check DSA7
void REDDRAGONCheckMSB::CheckDSA()
{
    REDDRAGON_TRACE("REDDRAGONCheckMSB::CheckDSA", "ENTER")

    IntS logNumDigits = 2;

    pDatalogger->DLogTestTitle("REDDRAGONCheckMSB_DSA");

    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;
    
    bool isDigHB = REDDRAGONBase::GetDigSlots("DIGHB").any();

    ///////////////////////////////////////////////////////////////////////////////
    // Check MSB DSA
    if (1)
    {
        std::vector<double> frequencies;

        if (bFrequencyGridEnable)
            frequencies = linspace(frequencyGridStart, frequencyGridStop, frequencyGridStep);
        else
            frequencies.push_back(refFrequency);

        PlotXY plot;

        for (auto const& pinPair : pinPairs(RF_INCIDENT,isBrickSelected(1),isBrickSelected(2)))
        {
            tie(srcPin, srcBrick, srcModule, srcPort, msrPin, msrBrick, msrModule, msrPort) = pinPair;

            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(srcPin, RF_AUTOCAL_50OHM));

            StringS seriesId;
            IO.Print(seriesId, "Br %d Mod %d Pt %d", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);

            REDDRAGON_TRACE("DCV Debug: Module = ", msrModule);

            REDDRAGON_TRACE("DCV Debug: MSB DSA Resolve Setup", "")
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup", msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            RF.SelectSetup("Setup");


            for (auto const& frequency : frequencies)
            {
                ///////////////////////////////////////////////////////////////
                // setup
                VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, frequency, genLevel, RF_PORT_SRC_MODE_A));
                VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 0.0, true, msrPort, 0.0));
                VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_6, RF_INCIDENT, -20, frequency, loOffset, RF_FILTER_NONE, 1.0e6, 7.0e6));

                //////////////////////////////////////////////////////////////
                // removing possible adjustments made in calls above
                // reprogramming generators and muxes
                if (1)
                {
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                    FloatS1D frlvl(2);

                    frlvl[0] = frequency;
                    frlvl[1] = genLevel;
                    RF_GENERATOR generator = (RF_GENERATOR) (int) RFDIAG.GetGeneratorID(srcBrick, RF_MODULE_1, RF_MUX_INPUT_A);
                    VERBOSE(RFDIAG.SendGeneratorCommand(generator, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                }

                //VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, 10.0));
                //VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, true, RF_PORT_DISCRIMINATOR_BYPASS, false));
                //VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, RF_PORT_DIPLEXER_3200MHZ, 0, RF_RD_FILTER_BYPASS));
                //VERBOSE(RFDIAG.SetIFFilter(msrBrick, msrModule, RF_MSB_FILTER_BYPASS));

                FloatS refPower;

                for (double dsaValue = 0.0; dsaValue < 32.0; dsaValue += 1)      //tests every combination, may need to just test bits for speed
                {
                    int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, dsaValue, 0, int(frequency / 100e6));

                    FloatS msrPower;
                    FloatS attenuation;

                    VERBOSE(RFDIAG.SetIFDSA(msrBrick, msrModule, dsaValue));


                    if (1)
                    { //debug
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                        msrPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);
                    }

#if 1
                    ///////////////////////////////////////////////////////////////
                    // Measure
                    if (not bEnableFrequencyDomainMeasurements)
                    {
                      UnsignedS numSamples = 1024;
                      double sampleRate = min(3e9, (double) (loOffset * numSamples * 2 / 300));

                      //VERBOSE(RF.SetDigitizer(msrPin, sampleRate, numSamples, 200e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
                      VERBOSE(RF.SetDigitizer(msrPin, sampleRate, numSamples));
                      VERBOSE(RF.Prepare());
                      TIME.Wait(extraSettleTime);

                      //////////////////////////////////////////////////////////////
                      // removing possible adjustments made in calls above
                      // reprogramming generators and muxes
                      if (1)
                      {
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                        FloatS1D frlvl(2);
                        frlvl[0] = frequency + loOffset;
                        frlvl[1] = loLevel;

                        //VERBOSE(RFDIAG.SetSourceMux(msrBrick, RF_MODULE_3, FloatS(frequency + loOffset), 10.0, RF_MUX_INPUT_A));
                        //VERBOSE(RFDIAG.SetMuxOutput(msrBrick, RF_MODULE_3, msrModule, 0.0, true));
                        //VERBOSE(RFDIAG.SetMuxInputDSA(msrBrick, RF_MODULE_3, RF_MUX_INPUT_A, 0.0));
                        //VERBOSE(RFDIAG.SetMuxOutput(msrBrick, RF_MODULE_3, msrModule, 0.0, true));
                        //VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                      }

                      VERBOSE(RFDIAG.SetIFDSA(msrBrick, msrModule, dsaValue));
                      UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                      VERBOSE(RF.StartMeasure(msrPin));
                      VERBOSE(RF.Wait(msrPin));
                      TIME.Wait(extraSettleTime);

                      FloatM1D samples;
                      RF.ReadTimeDomain(msrPin, RF_DATA_RAW, samples, UTL_VOID);
                      //FloatS1D temp = samples[SITE_1];
                      //FloatS average = MATH.Average(temp);
                      //if (!using_sim)
                      //  msrPower = 20 * MATH.Log(MATH.RMS(temp - average));

                      FloatM1D freqArray;
                      RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM,RF_DATA_RAW, freqArray, UTL_VOID);
                      IntS SignalBin = BinNumberReal(loOffset, sampleRate, numSamples);
                      if (!using_sim)
                        msrPower = freqArray[SITE_1][SignalBin];

                      if (bPlotSamples)
                      {
                        StringS title;
                        IO.Print(title, "Samples DSA %.2edB Msr %s at freq %.2eHz", FloatS(dsaValue), msrPin.GetName(), FloatS(loOffset));
                        GNUPlotSV plot("Samples", title);
                        plot.SetPersist(true);
                        plot.PlotTimeDomain(0, samples[SITE_1], sampleRate, msrPin.GetName());
                        plot.SetTitle(title);
                        plot.Close();
                      }
                      if (bPlotSpectrum)
                      {
                        StringS title;
                        IO.Print(title, "Spectrum DSA %.2edB Msr %s at freq %.2eHz", FloatS(dsaValue), msrPin.GetName(), FloatS(loOffset));
                        GNUPlotSV plot("Spectrum", title);
                        plot.SetPersist(true);
                        plot.PlotdBm(0, samples[SITE_1], sampleRate, msrPin.GetName());
                        plot.SetTitle(title);
                        plot.DoPlot();
                        plot.Close();
                      }
                    }

                    else
                    {
                      UnsignedS numSamples = 4096;
                      double sampleRate = 4.096e6;
                      int bin = (int) round((double) (loOffset/sampleRate*numSamples));

                      //VERBOSE(RF.SetDigitizer(msrPin, sampleRate, numSamples, 200e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
                      VERBOSE(RF.SetDigitizer(msrPin, sampleRate, numSamples));
                      VERBOSE(RF.Prepare());
                      TIME.Wait(extraSettleTime);
                      VERBOSE(RFDIAG.SetIFDSA(msrBrick, msrModule, dsaValue));
                      VERBOSE(RFDIAG.SetSourceMux(msrBrick, RF_MODULE_3, FloatS(frequency + loOffset), 10.0, RF_MUX_INPUT_A));
                      VERBOSE(RFDIAG.SetMuxOutput(msrBrick, RF_MODULE_3, msrModule, 0.0, true));

                      UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                      //////////////////////////////////////////////////////////////
                      // removing possible adjustments made in calls above
                      // reprogramming generators and muxes
                      if (1)
                      {
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                        FloatS1D frlvl(2);
                        frlvl[0] = frequency + loOffset;
                        frlvl[1] = loLevel;

                        VERBOSE(RFDIAG.SetSourceMux(msrBrick, RF_MODULE_3, FloatS(frequency + loOffset), 10.0, RF_MUX_INPUT_A));
                        VERBOSE(RFDIAG.SetMuxOutput(msrBrick, RF_MODULE_3, msrModule, 0.0, true));
                        VERBOSE(RFDIAG.SetMuxInputDSA(msrBrick, RF_MODULE_3, RF_MUX_INPUT_A, 0.0));
                        VERBOSE(RFDIAG.SetMuxOutput(msrBrick, RF_MODULE_3, msrModule, 0.0, true));
                        VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                      }

                      UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                      VERBOSE(RF.StartMeasure(msrPin));
                      VERBOSE(RF.Wait(msrPin));
                      TIME.Wait(extraSettleTime);

                      FloatM1D spectrum;
                      RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID/*simdata*/);
                      FloatS1D temp = spectrum[SITE_1];
                      msrPower = temp[bin] - 13; // - 13 to match expected relative level of RMS method.

                      FloatM1D samples;
                      RF.ReadTimeDomain(msrPin, RF_DATA_RAW, samples, UTL_VOID);

                      if (bPlotSamples)
                      {
                        StringS title;
                        IO.Print(title, "Samples DSA %.2edB Msr %s at freq %.2eHz", FloatS(dsaValue), msrPin.GetName(), FloatS(loOffset));
                        GNUPlotSV plot("Samples", title);
                        plot.SetPersist(true);
                        plot.PlotTimeDomain(0, samples[SITE_1], sampleRate, msrPin.GetName());
                        plot.SetTitle(title);
                        plot.Close();
                      }
                      if (bPlotSpectrum)
                      {
                        StringS title;
                        IO.Print(title, "Spectrum DSA %.2edB Msr %s at freq %.2eHz", FloatS(dsaValue), msrPin.GetName(), FloatS(loOffset));
                        GNUPlotSV plot("Spectrum", title);
                        plot.SetPersist(true);
                        plot.PlotdBm(0, samples[SITE_1], sampleRate, msrPin.GetName());
                        plot.SetTitle(title);
                        plot.DoPlot();
                        plot.Close();
                      }
                    }

                    if (1)
                    { //debug
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                        ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);
                    }
#endif
                    REDDRAGON_TRACE("DCV Debug: MSB DSA Measure = ", msrPower);

                    BREAKPOINT("");

                    ///////////////////////////////////////////////////////////////
                    // attenuation calculation and adding data to plot
                    if (dsaValue == 0.0)      //Ref Measurement
                    {
                        refPower = msrPower;
                    }
                    attenuation = -(msrPower - refPower);
                    plot.append(seriesId, frequency, attenuation);

                    ///////////////////////////////////////////////////////////////
                    // Logging
                    FloatS limitTarget, limitLow, limitHigh;
                    StringS limitsName;
                    if (dsaValue == 0.0)      //Ref Measurement
                    {			
                        if (isDigHB) //if using DigHB, use DigHB's limits under a different limit block
                            IO.Print(limitsName, "DSA_REF@%.2eHz_DigHB", FloatS(frequency));                       
                        else
                            IO.Print(limitsName, "DSA_REF@%.2eHz", FloatS(frequency));

                        GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY);
                        if (using_sim)
                            refPower = limitTarget;

                        StringS logComment;
                        IO.Print(logComment, "\tMSB_DSA%i_Ref; Msr %s Brick %i Module %i, RF_INCIDENT; Src %s Freq %.2eHz", (IntS) msrModule, msrPin.GetName(), (IntS) msrBrick, (IntS) msrModule, srcPin.GetName(), (FloatS)frequency);
                        DlogBool &= pDatalogger->DLog(testID-10, msrPin, refPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, logNumDigits);
                    }

                    IO.Print(limitsName, "DSA_ATT@%.2eHz", FloatS(frequency));
                    GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY);
                    if (using_sim)
                        attenuation = dsaValue;

                    StringS logComment;
                    IO.Print(logComment, "\tMSB_DSA%i_%idB; Msr %s Brick %i Module %i, RF_INCIDENT; Src %s  Freq %.2eHz", (IntS) msrModule, IntS(dsaValue), msrPin.GetName(), (IntS) msrBrick, (IntS) msrModule, srcPin.GetName(), (FloatS) frequency);
                    DlogBool &= pDatalogger->DLog(testID, msrPin, attenuation, dsaValue, dsaValue + limitLow, dsaValue + limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, logNumDigits);

                    ///////////////////////////////////////////////////////////////
                    //
                    if (tr_sp->reset_flag != EVs_RUN_MODE)
                        throw std::exception();
                } //End of DSA loop

                pDatalogger->DLogTestMessage(0, "");

            } //End of frequency loop

            ///////////////////////////////////////////////////////////////////////
            // Cleanup
            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(srcPin, RF_AUTOCAL_OPEN));

            RF.DeleteSetup("Setup");

            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);
        }

        if (bShowPlots)
            plot.show("MSB_DSA", "Frequency", "dB");
    } //end of unconditional block

    REDDRAGON_TRACE("REDDRAGONCheckMSB::CheckDSA", "EXIT");
}

///////////////////////////////////////////////////////////////////////////////
// MSB Check  Filters
void REDDRAGONCheckMSB::CheckFilters()
{
    REDDRAGON_TRACE("DCV Debug: REDDRAGONCheckMSB::CheckFilters", "ENTER")

    IntS logNumDigits = 2;

    pDatalogger->DLogTestTitle("REDDRAGONCheckMSB_Filter");

    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;

    ///////////////////////////////////////////////////////////////////////////////
    // Check Filters
    if (1)
    {
        static vector<tuple<RF_MSB_FILTER, StringS, double, double, double> > filters =
        {
            make_tuple(RF_MSB_FILTER(-1), "MSB_FILTER_ISOLATED", 10e6, 800e6, 100e6),
            make_tuple(RF_MSB_FILTER_BYPASS, "MSB_FILTER_BYPASS", 10e6, 800e6, 100e6),
            make_tuple(RF_MSB_FILTER_LP_900MHZ, "MSB_FILTER_LP_900MHz", 10e6, 800e6, 100e6),
            make_tuple(RF_MSB_FILTER_LP_1900MHZ, "MSB_FILTER_LP_1900MHz", 10e6, 800e6, 100e6),
            make_tuple(RF_MSB_FILTER_LP_2400MHZ, "MSB_FILTER_LP_2400MHz", 10e6, 800e6, 100e6),
        };

        FloatS genLevel = -25;
        StringS digType = "";
        GetGenLevelValues(genLevel, digType);

        for (auto const& filter : filters)      //tests every combination, may need to just test bits for speed
        {
            RF_MSB_FILTER filterId;
            StringS filterName;
            double loOffsetGridStart;
            double loOffsetGridStop;
            double loOffsetGridStep;

            tie(filterId, filterName, loOffsetGridStart, loOffsetGridStop, loOffsetGridStep) = filter;

            PlotXY plot;
            StringS plotSerieName = "";

            std::vector<double> loOffsets = linspace(loOffsetGridStart, loOffsetGridStop, loOffsetGridStep);

            for (auto const& pinPair : pinPairs(RF_INCIDENT,isBrickSelected(1),isBrickSelected(2)))
            {
                tie(srcPin, srcBrick, srcModule, srcPort, msrPin, msrBrick, msrModule, msrPort) = pinPair;
                IO.Print(plotSerieName, "Br %d Mod %d Pt %d", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);

                REDDRAGON_TRACE("DCV Debug: Setup", "")

                RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
                RF.DefineSetup("Setup", msrPin, RF_MEASURE);
                RF.ResolveSetup("Setup");
                RF.SelectSetup("Setup");

                for (auto const& loOffset : loOffsets)
                {
                    REDDRAGON_TRACE("DCV Debug: LO offset", loOffset);

                    int testID = GetDlogTestID(0, 0, 0, 0, 0, filterId, 0, 0, (int) (loOffset / 100e6));

                    FloatS msrPower;
                    RFPortDiplexerS rfPortDiplexer = RF_PORT_DIPLEXER_3200MHZ;

                    ///////////////////////////////////////////////////////////////
                    // setup
                    FloatS frequency = 2.0e9;
                    VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, frequency, genLevel, RF_PORT_SRC_MODE_A));
                    VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 0.0, true, msrPort, 0.0));
                    VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_6, RF_INCIDENT, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_6, frequency), frequency, loOffset, RF_FILTER_NONE, 1.0e6, 7.0e6));



                    //////////////////////////////////////////////////////////////
                    // removing possible adjustments made in calls above
                    // reprogramming generators and muxes
                    if (1)
                    {
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                        FloatS1D frlvl(2);

                        frlvl[0] = frequency;
                        frlvl[1] = genLevel;
                        RF_GENERATOR generator = (RF_GENERATOR) (int) RFDIAG.GetGeneratorID(srcBrick, RF_MODULE_1, RF_MUX_INPUT_A);
                        VERBOSE(RFDIAG.SendGeneratorCommand(generator, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));

                        frlvl[0] = frequency + loOffset;
                        frlvl[1] = loLevel;
                        VERBOSE(RFDIAG.SetMuxInputDSA(msrBrick, RF_MODULE_3, RF_MUX_INPUT_A, 0.0));
                        VERBOSE(RFDIAG.SetMuxOutput(msrBrick, RF_MODULE_3, msrModule, 0.0, true));
                        VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                    }

                    VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, 0));
                    VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, true, RF_PORT_DISCRIMINATOR_1_6GHZ, false));
                    VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, rfPortDiplexer, 0, RF_RD_FILTER_BYPASS));

                    ///////////////////////////////////////////////////////////////
                    // Logging
                    FloatS limitTarget, limitLow, limitHigh;
                    StringS limitsName;
                    IO.Print(limitsName, "%s@%.2eHz", StringS(filterName), FloatS(loOffset));

                    // order is important. Limits first. Will bypass that frequency if we don't check results and not interested in plots
                    if (not (GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY) or bShowPlots))
                        continue;
                    {

                        { //Debug
                            UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                            ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);
                        }

                        ///////////////////////////////////////////////////////////////
                        // Measure

                        UnsignedS numSamples = 2048;
                        unsigned int sampleRateDiv = 0;
                        GetMsbValues(sampleRateDiv);
                        // Arbitrary values. Only used to verify circuity is not broken.
                        double sampleRate = min(2.123456e9, (double) (loOffset * numSamples * 2 / sampleRateDiv));

                        //VERBOSE(RF.SetDigitizer(msrPin, sampleRate, numSamples, 200e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
                        VERBOSE(RF.SetDigitizer(msrPin, sampleRate, numSamples));
                        VERBOSE(RF.Prepare());
                        VERBOSE(RFDIAG.SetIFFilter((RF_BRICK )msrBrick, (RF_MODULE )msrModule, filterId));
                        if (digType == "DIGHB")
                            VERBOSE(RFDIAG.SetIFDSA(msrBrick, msrModule, 10));
                        else
                            VERBOSE(RFDIAG.SetIFDSA(msrBrick, msrModule, 18));
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                        VERBOSE(RF.StartMeasure(msrPin));
                        VERBOSE(RF.Wait(msrPin));
                        TIME.Wait(extraSettleTime);

                        FloatM1D samples;
                        RF.ReadTimeDomain(msrPin, RF_DATA_RAW, samples, UTL_VOID);

                        if (digType == "DIGHB")
                        {
                            FloatS1D temp = samples[SITE_1];
                            FloatS average  = MATH.Average(temp);
                            if (!using_sim)
                              msrPower = 20 * MATH.Log(MATH.RMS(temp-average));
                        }
                        else
                        {
                            FloatM1D freqArray;
                            RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM,RF_DATA_RAW, freqArray, UTL_VOID);
                            IntS SignalBin = BinNumberReal(loOffset, sampleRate, numSamples);
                            if (!using_sim)
                              msrPower = freqArray[SITE_1][SignalBin];
                        }

                        if (bPlotSamples)
                        {
                          StringS title;
                          IO.Print(title, "Samples %s Msr %s at freq %.2eHz", StringS(filterName), msrPin.GetName(), FloatS(loOffset));
                          GNUPlotSV plot("Samples", title);
                          plot.SetPersist(true);
                          plot.PlotTimeDomain(0, samples[SITE_1], sampleRate, msrPin.GetName());
                          plot.SetTitle(title);
                          plot.Close();
                        }
                        if (bPlotSpectrum)
                        {
                          StringS title;
                          IO.Print(title, "Spectrum %s Msr %s at freq %.2eHz", StringS(filterName), msrPin.GetName(), FloatS(loOffset));
                          GNUPlotSV plot("Spectrum", title);
                          plot.SetPersist(true);
                          plot.PlotdBm(0, samples[SITE_1], sampleRate, msrPin.GetName());
                          plot.SetTitle(title);
                          plot.DoPlot();
                          plot.Close();
                        }
                    }


                    if (1)
                    { //debug
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                        ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);
                    }

                    REDDRAGON_TRACE("DCV Debug: Measured power = ", msrPower);
                    BREAKPOINT("");

                    ///////////////////////////////////////////////////////////////
                    // adding data to plot
                    plot.append(plotSerieName, loOffset, msrPower);

                    ///////////////////////////////////////////////////////////////
                    // Logging

                    if (using_sim)
                        msrPower = limitTarget;

                    StringS logComment;
                    IO.Print(logComment, "\t%s Msr %s, Brick %i, Module %i; RF_INCIDENT, Src %s, LO %.2eHz, Freq %.2eHz", StringS(filterName), msrPin.GetName(), (IntS) msrBrick, (IntS) msrModule, srcPin.GetName(), FloatS(loOffset), FloatS(frequency));
                    if (StringS(filterName) == "MSB_FILTER_ISOLATED") // No lower limit for Isolated Filter
                        DlogBool &= pDatalogger->DLog(testID++, msrPin, msrPower, limitTarget, TR_NO_FLOAT, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, logNumDigits);
                    else
                        DlogBool &= pDatalogger->DLog(testID++, msrPin, msrPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, logNumDigits);

                } //end of loOffset loop

                ///////////////////////////////////////////////////////////////////////
                // Cleanup
                RF.DeleteSetup("Setup");

                RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
                RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
                RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

                if (tr_sp->reset_flag != EVs_RUN_MODE)
                    throw std::exception();
            } // end of pins loop

            pDatalogger->DLogTestMessage(0, "");

            if (bShowPlots)
                VERBOSE(plot.show(filterName, "Frequency", "dB"));

            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();
        } //end  filters loop

        if (tr_sp->reset_flag != EVs_RUN_MODE)
            throw std::exception();

    } //end of unconditional block

    REDDRAGON_TRACE("DCV Debug: REDDRAGONCheckMSB::CheckFilters ", "EXIT");
}

void REDDRAGONCheckMSB::GetGenLevelValues(FloatS& genLevel, StringS& digType)
{
    bool isFound(false);
    for (auto const &digGenLevelParam : digGenLevelParams) {
      if (GetDigSlots(digGenLevelParam.hwTypeName).any()) {
        if (isFound)
          throw TaskIncompleteException("Only one DSP DIG instrument type is allowed"); // multiple hwtypes found
        else {
          isFound = true;
          genLevel = digGenLevelParam.genLevel;
          digType = digGenLevelParam.hwTypeName;
        }
      }
    }
    if (!isFound)
      throw TaskIncompleteException("At least one DSP DIG instrument type is required"); // no hwtypes found
}

void REDDRAGONCheckMSB::GetMsbValues(unsigned int& sampleRateDiv)
{
    bool isFound(false);
    for (auto const &digMsbParam : digMsbParams) {
      if (GetDigSlots(digMsbParam.hwTypeName).any()) {
        if (isFound)
          throw TaskIncompleteException("Only one DSP DIG instrument type is allowed"); // multiple hwtypes found
        else {
          isFound = true;
          sampleRateDiv = digMsbParam.sampleRateDiv;
        }
      }
    }
    if (!isFound)
      throw TaskIncompleteException("At least one DSP DIG instrument type is required"); // no hwtypes found
}

///////////////////////////////////////////////////////////////////////////////
//
UDSTASK_CLASS(REDDRAGONCheckMSB)
