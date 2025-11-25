/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_AmmeterCompensation.cpp
//
// Purpose:
//   Characterize HCVI Ammeter Compensation feature.
//   Measures rise time (e.g. 10%→90%) of a forced voltage step with
//   compensation Off then On, logs each rise time and the ratio (On/Off).
//
//////////////////////////////////////////////////////////////////////////

#include "HCVI_AmmeterCompensation.h"
#include "../common/HCVI_DiagUtil.h"
#include "genericDlog.h" 
#include "HCVI_CheckTestIdRegistry.h"                    // GenericDlog::
#include "instrument_generic/generic/Instrument.h"
#include "libdiags/DcvUtils/PlotUtils.h"
#include "UDSDiagSupport.h"                  // DiagSupportLib::
#include "vi/support/hcvi/config/hcviCalData.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include <iomanip>
#include <cmath>

using namespace UTL;
using namespace std;
using namespace DCV;
using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace DCVAPI;

// ---------------------------------------------------------------------------
LTXC::DCVAPI::DiagStatus HCVI_AmmeterCompensation::Execute(const utl_IPinML& iPins)
{
    PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed = true;
    int verbose = 0;
    int samples = 0;
    int selectBWRange = 0;
    double expected = 0.0;
    double hiLim = 0.0;
    double loLim = 0.0;
    double vRange = 0.0;
    double iRange = 0.0;
    double startForceV = 0.0;
    double stopForceV = 0.25;
    double startPer = 0.1;
    double stopPer = 0.9;
    const double simV = 0.25;
    const char* dataPath = "";
    std::string compState[2] = {"Off","On"};
    std::stringstream limitName;
    std::stringstream dlogMsg;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("VRange", vRange);
    DiagSupportLib::GetCharParameter("IRange", iRange);
    DiagSupportLib::GetCharParameter("StartForceV", startForceV);
    DiagSupportLib::GetCharParameter("StopForceV", stopForceV);
    DiagSupportLib::GetCharParameter("StartPer", startPer);
    DiagSupportLib::GetCharParameter("StopPer", stopPer);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);

    GenericDlog::useRegistry(HCVI_ck_Registry);
    GenericDlog::DLogTestTitle(DiagSupportAPI::GetExternalName());

    if (samples <= 0) samples = 4000; 
    VI.Initialize(viAPins);
    bool plotTimeDomain = false;
    DiagSupportLib::GetCharParameter("PlotTimeDomain", plotTimeDomain);
    int numOfPins = viAPins.GetNumPins();
    FloatS2D voltagePlotOff(numOfPins, samples); 
    FloatS2D voltagePlotOn(numOfPins, samples);  

    int totalPinIdx = 0;  
    
    for (int pin = 1; pin <= PHX_HCVI::NUM_CHANNELS_PER_BOARD_HCVI; ++pin) {
        PinML meaPins;
        utl_IPinML meaiPins;
        HCVI_DcvUtil::getOnePinPerSlot(viAiPins, meaPins, meaiPins, pin);
        if (meaPins.GetNumPins() == 0)
            continue; 

        // Connect calibration relays to establish the measurement path
        CalConnect::connectChanHsLsRelays(meaiPins, CalConnect::GND_COMM);
        CalConnect::connectChanHsLsRelays(meaiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
        CalConnect::connectChanHfLfRelays(meaiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
        const int numPins = meaPins.GetNumPins();

        // Waveform capture buffer: rows = pins, columns = samples
        FloatM2D measureV(numPins, samples, 0.0);

        // Instrument baseline configuration
        VI.SetBandwidth(meaPins, selectBWRange);          
        VI.SetMeasureVRange(meaPins, vRange);             
        VI.SetClampsI(meaPins, HCVI_DcvUtil::r5uA, -HCVI_DcvUtil::r5uA);
        VI.SetMeasureIRange(meaPins, iRange);            
        VI.SetClampsI(meaPins, iRange, -iRange);         

        FloatM1D riseOff(numPins, 0.0);
        FloatM1D riseOn (numPins, 0.0);
        FloatM1D ratio  (numPins, 0.0);

        // Two measurement passes: ammeter compensation disabled then enabled
        for (int setUp = 0; setUp < 2; ++setUp) {
            if(setUp == 0)
                VI.SetAmmeterCompensation(meaPins, false); // Ammeter Compensation Off
            else
                VI.SetAmmeterCompensation(meaPins, true); // Ammeter Compensation On
            VI.ForceV(meaPins, startForceV, vRange);
            VI.SetMeasureVRange(meaPins, vRange); 
            VI.Gate(meaPins, VI_GATE_ON);         
            VI.ClearMeasurements(meaPins);
            VI.StartMeasure(meaPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, vRange, samples, UTL_VOID, 1); 
            // Short settle before step
            Cosmos::MicroSecDelay::wait(500);

            VI.ForceV(meaPins, stopForceV, vRange);
            VI.ReadMeasureSamples(meaPins, measureV, simV);
            VI.ForceV(meaPins, 0.0, vRange);
            VI.Gate(meaPins, VI_GATE_OFF_LOZ);

            // Store plot data 
            if (plotTimeDomain) {
                for(int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
                    if (setUp == 0) 
                        voltagePlotOff[totalPinIdx + pinIdx] = measureV[SITE_1][pinIdx];
                    else 
                        voltagePlotOn[totalPinIdx + pinIdx] = measureV[SITE_1][pinIdx];
                }
            }

            // Process each captured pin waveform to extract rise time
            int localIdx = 0;
            for (utl_IPinMLIter itr = meaiPins.Begin(); !itr.End(); ++itr, ++localIdx) {
                const int slot = itr->GetBoardSlot();          
                const int chan = itr->GetBoardChannel();       

                RWFloatS1DIter sampItr = measureV[SITE_1][localIdx].Begin();
                double prev = *sampItr; // Previous sample value
                ++sampItr;

                // Compute absolute thresholds based on configured percentages
                const double p10 = startForceV + (stopForceV - startForceV) * startPer;
                const double p90 = startForceV + (stopForceV - startForceV) * stopPer;

                int t10 = 0;     
                int t90 = 0;     
                bool t10Set = false;
                bool t90Set = false;
                int sampleCount = 1;

                for (; !sampItr.End(); ++sampItr, ++sampleCount) {
                    double val = *sampItr;
                    // Detect 10% threshold (rising edge crossing)
                    if (!t10Set && (val >= p10) && (prev < p10)) {
                        t10 = sampleCount;
                        t10Set = true;
                        if (verbose)
                            std::cout << "Start (" << startPer * 100 << "%) at sample: "
                                      << t10 << " value:" << measureV[SITE_1][localIdx][t10] << std::endl;
                    }
                    // Detect 90% threshold
                    if (!t90Set && (val >= p90) && (prev < p90)) {
                        t90 = sampleCount;
                        t90Set = true;
                        if (verbose)
                            std::cout << "Stop  (" << stopPer * 100 << "%) at sample: "
                                      << t90 << " value:" << measureV[SITE_1][localIdx][t90] << std::endl;
                    }
                    prev = val;
                }

                if (t90 == t10) ++t90;

                // Convert sample delta to time (sampling rate assumed 2 MHz)
                const double samplingRateHz = 2e6;
                const double tDelta = (t90 - t10) / samplingRateHz;

                // Store rise time in its respective state array
                if (setUp == 0)
                    riseOff[SITE_1][localIdx] = tDelta;
                else
                    riseOn[SITE_1][localIdx] = tDelta;

                limitName.str("");
                limitName << "SRV_" << (selectBWRange * 0.001) << "kHz_" << compState[setUp];
                expected = loLim = hiLim = 0.0;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLim, hiLim, 0.0, 0.0, 0.0);
                double loggedValue = tDelta;
                if (HCVI_DcvUtil::isSim())
                    loggedValue = expected; 

                int dlogId = 1000 * (setUp + 1); // 1000 (Off), 2000 (On)
                dlogMsg.str("");
                dlogMsg << "BW: " << (selectBWRange * 0.001) << "kHz Rise Time / Ammeter Compensation: " << compState[setUp];

                // Log rise time result
                testPassed &= GenericDlog::DLog(
                    dlogId,
                    slot,
                    chan,
                    loggedValue,
                    expected,
                    loLim,
                    hiLim,
                    DLOG_SCALE_AUTO,
                    DLOG_UNIT_SEC,
                    dlogMsg.str().c_str(),
                    DCV::DlogDefaultPrecision,
                    STDF_RATIO_LINEAR);
            }
        } // end for setUp

        // Calculate ratio for this pin group
        ratio = riseOn / riseOff;

        expected = loLim = hiLim = 0.0;
        DiagSupportLib::GetTaskLimits("Ratio", expected, loLim, hiLim, 0.0, 0.0, 0.0);

        if (HCVI_DcvUtil::isSim())
            ratio[SITE_1] = expected;

        // Group logging of ratio across all pins
        testPassed &= HCVI_DcvUtil::DLog(
            10000,
            meaiPins,
            ratio[SITE_1],
            expected,
            loLim,
            hiLim,
            DLOG_SCALE_AUTO,
            DLOG_UNIT_NONE,
            "Ratio (On/Off)",
            DCV::DlogDefaultPrecision,
            STDF_RATIO_LINEAR);

        // Disconnect calibration relays to restore default routing
        CalConnect::disconnectChanHsLsRelays(meaiPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
        CalConnect::disconnectChanHfLfRelays(meaiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);

        totalPinIdx += numPins;
    } // end channel loop

    // Generate plots with ALL channels
    if (plotTimeDomain && numOfPins > 0) {
        std::vector<std::string> names;
        int pinIdx = 0;
        for (int pin = 1; pin <= PHX_HCVI::NUM_CHANNELS_PER_BOARD_HCVI; ++pin) {
            PinML tempPins;
            utl_IPinML tempIPins;
            HCVI_DcvUtil::getOnePinPerSlot(viAiPins, tempPins, tempIPins, pin);
            
            for(utl_IPinMLIter pinItr = tempIPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                std::string chanNum = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                names.push_back(chanNum);
            }
        }

        // Plot for both compensation states
        for (int setUp = 0; setUp < 2; ++setUp) {
            std::ostringstream title;
            title << "Bandwidth: " << (selectBWRange * 0.001) << "kHz" << " Ammeter Compensation: " << compState[setUp];

            std::ostringstream path;
            path << dataPath << "/SR_BW_Voltage_Compensation_" << compState[setUp] << "_" << (selectBWRange * 0.001) << "kHz.csv";
            std::string xlabel = "Sample";
            std::string ylabel = "Measure Voltage (V)";
            
            FloatS2D& plotData = (setUp == 0) ? voltagePlotOff : voltagePlotOn;

            DCV::DcvPlotUtils::plotData(
                title.str(),
                xlabel,
                ylabel,
                names,
                plotData,
                path.str()
            );
        }
    }
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return testPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL;
}

void HCVI_AmmeterCompensation::TaskCleanup(const utl_IPinML& iPins)
{
    PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.SetAmmeterCompensation(viAPins, false);
}
// ---------------------------------------------------------------------------