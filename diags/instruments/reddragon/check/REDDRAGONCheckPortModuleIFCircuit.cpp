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
#include <string.h>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>
#include <tuple>

#include "REDDRAGONBase.h"
#include "REDDRAGONCheckPortModuleIFCircuit.h"
#include "REDDRAGONCheckTestIDRegistry.h"
#include "GNUplotSV.h"
#include "DcvDlogControl.h"
#include "DiagCommonSupport.h"
#include "support_lib/rf/rf_math.h"
#include "rf/diag/RFDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "reddragon.h" // for REDDRAGON_BRICK_PORT and REDDRAGON_PORT_MOD_PORT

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
FloatS loLevel =  0;

FloatS sampleRate = 4.096e6;
FloatS numSamples =  4096;
FloatS numAverages = 16;

BoolS bCheckFilter = true;
BoolS bCheckDiplexer = true;
BoolS bCheckDSA7 = true;
FloatS dsaStep = 0.25;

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
BoolS bEnablePort2 = false;
BoolS bEnablePort3 = false;
BoolS bEnablePort4 = false;

BoolS bShowPlots = false;
BoolS bEnableVerbose = false;
BoolS bEnableDebug = false;
BoolS bEnableBreakPoints = false;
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

#define dout if(bEnableDebug) cout<<"DCV DEBUG: "

///////////////////////////////////////////////////////////////////////////////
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

        if (RFDIAG.GetBrickSlot(srcBrick) < 0 or RFDIAG.GetBrickSlot(msrBrick) < 0)
            continue;
        if (!bEnableModule[msrModule] or !bEnablePort[msrPort])
            continue;


        switch (measureMode)
        {
            case RF_SCALAR:
                pinPairs.push_back(make_tuple(msrPin, msrBrick, msrModule, msrPort, srcPin, srcBrick, srcModule, srcPort));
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

struct IFParams {
    StringS hwTypeName;
    double dsaGenLevel;
};
IFParams iFParams[] {
  // hwType, genLevel
  { "WDSPDIG",    -18.0 },
  { "DIGHB"  ,    -22.0 },
};

struct DigFilterParams {
   StringS hwTypeName;
   double digClockRate;
   unsigned int digNumSamples;
};
DigFilterParams digFilterParams[] {
   // hwType    ClockRate samples 
   { "WDSPDIG",  2.304e9,  230400 },
   { "DIGHB"  ,  384.0e6,    3840 },
};

struct DigDiplexerParams {
   StringS hwTypeName;
   double digClockRate;
   unsigned int digNumSamples;
};
DigDiplexerParams digDiplexerParams[] {
   // hwType    ClockRate samples 
   { "WDSPDIG",  2.304e9,   23040 },
   { "DIGHB"  ,  384.0e6,    3840 },
};

}

