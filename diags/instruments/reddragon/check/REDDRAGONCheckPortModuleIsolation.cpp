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
#include "REDDRAGONCheckPortModuleIsolation.h"
#include "REDDRAGONCheckTestIDRegistry.h"
#include "GNUplotSV.h"
#include "DcvDlogControl.h"
#include "DiagCommonSupport.h"
#include "support_lib/rf/rf_math.h"
#include "reddragon.h" // for REDDRAGON_BRICK_PORT and REDDRAGON_PORT_MOD_PORT
#include "testerbus/manager/TesterBusIf.h"

using namespace std;
using namespace DCV;
using namespace UTL;
using namespace REDDRAGON;

////////////////////////////////////////////////////////////////////////////////
// char parameters
namespace
{
BoolS DlogBool;

FloatS genFrequency = 1.0e9;
FloatS genLevel = -15;
FloatS loOffset = 1.1010e6;
FloatS loLevel = 0;

BoolS bFrequencyGridEnable = false;
FloatS frequencyGridStart = 0.6e9;
FloatS frequencyGridStop = 4.0e9;
FloatS frequencyGridStep = 0.1e9;

BoolS bCheckInputCircuitIsolation = true;
BoolS bCheckRFCircuitIsolation = true;
BoolS bCheckIFCircuitIsolation = true;
BoolS bCheckReceiveCircuitIsolation = true;

BoolS1D bEnableModule(5, false);
BoolS bEnableModule1 = true;
BoolS bEnableModule2 = true;
BoolS bEnableModule3 = true;
BoolS bEnableModule4 = true;

BoolS1D bEnablePort(5, false);
BoolS bEnablePort1 = true;
BoolS bEnablePort2 = true;
BoolS bEnablePort3 = true;
BoolS bEnablePort4 = true;

BoolS bEnableVerbose = false;
BoolS bEnableDebug = false;
BoolS bShowPlots = false;

BoolS bEnableBreakPoints = false;
FloatS extraSettleTime = 0;
FloatS detectorWaitTime = 0;
} // namespace

namespace
{

#define  U_NAME  0
#define  SW_NAME 1

StringS toStringS(RF_PORT_SWITCH sw, int nameSelector)
{
    static map<RF_PORT_SWITCH, vector<StringS>> switchToString =
    {
         //  id           U        SW
         { RF_PORT_U1,   {"U1",   "SW1"   }},
         { RF_PORT_U2,   {"U2",   "SW26" }},
         { RF_PORT_U4,   {"U4",   "SW27" }},
         { RF_PORT_U7,   {"U7",   "SW8"  }},
         { RF_PORT_U8,   {"U8",   "SW15" }},
         { RF_PORT_U10,  {"U10",  "SW6"  }},
         { RF_PORT_U13,  {"U13",  "SW34" }},
         { RF_PORT_U14,  {"U14",  "SW10" }},
         { RF_PORT_U19,  {"U19",  "SW17" }},
         { RF_PORT_U20,  {"U20",  "SW18" }},
         { RF_PORT_U21,  {"U21",  "SW9"  }},
         { RF_PORT_U25,  {"U25",  "SW11" }},
         { RF_PORT_U26,  {"U26",  "SW9"  }},
         { RF_PORT_U27,  {"U27",  "SW36" }},
         { RF_PORT_U29,  {"U29",  "SW7"  }},
         { RF_PORT_U30,  {"U30",  "SW12" }},
         { RF_PORT_U31,  {"U31",  "SW4"  }},
         { RF_PORT_U32,  {"U32",  "SW3"  }},
         { RF_PORT_U34,  {"U34",  "SW2"  }},
         { RF_PORT_U35,  {"U35",  "SW38" }},
         { RF_PORT_U37,  {"U37",  "SW16" }},
         { RF_PORT_U39,  {"U39",  "SW5"  }},
         { RF_PORT_U40,  {"U40",  "SW29" }},
         { RF_PORT_U42,  {"U42",  "SW30" }},
         { RF_PORT_U43,  {"U43",  "SW31" }},
         { RF_PORT_U44,  {"U44",  "SW37" }},
         { RF_PORT_U45,  {"U45",  "SW23" }},
         { RF_PORT_U47,  {"U47",  "SW24" }},
         { RF_PORT_U48,  {"U48",  "SW25" }},
         { RF_PORT_U49,  {"U49",  "SW35" }},
         { RF_PORT_U50,  {"U50",  "SW20" }},
         { RF_PORT_U52,  {"U52",  "SW21" }},
         { RF_PORT_U53,  {"U53",  "SW22" }},
         { RF_PORT_U54,  {"U54",  "SW32" }},
         { RF_PORT_U55,  {"U55",  "SW33" }},
         { RF_PORT_U56,  {"U56",  "SW46" }},
         { RF_PORT_U57,  {"U57",  "SW47" }},
         { RF_PORT_U59,  {"U59",  "SW48" }},
         { RF_PORT_U67,  {"U67",  "SW28" }},
         { RF_PORT_U119, {"U119", "SW19" }},
         { RF_PORT_U120, {"U120", "SW49" }},
    };
    return switchToString[sw][nameSelector];
}

StringS toStringS(RF_PORT_SRC_MODE sourceMode)
{
     static map<RF_PORT_SRC_MODE, StringS>  sourceModeToString =
     {
         {RF_PORT_SRC_MODE_ISOLATED,  "SRC_MODE_ISOLATED"},
         {       RF_PORT_SRC_MODE_A,  "SRC_MODE_A"},
         {       RF_PORT_SRC_MODE_B,  "SRC_MODE_B"},
     };
     return  sourceModeToString[sourceMode];
}

}  // namespace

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

    static IntS msrIdxs[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    static IntS srcIdxs[] = { 3, 4, 1, 2, 7, 8, 5, 6, 11, 12, 9, 10, 15, 16, 13, 14, 19, 20, 17, 18, 23, 24, 21, 22, 27, 28, 25, 26, 31, 32, 29, 30 };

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
        if (bShowPlots)
            xy[x][id] = y;
    }

    void show(StringS title, StringS x_label, StringS y_label)
    {
        int numSamples = xy.size();
        
        std::map<double, std::map<StringS, double>>::iterator mapIter = xy.begin();
        int numSeries = 0;
        if (mapIter != xy.end())
            numSeries = mapIter->second.size();
            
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

} // namespace  (end of support functions)


