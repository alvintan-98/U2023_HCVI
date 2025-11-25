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
#include "REDDRAGONCheckPortModuleNoiseCircuit.h"
#include "REDDRAGONCheckTestIDRegistry.h"
#include "GNUplotSV.h"
#include "DcvDlogControl.h"
#include "DiagCommonSupport.h"
#include "support_lib/rf/rf_math.h"
//#include "rf/diag/RFDiag.h"
#include "reddragon.h" // for REDDRAGON_BRICK_PORT and REDDRAGON_PORT_MOD_PORT
#include "reddragon_cal_object.h"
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

BoolS bCheckNoiseSource = true;
BoolS bCheckNoiseReceive = true;

BoolS bFrequencyGridEnable = true;
FloatS frequencyGridStart = 600e6;
FloatS frequencyGridStop = 8.5e9;
FloatS frequencyGridStep = 100e6;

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
BoolS bPlotSpectrum = false;
BoolS bPlotSamples = false;
BoolS bEnableVerbose = false;
BoolS bEnableDebug = false;
BoolS bEnableBreakPoints = false;
FloatS extraSettleTime = 0.015;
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
    RF_PORT instance = (RF_PORT)UTL_GetInternalPinML(pin).GetPinRec(SITE_1, 0).GetBoardChannel();
    brick = (RF_BRICK)REDDRAGON::REDDRAGON_BRICK_PORT(instance);
    module = (RF_MODULE)REDDRAGON::REDDRAGON_PORT_MOD(instance);
    port = (RF_PORT)REDDRAGON::REDDRAGON_PORT_MOD_PORT(instance);
}