///////////////////////////////////////////////////////////////////////////////
// Hardware setup should be done here.
void PortModuleIFCircuit::TaskSetup()
{

    REDDRAGON_TRACE("PortModuleIFCircuit::TaskSetup", "ENTER")
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("PortModuleIFCircuit::TaskSetup", "EXIT");
        return;
    }
    
    ResetMuxesAndPorts();
    REDDRAGON_TRACE("PortModuleIFCircuit::TaskSetup", "EXIT")
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void PortModuleIFCircuit::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("PortModuleIFCircuit::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    // if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK )
    //RF.SetAutoCalLoadBoardExternalSourceOff();
    ResetMuxesAndPorts();
    REDDRAGON_TRACE("PortModuleIFCircuit::TaskCleanup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Initialize Task data
void PortModuleIFCircuit::InitParams()
{
    // characterization parameters added here.
    REDDRAGON_TRACE("PortModuleIFCircuit::InitParams", "ENTER")
    AddCharParameter("Reference Frequency", "Reference Frequency", refFrequency);
    AddCharParameter("Generator Level", "Generator Level", genLevel);
    AddCharParameter("LO offset", "LO offset", loOffset);
    AddCharParameter("LO Level", "LO Level", loLevel);

    AddCharParameter("Frequency Grid Enable", "Frequency Grid Enable", bFrequencyGridEnable);
    AddCharParameter("Frequency Grid Start", "Frequency Grid Start", frequencyGridStart);
    
    //get real GridStop / Max Source Freq
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    frequencyGridStop = RFDIAG.GetMaxSourceFrequency() < FloatS(8.5e9) ? RFDIAG.GetMaxSourceFrequency() : FloatS(8.5e9);

    AddCharParameter("Frequency Grid Stop", "Frequency Grid Stop", frequencyGridStop);
    AddCharParameter("Frequency Grid Step", "Frequency Grid Step", frequencyGridStep);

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
    AddCharParameter("Enable Verbose", "Enable Verbose", bEnableVerbose);
    AddCharParameter("Enable Debug", "Enable Debug", bEnableDebug);
//    AddCharParameter("Extra Settle Time", "Extra Settle Time", extraSettleTime);
    AddCharParameter("Extra DET Wait Time", "Extra DET Wait Time", detectorWaitTime);

    AddCharParameter("Enable Check DSA7", "Enable Check DSA7", bCheckDSA7);
    AddCharParameter("DSA7 Step", "DSA7 Step", dsaStep);

    AddCharParameter("Enable Check Filter", "Enable Check Filter", bCheckFilter);
    AddCharParameter("Enable Check Diplexer", "Enable Check Diplexer", bCheckDiplexer);

    REDDRAGON_TRACE("PortModuleIFCircuit::InitParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleIFCircuit::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    REDDRAGON_TRACE("PortModuleIFCircuit::UpdateCharParams", "ENTER")

    GetCharParameter("Frequency Grid Enable", bFrequencyGridEnable);
    GetCharParameter("Frequency Grid Start", frequencyGridStart);
    GetCharParameter("Frequency Grid Stop", frequencyGridStop);
    GetCharParameter("Frequency Grid Step", frequencyGridStep);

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

    GetCharParameter("Enable Check Diplexer", bCheckDiplexer);
    GetCharParameter("Enable Check Filter", bCheckFilter);
    GetCharParameter("Enable Check DSA7", bCheckDSA7);
    GetCharParameter("DSA7 Step", dsaStep);
    dsaStep = max((double) dsaStep, 0.25);
    dsaStep = min((double) dsaStep, 31.75);

    GetCharParameter("Generator Level", genLevel);
    GetCharParameter("LO offset", loOffset);
    GetCharParameter("LO Level",  loLevel);
    GetCharParameter("Enable Plots", bShowPlots);
    GetCharParameter("Enable Verbose", bEnableVerbose);
    GetCharParameter("Enable Breakpoints", bEnableBreakPoints);
    GetCharParameter("Enable Debug", bEnableDebug);
    GetCharParameter("Extra Settle Time", extraSettleTime);
    GetCharParameter("Extra DET Wait Time", detectorWaitTime);

    REDDRAGON_TRACE("PortModuleIFCircuit::UpdateCharParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleIFCircuit::DCVTaskExecute() // Used to execute a Task
{
    REDDRAGON_TRACE("PortModuleIFCircuit::DCVTaskExecute", "ENTER");

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("PortModuleIFCircuit::DCVTaskExecute", "EXIT");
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
        if (bCheckDSA7)
            CheckDSA7();
        if (bCheckFilter)
            CheckFilter();
        if (bCheckDiplexer)
            CheckDiplexer();
    }

    REDDRAGON_TRACE("PortModuleIFCircuit::DCVTaskExecute", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Port Module Check DSA7
void PortModuleIFCircuit::CheckDSA7()
{
    REDDRAGON_TRACE("PortModuleIFCircuit::CheckDSA7", "ENTER")


    IntS numDigitsToLog = 2;

    pDatalogger->DLogTestTitle("REDDRAGONCheckPortModule_IF_DSA7");

    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;

    ///////////////////////////////////////////////////////////////////////////////
    // Check Port DSA 7
    if (1)
    {
        std::vector<double> frequencies;

        if (bFrequencyGridEnable)
            frequencies = linspace(frequencyGridStart, frequencyGridStop, frequencyGridStep);
        else
            frequencies.push_back(refFrequency);

        PlotXY plot;

        
        for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
        {
            tie(msrPin, msrBrick, msrModule, msrPort, srcPin, srcBrick, srcModule, srcPort) = pinPair;

            if (!using_sim)   VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_THRU));

            StringS seriesId;
            IO.Print(seriesId, "Br %d Mod %d Pt %d", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);

            REDDRAGON_TRACE("DCV Debug: Module = ", msrModule);

            REDDRAGON_TRACE("DCV Debug: DSA7 Resolve Setup", "")
            RF.DefineSetup("SetupIFDSA", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("SetupIFDSA", msrPin, RF_MEASURE);
            RF.ResolveSetup("SetupIFDSA");
            RF.SelectSetup("SetupIFDSA");

            for (auto const& frequency : frequencies)
            {

                FloatS refPower;
                vector<double> dsaValues = linspace(0, 31.75, dsaStep);
                for (const auto dsaValue : dsaValues)
                {
                    int testID =  dsaValue * 10000 + (int) (frequency / 1e6);

                    FloatS msrPower;
                    FloatS attenuation;

                    ///////////////////////////////////////////////////////////////
                    // setup

                    VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_3, RF_SCALAR, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_3, frequency), frequency, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));
                    VERBOSE(RF.SetDigitizer(msrPin, sampleRate ,numSamples, numAverages));
                    VERBOSE(RF.Prepare());
                    double dsaGenLevel = -22;
                    GetIFCircuitValues(dsaGenLevel);

                    VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, frequency, dsaGenLevel, RF_PORT_SRC_MODE_A));

                    //////////////////////////////////////////////////////////////
                    // removing possible adjustments made in calls above
                    // reprogramming generators and muxes
                    if (1)
                    {
                        BREAKPOINT("");
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                        FloatS1D frlvl(2);

                        frlvl[0] = frequency;
                        frlvl[1] = dsaGenLevel;
                        if (srcBrick == RF_BRICK_1)
                            VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                        if (srcBrick == RF_BRICK_2)
                            VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_2, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));

                        frlvl[0] = frequency + loOffset;
                        frlvl[1] = loLevel; 
                        //MK work-around for mux gain block bypassed between 3 and 7GHz LO:
                        if (frlvl[0]>3.0e+09 && frlvl[0]<7.0e+09)
                            frlvl[1]+=20;  //~17dB gain block bypassed 
                        
                        VERBOSE(RFDIAG.SetMuxInputDSA(msrBrick, RF_MODULE_3, RF_MUX_INPUT_A, 0.0));
                        VERBOSE(RFDIAG.SetMuxOutput(msrBrick, RF_MODULE_3, srcModule, 0.0, false));
                        VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                        BREAKPOINT("");
                    }

                    //////////////////////////////////////////////////////////////
                    //
                    VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 0.0, false, srcPort, 0.0));
                    VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_SCALAR, 0.0, false, 31.75));
                    VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, false, RF_PORT_DISCRIMINATOR_BYPASS, false));
                    VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, RF_PORT_DIPLEXER_7MHZ, dsaValue, RF_RD_FILTER_LP_25MHZ));

                    ///////////////////////////////////////////////////////////////
                    // Measure
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    //Read Dig
                    TIME.Wait(0.010);
                    RF.StartMeasure(msrPin);
                    RF.Wait(msrPin);

                    BoolM1D overrangeM1D;
                    RF.ReadDigitizerOverrangeFlag(msrPin, overrangeM1D, UTL_VOID);
                    if(overrangeM1D.AnyEqual(true))
                        std::cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE."<< std::endl;

                    FloatM power;
                    RF.ReadPower(msrPin,power,UTL_VOID);
                    msrPower = power[SITE_1];

                    REDDRAGON_TRACE("DCV Debug: DSA 7 Measure = ", msrPower);

                    BREAKPOINT("");

                    ///////////////////////////////////////////////////////////////
                    // attenuation calculation and adding data to plot
                    if (dsaValue == 0.0)      //Ref Measurement
                    {
                        refPower = msrPower;
                    }
                    attenuation = -(msrPower - refPower) * (31.00 / 31.00); // correction factor to  detector reading (31.0/29.40)
                    plot.append(seriesId, frequency, attenuation);

                    ///////////////////////////////////////////////////////////////
                    // Logging
                    FloatS limitTarget, limitLow, limitHigh;
                    StringS limitsName;

                    if (dsaValue == 0.0)      //Ref Measurement
                    {
                        IO.Print(limitsName, "DSA7_REF@%.2eHz", FloatS(frequency));
                        GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY);
                        if (using_sim)
                            refPower = limitTarget;

                        StringS logComment;
                        IO.Print(logComment, "\tDSA7_Ref; Brick %i Module %i RF_INCIDENT; Src %s Msr %s Freq %.2eHz", (IntS) msrBrick, (IntS) msrModule, srcPin.GetName(), msrPin.GetName(), refFrequency);
                        DlogBool &= pDatalogger->DLog(testID++, msrPin, refPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, logComment, numDigitsToLog);
                    }

                    IO.Print(limitsName, "DSA7_ATT@%.2eHz", FloatS(frequency));
                    GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY);
                    if (using_sim)
                        attenuation = dsaValue;

                    StringS logComment;
                    IO.Print(logComment, "\tDSA7 %idB; Msr: %s, RF_INCIDENT, Src: %s, Freq %.2eHz, Level %.2edBm", IntS(dsaValue), msrPin.GetName(), srcPin.GetName(), FloatS(frequency), FloatS(dsaGenLevel));
                    DlogBool &= pDatalogger->DLog(testID++, msrPin, attenuation, dsaValue, dsaValue + limitLow, dsaValue + limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                    ///////////////////////////////////////////////////////////////
                    //
                    if (tr_sp->reset_flag != EVs_RUN_MODE)
                        throw std::exception();
                } //end of DSA loop
                pDatalogger->DLogTestMessage(0, "");
            } //end of frequency loop
        }

        if (!using_sim)
            VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_OPEN));

        if (bShowPlots)
            plot.show("Port RF Amplifier U58", "Frequency", "dB");

        ///////////////////////////////////////////////////////////////////////
        // Cleanup
        RF.DeleteSetup("SetupIFDSA");

        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

    } //end of pins loop

    REDDRAGON_TRACE("PortModuleIFCircuit::CheckDSA7", "EXIT");
}