///////////////////////////////////////////////////////////////////////////////
// Begin Checker Code                                                        //
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
// Hardware setup should be done here.
void PortModuleIsolation::TaskSetup()
{

    REDDRAGON_TRACE("PortModuleIsolation::TaskSetup", "ENTER")
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("PortModuleIsolation::TaskSetup", "EXIT");
        return;
    }
    
    ResetMuxesAndPorts();
    REDDRAGON_TRACE("PortModuleIsolation::TaskSetup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// The parameter is commented out to avoid compiler warnings re: unused args.
void PortModuleIsolation::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("PortModuleIsolation::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    // if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK )
    //RF.SetAutoCalLoadBoardExternalSourceOff();
    ResetMuxesAndPorts();
    REDDRAGON_TRACE("PortModuleIsolation::TaskCleanup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Initialize Task data
void PortModuleIsolation::InitParams()
{
    // characterization parameters added here.
    REDDRAGON_TRACE("PortModuleIsolation::InitParams", "ENTER")

    AddCharParameter("Reference Frequency", "Reference Frequency", genFrequency);
    AddCharParameter("Generator Level", "Generator Level", genLevel);
    AddCharParameter("LO offset", "LO offset", loOffset);
    AddCharParameter("LO Level", "LO Level", loLevel);

    AddCharParameter("Frequency Grid Enable", "Frequency Grid Enable", bFrequencyGridEnable);
    AddCharParameter("Frequency Grid Start", "Frequency Grid Start", frequencyGridStart);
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
    AddCharParameter("Enable Verbose", "Enable Verbose", bEnableVerbose);
    AddCharParameter("Enable Plots", "Enable Plots", bShowPlots);
    AddCharParameter("Enable Debug", "Enable Debug", bEnableDebug);
    AddCharParameter("Extra Settle Time", "Extra Settle Time", extraSettleTime);
    AddCharParameter("Extra DET Wait Time", "Extra DET Wait Time", detectorWaitTime);

    AddCharParameter("Enable Check Input Circuit Isolation", "Enable Check Input Circuit Isolation", bCheckInputCircuitIsolation);
    AddCharParameter("Enable Check RF Circuit Isolation", "Enable Check RF Circuit Isolation", bCheckRFCircuitIsolation);
    AddCharParameter("Enable Check IF Circuit Isolation", "Enable Check IF Circuit Isolation", bCheckIFCircuitIsolation);
    AddCharParameter("Enable Check Receive Circuit Isolation", "Enable Check Receive Circuit Isolation", bCheckReceiveCircuitIsolation);

    REDDRAGON_TRACE("PortModuleIsolation::InitParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleIsolation::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    REDDRAGON_TRACE("PortModuleIsolation::UpdateCharParams", "ENTER")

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

    GetCharParameter("Enable Check Input Circuit Isolation", bCheckInputCircuitIsolation);
    GetCharParameter("Enable Check RF Circuit Isolation", bCheckRFCircuitIsolation);
    GetCharParameter("Enable Check IF Circuit Isolation", bCheckIFCircuitIsolation);
    GetCharParameter("Enable Check Receive Circuit Isolation", bCheckReceiveCircuitIsolation);

    GetCharParameter("Generator Level", genLevel);
    GetCharParameter("LO offset", loOffset);
    GetCharParameter("LO Level", loLevel);
    GetCharParameter("Enable Verbose", bEnableVerbose);
    GetCharParameter("Enable Plots", bShowPlots);
    GetCharParameter("Enable Breakpoints", bEnableBreakPoints);
    GetCharParameter("Enable Debug", bEnableDebug);
    GetCharParameter("Extra Settle Time", extraSettleTime);
    GetCharParameter("Extra DET Wait Time", detectorWaitTime);

    REDDRAGON_TRACE("PortModuleIsolation::UpdateCharParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleIsolation::DCVTaskExecute() // Used to execute a Task
{
    REDDRAGON_TRACE("PortModuleIsolation::DCVTaskExecute", "ENTER");

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("PortModuleIsolation::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    UpdateCharParams();

    ///////////////////////////////////////////////////////////////////////////
    //Use generic datalogger
    DlogBool = true;
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("REDDRAGONCheckPortModule_Isolation");
    ///////////////////////////////////////////////////////////////////////////
    //Check if LB present
    if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK or using_sim)
    {
        //Port module Tasks
        if (bCheckInputCircuitIsolation) CheckInputCircuitIsolation();
        if (bCheckRFCircuitIsolation) CheckRFCircuitIsolation();
        if (bCheckReceiveCircuitIsolation)  CheckReceiveCircuitIsolation();
    }

    REDDRAGON_TRACE("PortModuleIsolation::DCVTaskExecute", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Port Module Check Receive Circuit Isolation
void PortModuleIsolation::CheckReceiveCircuitIsolation()
{
    REDDRAGON_TRACE("PortModuleIFCircuit::CheckReceiveCircuitIsolation", "ENTER")

    IntS numDigitsToLog = 2;

    //pDatalogger->DLogTestTitle("REDDRAGONCheckPortModule_ReceiveCircuitIsolation");
    pDatalogger->DLogSubtitle("Check Isolation Port Module Recieve Circuit");

    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;
    
    bool isDigHB = REDDRAGONBase::GetDigSlots("DIGHB").any();

    ///////////////////////////////////////////////////////////////////////////
    // Receive Circuit Isolation
    if (1)
    {

        std::vector<double> frequencies;

        if (bFrequencyGridEnable)
            frequencies = linspace(frequencyGridStart, frequencyGridStop, frequencyGridStep);
        else
            frequencies.push_back(genFrequency);

        map<tuple<RF_BRICK, RF_MODULE>, PlotXY> plots;

        ResetMuxesAndPorts();
        ///////////////////////////////////////////////////////////////////////
        // check  switches on RF_SCALAR path LNA#1 Off

        for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
        {
            tie(msrPin, msrBrick, msrModule, msrPort, srcPin, srcBrick, srcModule, srcPort) = pinPair;
            FloatS genLevel = -11;

            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_THRU));

            ///////////////////////////////////////////////////////////////////
            // setup
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup", msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            RF.SelectSetup("Setup");

            for (auto const& frequency : frequencies)
            {
                VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, frequency, genLevel, RF_PORT_SRC_MODE_A));
                VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_3, RF_SCALAR, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_3, frequency), frequency, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));

                ///////////////////////////////////////////////////////////////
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

                VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 7.0, false, srcPort, 0.0));
                VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, true, RF_PORT_DISCRIMINATOR_BYPASS, false));
                VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, RF_PORT_DIPLEXER_7MHZ, 0, RF_RD_FILTER_BP_1MHZ));
                VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_SCALAR, 0.0, false, 31.75));
                VERBOSE(RFDIAG.SetPortOutputDSA(msrBrick, msrModule, msrPort, 0));
                VERBOSE(RFDIAG.SetIFFilter(msrBrick, msrModule, RF_MSB_FILTER_BYPASS));

                ///////////////////////////////////////////////////////////////
                // Measure
                UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                FloatS refPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                ///////////////////////////////////////////////////////////////
                // Logging
                FloatS limitTarget, limitLow, limitHigh;
                StringS limitsName;
                StringS logComment;

                int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 2, 0, 0);
		
                if (isDigHB)
                    IO.Print(limitsName, "CONNECTION_REF@%.2eHz_DigHB", FloatS(frequency));
                else
                    IO.Print(limitsName, "CONNECTION_REF@%.2eHz", FloatS(frequency));
		    
                GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -10.0, -INFINITY, +INFINITY);
                if (using_sim)
                    refPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                StringS serie = "Ref";
                plots[make_tuple(msrBrick, msrModule)].append(serie, frequency, refPower);

                IO.Print(logComment, "\tCONNECTION_REF; Brick %i Module %i Port %i; RF_SCALAR, LNA#1 Off; SrcPin %s Freq %.2eHz", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort, srcPin.GetName(), (FloatS) frequency);
                DlogBool &= pDatalogger->DLog(testID++, msrPin, refPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, logComment, numDigitsToLog);

                static map<RF_PORT, vector<RF_PORT_SWITCH>> switchesUnderTest =
                {
                    { RF_PORT_1, { RF_PORT_U31, RF_PORT_U43, RF_PORT_U42, RF_PORT_U40, RF_PORT_U39, RF_PORT_U55, RF_PORT_U54 } },
                    { RF_PORT_2, { RF_PORT_U7,  RF_PORT_U67, RF_PORT_U4,  RF_PORT_U2,  RF_PORT_U29, RF_PORT_U13, RF_PORT_U54 } },
                    { RF_PORT_3, { RF_PORT_U34, RF_PORT_U48, RF_PORT_U47, RF_PORT_U45, RF_PORT_U44, RF_PORT_U55, RF_PORT_U54 } },
                    { RF_PORT_4, { RF_PORT_U26, RF_PORT_U53, RF_PORT_U52, RF_PORT_U50, RF_PORT_U49, RF_PORT_U13, RF_PORT_U54 } },
                };

                for (auto const& switchUnderTest : switchesUnderTest[msrPort])
                {
                    ResetMuxesAndPorts();
                    VERBOSE(RFDIAG.FlipPortSwitches(msrBrick, msrModule, switchUnderTest));

                    ///////////////////////////////////////////////////////////
                    // Measure
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    FloatS msrPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                    IO.Print(limitsName, "Isolation-%s@%.2eHz", toStringS(switchUnderTest, U_NAME), FloatS(frequency));
                    GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -40.0, -INFINITY, +INFINITY);
                    if (using_sim)
                        msrPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                    IO.Print(serie, "%4s", toStringS(switchUnderTest, SW_NAME));
                    plots[make_tuple(msrBrick, msrModule)].append(serie, frequency, msrPower);

                    int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 2, 0, (switchUnderTest + 1));
                    IO.Print(logComment, "\tIsolation %4s (%4s); Brick %i Module %i Port %i", toStringS(switchUnderTest, SW_NAME), toStringS(switchUnderTest, U_NAME), (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);
                    DlogBool &= pDatalogger->DLog(testID++, msrPin, msrPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                    VERBOSE(RFDIAG.FlipPortSwitches(msrBrick, msrModule, switchUnderTest));
                }
                pDatalogger->DLogTestMessage(0, ""); // newline
            }

            ///////////////////////////////////////////////////////////////////
            // Cleanup
            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_OPEN));

            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

            RF.DeleteSetup("Setup");

            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();
        } //End of pins loop

        ResetMuxesAndPorts();
        ///////////////////////////////////////////////////////////////////////
        // check  switches on RF_SCALAR path LNA#1 On
        for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
        {
            tie(msrPin, msrBrick, msrModule, msrPort, srcPin, srcBrick, srcModule, srcPort) = pinPair;

            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_THRU));

            ///////////////////////////////////////////////////////////////////
            // setup
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup", msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            RF.SelectSetup("Setup");

            for (auto const& frequency : frequencies)
            {
                VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, genFrequency, genLevel, RF_PORT_SRC_MODE_A));
                VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_3, RF_SCALAR, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_3, genFrequency), genFrequency, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));

                ///////////////////////////////////////////////////////////////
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

                VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 7.0, false, srcPort, 0.0));
                VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, true, RF_PORT_DISCRIMINATOR_BYPASS, false));
                VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, RF_PORT_DIPLEXER_7MHZ, 0, RF_RD_FILTER_BYPASS));
                VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_SCALAR, 10.0, true, 31.75));
                VERBOSE(RFDIAG.SetPortOutputDSA(msrBrick, msrModule, msrPort, 18));
                VERBOSE(RFDIAG.SetIFFilter(msrBrick, msrModule, RF_MSB_FILTER_BYPASS));

                ///////////////////////////////////////////////////////////////
                // Measure
                UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                FloatS refPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                ///////////////////////////////////////////////////////////////
                // Logging
                FloatS limitTarget, limitLow, limitHigh;
                StringS limitsName;
                StringS logComment;

                int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 3, 0, 0);

                if (isDigHB)
                    IO.Print(limitsName, "CONNECTION_REF@%.2eHz_DigHB", FloatS(frequency));
                else
                    IO.Print(limitsName, "CONNECTION_REF@%.2eHz", FloatS(frequency));
                
                GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -10.0, -INFINITY, +INFINITY);
                if (using_sim)
                    refPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                StringS serie = "Ref";
                plots[make_tuple(msrBrick, msrModule)].append(serie, frequency, refPower);

                IO.Print(logComment, "\tCONNECTION_REF; Brick %i Module %i Port %i; RF_SCALAR, LNA#1 On, SrcPin %s, Freq %.2eHz", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort, srcPin.GetName(), (FloatS) frequency);
                DlogBool &= pDatalogger->DLog(testID++, msrPin, refPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                static map<RF_PORT, vector<RF_PORT_SWITCH>> switchesUnderTest =
                {
                    { RF_PORT_1, { RF_PORT_U31, RF_PORT_U43, RF_PORT_U40, RF_PORT_U39, RF_PORT_U55, RF_PORT_U54 } },
                    { RF_PORT_2, { RF_PORT_U7,  RF_PORT_U67, RF_PORT_U2,  RF_PORT_U29, RF_PORT_U13, RF_PORT_U54 } },
                    { RF_PORT_3, { RF_PORT_U34, RF_PORT_U48, RF_PORT_U45, RF_PORT_U44, RF_PORT_U55, RF_PORT_U54 } },
                    { RF_PORT_4, { RF_PORT_U26, RF_PORT_U53, RF_PORT_U50, RF_PORT_U49, RF_PORT_U13, RF_PORT_U54 } },
                };

                for (auto const& switchUnderTest : switchesUnderTest[msrPort])
                {
                    ResetMuxesAndPorts();
                    VERBOSE(RFDIAG.FlipPortSwitches(msrBrick, msrModule, switchUnderTest));

                    ///////////////////////////////////////////////////////////
                    // Measure
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    FloatS msrPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                    IO.Print(limitsName, "Isolation-%s@%.2eHz", toStringS(switchUnderTest, U_NAME), FloatS(frequency));
                    GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -40.0, -INFINITY, +INFINITY);
                    if (using_sim)
                        msrPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                    IO.Print(serie, "%4s", toStringS(switchUnderTest, SW_NAME));
                    plots[make_tuple(msrBrick, msrModule)].append(serie, frequency, msrPower);

                    int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 3, 0, (switchUnderTest + 1));
                    IO.Print(logComment, "\tIsolation %4s (%4s); Brick %i Module %i Port %i", toStringS(switchUnderTest, SW_NAME), toStringS(switchUnderTest, U_NAME), (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);
                    DlogBool &= pDatalogger->DLog(testID++, msrPin, msrPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                    VERBOSE(RFDIAG.FlipPortSwitches(msrBrick, msrModule, switchUnderTest));
                }
                pDatalogger->DLogTestMessage(0, ""); // newline
            }

            ///////////////////////////////////////////////////////////////////
            // Cleanup
            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_OPEN));

            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

            RF.DeleteSetup("Setup");

            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();
        } //End of pins loop

        ///////////////////////////////////////////////////////////////////////
        // Switching to RF_INCIDENT path
        for (auto const& pinPair : pinPairs(RF_INCIDENT,isBrickSelected(1),isBrickSelected(2)))
        {
            tie(msrPin, msrBrick, msrModule, msrPort, srcPin, srcBrick, srcModule, srcPort) = pinPair;

            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(srcPin, RF_AUTOCAL_50OHM));

            ///////////////////////////////////////////////////////////////////
            // setup
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup", msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            RF.SelectSetup("Setup");

            for (auto const& frequency : frequencies)
            {
                ///////////////////////////////////////////////////////////////
                // setup
                VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, genFrequency, genLevel, RF_PORT_SRC_MODE_A));
                VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_6, RF_INCIDENT, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_6, genFrequency), genFrequency, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));

                ///////////////////////////////////////////////////////////////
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

                VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, 4.0));
                VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 0.0, true, srcPort, 0.0));
                VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, true, RF_PORT_DISCRIMINATOR_BYPASS, false));
                VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, RF_PORT_DIPLEXER_7MHZ, 0, RF_RD_FILTER_BYPASS));
                VERBOSE(RFDIAG.SetPortOutputDSA(msrBrick, msrModule, msrPort, 0));
                VERBOSE(RFDIAG.SetIFFilter(msrBrick, msrModule, RF_MSB_FILTER_BYPASS));

                ///////////////////////////////////////////////////////////////
                // Measure
                UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                FloatS refPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                ///////////////////////////////////////////////////////////////
                // Logging
                FloatS limitTarget, limitLow, limitHigh;
                StringS limitsName;
                StringS logComment;

                int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 4, 0, 0);

                if (isDigHB)
                    IO.Print(limitsName, "CONNECTION_REF@%.2eHz_DigHB", FloatS(frequency));
                else
                    IO.Print(limitsName, "CONNECTION_REF@%.2eHz", FloatS(frequency));
                
                GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -10.0, -INFINITY, +INFINITY);
                if (using_sim)
                    refPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                StringS serie = "Ref";
                plots[make_tuple(msrBrick, msrModule)].append(serie, frequency, refPower);

                IO.Print(logComment, "\tCONNECTION_REF; Brick %i Module %i Port %i; RF_INCIDENT; SrcPin %s, Freq %.2eHz", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort, srcPin.GetName(), (FloatS) frequency);
                DlogBool &= pDatalogger->DLog(testID++, msrPin, refPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                static map<RF_PORT, vector<RF_PORT_SWITCH>> switchesUnderTest =
                {
                   { RF_PORT_1, { RF_PORT_U32, RF_PORT_U39, /* RF_PORT_U55, RF_PORT_U54 */} },
                   { RF_PORT_2, { RF_PORT_U10, RF_PORT_U29, /* RF_PORT_U13, RF_PORT_U54 */} },
                   { RF_PORT_3, { RF_PORT_U35, RF_PORT_U44, /* RF_PORT_U55, RF_PORT_U54 */} },
                   { RF_PORT_4, { RF_PORT_U27, RF_PORT_U49, /* RF_PORT_U13, RF_PORT_U54 */} },
                };

                for (auto const& switchUnderTest : switchesUnderTest[msrPort])
                {
                    ResetMuxesAndPorts();
                    VERBOSE(RFDIAG.FlipPortSwitches(msrBrick, msrModule, switchUnderTest));

                    ///////////////////////////////////////////////////////////
                    // Measure
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    FloatS msrPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                    IO.Print(limitsName, "Isolation-%s@%.2eHz", toStringS(switchUnderTest, U_NAME), FloatS(frequency));
                    GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -40.0, -INFINITY, +INFINITY);
                    if (using_sim)
                        msrPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                    IO.Print(serie, "%4s", toStringS(switchUnderTest, SW_NAME));
                    plots[make_tuple(msrBrick, msrModule)].append(serie, frequency, msrPower);

                    int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 4, 0, (switchUnderTest + 1));
                    IO.Print(logComment, "\tIsolation %4s (%4s); Brick %i Module %i Port %i", toStringS(switchUnderTest, SW_NAME), toStringS(switchUnderTest, U_NAME), (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);
                    DlogBool &= pDatalogger->DLog(testID++, msrPin, msrPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                    VERBOSE(RFDIAG.FlipPortSwitches(msrBrick, msrModule, switchUnderTest));
                }
                pDatalogger->DLogTestMessage(0, ""); // newline
            }

            ///////////////////////////////////////////////////////////////////
            // Cleanup
            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_OPEN));

            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

            RF.DeleteSetup("Setup");
            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();
        } //End of pins loop

        ///////////////////////////////////////////////////////////////////////
        // plotting
        for (auto plot = plots.begin(); plot != plots.end(); ++plot)
        {
            tie(msrBrick, msrModule) = plot->first;
            StringS plotName;
            IO.Print(plotName, "RECEIVE_CIRCUITS_ISOLATION_BR%i_MD%i", (IntS) msrBrick, (IntS) msrModule);
            plot->second.show(plotName, "Frequency", "dB");
        }
    }
    REDDRAGON_TRACE("PortModuleIFCircuit::CheckReceiveCircuitIsolation", "EXIT");
}

