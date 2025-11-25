
/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PSM5_PD2xNoiseTests.cpp
//
// Purpose: Checks the background noise level on the board.
//
// History:
//          07/28/2021 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "dev/DcvApiGenericDlog.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "genericDlog.h"
#include "DcvApiDiagSupport.h"
#include "PSM_TestID_Registry.h"
#include "PSM5_DiagUtil.h"
#include "PSM5_PD2xNoiseTests.h"
#include "PSM5_Dlog.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;


bool PSM5_PD2xNoiseTests::runtest(const utl_IPinML& iPins)
{
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);
    double mvRangeVoltage(0.0);
    int measSamples(1);
    double measDelay(0.0e-6);
    bool useContinuityDac(false);
    double refFVRange(0.0);
    double refFV(0.0);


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


    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("RefFVRange", refFVRange);
    DiagSupportLib::GetCharParameter("UseContinuityDac", useContinuityDac);
    DiagSupportLib::GetCharParameter("RefFV", refFV);


    char refFVStr[80];
    sprintf(refFVStr, "%g V", refFV);

    std::stringstream noiseMeanDlogMsg;
    std::stringstream noisePkPkDlogMsg;
    std::stringstream noiseRMSDlogMsg;

    noiseMeanDlogMsg << "Mean @ " << refFVStr;
    noisePkPkDlogMsg << "Noise Pk-Pk @ " << refFVStr;
    noiseRMSDlogMsg << "Noise RMS @ " << refFVStr;

    DiagSupportLib::GetTaskLimits("NoiseMean", noiseMeanExpect, noiseMeanLoLimit, noiseMeanHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("NoisePkPk", noisePkPkExpect, noisePkPkLoLimit, noisePkPkHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("NoiseRMS", noiseRMSExpect, noiseRMSLoLimit, noiseRMSHiLimit, 0.0, 0.0, 0.0);

    noiseMeanExpect += refFV;
    noiseMeanLoLimit += refFV;
    noiseMeanHiLimit += refFV;

    int noiseBaseDlogId = 100000;
    noiseMeanDlogId = 1000 + noiseBaseDlogId;
    noisePkPkDlogId = 2000 + noiseBaseDlogId;
    noiseRMSDlogId = 3000 + noiseBaseDlogId;


    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    //1. Set boards to default state.
    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    //2. Set all channels to Leakage DAC FV 0V at 10V range.
    VI.SetSource(pins, ((useContinuityDac) ? VI_SOURCE_LOAD_CONTINUITY : VI_SOURCE_LOAD_LEAKAGE));
    VI.ForceV(pins, refFV, refFVRange);

    //3. Connect all channels to DUT.
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

    //DUT path needs some time to stabilize.
    hwc.usDelay().wait(reg.getTag(100000).get());

    //4. Set all channels to MV range, samples, and sampling interval.
    VI.SetMeasureVRange(pins, mvRangeVoltage);
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureDelay(pins, measDelay);

    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);


    FloatM2D resultsMVM2D(pins.GetNumPins(), measSamples, -123.4e6);
    VI.ReadMeasureSamples(pins, resultsMVM2D, 0.0);

    FloatM1D resultsMVMeanM1D(pins.GetNumPins(), 0.0);
    VI.ReadMeasureAverage(pins, resultsMVMeanM1D, 0.0);

    //5. Find the pk-pk, mean, and RMS noise.
    utl_IPinMLIter pinItr;
    int pinIdx(0);

    utl_IRWFloatM1DIter resultsMVMeanM1DIter(resultsMVMeanM1D, pinItr);

    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel()+1;
        int cage = slot/FIRST_THCTL_SLOT;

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

        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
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


        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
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


        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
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

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return (statusPSM5Cage[0]&statusPSM5Cage[1]);
}


LTXC::DCVAPI::DiagStatus PSM5_PD2xNoiseTests::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, false); // false is for no loadboard

    PinML validPD2xPins;
    if (skipPsm5Check) {
        validSlots.clear(); // skip slot validation since iPins contain the pins of this instrument

        // filter out unused channels
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidPD2xPinML(iPins, pins, validSlots, validPD2xPins, skipPsm5Check);
    } else {
        const char *pinList;
        DCVAPI::DiagSupportAPI::GetCharParameter("PinList", pinList);
        // Due to a bug in GetCharParameter, must copy the string to a temp buffer
        // before calling GetCharParameter again.
        pinListBuff = std::string(pinList);

        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("SlotList", slotList);
        std::string const slotListBuff(slotList);
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);

        PinML allPD2xPins(pinListBuff.c_str());
        Psm5DiagUtil::GetValidPD2xPinML(iPins, allPD2xPins, validSlots, validPD2xPins, skipPsm5Check);
    }

    if (validPD2xPins.GetNumPins() > 0) {
        utl_IPinML validPD2xIPins = UTL_GetInternalPinML(validPD2xPins);
        runtest(validPD2xIPins);   // pass the full pin list
    } else {
        statusPSM5Cage[0] = statusPSM5Cage[1] = false;
    } 

    if (!skipPsm5Check) {
        //Datalog PSM5 for status
        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
            int slotNum(slotItr.getSlotId());
            int cage = slotNum/FIRST_THCTL_SLOT;

            if (statusPSM5Cage[cage])
                GenericDlog::DLogPassMessage(slotNum, 0, 0, "", "");
            else
                GenericDlog::DLogFailMessage(slotNum, 0, 0, "", "");
        }
    }

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PSM5_PD2xNoiseTests::TaskCleanup(const utl_IPinML& iPins)
{
    //6. Set boards to default state.
    PinML validPD2xPins;
    if (skipPsm5Check) {
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidPD2xPinML(iPins, pins, validSlots, validPD2xPins, skipPsm5Check);
    } else {
        PinML allPD2xPins(pinListBuff.c_str());
        Psm5DiagUtil::GetValidPD2xPinML(iPins, allPD2xPins, validSlots, validPD2xPins, skipPsm5Check);
    }
    if (validPD2xPins.GetNumPins() > 0) {
        VI.SetSource(validPD2xPins, VI_SOURCE_LOAD_LEAKAGE);
        VI.ForceV(validPD2xPins, 0.0, 9.9);

        VI.SetSource(validPD2xPins, VI_SOURCE_LOAD_CONTINUITY);
        VI.ForceV(validPD2xPins, 0.0, 9.9);

        VI.InitializeMeasure(validPD2xPins);
        VI.Disconnect(validPD2xPins);
    }
}

