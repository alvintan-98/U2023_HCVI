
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
// Module: PD3x_MeasureVoltage.cpp
//
// Purpose: Performs Measure Voltage chk, cal, and vrf tasks.
//
// History:
//          03/24/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "../check/PD3x_Chk_TestID_Registry.h"
#include "../cal/PD3x_Cal_TestID_Registry.h"
#include "../verify/PD3x_Vrf_TestID_Registry.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "genericDlog.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "DcvMeter.h"
#include "PD3x_DiagUtil.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "PD3x_MeasureVoltage.h"
#include "include/DcvSync.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


bool PD3x_MeasureVoltage::runtest(const utl_IPinML& iPins, int dcvMode)
{
    double dummyVar(0.0);
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int pwrMode(0);
    int mvRange(0);
    double mvRangeVoltage(0.0);
    int verbose(0);
    bool measWithSyncTrig(true);
    bool runAllSegsTogether(false);
    int measSamples(1);
    double measDelay(0.0);
    int numTestPoints(3);
    double meterResolution(0.0);
    double tpMVRangeHigh(0.0);
    double tpMVRangeMid(0.0);
    double tpMVRangeLow(0.0);
    double tpMVRangePercentLimit(0.0);
    double tpMVRangeOffsetLimit(0.0);
    double tpMVDmmPercentLimit(0.0);
    double tpMVDmmOffsetLimit(0.0);
    double tpMVRangeAdjPercentLimit(0.0);
    double tpMVRangeAdjOffsetLimit(0.0);

    bool modeHVRange(false);
    int numSegToTestInaLoop(4);
    int numTestTpSegLoops(4);
    int testIdOffset(0);

    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetTaskParameter("MVRange", mvRange, 0);
    DiagSupportLib::GetTaskParameter("MVRangeVoltage", mvRangeVoltage, 0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MeasWithSyncTrig", measWithSyncTrig);
    DiagSupportLib::GetCharParameter("RunAllSegsTogether", runAllSegsTogether);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("TpMVRangeHigh", tpMVRangeHigh);
    DiagSupportLib::GetCharParameter("TpMVRangeLow", tpMVRangeLow);
    DiagSupportLib::GetTaskLimits("TpMVRangePercentLimit", dummyVar, dummyVar, tpMVRangePercentLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpMVRangeOffsetLimit", dummyVar, dummyVar, tpMVRangeOffsetLimit, 0.0, 0.0, 0.0);

    if (dcvMode != CHECKER) {
        DiagSupportLib::GetCharParameter("MeterResolution", meterResolution);
        DiagSupportLib::GetTaskLimits("TpMVDmmPercentLimit", dummyVar, dummyVar, tpMVDmmPercentLimit, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("TpMVDmmOffsetLimit", dummyVar, dummyVar, tpMVDmmOffsetLimit, 0.0, 0.0, 0.0);
    }
    if (dcvMode == VERIFY) {
        DiagSupportLib::GetTaskLimits("TpMVRangeAdjPercentLimit", dummyVar, dummyVar, tpMVRangeAdjPercentLimit, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("TpMVRangeAdjOffsetLimit", dummyVar, dummyVar, tpMVRangeAdjOffsetLimit, 0.0, 0.0, 0.0);
    }
    if (!isRev3orAbove && (dcvMode == VERIFY)) {
        DiagSupportLib::GetTaskLimits("TpMVRangeAdjPercentLimitRev2", dummyVar, dummyVar, tpMVRangeAdjPercentLimit, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("TpMVRangeAdjOffsetLimitRev2", dummyVar, dummyVar, tpMVRangeAdjOffsetLimit, 0.0, 0.0, 0.0);
        testIdOffset = 500;
    }

    std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
    pinInfoStatusData1D.assign(iPins.GetNumPins(), PinInfoStatusData());


    modeHVRange = (pwrMode == 2) ? true : false;
    numSegToTestInaLoop = (runAllSegsTogether) ? 4 : 1;
    numTestTpSegLoops = 4/numSegToTestInaLoop;
    thcSlotNum = -1; //initialize to invalid slot
    syncSlot = -1; //initialize to invalid slot
    syncLine = 0;


    std::vector<double> testPoints;

    //Mid point from char param is only used when the number of testpoints is three; otherwise, it is ignored.
    if (dcvMode == CHECKER && numTestPoints == 3) {

        DiagSupportLib::GetCharParameter("TpMVRangeMid", tpMVRangeMid);

        testPoints.push_back(tpMVRangeLow);
        testPoints.push_back(tpMVRangeMid);
        testPoints.push_back(tpMVRangeHigh);

    } else {
        double stepTpMVRange = (tpMVRangeHigh - tpMVRangeLow)/ (numTestPoints - 1);

        for (int idx = 0; idx < numTestPoints; ++idx) {
            double tp(tpMVRangeLow + idx * stepTpMVRange);
            testPoints.push_back(tp);
        }
    }

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();


    //Power Supplies Mode1 MV Ranges +/-12.5 [1] and 0V to 6.5V [2]:
    //Power Supplies Mode2 MV Ranges 0V to 25V [3] and -2V to 25V [4]:
    //1. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    //2. Set CDAC_HR switch to (Mode1: Open or Mode2: Close).
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);
    PD3xDcvUtil::setCalDacFV(iPins, 0.0, modeHVRange);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    // Since the VI driver sets the FVMI operating mode by default, the firmware will manipuate or
    // disconnect K_PMU when it switches from MI to MV due to the connect state #4 (K_PMU open) for
    // FNMV. To work around the firmware, we need to call VI.StartMeasure to set MV and then
    // connect K_PMU for the special CalDac connection. When we call VI.StartMeasure to actually
    // do the measurement, firmware will not disconnect the K_PMU.
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

    int baseIdx(0);

    PinGroupFilter filtGrpBy1(iPins, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());

    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int const cageNum((*cageItr).first);
        const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

        // get per slot PinML 
        PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;

        if (dcvMode != CHECKER) {

            thcSlotNum = FIRST_THCTL_SLOT;
            if (cageNum==1)
                thcSlotNum = SECOND_THCTL_SLOT;

            g_dcv_meter->meter_reset();
            //3. Connect DMM to HS and LS to a board.
            //4. Set DMM to MV configuration for respective Range.
            g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, ((pwrMode == 1 && mvRange == 1) ? DcvMeter::DCVM_10_V : DcvMeter::DCVM_100_V),
                    DcvMeter::DCVM_FAST_RATE, meterResolution);
            // Program DMM input resistance to 10 GOhms
            g_dcv_meter->SetInputResistance(10.0E+09);

            //connect HS/LS to DMM HF/LF for MV
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
        }


        // Iterate over slots
        for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
            utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 
            PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
            int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());

            if (measWithSyncTrig) {
                g_sync->syncBusInit(slot);   // initialize sync
                g_sync->syncBusMasterEnable(slot, syncLine); // causes the cpix to connect
                syncSlot = slot;
            }

            //5. Set ADC to MV range ([1]: +/- 12.5V, [2]: 0V-6.5V, [3]: 0V-25V, [4]: -2V-25V) and # samples averaging.
            VI.SetMeasureSamples(pinsPerSlot, measSamples);
            VI.SetMeasureVRange(pinsPerSlot, mvRangeVoltage);
            VI.SetMeasureDelay(pinsPerSlot, measDelay);

            //6. Close board’s CalBus HS and LS.
            if (dcvMode != CHECKER)
                PD3xDcvUtil::connectCalBusToBackplane(iPinsPerSlot, HS | LS, CONNECT);

            //7. Close R_0V and R_COM_LS and all GND_SENSE to BD_CAL_LS switches.
            PD3xDcvUtil::connectResistorSwitch(iPinsPerSlot, R_0V | R_COM_LS, CONNECT);
            PD3xDcvUtil::setCalSwitch(iPinsPerSlot, GND_SENSE_ALL, CONNECT);

            //8. Close EXT_FORCE and EXT_SENSE on all PMUs channels.
            PD3xDcvUtil::setPmuExtSwitch(iPinsPerSlot, PMU_PARALLEL, PMU_CON_EF | PMU_CON_ES);

            //18. Repeat 6-17 for each segment in a board.
            for (int segIdx = 0; segIdx < numTestTpSegLoops; ++segIdx) {
                const double segChRatio = 1.0/numTestTpSegLoops;
                PinGroupFilter filtGrpSegChs(iPinsPerSlot, PHX_PD3x::MAX_RESOURCES_PER_BOARD, segChRatio, segIdx);
                utl_IPinML iPinsPerSegChs = filtGrpSegChs.PinMLGroup();
                PinML pinMLSegChs(UTL_GetPinMLFromPgid(iPinsPerSegChs.GetPgid()));

                if (pinMLSegChs.GetNumPins() <= 0)
                    continue;

                //9. Close ([1][2][3]:K_PMU and K_ADC or [4] MON-OE) switches on all channel of a segment.
                VI.Connect(pinMLSegChs, VI_TO_DUT, VI_MODE_VM);

                //Do not connect these switches in Mode2 LP MV.
                if (!(pwrMode == 2 && mvRange == 1))
                    PD3xDcvUtil::connectChannelSwitch(iPinsPerSegChs, K_ADC | K_PMU, CONNECT);

                //10. Close CDACHVOUT to CAL_FORCE switch of a segment.
                //11. Close BD_CAL_HS to CAL_SENSE switch of a segment.

                int segCalSwitches(0);
                switch (segIdx) {
                    case 0:
                        segCalSwitches = CDAC1_CF1 | CAL_SENSE1;
                        break;
                    case 1:
                        segCalSwitches = CDAC2_CF2 | CAL_SENSE2;
                        break;
                    case 2:
                        segCalSwitches = CDAC3_CF3 | CAL_SENSE3;
                        break;
                    case 3:
                        segCalSwitches = CDAC4_CF4 | CAL_SENSE4;
                        break;
                    default:
                        segCalSwitches = 0;
                        break;
                }
                if (numTestTpSegLoops == 1)
                    segCalSwitches = CDAC_CF_ALL | CAL_SENSE_ALL;

                PD3xDcvUtil::setCalSwitch(iPinsPerSegChs, segCalSwitches, CONNECT);


                for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
                    const double tp = testPoints[tpIdx];
                    const double absTp = fabs(tp);

                    double tpMVRangeExpect(tp);
                    double tpMVRangeLoLimit = tp - (absTp*tpMVRangePercentLimit + tpMVRangeOffsetLimit);
                    double tpMVRangeHiLimit = tp + (absTp*tpMVRangePercentLimit + tpMVRangeOffsetLimit);
                    int tpMVRangeDlogId = 1000*tpIdx + 1000000;

                    double tpMVRangeAdjExpect(tp);
                    double tpMVRangeAdjLoLimit = tp - (absTp*tpMVRangeAdjPercentLimit + tpMVRangeAdjOffsetLimit);
                    double tpMVRangeAdjHiLimit = tp + (absTp*tpMVRangeAdjPercentLimit + tpMVRangeAdjOffsetLimit);
                    int tpMVRangeAdjDlogId = 1000*tpIdx + 2000000;

                    char tpMVRangeStr[80];
                    sprintf(tpMVRangeStr, "%g V", tp);
                    std::stringstream tpMVRangeDlogMsg;
                    tpMVRangeDlogMsg << "ADC MV @ " << tpMVRangeStr;

                    std::stringstream tpMVRangeAdjDlogMsg;
                    tpMVRangeAdjDlogMsg << "ADC MV Error Adjusted @ " << tpMVRangeStr;

                    bool logDmmStatus = true;

                    //12. FV with Cal DAC.(is a time delay needed here)
                    PD3xDcvUtil::setCalDacFV(iPinsPerSegChs, tp, modeHVRange);

                    //13. MV with DMM and datalog measurement (need limits for reference measurement).
                    double dmmMeas(0.0);
                    double fvError(0.0);
                    if (dcvMode != CHECKER) {

                        double tpMVDmmExpect(tp);
                        double tpMVDmmLoLimit = tp - (absTp*tpMVDmmPercentLimit + tpMVDmmOffsetLimit);
                        double tpMVDmmHiLimit = tp + (absTp*tpMVDmmPercentLimit + tpMVDmmOffsetLimit);
                        int tpMVDmmDlogId = 1000*tpIdx;

                        std::stringstream tpMVDmmDlogMsg;
                        tpMVDmmDlogMsg << "DMM MV @ " << tpMVRangeStr;

                        g_dcv_meter->stable_meter_reading(dmmMeas, meterResolution, DcvMeter::DCVM_RELATIVE,  tpMVDmmExpect);

                        logDmmStatus &= GenericDlog::DLog(
                                /* testID   */ tpMVDmmDlogId,
                                /* slot     */ slot,
                                /* chan     */ 0,
                                /* value    */ dmmMeas,
                                /* expected */ tpMVDmmExpect,
                                /* loLim    */ tpMVDmmLoLimit,
                                /* hiLim    */ tpMVDmmHiLimit,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ tpMVDmmDlogMsg.str().c_str());

                        fvError = tp - dmmMeas;

                    }

                    //14. MV on all channels  and datalog.
                    FloatM1D tpMVRangeM1D(pinMLSegChs.GetNumPins(), 0.0);

                    VI.ClearMeasurements(pinMLSegChs);//Clear measurement buffer/fifo 

                    if (measWithSyncTrig) {
                        PD3xDcvUtil::VI_StartMeasureSync(pinMLSegChs, true, mvRangeVoltage, measSamples, measDelay, true, syncLine);
                        g_sync->syncBusCPUTrigger(slot, syncLine);
                    } else {
                        VI.StartMeasure(pinMLSegChs, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                    }

                    VI.ReadMeasureAverage(pinMLSegChs, tpMVRangeM1D, 0.0);

                    utl_IPinMLIter pinItr;

                    utl_IRWFloatM1DIter tpMVRangeM1DIter(tpMVRangeM1D, pinItr);

                    int pinIdx(0);
                    for (pinItr = iPinsPerSegChs.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                        int slot = (*pinItr).GetBoardSlot();
                        int chan = (*pinItr).GetBoardChannel();
                        bool logStatus = logDmmStatus;

                        double tpMVRange(*tpMVRangeM1DIter);

                        if(isSim)
                            tpMVRange = tpMVRangeExpect;

                        logStatus &= GenericDlog::DLog(
                                /* testID   */ tpMVRangeDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ tpMVRange,
                                /* expected */ tpMVRangeExpect,
                                /* loLim    */ tpMVRangeLoLimit,
                                /* hiLim    */ tpMVRangeHiLimit,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ tpMVRangeDlogMsg.str().c_str());

                        status &= logStatus;

                        if (dcvMode == CALIBRATE) {
                            int const dataIdx(baseIdx + pinIdx);
                            pinInfoStatusData1D[dataIdx].slot = slot;
                            pinInfoStatusData1D[dataIdx].chNum = chan;
                            pinInfoStatusData1D[dataIdx].expect1D.push_back(dmmMeas);
                            pinInfoStatusData1D[dataIdx].meas1D.push_back(tpMVRange);
                            pinInfoStatusData1D[dataIdx].isPass &= logStatus;
                        }

                        else if (dcvMode == VERIFY) {
                            //Datalog adjusted MV value from DMM measurement
                            double tpMVRangeAdj = tpMVRange + fvError;

                            if(isSim)
                                tpMVRangeAdj = tpMVRangeAdjExpect;

                            status &= GenericDlog::DLog(
                                    /* testID   */ tpMVRangeAdjDlogId+testIdOffset,
                                    /* slot     */ slot,
                                    /* chan     */ chan+1,
                                    /* value    */ tpMVRangeAdj,
                                    /* expected */ tpMVRangeAdjExpect,
                                    /* loLim    */ tpMVRangeAdjLoLimit,
                                    /* hiLim    */ tpMVRangeAdjHiLimit,
                                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                    /* units    */ DCV::DLOG_UNIT_VOLT,
                                    /* comment  */ tpMVRangeAdjDlogMsg.str().c_str());
                        }
                    }
                }

                //When using sync trigger, disconnect sync trigger dependency for MV
                if (measWithSyncTrig)
                    PD3xDcvUtil::VI_StartMeasureSync(pinMLSegChs, true, mvRangeVoltage, measSamples, measDelay, false, syncLine);

                //15. Open CDACHVOUT to CAL_FORCE switch of a segment.
                //16. Open BD_CAL_HS to CAL_SENSE switch of a segment.
                PD3xDcvUtil::setCalSwitch(iPinsPerSegChs, segCalSwitches, DISCONNECT);

                //17. Open ([1][2][3]:K_PMU and K_ADC or [4] MON-OE) switches on all channel of a segment.
                VI.Disconnect(pinMLSegChs);

                if (pwrMode != 2 && mvRange != 1)
                    PD3xDcvUtil::connectChannelSwitch(iPinsPerSegChs, K_ADC | K_PMU, DISCONNECT);

                baseIdx += iPinsPerSegChs.GetNumPins();

            } //for segIdx

            //Disable the trigger line used.
            if (measWithSyncTrig)
                g_sync->syncBusMasterDisable(slot, syncLine); // disconnect the cpin

        } // for slotItr

        if (dcvMode != CHECKER)
            g_dcv_meter->DisconnectDVM(thcSlotNum);
    } // for cageItr



    if (dcvMode == CALIBRATE) {
        std::set<int> calDataSlots;
        int vRange(-1);

        if (modeHVRange)
            vRange = (mvRange == 0) ? ADC_VRANGE_25V : ADC_VRANGE_LPV;
        else
            vRange = (mvRange == 0) ? ADC_VRANGE_12p5V : ADC_VRANGE_6p25V;

        //iterate through each pin stored in vector 
        for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
            int const slot((*it).slot);
            int const chan((*it).chNum);

            calDataSlots.insert(slot);

            if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 

                std::vector<double> coeffs1D;
                coeffs1D.push_back(0.0);//offset
                coeffs1D.push_back(1.0);//gain
                coeffs1D.push_back(0.0);//c2
                coeffs1D.push_back(0.0);//c3

                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

                // compute gain and offset using the linear regression
                if (!CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D))
                    return false;


                Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.

                if (modeHVRange)
                    calData.adc.mvRail1.accessElement()[vRange][chan].setDArray(coeffs);
                else
                    calData.adc.mvRail0.accessElement()[vRange][chan].setDArray(coeffs);

            }
        }

        // write new real cal to hardware
        Core::HWContext hwc;
        for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
            PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

            if (modeHVRange) {
                Core::Resource const & rsrc(calData.adc.mvRail1.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.adc.mvRail1.writeDataToHw(hwc);
            } else {
                Core::Resource const & rsrc(calData.adc.mvRail0.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.adc.mvRail0.writeDataToHw(hwc);
            }
        }
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_MeasureVoltage::Execute(const utl_IPinML& iPins)
{
    int dcvModeInt(0);
    int pwrMode(0);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);

    DcvMode dcvMode((DcvMode)dcvModeInt);
    switch (dcvMode) {
        case CHECKER:
            GenericDlog::useRegistry(PD3x_ck_Registry);
            break;
        case CALIBRATE:
            GenericDlog::useRegistry(PD3x_cal_Registry);
            break;
        case VERIFY:
            GenericDlog::useRegistry(PD3x_vrf_Registry);
            break;
        default:
            break;
    }

    if (dcvMode == CALIBRATE) {
        Core::HWContext hwc;
        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
            int slotNum(slotItr.getSlotId());
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
            PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

            if (pwrMode == 2) {
                Core::Resource const & rsrc(calData.adc.mvRail1.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.adc.mvRail1.writeDefaultsToHw(hwc);
            } else {
                Core::Resource const & rsrc(calData.adc.mvRail0.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.adc.mvRail0.writeDefaultsToHw(hwc);
            }
        }  // for SlotItr
    }

    IntM1D boardRev;
    isRev3orAbove = true;
    LTXC::PD3x::RuntimeManager::Reference().getBoardRevision(iPins, boardRev);
    isRev3orAbove = boardRev.AnyGreaterOrEqual(3);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins, dcvMode);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_MeasureVoltage::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //19. Open EXT_FORCE and EXT_SENSE on all PMUs channels.
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0);

    //20. Open R_0V and R_COM_LS switches and all GND_SENSE to BD_CAL_LS switches.
    PD3xDcvUtil::connectResistorSwitch(iPins, R_0V | R_COM_LS, DISCONNECT);
    PD3xDcvUtil::setCalSwitch(iPins, GND_SENSE_ALL, DISCONNECT);

    //21. Open board’s CalBus HS and LS.
    PD3xDcvUtil::connectCalBusToBackplane(iPins, HS | LS, DISCONNECT);

    //22. Open CDAC_HR switch.
    //23. Force 0V from the Cal DAC.
    //24. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);
    PD3xDcvUtil::setCalDacFV(iPins, 0.0, false);

    if (syncSlot != -1) {
        g_sync->syncBusMasterDisable(syncSlot, syncLine);
        PD3xDcvUtil::VI_StartMeasureSync(pins, true, 12.0, 1, 10.0e-6, false, syncLine); // vi init measure should set system to default
    }

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    if (thcSlotNum != -1)
        g_dcv_meter->DisconnectDVM(thcSlotNum);
}



