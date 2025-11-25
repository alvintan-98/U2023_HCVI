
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
// Module: PD3x_MeasureCurrentChk.cpp
//
// Purpose: Force Voltage chk, cal, and vrf tasks for PMUs.
//
// History:
//          04/20/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD3x_Chk_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "../common/PD3x_DiagUtil.h"
#include "PD3x_MeasureCurrentChk.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


namespace {

    double pmuMIRangePathResistance(double irng, bool isSensePath, int &monVposCode)
    {
        double swResValue(0.0);
        double refResValue(0.0);
        double swExtForceResValue(0.0);
        double swExtSenseResValue(0.0);
        double totalResPathValue(0.0);

        if (irng <= 4.4e-6) {
            swResValue = 650.0;
            refResValue = 250000.0;
            monVposCode = 0x3;
        } else if (irng <= 44.0e-6) {
            swResValue = 650.0;
            refResValue = 25000.0;
            monVposCode = 0x4;
        } else if (irng <= 440.0e-6) {
            swResValue = 300.0;
            refResValue = 2500.0;
            monVposCode = 0x5;
        } else if (irng <= 4.4e-3) {
            swResValue = 65.0;
            refResValue = 250.0;
            monVposCode = 0x6;
        } else 
            return 0.0;

        swExtForceResValue = 150.0;
        swExtSenseResValue = 1200.0;

        totalResPathValue = swResValue + refResValue;
        totalResPathValue += (isSensePath) ? swExtSenseResValue : swExtForceResValue;

        return totalResPathValue;
    }
}