///////////////////////////////////////////////////////////////////////////////
// Port Module Check RF Circuit Isolation
void PortModuleIsolation::CheckRFCircuitIsolation()
{
    REDDRAGON_TRACE("PortModuleIFCircuit::CheckRFCircuitIsolation", "ENTER")

    IntS numDigitsToLog = 2;

    pDatalogger->DLogSubtitle("Check Isolation Port Module RF/IF Circuit");

    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;

    bool isDigHB = REDDRAGONBase::GetDigSlots("DIGHB").any();

    ///////////////////////////////////////////////////////////////////////////
    // RF Circuit Isolation
    if (1)
    {
        std::vector<double> frequencies;

        if (bFrequencyGridEnable)
            frequencies = linspace(frequencyGridStart, frequencyGridStop, frequencyGridStep);
        else
            frequencies.push_back(genFrequency);

        map<tuple<RF_BRICK, RF_MODULE>, PlotXY> plots;

        ResetMuxesAndPorts();
        ///////////////////////////////////////////////////////////////////////
        // check  switches on RF_SCALAR path LNA#2 Off
        for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
        {
            tie(msrPin, msrBrick, msrModule, msrPort, srcPin, srcBrick, srcModule, srcPort) = pinPair;

            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_THRU));

            ///////////////////////////////////////////////////////////////
            // setup
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup", msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            RF.SelectSetup("Setup");

            for (auto const& frequency : frequencies)
            {
                VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, genFrequency, genLevel, RF_PORT_SRC_MODE_A));
                VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_3, RF_SCALAR, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_3, genFrequency), genFrequency, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));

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

                VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 0.0, true, srcPort, 0.0));
                VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, false, RF_PORT_DISCRIMINATOR_BYPASS, false));
                VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, RF_PORT_DIPLEXER_7MHZ, 0, RF_RD_FILTER_BYPASS));
                VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_SCALAR, 0.0, false, 31.75));
                VERBOSE(RFDIAG.SetPortOutputDSA(msrBrick, msrModule, msrPort, 7.75));
                VERBOSE(RFDIAG.SetIFFilter(msrBrick, msrModule, RF_MSB_FILTER_BYPASS));

                ///////////////////////////////////////////////////////////////
                // Measure
                UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                FloatS refPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                ///////////////////////////////////////////////////////////////
                // Logging
                FloatS limitTarget, limitLow, limitHigh;
                StringS limitsName;
                StringS logComment;

                int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 5, 0, 0);

                if (isDigHB)
                    IO.Print(limitsName, "CONNECTION_REF@%.2eHz_DigHB", FloatS(frequency));
                else
                    IO.Print(limitsName, "CONNECTION_REF@%.2eHz", FloatS(frequency));
                
                GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -10.0, -INFINITY, +INFINITY);
                if (using_sim)
                    refPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                StringS serie = "Ref";
                plots[make_tuple(msrBrick, msrModule)].append(serie, frequency, refPower);

                IO.Print(logComment, "\tCONNECTION_REF; Brick %i Module %i Port %i; RF_SCALAR, LNA#2 Off; SrcPin %s Freq %.2eHz", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort, srcPin.GetName(), (FloatS) frequency);
                DlogBool &= pDatalogger->DLog(testID++, msrPin, refPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                static map<RF_PORT, vector<RF_PORT_SWITCH>> switchesUnderTest =
                {
                    { RF_PORT_1, { RF_PORT_U56, RF_PORT_U57, RF_PORT_U59, } },
                    { RF_PORT_2, { RF_PORT_U56, RF_PORT_U57, RF_PORT_U59, } },
                    { RF_PORT_3, { RF_PORT_U56, RF_PORT_U57, RF_PORT_U59, } },
                    { RF_PORT_4, { RF_PORT_U56, RF_PORT_U57, RF_PORT_U59, } },
                };

                for (auto const& switchUnderTest : switchesUnderTest[msrPort])
                {
                    ResetMuxesAndPorts();
                    VERBOSE(RFDIAG.FlipPortSwitches(msrBrick, msrModule, switchUnderTest));

                    ///////////////////////////////////////////////////////////
                    // Measure
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    FloatS msrPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                    IO.Print(limitsName, "Isolation-%s@%.2eHz", toStringS(switchUnderTest, U_NAME), FloatS(frequency));
                    GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -40.0, -INFINITY, +INFINITY);
                    if (using_sim)
                        msrPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                    IO.Print(serie, "%4s", toStringS(switchUnderTest, SW_NAME));
                    plots[make_tuple(msrBrick, msrModule)].append(serie, frequency, msrPower);

                    int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 5, 0, (switchUnderTest + 1));
                    IO.Print(logComment, "\tIsolation %4s (%4s); Brick %i Module %i Port %i", toStringS(switchUnderTest, SW_NAME), toStringS(switchUnderTest, U_NAME), (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);
                    DlogBool &= pDatalogger->DLog(testID++, msrPin, msrPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                    VERBOSE(RFDIAG.FlipPortSwitches(msrBrick, msrModule, switchUnderTest));
                }
                pDatalogger->DLogTestMessage(0, ""); // newline
            }

            ///////////////////////////////////////////////////////////////////
            // Cleanup
            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_OPEN));

            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

            RF.DeleteSetup("Setup");

            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();
        } //End of pins loop

        ResetMuxesAndPorts();
        ///////////////////////////////////////////////////////////////////////
        // check  switches on RF_SCALAR path LNA#2 On
        for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
        {
            tie(msrPin, msrBrick, msrModule, msrPort, srcPin, srcBrick, srcModule, srcPort) = pinPair;

            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_THRU));

            ///////////////////////////////////////////////////////////////////
            // setup
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup", msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            RF.SelectSetup("Setup");
            FloatS genLevel = -13;

            for (auto const& frequency : frequencies)
            {
                VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, genFrequency, genLevel, RF_PORT_SRC_MODE_A));
                VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_3, RF_SCALAR, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_3, genFrequency), genFrequency, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));

                ///////////////////////////////////////////////////////////////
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

                VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 7.0, false, srcPort, 0.0));
                VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, true, RF_PORT_DISCRIMINATOR_BYPASS, false));
                VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, RF_PORT_DIPLEXER_7MHZ, 0, RF_RD_FILTER_BYPASS));
                VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_SCALAR, 20.0, true, 31.75));
                VERBOSE(RFDIAG.SetPortOutputDSA(msrBrick, msrModule, msrPort, 19.5));
                VERBOSE(RFDIAG.SetIFFilter(msrBrick, msrModule, RF_MSB_FILTER_BYPASS));

                ///////////////////////////////////////////////////////////////
                // Measure
                UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                FloatS refPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                ///////////////////////////////////////////////////////////////
                // Logging
                FloatS limitTarget, limitLow, limitHigh;
                StringS limitsName;
                StringS logComment;

                int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 6, 0, 0);

                if (isDigHB)
                    IO.Print(limitsName, "CONNECTION_REF@%.2eHz_DigHB", FloatS(frequency));
                else
                    IO.Print(limitsName, "CONNECTION_REF@%.2eHz", FloatS(frequency));
                
                GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -10.0, -INFINITY, +INFINITY);
                if (using_sim)
                    refPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                StringS serie = "Ref";
                plots[make_tuple(msrBrick, msrModule)].append(serie, frequency, refPower);

                IO.Print(logComment, "\tCONNECTION_REF; Brick %i Module %i Port %i; RF_SCALAR, LNA#2 On, SrcPin %s, Freq %.2eHz", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort, srcPin.GetName(), (FloatS) frequency);
                DlogBool &= pDatalogger->DLog(testID++, msrPin, refPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);


                static map<RF_PORT, vector<RF_PORT_SWITCH>> switchesUnderTest =
                {
                    { RF_PORT_1, { RF_PORT_U56, RF_PORT_U59, } },
                    { RF_PORT_2, { RF_PORT_U56, RF_PORT_U59, } },
                    { RF_PORT_3, { RF_PORT_U56, RF_PORT_U59, } },
                    { RF_PORT_4, { RF_PORT_U56, RF_PORT_U59, } },
                };

                for (auto const& switchUnderTest : switchesUnderTest[msrPort])
                {
                    ResetMuxesAndPorts();
                    VERBOSE(RFDIAG.FlipPortSwitches(msrBrick, msrModule, switchUnderTest));

                    ///////////////////////////////////////////////////////////////
                    // Measure
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    FloatS msrPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                    IO.Print(limitsName, "Isolation-%s@%.2eHz", toStringS(switchUnderTest, U_NAME), FloatS(frequency));
                    GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -40.0, -INFINITY, +INFINITY);
                    if (using_sim)
                        msrPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                    IO.Print(serie, "%4s", toStringS(switchUnderTest, SW_NAME));
                    plots[make_tuple(msrBrick, msrModule)].append(serie, frequency, msrPower);

                    int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 6, 0, (switchUnderTest + 1));
                    IO.Print(logComment, "\tIsolation %4s (%4s); Brick %i Module %i Port %i", toStringS(switchUnderTest, SW_NAME), toStringS(switchUnderTest, U_NAME), (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);
                    DlogBool &= pDatalogger->DLog(testID++, msrPin, msrPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                    VERBOSE(RFDIAG.FlipPortSwitches(msrBrick, msrModule, switchUnderTest));
                }
                pDatalogger->DLogTestMessage(0, ""); // newline
            }

            ///////////////////////////////////////////////////////////////////////
            // Cleanup
            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_OPEN));

            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
            RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

            RF.DeleteSetup("Setup");

            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();
        } //End of pins loop

        ///////////////////////////////////////////////////////////////////////
        // plotting
        for (auto plot = plots.begin(); plot != plots.end(); ++plot)
        {
            tie(msrBrick, msrModule) = plot->first;
            StringS plotName;
            IO.Print(plotName, "RF_CIRCUITS_ISOLATION_BR%i_MD%i", (IntS) msrBrick, (IntS) msrModule);
            plot->second.show(plotName, "Frequency", "dB");
        }
    }
    REDDRAGON_TRACE("PortModuleIFCircuit::CheckRFCircuitIsolation", "EXIT");
}


