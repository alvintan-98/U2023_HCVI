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
#include "REDDRAGONCheckPortModuleReceiveCircuit.h"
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

FloatS refFrequency = 1.0e9;
FloatS genLevel = -20;
FloatS loOffset = 1.1010e6;
FloatS loLevel = 0.0;

FloatS sampleRate = 4.096e6;
FloatS numSamples =  4096;
FloatS numAverages = 64;

BoolS bCheckAmplifierLNA1 = true;
BoolS bCheckDutDSA = true;
BoolS bCheckVectorDSA = true;

BoolS bFrequencyGridEnable = false;
FloatS frequencyGridStart = 0.6e9;
FloatS frequencyGridStop = 8.5e9;
FloatS frequencyGridStep = 0.1e9;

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

} // namespace

///////////////////////////////////////////////////////////////////////////////
// Hardware setup should be done here.
void PortModuleReceiveCircuit::TaskSetup()
{

    REDDRAGON_TRACE("PortModuleReceiveCircuit::TaskSetup", "ENTER")
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("PortModuleReceiveCircuit::TaskSetup", "EXIT");
        return;
    }
    
    ResetMuxesAndPorts();
    REDDRAGON_TRACE("PortModuleReceiveCircuit::TaskSetup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// The parameter is commented out to avoid compiler warnings re: unused args.
void PortModuleReceiveCircuit::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("PortModuleReceiveCircuit::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    // if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK )
    //RF.SetAutoCalLoadBoardExternalSourceOff();
    ResetMuxesAndPorts();
    REDDRAGON_TRACE("PortModuleReceiveCircuit::TaskCleanup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Initialize Task data
void PortModuleReceiveCircuit::InitParams()
{
    // characterization parameters added here.
    REDDRAGON_TRACE("PortModuleReceiveCircuit::InitParams", "ENTER")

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
//    AddCharParameter("Extra DET_5 delay", "Extra DET_5 delay", detectorWaitTime);

    AddCharParameter("Enable Check Amplifier LNA1", "Enable Check Amplifier LNA1", bCheckAmplifierLNA1);
    AddCharParameter("Enable Check DUT DSA", "Enable Check DUT DSA", bCheckDutDSA);
    AddCharParameter("Enable Check Vector DSA", "Enable Check Vector DSA", bCheckVectorDSA);

    REDDRAGON_TRACE("PortModuleReceiveCircuit::InitParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleReceiveCircuit::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    REDDRAGON_TRACE("PortModuleReceiveCircuit::UpdateCharParams", "ENTER")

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

    GetCharParameter("Enable Check Amplifier LNA1", bCheckAmplifierLNA1);
    GetCharParameter("Enable Check DUT DSA", bCheckDutDSA);
    GetCharParameter("Enable Check Vector DSA", bCheckVectorDSA);

    GetCharParameter("Generator Level", genLevel);
    GetCharParameter("LO offset", loOffset);
    GetCharParameter("LO Level",  loLevel);
    GetCharParameter("Enable Plots", bShowPlots);
    GetCharParameter("Enable Verbose", bEnableVerbose);
    GetCharParameter("Enable Breakpoints", bEnableBreakPoints);
    GetCharParameter("Enable Debug", bEnableDebug);
    GetCharParameter("Extra Settle Time", extraSettleTime);
    GetCharParameter("Extra DET_5 delay", detectorWaitTime);

    REDDRAGON_TRACE("PortModuleReceiveCircuit::UpdateCharParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleReceiveCircuit::DCVTaskExecute() // Used to execute a Task
{
    REDDRAGON_TRACE("PortModuleReceiveCircuit::DCVTaskExecute", "ENTER");

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("PortModuleReceiveCircuit::DCVTaskExecute", "EXIT");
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
        if (bCheckAmplifierLNA1)
            CheckAmplifierLNA1();
        if (bCheckDutDSA)
            CheckDutDSA();
        if (bCheckVectorDSA)
            CheckVectorDSA();
    }

    REDDRAGON_TRACE("PortModuleReceiveCircuit::DCVTaskExecute", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Port Module Check Output DSA
void PortModuleReceiveCircuit::CheckDutDSA()
{
    REDDRAGON_TRACE("PortModuleReceiveCircuit::CheckDutDSA", "ENTER")

    IntS numDigitsToLog = 2;

    pDatalogger->DLogTestTitle("REDDRAGONCheckPortModule_RF_DutDSA");

    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;
    
    bool isDigHB = REDDRAGONBase::GetDigSlots("DIGHB").any();

    ///////////////////////////////////////////////////////////////////////////////
    // Check Dut DSA
    {
        std::vector<double> frequencies;

        if (bFrequencyGridEnable)
            frequencies = linspace(frequencyGridStart, frequencyGridStop, frequencyGridStep);
        else
            frequencies.push_back(refFrequency);

        PlotXY plot;

        for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
        {
            
            ResetMuxesAndPorts();
            tie(srcPin, srcBrick, srcModule, srcPort, msrPin, msrBrick, msrModule, msrPort) = pinPair;
            //dout << "Pins:    || msr: " << msrPin << ", " << msrBrick << ", " << msrModule << ", " << msrPort << " ||  src: " << srcPin << ", " << srcBrick << ", " << srcModule << ", " << srcPort << "||" << endl;
            
            StringS seriesId;
            IO.Print(seriesId, "Br %d Mod %d Pt %d", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);

            REDDRAGON_TRACE("DCV Debug: Module = ", msrModule);

            REDDRAGON_TRACE("DCV Debug: DutDSA Resolve Setup", "")
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup", msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            RF.SelectSetup("Setup");

            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_THRU_10DB));

            for (auto const& frequency : frequencies)
            {

                RFPortDiplexerS rfPortDiplexer = RF_PORT_DIPLEXER_7MHZ;

                ///////////////////////////////////////////////////////////////
                // setup

                FloatS genLevel = 0;
                VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_3, RF_SCALAR, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_3, frequency), frequency, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));
                VERBOSE(RF.SetDigitizer(msrPin, sampleRate ,numSamples, numAverages));
                VERBOSE(RF.Prepare());


                VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, frequency, genLevel, RF_PORT_SRC_MODE_A));
                VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 20.0, false, msrPort, 0.0));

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

                    //frlvl[0] = frequency + loOffset;
                    //frlvl[1] = loLevel;
                    //VERBOSE(RFDIAG.SetMuxInputDSA(msrBrick, RF_MODULE_3, RF_MUX_INPUT_A, 0.0));
                    //VERBOSE(RFDIAG.SetMuxOutput(msrBrick, RF_MODULE_3, msrModule, 0.0, true));
                    //VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                }

                VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, false, RF_PORT_DISCRIMINATOR_BYPASS, false));

                VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, rfPortDiplexer, 5.0, RF_RD_FILTER_BP_1MHZ));
                VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_SCALAR, 0.0, true, 31.75));

                FloatS refPower;
                for (double dsaValue = 0.0; dsaValue < 32.0; dsaValue += 1)      //tests every combination, may need to just test bits for speed
                {
                    //int testID = msrBrick * 1000000 + msrModule * 100000 + msrPort * 1000 +  dsaValue * 100 + (int) (frequency/1e8);
                    int testID = dsaValue * 1000 + (int) (frequency/1e8);  //allow merging of all ports in stats tool

                    FloatS msrPower;
                    FloatS attenuation;

                    VERBOSE(RFDIAG.SetPortOutputDSA(msrBrick, msrModule, msrPort, dsaValue));

                    ///////////////////////////////////////////////////////////////
                    // Measure

                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                    //Read Dig
                    TIME.Wait(0.010);  //because GetDelayManager()->WaitForSystem(); is not long enough
                    RF.StartMeasure(msrPin);
                    RF.Wait(msrPin);

                    BoolM1D overrangeM1D;
                    RF.ReadDigitizerOverrangeFlag(msrPin, overrangeM1D, UTL_VOID);
                    if(overrangeM1D.AnyEqual(true))
                        std::cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE."<< std::endl;

                    FloatM power;
                    RF.ReadPower(msrPin,power,UTL_VOID);
                    msrPower = power[SITE_1];

                    REDDRAGON_TRACE("DCV Debug: DutDSA Measure = ", msrPower);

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
                        if (isDigHB)
                            IO.Print(limitsName, "DutDSA_REF@%.2eHz_DigHB", FloatS(frequency));
                        else
                            IO.Print(limitsName, "DutDSA_REF@%.2eHz", FloatS(frequency));
                        
                        GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY);
                        if (using_sim)
                            refPower = limitTarget;

                        StringS logComment;
                        IO.Print(logComment, "\tDutDSA_Ref; Brick %i Module %i Port %i Freq %.2eHz", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort, (FloatS) frequency);
                        DlogBool &= pDatalogger->DLog(testID++, msrPin, refPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, logComment, numDigitsToLog);
                    }

                    IO.Print(limitsName, "DutDSA_ATT@%.2eHz", FloatS(frequency));
                    GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY);
                    if (using_sim)
                        attenuation = dsaValue;

                    StringS logComment;
                    IO.Print(logComment, "\tDutDSA %idB Brick %i Module %i Port %i Freq %.2eHz", (IntS) dsaValue, (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort, (FloatS) frequency);
                    DlogBool &= pDatalogger->DLog(testID++, msrPin, attenuation, dsaValue, dsaValue + limitLow, dsaValue + limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                } //End of DSA loop

                pDatalogger->DLogTestMessage(0, "");
                if (tr_sp->reset_flag != EVs_RUN_MODE)
                    throw std::exception();
            } //End of frequency loop

            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();
        }

        if (bShowPlots)
            plot.show("PORT_DUT_DSA", "Frequency", "dB");

        ///////////////////////////////////////////////////////////////////////
        // Cleanup
        RF.DeleteSetup("Setup");

        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

    } //End of pins loop

    REDDRAGON_TRACE("PortModuleReceiveCircuit::CheckDutDSA", "EXIT");
}


