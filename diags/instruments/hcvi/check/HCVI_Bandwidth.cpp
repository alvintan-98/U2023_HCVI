/**************************************************************************
 * (c) Copyright 2025-2025, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_Bandwidth.h
//
// Purpose: Tests all the supported HCVI bandwidth selections.
//
//////////////////////////////////////////////////////////////////////////

#include "HCVI_Bandwidth.h"
#include "../common/HCVI_DiagUtil.h"
#include "cosmlib/numeric/EngValue.h"
#include "genericDlog.h" // for GenericDlog::
#include "HCVI_CheckTestIdRegistry.h"
#include "libdiags/DcvUtils/PlotUtils.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UDSDiagSupport.h" // DiagSupportLib::GetTaskParameter
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include <iomanip>
#include <cmath>

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace UTL;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::Core;

HCVI_Bandwidth::BandwidthResult HCVI_Bandwidth::calculateBandwidth(
    UTL::FloatM1D& measurements,
    double startVoltage,
    double endVoltage, 
    double startPercent,
    double stopPercent,
    double samplingRate,
    bool connectRload,
    double loadRes,
    int verbose)
{
    BandwidthResult result = {0.0, 0, 0, 0.0, 0.0, false};
    
    // Calculate threshold voltages
    double p10Percent = startVoltage + (endVoltage - startVoltage) * startPercent;
    double p90Percent = startVoltage + (endVoltage - startVoltage) * stopPercent;

    // Find transition points
    RWFloatS1DIter meaItr = measurements[SITE_1].Begin();
    double prevVal = *meaItr;
    ++meaItr;

    int itrCount = 1;
    bool p10Found = false, p90Found = false;

    for (; !meaItr.End(); ++meaItr, ++itrCount)
    {
        double currentVal = *meaItr;

        if (!p10Found && (currentVal > p10Percent) && (prevVal <= p10Percent))
        {
            result.t10Point = itrCount;
            p10Found = true;
            if (verbose)
            {
                std::cout << "Start (" << startPercent * 100 << "%) at sample: "
                         << result.t10Point << " voltage: " << measurements[SITE_1][result.t10Point] << std::endl;
            }
        }
        if (!p90Found && (currentVal > p90Percent) && (prevVal <= p90Percent))
        {
            result.t90Point = itrCount;
            p90Found = true;
            if (verbose)
            {
                std::cout << "Stop (" << stopPercent * 100 << "%) at sample: "
                         << result.t90Point << " voltage: " << measurements[SITE_1][result.t90Point] << std::endl;
            }
            break;
        }
        prevVal = currentVal;
    }

    // Ensure valid transition points
    if (result.t90Point <= result.t10Point)
    {
        result.t90Point = result.t10Point + 1;
    }

    // Calculate bandwidth from time constant
    double timeToCaptOneSample = 1.0 / samplingRate;
    result.tDelta = timeToCaptOneSample * (result.t90Point - result.t10Point);
    double logRatio = std::log(stopPercent / startPercent);
    
    if (std::abs(logRatio) < 1e-12)
    {
        if (verbose)
            std::cout << "Warning: Invalid percentage range\n";
        return result; // success remains false
    }
    
    result.vTau = result.tDelta / logRatio;
    result.bandwidth = 1.0 / (2.0 * M_PI * result.vTau);

    if (verbose > 0)
    {
        std::cout << "\n\tVoltage at 90%: " << measurements[SITE_1][result.t90Point] << std::endl;
        std::cout << "\tVoltage at 10%: " << measurements[SITE_1][result.t10Point] << std::endl;
        std::cout << "\ttDelta: " << result.tDelta << std::endl;
        std::cout << "\tvTau: " << result.vTau << std::endl;
        std::cout << "\tCalculated BW: " << result.bandwidth << " Hz" << std::endl;
    }

    // Apply gain correction for load resistor
    if (connectRload)
    {
        double senseRes = 100.99;
        double bandwidthBasedGain = (loadRes + senseRes) / loadRes;
        result.bandwidth *= bandwidthBasedGain;
        if (verbose)
        {
            std::cout << "\tSense resistor: " << senseRes << " ohms" << std::endl;
            std::cout << "\tGain correction: " << bandwidthBasedGain << std::endl;
            std::cout << "\tCorrected BW: " << result.bandwidth << " Hz" << std::endl;
        }
    }

    result.success = true;
    return result;
}

bool HCVI_Bandwidth::BandwidthFvMode(const utl_IPinML& iPins)
{
    PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    double iRange = HCVI_DcvUtil::r5mA;
    double fvRange = HCVI_DcvUtil::r2p5V;
    double mvRange = HCVI_DcvUtil::r1V;
    // FV Mode                5kHz  10kHz 20kHz 40kHz 80kHz 160kHz
    double rLoadSelectFV[6] = {0, 0, 0, 100, 100, 100};
    const double simV = 0.25; // Simulation data
    bool testPassed = true;

    int verbose = 0;
    int selectBWRange = 0;
    double pForceV = 0.250;
    double nForceV = -0.250;
    double startPer = 0.1;
    double stopPer = 0.9;
    int samples = 0;
    bool doPlots = false;
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("PlotData", doPlots);
    DiagSupportLib::GetCharParameter("FV_pForceV", pForceV);
    DiagSupportLib::GetCharParameter("FV_nForceV", nForceV);

    // For Plots
    int numOfPins = viAPins.GetNumPins();
    FloatS2D voltagePlot(numOfPins, samples);
    FloatS2D currentPlot(numOfPins, samples);

    VI.Initialize(viAPins);
    VI.SetClampsI(viAPins, iRange, -iRange);
    VI.SetMeasureIRange(viAPins, iRange);
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#endif
    // There are 6 BW range, 5kHz, 10Hz, 20kHz, 40kHz, 80kHz, 160kHz
    for (int bwIdx = 0; bwIdx < 6; ++bwIdx)
    {
        if (viAiPins.GetNumPins() == 0)
            continue;
        if ((selectBWRange != 0) && (HCVI_DcvUtil::BWRanges[bwIdx] != selectBWRange))
            continue;
        int setBW = HCVI_DcvUtil::BWRanges[bwIdx]; // Start from 5kHz
        // Configure load resistor and measurement range
        double loadRes = rLoadSelectFV[bwIdx];
        bool connectRload = (loadRes > 0);

        VI.SetClampsV(viAPins, 1.25, -1.25);
        // Test each channel
        int totalPinIdx = 0;
        for (int pin = 1; pin < PHX_HCVI::NUM_CHANNELS_PER_BOARD_HCVI + 1; ++pin)
        {
            PinML testPin;
            utl_IPinML testiPin;
            HCVI_DcvUtil::getOnePinPerSlot(viAiPins, testPin, testiPin, pin);
            if (testPin.GetNumPins() == 0)
                continue;
            // Connect load resistor if needed
            if (connectRload)
            {
                CalConnect::connectBoardGndCalRelay(testiPin);
                CalConnect::connectChanHsLsRelays(testiPin, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
                CalConnect::connectChanHfLfRelays(testiPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
                CalConnect::connectBoardCalResistor(testiPin, loadRes);
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
            }
            // Configure instrument settings
            VI.SetMeasureVRange(testPin, mvRange);
            VI.SetBandwidth(testPin, setBW);
            VI.SetMeasureIRange(testPin, HCVI_DcvUtil::r5mA);
            if (verbose > 0) std::cout << "Setting bandwidth for pin: " << testPin << " to " << setBW << "Hz before Force and Gate On" << std::endl;
            VI.Force(testPin, VI_FORCE_V, nForceV, fvRange, HCVI_DcvUtil::r5mA);
            VI.Gate(testPin, VI_GATE_ON);
            VI.SetMeasureVRange(testPin, mvRange);
            VI.ClearMeasurements(testPin);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS delay
            if (verbose > 0) std::cout << "Starting measurement for pin: " << testPin << std::endl;
            VI.StartMeasure(testPin, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, mvRange, samples, UTL_VOID, UTL_VOID);
            VI.ForceV(testPin, pForceV, fvRange);

            // Read measurement data
            int numPins = testPin.GetNumPins();
            FloatM2D capVIResult(numPins, samples * 2); // voltage and current
            VI.ReadMeasureSamples(testPin, capVIResult, simV);

            // Process each pin's data
            int pinIdx = 0;
            for (utl_IPinMLIter pinItr = testiPin.Begin(); !pinItr.End(); ++pinItr, ++pinIdx)
            {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                // Extract voltage and current measurements
                FloatM1D meaVResult(samples);
                FloatM1D meaIResult(samples);
                VP.Pick(capVIResult[pinIdx], 0, 2, meaVResult, 0, 1, samples);
                VP.Pick(capVIResult[pinIdx], 1, 2, meaIResult, 0, 1, samples);

                if (doPlots) {
                    voltagePlot[totalPinIdx] = meaVResult[SITE_1];
                    currentPlot[totalPinIdx] = meaIResult[SITE_1];
                }

                // Use helper function for bandwidth calculation
                BandwidthResult bwResult = calculateBandwidth(
                    meaVResult,
                    nForceV,        // start voltage
                    pForceV,        // end voltage  
                    startPer,       // start percentage (0.1)
                    stopPer,        // stop percentage (0.9)
                    2e6,            // sampling rate
                    connectRload,   // load resistor connected
                    loadRes,        // load resistance value
                    verbose         // verbosity level
                );          

                double vBw = bwResult.bandwidth;

                double expected = 0.0;
                double loLim = 0.0;
                double hiLim = 0.0;
                // Get expected value and limits from task limits
                std::stringstream limitName;
                limitName << "FV_BW_" << setBW * 0.001 << "kHz";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLim, hiLim, 0.0, 0.0, 0.0);

                // Get tolerance
                double tolerance = 0.0;
                DiagSupportLib::GetTaskLimits("Tolerance", tolerance, loLim, hiLim, 0.0, 0.0, 0.0);
                loLim = expected * (1.0 - tolerance);
                hiLim = expected * (1.0 + tolerance);

                // Use simulation value if in simulation mode
                if (HCVI_DcvUtil::isSim())
                    vBw = expected;

                // Log result
                std::stringstream DlogMsg;
                int dlogId = (bwIdx * 100) + 10000; // FV test IDs
                DlogMsg << "FV BW: " << setBW * 0.001 << "kHz ";
                if (connectRload){
                    DlogMsg << "Load Resistor: " << loadRes << " ohms ";}
                DlogMsg << "Bandwidth";

                testPassed &= GenericDlog::DLog(
                    dlogId,
                    slot,
                    chan,
                    vBw,
                    expected,
                    loLim,
                    hiLim,
                    DCV::DLOG_SCALE_KILO,
                    DCV::DLOG_UNIT_HZ,
                    DlogMsg.str().c_str(),
                    DCV::DlogDefaultPrecision,
                    DCV::STDF_RATIO_LINEAR);

                totalPinIdx++;
            } // 1 pin iter
            // Cleanup for this pin
            VI.ForceV(testPin, 0.0);
            VI.Gate(testPin, VI_GATE_OFF_LOZ);
            VI.SetClampsV(testPin, 1.25, -1.25);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS delay
            if (connectRload)
            {
                CalConnect::connectChanHsLsRelays(testiPin, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
                CalConnect::disconnectBoardCalResistor(testiPin, loadRes);
                CalConnect::disconnectChanHfLfRelays(testiPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::HS_CAL | CalConnect::LS_CAL);
            }
        } // 1 pin per slot iter

        // Plot the data
        if (doPlots)
        {
            std::vector<std::string> names;
            for (Core::RsrcItemIter rItr(viAiPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr)
            {
                int slot = rItr.getSlotId();
                int chan = rsrcItem2RelativeChannel(rItr.getResourceItem()) + 1;
                std::string chanNum = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                names.push_back(chanNum);
            }

            std::ostringstream title;
            title << "Bandwidth FV Mode " << setBW << "Hz";
            std::ostringstream path;
            path << "/tmp/FV_Bw_" << setBW << "_voltage_data.csv";
            std::string xlabel = "Samples";
            std::string ylabel = "Voltage (V)";
            DCV::DcvPlotUtils::plotData(title.str(), xlabel, ylabel, names, voltagePlot, path.str());
        } // doPlots

        } // bw loop
    return testPassed;
}

bool HCVI_Bandwidth::BandwidthFiMode(const utl_IPinML &iPins)
{
    PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    double iRange = HCVI_DcvUtil::r5mA;
    double mvRange = HCVI_DcvUtil::r1V;
    // FI Mode                5kHz  10kHz 20kHz 40kHz 80kHz 160kHz 320kHz 640kHz
    double rLoadSelect[8] = { 100,  100,  1000, 1000, 1000, 10000, 10000, 10000 };
    double vRangeSelect[8] ={ 1.25, 1.25, 1.25, 1.25, 1.25, 10,    10,    10 };
    const double simV = 0.25; // Simulation data
    bool testPassed = true;

    int verbose = 0;
    int selectBWRange = 0;
    double pForceI = 0.005;
    double nForceI = -0.005;
    double startPer = 0.1;
    double stopPer = 0.9;
    int samples = 0;
    bool doPlots = false;
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("PlotData", doPlots);
    DiagSupportLib::GetCharParameter("FI_pForceI", pForceI);
    DiagSupportLib::GetCharParameter("FI_nForceI", nForceI);

    // For Plots
    int numOfPins = viAPins.GetNumPins();
    FloatS2D voltagePlot(numOfPins, samples);
    FloatS2D currentPlot(numOfPins, samples);

    VI.Initialize(viAPins);
    VI.SetClampsI(viAPins, iRange, -iRange);
    VI.SetMeasureIRange(viAPins, iRange);
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#endif
    // There are 6 BW range, 5kHz, 10Hz, 20kHz, 40kHz, 80kHz, 160kHz, 320kHz, 640kHz
    for (int bwIdx = 0; bwIdx < 8; ++bwIdx)
    {
        if (viAiPins.GetNumPins() == 0)
            continue;
        if ((selectBWRange != 0) && (HCVI_DcvUtil::BWRanges[bwIdx] != selectBWRange))
            continue;
        int setBW = HCVI_DcvUtil::BWRanges[bwIdx]; // Start from 5kHz
        // Configure load resistor and measurement range
        double loadRes = rLoadSelect[bwIdx];
        bool connectRload = true; // Always connect load resistor in FI mode
        mvRange = vRangeSelect[bwIdx]; // Set voltage range based on BW

        VI.SetClampsV(viAPins, 1.25, -1.25);
        // Test each channel
        int totalPinIdx = 0;
        for (int pin = 1; pin < PHX_HCVI::NUM_CHANNELS_PER_BOARD_HCVI + 1; ++pin)
        {
            PinML testPin;
            utl_IPinML testiPin;
            HCVI_DcvUtil::getOnePinPerSlot(viAiPins, testPin, testiPin, pin);
            if (testPin.GetNumPins() == 0)
                continue;
            // Connect load resistor if needed
            if (connectRload)
            {
                CalConnect::connectBoardGndCalRelay(testiPin);
                CalConnect::connectChanHsLsRelays(testiPin, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
                CalConnect::connectChanHfLfRelays(testiPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
                CalConnect::connectBoardCalResistor(testiPin, loadRes);
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
            }
            // Configure instrument settings
            VI.SetMeasureVRange(testPin, mvRange);
            VI.SetBandwidth(testPin, setBW);
            VI.SetClampsV(testPin, mvRange, -mvRange);
            VI.Force(testPin, VI_FORCE_I, nForceI, iRange, HCVI_DcvUtil::r5mA);
            VI.Gate(testPin, VI_GATE_ON);
            VI.SetMeasureVRange(testPin, mvRange);
            VI.ClearMeasurements(testPin);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS delay
            VI.StartMeasure(testPin, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, mvRange, samples, UTL_VOID, UTL_VOID);
            VI.ForceI(testPin, pForceI, iRange);

            // Read measurement data
            int numPins = testPin.GetNumPins();
            FloatM2D capVIResult(numPins, samples * 2); // voltage and current
            VI.ReadMeasureSamples(testPin, capVIResult, simV);

            // Process each pin's data
            int pinIdx = 0;
            for (utl_IPinMLIter pinItr = testiPin.Begin(); !pinItr.End(); ++pinItr, ++pinIdx)
            {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                // Extract voltage and current measurements
                FloatM1D meaVResult(samples);
                FloatM1D meaIResult(samples);
                VP.Pick(capVIResult[pinIdx], 0, 2, meaVResult, 0, 1, samples);
                VP.Pick(capVIResult[pinIdx], 1, 2, meaIResult, 0, 1, samples);

                if (doPlots) {
                    voltagePlot[totalPinIdx] = meaVResult[SITE_1];
                    currentPlot[totalPinIdx] = meaIResult[SITE_1];
                }

                // Use helper function for bandwidth calculation
                BandwidthResult bwResult = calculateBandwidth(
                    meaIResult,
                    nForceI,        // start voltage
                    pForceI,        // end voltage  
                    startPer,       // start percentage (0.1)
                    stopPer,        // stop percentage (0.9)
                    2e6,            // sampling rate
                    connectRload,   // load resistor connected
                    loadRes,        // load resistance value
                    verbose         // verbosity level
                );          

                double iBw = bwResult.bandwidth;

                double expected = 0.0;
                double loLim = 0.0;
                double hiLim = 0.0;
                // Get expected value and limits from task limits
                std::stringstream limitName;
                limitName << "FI_BW_" << setBW * 0.001 << "kHz";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLim, hiLim, 0.0, 0.0, 0.0);

                // Get tolerance
                double tolerance = 0.0;
                DiagSupportLib::GetTaskLimits("Tolerance", tolerance, loLim, hiLim, 0.0, 0.0, 0.0);
                loLim = expected * (1.0 - tolerance);
                hiLim = expected * (1.0 + tolerance);

                // Use simulation value if in simulation mode
                if (HCVI_DcvUtil::isSim())
                    iBw = expected;

                // Log result
                std::stringstream DlogMsg;
                int dlogId = (bwIdx * 100) + 20000; // FI test IDs
                DlogMsg << "FI BW: " << setBW * 0.001 << "kHz ";
                if (connectRload){
                    DlogMsg << "Load Resistor: " << loadRes << " ohms ";}
                DlogMsg << "Bandwidth";

                testPassed &= GenericDlog::DLog(
                    dlogId,
                    slot,
                    chan,
                    iBw,
                    expected,
                    loLim,
                    hiLim,
                    DCV::DLOG_SCALE_KILO,
                    DCV::DLOG_UNIT_HZ,
                    DlogMsg.str().c_str(),
                    DCV::DlogDefaultPrecision,
                    DCV::STDF_RATIO_LINEAR);

                totalPinIdx++;
            } // 1 pin iter
            // Cleanup for this pin
            VI.ForceI(testPin, 0.0, iRange);
            VI.Gate(testPin, VI_GATE_OFF_LOZ);
            VI.SetClampsV(testPin, 1.25, -1.25);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS delay
            if (connectRload)
            {
                CalConnect::connectChanHsLsRelays(testiPin, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
                CalConnect::disconnectBoardCalResistor(testiPin, loadRes);
                CalConnect::disconnectChanHfLfRelays(testiPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::HS_CAL | CalConnect::LS_CAL);
            }
        } // 1 pin per slot iter

        // Plot the data
        if (doPlots)
        {
            std::vector<std::string> names;
            for (Core::RsrcItemIter rItr(viAiPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr)
            {
                int slot = rItr.getSlotId();
                int chan = rsrcItem2RelativeChannel(rItr.getResourceItem()) + 1;
                std::string chanNum = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                names.push_back(chanNum);
            }

            std::ostringstream title;
            title << "Bandwidth FI Mode " << setBW << "Hz";
            std::ostringstream path;
            path << "/tmp/FI_Bw_" << setBW << "_current_data.csv";
            std::string xlabel = "Samples";
            std::string ylabel = "Current (I)";
            DCV::DcvPlotUtils::plotData(title.str(), xlabel, ylabel, names, voltagePlot, path.str());
        } // doPlots

        } // bw loop
    return testPassed;
}

LTXC::DCVAPI::DiagStatus HCVI_Bandwidth::Execute(const utl_IPinML& iPins)
{
    bool runFi(true);
    bool runFv(true);
    bool testPassed(true);
    
    DCV::GenericDlog::useRegistry(HCVI_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("UseSetupFI", runFi);
    DiagSupportLib::GetCharParameter("UseSetupFV", runFv);

    if (runFv) {
        DCV::GenericDlog::DLogSubtitle("Bandwidth FV Mode");
        testPassed &= BandwidthFvMode(iPins);
    }
    if (runFi) {
        DCV::GenericDlog::DLogSubtitle("Bandwidth FI Mode");
        testPassed &= BandwidthFiMode(iPins);
    }
    
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