///////////////////////////////////////////////////////////////////////////////
// Port Module Check IF Filters
void PortModuleIFCircuit::CheckFilter()
{
    REDDRAGON_TRACE("DCV Debug: PortModuleIFCircuit::CheckFilters", "ENTER")

    IntS numDigitsToLog = 2;
       FloatS refFrequencyFilter = 5e9;

    pDatalogger->DLogTestTitle("REDDRAGONCheckPortModule_IF_Filter");

    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;
    
    bool isDigHB = REDDRAGONBase::GetDigSlots("DIGHB").any();

    ///////////////////////////////////////////////////////////////////////////////
    // Check Filters
    if (1)
    {
        double genLevel = -33;
        unsigned int numSamples = 230400;//   FOR WDSP
        double sampleRate = 2.304e9;// FOR WDSP
        StringS digType = "";
        GetDigFilterValues(sampleRate, numSamples, digType); //get infor for each DIG type 

        static vector<tuple<RF_PORT_FILTER, StringS, double, double, double> > filters =
        {
                make_tuple(RF_RD_FILTER_BYPASS, "RF_FILTER_BYPASS", 10e6, 3.2e9, 100e6),
                make_tuple(RF_RD_FILTER_BP_1MHZ, "RF_FILTER_BP_1MHZ", 0.1e6, 2.5e6, 0.05e6),
                make_tuple(RF_RD_FILTER_LP_25MHZ, "RF_FILTER_LP_25MHZ", 1e6, 50e6, 1e6),
                make_tuple(RF_RD_FILTER_LP_50MHZ, "RF_FILTER_LP_50MHZ", 20e6, 100e6, 2e6),
                make_tuple(RF_RD_FILTER_LP_100MHZ, "RF_FILTER_LP_100MHZ", 50e6, 200e6, 5e6),
                make_tuple(RF_RD_FILTER_LP_200MHZ, "RF_FILTER_LP_200MHZ", 50e6, 300e6, 10e6),
                make_tuple(RF_RD_FILTER_LP_1000MHZ, "RF_FILTER_LP_1000MHZ", 0.5e9, 3.0e9, 0.025e9),
                make_tuple(RF_RD_FILTER_HP_1000MHZ, "RF_FILTER_HP_1000MHZ", 0.5e9, 3.0e9, 0.025e9),
        };

        for (auto const& filter : filters)      //tests every combination, may need to just test bits for speed
        {
            RF_PORT_FILTER filterId;
            StringS filterName;
            double loOffsetGridStart;
            double loOffsetGridStop;
            double loOffsetGridStep;

            tie(filterId, filterName, loOffsetGridStart, loOffsetGridStop, loOffsetGridStep) = filter;
            if (digType == "DIGHB" && filterName == "RF_FILTER_BP_1MHZ")
              genLevel = -15;
            else if (digType == "DIGHB")
              genLevel = -10;
            else
              genLevel = -33;

            PlotXY plot;
            StringS serie;

            std::vector<double> loOffsets = linspace(loOffsetGridStart, loOffsetGridStop, loOffsetGridStep);

            for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
            {
                ResetMuxesAndPorts();

                tie(msrPin, msrBrick, msrModule, msrPort, srcPin, srcBrick, srcModule, srcPort) = pinPair;
                IO.Print(serie, "Br %d Mod %d Pt %d", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);

                if (!using_sim)
                    VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_THRU_10DB));

                REDDRAGON_TRACE("DCV Debug: Setup", "")

                RF.DefineSetup("SetupFilter", srcPin, RF_SOURCE_CW);
                RF.DefineSetup("SetupFilter", msrPin, RF_MEASURE);
                RF.ResolveSetup("SetupFilter");
                RF.SelectSetup("SetupFilter");

                for (auto const& loOffset : loOffsets)
                {

                    REDDRAGON_TRACE("DCV Debug: LO offset", loOffset);
                    int testID = filterId * 100000 + (int) (loOffset/1e5);

                    ///////////////////////////////////////////////////////////////
                    // Limits
                    FloatS limitTarget, limitLow, limitHigh;
                    StringS limitsName;
                    
                    if (isDigHB)
                        IO.Print(limitsName, "%s@%.2eHz_DigHB", StringS(filterName), FloatS(loOffset));
                    else
                        IO.Print(limitsName, "%s@%.2eHz", StringS(filterName), FloatS(loOffset));

                    // order is important. Limits first. Will bypass that frequency if we don't check results and not interested in plots
                    if (not (GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY) or bShowPlots))
                        continue;

                    ///////////////////////////////////////////////////////////////
                    // setup
                    VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_3, RF_SCALAR, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_3, refFrequencyFilter), refFrequencyFilter, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));
                    VERBOSE(RF.SetDigitizer(msrPin, sampleRate ,numSamples, numAverages));
                    RF.Prepare();

                    VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, refFrequencyFilter, genLevel, RF_PORT_SRC_MODE_A));

                    //////////////////////////////////////////////////////////////
                    // removing possible adjustments made in calls above
                    // reprogramming generators and muxes
                    if (0)
                    {
                        BREAKPOINT("");
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                        FloatS1D frlvl(2);

                        frlvl[0] = refFrequencyFilter;
                        frlvl[1] = genLevel;
                        if (srcBrick == RF_BRICK_1)
                            VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                        if (srcBrick == RF_BRICK_2)
                            VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_2, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));

                        frlvl[0] = refFrequencyFilter + loOffset;
                        frlvl[1] = loLevel; 
                        VERBOSE(RFDIAG.SetMuxInputDSA(srcBrick, RF_MODULE_3, RF_MUX_INPUT_A, 0.0));
                        VERBOSE(RFDIAG.SetMuxOutput(srcBrick, RF_MODULE_3, srcModule, 0.0, false));
                        VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                        BREAKPOINT("");
                    }

                    VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 0.0, false, msrPort, 0.0));
                    VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_SCALAR, 0.0, true, 31.75));
                    VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, true, RF_PORT_DISCRIMINATOR_3_2GHZ, false));
                    VERBOSE(RFDIAG.SetIFFilter(msrBrick, msrModule, RF_MSB_FILTER_BYPASS));

                    RF_PORT_DIPLEXER diplexer = RF_PORT_DIPLEXER_3200MHZ;
                    if (digType == "DIGHB")
                        VERBOSE(RFDIAG.SetIFDSA(msrBrick, msrModule, 0));
                    else
                    {
                    //    VERBOSE(RFDIAG.SetIFDSA(msrBrick, msrModule, 8));

                    ///////////////////////////////////////////////////////////////
                    // measure
                    if (filterName == "RF_FILTER_BYPASS" || filterName == "RF_FILTER_LP_1000MHZ" || filterName == "RF_FILTER_HP_1000MHZ")
                        diplexer = RF_PORT_DIPLEXER_3200MHZ;
                    else if (filterName == "RF_FILTER_BP_1MHZ")
                        diplexer = RF_PORT_DIPLEXER_7MHZ;
                    else
                        diplexer = RF_PORT_DIPLEXER_200MHZ;
                    }

                    VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, diplexer, 0.0, filterId));
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    FloatS msrPower;
                    if (digType == "DIGHB")
                    {
                        msrPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);
                    }
                    else
                    {
                        TIME.Wait(0.05); // 50ms
                        VERBOSE(RF.StartMeasure(msrPin));
                        VERBOSE(RF.Wait(msrPin));
                        TIME.Wait(extraSettleTime);

                        BoolM1D overrangeM1D;
                        RF.ReadDigitizerOverrangeFlag(msrPin, overrangeM1D, UTL_VOID);
                        if(overrangeM1D.AnyEqual(true))
                            std::cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE."<< std::endl;

                        FloatM power;
                        RF.ReadPower(msrPin,power,UTL_VOID);
                        msrPower = power[SITE_1];
                    }

                    ///////////////////////////////////////////////////////////////
                    //reference  measure
                    if (0)
                    {
                        if (filterId != RF_RD_FILTER_BYPASS)
                        {
                            VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, RF_PORT_DIPLEXER_BYPASS, 0.0, RF_RD_FILTER_BYPASS));
                            UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                            msrPower -= ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);
                        }
                    }

                    REDDRAGON_TRACE("DCV Debug: Measured power = ", msrPower);
                    BREAKPOINT("");

                    ///////////////////////////////////////////////////////////////
                    // adding data to plot
                    plot.append(serie, loOffset, msrPower);

                    ///////////////////////////////////////////////////////////////
                    // Logging
                    if (using_sim)
                        msrPower = limitTarget;

                    StringS logComment;
                    IO.Print(logComment, "\t%s Msr %s, Brick %i, Module %i, RF_SCALAR, Src %s, LO %.2eHz, Freq %.2eHz", StringS(filterName), msrPin.GetName(), (IntS) msrBrick, (IntS) msrModule, srcPin.GetName(), FloatS(loOffset), FloatS(refFrequencyFilter));
                    DlogBool &= pDatalogger->DLog(testID++, msrPin, msrPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, logComment, numDigitsToLog);

                } //end of loOffset loop
                pDatalogger->DLogTestMessage(0, "");

                if (tr_sp->reset_flag != EVs_RUN_MODE)
                    throw std::exception();

                if (!using_sim)
                    VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_OPEN));
            } // end of pins loop

            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();

            if (bShowPlots)
                VERBOSE(plot.show(filterName, "Frequency", "dB"));
        } //end of filter loop

        ///////////////////////////////////////////////////////////////////////
        // Cleanup
        RF.DeleteSetup("SetupFilter");

        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

        if (tr_sp->reset_flag != EVs_RUN_MODE)
            throw std::exception();

    } //end of unconditional block

    REDDRAGON_TRACE("DCV Debug: PortModuleIFCircuit::CheckFilters ", "EXIT");
}