///////////////////////////////////////////////////////////////////////////////
// Port Module Check Output DSA
void PortModuleReceiveCircuit::CheckVectorDSA()
{
    REDDRAGON_TRACE("PortModuleReceiveCircuit::CheckVectorDSA", "ENTER")

    IntS numDigitsToLog = 2;

    pDatalogger->DLogTestTitle("REDDRAGONCheckPortModule_RF_VectorDSA");

    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;

    ///////////////////////////////////////////////////////////////////////////////
    // Check Dut DSA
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
            //dout << "Pins:    || msr: " << msrPin << ", " << msrBrick << ", " << msrModule << ", " << msrPort << " ||  src: " << srcPin << ", " << srcBrick << ", " << srcModule << ", " << srcPort << "||" << endl;

            StringS seriesId;
            IO.Print(seriesId, "Br %d Mod %d Pt %d", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);

            REDDRAGON_TRACE("DCV Debug: Module = ", msrModule);

            REDDRAGON_TRACE("DCV Debug: VectorDSA Resolve Setup", "")
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup", msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            RF.SelectSetup("Setup");

            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(srcPin, RF_AUTOCAL_50OHM));

            for (auto const& frequency : frequencies)
            {

                RFPortDiplexerS rfPortDiplexer = RF_PORT_DIPLEXER_7MHZ;

                ///////////////////////////////////////////////////////////////
                // setup
                VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, frequency, genLevel, RF_PORT_SRC_MODE_A));
                VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 0.0, true, msrPort, 0.0));
                VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_6, RF_INCIDENT, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_6, frequency), frequency, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));

                VERBOSE(RF.SetDigitizer(msrPin, sampleRate ,numSamples, numAverages));
                VERBOSE(RF.Prepare());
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

                VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, 31.75));
                VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, false, RF_PORT_DISCRIMINATOR_BYPASS, false));  //for dig
                VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, rfPortDiplexer, 5.0, RF_RD_FILTER_BYPASS));
                VERBOSE(RFDIAG.SetPortOutputDSA(msrBrick, msrModule, msrPort, 0));

                FloatS refPower;
                for (double dsaValue = 0.0; dsaValue < 32.0; dsaValue += 1)      //tests every combination, may need to just test bits for speed
                {
                    int testID = dsaValue * 1000 + (((int) msrPort)/3 * 500) + (int) (frequency/1e8);  //allow merging of all ports in stats tool

                    FloatS msrPower;
                    FloatS attenuation;

                    VERBOSE(RFDIAG.SetPortVectorDSA(msrBrick, msrModule, msrPort, dsaValue));

                    ///////////////////////////////////////////////////////////////
                    // Measure
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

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

                    REDDRAGON_TRACE("DCV Debug: VectorDSA Measure = ", msrPower);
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
                        IO.Print(limitsName, "VectorDSA_REF@%.2eHz", FloatS(frequency));
                        GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY);
                        if (using_sim)
                            refPower = limitTarget;

                        StringS logComment;
                        IO.Print(logComment, "\tVectorDSA_Ref; Brick %i Module %i Port %i Freq %.2eHz", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort, (FloatS) frequency);
                        DlogBool &= pDatalogger->DLog(testID++, msrPin, refPower, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, logComment, numDigitsToLog);

                    }

                    IO.Print(limitsName, "VectorDSA_ATT@%.2eHz", FloatS(frequency));
                    GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY);
                    if (using_sim)
                        attenuation = dsaValue;

                    StringS logComment;
                    IO.Print(logComment, "\tVectorDSA %idB; Brick %i Module %i Port %i Freq %.2eHz", (IntS) dsaValue, (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort, (FloatS) frequency);
                    DlogBool &= pDatalogger->DLog(testID++, msrPin, attenuation, dsaValue, dsaValue + limitLow, dsaValue + limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                    ///////////////////////////////////////////////////////////////
                    //
                } //End of DSA loop

                pDatalogger->DLogTestMessage(0, "");
                if (tr_sp->reset_flag != EVs_RUN_MODE)
                    throw std::exception();
            } //End of frequency loop

            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();
        }

        if (bShowPlots)
            plot.show("PORT_VECTOR_DSA", "Frequency", "dB");

        ///////////////////////////////////////////////////////////////////////
        // Cleanup
        RF.DeleteSetup("Setup");

        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

    } //End of pins loop

    REDDRAGON_TRACE("PortModuleReceiveCircuit::CheckVectorDSA", "EXIT");
}



