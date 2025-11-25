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
// Module: PD3x_CurrentLoad.cpp
//
// Purpose: Performs Current Load chk, cal, and vrf tasks.
//
// History:
//          04/13/2020 Hossein Moghadam  Rev. 1.0  Created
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
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "genericDlog.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"              // PD3x registers
#include "config/phx_pd3x/PD3xGlobals.h"
#include "PD3x_DiagUtil.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "PD3x_CurrentLoad.h"
#include "vi/diag/VIDiag.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;

namespace {

    void fillTpVector(std::vector<double> &testPoints, double firstTp, double lastTp, int numTestPoints) {

        double stepTp = (lastTp - firstTp)/ (numTestPoints - 1);

        if (numTestPoints <= 1)
            stepTp = 0.0;

        for (int idx = 0; idx < numTestPoints; ++idx) {
            double tp(firstTp + idx * stepTp);
            testPoints.push_back(tp);
        }
    }

}

bool PD3x_CurrentLoad::runtest(const utl_IPinML& iPins, int dcvMode, bool preCalMode)
{
    double dummyVar(0.0);
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int pwrMode(0);
    int iloadSrcSink(0);
    double miRangeCurrent(0.0);
    int verbose(0);
    int measSamples(1);
    double fvLoadVoltage(0.0);
    double vrefVoltage(0.0);
    double tpIloadHigh(0.0);
    double tpIloadLow(0.0);
    int numTestPoints(3);
    double tpIloadHighSub(0.0);
    double tpIloadLowSub(0.0);
    int numTestPointsSub(0);
    double tpIloadPercentLimit(0.0);
    double tpIloadOffsetLimit(0.0);

    int vRange(-1);
    bool isIloadSrc(true);
    double invFactor(1.0);
    const int numChGrpToTest(2);
    double tpIloadHighPreCal(0.0);
    double tpIloadLowPreCal(400.0e-6);
    const int numTestPointsPreCal(5);
    int tpIloadPreCalDlogId(0);
    int zeroPointPreCalTpVal(numTestPointsPreCal-1);
    std::map<int,std::map<int,double>> zeroPointPreCalMeas; //slot, channel, value

    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetTaskParameter("IloadSrcSink", iloadSrcSink, 0);
    DiagSupportLib::GetTaskParameter("MIRangeCurrent", miRangeCurrent, 0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("FVLoadVoltage", fvLoadVoltage);
    DiagSupportLib::GetCharParameter("VrefVoltage", vrefVoltage);
    DiagSupportLib::GetCharParameter("TpIloadHigh", tpIloadHigh);
    DiagSupportLib::GetCharParameter("TpIloadLow", tpIloadLow);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);

    if (dcvMode != CHECKER) {
        DiagSupportLib::GetCharParameter("TpIloadHighSub", tpIloadHighSub);
        DiagSupportLib::GetCharParameter("TpIloadLowSub", tpIloadLowSub);
        DiagSupportLib::GetCharParameter("NumTestPointsSub", numTestPointsSub);
    }

    if (preCalMode) {
        //During PreCal nullify the normal testpoints run by zeroing the number of testpoints variables
        numTestPoints = 0;
        numTestPointsSub = 0;
        tpIloadPreCalDlogId = 9100000;
    }

    DiagSupportLib::GetTaskLimits("TpIloadPercentLimit", dummyVar, dummyVar, tpIloadPercentLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpIloadOffsetLimit", dummyVar, dummyVar, tpIloadOffsetLimit, 0.0, 0.0, 0.0);

    std::vector<PinInfoStatusData> pinInfoStatusData1DHigh;// holds pin data for high current values
    pinInfoStatusData1DHigh.assign(iPins.GetNumPins(), PinInfoStatusData());
    std::vector<PinInfoStatusData> pinInfoStatusData1DLow;// holds pin data for low current values
    pinInfoStatusData1DLow.assign(iPins.GetNumPins(), PinInfoStatusData());

    vRange = (pwrMode == 2) ? VRANGE_25V : VRANGE_12p5V;

    isIloadSrc = (iloadSrcSink == 1) ? true : false;

    //The Isrc/Isnk hardware can only handle positive values. The firmware applies cal on absolute values
    //of the values passed to ForceI API. To avoid erratic behavior when calibration is applied,
    //the absolute value of expected and measured value have to be used for calibration coefficient calculation
    //This variable will invert negative numbers to get positive numbers for expected and measured values.
    invFactor = (!isIloadSrc) ? -1.0 : 1.0;

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    std::vector<double> testPoints;

    if (dcvMode != CALIBRATE) {
        fillTpVector(testPoints, tpIloadLowSub, tpIloadHighSub, numTestPointsSub);
        fillTpVector(testPoints, tpIloadLow, tpIloadHigh, numTestPoints);
    } else {
        fillTpVector(testPoints, tpIloadLow, tpIloadHigh, numTestPoints);
        fillTpVector(testPoints, tpIloadLowSub, tpIloadHighSub, numTestPointsSub);
    }

    if (preCalMode)
        fillTpVector(testPoints, invFactor*tpIloadLowPreCal, invFactor*tpIloadHighPreCal, numTestPointsPreCal);

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    //1. Set PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    int baseIdx(0);
    for (int grpIdx = 0; grpIdx < numChGrpToTest; ++grpIdx) {
        const double grpChRatio = 1.0/numChGrpToTest;
        PinGroupFilter filtGrpChs(iPins, PHX_PD3x::MAX_RESOURCES_PER_BOARD, grpChRatio, grpIdx);
        utl_IPinML iPinsGrpChs = filtGrpChs.PinMLGroup();
        PinML pinMLGrpChs(UTL_GetPinMLFromPgid(iPinsGrpChs.GetPgid()));

        if (pinMLGrpChs.GetNumPins() <= 0)
            continue;

        //2. Set all PMU channels to MI mode 4mA Range.
        VI.SetMeasureIRange(pinMLGrpChs, miRangeCurrent);
        VI.SetMeasureSamples(pinMLGrpChs, measSamples);

        //3. Open K_ADC and K_PMU on all channels.
        VI.Connect(pinMLGrpChs, VI_TO_DUT, VI_MODE_LOCAL);
        PD3xDcvUtil::connectChannelSwitch(iPinsGrpChs, K_ADC | K_PMU, DISCONNECT);

        //4. Close EXT_FORCE on all PMU Channels.
        PD3xDcvUtil::setPmuExtSwitch(iPinsGrpChs, PMU_SEQUENTIAL, PMU_CON_EF);

        //5. Set IL-Adj to minimum value 0.8. Already done.

        //11. Repeat 6 to 10 with the two channels groups setting reversed.
        for (int idxPinRole = 0; idxPinRole < 2; ++idxPinRole) {

            PinGroupFilter filtGrpTestChs(iPinsGrpChs, 2, idxPinRole);
            utl_IPinML iPinsTestChs = filtGrpTestChs.PinMLGroup();
            PinML pinMLTestChs(UTL_GetPinMLFromPgid(iPinsTestChs.GetPgid()));

            PinGroupFilter filtGrpLoadChs(iPinsGrpChs, 2, ((idxPinRole+1)%2));
            utl_IPinML iPinsLoadChs = filtGrpLoadChs.PinMLGroup();
            PinML pinMLLoadChs(UTL_GetPinMLFromPgid(iPinsLoadChs.GetPgid()));

            //6. For LoadPins (odd) channels, set FV(Vref) (Mode1: 0V or Mode2: 12.5), and Iload set to +/-4mA acting as clamps, respectively.
            VI.ForceV(pinMLLoadChs, fvLoadVoltage);
            VI.ForceV(pinMLTestChs, fvLoadVoltage); //this sets the pe_fvref register for test channels so the MI CMRR cal is applied correctly MI measurements.

            //7. For TestPins (even) channels, set V-ref.
            VIDIAG.ForceDCV(pinMLTestChs, VI_FORCE_I, 10.0e-6, miRangeCurrent, vrefVoltage, vrefVoltage);//VI.ForceI(pinMLTestChs, 0.0); TODO: Put the customer API call back when it is no longer limited by 2mA max current
            VI.SetClampsV(pinMLTestChs, vrefVoltage, vrefVoltage);

            //VI.StartMeasure() API call will overwrite DCV settings on the diags.
            //For that reason, the function is called once to force the channel into the chosen measure setting
            //so when the real measurement takes place it will not overwrite DCV settings.
            VI.StartMeasure(pinMLTestChs, VI_MEASURE_I, VI_MEASURE_AVERAGE);

            //Enable load bypass and disable load circuit.
            PD3xDcvUtil::setPmuILenILAdjVrange(iPinsLoadChs, PMU_SEQUENTIAL, PMU_IEN_WE, 0x0, 0x0, 0x0);
            PD3xDcvUtil::setPmuFBLoadBP(iPinsLoadChs, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE, 0x2, 0x1);

            PD3xDcvUtil::setPmuFBLoadBP(iPinsTestChs, PMU_SEQUENTIAL, PMU_SEL_FB_WE, 0x0, 0x0);

            //9. Repeat 7-8 for all test points.
            for (int tpIdx = 0; tpIdx < testPoints.size(); ++tpIdx) {
                const double tp = testPoints[tpIdx];

                double tpIloadExpect(tp);
                double tpIloadLoLimit = tp - (fabs(tp)*tpIloadPercentLimit + tpIloadOffsetLimit);
                double tpIloadHiLimit = tp + (fabs(tp)*tpIloadPercentLimit + tpIloadOffsetLimit);
                int tpIloadDlogId = 1000*tpIdx+tpIloadPreCalDlogId;

                char tpIloadStr[80];
                sprintf(tpIloadStr, "%.6f mA", tp*1000.0);
                std::stringstream tpIloadDlogMsg;
                tpIloadDlogMsg << ((preCalMode) ? "Pre Cal " : "") << "Current Load " << "@ " << tpIloadStr;

                //7. For TestPins (even) channels, set Iload.
                VIDIAG.ForceDCV(pinMLTestChs, VI_FORCE_I, tp, miRangeCurrent, vrefVoltage, vrefVoltage);//VI.ForceI(pinMLTestChs, tp); TODO: Put the customer API call back when it is no longer limited by 2mA max current
                hwc.usDelay().wait(reg.getTag(6000).get()); // wait 5ms


                //8. MI on TestPins channels, it should +/- 1mA (ILoadH).
                FloatM1D tpIloadM1D(pinMLTestChs.GetNumPins(), 0.0);

                VI.ClearMeasurements(pinMLTestChs);//Clear measurement buffer/fifo 
                ///VI.StartMeasure(pinMLTestChs, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                VIDIAG.StartMeasureDCV(pinMLTestChs, VI_MEASURE_I, VI_MEASURE_AVERAGE, (fabs(tp) < 400.1e-6 ? 400.0e-6 : 4.0e-3), measSamples, 10.0e-6);
                VI.ReadMeasureAverage(pinMLTestChs, tpIloadM1D, 0.0);

                utl_IPinMLIter pinItr;

                utl_IRWFloatM1DIter tpIloadM1DIter(tpIloadM1D, pinItr);

                int pinIdx(0);
                for (pinItr = iPinsTestChs.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel();
                    bool logStatus(true);

                    double tpIload(*tpIloadM1DIter);

                    if(isSim)
                        tpIload = tpIloadExpect;

                    logStatus &= GenericDlog::DLog(
                            /* testID   */ tpIloadDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ tpIload,
                            /* expected */ tpIloadExpect,
                            /* loLim    */ tpIloadLoLimit,
                            /* hiLim    */ tpIloadHiLimit,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ tpIloadDlogMsg.str().c_str());

                    status &= logStatus;

                    if (dcvMode == CALIBRATE && !preCalMode) {
                        int const dataIdx(baseIdx + pinIdx);
                        //Remove any test point that is not within specified range from cal coefficient calculation
                        //to get better calibration and improve accuracy
                        double absMeas(invFactor*tpIload);
                        double absExpect(invFactor*tp);
                        if (30.0e-6 < absMeas && absMeas < 4.32e-3) {
                            pinInfoStatusData1DHigh[dataIdx].slot = slot;
                            pinInfoStatusData1DHigh[dataIdx].chNum = chan;
                            pinInfoStatusData1DHigh[dataIdx].isPass &= logStatus;
                            pinInfoStatusData1DHigh[dataIdx].expect1D.push_back(absExpect);
                            pinInfoStatusData1DHigh[dataIdx].meas1D.push_back(absMeas);
                        }
                        if (3.0e-6 < absMeas && absMeas <= 100.0e-6) { 
                            pinInfoStatusData1DLow[dataIdx].slot = slot;
                            pinInfoStatusData1DLow[dataIdx].chNum = chan;
                            pinInfoStatusData1DLow[dataIdx].isPass &= logStatus;
                            pinInfoStatusData1DLow[dataIdx].expect1D.push_back(absExpect);
                            pinInfoStatusData1DLow[dataIdx].meas1D.push_back(absMeas);
                        }
                    }
                    if (dcvMode == CALIBRATE && preCalMode) {
                        int const dataIdx(baseIdx + pinIdx);
                        //Remove any test point that is not within specified range from cal coefficient calculation
                        //to get better calibration and improve accuracy
                        double absMeas(invFactor*tpIload);
                        double absExpect(invFactor*tp);
                        if (3.0e-6 < absMeas && absMeas < 4.32e-3) {
                            pinInfoStatusData1DLow[dataIdx].slot = slot;
                            pinInfoStatusData1DLow[dataIdx].chNum = chan;
                            pinInfoStatusData1DLow[dataIdx].isPass &= logStatus;
                            pinInfoStatusData1DLow[dataIdx].expect1D.push_back(absExpect);
                            pinInfoStatusData1DLow[dataIdx].meas1D.push_back(absMeas);
                        }
                        if (tpIdx == zeroPointPreCalTpVal)
                            zeroPointPreCalMeas[slot][chan] = absMeas;
                    }
                }
            }

            //Disable load bypass and enable load circuit.
            PD3xDcvUtil::setPmuFBLoadBP(iPinsLoadChs, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE, 0x2, 0x0);
            PD3xDcvUtil::setPmuILenILAdjVrange(iPinsLoadChs, PMU_SEQUENTIAL, PMU_IEN_WE, 0x1, 0x0, 0x0);

            VI.SetMeasureIRange(pinMLTestChs, miRangeCurrent); //ensure load channels are set to 4mA when testing the other half of channels

            baseIdx += iPinsTestChs.GetNumPins();
        }

        //Disable load bypass and enable load circuit.
        PD3xDcvUtil::setPmuFBLoadBP(iPinsGrpChs, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE, 0x2, 0x0);
        PD3xDcvUtil::setPmuILenILAdjVrange(iPinsGrpChs, PMU_SEQUENTIAL, PMU_IEN_WE, 0x1, 0x0, 0x0);

        //11. Set all channels to Vref(FV) 0V and Iload to 0mA.
        VI.SetClampsV(pinMLGrpChs, 0.0, 0.0);
        VI.ForceI(pinMLGrpChs, 0.0);

        VI.ForceV(pinMLGrpChs, 0.0);

        //12. Open EXT_FORCE on all channels.
        PD3xDcvUtil::setPmuExtSwitch(iPinsGrpChs, PMU_SEQUENTIAL, 0x0);

        //13. Set PMUs and ADCs to Default state.
        VI.InitializeMeasure(pinMLGrpChs);
        VI.Disconnect(pinMLGrpChs);
    }


    if (dcvMode == CALIBRATE && !preCalMode) {
        std::set<int> calDataSlots;

        //iterate through each pin stored in vector 
        for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1DLow.begin(); it != pinInfoStatusData1DLow.end(); ++it) {
            int const slot((*it).slot);
            int const chan((*it).chNum);

            if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 

                calDataSlots.insert(slot);

                std::vector<double> coeffs1D;
                coeffs1D.push_back(0.0);//offset
                coeffs1D.push_back(1.0);//gain
                coeffs1D.push_back(0.0);//c2
                coeffs1D.push_back(0.0);//c3

                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

                // compute gain and offset using the linear regression
                if (!CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D)) {
                    GenericDlog::DLogFailMessage(slot, chan+1, 0,"Low calibration calculation error.","");
                    continue;
                }

                //fisrc, fisnk, iClampSrc, iClampSnk will share the same cal coefficients
                Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.

                if (isIloadSrc) {
                    calData.ppmu.fisrc.accessElement()[vRange][chan].setDArray(coeffs);
                    calData.ppmu.iClampSrc.accessElement()[vRange][chan].setDArray(coeffs);
                } else {
                    calData.ppmu.fisnk.accessElement()[vRange][chan].setDArray(coeffs);
                    calData.ppmu.iClampSnk.accessElement()[vRange][chan].setDArray(coeffs);
                }
            }
        }

        //iterate through each pin stored in vector 
        for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1DHigh.begin(); it != pinInfoStatusData1DHigh.end(); ++it) {
            int const slot((*it).slot);
            int const chan((*it).chNum);

            if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 

                calDataSlots.insert(slot);

                std::vector<double> coeffs1D;
                coeffs1D.push_back(0.0);//offset
                coeffs1D.push_back(1.0);//gain
                coeffs1D.push_back(0.0);//c2
                coeffs1D.push_back(0.0);//c3

                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

                // compute gain and offset using the linear regression
                if (!CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D)) {
                    GenericDlog::DLogFailMessage(slot, chan+1, 0,"High calibration calculation error.","");
                    continue;
                }

                //fisrc, fisnk, iClampSrc, iClampSnk will share the same cal coefficients
                Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.

                if (isIloadSrc) {
                    calData.ppmu.fisrcSubRng.accessElement()[vRange][chan].setDArray(coeffs);
                    calData.ppmu.iClampSrcSubRng.accessElement()[vRange][chan].setDArray(coeffs);
                } else {
                    calData.ppmu.fisnkSubRng.accessElement()[vRange][chan].setDArray(coeffs);
                    calData.ppmu.iClampSnkSubRng.accessElement()[vRange][chan].setDArray(coeffs);
                }
            }
        }

        // write new real cal to hardware
        Core::HWContext hwc;
        for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
            PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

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


    if (dcvMode == CALIBRATE && preCalMode) {
        std::set<int> calDataSlots;

        //iterate through each pin stored in vector 
        for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1DLow.begin(); it != pinInfoStatusData1DLow.end(); ++it) {
            int const slot((*it).slot);
            int const chan((*it).chNum);

            if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 

                calDataSlots.insert(slot);

                double preCalGain(1.0);
                double preCalOffset(0.0);

                // compute gain and offset using the linear regression
                if (!ComputeLinearRegression((*it).expect1D, (*it).meas1D, preCalGain, preCalOffset)) {
                    GenericDlog::DLogFailMessage(slot, chan+1, 0,"Pre-Cal calibration calculation error.","");
                    continue;
                }

                double preCalIloadOffset(-(zeroPointPreCalMeas[slot][chan]+10.0e-6)); //zero current output by the value at programmed 0mA

                if (preCalOffset < -120.0e-6)
                    preCalIloadOffset = -0.8*preCalOffset;//the channel zeroes too early (below 120uA value), then set offset to force non zero

                if (verbose & SUPPORT_INFO)
                    std::cout << "Slot = " << slot << " Chan = " << chan << " preCalGain = " << preCalGain << " preCalOffset = " <<  preCalOffset << " preCalIloadOffset = " <<  preCalIloadOffset << std::endl;

                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

                if (isIloadSrc)
                    calData.dac.chanDacIol.accessElement()[vRange][chan].setD(preCalIloadOffset, 0);
                else
                    calData.dac.chanDacIoh.accessElement()[vRange][chan].setD(preCalIloadOffset, 0);

            }
        }


        // write new real cal to hardware
        Core::HWContext hwc;
        for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
            PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

            {
                Core::Resource const & rsrc(calData.dac.chanDacIoh.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.dac.chanDacIoh.writeDataToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.dac.chanDacIol.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.dac.chanDacIol.writeDataToHw(hwc);
            }

        }
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_CurrentLoad::Execute(const utl_IPinML& iPins)
{
    int dcvModeInt(0);
    int iloadSrcSink(0);
    bool runPreCal(false);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
    DiagSupportLib::GetTaskParameter("IloadSrcSink", iloadSrcSink, 0);

    DcvMode dcvMode((DcvMode)dcvModeInt);

    if (dcvMode == CALIBRATE)
        DiagSupportLib::GetCharParameter("RunPreCal", runPreCal);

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
            if (runPreCal) {
                Core::Resource const & rsrc(calData.dac.chanDacIoh.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.dac.chanDacIoh.writeDefaultsToHw(hwc);
            }
            if (runPreCal) {
                Core::Resource const & rsrc(calData.dac.chanDacIol.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.dac.chanDacIol.writeDefaultsToHw(hwc);
            }

        }  // for SlotItr
    }

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    if (runPreCal)
        runtest(iPins, dcvMode, true);   // pass the full pin list

    runtest(iPins, dcvMode);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_CurrentLoad::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //Disable load bypass and enable load circuit.
    PD3xDcvUtil::setPmuFBLoadBP(iPins, PMU_PARALLEL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE, 0x2, 0x0);
    PD3xDcvUtil::setPmuILenILAdjVrange(iPins, PMU_PARALLEL, PMU_IEN_WE, 0x0, 0x0, 0x0); //Note: normally disconnect would disable Active Loads at disconnect call but will not do so if called a second time in a row wihout connect call preceding it.

    //11. Set all channels to Vref(FV) 0V and Iload to 0mA.
    VI.SetClampsV(pins, 0.0, 0.0);
    VI.ForceI(pins, 0.0);

    VI.ForceV(pins, 0.0);

    //12. Open EXT_FORCE on all channels.
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    //13. Set PMUs and ADCs to Default state.
    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);
}
