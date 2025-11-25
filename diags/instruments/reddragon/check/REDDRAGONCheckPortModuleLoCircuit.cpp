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
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <tuple>

#include "REDDRAGONBase.h"
#include "REDDRAGONCheckPortModuleLoCircuit.h"
#include "REDDRAGONCheckTestIDRegistry.h"
#include "GNUplotSV.h"
#include "DcvDlogControl.h"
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
    FloatS refLevel = -0;

    BoolS bCheckLO = true;

    BoolS bFrequencyGridEnable = false;
    FloatS frequencyGridStart = 0.6e9;
    FloatS frequencyGridStop = 8.5e9;
    FloatS frequencyGridStep = 0.1e9;

    BoolS1D bEnableModule(5,false);
    BoolS bEnableModule1 = true;
    BoolS bEnableModule2 = true;
    BoolS bEnableModule3 = true;
    BoolS bEnableModule4 = true;

    BoolS1D bEnablePort(5,false);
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
} // namespace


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
FloatS ReadPortDetector(const UnsignedS& Brick, const UnsignedS& Module, const RFPortMonitorS& Monitor, double gain, double offset, const FloatS& DetectorWait = 0)
{
    FloatS voltage = RFDIAG.ReadPortMonitor(Brick, Module, Monitor, DetectorWait);
    FloatS power = (voltage/gain) + offset; // gain, offset
    dout << "DETECTOR_" << (Monitor + 1) << " : " << voltage << "V, " << power << " dBm" << endl;

    return power;
}

} // namespace


