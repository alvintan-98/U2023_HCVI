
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
// Module: PSM5_PD2xCrosstalk.cpp
//
// Purpose: Check the crosstalk noise characteristics of the board's channels.
//
// History:
//          08/03/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "dev/DcvApiGenericDlog.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "genericDlog.h"
#include "DcvApiDiagSupport.h"
#include "PSM_TestID_Registry.h"
#include "config/phx_pd1/PD1Globals.h"
#include "PSM5_DiagUtil.h"
#include "PSM5_PD2xCrosstalk.h"
#include "PSM5_Dlog.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;


bool PSM5_PD2xCrosstalk::runtest(const utl_IPinML& iPins, const utl_IPinML& iPinsValidChs)
{
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);
    double mvRangeVoltage(0.0);
    int measSamples(1);
    double measDelay(0.0e-6);
    double crosstalkFVRange(0.0);
    double crosstalkMaxVoltage(0.0);
    double crosstalkMinVoltage(0.0);
    int crosstalkMinMaxSwitchingCyles(0.0);
    double refFVRange(0.0);
    double refFV(0.0);


    double crosstalkMeanExpect(0.0);
    double crosstalkMeanLoLimit(0.0);
    double crosstalkMeanHiLimit(0.0);
    int crosstalkMeanDlogId(10000);

    double crosstalkPkPkExpect(0.0);
    double crosstalkPkPkLoLimit(0.0);
    double crosstalkPkPkHiLimit(0.0);
    int crosstalkPkPkDlogId(20000);

    double crosstalkRMSExpect(0.0);
    double crosstalkRMSLoLimit(0.0);
    double crosstalkRMSHiLimit(0.0);
    int crosstalkRMSDlogId(30000);


    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("CrosstalkFVRange", crosstalkFVRange);
    DiagSupportLib::GetCharParameter("CrosstalkMaxVoltage", crosstalkMaxVoltage);
    DiagSupportLib::GetCharParameter("CrosstalkMinVoltage", crosstalkMinVoltage);
    DiagSupportLib::GetCharParameter("CrosstalkMinMaxSwitchingCyles", crosstalkMinMaxSwitchingCyles);
    DiagSupportLib::GetCharParameter("RefFVRange", refFVRange);
    DiagSupportLib::GetCharParameter("RefFV", refFV);

    DiagSupportLib::GetTaskLimits("CrosstalkMean", crosstalkMeanExpect, crosstalkMeanLoLimit, crosstalkMeanHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("CrosstalkPkPk", crosstalkPkPkExpect, crosstalkPkPkLoLimit, crosstalkPkPkHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("CrosstalkRMS", crosstalkRMSExpect, crosstalkRMSLoLimit, crosstalkRMSHiLimit, 0.0, 0.0, 0.0);


    char refFVStr[80];
    sprintf(refFVStr, "%g V", refFV);

    double crosstalkNoiseAmplitude = crosstalkMaxVoltage - crosstalkMinVoltage;
    char crosstalkNoiseAmplitudeStr[80];
    sprintf(crosstalkNoiseAmplitudeStr, "%g V", crosstalkNoiseAmplitude);

    std::stringstream crosstalkMeanDlogMsg;
    std::stringstream crosstalkPkPkDlogMsg;
    std::stringstream crosstalkRMSDlogMsg;

    crosstalkMeanDlogMsg << "Mean @ " << refFVStr;
    crosstalkPkPkDlogMsg << "Crosstalk noise Pk-Pk @ " << crosstalkNoiseAmplitudeStr;
    crosstalkRMSDlogMsg << "Crosstalk noise RMS @ " << crosstalkNoiseAmplitudeStr;

    crosstalkMeanExpect += refFV;
    crosstalkMeanLoLimit += refFV;
    crosstalkMeanHiLimit += refFV;

    int crosstalkBaseDlogId = 100000;
    crosstalkMeanDlogId = 1000 + crosstalkBaseDlogId;
    crosstalkPkPkDlogId = 2000 + crosstalkBaseDlogId;
    crosstalkRMSDlogId = 3000 + crosstalkBaseDlogId;


    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    //1. Set boards to default state.
    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    //2. Set all channels to FV 5V at 10V range using Continuity DAC.
    VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
    VI.ForceV(pins, refFV, refFVRange);

    //3. Set all channels to FV 0V at 10V range using Leakage DAC.
    VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);
    VI.ForceV(pins, crosstalkMinVoltage, crosstalkFVRange);

    //4. Configure all channels to MV range, sampling interval, and samples.
    VI.SetMeasureVRange(pins, mvRangeVoltage);
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureDelay(pins, measDelay);

    //5. Connect all channels to DUT.
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

    //10. Repeat steps 6-9 for all channels.
    for (int chIdx = 0; chIdx < MAX_VI_CHANNELS_PER_BOARD_PD1; ++chIdx) {

        //Channels to measure the crosstalk noise.
        PinGroupFilter filtGrpTestCh(iPinsValidChs, MAX_VI_CHANNELS_PER_BOARD_PD1, chIdx);
        utl_IPinML iPinsTestCh = filtGrpTestCh.PinMLGroup();
        PinML pinMLTestCh(UTL_GetPinMLFromPgid(iPinsTestCh.GetPgid()));

        //Skip if test pin or measure voltage pins are not present
        if (iPinsTestCh.GetNumPins() <= 0)
            continue;

        //Channels that create crosstalk noise signals.
        PinGroupFilter filtGrpSignalDriveChs(iPins, iPinsTestCh);
        utl_IPinML iPinsSignalDriveChs = filtGrpSignalDriveChs.PinMLGroup();
        PinML pinMLSignalDriveChs(UTL_GetPinMLFromPgid(iPinsSignalDriveChs.GetPgid()));

        //6. Set testpins (one channel with the same channel number from each board) to use Continuity DAC.
        VI.SetSource(pinMLTestCh, VI_SOURCE_LOAD_CONTINUITY);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        //7. Start MV on testpins and immediately start switching all other channels to change from FV 0V to 10V and FV 10V to 0V for at least two times.
        VI.ClearMeasurements(pinMLTestCh);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_SAMPLES);

        for (int cyclesIdx = 0; cyclesIdx < crosstalkMinMaxSwitchingCyles; ++cyclesIdx) {

            VI.ForceV(pinMLSignalDriveChs, crosstalkMaxVoltage, crosstalkFVRange);
            TIME.Wait(50.0e-6);
            VI.ForceV(pinMLSignalDriveChs, crosstalkMinVoltage, crosstalkFVRange);
            TIME.Wait(50.0e-6);
        }

        FloatM2D resultsMVM2D(pinMLTestCh.GetNumPins(), measSamples, -123.4e6);
        VI.ReadMeasureSamples(pinMLTestCh, resultsMVM2D, 0.0);

        FloatM1D resultsMVMeanM1D(pinMLTestCh.GetNumPins(), 0.0);
        VI.ReadMeasureAverage(pinMLTestCh, resultsMVMeanM1D, 0.0);

        //8. On all testpins, find the pk-pk, mean, and RMS noise.
        utl_IPinMLIter pinItr;

        utl_IRWFloatM1DIter resultsMVMeanM1DIter(resultsMVMeanM1D, pinItr);

        int pinIdx(0);
        for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel()+1;
            int cage = slot/FIRST_THCTL_SLOT;

            double crosstalkMean(*resultsMVMeanM1DIter);
            double crosstalkPkPk(0.0);
            double crosstalkRMS(0.0);

            double maxVal(0.0);
            double minVal(0.0);
            double sumDevSq(0.0);
            double sum(0.0);
            for (int sampleIdx = 0; sampleIdx < measSamples; ++sampleIdx) {
                double const meas(resultsMVM2D[SITE_1][pinIdx][sampleIdx]);
                double deviationSq = meas - crosstalkMean;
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

            crosstalkRMS = sumDevSq/measSamples;
            crosstalkRMS = sqrt(crosstalkRMS);
            crosstalkPkPk = maxVal - minVal;

            if(isSim) {
                crosstalkMean = crosstalkMeanExpect;
                crosstalkPkPk = crosstalkPkPkExpect;
                crosstalkRMS = crosstalkRMSExpect;
            }

            statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                    /* testID   */ crosstalkMeanDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ crosstalkMean,
                    /* expected */ crosstalkMeanExpect,
                    /* loLim    */ crosstalkMeanLoLimit,
                    /* hiLim    */ crosstalkMeanHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ crosstalkMeanDlogMsg.str().c_str());


            statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                    /* testID   */ crosstalkPkPkDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ crosstalkPkPk,
                    /* expected */ crosstalkPkPkExpect,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ crosstalkPkPkHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ crosstalkPkPkDlogMsg.str().c_str());


            statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                    /* testID   */ crosstalkRMSDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ crosstalkRMS,
                    /* expected */ crosstalkRMSExpect,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ crosstalkRMSHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ crosstalkRMSDlogMsg.str().c_str());
        }

        //9. Set testpins to use Leakage DAC.
        VI.SetSource(pinMLTestCh, VI_SOURCE_LOAD_LEAKAGE);
        VI.ForceV(pinMLTestCh, crosstalkMinVoltage, crosstalkFVRange);

        VI.Connect(pinMLTestCh, VI_TO_DUT, VI_MODE_LOCAL);

    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return (statusPSM5Cage[0]&statusPSM5Cage[1]);
}


