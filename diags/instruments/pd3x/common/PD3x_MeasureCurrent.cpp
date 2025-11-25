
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
// Module: PD3x_MeasureCurrent.cpp
//
// Purpose: Measure Current cal and vrf tasks for PMUs.
//
// History:
//          04/24/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "../cal/PD3x_Cal_TestID_Registry.h"
#include "../verify/PD3x_Vrf_TestID_Registry.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "genericDlog.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "../common/PD3x_DiagUtil.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "PD3x_MeasureCurrent.h"
#include "vi/diag/VIDiag.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


namespace {

    void getCalResistorData(const utl_IPinML& iPins, const int resistorIndex, std::map<int,double> &calResistorPerSlot, int &calResistorForceSw, int &calResistorSenseSw, double &calResistorValue) {

        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
        int resNum(-1);

        switch (resistorIndex) {
            case 0:
                calResistorForceSw = R24P9F;
                calResistorSenseSw = R24P9S;
                calResistorValue = 200.0;
                resNum = RES_200;
                break;
            case 1:
                calResistorForceSw = R100F;
                calResistorSenseSw = R100S;
                calResistorValue = 100.0;
                resNum = RES_100;
                break;
            case 2:
                calResistorForceSw = R499F;
                calResistorSenseSw = R499S;
                calResistorValue = 499.0;
                resNum = RES_499;
                break;
            case 3:
                calResistorForceSw = R2K37F;
                calResistorSenseSw = R2K37S;
                calResistorValue = 2370.0;
                resNum = RES_2p37K;
                break;
            case 4:
                calResistorForceSw = R10K2F;
                calResistorSenseSw = R10K2S;
                calResistorValue = 10200.0;
                resNum = RES_10p2K;
                break;
            case 5:
                calResistorForceSw = R47K5F;
                calResistorSenseSw = R47K5S;
                calResistorValue = 47500.0;
                resNum = RES_47p5K;
                break;
            case 6:
                calResistorForceSw = R200KF;
                calResistorSenseSw = R200KS;
                calResistorValue = 200000.0;
                resNum = RES_200K;
                break;
            case 7:
                calResistorForceSw = R953KF;
                calResistorSenseSw = R953KS;
                calResistorValue = 953000.0;
                resNum = RES_953K;
                break;
            default:
                calResistorForceSw = 0;
                calResistorSenseSw = 0;
                calResistorValue = 0;
                return;
        }

        for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
            int slot = (*sItr).getSlotId();
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

            if (!instr) {
                std::stringstream detail;
                detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
                COSMOS_THROW(Cosmos::RuntimeError,
                        "Core::Instrument object not found", detail.str());
            }  // if instr

            PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));
            calResistorPerSlot[slot] = calData.resistor.getElement()[resNum].getD();
        }  // for sItr

        return;
    }

    void measureRcom(utl_IPinML& iPinsMeasVCh, PinML &pinMLMeasVCh, int rcomSenseSw, int senseSw, std::map<int,double> &measVRcom,  int testId, double expRcom, bool isSim, int verbose) {

        FloatM1D measVRcomM1D(pinMLMeasVCh.GetNumPins(), 0.0);

        //Disconnect [CalResistor] Sense and connect R100S. Measure with MeasVpin save data as measVRcom.
        PD3xDcvUtil::connectResistorSwitch(iPinsMeasVCh, rcomSenseSw, CONNECT, senseSw);

        VI.ClearMeasurements(pinMLMeasVCh);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinMLMeasVCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pinMLMeasVCh, measVRcomM1D, 0.0);

        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter measVRcomM1DIter(measVRcomM1D, pinItr);


        for (pinItr = iPinsMeasVCh.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            measVRcom[slot] = *measVRcomM1DIter;

            if(isSim)
                measVRcom[slot] = expRcom;

            if (verbose & SUPPORT_INFO) {

                GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ measVRcom[slot],
                        /* expected */ expRcom,
                        /* loLim    */ (expRcom-1.0),
                        /* hiLim    */ (expRcom+1.0),
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ "VERBOSE MV Cal Resistor Common");

            }
        }

        //Connect [CalResistor] Sense and disconnect R100S.
        PD3xDcvUtil::connectResistorSwitch(iPinsMeasVCh, rcomSenseSw, DISCONNECT, senseSw);
    }

}