///////////////////////////////////////////////////////////////////////////////
// Initialize Task data
void PortModuleLoCircuit::InitParams()
{
    // characterization parameters added here.
    REDDRAGON_TRACE("PortModuleRFCircuit::InitParams", "ENTER")

    AddCharParameter("Reference Frequency", "Reference Frequency", refFrequency);
    AddCharParameter("LO Level", "LO Level", refLevel);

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

//    AddCharParameter("Enable Breakpoints", "Enable Breakpoints", bEnableBreakPoints);
    AddCharParameter("Enable Plots", "Enable Plots", bShowPlots);
    AddCharParameter("Enable Verbose", "Enable Verbose", bEnableVerbose);
    AddCharParameter("Enable Debug", "Enable Debug", bEnableDebug);
    AddCharParameter("Extra Settle Time", "Extra Settle Time", extraSettleTime);
    AddCharParameter("Extra DET Wait Time", "Extra Wait Time", detectorWaitTime);
    AddCharParameter("Enable Check LO","Enable Check LO", bCheckLO);

    REDDRAGON_TRACE("PortModuleLoFCircuit::InitParams", "EXIT")
}
///////////////////////////////////////////////////////////////////////////////
// Hardware setup should be done here.
void PortModuleLoCircuit::TaskSetup()
{

    REDDRAGON_TRACE("PortModuleLoCircuit::TaskSetup", "ENTER")
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("PortModuleLoCircuit::TaskSetup", "EXIT");
        return;
    }
    
    ResetMuxesAndPorts();
    REDDRAGON_TRACE("PortModuleLoCircuit::TaskSetup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleLoCircuit::DCVTaskExecute() // Used to execute a Task
{
    REDDRAGON_TRACE("PortModuleLoCircuit::DCVTaskExecute", "ENTER");

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("PortModuleLoCircuit::DCVTaskExecute", "EXIT");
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
        if (bCheckLO) CheckLO();
    }

    REDDRAGON_TRACE("PortModuleLoCircuit::DCVTaskExecute", "EXIT")
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void PortModuleLoCircuit::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("PortModuleLoCircuit::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    // if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK )
    //RF.SetAutoCalLoadBoardExternalSourceOff();
    ResetMuxesAndPorts();
    REDDRAGON_TRACE("PortModuleLoCircuit::TaskCleanup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleLoCircuit::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    REDDRAGON_TRACE("PortModuleLoCircuit::UpdateCharParams", "ENTER")

    GetCharParameter("Reference Frequency", refFrequency);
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

    GetCharParameter("Enable Check LO", bCheckLO);
    GetCharParameter("LO Level", refLevel);
    GetCharParameter("Enable Plots", bShowPlots);
    GetCharParameter("Enable Verbose", bEnableVerbose);
    GetCharParameter("Enable Breakpoints", bEnableBreakPoints);
    GetCharParameter("Enable Debug", bEnableDebug);
    GetCharParameter("Extra Settle Time", extraSettleTime);
    GetCharParameter ("Extra DET Wait Time",  detectorWaitTime);

    REDDRAGON_TRACE("PortModuleLoCircuit::UpdateCharParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Check Port Module LO Circuit
void PortModuleLoCircuit::CheckLO()
{
    REDDRAGON_TRACE("REDDRAGONCheckPortModule::PortModule_LO_Circuit", "ENTER")

    UnsignedS logNumDigits = 2;

    PinM srcPin;
    RF_BRICK srcBrick;
    RF_MODULE srcModule;
    RF_PORT srcPort;
    PinM msrPin;
    RF_BRICK msrBrick;
    RF_MODULE msrModule;
    RF_PORT msrPort;

    StringS rfTitle = "REDDRAGONCheckPortModule_LO";
    pDatalogger->DLogTestTitle(rfTitle);

    if (1)
    {
        std::vector<double> frequencies;

        if (bFrequencyGridEnable)
            frequencies = linspace(frequencyGridStart, frequencyGridStop, frequencyGridStep);
        else
            frequencies.push_back(refFrequency);

        REDDRAGON_TRACE("DCV Debug: Test Frequencies ", frequencies.size())

        PlotXY plot;

        for (auto const& pinPair : pinPairs(RF_INCIDENT,isBrickSelected(1),isBrickSelected(2)))
        {
            ResetMuxesAndPorts();
            tie(srcPin, srcBrick, srcModule, srcPort, msrPin, msrBrick, msrModule, msrPort) = pinPair;

            int testID = 10000 + msrBrick * 1000 + msrModule * 100;

            StringS serie;
            IO.Print(serie, "Br %d, Mod %d", (IntS) msrBrick, (IntS) msrModule);

            for (auto const& frequency : frequencies)
            {
                // Calculate Gain/Offset
                double generatorLevel = 0.0;
                double calGenLevel = -10.0;

                //RFDIAG.SetLO(brickNum,  portModuleIndex, testRefFrequency, level_1, RF_PORT_SRC_MODE_A);
                VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, false, RF_PORT_DISCRIMINATOR_BYPASS, false, true, true));
                VERBOSE(RFDIAG.SetSourceMux(msrBrick, RF_MODULE_3, frequency, generatorLevel - calGenLevel, RF_MUX_INPUT_A));
                VERBOSE(RFDIAG.SetMuxOutput(msrBrick, RF_MODULE_3, msrModule, 0.0, true));

                RF_PORT_MONITOR portDetector = RF_PORT_DETECTOR_4;
                double Y1 = generatorLevel - calGenLevel;
                double gain = 1;
                double offset = 0;
                double X1 = ReadPortDetector(msrBrick, msrModule, portDetector, gain, offset, detectorWaitTime);

                VERBOSE(RFDIAG.SetSourceMux(msrBrick, RF_MODULE_3, frequency, generatorLevel, RF_MUX_INPUT_A));
                double Y2 = generatorLevel;
                double X2 = ReadPortDetector(msrBrick, msrModule, portDetector, gain, offset, detectorWaitTime);

                gain = (X2 - X1)/(Y2 - Y1);
                offset = Y1 - X1/gain;
                //std::cout << " X2: " << X2 << " X1: " << X1 << " Y2: " << Y2 << " Y1: " << Y1 << std::endl;
                //std::cout << " gain: " << gain << " offset: " << offset << std::endl;

                double power = ReadPortDetector(msrBrick, msrModule, portDetector, gain, offset, detectorWaitTime);
                plot.append(serie, frequency, power);

                ///////////////////////////////////////////////////////////////
                // Logging
                FloatS limitTarget, limitLow, limitHigh;
                StringS limitsName;

                IO.Print(limitsName, "LO_LEVEL@%.2eHz", FloatS(frequency));
                GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY);
                if (using_sim)
                    power = refLevel;

                StringS logComment;
                IO.Print(logComment, "\tLO to Port Module %i, Brick %i Freq %.2eHz LO %.2fdBm", (IntS) msrModule, (IntS) msrBrick, (FloatS)frequency, (FloatS)refLevel);
                DlogBool &= pDatalogger->DLog(testID++, msrPin, power, refLevel + limitTarget, refLevel + limitLow, refLevel + limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, logNumDigits);

                if (tr_sp->reset_flag != EVs_RUN_MODE)
                    throw std::exception();
            }

            if (bFrequencyGridEnable)
               pDatalogger->DLogTestMessage(0, "");
            VERBOSE(RFDIAG.SetSourceMux(msrBrick, RF_MODULE_3, refFrequency, -20, RF_MUX_INPUT_A));
        }
        plot.show("LO_AT_DET4", "Frequency", "dB");
    }

    REDDRAGON_TRACE("REDDRAGONCheckPortModule::PortModule_LO_Circuit", "EXIT")
} //end LO test

UDSTASK_CLASS(PortModuleLoCircuit)
