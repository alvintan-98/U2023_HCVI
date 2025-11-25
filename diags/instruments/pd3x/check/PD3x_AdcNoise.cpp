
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
// Module: PD3x_AdcNoise.cpp
//
// Purpose: Check the ADCs noise characteristics.
//
// History:
//          03/24/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD3x_Chk_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "genericDlog.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "../common/PD3x_DiagUtil.h"
#include "PD3x_AdcNoise.h"
#include "include/DcvSync.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


bool PD3x_AdcNoise::runtest(const utl_IPinML& iPins)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int pwrMode(0);
    int verbose(0);
    bool measWithSyncTrig(true);
    int measSamples(1);
    double measDelay(5.0e-6);
    double mvRangeA(0.0);
    double mvRangeB(0.0);
    double refFV(0.0);
    int numMVRanges(2);
    bool modeHVRange(false);

    double noiseMeanExpect(0.0);
    double noiseMeanLoLimit(0.0);
    double noiseMeanHiLimit(0.0);
    int noiseMeanDlogId(10000);

    double noisePkPkExpect(0.0);
    double noisePkPkLoLimit(0.0);
    double noisePkPkHiLimit(0.0);
    int noisePkPkDlogId(20000);

    double noiseRMSExpect(0.0);
    double noiseRMSLoLimit(0.0);
    double noiseRMSHiLimit(0.0);
    int noiseRMSDlogId(30000);


    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MeasWithSyncTrig", measWithSyncTrig);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("MVRangeA", mvRangeA);
    DiagSupportLib::GetCharParameter("MVRangeB", mvRangeB);
    DiagSupportLib::GetCharParameter("RefFV", refFV);

    modeHVRange = (pwrMode == 2) ? true : false;
    syncLine = 0;

    std::vector<double> testMVRanges;

    testMVRanges.push_back(mvRangeA);
    testMVRanges.push_back(mvRangeB);


    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    //1. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalDacFV(iPins, 0.0, modeHVRange);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    // Since the VI driver sets the FVMI operating mode by default, the firmware will manipuate or
    // disconnect K_PMU when it switches from MI to MV due to the connect state #4 (K_PMU open) for
    // FNMV. To work around the firmware, we need to call VI.StartMeasure to set MV and then
    // connect K_PMU for the special CalDac connection. When we call VI.StartMeasure to actually
    // do the measurement, firmware will not disconnect the K_PMU.
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

    //2. Close CDACHVOUT to CAL_FORCE switches on all four segments.
    PD3xDcvUtil::setCalSwitch(iPins, CDAC_CF_ALL, CONNECT);

    //3. Close EXT_FORCE on all PMU channels.
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, PMU_CON_EF);

    for (int mvRangeIdx = 0; mvRangeIdx < numMVRanges; ++mvRangeIdx) {

        if (testMVRanges[mvRangeIdx] < -15.0)
            continue;

        char refFVStr[80];
        sprintf(refFVStr, "%g V", refFV);
        std::string baseNoiseDlogMsg("ADC ");
        std::string baseRangeLimStr = (mvRangeIdx == 0) ? "RangeA" : "RangeB";
        baseNoiseDlogMsg += (mvRangeIdx == 0) ? "Range A " : "Range B ";

        std::stringstream noiseMeanDlogMsg;
        std::stringstream noisePkPkDlogMsg;
        std::stringstream noiseRMSDlogMsg;

        noiseMeanDlogMsg << baseNoiseDlogMsg << "Mean @ " << refFVStr;
        noisePkPkDlogMsg << baseNoiseDlogMsg << "Noise Pk-Pk @ " << refFVStr;
        noiseRMSDlogMsg << baseNoiseDlogMsg << "Noise RMS @ " << refFVStr;

        std::string noiseMeanLimStr = "NoiseMean" + baseRangeLimStr;
        std::string noisePkPkLimStr = "NoisePkPk" + baseRangeLimStr;
        std::string noiseRMSLimStr = "NoiseRMS" + baseRangeLimStr;

        DiagSupportLib::GetTaskLimits(noiseMeanLimStr.c_str(), noiseMeanExpect, noiseMeanLoLimit, noiseMeanHiLimit, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits(noisePkPkLimStr.c_str(), noisePkPkExpect, noisePkPkLoLimit, noisePkPkHiLimit, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits(noiseRMSLimStr.c_str(), noiseRMSExpect, noiseRMSLoLimit, noiseRMSHiLimit, 0.0, 0.0, 0.0);

        noiseMeanExpect += refFV;
        noiseMeanLoLimit += refFV;
        noiseMeanHiLimit += refFV;

        int noiseBaseDlogId = mvRangeIdx * 100000;
        noiseMeanDlogId = 1000 + noiseBaseDlogId;
        noisePkPkDlogId = 2000 + noiseBaseDlogId;
        noiseRMSDlogId = 3000 + noiseBaseDlogId;

        //4. Set ADC to range (Mode1:[1]: +/- 12.5 V; Mode2:[3]:0V-25V and [4]:-2V-25V ).
        VI.SetMeasureVRange(pins, testMVRanges[mvRangeIdx]);

        //5. Close ([1][2][3]:K_PMU and K_ADC or [4] MON-OE) switches.
        VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);

        if (modeHVRange && mvRangeIdx == 1)
            PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);
        else
            PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, CONNECT);


        //6. Set CDAC_HR switch (Mode1: Open or Mode2: Close).
        if (modeHVRange)
            PD3xDcvUtil::setCalSwitch(iPins, CDAC_HR, CONNECT);
        else
            PD3xDcvUtil::setCalSwitch(iPins, CDAC_HR, DISCONNECT);

        //7. FV from the Cal DAC through external Force of the PMUs.
        PD3xDcvUtil::setCalDacFV(iPins, refFV, modeHVRange);

        hwc.usDelay().wait(reg.getTag(1000).get());

        //8. MV on all channels (1024 samples 50uS delay no averaging).
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);

        if (measWithSyncTrig) {

            PinGroupFilter filtGrpBy1(iPins, 1);
            SlotIPinMLMap slotPinsGrpBySlotMap(filtGrpBy1.SlotPinMLGroupMap());
            SlotIPinMLMap::iterator slotItr;

            //Start Measure with Sync Trigger can only be done per slot in diags.
            for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
                utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 
                PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
                int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());

                PD3xDcvUtil::VI_StartMeasureSync(pinsPerSlot, false, testMVRanges[mvRangeIdx], measSamples, measDelay, true, syncLine);
                g_sync->syncBusInit(slot);   // initialize sync
                g_sync->syncBusMasterEnable(slot, syncLine); // causes the cpix to connect

                g_sync->syncBusCPUTrigger(slot, syncLine);
                hwc.usDelay().wait(reg.getTag(1000).get());

                g_sync->syncBusMasterDisable(slot, syncLine); // disconnect the cpin
                PD3xDcvUtil::VI_StartMeasureSync(pinsPerSlot, false, testMVRanges[mvRangeIdx], measSamples, measDelay, false, syncLine);
            }

        } else {
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        }

        FloatM2D resultsMVM2D(pins.GetNumPins(), measSamples, -123.4e6);
        VI.ReadMeasureSamples(pins, resultsMVM2D, 0.0);

        FloatM1D resultsMVMeanM1D(pins.GetNumPins(), 0.0);
        VI.ReadMeasureAverage(pins, resultsMVMeanM1D, 0.0);

        //9. Find the pk-pk, mean, and RMS noise.
        utl_IPinMLIter pinItr;
        int pinIdx(0);

        utl_IRWFloatM1DIter resultsMVMeanM1DIter(resultsMVMeanM1D, pinItr);

        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel()+1;

            double noiseMean(*resultsMVMeanM1DIter);
            double noisePkPk(0.0);
            double noiseRMS(0.0);

            double maxVal(0.0);
            double minVal(0.0);
            double sumDevSq(0.0);
            double sum(0.0);
            for (int sampleIdx = 0; sampleIdx < measSamples; ++sampleIdx) {
                double const meas(resultsMVM2D[SITE_1][pinIdx][sampleIdx]);
                double deviationSq = meas - noiseMean;
                deviationSq *= deviationSq;

                if (verbose & SUPPORT_INFO)
                    std::cout << "Slot: " << slot << " Chan: " << chan << " Sample" << sampleIdx << ": " << meas << std::endl;

                sum += meas;
                sumDevSq += deviationSq;

                if (sampleIdx == 0) {
                    maxVal = minVal = meas;
                } else {
                    if (maxVal < meas)
                        maxVal = meas;
                    if (minVal > meas)
                        minVal = meas;
                }
            }

            noiseRMS = sumDevSq/measSamples;
            noiseRMS = sqrt(noiseRMS);
            noisePkPk = maxVal - minVal;

            if(isSim) {
                noiseMean = noiseMeanExpect;
                noisePkPk = noisePkPkExpect;
                noiseRMS = noiseRMSExpect;
            }

            status &= GenericDlog::DLog(
                    /* testID   */ noiseMeanDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ noiseMean,
                    /* expected */ noiseMeanExpect,
                    /* loLim    */ noiseMeanLoLimit,
                    /* hiLim    */ noiseMeanHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ noiseMeanDlogMsg.str().c_str());


            status &= GenericDlog::DLog(
                    /* testID   */ noisePkPkDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ noisePkPk,
                    /* expected */ noisePkPkExpect,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ noisePkPkHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ noisePkPkDlogMsg.str().c_str());


            status &= GenericDlog::DLog(
                    /* testID   */ noiseRMSDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ noiseRMS,
                    /* expected */ noiseRMSExpect,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ noiseRMSHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ noiseRMSDlogMsg.str().c_str());
        }
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_AdcNoise::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_AdcNoise::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //10. Force 0V from the Cal DAC.
    PD3xDcvUtil::setCalSwitch(iPins, CDAC_HR, DISCONNECT);
    PD3xDcvUtil::setCalDacFV(iPins, 0.0, false);

    //11. Open K_PMU and K_PMU, EXT_FORCE, CDACHVOUT to CAL_FORCE switches.
    //12. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    PD3xDcvUtil::VI_StartMeasureSync(pins, true, 12.0, 1, 10.0e-6, false, syncLine); // vi init measure should set system to default

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);
}