///////////////////////////////////////////////////////////////////////////////
// Port Module Check RF Diplexer
void PortModuleIFCircuit::CheckDiplexer()
{
    REDDRAGON_TRACE("DCV Debug: PortModuleIFCircuit::CheckDiplexer", "ENTER")

    IntS numDigitsToLog = 2;

    pDatalogger->DLogTestTitle("REDDRAGONCheckPortModule_IF_Diplexer");

    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;
    
    bool isDigHB = REDDRAGONBase::GetDigSlots("DIGHB").any();

    ///////////////////////////////////////////////////////////////////////////////
    // Check Diplexer
    if (1)
    {
        static vector<tuple<RF_PORT_DIPLEXER, StringS, double, double, double> > diplexers =
        {
                make_tuple(RF_PORT_DIPLEXER_7MHZ,   "RF_DIPLEXER_7MHz", 1e6, 15e6, 1e6),
                make_tuple(RF_PORT_DIPLEXER_50MHZ,  "RF_DIPLEXER_50MHz", 10e6, 100e6, 2e6),
                make_tuple(RF_PORT_DIPLEXER_200MHZ, "RF_DIPLEXER_200MHz", 10e6, 300e6, 10e6),
                make_tuple(RF_PORT_DIPLEXER_400MHZ, "RF_DIPLEXER_400MHz", 10e6, 600e6, 20e6),
                make_tuple(RF_PORT_DIPLEXER_800MHZ, "RF_DIPLEXER_800MHz", 10e6, 1500e6, 50e6),
                make_tuple(RF_PORT_DIPLEXER_3200MHZ,"RF_DIPLEXER_3200MHz", 10e6, 4e9, 100e6),              
                //Tam made change to this table June/22/2020
        };

        for (auto const& diplexer : diplexers)
        {
            RF_PORT_DIPLEXER diplexerId;
            StringS diplexerName;
            double loOffsetGridStart;
            double loOffsetGridStop;
            double loOffsetGridStep;

            tie(diplexerId, diplexerName, loOffsetGridStart, loOffsetGridStop, loOffsetGridStep) = diplexer;
            PlotXY plot;

            std::vector<double> loOffsets = linspace(loOffsetGridStart, loOffsetGridStop, loOffsetGridStep);

            for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
            {
                ResetMuxesAndPorts();
                tie(msrPin, msrBrick, msrModule, msrPort, srcPin, srcBrick, srcModule, srcPort) = pinPair;

                if (!using_sim)
                    VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_THRU));

                StringS serie;
                IO.Print(serie, "Br %d Mod %d Pt %d", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);

                REDDRAGON_TRACE("DCV Debug: Setup", "")

                RF.DefineSetup("SetupDiplexer", srcPin, RF_SOURCE_CW);
                RF.DefineSetup("SetupDiplexer", msrPin, RF_MEASURE);
                RF.ResolveSetup("SetupDiplexer");
                RF.SelectSetup("SetupDiplexer");

                for (auto const& loOffset : loOffsets)
                {

                    REDDRAGON_TRACE("DCV Debug: LO offset", loOffset);

                    int testID =   diplexerId * 100000 + (int) (loOffset/1e5);
                    ///////////////////////////////////////////////////////////////
                    // Getting Limits
                    FloatS limitTarget, limitLow, limitHigh;
                    StringS limitsName;
                    
                    if (isDigHB)
                        IO.Print(limitsName, "%s@%.2eHz_DigHB", StringS(diplexerName), FloatS(loOffset));
                    else
                        IO.Print(limitsName, "%s@%.2eHz", StringS(diplexerName), FloatS(loOffset));

                    // order is important. Limits first. Will bypass that frequency if we dont check results and not intrested in plots
                    if (not (GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY) or bShowPlots))
                        continue;

                    ///////////////////////////////////////////////////////////////
                    // setup                    
                    VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_3, RF_SCALAR, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_3, refFrequency), refFrequency, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));
                    VERBOSE(RF.SetDigitizer(msrPin, sampleRate ,numSamples, numAverages));
                    RF.Prepare();






                    VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, refFrequency, genLevel, RF_PORT_SRC_MODE_A));
                    //////////////////////////////////////////////////////////////
                    // removing possible adjustments made in calls above
                    // reprogramming generators and muxes
                    if (0) //1 MK 05/19/2021
                    {
                        BREAKPOINT("");
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                        FloatS1D frlvl(2);

                        frlvl[0] = refFrequency;
                        frlvl[1] = genLevel;
                        if (srcBrick == RF_BRICK_1)
                            VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                        if (srcBrick == RF_BRICK_2)
                            VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_2, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));

                        frlvl[0] = refFrequency + loOffset;
                        frlvl[1] = loLevel; //loLevel.Print(); //MK 4/27 should grab from the table, no?
                        //MK work-around for mux gain block bypassed between 3 and 7GHz LO:
                        if (frlvl[0]>3.0e+09 && frlvl[0]<7.0e+09)
                            frlvl[1]+=20;  //~17dB gain block bypassed 

                        VERBOSE(RFDIAG.SetMuxInputDSA(srcBrick, RF_MODULE_3, RF_MUX_INPUT_A, 0.0));
                        VERBOSE(RFDIAG.SetMuxOutput(srcBrick, RF_MODULE_3, srcModule, 0.0, true));
                        VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                        BREAKPOINT("");
                    }

                    VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 0.0, false, msrPort, 0.0));
                    VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_SCALAR, 0.0, false, 31.75));
                    VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, false, RF_PORT_DISCRIMINATOR_BYPASS, false));
                    VERBOSE(RFDIAG.SetIFFilter(msrBrick, msrModule, RF_MSB_FILTER_BYPASS));

                    ///////////////////////////////////////////////////////////////
                    // measure
                    VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, diplexerId, 0.0, RF_RD_FILTER_BYPASS));
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    FloatS msrPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);
                    
                    //Tam add 6/22/2020
                    unsigned int numSamples = 23040;//   FOR WDSP
                    double sampleRate = 2.304e9;// FOR WDSP  
                    StringS digType = "";              
                    GetDigDiplexerValues(sampleRate, numSamples, digType); //get infor for each DIG type 
                    if( diplexerId ==  RF_PORT_DIPLEXER_3200MHZ && (digType == "WDSPDIG" || digType == "WDSP"))
                    {  
                        VERBOSE(RF.SetDigitizer(msrPin, sampleRate, numSamples));
                        VERBOSE(RF.Prepare());
                        VERBOSE(RFDIAG.SetIFDSA(msrBrick, msrModule, 8.0));
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                        VERBOSE(RF.StartMeasure(msrPin));
                        VERBOSE(RF.Wait(msrPin));
                        TIME.Wait(extraSettleTime);

                        FloatM1D freqArray;
                        RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM,RF_DATA_RAW, freqArray, UTL_VOID);
                        IntS SignalBin = BinNumberReal(loOffset, sampleRate, numSamples);
                        msrPower = freqArray[SITE_1][SignalBin];
                    }
                    
                    ///////////////////////////////////////////////////////////////
                    // reference measure
                    if (0)
                    {
                        if (diplexerId != RF_PORT_DIPLEXER_BYPASS)
                        {
                            VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, RF_PORT_DIPLEXER_BYPASS, 0.0, RF_RD_FILTER_BYPASS));
                            UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                            msrPower -= ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);
                        }
                    }

                    REDDRAGON_TRACE("DCV Debug: Measured power = ", msrPower);
                    BREAKPOINT("");

                    ///////////////////////////////////////////////////////////////
                    // adding data to plot
                    plot.append(serie, loOffset, msrPower);

                    ///////////////////////////////////////////////////////////////
                    // Logging
                    if (using_sim)
                        msrPower = limitTarget;

                    StringS logComment;
                    IO.Print(logComment, "\t%s Msr %s, Brick %i, Module %i, RF_SCALAR; Src %s, LO %.2eHz, Freq %.2eHz", StringS(diplexerName), msrPin.GetName(), (IntS) msrBrick, (IntS) msrModule, srcPin.GetName(), FloatS(loOffset), FloatS(refFrequency));
                    DlogBool &= pDatalogger->DLog(testID++, msrPin, msrPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, logComment, numDigitsToLog);

                    //Tam add 0622
                    //Set Generators to Lowest Level before next filter loop
                    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency() == 6.0e9 ? 6.0e9 : 12.0e9;
                    FloatS1D frlvl(2);
                    frlvl[0] = maxFreq;
                    frlvl[1] = -120;
                    if (srcBrick == RF_BRICK_1)
                         VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                    if (srcBrick == RF_BRICK_2)
                        VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_2, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                    
                    frlvl[0] = maxFreq;
                    frlvl[1] = -20;
                    VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                } //end of loOffset loop
                pDatalogger->DLogTestMessage(0, "");

                if (tr_sp->reset_flag != EVs_RUN_MODE)
                    throw std::exception();

                if (!using_sim)
                    VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_OPEN));
            } // end of pins loop

            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();

            if (bShowPlots)
                VERBOSE(plot.show(diplexerName, "Frequency", "dB"));
        } // end of diplexer loop

        ///////////////////////////////////////////////////////////////////////
        // Cleanup
        RF.DeleteSetup("SetupDiplexer");

        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

        if (tr_sp->reset_flag != EVs_RUN_MODE)
            throw std::exception();

    } //end of block

    REDDRAGON_TRACE("DCV Debug: PortModuleRFCircuit::CheckDiplexer ", "EXIT");
}

