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

#include "REDDRAGONBase.h"
#include "REDDRAGONCheckPortModuleInputCircuit.h"
#include "REDDRAGONCheckTestIDRegistry.h"
#include "GNUplotSV.h"
#include "DcvDlogControl.h"
#include "DiagCommonSupport.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace std;
using namespace DCV;
using namespace UTL;

////////////////////////////////////////////////////////////////////////////////
// char parameters
namespace
{
BoolS DlogBool;

FloatS refFrequency = 1.0e9;
FloatS generatorLevel = 0;
FloatS loOffset = 1.1010e6;

BoolS bCheckFilters = false;
BoolS bCheckDSA = false;

BoolS bFrequencyGridEnable = false;
FloatS frequencyGridStart = 0.6e9;
FloatS frequencyGridStop = 8.5e9;
FloatS frequencyGridStep = 0.1e9;

BoolS1D bEnableModule(5);
BoolS bEnableModule1 = true;
BoolS bEnableModule2 = false;
BoolS bEnableModule3 = false;
BoolS bEnableModule4 = false;

BoolS1D bEnablePort(5);
BoolS bEnablePort1 = true;
BoolS bEnablePort2 = false;
BoolS bEnablePort3 = false;
BoolS bEnablePort4 = false;

BoolS bUseDigitizer = false;

BoolS bShowPlots = false;
BoolS bPlotSpectrum = false;
BoolS bPlotSamples = false;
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

#define dout if(bEnableDebug) cout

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
//
void PortModuleInputCircuit::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    REDDRAGON_TRACE("PortModuleInputCircuit::TaskSetup", "ENTER")
    
