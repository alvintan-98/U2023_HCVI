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
#include "REDDRAGONCheckGeneratorToMux.h"
#include "REDDRAGONCheckTestIDRegistry.h"
#include "GNUplotSV.h"
#include "DcvDlogControl.h"
#include "DiagCommonSupport.h"
#include "GNUplotSV.h"
using namespace DCV;

////////////////////////////////////////////////////////////////////////////////
// char parameters
namespace
{
BoolS DlogBool;

FloatS refFrequency = 10e7;
FloatS generatorLevel = 0;

BoolS1D bEnableModule(4, false);
BoolS bEnableModule1 = true;
BoolS bEnableModule2 = true;
BoolS bEnableModule3 = true;

BoolS bShowPlots = false;
BoolS bEnableDebug = false;

} // namespace

namespace
{
////////////////////////////////////////////////////////////////////////////////
// Debug and verbose macros
#define dout if(bEnableDebug) cout

////////////////////////////////////////////////////////////////////////////////
//
FloatS ReadMuxMonitor(const UnsignedS& brick, const UnsignedS& module, const RFMuxMonitorS& monitor)
{
    FloatS power = -120;
    FloatS voltage = RFDIAG.ReadMuxMonitor(brick, module, monitor);
    if (voltage < 2.0)
        power = -voltage * 40 + 45;
    dout << "MUX_DETECTOR_" << (monitor + 1) << " : " << voltage << "V, " << power << " dBm" << endl;
    return power;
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

}

////////////////////////////////////////////////////////////////////////////////
// Hardware setup
void REDDRAGONCheckGeneratorToMux::TaskSetup()
{
    // Hardware setup should be done here.
    REDDRAGON_TRACE("REDDRAGONCheckGeneratorToMux::TaskSetup", "ENTER")
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckGeneratorToMux::TaskSetup", "EXIT");
        return;
    }

    RF.Initialize(RF_INITIALIZE_PARTIAL);
//    if (!using_sim)
//        TIME.Wait(3e-3);

    REDDRAGON_TRACE("REDDRAGONCheckGeneratorToMux::TaskSetup", "EXIT")
}

////////////////////////////////////////////////////////////////////////////////
// Cleanup hardware setup
void REDDRAGONCheckGeneratorToMux::TaskCleanup(bool /*is_reset*/)
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    REDDRAGON_TRACE("REDDRAGONCheckGeneratorToMux::TaskCleanup", "ENTER")

    RF.Initialize(RF_INITIALIZE_PARTIAL);
//    if (!using_sim)
//        TIME.Wait(3e-3);

    REDDRAGON_TRACE("REDDRAGONCheckGeneratorToMux::TaskCleanup", "EXIT")
}

////////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckGeneratorToMux::InitParams() // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONCheckGeneratorToMux::InitParams", "ENTER")

    AddCharParameter("Reference Frequency", "Reference Frequency", refFrequency);
    AddCharParameter("Generator Level", "Generator Level", generatorLevel);

    AddCharParameter("Enable MuxA Check", "Enable MuxA Check", bEnableModule1);
    AddCharParameter("Enable MuxB Check", "Enable MuxB Check", bEnableModule2);

    AddCharParameter("Enable LO Check", "Enable LO Check", bEnableModule3);
    AddCharParameter("Enable Plots", "Enable Plots", bShowPlots);
    AddCharParameter("Enable Debug", "Enable Debug", bEnableDebug);

    REDDRAGON_TRACE("REDDRAGONCheckGeneratorToMux::InitParams", "EXIT")
}

////////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckGeneratorToMux::UpdateCharParams() // Used to update Char parameters
{
    REDDRAGON_TRACE("REDDRAGONCheckGeneratorToMux::UpdateCharParams", "ENTER")

    GetCharParameter("Reference Frequency", refFrequency);
    GetCharParameter("Generator Level", generatorLevel);

    GetCharParameter("Enable MuxA Check", bEnableModule1);
    GetCharParameter("Enable MuxB Check", bEnableModule2);
    GetCharParameter("Enable LO Check", bEnableModule3);

    bEnableModule[1] = bEnableModule1;
    bEnableModule[2] = bEnableModule2;
    bEnableModule[3] = bEnableModule3;

    GetCharParameter("Enable Plots", bShowPlots);
    GetCharParameter("Enable Debug", bEnableDebug);

    REDDRAGON_TRACE("REDDRAGONCheckGeneratorToMux::UpdateCharParams", "EXIT")
}

void REDDRAGONCheckGeneratorToMux::DCVTaskExecute() // Used to execute a Task
{
    REDDRAGON_TRACE("REDDRAGONCheckGeneratorToMux::DCVTaskExecute", "ENTER")
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckGeneratorToMux::DCVTaskSetup", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Get Characterization Parameters
    UpdateCharParams();

    GeneratorToMux();
    if (bShowPlots)
        ShowPlots();
    REDDRAGON_TRACE("REDDRAGONCheckGeneratorToMux::DCVTaskExecute", "EXIT")
} // REDDRAGONCheckGeneratorToMux::DCVTaskExecute