void PortModuleIFCircuit::GetIFCircuitValues(double& dsaGenLevel)
{
    bool isFound(false);
    for (auto const &iFParam : iFParams) {
      if (GetDigSlots(iFParam.hwTypeName).any()) {
        if (isFound)
          throw TaskIncompleteException("Only one DSP DIG instrument type is allowed"); // multiple hwtypes found
        else {
          isFound = true;
          dsaGenLevel = iFParam.dsaGenLevel;
        }
      }
    }
    if (!isFound)
      throw TaskIncompleteException("At least one DSP DIG instrument type is required"); // no hwtypes found
}

void PortModuleIFCircuit::GetDigFilterValues(double& sampleRate, unsigned int& numSamples, StringS &DigType)
{
    bool isFound(false);
    for (auto const &digFilterParam : digFilterParams) {
      if (GetDigSlots(digFilterParam.hwTypeName).any()) {
        if (isFound)
          throw TaskIncompleteException("Only one DSP DIG instrument type is allowed"); // multiple hwtypes found
        else {
          isFound = true;
          sampleRate = digFilterParam.digClockRate;
          numSamples = digFilterParam.digNumSamples;
          DigType    = digFilterParam.hwTypeName;
        }
      }
    }
    if (!isFound)
      throw TaskIncompleteException("At least one DSP DIG instrument type is required"); // no hwtypes found
}

void PortModuleIFCircuit::GetDigDiplexerValues(double& sampleRate, unsigned int& numSamples, StringS &DigType)
{
    bool isFound(false);
    for (auto const &digDiplexerParam : digDiplexerParams) {
      if (GetDigSlots(digDiplexerParam.hwTypeName).any()) {
        if (isFound)
          throw TaskIncompleteException("Only one DSP DIG instrument type is allowed"); // multiple hwtypes found
        else {
          isFound = true;
          sampleRate = digDiplexerParam.digClockRate;
          numSamples = digDiplexerParam.digNumSamples;
          DigType    = digDiplexerParam.hwTypeName;
        }
      }
    }
    if (!isFound)
      throw TaskIncompleteException("At least one DSP DIG instrument type is required"); // no hwtypes found
}

///////////////////////////////////////////////////////////////////////////////
//
UDSTASK_CLASS(PortModuleIFCircuit)