bool PD3x_MeasureCurrent::runtestMI(const utl_IPinML& iPins, int dcvMode, std::map<int,std::map<int,bool>> &chMICalStatus)
{
    double dummyVar(0.0);
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int pwrMode(0);
    int miRange(0);
    double miRangeCurrent(0.0);
    int verbose(0);
    int miCalResistor(0);
    useCustomFV = true;
    int fvRangeCode(0x1);

    int numFVCorr(1);
    bool calResCom2v5p(false);
    bool doRcomMeasEveryTp(true);
    double mvRangeVoltage(0.0);
    int measVSamples(1);
    int measISamples(1);
    int numTestPoints(1);
    double tpMIHigh(0.0);
    double tpMILow(0.0);
    double tpMIPercentLimit(0.0);
    double tpMIOffsetLimit(0.0);
    double tpMIAdjPercentLimit(0.0);
    double tpMIAdjOffsetLimit(0.0);
    bool runMICMTest(true);

    bool modeHVRange(false);
    int resComVSwitch(0);
    double resComVoltage(0.0);
    double testPinFVGainFactor(1.0);
    const double extForceSwRes(150.0);
    int prevSegCalSwitches(0);
    int calResistorForceSw(0);
    int calResistorSenseSw(0);
    int calResistorRcomSenseSw(0);
    double idealCalResistorValue(0.0);
    std::map<int,double> miRangeCalResistor;
    int vmidVal(0x0);

    double miRangeUnits(0.0);
    std::string miRangeUnitsName("");
    int testIdOffset(0);

    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetTaskParameter("MIRange", miRange, 0);
    DiagSupportLib::GetTaskParameter("MIRangeCurrent", miRangeCurrent, 0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MICalResistor", miCalResistor);
    DiagSupportLib::GetCharParameter("UseCustomFV", useCustomFV);
    DiagSupportLib::GetCharParameter("FVRangeCode", fvRangeCode);
    DiagSupportLib::GetCharParameter("CalResCom2v5p", calResCom2v5p);
    DiagSupportLib::GetCharParameter("DoRcomMeasEveryTp", doRcomMeasEveryTp);
    DiagSupportLib::GetCharParameter("NumFVCorr", numFVCorr);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("MeasVSamples", measVSamples);
    DiagSupportLib::GetCharParameter("MeasISamples", measISamples);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("TpMIHigh", tpMIHigh);
    DiagSupportLib::GetCharParameter("TpMILow", tpMILow);
    DiagSupportLib::GetCharParameter("RunMICMTest", runMICMTest);

    DiagSupportLib::GetTaskLimits("TpMIPercentLimit", dummyVar, dummyVar, tpMIPercentLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpMIOffsetLimit", dummyVar, dummyVar, tpMIOffsetLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpMIAdjPercentLimit", dummyVar, dummyVar, tpMIAdjPercentLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpMIAdjOffsetLimit", dummyVar, dummyVar, tpMIAdjOffsetLimit, 0.0, 0.0, 0.0);

    if (!isRev3orAbove && (dcvMode == VERIFY)) {
        DiagSupportLib::GetTaskLimits("TpMIAdjPercentLimitRev2", dummyVar, dummyVar, tpMIAdjPercentLimit, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("TpMIAdjOffsetLimitRev2", dummyVar, dummyVar, tpMIAdjOffsetLimit, 0.0, 0.0, 0.0);
        testIdOffset = 500;
    }

    std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
    pinInfoStatusData1D.assign(iPins.GetNumPins(), PinInfoStatusData());


    modeHVRange = (pwrMode == 2) ? true : false;

    if (calResCom2v5p) {
        resComVSwitch = R_2P5V;
        resComVoltage = 2.5;
    } else {
        resComVSwitch = R_0V;
        resComVoltage = 0.0;
    }

    vmidVal = (modeHVRange) ? 0xA : 0x0;

    int iRange(-1);
    switch (miRange) {
        case 0:
            iRange = MI_RANGE_4UA;
            break;
        case 1:
            iRange = MI_RANGE_40UA;
            break;
        case 2:
            iRange = MI_RANGE_400UA;
            break;
        case 3:
            iRange = MI_RANGE_4MA;
            break;
        default:
            iRange = -1;
            break;
    }

    std::map<int,std::map<int,double>> chMICMCalGain;
    if ((dcvMode == VERIFY) && useCustomFV)
        PD3xDcvUtil::getMICMCal(iPins, ((modeHVRange) ? VRANGE_25V : VRANGE_12p5V), iRange, chMICMCalGain);

    miRangeUnits = (miRangeCurrent < 1.0e-3) ? 1.0e6 : 1.0e3;
    miRangeUnitsName = (miRangeCurrent < 1.0e-3) ? "uA" : "mA";

    std::vector<double> testPoints;
    std::vector<double> tpMIExpect;
    std::vector<double> tpMILoLimit;
    std::vector<double> tpMIHiLimit;
    std::vector<int> tpMIDlogId;
    std::vector<std::string> tpMIDlogMsg;

    std::vector<double> tpMIAdjLoLimit;
    std::vector<double> tpMIAdjHiLimit;
    std::vector<int> tpMIAdjDlogId;
    std::vector<std::string> tpMIAdjDlogMsg;


    double stepTpMI = (tpMIHigh - tpMILow)/(numTestPoints-1);

    for (int idxTp = 0; idxTp < numTestPoints; ++idxTp) {
        double tp(tpMILow + idxTp * stepTpMI);
        testPoints.push_back(tp);

        tpMIExpect.push_back(tp);
        tpMILoLimit.push_back(tp - (fabs(tp)*tpMIPercentLimit + tpMIOffsetLimit));
        tpMIHiLimit.push_back(tp + (fabs(tp)*tpMIPercentLimit + tpMIOffsetLimit));
        tpMIDlogId.push_back(10000*idxTp);

        //tpMIAdjExpect.push_back(tp);
        tpMIAdjLoLimit.push_back(tp - (fabs(tp)*tpMIAdjPercentLimit + tpMIAdjOffsetLimit));
        tpMIAdjHiLimit.push_back(tp + (fabs(tp)*tpMIAdjPercentLimit + tpMIAdjOffsetLimit));
        tpMIAdjDlogId.push_back(10000*idxTp + 1000 + testIdOffset);


        std::stringstream tpMIDlogMsgStream;
        std::stringstream tpMIAdjDlogMsgStream;

        char tpStr[80];
        sprintf(tpStr, "%.6f ", miRangeUnits*tp);
        tpMIDlogMsgStream << "MI @ " << tpStr << miRangeUnitsName;

        sprintf(tpStr, "%.6f ", miRangeUnits*tp);
        tpMIAdjDlogMsgStream << "MI Error Adjusted @ " << tpStr << miRangeUnitsName;

        tpMIDlogMsg.push_back(tpMIDlogMsgStream.str());
        tpMIAdjDlogMsg.push_back(tpMIAdjDlogMsgStream.str());
    }

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();


    //1. Set PMUs and ADCs to Default state, and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);
    PD3xDcvUtil::connectCalBusToBackplane(iPins, HF | LF | HS | LS, DISCONNECT);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    //2. Close (Mode1: R_0V or Mode2: R_2P5V) switch.
    //3. Close the [CalResistor] Force and Sense switches for MI Range.
    getCalResistorData(iPins, miCalResistor, miRangeCalResistor, calResistorForceSw, calResistorSenseSw, idealCalResistorValue);

    PD3xDcvUtil::connectResistorSwitch(iPins, calResistorForceSw | calResistorSenseSw | resComVSwitch, CONNECT);

    testPinFVGainFactor = (idealCalResistorValue+extForceSwRes)/idealCalResistorValue;

    if (useCustomFV)
        PD3xDcvUtil::setPmuVmid(iPins, vmidVal);

    //Save cal resistor sense switch used for Rcom measurement.
    calResistorRcomSenseSw = (calResistorSenseSw == R100S) ? R24P9S : R100S;

    //23. Repeat 4 to 22 but switching TestPin(odd) and MeasVPin(previous even) channels.
    //24. Repeat 23 for all channels.
    int baseIdx(0);

    for (int chIdx = 0; chIdx < PHX_PD3x::MAX_CHANNELS_PER_BOARD; ++chIdx) {

        std::map<int,double> measVRcom;
        int measChOffset = ((chIdx%2) == 1) ? -1 : 1;

        PinGroupFilter filtGrpTestCh(iPins, PHX_PD3x::MAX_CHANNELS_PER_BOARD, chIdx);
        utl_IPinML iPinsTestCh = filtGrpTestCh.PinMLGroup();
        PinML pinMLTestCh(UTL_GetPinMLFromPgid(iPinsTestCh.GetPgid()));

        PinGroupFilter filtMeasVCh(iPins, PHX_PD3x::MAX_CHANNELS_PER_BOARD, (chIdx+measChOffset));
        utl_IPinML iPinsMeasVCh = filtMeasVCh.PinMLGroup();
        PinML pinMLMeasVCh(UTL_GetPinMLFromPgid(iPinsMeasVCh.GetPgid()));

        //Skip if test pin or measure voltage pins are not present
        if ((iPinsTestCh.GetNumPins() <= 0) || (iPinsMeasVCh.GetNumPins() <= 0))
            continue;

        //4. Close CAL_SENSE to BD_CAL_HS, CAL_FORCE to BD_CAL_HF switch for segment.
        int segIdx = chIdx / PHX_PD3x::MAX_RESOURCES_PER_SEGMENT;
        int segCalSwitches(0);
        switch (segIdx) {
            case 0:
                segCalSwitches = CAL_SENSE1 | K_F0;
                break;
            case 1:
                segCalSwitches = CAL_SENSE2 | K_F1;
                break;
            case 2:
                segCalSwitches = CAL_SENSE3 | K_F2;
                break;
            case 3:
                segCalSwitches = CAL_SENSE4 | K_F3;
                break;
            default:
                segCalSwitches = 0;
                break;
        }

        //Only update if the segment on current test channel is different from previous channel
        if (segCalSwitches != prevSegCalSwitches) {
            PD3xDcvUtil::setCalSwitch(iPinsTestCh, prevSegCalSwitches, DISCONNECT); //disconnect previous segment switches
            PD3xDcvUtil::setCalSwitch(iPinsTestCh, segCalSwitches, CONNECT); //connect the current segment switches
            prevSegCalSwitches = segCalSwitches;
        }

        //5. Set MeasVpin to MV in (Mode1: 12.5V or Mode2: 25V) Range and 128 samples average.
        VI.SetMeasureSamples(pinMLMeasVCh, measVSamples);
        VI.SetMeasureVRange(pinMLMeasVCh, mvRangeVoltage);
        VI.SetMeasureDelay(pinMLMeasVCh, 5.03e-6);

        //VI.StartMeasure() API call will overwrite DCV settings on the diags.
        //For that reason, the function is called once to force the channel into the chosen measure setting
        //so when the real measurement takes place it will not overwrite DCV settings.
        VI.StartMeasure(pinMLMeasVCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);

        //6. Close EXT_SENSE, K_PMU, and K_ADC on MeasVPin (next odd) channel.
        PD3xDcvUtil::setPmuExtSwitch(iPinsMeasVCh, PMU_SEQUENTIAL, PMU_CON_ES);

        VI.Connect(pinMLMeasVCh, VI_TO_DUT, VI_MODE_VM);
        if (mvRangeVoltage > 0.0)
            PD3xDcvUtil::connectChannelSwitch(iPinsMeasVCh, K_ADC | K_PMU, CONNECT);

        //Measure Rcom one time before setting MI and looping testpoints.
        if (!doRcomMeasEveryTp)
            measureRcom(iPinsMeasVCh, pinMLMeasVCh, calResistorRcomSenseSw, calResistorSenseSw, measVRcom, 8000, resComVoltage, isSim, verbose);

        //8. Set TestPin to MI Range and 128 samples average.
        VI.Connect(pinMLTestCh, VI_TO_DUT, VI_MODE_LOCAL);

        VI.SetMeasureSamples(pinMLTestCh, measISamples);
        VI.SetMeasureIRange(pinMLTestCh, miRangeCurrent);
        VI.SetMeasureDelay(pinMLTestCh, 5.03e-6);

        //VI.StartMeasure() API call will overwrite DCV settings on the diags.
        //For that reason, the function is called once to force the channel into the chosen measure setting
        //so when the real measurement takes place it will not overwrite DCV settings.
        VI.StartMeasure(pinMLTestCh, VI_MEASURE_I, VI_MEASURE_AVERAGE);

        //7. Close EXT_FORCE on TestPin (even) channel.
        PD3xDcvUtil::setPmuExtSwitch(iPinsTestCh, PMU_SEQUENTIAL, PMU_CON_EF);
        PD3xDcvUtil::connectChannelSwitch(iPinsTestCh, K_ADC | K_PMU, DISCONNECT);

        //Disable load circuit and enable load bypass again because changing to measure type (MV/MI) will cause
        //the the firmware to switch setting and overwrite previous PMU settings.
        PD3xDcvUtil::setPmuILenILAdjVrange(iPinsTestCh, PMU_SEQUENTIAL, PMU_IEN_WE, 0x0, 0x0, 0x0);
        PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE, 0x2, 0x1);

        VI.ForceV(pinMLTestCh, 0.0); //nullify effect of MI CM firmware cal

        if (useCustomFV)
            PD3xDcvUtil::setPmuILenILAdjVrange(iPinsTestCh, PMU_SEQUENTIAL, PMU_VRANGE_SEL_WE, 0x0, 0x0, fvRangeCode);

        //18. Repeat 10 to 19 for all test points (+/-100% of MIRange and 11 of testpoints).
        for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
            const double tp = testPoints[tpIdx];

            double miExpect(tpMIExpect[tpIdx]);
            double miLoLimit(tpMILoLimit[tpIdx]);
            double miHiLimit(tpMIHiLimit[tpIdx]);
            double miDlogId(tpMIDlogId[tpIdx]);
            std::string miDlogMsg(tpMIDlogMsg[tpIdx]);

            double miAdjExpect(tpMIExpect[tpIdx]);
            double miAdjLoLimit(tpMIAdjLoLimit[tpIdx]);
            double miAdjHiLimit(tpMIAdjHiLimit[tpIdx]);
            double miAdjDlogId(tpMIAdjDlogId[tpIdx]);
            std::string miAdjDlogMsg(tpMIAdjDlogMsg[tpIdx]);

            //9. Set TestPin to FV (MITestPoint*[CalResistorIdeal] - R_Voltage*R1/(R1+R2) on DOUT. (R1 = 126ohms to get to GND_SENSE and R2= 49.9Kohms from pull-down resistor at GND_SENSE).
            //Since LS connects to the DGS_BUFF/DUT_GND of PMU IC, FV in mode2 will have 2.5V as reference point(0V in mode1).
            double tpFVreq = tp * idealCalResistorValue;
            double tpFVAdjreq = tpFVreq * testPinFVGainFactor + resComVoltage;
            tpFVreq += resComVoltage; //add RCOM voltage to the variable serving as the target voltage at cal resistor only.

            FloatM1D tpFVAdjreqM1D(pinMLTestCh.GetNumPins(), tpFVAdjreq);
            if (useCustomFV)
                PD3xDcvUtil::setFVRegWithCal(iPinsTestCh, tpFVAdjreqM1D, fvRangeCode, vmidVal, ((modeHVRange) ? VRANGE_25V : VRANGE_12p5V), true);
            else
                VI.ForceV(pinMLTestCh, tpFVAdjreq); //if set to 0V -> mode1=0V mode2=2.5V


            utl_IPinMLIter pinItr;

            //14. Repeat 12 to 14 as necessary.
            std::map<int,double> chMVAdjFV; // this will store MV per slot. This is fine since it is testing one pin per slot at a time
            std::map<int,double> chMVFV; // this will store last corrected MV value per slot
            for (int idxTry = 0; idxTry <= numFVCorr; ++idxTry) { //number of corrections to FV
                FloatM1D measVChMVM1D(pinMLMeasVCh.GetNumPins(), 0.0);

                //10/13. MV with MeasVpin.
                VI.ClearMeasurements(pinMLMeasVCh);//Clear measurement buffer/fifo 
                VI.StartMeasure(pinMLMeasVCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.ReadMeasureAverage(pinMLMeasVCh, measVChMVM1D, 0.0);

                // fix valgrind issue (invalid read when multiple slots are used) by moving this line after VI.ReadMeasureAverage()
                utl_IRWFloatM1DIter measVChMVM1DIter(measVChMVM1D, pinItr);

                //Measure Rcom at the last correction loop.
                if ((idxTry == numFVCorr) && (doRcomMeasEveryTp))
                    measureRcom(iPinsMeasVCh, pinMLMeasVCh, calResistorRcomSenseSw, calResistorSenseSw, measVRcom, miDlogId+8000, resComVoltage, isSim, verbose);

                for (pinItr = iPinsMeasVCh.Begin(); !pinItr.End(); ++pinItr) {
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel();

                    double tpFVreqMeas(*measVChMVM1DIter);
                    double tpFVreqPrev = (idxTry == 0) ? tpFVAdjreq : chMVAdjFV[slot];

                    //11. Calculate adjustment to FV to get target FV (FVadj = FVprev + FVtarget - FVmeas(MV)) across CalResistor.
                    chMVAdjFV[slot] = tpFVreqPrev + (tpFVreq - tpFVreqMeas)*testPinFVGainFactor*0.9; //use .9 to avoid oscillation in the correction
                    chMVFV[slot] = tpFVreqMeas;

                    if (verbose & SUPPORT_INFO) {

                        if(isSim)
                            tpFVreqMeas = tpFVreq;

                        status &= GenericDlog::DLog(
                                /* testID   */ miDlogId+9000,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ tpFVreqMeas,
                                /* expected */ tpFVreq,
                                /* loLim    */ (tpFVreq-1.0),
                                /* hiLim    */ (tpFVreq+1.0),
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ "VERBOSE MV Corrected FV at Cal Resistor");

                    }
                }

                if (idxTry == numFVCorr || isSim)
                    break;

                //12. Set TestPin to FVadj.
                FloatM1D chMVAdjFVM1D(pinMLTestCh.GetNumPins(), 0.0);

                utl_IRWFloatM1DIter chMVAdjFVM1DIter(chMVAdjFVM1D, pinItr);

                for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
                    int slot = (*pinItr).GetBoardSlot();

                    *chMVAdjFVM1DIter = chMVAdjFV[slot];
                }

                if (useCustomFV)
                    PD3xDcvUtil::setFVRegWithCal(iPinsTestCh, chMVAdjFVM1D, fvRangeCode, vmidVal, ((modeHVRange) ? VRANGE_25V : VRANGE_12p5V), true);
                else
                    VI.ForceV(pinMLTestCh, chMVAdjFVM1D);
            }

            //15. MI (MIraw) with TestPin and datalog.
            FloatM1D testChMIM1D(pinMLTestCh.GetNumPins(), 0.0);

            VI.ClearMeasurements(pinMLTestCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLTestCh, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLTestCh, testChMIM1D, 0.0);

            utl_IRWFloatM1DIter testChMIM1DIter(testChMIM1D, pinItr);


            //16. Calculate the actual MI (MIcalc) from voltage across CalResistor (MV) and calibrated CalResistor value.
            //17. Datalog error adjusted MI (MIraw + MITestPoint - MIcalc).
            int pinIdx(0);
            for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                bool logStatus(true);

                double chTpMICalcValue = (chMVFV[slot] - measVRcom[slot])/miRangeCalResistor[slot];

                double chTpMICMadj(0.0);
                if ((dcvMode == VERIFY) && useCustomFV)
                    chTpMICMadj = chMVAdjFV[slot]*chMICMCalGain[slot][chan];

                double chTpMI(*testChMIM1DIter);
                double chTpMIAdj= chTpMI + (miExpect - chTpMICalcValue) + chTpMICMadj;

                if(isSim) {
                    chTpMI = miExpect;
                    chTpMIAdj = miAdjExpect;
                    chTpMICalcValue = miAdjExpect;
                }

                logStatus &= GenericDlog::DLog(
                        /* testID   */ miDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ chTpMI,
                        /* expected */ miExpect,
                        /* loLim    */ miLoLimit,
                        /* hiLim    */ miHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ miDlogMsg.c_str());

                status &= GenericDlog::DLog(
                        /* testID   */ miAdjDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ (dcvMode == CALIBRATE) ? chTpMICalcValue : chTpMIAdj,
                        /* expected */ miAdjExpect,
                        /* loLim    */ miAdjLoLimit,
                        /* hiLim    */ miAdjHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ miAdjDlogMsg.c_str());

                status &= logStatus;

                if (dcvMode == CALIBRATE) {
                    int const dataIdx(baseIdx + pinIdx);
                    pinInfoStatusData1D[dataIdx].slot = slot;
                    pinInfoStatusData1D[dataIdx].chNum = chan;
                    pinInfoStatusData1D[dataIdx].expect1D.push_back(chTpMICalcValue);
                    pinInfoStatusData1D[dataIdx].meas1D.push_back(chTpMI);
                    pinInfoStatusData1D[dataIdx].isPass &= logStatus;
                }
            }
        }

        //Disable load bypass and enable load circuit.
        PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE, 0x2, 0x0);
        PD3xDcvUtil::setPmuILenILAdjVrange(iPinsTestCh, PMU_SEQUENTIAL, PMU_IEN_WE, 0x1, 0x0, 0x0);

        //19. Set TestPin FV to 0V (relative to R_Voltage[0V or 2.5V])
        FloatM1D defaultFVM1D(pinMLTestCh.GetNumPins(), 0.0);
        if (useCustomFV)
            PD3xDcvUtil::setFVRegWithCal(iPinsTestCh, defaultFVM1D, fvRangeCode, vmidVal, ((modeHVRange) ? VRANGE_25V : VRANGE_12p5V), true);
        else
            VI.ForceV(pinMLTestCh, 0.0); //if set to 0V -> mode1=0V mode2=2.5V

        //20. Open EXT_SENSE, K_PMU, and K_ADC on MeasVPin channel.
        //21. Open EXT_FORCE on TestPin channel.
        PD3xDcvUtil::setPmuExtSwitch(iPinsTestCh, PMU_PARALLEL, 0x0); //this will only affect PMU IC involved in the the MI (one per slot)

        VI.Disconnect(pinMLTestCh);
        VI.Disconnect(pinMLMeasVCh);
        PD3xDcvUtil::connectChannelSwitch(iPinsMeasVCh, K_ADC | K_PMU, DISCONNECT);

        baseIdx += iPinsTestCh.GetNumPins();
    }

    if (useCustomFV) {
        PD3xDcvUtil::restorePmuVmid(iPins);
        PD3xDcvUtil::setPmuILenILAdjVrange(iPins, PMU_PARALLEL, PMU_VRANGE_SEL_WE, 0x0, 0x0, 0x3);
    }

    if (dcvMode == CALIBRATE) {
        std::set<int> calDataSlots;

        //iterate through each pin stored in vector 
        for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
            int const slot((*it).slot);
            int const chan((*it).chNum);
            chMICalStatus[slot][chan] = (*it).isPass;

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
                    calData.adc.miRail1.accessElement()[iRange][chan].setDArray(coeffs);
                else
                    calData.adc.miRail0.accessElement()[iRange][chan].setDArray(coeffs);

                calDataSlots.insert(slot);
            }
        }

        // write new real cal to hardware
        Core::HWContext hwc;
        for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
            PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

            if (modeHVRange) {
                Core::Resource const & rsrc(calData.adc.miRail1.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.adc.miRail1.writeDataToHw(hwc);
            } else {
                Core::Resource const & rsrc(calData.adc.miRail0.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.adc.miRail0.writeDataToHw(hwc);
            }

            //Do not overwrite CMRR default cal on hw if its diag will be run next
            if (!runMICMTest) {
                if (modeHVRange) {
                    Core::Resource const & rsrc(calData.adc.miCmrrRail1.getManagedRsrcs());
                    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                    calData.adc.miCmrrRail1.writeDataToHw(hwc);
                } else {
                    Core::Resource const & rsrc(calData.adc.miCmrrRail0.getManagedRsrcs());
                    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                    calData.adc.miCmrrRail0.writeDataToHw(hwc);
                }

                //Restore previous Iload Src/Snk Cal when defaulted for FV Cal.
                {
                    Core::Resource const & rsrc(calData.ppmu.fisrc.getManagedRsrcs());
                    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                    calData.ppmu.fisrc.writeDataToHw(hwc);
                }
                {
                    Core::Resource const & rsrc(calData.ppmu.iClampSrc.getManagedRsrcs());
                    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                    calData.ppmu.iClampSrc.writeDataToHw(hwc);
                }
                {
                    Core::Resource const & rsrc(calData.ppmu.fisnk.getManagedRsrcs());
                    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                    calData.ppmu.fisnk.writeDataToHw(hwc);
                }
                {
                    Core::Resource const & rsrc(calData.ppmu.iClampSnk.getManagedRsrcs());
                    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                    calData.ppmu.iClampSnk.writeDataToHw(hwc);
                }
                {
                    Core::Resource const & rsrc(calData.ppmu.fisrcSubRng.getManagedRsrcs());
                    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                    calData.ppmu.fisrcSubRng.writeDataToHw(hwc);
                }
                {
                    Core::Resource const & rsrc(calData.ppmu.iClampSrcSubRng.getManagedRsrcs());
                    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                    calData.ppmu.iClampSrcSubRng.writeDataToHw(hwc);
                }
                {
                    Core::Resource const & rsrc(calData.ppmu.fisnkSubRng.getManagedRsrcs());
                    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                    calData.ppmu.fisnkSubRng.writeDataToHw(hwc);
                }
                {
                    Core::Resource const & rsrc(calData.ppmu.iClampSnkSubRng.getManagedRsrcs());
                    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                    calData.ppmu.iClampSnkSubRng.writeDataToHw(hwc);
                }
            }

        }

    }


    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