///////////////////////////////////////////////////////////////////////////////
// Port Module Amplifier LNA1
void PortModuleReceiveCircuit::CheckAmplifierLNA1()
{
    REDDRAGON_TRACE("PortModuleReceiveCircuit::CheckAmplifierLNA1", "ENTER")

    IntS numDigitsToLog = 2;

    pDatalogger->DLogTestTitle("REDDRAGONCheckPortModule_RF_Amplifier_LNA1");

    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;

    ///////////////////////////////////////////////////////////////////////////////
    // Check Port Amplifier LNA1
    if (1)
    {
        std::vector<double> frequencies;

        if (bFrequencyGridEnable)
            frequencies = linspace(frequencyGridStart, frequencyGridStop, frequencyGridStep);
        else
            frequencies.push_back(refFrequency);

        REDDRAGON_TRACE("DCV Debug: Test Frequencies ", frequencies.size())

        PlotXY plot;
        for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
        {
            ResetMuxesAndPorts();
            tie(srcPin, srcBrick, srcModule, srcPort, msrPin, msrBrick, msrModule, msrPort) = pinPair;

            StringS plotSerieName;
            IO.Print(plotSerieName, "Br %d, Mod %d, Pt %d", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort);

            REDDRAGON_TRACE("DCV Debug: LNA1 Resolve Setup", "")
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup", msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            RF.SelectSetup("Setup");

            if (!using_sim)
                VERBOSE(RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_THRU));

            for (auto const& frequency : frequencies)
            {

                int testID =  (frequency/1e8);  //allow merging of all ports in stats tool

                REDDRAGON_TRACE("DCV Debug: Frequency ", frequency)

                FloatS gain;
                FloatS ampOff, ampOn;

                RFPortDiplexerS rfPortDiplexer = RF_PORT_DIPLEXER_7MHZ;

                ///////////////////////////////////////////////////////////////
                // Common common for two measurements part of setup

                VERBOSE(RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_3, RF_SCALAR, RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_3, frequency), frequency, loOffset, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6));
                VERBOSE(RF.SetDigitizer(msrPin, sampleRate ,numSamples, numAverages));
                VERBOSE(RF.Prepare());

                VERBOSE(RFDIAG.SetSourcePort(srcBrick, srcModule, frequency, genLevel, RF_PORT_SRC_MODE_A));

                if (1)
                {
                    BREAKPOINT("");
                    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                    FloatS1D frlvl(2);

                    frlvl[0] = refFrequency;
                    frlvl[1] = -45; //genLevel;
                    if (srcBrick == RF_BRICK_1)
                        VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                    if (srcBrick == RF_BRICK_2)
                        VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_2, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));

                    frlvl[0] = refFrequency + loOffset;
                    frlvl[1] = loLevel;
                    VERBOSE(RFDIAG.SetMuxInputDSA(srcBrick, RF_MODULE_3, RF_MUX_INPUT_A, 0.0));
                    VERBOSE(RFDIAG.SetMuxOutput(srcBrick, RF_MODULE_3, srcModule, 0.0, false));
                    VERBOSE(RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, frlvl));
                    BREAKPOINT("");
                }

                VERBOSE(RFDIAG.SetPortSrc(srcBrick, srcModule, RF_PORT_SRC_MODE_A, 3.0, false, msrPort, 0.0));
                VERBOSE(RFDIAG.SetPortRcvIF(msrBrick, msrModule, rfPortDiplexer, 0.0, RF_RD_FILTER_BYPASS));
                VERBOSE(RFDIAG.SetPortRcvRF(msrBrick, msrModule, true, RF_PORT_DISCRIMINATOR_BYPASS, false));

                ///////////////////////////////////////////////////////////////
                //Setup first measurement for Amplifier LNA1 on
                VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_SCALAR, 0.0, true, 31.75));

                UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                TIME.Wait(0.010);
                RF.StartMeasure(msrPin);
                RF.Wait(msrPin);

                BoolM1D overrangeM1D;
                RF.ReadDigitizerOverrangeFlag(msrPin, overrangeM1D, UTL_VOID);
                if(overrangeM1D.AnyEqual(true))
                   std::cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE."<< std::endl;

                FloatM power;
                RF.ReadPower(msrPin,power,UTL_VOID);
                ampOn = power[SITE_1];

                REDDRAGON_TRACE("DCV Debug: LNA1 Measure Amplifier On = ", ampOn);

                BREAKPOINT("");

                ///////////////////////////////////////////////////////////////
                //Setup second measurement for Amplifier LNA1 off
                VERBOSE(RFDIAG.SetPortRcvInput(msrBrick, msrModule, msrPort, RF_PORT_RCV_MODE_SCALAR, 0.0, false, 31.75));

                ///////////////////////////////////////////////////////////////
                // second  measurement
                UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

                TIME.Wait(0.010);
                RF.StartMeasure(msrPin);
                RF.Wait(msrPin);
                RF.ReadDigitizerOverrangeFlag(msrPin, overrangeM1D, UTL_VOID);
                if(overrangeM1D.AnyEqual(true))
                    std::cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE."<< std::endl;
                RF.ReadPower(msrPin,power,UTL_VOID);
                ampOff = power[SITE_1];


                REDDRAGON_TRACE("DCV Debug: LNA1 Measure Amplifier Off = ", ampOff);
                BREAKPOINT("");

                ///////////////////////////////////////////////////////////////
                // Gain calculation and adding data to plot
                gain = ampOn - ampOff;

                plot.append(plotSerieName, frequency, gain);

                ///////////////////////////////////////////////////////////////
                // Logging
                FloatS limitTarget, limitLow, limitHigh;
                StringS limitsName;
                IO.Print(limitsName, "AmplifierLNA1@%.2eHz", FloatS(frequency));

                GetTaskLimits(limitsName, limitTarget, limitLow, limitHigh, 0.0, -INFINITY, +INFINITY);

                if (using_sim)
                    gain = limitTarget;

                StringS logComment;
                IO.Print(logComment, "\tRF AmplifierLNA1 Brick %i Module %i Port %i Freq %.2eHz", (IntS) msrBrick, (IntS) msrModule, (IntS) msrPort, (FloatS) frequency);
                DlogBool &= pDatalogger->DLog(testID++, msrPin, gain, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, numDigitsToLog);

                ///////////////////////////////////////////////////////////////
                //
                if (tr_sp->reset_flag != EVs_RUN_MODE)
                    throw std::exception();

            } //End of frequency loop
            if (bFrequencyGridEnable)
                pDatalogger->DLogTestMessage(0, "");
        }

        if (bShowPlots)
            plot.show("PORT_RF_Amplifier_LNA1", "Frequency", "dB");

        ///////////////////////////////////////////////////////////////////////
        // Cleanup
        RF.DeleteSetup("Setup");

        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_1, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_2, 1e9, -120, RF_MUX_INPUT_A);
        RFDIAG.SetSourceMux(srcBrick, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);

    } //End of pins loop

    REDDRAGON_TRACE("PortModuleReceiveCircuit::CheckAmplifierLNA1", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
UDSTASK_CLASS(PortModuleReceiveCircuit)
