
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
// Module: PD3x_Tmu.cpp
//
// Purpose: Verify the TMU performance.
//
// History:
//          07/06/2021 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD3x_Vrf_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"              // PD3x registers
#include "config/phx_pd3x/PD3xGlobals.h"
#include "../common/PD3x_DiagUtil.h"
#include "PD3x_Tmu.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


namespace {

    int getCalResistorSwitch(const int resistorIndex) {

        int calResistorSwitch(-1);

        switch (resistorIndex) {
            case 0:
                calResistorSwitch = R24P9F;
                break;
            case 1:
                calResistorSwitch = R100F;
                break;
            case 2:
                calResistorSwitch = R499F;
                break;
            case 3:
                calResistorSwitch = R2K37F;
                break;
            case 4:
                calResistorSwitch = R10K2F;
                break;
            case 5:
                calResistorSwitch = R47K5F;
                break;
            case 6:
                calResistorSwitch = R200KF;
                break;
            case 7:
                calResistorSwitch = R953KF;
                break;
            default:
                calResistorSwitch = 0;
                break;
        }

        return calResistorSwitch;
    }


    void showRecord(const utl_IPinML& iPins)
    {
        using namespace LTXC::PHX_PD3x::SEG1::PD3;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

        const Core::Resource groupRsrc(hwc.getResource());
        Core::Register &reg(hwc.getRegister());

        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
            int const slot(segItr.getSlotId());
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
                int const chan(rItr.getInstrRelativeId());

                Core::HWContext::ResourcePusher pushit(hwc, *rItr);
                reg.setResource(hwc.getResource());

                int valTsuSamp = reg.read(TM_TSU_MODE);
                valTsuSamp = (valTsuSamp & TM_TSU_MODE_ADR) >> TM_TSU_MODE_ADR_OFFSET;

                std::cout << " Samples " << valTsuSamp << std::endl;

                reg.write(TM_TSU_MODE, (0 << TM_TSU_MODE_ADR_OFFSET) | TM_TSU_MODE_ADR_WE);
                int prevTimestampVal = 0;

                for (int idx = 0; idx < valTsuSamp; ++idx) {

                    int valTsuMem = reg.read(TM_TSU_MEM);
                    int valTsuMode = reg.read(TM_TSU_MODE);

                    int timestampVal = ((valTsuMem & TM_TSU_MEM_DAT) >> TM_TSU_MEM_DAT_OFFSET);
                    std::cout << " Slot: " << slot 
                        << " Chan: " << chan+1
                        << " CompHighRise: " << ((valTsuMem & TM_TSU_MEM_CHR) >> TM_TSU_MEM_CHR_OFFSET)
                        << " CompHighFall: " << ((valTsuMem & TM_TSU_MEM_CHF) >> TM_TSU_MEM_CHF_OFFSET)
                        << " CompLowFall: " << ((valTsuMem & TM_TSU_MEM_CLF) >> TM_TSU_MEM_CLF_OFFSET)
                        << " CompLowRise: " << ((valTsuMem & TM_TSU_MEM_CLR) >> TM_TSU_MEM_CLR_OFFSET)
                        << " TimeStamp: " << timestampVal
                        << " DeltaTimeStamp: " << timestampVal-prevTimestampVal
                        << " TsuMode: " << std::hex << valTsuMode << std::dec
                        << std::endl;

                    prevTimestampVal = timestampVal;

                }
            }
        }
    }


    void setRecording(const utl_IPinML& iPins)
    {
        using namespace LTXC::PHX_PD3x::SEG1::PD3;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

        const Core::Resource groupRsrc(hwc.getResource());
        Core::Register &reg(hwc.getRegister());


        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            reg.setResource(hwc.getResource());

            reg.write(TM_TSU_MODE, TM_TSU_MODE_REC_WE | TM_TSU_MODE_C_WE | (TM_TSU_MODE_CHR | TM_TSU_MODE_CHF | TM_TSU_MODE_CLR | TM_TSU_MODE_CLF));//enable all event to be recored as soon as the counter starts
        }
    }

    double getMedian(std::vector<double>& samples) {

        double resultMedian(123456789.0e-6);
        int midSampleNum(samples.size()/2);
        std::sort(samples.begin(), samples.end());

        if (samples.empty())
            return resultMedian;

        if (samples.size()%2 == 0)
            resultMedian = (samples[midSampleNum-1]+samples[midSampleNum])/2;
        else
            resultMedian = samples[midSampleNum];

        return resultMedian;
    }

    void getValidTmuMeasPinML(const utl_IPinML& iPins, std::map<int,bool>& removeSlotChs, PinML& validTmuPins)
    {
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

        for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
            int slot = slotItr.getSlotId();
            if (removeSlotChs[slot])
                continue;
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
                utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
                int pgid = pinRec.GetPgid();
                validTmuPins += UTL_GetPinMLFromPgid(pgid);
            }
        }
    }

    void getNoTmuEventChs(const utl_IPinML& iPins, std::map<int,bool>& removeSlotChs, int minSamples)
    {
        using namespace LTXC::PHX_PD3x::SEG1::PD3;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

        const Core::Resource groupRsrc(hwc.getResource());
        Core::Register &reg(hwc.getRegister());

        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
            int const slot(segItr.getSlotId());
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
                Core::HWContext::ResourcePusher pushit(hwc, *rItr);
                reg.setResource(hwc.getResource());

                int valTsuSamp = reg.read(TM_TSU_MODE);
                valTsuSamp = (valTsuSamp & TM_TSU_MODE_ADR) >> TM_TSU_MODE_ADR_OFFSET;

                removeSlotChs[slot] = (valTsuSamp < minSamples);
            }
        }
    }

}