///////////////////////////////////////////////////////////////////////////////
// Port Module Check Input Circuit Isolation
void PortModuleIsolation::CheckInputCircuitIsolation()
{
    REDDRAGON_TRACE("PortModuleIFCircuit::CheckInputCircuitIsolation", "ENTER")

    IntS numDigitsToLog = 2;
    int numBricks(RFDIAG.GetNumBricks());

    pDatalogger->DLogSubtitle("Check Isolation Port Module Input Circuit");

    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;
    
    bool isDigHB = REDDRAGONBase::GetDigSlots("DIGHB").any();

    ///////////////////////////////////////////////////////////////////////////
    // RF Circuit Isolation
    if (1)
    {

        std::vector<double> frequencies;

        if (bFrequencyGridEnable)
            frequencies = linspace(frequencyGridStart, frequencyGridStop, frequencyGridStep);
        else
            frequencies.push_back(genFrequency);


        vector<RF_PORT_SRC_MODE> sourceModes  = { RF_PORT_SRC_MODE_A };
        if (RFDIAG.GetNumGeneratorOptions() == 2) sourceModes.push_back(RF_PORT_SRC_MODE_B );


        map<tuple<RF_BRICK, RF_MODULE>, PlotXY> plots;

        ResetMuxesAndPorts();
        ///////////////////////////////////////////////////////////////////////
        // check  switches on RF_SCALAR path QPM Off
        for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
        {
            tie(srcPin, srcBrick, srcModule, srcPort, msrPin, msrBrick, msrModule, msrPort) = pinPair;

            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_THRU));

            ///////////////////////////////////////////////////////////////////
            // setup
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup", msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            RF.SelectSetup("Setup");



            for (auto const & sourceMode : sourceModes)
            {
                for (auto const& frequency : frequencies)
                {
                    VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, genFrequency, genLevel, sourceMode));
                    VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_3, RF_SCALAR, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_3, genFrequency), genFrequency, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));

                    ///////////////////////////////////////////////////////////
                    // removing possible adjustments made in calls above
                    // reprogramming generators and muxes
                    if (1)
                    {
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                        FloatS1D frlvl(2);

                        ///////////////////////////////////////////////////////
                        // carrier
                        frlvl[0] = frequency;
                        frlvl[1] = genLevel;
                        RF_GENERATOR generator;
                        if (sourceMode == RF_PORT_SRC_MODE_A)  generator = (RF_GENERATOR) (int) RFDIAG.GetGeneratorID(srcBrick, RF_MODULE_1, RF_MUX_INPUT_A);
                        if (sourceMode == RF_PORT_SRC_MODE_B)  generator = (RF_GENERATOR) (int) RFDIAG.GetGeneratorID(srcBrick, RF_MODULE_2, RF_MUX_INPUT_A);

                        VERBOSE(RFDIAG.SendGeneratorCommand(generator, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));

                        ///////////////////////////////////////////////////////
                        // LO
                        frlvl[0] = frequency + loOffset;
                        frlvl[1] = loLevel;
                        VERBOSE(RFDIAG.SetMuxInputDSA(msrBrick, RF_MODULE_3, RF_MUX_INPUT_A, 0.0));
                        VERBOSE(RFDIAG.SetMuxOutput(msrBrick, RF_MODULE_3, msrModule, 0.0, true));
                        VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                    }

                    VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, sourceMode, 0.0, false, srcPort, 0.0)); // true/false?
                    VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, false, RF_PORT_DISCRIMINATOR_BYPASS, false));
                    VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, RF_PORT_DIPLEXER_7MHZ, 0, RF_RD_FILTER_BYPASS));
                    VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_SCALAR, 0.0, true, 31.75));
                    VERBOSE(RFDIAG.SetPortOutputDSA(msrBrick, msrModule, msrPort, 7.0));
                    VERBOSE(RFDIAG.SetIFFilter(msrBrick, msrModule, RF_MSB_FILTER_BYPASS));

                    ///////////////////////////////////////////////////////////
                    // Measure
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    FloatS refPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                    ///////////////////////////////////////////////////////////
                    // Logging
                    FloatS limitTarget, limitLow, limitHigh;
                    StringS limitsName;
                    StringS logComment;
                    StringS TesterConfig = (numBricks == 2) ? "Dual" : "Single";

                    int sourceModeTestID = (toStringS(sourceMode) == "SRC_MODE_A") ? 0 : 50;
                    int testID = GetDlogTestID(0, 0, 0, 0, 0, numBricks, 7, 0, sourceModeTestID);

                    if (isDigHB)
                        IO.Print(limitsName, "CONNECTION_REF@%.2eHz_DigHB", FloatS(frequency));
                    else
                        IO.Print(limitsName, "CONNECTION_REF@%.2eHz_%s_%s", FloatS(frequency), toStringS(sourceMode) , TesterConfig);
                        
                    GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -10.0, -INFINITY, +INFINITY);
                    if (using_sim)
                        refPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                    StringS serie = "Ref";
                    plots[make_tuple(srcBrick, srcModule)].append(serie, frequency, refPower);

                    IO.Print(logComment, "\tCONNECTION_REF; Brick %i Module %i Port %i; RF_SCALAR, QPM Off; MsrPin %s, %s, Freq %.2eHz", (IntS) srcBrick, (IntS) srcModule, (IntS) srcPort, msrPin.GetName(), toStringS(sourceMode), (FloatS) frequency);
                    DlogBool &= pDatalogger->DLog(testID++, srcPin, refPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                    static map<tuple<RF_PORT, RF_PORT_SRC_MODE>, vector<RF_PORT_SWITCH> > switchesUnderTest =
                    {
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_1, RF_PORT_SRC_MODE_A },  { RF_PORT_U1, RF_PORT_U37, RF_PORT_U14, RF_PORT_U19, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U30, RF_PORT_U31 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_1, RF_PORT_SRC_MODE_B },  { RF_PORT_U8, RF_PORT_U37, RF_PORT_U14, RF_PORT_U19, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U30, RF_PORT_U31 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_2, RF_PORT_SRC_MODE_A },  { RF_PORT_U1, RF_PORT_U37, RF_PORT_U14, RF_PORT_U19, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U119, RF_PORT_U7 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_2, RF_PORT_SRC_MODE_B },  { RF_PORT_U8, RF_PORT_U37, RF_PORT_U14, RF_PORT_U19, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U119, RF_PORT_U7 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_3, RF_PORT_SRC_MODE_A },  { RF_PORT_U1, RF_PORT_U37, RF_PORT_U14, RF_PORT_U19, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U30, RF_PORT_U34 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_3, RF_PORT_SRC_MODE_B },  { RF_PORT_U8, RF_PORT_U37, RF_PORT_U14, RF_PORT_U19, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U30, RF_PORT_U34 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_4, RF_PORT_SRC_MODE_A },  { RF_PORT_U1, RF_PORT_U37, RF_PORT_U14, RF_PORT_U19, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U119, RF_PORT_U26 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_4, RF_PORT_SRC_MODE_B },  { RF_PORT_U8, RF_PORT_U37, RF_PORT_U14, RF_PORT_U19, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U119, RF_PORT_U26 } },
                    };

                    for (auto const& switchUnderTest : switchesUnderTest[tuple<RF_PORT, RF_PORT_SRC_MODE>(srcPort, sourceMode)])
                    {
                        ResetMuxesAndPorts();
                        VERBOSE(RFDIAG.FlipPortSwitches(srcBrick, srcModule, switchUnderTest));

                        ///////////////////////////////////////////////////////
                        // Measure
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                        FloatS msrPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                        IO.Print(limitsName, "Isolation-%s@%.2eHz", toStringS(switchUnderTest, U_NAME), FloatS(frequency));
                        GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -40.0, -INFINITY, +INFINITY);
                        if (using_sim)
                            msrPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                        IO.Print(serie, "%4s", toStringS(switchUnderTest, SW_NAME));
                        plots[make_tuple(srcBrick, srcModule)].append(serie, frequency, msrPower);

                        int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 7, 0, sourceModeTestID + (switchUnderTest + 1));
                        IO.Print(logComment, "\tIsolation %4s (%4s); Brick %i Module %i Port %i", toStringS(switchUnderTest, SW_NAME), toStringS(switchUnderTest, U_NAME), (IntS) srcBrick, (IntS) srcModule, (IntS) srcPort);
                        DlogBool &= pDatalogger->DLog(testID++, srcPin, msrPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                        VERBOSE(RFDIAG.FlipPortSwitches(srcBrick, srcModule, switchUnderTest));
                    }
                    pDatalogger->DLogTestMessage(0, ""); // newline
                }

                RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
                RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
                RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);
            }

            ///////////////////////////////////////////////////////////////////
            // Cleanup
            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_OPEN));

            RF.DeleteSetup("Setup");

            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();
        } //End of pins loop

        ///////////////////////////////////////////////////////////////////////
        // check  switches on RF_SCALAR path QPM On
        for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
        {
            ResetMuxesAndPorts();
            tie(srcPin, srcBrick, srcModule, srcPort, msrPin, msrBrick, msrModule, msrPort) = pinPair;

            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_THRU));

            ///////////////////////////////////////////////////////////////////
            // setup
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup", msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            RF.SelectSetup("Setup");

            for (auto const & sourceMode : sourceModes)
            {
                for (auto const& frequency : frequencies)
                {
                    VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, genFrequency, genLevel, sourceMode));
                    VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_3, RF_SCALAR, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_3, genFrequency), genFrequency, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));

                    ///////////////////////////////////////////////////////////
                    // removing possible adjustments made in calls above
                    // reprogramming generators and muxes
                    if (1)
                    {
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                        FloatS1D frlvl(2);

                        ///////////////////////////////////////////////////////
                        // carrier
                        frlvl[0] = frequency;
                        frlvl[1] = genLevel;
                        RF_GENERATOR generator;
                        if (sourceMode == RF_PORT_SRC_MODE_A)  generator = (RF_GENERATOR) (int) RFDIAG.GetGeneratorID(srcBrick, RF_MODULE_1, RF_MUX_INPUT_A);
                        if (sourceMode == RF_PORT_SRC_MODE_B)  generator = (RF_GENERATOR) (int) RFDIAG.GetGeneratorID(srcBrick, RF_MODULE_2, RF_MUX_INPUT_A);
                        VERBOSE(RFDIAG.SendGeneratorCommand(generator, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));

                        ///////////////////////////////////////////////////////
                        // LO
                        frlvl[0] = frequency + loOffset;
                        frlvl[1] = loLevel;
                        VERBOSE(RFDIAG.SetMuxInputDSA(msrBrick, RF_MODULE_3, RF_MUX_INPUT_A, 0.0));
                        VERBOSE(RFDIAG.SetMuxOutput(msrBrick, RF_MODULE_3, msrModule, 0.0, true));
                        VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                    }

                    VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, sourceMode, 0.0, true, srcPort, 0.0));
                    VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, false, RF_PORT_DISCRIMINATOR_BYPASS, false));
                    VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, RF_PORT_DIPLEXER_7MHZ, 0, RF_RD_FILTER_BYPASS));
                    VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_SCALAR, 0.0, false, 31.75));
                    VERBOSE(RFDIAG.SetPortOutputDSA(msrBrick, msrModule, msrPort, 7.5));
                    VERBOSE(RFDIAG.SetIFFilter(msrBrick, msrModule, RF_MSB_FILTER_BYPASS));

                    ///////////////////////////////////////////////////////////
                    // Measure
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                    FloatS refPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                    ///////////////////////////////////////////////////////////
                    // Logging
                    FloatS limitTarget, limitLow, limitHigh;
                    StringS limitsName;
                    StringS logComment;

                    int sourceModeTestID = (toStringS(sourceMode) == "SRC_MODE_A") ? 0 : 50;
                    int testID = GetDlogTestID(0, 0, 0, 0, 0, numBricks, 8, 0, sourceModeTestID);
                    StringS TesterConfig = (numBricks == 2) ? "Dual" : "Single";

                    if (isDigHB)
                        IO.Print(limitsName, "CONNECTION_REF@%.2eHz_DigHB", FloatS(frequency));
                    else
                        IO.Print(limitsName, "CONNECTION_REF@%.2eHz_%s_%s", FloatS(frequency), toStringS(sourceMode) , TesterConfig);
                    
                    GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -10.0, -INFINITY, +INFINITY);
                    if (using_sim)
                        refPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                    StringS serie = "Ref";
                    plots[make_tuple(srcBrick, srcModule)].append(serie, frequency, refPower);

                    IO.Print(logComment, "\tCONNECTION_REF; Brick %i Module %i Port %i; RF_SCALAR, QPM On; MsrPin %s %s, Freq %.2eHz", (IntS) srcBrick, (IntS) srcModule, (IntS) srcPort, msrPin.GetName(), toStringS(sourceMode), (FloatS) frequency);
                    DlogBool &= pDatalogger->DLog(testID++, srcPin, refPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                    static map<tuple<RF_PORT, RF_PORT_SRC_MODE>, vector<RF_PORT_SWITCH> > switchesUnderTest =
                    {
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_1, RF_PORT_SRC_MODE_A },  { RF_PORT_U1, RF_PORT_U37, RF_PORT_U14, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U30, RF_PORT_U31 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_1, RF_PORT_SRC_MODE_B },  { RF_PORT_U8, RF_PORT_U37, RF_PORT_U14, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U30, RF_PORT_U31 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_2, RF_PORT_SRC_MODE_A },  { RF_PORT_U1, RF_PORT_U37, RF_PORT_U14, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U119, RF_PORT_U7 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_2, RF_PORT_SRC_MODE_B },  { RF_PORT_U8, RF_PORT_U37, RF_PORT_U14, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U119, RF_PORT_U7 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_3, RF_PORT_SRC_MODE_A },  { RF_PORT_U1, RF_PORT_U37, RF_PORT_U14, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U30, RF_PORT_U34 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_3, RF_PORT_SRC_MODE_B },  { RF_PORT_U8, RF_PORT_U37, RF_PORT_U14, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U30, RF_PORT_U34 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_4, RF_PORT_SRC_MODE_A },  { RF_PORT_U1, RF_PORT_U37, RF_PORT_U14, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U119, RF_PORT_U26 } },
                         {  tuple<RF_PORT, RF_PORT_SRC_MODE>{ RF_PORT_4, RF_PORT_SRC_MODE_B },  { RF_PORT_U8, RF_PORT_U37, RF_PORT_U14, RF_PORT_U20,  RF_PORT_U25, RF_PORT_U119, RF_PORT_U26 } },
                    };

                    for (auto const& switchUnderTest : switchesUnderTest[tuple<RF_PORT, RF_PORT_SRC_MODE>(srcPort, sourceMode)])
                    {
                        ResetMuxesAndPorts();
                        VERBOSE(RFDIAG.FlipPortSwitches(srcBrick, srcModule, switchUnderTest));

                        ///////////////////////////////////////////////////////
                        // Measure
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                        FloatS msrPower = ReadPortDetector5(msrBrick, msrModule, detectorWaitTime);

                        IO.Print(limitsName, "Isolation-%s@%.2eHz", toStringS(switchUnderTest, U_NAME), FloatS(frequency));
                        GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, -40.0, -INFINITY, +INFINITY);
                        if (using_sim)
                            msrPower = limitTarget + (double(rand()) / RAND_MAX - 0.5);

                        IO.Print(serie, "%4s", toStringS(switchUnderTest, SW_NAME));
                        plots[make_tuple(srcBrick, srcModule)].append(serie, frequency, msrPower);

                        int testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 8, 0, sourceModeTestID + (switchUnderTest + 1));
                        IO.Print(logComment, "\tIsolation %4s (%4s); Brick %i Module %i Port %i", toStringS(switchUnderTest, SW_NAME), toStringS(switchUnderTest, U_NAME), (IntS) srcBrick, (IntS) srcModule, (IntS) srcPort);
                        DlogBool &= pDatalogger->DLog(testID++, srcPin, msrPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                        VERBOSE(RFDIAG.FlipPortSwitches(srcBrick, srcModule, switchUnderTest));
                    }
                    pDatalogger->DLogTestMessage(0, ""); // newline
                }

                RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
                RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
                RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);
            }

            ///////////////////////////////////////////////////////////////////
            // Cleanup
            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_OPEN));

            RF.DeleteSetup("Setup");

            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();
        } //End of pins loop

        ///////////////////////////////////////////////////////////////////////
        // plotting
        for (auto plot = plots.begin(); plot != plots.end(); ++plot)
        {
            tie(srcBrick, srcModule) = plot->first;
            StringS plotName;
            IO.Print(plotName, "INPUT_CIRCUITS_ISOLATION_BR%i_MD%i", (IntS) srcBrick, (IntS) srcModule);
            plot->second.show(plotName, "Frequency", "dB");
        }
    }

    REDDRAGON_TRACE("PortModuleIFCircuit::CheckInputCircuitIsolation", "EXIT");
}

///////////////////////////////////////////////////////////////////////////////
//
UDSTASK_CLASS(PortModuleIsolation)
