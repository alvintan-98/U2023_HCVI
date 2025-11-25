
/*************************************************************************\
 * (c) Copyright 2020, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_AdcSampleRate.cpp
//
// Purpose: Test ADC measurement sample rate modes.
//
// History:
//          04/02/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD3x_Chk_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "genericDlog.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "../common/PD3x_DiagUtil.h"
#include "PD3x_AdcSampleRate.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


bool PD3x_AdcSampleRate::runtest(const utl_IPinML& iPins)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int pwrMode(0);
    double mvRangeVoltage(12.0);
    int verbose(0);
    int measSamples(1);
    double sampleRateHigh(1.0e-6);
    double sampleRateLow(10.0e-6);
    double tpFVSamplingRateHigh(0.0);
    double tpFVSamplingRateLow(0.0);
    double tpSampleRatePercentLimit(0.0);
    double tpSampleRateOffsetLimit(0.0);

    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("SampleRateHigh", sampleRateHigh);
    DiagSupportLib::GetCharParameter("SampleRateLow", sampleRateLow);
    DiagSupportLib::GetCharParameter("TpFVSamplingRateHigh", tpFVSamplingRateHigh);
    DiagSupportLib::GetCharParameter("TpFVSamplingRateLow", tpFVSamplingRateLow);
    DiagSupportLib::GetCharParameter("TpSampleRatePercentLimit", tpSampleRatePercentLimit);
    DiagSupportLib::GetCharParameter("TpSampleRateOffsetLimit", tpSampleRateOffsetLimit);


    double tpFVSRLowExpect(0.0);
    double tpFVSRLowLoLimit(0.0);
    double tpFVSRLowHiLimit(0.0);
    int tpFVSRLowDlogId(0);
    std::stringstream tpFVSRLowDlogMsg;

    double tpFVSRHighExpect(0.0);
    double tpFVSRHighLoLimit(0.0);
    double tpFVSRHighHiLimit(0.0);
    int tpFVSRHighDlogId(0);
    std::stringstream tpFVSRHighDlogMsg;

    bool modeHVRange = (pwrMode == 2) ? true : false;

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());


    std::vector<int> sampleRateHighChs;

    for (int chIdx = 0; chIdx < MAX_CHANNELS_PER_BOARD; ++chIdx) {
        int srhCh = (chIdx/4)%2;
        if (srhCh == 0)
            sampleRateHighChs.push_back(chIdx);
    }

    PinGroupFilter filtGrpSRHighChs(iPins, sampleRateHighChs);
    utl_IPinML iPinSRHighChs(filtGrpSRHighChs.PinMLGroup());
    PinML pinSRHighChs = UTL_GetPinMLFromPgid(iPinSRHighChs.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();


    //1. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);
    PD3xDcvUtil::setCalDacFV(iPins, 0.0, modeHVRange);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    //2. Close CDACHVOUT to CAL_FORCE switches on all four segments.
    PD3xDcvUtil::setCalSwitch(iPins, CDAC_CF_ALL, CONNECT);

    //3. Close EXT_FORCE on all PMUs channels.
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, PMU_CON_EF);

    //4. Close K_PMU and K_PMU for all channels.
    VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);

    //VI.StartMeasure() API call will overwrite DCV settings on the diags.
    //For that reason, the function is called once to force the channel into the chosen measure setting
    //so when the real measurement takes place it will not overwrite DCV settings.
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, CONNECT);

    //5. On all channels set ADC MV range +/-12.5V and sampling rate to Low (??? uS).
    VI.SetMeasureVRange(pins, mvRangeVoltage);
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureDelay(pins, sampleRateLow);

    //6. Open CDAC_HR switch.
    //7. FV 1V from the Cal DAC.
    PD3xDcvUtil::setCalDacFV(iPins, tpFVSamplingRateLow, modeHVRange);

    //8. MV on all channels and datalog.
    FloatM1D tpFVSRLowM1D(pins.GetNumPins(), 0.0);

    VI.ClearMeasurements(pins);//Clear measurement buffer/fifo 
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(pins, tpFVSRLowM1D, 0.0);

    char tpStrLow[80];
    sprintf(tpStrLow, "%g V", tpFVSamplingRateLow);
    tpFVSRLowDlogMsg << "Low Sample Rate @ " << tpStrLow;

    tpFVSRLowExpect = tpFVSamplingRateLow;
    tpFVSRLowLoLimit = tpFVSRLowExpect - (fabs(tpFVSamplingRateLow)*tpSampleRatePercentLimit + tpSampleRateOffsetLimit);
    tpFVSRLowHiLimit = tpFVSRLowExpect + (fabs(tpFVSamplingRateLow)*tpSampleRatePercentLimit + tpSampleRateOffsetLimit);
    tpFVSRLowDlogId = 10000;

    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter tpFVSRLowM1DIter(tpFVSRLowM1D, pinItr);

    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();

        double tpFVSRLow(*tpFVSRLowM1DIter);

        if(isSim)
            tpFVSRLow = tpFVSRLowExpect;

        status &= GenericDlog::DLog(
                /* testID   */ tpFVSRLowDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ tpFVSRLow,
                /* expected */ tpFVSRLowExpect,
                /* loLim    */ tpFVSRLowLoLimit,
                /* hiLim    */ tpFVSRLowHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ tpFVSRLowDlogMsg.str().c_str());
    }

    //9. On all channels, set ADC sampling rate to High (??? uS).
    VI.SetMeasureDelay(pinSRHighChs, FloatM(UTL_VOID), sampleRateHigh); //middle paramter set to void to use highs sample rate

    //10. FV 3V from the Cal DAC.
    PD3xDcvUtil::setCalDacFV(iPinSRHighChs, tpFVSamplingRateHigh, modeHVRange);

    //11. MV on all channels and datalog.
    FloatM1D tpFVSRHighM1D(pinSRHighChs.GetNumPins(), 0.0);

    VI.ClearMeasurements(pinSRHighChs);//Clear measurement buffer/fifo 
    VI.StartMeasure(pinSRHighChs, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(pinSRHighChs, tpFVSRHighM1D, 0.0);

    char tpStrHigh[80];
    sprintf(tpStrHigh, "%g V", tpFVSamplingRateHigh);
    tpFVSRHighDlogMsg << "High Sample Rate @ " << tpStrHigh;

    tpFVSRHighExpect = tpFVSamplingRateHigh;
    tpFVSRHighLoLimit = tpFVSRHighExpect - (fabs(tpFVSamplingRateHigh)*tpSampleRatePercentLimit + tpSampleRateOffsetLimit);
    tpFVSRHighHiLimit = tpFVSRHighExpect + (fabs(tpFVSamplingRateHigh)*tpSampleRatePercentLimit + tpSampleRateOffsetLimit);
    tpFVSRHighDlogId = 20000;

    utl_IRWFloatM1DIter tpFVSRHighM1DIter(tpFVSRHighM1D, pinItr);

    for (pinItr = iPinSRHighChs.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();

        double tpFVSRHigh(*tpFVSRHighM1DIter);

        if(isSim)
            tpFVSRHigh = tpFVSRHighExpect;

        status &= GenericDlog::DLog(
                /* testID   */ tpFVSRHighDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ tpFVSRHigh,
                /* expected */ tpFVSRHighExpect,
                /* loLim    */ tpFVSRHighLoLimit,
                /* hiLim    */ tpFVSRHighHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ tpFVSRHighDlogMsg.str().c_str());
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_AdcSampleRate::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_AdcSampleRate::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //12. Force 0V from the Cal DAC.
    PD3xDcvUtil::setCalDacFV(iPins, 0.0, false);

    //13. Open K_PMU and K_PMU, EXT_FORCE, CDACHVOUT to CAL_FORCE switches.
    //14. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);


}