bool PD3x_Tmu::runtest(const utl_IPinML& iPins)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int pwrMode(0);
    int verbose(0);
    bool showTmuMemData(false);
    bool enableAllTmuEvents(false);
    bool useSampleMedian(false);
    double tmuInputSignalDelay(0.0);
    int measSamples(2);

    double fvVal(0.0);
    double levelVohRise(0.0);
    double levelVolRise(0.0);
    double levelVohFall(0.0);
    double levelVolFall(0.0);
    int resIndexSel(0);
    bool calResCom2v5p(false);

    bool modeHVRange(false);
    int signalDelay(0);
    int tmuSignalCyles(0);
    int resSwitch(0);
    int resComVSwitch(0);
    double resComV(0);
    int prevSegCalSwitches(0);

    double tmuFallTimeExpect(0.0);
    double tmuFallTimeLoLimit(0.0);
    double tmuFallTimeHiLimit(0.0);
    int tmuFallTimeDlogId(10000);

    double tmuRiseTimeExpect(0.0);
    double tmuRiseTimeLoLimit(0.0);
    double tmuRiseTimeHiLimit(0.0);
    int tmuRiseTimeDlogId(20000);

    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("ShowTmuMemData", showTmuMemData);
    DiagSupportLib::GetCharParameter("EnableAllTmuEvents", enableAllTmuEvents);
    DiagSupportLib::GetCharParameter("TmuInputSignalDelay", tmuInputSignalDelay);
    DiagSupportLib::GetCharParameter("UseSampleMedian", useSampleMedian);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("FVVal", fvVal);
    DiagSupportLib::GetCharParameter("LevelVohRise", levelVohRise);
    DiagSupportLib::GetCharParameter("LevelVolRise", levelVolRise);
    DiagSupportLib::GetCharParameter("LevelVohFall", levelVohFall);
    DiagSupportLib::GetCharParameter("LevelVolFall", levelVolFall);
    DiagSupportLib::GetCharParameter("ResIndexSel", resIndexSel);
    DiagSupportLib::GetCharParameter("CalResCom2v5p", calResCom2v5p);

    DiagSupportLib::GetTaskLimits("TmuFallTime", tmuFallTimeExpect, tmuFallTimeLoLimit, tmuFallTimeHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TmuRiseTime", tmuRiseTimeExpect, tmuRiseTimeLoLimit, tmuRiseTimeHiLimit, 0.0, 0.0, 0.0);

    modeHVRange = (pwrMode == 2) ? true : false;
    signalDelay = 1000000*tmuInputSignalDelay;
    tmuSignalCyles = measSamples*2+1;
    resSwitch = getCalResistorSwitch(resIndexSel);
    resComVSwitch = (calResCom2v5p) ? R_2P5V : R_0V;
    resComV = (calResCom2v5p) ? 2.5 : 0.0;

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    //1. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    VI.InitializeMeasure(pins);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_VM); //force FV range to be set on PMU when this test is run by itself or comparators effective range will change.
    VI.Disconnect(pins);

    TMU.Initialize(pins);
    TMU.SetInvalidMeasureValue(pins, 404.0e6);

    TMU.Connect(pins, TMU_DIGITAL_TO_DUT);

    TMU.SetTimeout(1.0);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    //2. Close R_0V and R10K2F.
    PD3xDcvUtil::connectResistorSwitch(iPins, resSwitch | resComVSwitch, CONNECT);

    //16. Repeat steps 3-16 for all channels.
    for (int chIdx = 0; chIdx < PHX_PD3x::MAX_CHANNELS_PER_BOARD; ++chIdx) {

        PinGroupFilter filtGrpTestCh(iPins, PHX_PD3x::MAX_CHANNELS_PER_BOARD, chIdx);
        utl_IPinML iPinsTestCh = filtGrpTestCh.PinMLGroup();
        PinML pinMLTestCh(UTL_GetPinMLFromPgid(iPinsTestCh.GetPgid()));

        //Skip if test pin is not present
        if (iPinsTestCh.GetNumPins() <= 0)
            continue;

        //3. Set FV value with Cal DAC for falling edge measurment.
        PD3xDcvUtil::setCalDacFV(iPinsTestCh, resComV-fvVal, modeHVRange);

        //4. Set Comparators Voh and Vol levels for falling edge measurement.
        DIGITAL.SetVohVol(pinMLTestCh, levelVohFall, levelVolFall);

        //5. Close EXT_FORCE on test channel.
        PD3xDcvUtil::setPmuExtSwitch(iPinsTestCh, PMU_SEQUENTIAL, PMU_CON_EF);

        //6. Close CDACHVOUT to CAL_FORCE and K_F switches on test channel segment.
        int segIdx = chIdx / PHX_PD3x::MAX_RESOURCES_PER_SEGMENT;
        int segSwCDAC_CF(0);
        int segSwK_F(0);
        switch (segIdx) {
            case 0:
                segSwCDAC_CF = CDAC1_CF1;
                segSwK_F = K_F0;
                break;
            case 1:
                segSwCDAC_CF = CDAC2_CF2;
                segSwK_F = K_F1;
                break;
            case 2:
                segSwCDAC_CF = CDAC3_CF3;
                segSwK_F = K_F2;
                break;
            case 3:
                segSwCDAC_CF = CDAC4_CF4;
                segSwK_F = K_F3;
                break;
            default:
                segSwCDAC_CF = 0;
                segSwK_F = 0;
                break;
        }

        //Only update if the segment on current test channel is different from previous channel
        if ((segSwCDAC_CF | segSwK_F) != prevSegCalSwitches) {
            PD3xDcvUtil::setCalSwitch(iPinsTestCh, prevSegCalSwitches, DISCONNECT); //disconnect previous segment switches
            PD3xDcvUtil::setCalSwitch(iPinsTestCh, segSwCDAC_CF | segSwK_F, CONNECT); //connect the current segment switches
            prevSegCalSwitches = segSwCDAC_CF | segSwK_F;
        }

        //7. Set TMU to measure falling edge on test channel.
        TMU.SetTrigger(pinMLTestCh, pinMLTestCh, TMU_TRIGGER_ON_PIN);
        TMU.SetFallTimeMeasure(pinMLTestCh, measSamples);
        TMU.Start(pinMLTestCh);

        //Set so firmware does not discard first event.
        if (enableAllTmuEvents)
            setRecording(iPinsTestCh);

        hwc.usDelay().wait(reg.getTag(500).get()); // wait .5ms

        //8. Close and open CDACHVOUT to CAL_FORCE on test channel segment twice the number of time of the average number of measurement.
        for (int idx = 0; idx < tmuSignalCyles; ++idx) {

            PD3xDcvUtil::setCalSwitch(iPinsTestCh, segSwCDAC_CF, CONNECT);

            hwc.usDelay().wait(reg.getTag(signalDelay).get()); // wait 1ms

            PD3xDcvUtil::setCalSwitch(iPinsTestCh, segSwCDAC_CF, DISCONNECT);

            hwc.usDelay().wait(reg.getTag(signalDelay).get()); // wait 1ms
        }

        if (showTmuMemData)
            showRecord(iPinsTestCh);

        //9. Set FV value with Cal DAC for raising edge measurment.
        PD3xDcvUtil::setCalDacFV(iPinsTestCh, resComV+fvVal, modeHVRange);

        //10. Set Comparators Voh and Vol levels for raising edge measurement.
        DIGITAL.SetVohVol(pinMLTestCh, levelVohRise, levelVolRise);

        std::map<int,bool> removeSlotChsFall;
        PinML pinMLValidTmuFallPins;

        getNoTmuEventChs(iPinsTestCh, removeSlotChsFall, measSamples*2);
        getValidTmuMeasPinML(iPinsTestCh, removeSlotChsFall, pinMLValidTmuFallPins);

        utl_IPinML iPinsValidTmuFallPins = UTL_GetInternalPinML(pinMLValidTmuFallPins);

        //11. Get the fall time measurement on test channel and datalog.
        FloatM1D tmuFallTimeM1D(pinMLValidTmuFallPins.GetNumPins(), 1.0);
        FloatM2D tmuFallTimeM2D(pinMLValidTmuFallPins.GetNumPins(), measSamples, 2.0);

        try {
            TMU.ReadMeasureAverage(pinMLValidTmuFallPins, tmuFallTimeM1D, 1.0);
            TMU.ReadMeasureSamples(pinMLValidTmuFallPins, tmuFallTimeM2D, 2.0);
        }
        catch(...) {
            //Dont abort test and continue. Diag can handle the exception thrown by this API call.
        }
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter tmuFallTimeM1DIter(tmuFallTimeM1D, pinItr);

        std::map<int,double> tmuFallTimeMeas;
        int pinIdx(0);
        for (pinItr = iPinsValidTmuFallPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            std::vector<double> tmuMeasSamples;
            for (int sampleIdx = 0; sampleIdx < measSamples; ++sampleIdx) {
                double meas(tmuFallTimeM2D[SITE_1][pinIdx][sampleIdx]);

                tmuMeasSamples.push_back(meas);

                if (verbose & SUPPORT_INFO)
                    std::cout << "Slot: " << slot << " Chan: " << chan+1 << " Fall Sample" << sampleIdx << ": " << meas << std::endl;

            }

            tmuFallTimeMeas[slot] = (useSampleMedian) ? getMedian(tmuMeasSamples) : *tmuFallTimeM1DIter;
        }

        for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            double tmuFallTime = (tmuFallTimeMeas.find(slot) != tmuFallTimeMeas.end()) ? tmuFallTimeMeas[slot] : 3.0;

            if(isSim)
                tmuFallTime = tmuFallTimeExpect;

            status &= GenericDlog::DLog(
                    /* testID   */ tmuFallTimeDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ tmuFallTime,
                    /* expected */ tmuFallTimeExpect,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ tmuFallTimeHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_SEC,
                    /* comment  */ "TMU measured fall time");

        }

        //12. Set TMU to measure raising edge on test channel.
        TMU.SetRiseTimeMeasure(pinMLTestCh, measSamples);
        TMU.Start(pinMLTestCh);

        //Set so firmware does not discard first event.
        if (enableAllTmuEvents)
            setRecording(iPinsTestCh);

        hwc.usDelay().wait(reg.getTag(500).get()); // wait .5ms

        //13. Open and close CDACHVOUT to CAL_FORCE on test channel segment twice the number of time of the average number of measurement.
        for (int idx = 0; idx < tmuSignalCyles; ++idx) {

            PD3xDcvUtil::setCalSwitch(iPinsTestCh, segSwCDAC_CF, DISCONNECT);

            hwc.usDelay().wait(reg.getTag(signalDelay).get()); // wait 1ms

            PD3xDcvUtil::setCalSwitch(iPinsTestCh, segSwCDAC_CF, CONNECT);

            hwc.usDelay().wait(reg.getTag(signalDelay).get()); // wait 1ms
        }

        if (showTmuMemData)
            showRecord(iPinsTestCh);

        std::map<int,bool> removeSlotChsRise;
        PinML pinMLValidTmuRisePins;

        getNoTmuEventChs(iPinsTestCh, removeSlotChsRise, measSamples*2);
        getValidTmuMeasPinML(iPinsTestCh, removeSlotChsRise, pinMLValidTmuRisePins);

        utl_IPinML iPinsValidTmuRisePins = UTL_GetInternalPinML(pinMLValidTmuRisePins);

        //14. Get the rise time measurement on test channel and datalog.
        FloatM1D tmuRiseTimeM1D(pinMLValidTmuRisePins.GetNumPins(), 1.0);
        FloatM2D tmuRiseTimeM2D(pinMLValidTmuRisePins.GetNumPins(), measSamples, 2.0);

        try {
            TMU.ReadMeasureAverage(pinMLValidTmuRisePins, tmuRiseTimeM1D, 1.0);
            TMU.ReadMeasureSamples(pinMLValidTmuRisePins, tmuRiseTimeM2D, 2.0);
        }
        catch(...) {
            //Dont abort test and continue. Diag can handle the exception thrown by this API call.
        }

        utl_IRWFloatM1DIter tmuRiseTimeM1DIter(tmuRiseTimeM1D, pinItr);

        std::map<int,double> tmuRiseTimeMeas;
        pinIdx = 0;
        for (pinItr = iPinsValidTmuRisePins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            std::vector<double> tmuMeasSamples;
            for (int sampleIdx = 0; sampleIdx < measSamples; ++sampleIdx) {
                double meas(tmuRiseTimeM2D[SITE_1][pinIdx][sampleIdx]);

                tmuMeasSamples.push_back(meas);

                if (verbose & SUPPORT_INFO)
                    std::cout << "Slot: " << slot << " Chan: " << chan+1 << " Rise Sample" << sampleIdx << ": " << meas << std::endl;

            }

            tmuRiseTimeMeas[slot] = (useSampleMedian) ? getMedian(tmuMeasSamples) : *tmuRiseTimeM1DIter;
        }

        for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            double tmuRiseTime = (tmuRiseTimeMeas.find(slot) != tmuRiseTimeMeas.end()) ? tmuRiseTimeMeas[slot] : 3.0;

            if(isSim)
                tmuRiseTime = tmuRiseTimeExpect;

            status &= GenericDlog::DLog(
                    /* testID   */ tmuRiseTimeDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ tmuRiseTime,
                    /* expected */ tmuRiseTimeExpect,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ tmuRiseTimeHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_SEC,
                    /* comment  */ "TMU measured rise time");

        }

        //15. Open EXT_FORCE on test channel.
        PD3xDcvUtil::setPmuExtSwitch(iPinsTestCh, PMU_SEQUENTIAL, 0x0);
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_Tmu::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_vrf_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_Tmu::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //15. Open EXT_FORCE on all channels.
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    //17. FV 0V with Cal DAC.
    PD3xDcvUtil::setCalDacFV(iPins, 0.0, false);

    //18. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);
    TMU.Disconnect(pins);
}