///////////////////////////////////////////////////////////////////////////////
//
auto pinPairs(RF_MEASURE_MODE measureMode, bool oddSelected, bool evenSelected)
{

    vector < tuple < PinM, RF_BRICK, RF_MODULE, RF_PORT, PinM, RF_BRICK, RF_MODULE, RF_PORT >> pinPairs;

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
    
        PinM srcPin = (((int)(srcIdxs[i]) % 2) ? oddBrickPinPrefix : evenBrickPinPrefix) + srcIdxs[i].GetText();
        PinM msrPin = (((int)(msrIdxs[i]) % 2) ? oddBrickPinPrefix : evenBrickPinPrefix) + msrIdxs[i].GetText();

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
            for (auto const& x : xy)
            {
                data[i][0] = x.first;

                int j = 0;
                for (auto const& y : x.second)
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
void PortModuleNoiseCircuit::TaskSetup()
{

    REDDRAGON_TRACE("PortModuleNoiseCircuit::TaskSetup", "ENTER")
    ResetMuxesAndPorts();
    REDDRAGON_TRACE("PortModuleNoiseCircuit::TaskSetup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// The parameter is commented out to avoid compiler warnings re: unused args.
void PortModuleNoiseCircuit::TaskCleanup(bool /*is_reset*/) { // Cleanup hardware setup
    REDDRAGON_TRACE("PortModuleNoiseCircuit::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    // if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK )
    //RF.SetAutoCalLoadBoardExternalSourceOff();
    ResetMuxesAndPorts();
    REDDRAGON_TRACE("PortModuleNoiseCircuit::TaskCleanup", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Initialize Task data
void PortModuleNoiseCircuit::InitParams()
{
    // characterization parameters added here.
    REDDRAGON_TRACE("PortModuleNoiseCircuit::InitParams", "ENTER")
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
    AddCharParameter("Enable Plots", "Enable Plots", bShowPlots);
    AddCharParameter("Enable Debug", "Enable Debug", bEnableDebug);
    AddCharParameter("Extra Settle Time", "Extra Settle Time", extraSettleTime);

    REDDRAGON_TRACE("PortModuleNoiseCircuit::InitParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleNoiseCircuit::UpdateCharParams() { // Used to update Char parameters
                                                  // This function is called when the characterization parameters are modified and
                                                  // should be used to validate the input values for the characterization parameters.
    REDDRAGON_TRACE("PortModuleNoiseCircuit::UpdateCharParams", "ENTER")

    GetCharParameter("Frequency Grid Enable", bFrequencyGridEnable);
    GetCharParameter("Frequency Grid Start", frequencyGridStart);
    GetCharParameter("Frequency Grid Stop", frequencyGridStop);
    GetCharParameter("Frequency Grid Step", frequencyGridStep);



    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    frequencyGridStart = max(FloatS(10e6), frequencyGridStart);
    frequencyGridStart = min(FloatS(maxFreq), frequencyGridStart);
    frequencyGridStop = max(FloatS(10e6), frequencyGridStop);
    frequencyGridStop = min(FloatS(maxFreq), frequencyGridStop);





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

    GetCharParameter("Enable Plots", bShowPlots);
    GetCharParameter("Enable Verbose", bEnableVerbose);
    GetCharParameter("Enable Breakpoints", bEnableBreakPoints);
    GetCharParameter("Enable Debug", bEnableDebug);
    GetCharParameter("Extra Settle Time", extraSettleTime);

    REDDRAGON_TRACE("PortModuleNoiseCircuit::UpdateCharParams", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
//
void PortModuleNoiseCircuit::DCVTaskExecute() { // Used to execute a Task
    REDDRAGON_TRACE("PortModuleNoiseCircuit::DCVTaskExecute", "ENTER");

    if (!(TaskSetupPassed == true or ContinueOnCheckSetupFail == true))
    {
        REDDRAGON_TRACE("PortModuleNoiseCircuit::DCVTaskExecute", "EXIT");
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
        receiveFsys.clear();

        if (bCheckNoiseReceive)
            CheckNoiseReceive();

        if (bCheckNoiseSource)
            CheckNoiseSource();
    }

    REDDRAGON_TRACE("PortModuleNoiseCircuit::DCVTaskExecute", "EXIT")
}

double PortModuleNoiseCircuit::GetLoadBoardENR(PinM msrPin, double frequency)
{
    double LB_ENR = 38;
    if (!using_sim)
    {
        FloatM1D LB_NoiseCalFactors(13, 0);
        FloatM1D LBSimData(13, 0);
        RF.ReadAutoCalLoadBoardFactors(msrPin, RF_AUTOCAL_NOISE_SOURCE, frequency, LB_NoiseCalFactors, LBSimData);
        FloatS LBLinearENR = LB_NoiseCalFactors[SITE_1][8];
        FloatS NS_to_MsrPin_loss = LB_NoiseCalFactors[SITE_1][4] * LB_NoiseCalFactors[SITE_1][4] + LB_NoiseCalFactors[SITE_1][5] * LB_NoiseCalFactors[SITE_1][5];

        LB_ENR = LBLinearENR * NS_to_MsrPin_loss;
        if (ReddragonTrace)
            cout << "LB ENR (Linear) =" << LB_ENR << "\tNS to pin S21 Loss= " << NS_to_MsrPin_loss << endl;
    }
    return LB_ENR;
}

double PortModuleNoiseCircuit::GetLoadBoardLoss(PinM srcPin, PinM msrPin, double frequency)
{
    double LBLoss = 1;
    if (!using_sim)
    {
        FloatM rfFreq(1);
        FloatM1D LB_NoiseCalFactors(13, 0);
        FloatM1D LBSimData(13, 0);
        RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, frequency, LB_NoiseCalFactors, LBSimData);
        LBLoss = 1 / (FloatS(pow(LB_NoiseCalFactors[SITE_1][4], 2) + pow(LB_NoiseCalFactors[SITE_1][5], 2)));
    }
    return LBLoss;
}


///////////////////////////////////////////////////////////////////////////////
// Port Module Noise Recieve  (AutoCal Noise Source)
void PortModuleNoiseCircuit::CheckNoiseReceive()
{
    REDDRAGON_TRACE("PortModuleNoiseCircuit::CheckNoiseReceive", "ENTER")

    IntS logNumDigits = 4;
    pDatalogger->DLogTestTitle("REDDRAGONCheckPortModuleNoiseReceive");

    BoolS rtnBool;
    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;
    
    BoolS PortExpInstalled = REDDRAGONBase::IsPortExpanderInstalled();

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    std::vector<double> frequencies;

    frequencies = linspace(frequencyGridStart, frequencyGridStop, frequencyGridStep);
    PlotXY plotNoiseOn, plotNoiseOff, plotYfactor, plotNFsys, plotGBW;
    StringS serieName;
    for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
    {
        ResetMuxesAndPorts();
        tie(srcPin, srcBrick, srcModule, srcPort, msrPin, msrBrick, msrModule, msrPort) = pinPair;
        REDDRAGON_TRACE("DCV Debug: Noise Resolve Setup", "")
        RF.DefineSetup("Setup", srcPin, RF_SOURCE_NOISE);
        RF.DefineSetup("Setup", msrPin, RF_MEASURE);
        RF.ResolveSetup("Setup");
        RF.SelectSetup("Setup");

        if (!using_sim)
            RF.ConnectAutoCalLoadBoard(msrPin, RF_AUTOCAL_NOISE_SOURCE);

        FloatS dutGain = 1;
        FloatM1D noise(5, 0);
        FloatM1D noiseSim(5, 0);
        FloatS1D LBHot(frequencies.size());
        FloatS1D LBCold(frequencies.size());
        IntS averages = 16;


        //-----------------------------   Cold Measurement   ---------------------------------------
        if (!using_sim)
            RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_OFF);
        if (!using_sim)
            TIME.Wait(1.0);
        int freqIndex = 0;
        for (auto const& frequency : frequencies)
        {
            RF.SetMeasureNoiseTermination(msrPin, frequency, srcPin, dutGain, averages);
            RF.Prepare();
            RF.StartMeasure(msrPin);
            if (!using_sim)
                RF.Wait(msrPin);
            RF.ReadNoise(msrPin, noise, noiseSim);
            LBCold[freqIndex] = noise[SITE_1][3];
            if (ReddragonTrace)
                cout << "Receive Cold Noise: " << LBCold[freqIndex] << endl;
            ++freqIndex;
        }

        //------------------------------   Hot Measurement   ---------------------------------------
        if (ReddragonTrace)
            std::cout << "Starting LB Noise On." << endl;
        if (!using_sim)
            RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_ON);
        if (!using_sim)
            TIME.Wait(1.0); //Let the noise Source Warm Up
        freqIndex = 0;
        for (auto const& frequency : frequencies)
        {
            RF.SetMeasureNoiseTermination(msrPin, frequency, srcPin, dutGain, averages);
            RF.Prepare();
            RF.StartMeasure(msrPin);
            if (!using_sim)
                RF.Wait(msrPin);
            RF.ReadNoise(msrPin, noise, noiseSim);
            LBHot[freqIndex] = noise[SITE_1][3];
            if (ReddragonTrace)
                cout << "Receive Hot Noise: " << LBHot[freqIndex] << endl;
            ++freqIndex;
        }
        if (!using_sim)
            RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_OFF);



        freqIndex = 0;
        for (auto const& frequency : frequencies)
        {
            //------------------------------       Calculations      -----------------------------------
            double Fsys;
            double LBEnr = GetLoadBoardENR(msrPin, frequency);
            double Yfactor = LBHot[freqIndex] / (LBCold[freqIndex]+1e-21);
            if (Yfactor > 1)
                Fsys  = LBEnr / (Yfactor - 1.0);
            else
               Fsys = 1;


            receiveFsys[msrPin.GetName()][frequency] = 10 * MATH.Log(Fsys);
            double NFSysdB = 10 * log10(Fsys + 1e-21);
            double Te = 290.0 * (Fsys - 1.0);
            double Tsys = 290 + Te;
            double GainBw = pow(10,  LBCold[freqIndex] / 10) / 20 / 1000 / Tsys;


            /////////////////////     dLog        //////////////////////////

            StringS limitsName;
            int testID;
            FloatS limitTarget, limitLow, limitHigh;
            FloatS expTarget, lowTarget, highTarget;
            FloatS dlogVal;
            StringS logComment;

            rtnBool = GetPWLTaskLimits("ReceiveNoiseCold", frequency, limitTarget, limitLow, limitHigh, expTarget, lowTarget, highTarget);
            plotNoiseOff.append("HighLimit", frequency, limitHigh);
            plotNoiseOff.append("LowLimit", frequency, limitLow);      
            dlogVal = 10 * log10(LBCold[freqIndex] + 1.0e-21);
            if (using_sim)
                dlogVal = limitTarget;
            testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 0, 0, (int)(frequency / 1e8));
            IO.Print(logComment, "\t%s; Src: %s, Msr: %s, Freq %.2eHz", StringS("Receive Cold"), srcPin.GetName(), msrPin.GetName(), FloatS(frequency));
            DlogBool &= pDatalogger->DLog(testID + 10000, srcPin, dlogVal, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, logComment, logNumDigits);


            rtnBool = GetPWLTaskLimits("ReceiveNoiseHot", frequency, limitTarget, limitLow, limitHigh, expTarget, lowTarget, highTarget);
            plotNoiseOn.append("HighLimit", frequency, limitHigh);
            plotNoiseOn.append("LowLimit", frequency, limitLow);    
            dlogVal = 10 * log10(LBHot[freqIndex] + 1.0e-21);
            if (using_sim)
                dlogVal = limitTarget;
            testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 0, 0, (int)(frequency / 1e8));
            IO.Print(logComment, "\t%s; Src: %s, Msr: %s, Freq %.2eHz", StringS("Receive Hot"), srcPin.GetName(), msrPin.GetName(), FloatS(frequency));
            DlogBool &= pDatalogger->DLog(testID + 20000, srcPin, dlogVal, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, logComment, logNumDigits);


            rtnBool = GetPWLTaskLimits("ReceiveNFSys", frequency, limitTarget, limitLow, limitHigh, expTarget, lowTarget, highTarget);

            // reference ports RF25-RF32 have extra loss through PortExp bypass path, 
            // increase upper limit by nominal value
            if (PortExpInstalled && msrPin.GetSlotChannel() >= 25)
                limitHigh -= REDDRAGONBase::GetNominalExtraLossRefPortWithPortExp(frequency);

            plotNFsys.append("HighLimit", frequency, limitHigh);
            plotNFsys.append("LowLimit", frequency, limitLow);    
            if (using_sim)
                NFSysdB = limitTarget;
            testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 0, 0, (int)(frequency / 1e8));
            IO.Print(logComment, "\t%s; Src: %s, Msr: %s, Freq %.2eHz", StringS("NFSysdB"), srcPin.GetName(), msrPin.GetName(), FloatS(frequency));
            DlogBool &= pDatalogger->DLog(testID + 30000, srcPin, NFSysdB, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, logComment, logNumDigits);


            if (bShowPlots)
            {
                IO.Print(serieName, "Br %d, Mod %d, Pt %d", (IntS)msrBrick, (IntS)msrModule, (IntS)msrPort);
                plotNoiseOn.append(serieName, frequency,  10 * log10(LBHot[freqIndex] + 1.0e-21));
                plotNoiseOff.append(serieName, frequency, 10 * log10(LBCold[freqIndex] + 1.0e-21));
                plotYfactor.append(serieName, frequency, Yfactor);
                plotNFsys.append(serieName, frequency, NFSysdB);
                plotGBW.append(serieName, frequency, GainBw);
            }
            ///////////////////////////////////////////////////////////////
            //
            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();
            ++freqIndex;
        } //End of frequency loop

        if (bFrequencyGridEnable)
            pDatalogger->DLogTestMessage(0, "");

        ///////////////////////////////////////////////////////////////////////
        // Cleanup
        RF.DeleteSetup("Setup");
    } //End of pins loop
    if (bShowPlots)
    {
        plotNoiseOn.show("Receive_Noise_On", "Frequency", "dB");
        plotNoiseOff.show("Receive_Noise_Off", "Frequency", "dB");
        plotNFsys.show("Receive_NFsys", "Frequency", "dB");
    }

    REDDRAGON_TRACE("PortModuleNoiseCircuit::CheckNoiseReceive", "EXIT")
}

///////////////////////////////////////////////////////////////////////////////
// Port Module Noise Source  (Port Module Noise Source)
void PortModuleNoiseCircuit::CheckNoiseSource()
{
    REDDRAGON_TRACE("PortModuleNoiseCircuit::CheckNoiseSource", "ENTER")

    IntS logNumDigits = 4;
    pDatalogger->DLogTestTitle("REDDRAGONCheckPortModuleNoiseSource");
    BoolS rtnBool;

    PinM srcPin, msrPin;
    RF_BRICK srcBrick, msrBrick;
    RF_MODULE srcModule, msrModule;
    RF_PORT srcPort, msrPort;

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    ///////////////////////////////////////////////////////////////////////////////
    // Check Port Noise
    std::vector<double> frequencies;

    frequencies = linspace(frequencyGridStart, frequencyGridStop, frequencyGridStep);

    PlotXY plotNoiseOn, plotNoiseOff, plotYfactor, plotEnr, plotEnrMax, plotDSA, plotFsys;
    StringS serieName;
    for (auto const& pinPair : pinPairs(RF_SCALAR,isBrickSelected(1),isBrickSelected(2)))
    {
        ResetMuxesAndPorts();
        tie(msrPin, msrBrick, msrModule, msrPort, srcPin, srcBrick, srcModule, srcPort) = pinPair;
        RF.DefineSetup("Setup", srcPin, RF_SOURCE_NOISE);
        RF.DefineSetup("Setup", msrPin, RF_MEASURE);
        RF.ResolveSetup("Setup");
        RF.SelectSetup("Setup");


        if (!using_sim)
            RF.ConnectAutoCalLoadBoard(msrPin, srcPin, RF_AUTOCAL_THRU);

        FloatS dutGain = 1;
        FloatM1D noise(5, 0);
        FloatM1D noiseSim(5, 0);
        IntS averages = 16;
        double portDSA = 0;

        IntS freqIndex = 0;
        for (auto const& frequency : frequencies)
        {
            RF.SetSourceNoise(srcPin, frequency);
            RF.SetMeasureNoiseYFactor(msrPin, frequency, srcPin, averages);
            RF.Prepare();
            if (!using_sim)
               TIME.Wait(0.01); // device settling
            RF.StartMeasure(msrPin);
            RF.Wait(msrPin);
            RF.ReadNoise(msrPin, noise, noiseSim);

            double noiseOff = noise[SITE_1][3];
            double noiseOn = noise[SITE_1][4];

            if (ReddragonTrace)
                std::cout << "RD Noise Source Cal. Source Noise YFactor. Frequency: " << frequency << "\tCold Noise: " << noiseOff << "\tHot Noise: " <<  noiseOn  << endl;
            
            double FSys = receiveFsys[msrPin.GetName()][frequency];
            double LBLoss = GetLoadBoardLoss(srcPin, msrPin, frequency);
            double Fsys_wALB = LBLoss * FSys;
            double NFSysdB = 10 * log10(FSys);
            double Yfactor = noiseOn / (noiseOff + 1.0e-21);
            if (Yfactor==1)
                Yfactor = 10;
            double ENRSrcPort =  NFSysdB * (Yfactor - 1);
            double ENR = 10 * log10(ENRSrcPort + 1.0e-21);


            ///////////////////////////////////////////////////////////////
            // Logging
            FloatS limitTarget, limitLow, limitHigh;
            FloatS expTarget, lowTarget, highTarget;
            FloatS dlogVal;
            StringS limitsName;
            int testID;
            StringS logComment;

            rtnBool = GetPWLTaskLimits("SourceNoiseCold", frequency, limitTarget, limitLow, limitHigh, expTarget, lowTarget, highTarget);
            plotNoiseOff.append("HighLimit", frequency, limitHigh);
            plotNoiseOff.append("LowLimit", frequency, limitLow);      
            dlogVal = 10 * log10(noiseOff + 1.0e-21);
            if (using_sim)
                dlogVal = limitTarget;
            testID = GetDlogTestID(0, 0, 0, 0, 0, 0, 0, 0, (int)(frequency / 1e8));
            IO.Print(logComment, "\t%s; Src: %s, Msr: %s, Freq %.2eHz", StringS("Source Cold"), srcPin.GetName(), msrPin.GetName(), FloatS(frequency));
            DlogBool &= pDatalogger->DLog(testID + 50000, srcPin, dlogVal, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, logComment, logNumDigits);


            rtnBool = GetPWLTaskLimits("SourceNoiseHot", frequency, limitTarget, limitLow, limitHigh, expTarget, lowTarget, highTarget);
            plotNoiseOn.append("HighLimit", frequency, limitHigh);
            plotNoiseOn.append("LowLimit", frequency, limitLow);
            dlogVal = 10 * log10(noiseOn + 1.0e-21);
            if (using_sim)
                dlogVal = limitTarget;
            IO.Print(logComment, "\t%s; Src: %s, Msr: %s, Freq %.2eHz", StringS("Source Hot"), srcPin.GetName(), msrPin.GetName(), FloatS(frequency));
            DlogBool &= pDatalogger->DLog(testID + 60000, srcPin, dlogVal, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, logComment, logNumDigits);

            rtnBool = GetPWLTaskLimits("SourceENR", frequency, limitTarget, limitLow, limitHigh, expTarget, lowTarget, highTarget);
            plotEnr.append("HighLimit", frequency, limitHigh);
            plotEnr.append("LowLimit", frequency, limitLow);    
            if (using_sim)
                ENR = limitTarget;
            IO.Print(logComment, "\t%s; Src: %s, Msr: %s, Freq %.2eHz", StringS("Source ENR"), srcPin.GetName(), msrPin.GetName(), FloatS(frequency));
            DlogBool &= pDatalogger->DLog(testID + 70000, srcPin, ENR, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_NONE, logComment, logNumDigits);


            if (bShowPlots)
            {
                IO.Print(serieName, "Br %d, Mod %d, Pt %d", (IntS)msrBrick, (IntS)srcModule, (IntS)srcPort);
                plotNoiseOn.append(serieName, frequency, 10 * log10(noiseOn + 1.0e-21));
                plotNoiseOff.append(serieName, frequency, 10 * log10(noiseOff + 1.0e-21));
                plotYfactor.append(serieName, frequency, Yfactor);
                plotFsys.append(serieName, frequency, FSys);
                plotDSA.append(serieName, frequency, portDSA);
                plotEnr.append(serieName, frequency, ENR);
            }
            ++freqIndex;
        } //For FreqLoop

        if (bFrequencyGridEnable)
            pDatalogger->DLogTestMessage(0, "");

        ///////////////////////////////////////////////////////////////////////
        // Cleanup
        RF.DeleteSetup("Setup");
    } //End of pins loop

    if (bShowPlots)
    {
        plotNoiseOn.show("Source_Noise_On", "Frequency", "dB");
        plotNoiseOff.show("Source_Noise_Off", "Frequency", "dB");
        plotEnr.show("Source_ENR", "Frequency", "");
    }
    REDDRAGON_TRACE("PortModuleNoiseCircuit::CheckNoiseSource", "EXIT")
}



///////////////////////////////////////////////////////////////////////////////
//
UDSTASK_CLASS(PortModuleNoiseCircuit)