bool PD3x_MeasureCurrent::runtestMICM(const utl_IPinML& iPins, int dcvMode, std::map<int,std::map<int,bool>> &chMICalStatus)
{
    double dummyVar(0.0);
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int pwrMode(0);
    int miRange(0);
    double miRangeCurrent(0.0);
    int verbose(0);
    bool runMITest(true);
    int miCalResistor(0);
    bool adjMIOffsetCal(true);
    bool runHalfAllChs(false);
    int measCMSamples(1);
    int numMICMTestPoints(1);
    double tpMICMVoltageHigh(0.0);
    double tpMICMVoltageLow(0.0);
    double tpMICMGain(0.0);
    double tpMICMPercentLimit(0.0);
    double tpMICMOffsetLimit(0.0);

    bool modeHVRange(false);
    int numChGrpToTest(1);
    double fvIClampI(0.0);
    int calResistorForceSw(0);
    int calResistorSenseSw(0);
    double idealCalResistorValue(0.0);
    std::map<int,double> miRangeCalResistor;

    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetTaskParameter("MIRange", miRange, 0);
    DiagSupportLib::GetTaskParameter("MIRangeCurrent", miRangeCurrent, 0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("RunMITest", runMITest);
    DiagSupportLib::GetCharParameter("MICalResistor", miCalResistor);
    DiagSupportLib::GetCharParameter("RunHalfAllChs", runHalfAllChs);
    DiagSupportLib::GetCharParameter("MeasCMSamples", measCMSamples);
    DiagSupportLib::GetCharParameter("NumMICMTestPoints", numMICMTestPoints);
    DiagSupportLib::GetCharParameter("TpMICMVoltageHigh", tpMICMVoltageHigh);
    DiagSupportLib::GetCharParameter("TpMICMVoltageLow", tpMICMVoltageLow);
    DiagSupportLib::GetCharParameter("TpMICMGain", tpMICMGain);

    DiagSupportLib::GetTaskLimits("TpMICMPercentLimit", dummyVar, dummyVar, tpMICMPercentLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpMICMOffsetLimit", dummyVar, dummyVar, tpMICMOffsetLimit, 0.0, 0.0, 0.0);

    if (dcvMode == CALIBRATE)
        DiagSupportLib::GetCharParameter("AdjMIOffsetCal", adjMIOffsetCal);


    std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
    pinInfoStatusData1D.assign(iPins.GetNumPins(), PinInfoStatusData());


    modeHVRange = (pwrMode == 2) ? true : false;
    numChGrpToTest = (runHalfAllChs) ? 2 : 1;
    fvIClampI = 1.0e-3;  //default 1.0 mA

    std::vector<double> testPoints;

    double stepTpMICM = (tpMICMVoltageHigh - tpMICMVoltageLow)/ (numMICMTestPoints-1);

    for (int idxTp = 0; idxTp < numMICMTestPoints; ++idxTp) {
        double tp(tpMICMVoltageLow + idxTp * stepTpMICM);
        testPoints.push_back(tp);
    }


    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    //1. Set PMUs and ADCs to Default state, and Cal Switches to Open.
    VI.ForceV(pins, 0.0);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    getCalResistorData(iPins, miCalResistor, miRangeCalResistor, calResistorForceSw, calResistorSenseSw, idealCalResistorValue);

    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    int baseIdx(0);
    for (int grpIdx = 0; grpIdx < numChGrpToTest; ++grpIdx) {
        const double grpChRatio = 1.0/numChGrpToTest;
        PinGroupFilter filtGrpChs(iPins, PHX_PD3x::MAX_RESOURCES_PER_BOARD, grpChRatio, grpIdx);
        utl_IPinML iPinsGrpChs = filtGrpChs.PinMLGroup();
        PinML pinMLGrpChs(UTL_GetPinMLFromPgid(iPinsGrpChs.GetPgid()));

        if (pinMLGrpChs.GetNumPins() <= 0)
            continue;

        //2. Set MI Range on all channels.
        VI.SetMeasureSamples(pinMLGrpChs, measCMSamples);
        VI.SetMeasureIRange(pinMLGrpChs, miRangeCurrent);
        VI.SetMeasureDelay(pinMLGrpChs, 5.03e-6);

        VIDIAG.ForceDCV(pinMLGrpChs, VI_FORCE_V, 0.0, ((modeHVRange) ? 24.0 : 12.0), fvIClampI);

        VI.Connect(pinMLGrpChs, VI_TO_DUT, VI_MODE_LOCAL);

        //VI.StartMeasure() API call will overwrite DCV settings on the diags.
        //For that reason, the function is called once to force the channel into the chosen measure setting
        //so when the real measurement takes place it will not overwrite DCV settings.
        VI.StartMeasure(pinMLGrpChs, VI_MEASURE_I, VI_MEASURE_AVERAGE);

        PD3xDcvUtil::connectChannelSwitch(iPinsGrpChs, K_ADC, DISCONNECT);
        PD3xDcvUtil::connectChannelSwitch(iPinsGrpChs, K_PMU, CONNECT);

        //5. Repeat for all test points.
        for (int tpIdx = 0; tpIdx < numMICMTestPoints; ++tpIdx) {
            const double tp = testPoints[tpIdx];
            double tpMICMExpect(0.0);
            double tpMICMLoLimit = -(fabs(tp)*tpMICMGain*tpMICMPercentLimit + tpMICMOffsetLimit);
            double tpMICMHiLimit = (fabs(tp)*tpMICMGain*tpMICMPercentLimit + tpMICMOffsetLimit);
            int tpMICMDlogId = 10000*tpIdx + 6000000;


            char tpStr[80];
            sprintf(tpStr, "%g V", tp);
            std::stringstream tpMICMDlogMsg;
            tpMICMDlogMsg << "MI Common Mode @ " << tpStr;

            //3. FV (Mode1: +/-12.5 or Mode2: 0V to 25V divided vy 11 test points) from PMU.
            VI.ForceV(pinMLGrpChs, tp);
            hwc.usDelay().wait(reg.getTag(5000).get()); // wait 5ms

            //4. MI the resulting current datalog.
            FloatM1D tpMICMM1D(pinMLGrpChs.GetNumPins(), 0.0);

            VI.ClearMeasurements(pinMLGrpChs);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLGrpChs, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLGrpChs, tpMICMM1D, 0.0);

            utl_IPinMLIter pinItr;

            utl_IRWFloatM1DIter tpMICMM1DIter(tpMICMM1D, pinItr);

            int pinIdx(0);
            for (pinItr = iPinsGrpChs.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                bool logStatus(true);

                double tpMICM(*tpMICMM1DIter);

                if(isSim)
                    tpMICM = tpMICMExpect;

                logStatus &= GenericDlog::DLog(
                        /* testID   */ tpMICMDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ tpMICM,
                        /* expected */ tpMICMExpect,
                        /* loLim    */ tpMICMLoLimit,
                        /* hiLim    */ tpMICMHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ tpMICMDlogMsg.str().c_str());

                status &= logStatus;

                if (dcvMode == CALIBRATE) {
                    int const dataIdx(baseIdx + pinIdx);
                    pinInfoStatusData1D[dataIdx].slot = slot;
                    pinInfoStatusData1D[dataIdx].chNum = chan;
                    pinInfoStatusData1D[dataIdx].expect1D.push_back(tp);
                    pinInfoStatusData1D[dataIdx].meas1D.push_back(tpMICM);
                    pinInfoStatusData1D[dataIdx].isPass &= logStatus;
                }
            }
        }

        VI.ForceV(pinMLGrpChs, 0.0);

        VI.SetClampsI(pinMLGrpChs, 0.0e-3);

        VI.Disconnect(pinMLGrpChs);
        VI.InitializeMeasure(pinMLGrpChs);

        baseIdx += iPinsGrpChs.GetNumPins();
    }


    //6. Create a linear fit of the data.
    //7. Write linear fit gain (CMRR to CM cal register) and use offset to adjust MI Cal offset.
    if (dcvMode == CALIBRATE) {
        std::set<int> calDataSlots;
        int iRange(-1);

        switch (miRange) {
            case 0:
                iRange = MI_RANGE_4UA;
                break;
            case 1:
                iRange = MI_RANGE_40UA;
                break;
            case 2:
                iRange = MI_RANGE_400UA;
                break;
            case 3:
                iRange = MI_RANGE_4MA;
                break;
            default:
                iRange = -1;
                break;
        }

        //iterate through each pin stored in vector 
        for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
            int const slot((*it).slot);
            int const chan((*it).chNum);
            bool isMIPass(false);
            //if MI and MI CM pin passed then calculate and update coefficients 
            if (runMITest)
                isMIPass = (chMICalStatus[slot][chan] && (*it).isPass);
            else
                isMIPass = (*it).isPass;

            if (!(*it).meas1D.empty() && isMIPass) {

                double miCMGainCal(0.0);
                double miCMOffsetCal(0.0);

                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

                // compute gain and offset using the linear regression
                // Note: the measured and expected input parameter are inverted to get the correct calibration coefficients
                if (!ComputeLinearRegression((*it).expect1D, (*it).meas1D, miCMGainCal, miCMOffsetCal))
                    return false;

                ///std::cout << "Slot = " << slot << " Chan = " << chan << " miCMGainCal = " << miCMGainCal << " miCMOffsetCal = " <<  miCMOffsetCal << std::endl;

                if (adjMIOffsetCal) {
                    //Adjust the MI Offset and Gain with the value of MI CM offset and gain from linear regression
                    double miOffsetCal(0.0);
                    double miGainCal(0.0);
                    if (modeHVRange) {
                        miOffsetCal = calData.adc.miRail1.accessElement()[iRange][chan].getD(0);
                        miGainCal = calData.adc.miRail1.accessElement()[iRange][chan].getD(1);
                    } else {
                        miOffsetCal = calData.adc.miRail0.accessElement()[iRange][chan].getD(0);
                        miGainCal = calData.adc.miRail0.accessElement()[iRange][chan].getD(1);
                    }

                    miOffsetCal -= miCMOffsetCal;
                    miGainCal = 1/(1/miGainCal - miRangeCalResistor[slot]*miCMGainCal);

                    if (modeHVRange) {
                        calData.adc.miRail1.accessElement()[iRange][chan].setD(miOffsetCal, 0);
                        calData.adc.miRail1.accessElement()[iRange][chan].setD(miGainCal, 1);
                    } else {
                        calData.adc.miRail0.accessElement()[iRange][chan].setD(miOffsetCal, 0);
                        calData.adc.miRail0.accessElement()[iRange][chan].setD(miGainCal, 1);
                    }

                }

                if (modeHVRange)
                    calData.adc.miCmrrRail1.accessElement()[iRange][chan].setD(-miCMGainCal, 0);
                else
                    calData.adc.miCmrrRail0.accessElement()[iRange][chan].setD(-miCMGainCal, 0);

                calDataSlots.insert(slot);

            }
        }

        // write new real cal to hardware
        Core::HWContext hwc;
        for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
            PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

            if (modeHVRange) {
                Core::Resource const & rsrc(calData.adc.miCmrrRail1.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.adc.miCmrrRail1.writeDataToHw(hwc);
            } else {
                Core::Resource const & rsrc(calData.adc.miCmrrRail0.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.adc.miCmrrRail0.writeDataToHw(hwc);
            }

            if (modeHVRange) {
                Core::Resource const & rsrc(calData.adc.miRail1.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.adc.miRail1.writeDataToHw(hwc);
            } else {
                Core::Resource const & rsrc(calData.adc.miRail0.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.adc.miRail0.writeDataToHw(hwc);
            }

            //Restore previous Iload Src/Snk Cal when defaulted for FV Cal.
            {
                Core::Resource const & rsrc(calData.ppmu.fisrc.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.fisrc.writeDataToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.iClampSrc.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.iClampSrc.writeDataToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.fisnk.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.fisnk.writeDataToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.iClampSnk.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.iClampSnk.writeDataToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.fisrcSubRng.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.fisrcSubRng.writeDataToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.iClampSrcSubRng.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.iClampSrcSubRng.writeDataToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.fisnkSubRng.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.fisnkSubRng.writeDataToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.iClampSnkSubRng.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.iClampSnkSubRng.writeDataToHw(hwc);
            }

        }   
    }
    //To avoid timeout message, make sure PE_BUSY is waited for
    PD3xDcvUtil::checkBusyStatus(iPins, "PE_BUSY", 10000, "Wait for PE_BUSY");


    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_MeasureCurrent::Execute(const utl_IPinML& iPins)
{
    int dcvModeInt(0);
    int pwrMode(0);
    bool runMITest(true);
    bool runMICMTest(true);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetCharParameter("RunMITest", runMITest);
    DiagSupportLib::GetCharParameter("RunMICMTest", runMICMTest);

    DcvMode dcvMode((DcvMode)dcvModeInt);
    switch (dcvMode) {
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

            if (runMITest) {
                if (pwrMode == 2) {
                    Core::Resource const & rsrc(calData.adc.miRail1.getManagedRsrcs());
                    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                    calData.adc.miRail1.writeDefaultsToHw(hwc);
                } else {
                    Core::Resource const & rsrc(calData.adc.miRail0.getManagedRsrcs());
                    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                    calData.adc.miRail0.writeDefaultsToHw(hwc);
                }
            }

            if (pwrMode == 2) {
                Core::Resource const & rsrc(calData.adc.miCmrrRail1.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.adc.miCmrrRail1.writeDefaultsToHw(hwc);
            } else {
                Core::Resource const & rsrc(calData.adc.miCmrrRail0.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.adc.miCmrrRail0.writeDefaultsToHw(hwc);
            }

            //Default Iload Src/Snk to get consistent results for FV output.
            {
                Core::Resource const & rsrc(calData.ppmu.fisrc.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.fisrc.writeDefaultsToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.iClampSrc.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.iClampSrc.writeDefaultsToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.fisnk.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.fisnk.writeDefaultsToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.iClampSnk.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.iClampSnk.writeDefaultsToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.fisrcSubRng.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.fisrcSubRng.writeDefaultsToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.iClampSrcSubRng.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.iClampSrcSubRng.writeDefaultsToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.fisnkSubRng.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.fisnkSubRng.writeDefaultsToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.iClampSnkSubRng.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.iClampSnkSubRng.writeDefaultsToHw(hwc);
            }

        }  // for SlotItr
    }

    IntM1D boardRev;
    isRev3orAbove = true;
    LTXC::PD3x::RuntimeManager::Reference().getBoardRevision(iPins, boardRev);
    isRev3orAbove = boardRev.AnyGreaterOrEqual(3);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    std::map<int,std::map<int,bool>> chMICalStatus; // indexed by slot and channel; track if channel MI cal passed to determine if MI CM should update MI offset and MI CM gain cal

    if (runMITest)
        runtestMI(iPins, dcvMode, chMICalStatus);   // pass the full pin list

    if (runMICMTest)
        runtestMICM(iPins, dcvMode, chMICalStatus);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_MeasureCurrent::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (useCustomFV) {
        PD3xDcvUtil::restorePmuVmid(iPins);
        PD3xDcvUtil::setPmuILenILAdjVrange(iPins, PMU_PARALLEL, PMU_VRANGE_SEL_WE, 0x0, 0x0, 0x3);
    }

    //Disable load bypass and enable load circuit.
    PD3xDcvUtil::setPmuFBLoadBP(iPins, PMU_PARALLEL, PMU_LOAD_BP_WE, 0x0, 0x0);
    PD3xDcvUtil::setPmuILenILAdjVrange(iPins, PMU_PARALLEL, PMU_IEN_WE, 0x1, 0x0, 0x0);

    //25. Set TestPin FV to 0V (relative to R_Voltage[0V or 2.5V])
    VI.ForceV(pins, 0.0);

    //26. Open K_PMU, and K_ADC on all channels.
    VI.Disconnect(pins);
    VI.InitializeMeasure(pins);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    //27. Open EXT_FORCE and EXT_SENSE on all PMU channels.
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    //28. Set PMUs and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);
}