     //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("PortModuleInputCircuit::TaskSetup", "EXIT");
        return;
    }
    
    REDDRAGON_TRACE("PortModuleInputCircuit::TaskSetup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// The parameter is commented out to avoid compiler warnings re: unused args.
void PortModuleInputCircuit::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("PortModuleInputCircuit::TaskCleanup", "ENTER")
    REDDRAGON_TRACE("PortModuleInputCircuit::TaskCleanup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleInputCircuit::InitParams() // Used to initialize Task data
{

    // characterization parameters added here.
    REDDRAGON_TRACE("PortModuleInputCircuit::InitParams", "ENTER")

    AddCharParameter("Reference Frequency", "Reference Frequency", refFrequency);
    AddCharParameter("Generator Level", "Generator Level", generatorLevel);
//    AddCharParameter("LO offset", "LO offset", loOffset);

    AddCharParameter("Frequency Grid Enable", "Frequency Grid Enable", bFrequencyGridEnable);
    AddCharParameter("Frequency Grid Start", "Frequency Grid Start", frequencyGridStart);
    
    //get real GridStop / Max Source Freq
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    frequencyGridStop = RFDIAG.GetMaxSourceFrequency() < FloatS(8.5e9) ? RFDIAG.GetMaxSourceFrequency() : FloatS(8.5e9);

    AddCharParameter("Frequency Grid Stop", "Frequency Grid Stop", frequencyGridStop);
    AddCharParameter("Frequency Grid Step", "Frequency Grid Step", frequencyGridStep);

//    AddCharParameter("Enable Module 1", "Enable Module 1", bEnableModule1);
//    AddCharParameter("Enable Module 2", "Enable Module 2", bEnableModule2);
//    AddCharParameter("Enable Module 3", "Enable Module 3", bEnableModule3);
//    AddCharParameter("Enable Module 4", "Enable Module 4", bEnableModule4);
//
//    AddCharParameter("Enable Port 1", "Enable Port 1", bEnablePort1);
//    AddCharParameter("Enable Port 2", "Enable Port 2", bEnablePort2);
//    AddCharParameter("Enable Port 3", "Enable Port 3", bEnablePort3);
//    AddCharParameter("Enable Port 4", "Enable Port 4", bEnablePort4);

//    AddCharParameter("Enable Breakpoints", "Enable Breakpoints", bEnableBreakPoints);
    AddCharParameter("Enable Plots", "Enable Plots", bShowPlots);
    AddCharParameter("Enable Verbose", "Enable Verbose", bEnableVerbose);
    AddCharParameter("Enable Debug", "Enable Debug", bEnableDebug);
//    AddCharParameter("Extra Settle Time", "Extra Settle Time", extraSettleTime);
    AddCharParameter("Extra DET Wait Time", "Extra DET Wait Time", detectorWaitTime);

//       AddCharParameter("Enable Check Amplifier LNA2", "Enable Check Amplifier LNA2", bCheckAmplifierLNA2);
//       AddCharParameter("Enable Check Discriminator", "Enable Check Discriminator", bCheckDiscriminator);

    REDDRAGON_TRACE("PortModuleInputCircuit::InitParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleInputCircuit::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    REDDRAGON_TRACE("PortModuleInputCircuit::UpdateCharParams", "ENTER")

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

//    GetCharParameter("Enable Check Amplifier LNA2", bCheckAmplifierLNA2);
//    GetCharParameter("Enable Check Discriminator", bCheckDiscriminator);

    GetCharParameter("Generator Level", generatorLevel);
    GetCharParameter("LO offset", loOffset);
    GetCharParameter("Enable Plots", bShowPlots);
    GetCharParameter("Enable Verbose", bEnableVerbose);
    GetCharParameter("Enable Breakpoints", bEnableBreakPoints);
    GetCharParameter("Enable Debug", bEnableDebug);
    GetCharParameter("Extra Settle Time", extraSettleTime);
    GetCharParameter("Extra DET Wait Time", detectorWaitTime);

    REDDRAGON_TRACE("PortModuleInputCircuit::UpdateCharParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleInputCircuit::DCVTaskExecute() // Used to execute a Task
{
    REDDRAGON_TRACE("PortModuleInputCircuit::DCVTaskExecute", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("PortModuleInputCircuit::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    UpdateCharParams();
    DlogBool = true;

    //Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    ResetMuxesAndPorts();

    InputCircuit();

    ResetMuxesAndPorts();
    REDDRAGON_TRACE("PortModuleInputCircuit::DCVTaskExecute", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleInputCircuit::InputCircuit()
{
    REDDRAGON_TRACE("PortModuleInputCircuit::InputCircuit", "ENTER")

    int numDigitsToLog = 2;

    std::vector<double> frequencies;

    if (bFrequencyGridEnable)
        frequencies = linspace(frequencyGridStart, frequencyGridStop, frequencyGridStep);
    else
        frequencies.push_back(refFrequency);

    //UnsignedS MaxBricks = RFDIAG.GetNumBricks();

    StringS rfTitle = "REDDRAGONCheckPortModule_InputCircuit";
    pDatalogger->DLogTestTitle(rfTitle);

    for (UnsignedS msrBrick = 1; msrBrick <= 2; ++msrBrick)
    {
        if(!isBrickSelected(msrBrick))
            continue;
        
        PinM msrPin = GetFirstPinForBrick(msrBrick);

        PlotXY plot;
        StringS serie;

        for (UnsignedS msrModule = 1; msrModule <= 4; ++msrModule)
        {

            vector<RFPortSrcModeS> sourceModes;

            if (RFDIAG.GetNumGeneratorOptions() == 1) sourceModes = { RF_PORT_SRC_MODE_A};
            else sourceModes = {   RF_PORT_SRC_MODE_A, RF_PORT_SRC_MODE_B};

            for (auto const& sourceMode : sourceModes)
            {

                RF_PORT_MONITOR portDetector;
                UnsignedS dsaNo;
                switch (sourceMode)
                {
                    case RF_PORT_SRC_MODE_A:
                        portDetector = RF_PORT_DETECTOR_1;
                        dsaNo = 5;
                        break;
                    case RF_PORT_SRC_MODE_B:
                        portDetector = RF_PORT_DETECTOR_2;
                        dsaNo = 6;
                        break;
                }

                for (auto const& frequency : frequencies)
                {
                    ///////////////////////////////////////////////////////////////
                    // setup
                    RFDIAG.SetSourcePort(msrBrick, msrModule, frequency, generatorLevel, sourceMode);
                    IO.Print(serie, "Br %d, Mod %d, DSA%d", (UnsignedS) msrBrick, (UnsignedS) msrModule, (UnsignedS) dsaNo);

                    // Calculate Gain/Offset
                    double calGenLevel = -10.0;
                    double Y1 = generatorLevel - calGenLevel;
                    RFDIAG.SetSourcePort(msrBrick, msrModule, frequency, generatorLevel - calGenLevel, sourceMode);
                    double gain = 1;
                    double offset = 0;
                    double X1 = ReadPortDetector(msrBrick, msrModule, portDetector, gain, offset, detectorWaitTime);

                    double Y2 = generatorLevel;
                    RFDIAG.SetSourcePort(msrBrick, msrModule, frequency, generatorLevel, sourceMode);
                    double X2 = ReadPortDetector(msrBrick, msrModule, portDetector, gain, offset, detectorWaitTime);

                    gain = (X2 - X1)/(Y2 - Y1);
                    offset = Y1 - X1/gain;
                    //std::cout << " X2: " << X2 << " X1: " << X1 << " Y2: " << Y2 << " Y1: " << Y1 << std::endl;
                    //std::cout << " gain: " << gain << " offset: " << offset << std::endl;

                    FloatS refPower;

                    for (double dsaValue = 0.0; dsaValue < 32.0; dsaValue += 1)
                    {
                        //int testID = GetDlogTestID(0, 0, msrBrick, msrModule, 0, dsaValue, dsaNo, 0, (int) (frequency/1e8));
                        int testID = GetDlogTestID(0, 0, 0, 0, 0, dsaValue, 0, 0, (int) (frequency/1e8)); // To combine TestIDs across pins

                        FloatS msrPower;
                        FloatS attenuation;
                        VERBOSE(RFDIAG.SetPortSrcInputDSA(msrBrick, msrModule, (RFPortSrcModeS ) sourceMode, dsaValue));

                        ///////////////////////////////////////////////////////////////
                        // Measure
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
                        msrPower = ReadPortDetector(msrBrick, msrModule, portDetector, gain, offset, detectorWaitTime);

                        REDDRAGON_TRACE("DCV Debug: Input DSA Measure = ", msrPower);

                        ///////////////////////////////////////////////////////////////
                        // attenuation calculation and adding data to plot
                        if (dsaValue == 0.0)      //Ref Measurement
                        {
                            refPower = msrPower;
                        }
                        attenuation = -(msrPower - refPower);
                        plot.append(serie, frequency, attenuation);

                        ///////////////////////////////////////////////////////////////
                        // Logging
                        FloatS limitTarget, limitLow, limitHigh;
                        StringS limitsName;
                        if (dsaValue == 0.0)      //Ref Measurement
                        {
                            IO.Print(limitsName, "InputDSA_REF@%.2eHz", FloatS(frequency));
                            GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY);
                            if (using_sim)
                                refPower = limitTarget;

                            StringS logComment;
                            IO.Print(logComment, "\tInput DSA%i_Ref; Brick %i Module %i Freq %.2eHz", dsaNo, (UnsignedS) msrBrick, (UnsignedS) msrModule, (FloatS) frequency);
                            DlogBool &= pDatalogger->DLog(testID++, msrPin, refPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                        }

                        IO.Print(limitsName, "InputDSA_ATT@%.2eHz", FloatS(frequency));
                        GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY);
                        if (using_sim)
                            attenuation = dsaValue;

                        StringS logComment;
                        IO.Print(logComment, "\tInput DSA%i; Brick %i Module %i Freq %.2eHz", dsaNo, (UnsignedS) msrBrick, (UnsignedS) msrModule, (FloatS) frequency);
                        DlogBool &= pDatalogger->DLog(testID++, msrPin, attenuation, dsaValue, dsaValue + limitLow, dsaValue + limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                    } //end of DSA loop

                    pDatalogger->DLogTestMessage(0, "");

                    if (tr_sp->reset_flag != EVs_RUN_MODE)
                        throw std::exception();
                } //end of frequency loop

                if (tr_sp->reset_flag != EVs_RUN_MODE)
                    throw std::exception();
                RFDIAG.SetSourcePort(msrBrick, msrModule, refFrequency, -100.0, (RFPortSrcModeS) sourceMode);
            } //end of source mode loop
        } //end of port moduleloop
        if (bShowPlots)
            plot.show("PORT_Input_DSA", "Frequency", "dB");
    } //end of brick loop

    REDDRAGON_TRACE("PortModuleInputCircuit::InputCircuit", "EXIT")

} //End of input section test

UDSTASK_CLASS(PortModuleInputCircuit)