bool PD3x_MeasureCurrentChk::runtest(const utl_IPinML& iPins)
{
    double dummyVar(0.0);
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    double mvRangeVoltage(0.0);
    double miRangeCurrent(0.0);
    int verbose(0);
    int measSamples(1);
    double fvRefVoltage(0.0);
    bool useSensePath(false);
    int numTestPoints(1);
    double tpMIHigh(0.0);
    double tpMILow(0.0);
    double tpMIPercentLimit(0.0);
    double tpMIOffsetLimit(0.0);
    double tpMIAdjPercentLimit(0.0);
    double tpMIAdjOffsetLimit(0.0);

    int extSwMIPath(0);
    double miPathResistance(0.0);
    double miRangeUnits(0.0);
    int vposCode = 0x0;
    std::string miRangeUnitsName("");

    DiagSupportLib::GetTaskParameter("MVRangeVoltage", mvRangeVoltage, 0);
    DiagSupportLib::GetTaskParameter("MIRangeCurrent", miRangeCurrent, 0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("FVRefVoltage", fvRefVoltage);
    DiagSupportLib::GetCharParameter("UseSensePath", useSensePath);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("TpMIHigh", tpMIHigh);
    DiagSupportLib::GetCharParameter("TpMILow", tpMILow);

    DiagSupportLib::GetTaskLimits("TpMIPercentLimit", dummyVar, dummyVar, tpMIPercentLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpMIOffsetLimit", dummyVar, dummyVar, tpMIOffsetLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpMIAdjPercentLimit", dummyVar, dummyVar, tpMIAdjPercentLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpMIAdjOffsetLimit", dummyVar, dummyVar, tpMIAdjOffsetLimit, 0.0, 0.0, 0.0);

    extSwMIPath = (useSensePath) ? PMU_CON_ES : PMU_CON_EF;
    miPathResistance = pmuMIRangePathResistance(miRangeCurrent, useSensePath, vposCode);
    miRangeUnits = (miRangeCurrent < 1.0e-3) ? 1.0e6 : 1.0e3;
    miRangeUnitsName = (miRangeCurrent < 1.0e-3) ? "uA" : "mA";

    std::vector<double> testPoints;

    if (numTestPoints <= 1) {
        testPoints.push_back(tpMILow);
    } else {
        double stepTpMI = (tpMIHigh - tpMILow)/ (numTestPoints - 1);

        for (int idxTp = 0; idxTp < numTestPoints; ++idxTp) {
            double tp(tpMILow + idxTp * stepTpMI);
            testPoints.push_back(tp);
        }
    }

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    //1. Set PMUs and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    //Set a resistor path.
    VI.SetMeasureIRange(pins, miRangeCurrent);

    for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
        const double tp = testPoints[tpIdx];

        double tpMIExpect = tp;
        double tpMILoLimit = tp - (fabs(tp)*tpMIPercentLimit + tpMIOffsetLimit);
        double tpMIHiLimit = tp + (fabs(tp)*tpMIPercentLimit + tpMIOffsetLimit);
        int tpMIDlogId = 10000*tpIdx;

        double tpMIAdjExpect = tp;
        double tpMIAdjLoLimit = tp - (fabs(tp)*tpMIAdjPercentLimit + tpMIAdjOffsetLimit);
        double tpMIAdjHiLimit = tp + (fabs(tp)*tpMIAdjPercentLimit + tpMIAdjOffsetLimit);
        int tpMIAdjDlogId = tpMIDlogId + 1000;

        std::stringstream tpMIDriveDlogMsg;
        std::stringstream tpMILoadDlogMsg;
        std::stringstream tpMIAdjDriveDlogMsg;
        std::stringstream tpMIAdjLoadDlogMsg;

        char tpStr[80];
        sprintf(tpStr, "%.6f ", miRangeUnits*fabs(tp));
        tpMIDriveDlogMsg << "MI @ " << tpStr << miRangeUnitsName;

        sprintf(tpStr, "%.6f ", -miRangeUnits*fabs(tp));
        tpMILoadDlogMsg << "MI @ " << tpStr << miRangeUnitsName;

        sprintf(tpStr, "%.6f ", miRangeUnits*fabs(tp));
        tpMIAdjDriveDlogMsg << "MI Error Adjusted @ " << tpStr << miRangeUnitsName;

        sprintf(tpStr, "%.6f ", -miRangeUnits*fabs(tp));
        tpMIAdjLoadDlogMsg << "MI Error Adjusted @ " << tpStr << miRangeUnitsName;

        //14. Repeat previous step but switch the setting between odd and even channel.
        for (int idxChRole = 0; idxChRole < 2; ++idxChRole) {

            for (int chIdx = 0; chIdx < PHX_PD3x::MAX_RESOURCES_PER_SEGMENT; chIdx+=2) {
                //2. Select two channels (even[load] and odd[drive]) on each segment of the board).
                PinGroupFilter filtGrpSegDriveCh(iPins, PHX_PD3x::MAX_RESOURCES_PER_SEGMENT, (chIdx+idxChRole));
                utl_IPinML iPinsSegDriveCh = filtGrpSegDriveCh.PinMLGroup();
                PinML pinMLSegDriveCh(UTL_GetPinMLFromPgid(iPinsSegDriveCh.GetPgid()));

                PinGroupFilter filtGrpSegLoadCh(iPins, PHX_PD3x::MAX_RESOURCES_PER_SEGMENT, (chIdx+1-idxChRole));
                utl_IPinML iPinsSegLoadCh = filtGrpSegLoadCh.PinMLGroup();
                PinML pinMLSegLoadCh(UTL_GetPinMLFromPgid(iPinsSegLoadCh.GetPgid()));

                PinML pinMLSegsCh = (idxChRole == 0) ? (pinMLSegDriveCh+pinMLSegLoadCh) : (pinMLSegLoadCh+pinMLSegDriveCh); //this will make channels datalog in order
                utl_IPinML iPinsSegsCh = UTL_GetInternalPinML(pinMLSegsCh);

                //Skip if load or drive pin is missing.
                if ((iPinsSegDriveCh.GetNumPins() <= 0) || (iPinsSegLoadCh.GetNumPins() <= 0))
                    continue;

                std::map<int,std::map<int,double>> segChPairDeltaMV; //indexed by slot and channel pair number; saves voltage difference across channel pair sense resistor

                double tpFVreq = tp * 2.0*miPathResistance + fvRefVoltage;

                //Close EXT_FORCE/EXT_SENSE before configuring channels
                PD3xDcvUtil::setPmuExtSwitch(iPinsSegsCh, PMU_SEQUENTIAL, 0x0);

                VI.Connect(pinMLSegsCh, VI_TO_DUT, VI_MODE_LOCAL);

                //VI.StartMeasure() API call will overwrite DCV settings on the diags.
                //For that reason, the function is called once to force the channel into the chosen measure setting
                //so when the real measurement takes place it will not overwrite DCV settings.
                VI.StartMeasure(pinMLSegsCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);

                //4. On odd channels FV from PMU (on V-Load feedback mode).
                VI.ForceV(pinMLSegLoadCh, fvRefVoltage);

                //5. On even channels FV to get a current half of the MI Range from even to odd channel (on V-Load feedback mode to achieve half-scale on twice the MI sense resistor pat).
                VI.ForceV(pinMLSegDriveCh, tpFVreq);
                hwc.usDelay().wait(reg.getTag(5000).get()); // wait 5ms

                //Set disable load circuit and enable load bypass for MI Tests.
                PD3xDcvUtil::setPmuILenILAdjVrange(iPinsSegsCh, PMU_SEQUENTIAL, PMU_IEN_WE, 0x0, 0x0, 0x0);
                PD3xDcvUtil::setPmuFBLoadBP(iPinsSegsCh, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE, 0x1, 0x1);

                //6. On even/odd channels, close K_PMU and K_ADC.
                PD3xDcvUtil::connectChannelSwitch(iPinsSegsCh, K_ADC | K_PMU, CONNECT);

                //7. Set odd/even channels to MV voltage.
                VI.SetMeasureSamples(pinMLSegsCh, measSamples);
                VI.SetMeasureVRange(pinMLSegsCh, mvRangeVoltage);

                FloatM1D segsChsMVM1D(pinMLSegsCh.GetNumPins(), 1.0);

                VI.ClearMeasurements(pinMLSegsCh);//Clear measurement buffer/fifo 
                VI.StartMeasure(pinMLSegsCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.ReadMeasureAverage(pinMLSegsCh, segsChsMVM1D, 0.0);


                utl_IPinMLIter pinItr;

                utl_IRWFloatM1DIter segsChsMVM1DIter(segsChsMVM1D, pinItr);

                for (pinItr = iPinsSegsCh.Begin(); !pinItr.End(); ++pinItr) {
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel();

                    bool isDriveCh = ((chan%2) == idxChRole);
                    int pairNum = chan/2;

                    double segChsMV(*segsChsMVM1DIter);

                    if ((chan%2) == 1) {
                        segChPairDeltaMV[slot][pairNum] -= segChsMV;
                        segChPairDeltaMV[slot][pairNum] *= (isDriveCh) ? -1.0 : 1.0; //delta MV = VDrive - Vload
                    } else {
                        segChPairDeltaMV[slot][pairNum] = segChsMV;
                    }

                    if (verbose & SUPPORT_INFO) {

                        double mvAcrossRes = tpFVreq - fvRefVoltage;

                        if(isSim) {
                            segChsMV = (isDriveCh) ? tpFVreq : fvRefVoltage;
                            segChPairDeltaMV[slot][pairNum] = mvAcrossRes;
                        }

                        if (isDriveCh) {

                            status &= GenericDlog::DLog(
                                    /* testID   */ tpMIDlogId+5000,
                                    /* slot     */ slot,
                                    /* chan     */ chan+1,
                                    /* value    */ segChsMV,
                                    /* expected */ tpFVreq,
                                    /* loLim    */ (tpFVreq-1.0),
                                    /* hiLim    */ (tpFVreq+1.0),
                                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                    /* units    */ DCV::DLOG_UNIT_VOLT,
                                    /* comment  */ "VERBOSE FV at Drive channel");
                        } else {

                            status &= GenericDlog::DLog(
                                    /* testID   */ tpMIDlogId+6000,
                                    /* slot     */ slot,
                                    /* chan     */ chan+1,
                                    /* value    */ segChsMV,
                                    /* expected */ fvRefVoltage,
                                    /* loLim    */ (fvRefVoltage-1.0),
                                    /* hiLim    */ (fvRefVoltage+1.0),
                                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                    /* units    */ DCV::DLOG_UNIT_VOLT,
                                    /* comment  */ "VERBOSE FV at Load channel");
                        }

                        if ((chan%2) == 1) { //only datalog after all data in channel pair has been accounted in calculation

                            status &= GenericDlog::DLog(
                                    /* testID   */ tpMIDlogId+7000,
                                    /* slot     */ slot,
                                    /* chan     */ chan+1,
                                    /* value    */ segChPairDeltaMV[slot][pairNum],
                                    /* expected */ mvAcrossRes,
                                    /* loLim    */ (mvAcrossRes-1.0),
                                    /* hiLim    */ (mvAcrossRes+1.0),
                                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                    /* units    */ DCV::DLOG_UNIT_VOLT,
                                    /* comment  */ "VERBOSE MV across sense resistors of paired channels");
                        }
                    }
                }

                //VI.StartMeasure() API call will overwrite DCV settings on the diags.
                //For that reason, the function is called once to force the channel into the chosen measure setting
                //so when the real measurement takes place it will not overwrite DCV settings.
                VI.StartMeasure(pinMLSegsCh, VI_MEASURE_I, VI_MEASURE_AVERAGE);

                //Disable load circuit and enable load bypass again because changing to measure type (MV/MI) will cause
                //the the firmware to switch setting and overwrite previous PMU settings.
                PD3xDcvUtil::setPmuILenILAdjVrange(iPinsSegsCh, PMU_SEQUENTIAL, PMU_IEN_WE, 0x0, 0x0, 0x0);
                PD3xDcvUtil::setPmuFBLoadBP(iPinsSegsCh, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE, 0x1, 0x1);

                //HW engineering says switching in hot may not be a problem here
                //8. On even/odd channels, open K_PMU and K_ADC.
                PD3xDcvUtil::connectChannelSwitch(iPinsSegsCh, K_ADC | K_PMU, DISCONNECT);

                //3. Set all channels for MI (any Range).
                VI.SetMeasureIRange(pins, miRangeCurrent);

                //9. On even/odd channels, close EXT_FORCE switch.
                PD3xDcvUtil::setPmuExtSwitch(iPinsSegsCh, PMU_SEQUENTIAL, extSwMIPath);

                hwc.usDelay().wait(reg.getTag(250).get()); // wait 250us TODO: temporary fix introduced with back-to-back register writes 


                //10. MI on all channels and datalog measurements.
                //11. Datalog error from ideal target MI measurement (deltaMV/R[2(senseResistor+switchResistors+EXT_FORCE Resistors on block diagram)]).
                FloatM1D segsChsMIM1D(pinMLSegsCh.GetNumPins(), 0.0);

                VI.ClearMeasurements(pinMLSegsCh);//Clear measurement buffer/fifo 
                VI.StartMeasure(pinMLSegsCh, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                VI.ReadMeasureAverage(pinMLSegsCh, segsChsMIM1D, 0.0);

                utl_IRWFloatM1DIter segsChsMIM1DIter(segsChsMIM1D, pinItr);

                for (pinItr = iPinsSegsCh.Begin(); !pinItr.End(); ++pinItr) {
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel();

                    bool isDriveCh = ((chan%2) == idxChRole);
                    int pairNum = chan/2;
                    double miCalcValue = segChPairDeltaMV[slot][pairNum]/(2.0*miPathResistance);

                    double miExpect(0.0);
                    double miLoLimit(0.0);
                    double miHiLimit(0.0);
                    double miDlogId(0);
                    std::string miDlogMsg("");

                    double miAdjExpect(0.0);
                    double miAdjLoLimit(0.0);
                    double miAdjHiLimit(0.0);
                    double miAdjDlogId(0);
                    std::string miAdjDlogMsg("");

                    if (isDriveCh) {
                        miExpect = tpMIExpect;
                        miLoLimit = tpMILoLimit;
                        miHiLimit = tpMIHiLimit;
                        miDlogId = tpMIDlogId;
                        miDlogMsg = tpMIDriveDlogMsg.str();

                        miAdjExpect = tpMIAdjExpect;
                        miAdjLoLimit = tpMIAdjLoLimit;
                        miAdjHiLimit = tpMIAdjHiLimit;
                        miAdjDlogId = tpMIAdjDlogId;
                        miAdjDlogMsg = tpMIAdjDriveDlogMsg.str();
                    } else { //load side measures the same as driver but opposite direction
                        miExpect = -tpMIExpect;
                        miLoLimit = -tpMIHiLimit;
                        miHiLimit = -tpMILoLimit;
                        miDlogId = tpMIDlogId + 2000000;
                        miDlogMsg = tpMILoadDlogMsg.str();

                        miAdjExpect = -tpMIAdjExpect;
                        miAdjLoLimit = -tpMIAdjHiLimit;
                        miAdjHiLimit = -tpMIAdjLoLimit;
                        miAdjDlogId = tpMIAdjDlogId + 2000000;
                        miAdjDlogMsg = tpMIAdjLoadDlogMsg.str();
                        miCalcValue *= -1.0;
                    }

                    double segChsMI(*segsChsMIM1DIter);
                    double segChsMIAdj= *segsChsMIM1DIter + (miExpect - miCalcValue);

                    if(isSim) {
                        segChsMI = miExpect;
                        segChsMIAdj = miAdjExpect;
                    }

                    status &= GenericDlog::DLog(
                            /* testID   */ miDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ segChsMI,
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
                            /* value    */ segChsMIAdj,
                            /* expected */ miAdjExpect,
                            /* loLim    */ miAdjLoLimit,
                            /* hiLim    */ miAdjHiLimit,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ miAdjDlogMsg.c_str());

                }

                //12. Force 0V on all channels.
                VI.ForceV(pinMLSegsCh, fvRefVoltage);

                //13. Open EXT_FORCE.
                PD3xDcvUtil::setPmuExtSwitch(iPinsSegsCh, PMU_SEQUENTIAL, 0x0);

                //Set PMU to disconnect state.
                VI.Disconnect(pinMLSegsCh);
            }
        }

    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_MeasureCurrentChk::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_MeasureCurrentChk::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //15. Set PMUs and ADCs to Default state.
    VI.ForceV(pins, 0.0);

    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    //Disable load bypass and enable load circuit.
    PD3xDcvUtil::setPmuFBLoadBP(iPins, PMU_PARALLEL, PMU_LOAD_BP_WE, 0x0, 0x0);
    PD3xDcvUtil::setPmuILenILAdjVrange(iPins, PMU_PARALLEL, PMU_IEN_WE, 0x1, 0x0, 0x0);

    VI.Disconnect(pins);
    VI.InitializeMeasure(pins);

}