///////////////////////////////////////////////////////////
//
void REDDRAGONCheckGeneratorToMux::GeneratorToMux()
{
    pDatalogger->DLogTestTitle("REDDRAGONCheckGeneratorToMux");

    struct PathInfo
    {
        StringS label;      // name
        RFMuxModeS mode;       // mux input A/B
        StringS modeStr;      // name
        RFMuxMonitorS monitor;    // Detector 1 0r 2
        StringS monitorStr;      // name
    };

    static vector<PathInfo> pathInfo =
    {
            // label,           mode,               modeStr,            monitor,                monitorStr
            { "J6 input", RF_MUX_INPUT_A, "RF_MUX_INPUT_A", RF_MUX_DETECTOR_1, "DET_1" },
            { "J8 input", RF_MUX_INPUT_B, "RF_MUX_INPUT_B", RF_MUX_DETECTOR_2, "DET_2" },
    };

    static map<int, StringS> muxName =
    {
            { 1, "MuxA" },
            { 2, "MuxB" },
            { 3, "LO" },
    };

    UnsignedS numbricks = RFDIAG.GetNumBricks(); 

    for (int brick = 1; brick <= 2; brick++)
    {                
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK) brick);
        if (slotNum < 0)
            continue;

        if(!isBrickSelected(brick))
            continue;

        PinM rfPin = GetGabPin(brick);                          
        
        // XY: When the brick is run, setmux on adjacent brick to avoid loading issue. 
        //     Otherwise LO generator level is off for the first measurement. Remove after this is root caused.
        if((numbricks == 2) && (brick == 1))
          RFDIAG.SetMux( RF_BRICK_3 - brick/* Adjacent brick */, (UnsignedS)3/* LO Mux */, RF_MUX_INPUT_A, (FloatS)0.0 /*Input DSA */, RF_PORT_1 /*Any module from adjacent brick*/, (FloatS)0.0 /* Output DSA */, false /* Gain */);

        for (int module = 1; module <= MAX_NUM_MUX_MODULES; module++)
        {
            // allow for selecting an individual module (skip non-selected module)
            if (!bEnableModule[module])
                continue;

            int testID = 10000 * brick + 1000 * module + 100 * numbricks;

            for (auto const & path : pathInfo)
            {

                UnsignedS generatorID = RFDIAG.GetGeneratorID(brick, module, path.mode);
                BoolS sourceIsPresent = RFDIAG.SetSourceMux(brick, module, refFrequency, generatorLevel, path.mode);

                if (!sourceIsPresent)
                {
                    continue;
                }

                ///////////////////////////////////////////////////////////////
                // First Measurement
                RFDIAG.SetMuxInput(brick, module, RF_MUX_ISOLATED);
                
                //SPR 186335 - Need to avoid going down to J7 - reflection causing bad readings in detector
                if (numbricks == 2 && path.mode == RF_MUX_INPUT_A && module == 1)  //Only an issue for Source Mux and Input A
                {
                    RFDIAG.FlipMuxSwitches(brick, module, RF_MUX_U12);  //Avoid J7 out
                    RFDIAG.FlipMuxSwitches(brick, module, RF_MUX_U16);  //Flip down, absorptive so 50 ohm term
                }
                
                double power = ReadMuxMonitor(brick, module, path.monitor);

                ////////////////////////////////////////////////////////
                // Datalog
                StringS limitName;
                FloatS expected;
                FloatS loLimit;
                FloatS hiLimit;
                StringS comment;

                StringS TesterConfig = (numbricks == 2) ? "Dual" : "Single";
                IO.Print(limitName, "%s_CONNECTION_%s_%s", muxName[module], path.label, TesterConfig);
                GetTaskLimits(limitName, expected, loLimit, hiLimit, expected, -INFINITY, -INFINITY);
                if (using_sim)
                {
                    power = expected;
                }

                IO.Print(comment, "\tCONNECTION %s, %s, Gen%i, Brick%i, Level %.2f dBm, Freq %.3f GHz", (StringS) muxName[module], path.label, generatorID, (UnsignedS) brick, generatorLevel, refFrequency / (FloatS) 1e9);
                TaskPass &= pDatalogger->DLog(testID++, rfPin, power, expected + generatorLevel, loLimit + generatorLevel, hiLimit + generatorLevel, DLOG_SCALE_NONE, DLOG_UNIT_DBM, comment, 2);

                ///////////////////////////////////////////////////////////////
                // Second Measurement
                FloatS offLevel = (module == RF_MODULE_3) ? minLOLevel : minGeneratorLevel;
                RFDIAG.SetSourceMux(brick, module, offGeneratorFrequency, offLevel, path.mode);
                RFDIAG.SetMuxInput(brick, module, RF_MUX_ISOLATED);
                power = ReadMuxMonitor(brick, module, path.monitor);

                ////////////////////////////////////////////////////////
                // Datalog
                IO.Print(limitName, "%s_NoConnection", muxName[module]);
                GetTaskLimits(limitName, expected, loLimit, hiLimit, expected, -INFINITY, -INFINITY);
                if (using_sim)
                {
                    power = expected;
                }
                IO.Print(comment, "\tNoConnection %s, %s, Gen%i, Brick%i, Level %.2f dBm, Freq %.3f GHz", (StringS) muxName[module], path.label, generatorID, (UnsignedS) brick, offLevel, offGeneratorFrequency / (FloatS) 1e9);
                TaskPass &= pDatalogger->DLog(testID++, rfPin, power, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, comment, 2);

            }
            RFDIAG.ResetMux(brick, module);
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGONCheckGeneratorToMux::ShowPlots()
{

    StringS MuxLabel[3] =
            { "MuxA", "MuxB", "LO" };

    if (1)
    {
        PlotXY plot;

        for (int brick = 1; brick <= 2; brick++)
        {
            IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK) brick);
            if (slotNum < 0)
                continue;

            if(!isBrickSelected(brick))
                continue;

            for (int module = 1; module <= MAX_NUM_MUX_MODULES; module++)
            {
                UnsignedS generatorID = RFDIAG.GetGeneratorID(brick, module, RF_MUX_INPUT_A);

                StringS serie;
                IO.Print(serie, "Gen%i, Br%i %s", (UnsignedS) generatorID, (UnsignedS) brick, MuxLabel[module - 1]);

                for (auto const & level : linspace(-30, 10, 2))
                {
                    BoolS sourceIsPresent = true;
                    if (module == RF_MODULE_3)
                        sourceIsPresent = RFDIAG.SetSourceMux(brick, module, refFrequency, min(15.0, max(-20.0, level)), RF_MUX_INPUT_A);
                    else
                        sourceIsPresent = RFDIAG.SetSourceMux(brick, module, refFrequency, min(25.0, max(-120.0, level)), RF_MUX_INPUT_A);

                    RFDIAG.SetMuxInput(brick, module, RF_MUX_ISOLATED);
                    if (sourceIsPresent)
                    {

                        double power = ReadMuxMonitor(brick, module, RF_MUX_DETECTOR_1);
                        plot.append(serie, level, power);
                    }
                }
                // set source to a very low power level
                RFDIAG.SetSourceMux(brick, module, offGeneratorFrequency, (module < 3 ? minGeneratorLevel : minLOLevel), RF_MUX_INPUT_A);
            }
        }
        plot.show("GEN_LEVEL_AT_DET", "DET dBm", "Gen dBm");
    }

    if (1)
    {
        PlotXY plot;

        for (int brick = 1; brick <= 2; brick++)
        {
            IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK) brick);
            if (slotNum < 0)
                continue;

            if(!isBrickSelected(brick))
                    continue;

            for (int module = 1; module <= MAX_NUM_MUX_MODULES; module++)
            {
                UnsignedS generatorID = RFDIAG.GetGeneratorID(brick, module, RF_MUX_INPUT_A);

                StringS serie;
                IO.Print(serie, "Gen%i, Br%i %s", (UnsignedS) generatorID, (UnsignedS) brick, MuxLabel[module - 1]);

                FloatS frequencyGridStart = 0.6e9;
                FloatS frequencyGridStop = RFDIAG.GetMaxSourceFrequency() < FloatS(8.5e9) ? RFDIAG.GetMaxSourceFrequency() : FloatS(8.5e9);
                FloatS frequencyGridStep = 0.1e9;

                for (auto const & frequency : linspace(0.1e9, 8.5e9, 0.5e9))
                {
                    BoolS sourceIsPresent = true;
                    sourceIsPresent = RFDIAG.SetSourceMux(brick, module, frequency, generatorLevel, RF_MUX_INPUT_A);
                    RFDIAG.SetMuxInput(brick, module, RF_MUX_ISOLATED);
                    if (sourceIsPresent)
                    {
                        double power = ReadMuxMonitor(brick, module, RF_MUX_DETECTOR_1);
                        plot.append(serie, frequency, power);
                    }
                }
                // set source to a very low power level
                RFDIAG.SetSourceMux(brick, module, offGeneratorFrequency, (module < 3 ? minGeneratorLevel : minLOLevel), RF_MUX_INPUT_A);
            }
        }
        plot.show("GEN_LEVEL_AT_DET_VS_FREQUENCY", "Gen Hz", "DET dBm");
    }
}

UDSTASK_CLASS(REDDRAGONCheckGeneratorToMux)