LTXC::DCVAPI::DiagStatus PSM5_PD2xCrosstalk::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, true); // true is for loadboard

    PinML validPD2xPins;
    PinML validPD2xAllChsPins;
    if (skipPsm5Check) {
        validSlots.clear(); // skip slot validation since iPins contain the pins of this instrument

        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));

        //Get all PD2x slots and channels valid for PSM5.
        Psm5DiagUtil::GetValidPD2xPinML(iPins, pins, validSlots, validPD2xPins, skipPsm5Check);

        //Get all PD2x slots valid for PSM5 and all their channels.
        Psm5DiagUtil::GetValidPD2xPinML(iPins, pins, validSlots, validPD2xAllChsPins, skipPsm5Check, SEL_ALL_CH);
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

        const PinML allPD2xPins(pinListBuff.c_str());

        //Get all PD2x slots and channels valid for PSM5.
        Psm5DiagUtil::GetValidPD2xPinML(iPins, allPD2xPins, validSlots, validPD2xPins, skipPsm5Check);

        //Get all PD2x slots valid for PSM5 and all their channels.
        Psm5DiagUtil::GetValidPD2xPinML(iPins, allPD2xPins, validSlots, validPD2xAllChsPins, skipPsm5Check, SEL_ALL_CH);
    }

    if (validPD2xPins.GetNumPins() > 0 && validPD2xAllChsPins.GetNumPins() > 0) {
        utl_IPinML validPD2xIPins = UTL_GetInternalPinML(validPD2xPins);
        utl_IPinML validPD2xAllChsIPins = UTL_GetInternalPinML(validPD2xAllChsPins);
        runtest(validPD2xAllChsIPins, validPD2xIPins);   // pass the full pin list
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


void PSM5_PD2xCrosstalk::TaskCleanup(const utl_IPinML& iPins)
{
    PinML allPD2xPins(skipPsm5Check ? UTL_GetPinMLFromPgid(iPins.GetPgid()) : pinListBuff.c_str());

    PinML validPD2xPins;
    Psm5DiagUtil::GetValidPD2xPinML(iPins, allPD2xPins, validSlots, validPD2xPins, skipPsm5Check);

    //11. Set boards to default state.
    if (allPD2xPins.GetNumPins() > 0) {
        VI.SetSource(validPD2xPins, VI_SOURCE_LOAD_LEAKAGE);
        VI.ForceV(validPD2xPins, 0.0, 9.9);

        VI.SetSource(validPD2xPins, VI_SOURCE_LOAD_CONTINUITY);
        VI.ForceV(validPD2xPins, 0.0, 9.9);

        VI.InitializeMeasure(validPD2xPins);
        VI.Disconnect(validPD2xPins);
    }
}

