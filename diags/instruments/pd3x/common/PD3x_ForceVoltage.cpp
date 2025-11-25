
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
// Module: PD3x_ForceVoltage.cpp
//
// Purpose: Force Voltage chk, cal, and vrf tasks for PMUs.
//
// History:
//          03/27/2020 Hossein Moghadam  Rev. 1.0  Created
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
#include "config/phx_pd3x/PD3xGlobals.h"
#include "PD3x_DiagUtil.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "PD3x_ForceVoltage.h"
#include "vi/diag/VIDiag.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


bool PD3x_ForceVoltage::runtest(const utl_IPinML& iPins, int dcvMode)
{
    double dummyVar(0.0);
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int pwrMode(0);
    bool fvInitCal(false);
    int verbose(0);
    bool runHalfAllChs(false);
    double mvRangeVoltage(6.0);
    int measSamples(1);
    double tpFVLow(0.0);
    double tpFVMid(0.0);
    double tpFVHigh(0.0);
    int numTestPoints(2);
    int fvRangeCode(0);

    double tpFVPercentLimit(0.0);
    double tpFVOffsetLimit(0.0);

    int numChGrpToTest(1);
    double fvIClampI(0.0);
    int vmidVal(0x0);
    double fvMidPoint(0.0);
    int testIdOffset(0);

    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetTaskParameter("FVInitCal", fvInitCal, false);
    DiagSupportLib::GetTaskParameter("FVCalForMI", fvCalForMI, false);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("RunHalfAllChs", runHalfAllChs);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("TpFVLow", tpFVLow);
    DiagSupportLib::GetCharParameter("TpFVHigh", tpFVHigh);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);

    if (fvCalForMI)
        DiagSupportLib::GetCharParameter("FVRangeCode", fvRangeCode);

    DiagSupportLib::GetTaskLimits("TpFVPercentLimit", dummyVar, dummyVar, tpFVPercentLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpFVOffsetLimit", dummyVar, dummyVar, tpFVOffsetLimit, 0.0, 0.0, 0.0);

    if (!fvCalForMI && !isRev3orAbove && (dcvMode == VERIFY)) {
        DiagSupportLib::GetTaskLimits("TpFVOffsetLimitRev2", dummyVar, dummyVar, tpFVOffsetLimit, 0.0, 0.0, 0.0);
        testIdOffset = 500;
    }

    std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
    pinInfoStatusData1D.assign(iPins.GetNumPins(), PinInfoStatusData());

    numChGrpToTest = (runHalfAllChs) ? 2 : 1;
    vmidVal = (pwrMode == 2) ? 0xA : 0x0;
    fvMidPoint = (fvCalForMI) ? 0.0 : PMU_DCV_MID_RANGE[pwrMode];

    std::vector<double> testPoints;

    //Mid point from char param is only used when the number of testpoints is three; otherwise, it is ignored.
    if (dcvMode == CHECKER && numTestPoints == 3) {

        DiagSupportLib::GetCharParameter("TpFVMid", tpFVMid);

        testPoints.push_back(tpFVLow);
        testPoints.push_back(tpFVMid);
        testPoints.push_back(tpFVHigh);

    } else {

        double stepTp = (tpFVHigh - tpFVLow)/ (numTestPoints - 1);

        for (int idx = 0; idx < numTestPoints; ++idx) {
            double tp(tpFVLow + idx * stepTp);
            testPoints.push_back(tp);
        }
    }

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    //1. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    VI.InitializeMeasure(pins);
    fvIClampI = (dcvMode == CHECKER) ? 4.095e-3 : 1.0e-3;  //default 4.095 mA
    VIDIAG.ForceDCV(pins, VI_FORCE_V, 0.0, mvRangeVoltage, fvIClampI);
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
        VI.SetMeasureIRange(pinMLGrpChs, 4.0e-3);

        //3. Set ADC MV to (Mode1: +/- 12.5V or Mode2: 0V-25V) Range.
        VI.SetMeasureSamples(pinMLGrpChs, measSamples);
        VI.SetMeasureVRange(pinMLGrpChs, mvRangeVoltage);
        VI.SetMeasureDelay(pinMLGrpChs, 10e-6);

        //4. Close K_PMU and K_PMU for all channels.
        VI.Connect(pinMLGrpChs, VI_TO_DUT, VI_MODE_LOCAL);

        if (fvCalForMI) {
            PD3xDcvUtil::setPmuILenILAdjVrange(iPinsGrpChs, PMU_SEQUENTIAL, PMU_VRANGE_SEL_WE, 0x0, 0x0, fvRangeCode);
            PD3xDcvUtil::setPmuVmid(iPinsGrpChs, vmidVal);
        }
        hwc.usDelay().wait(reg.getTag(5000).get()); // wait 5ms

        //7. Repeat 5 to 6 for all Voltages.
        for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
            const double tp = testPoints[tpIdx];
            double tpFVExpect(tp);
            double tpFVLoLimit = tp - (fabs(tp-fvMidPoint)*tpFVPercentLimit + tpFVOffsetLimit);
            double tpFVHiLimit = tp + (fabs(tp-fvMidPoint)*tpFVPercentLimit + tpFVOffsetLimit);
            int tpFVDlogId = 1000*tpIdx+testIdOffset;


            char tpStr[80];
            sprintf(tpStr, "%g V", tp);
            std::stringstream tpFVDlogMsg;
            tpFVDlogMsg << "FV @ " << tpStr;

            //5. FV with PMU on all channels.
            FloatM1D tpM1D(pinMLGrpChs.GetNumPins(), tp);

            if (fvCalForMI)
                PD3xDcvUtil::setFVRegWithCal(iPinsGrpChs, tpM1D, fvRangeCode, vmidVal, ((pwrMode == 2) ? VRANGE_25V : VRANGE_12p5V), (dcvMode == VERIFY));
            else
                VI.ForceV(pinMLGrpChs, tp);

            hwc.usDelay().wait(reg.getTag(6000).get()); // wait 6ms

            //6. MV with ADC on all channels.
            FloatM1D tpFVM1D(pinMLGrpChs.GetNumPins(), 0.0);

            VI.ClearMeasurements(pinMLGrpChs);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLGrpChs, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLGrpChs, tpFVM1D, 0.0);

            utl_IPinMLIter pinItr;

            utl_IRWFloatM1DIter tpFVM1DIter(tpFVM1D, pinItr);

            int pinIdx(0);
            for (pinItr = iPinsGrpChs.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                bool logStatus(true);

                double tpFV(*tpFVM1DIter);

                if(isSim)
                    tpFV = tpFVExpect;

                logStatus &= GenericDlog::DLog(
                        /* testID   */ tpFVDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ tpFV,
                        /* expected */ tpFVExpect,
                        /* loLim    */ tpFVLoLimit,
                        /* hiLim    */ tpFVHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ tpFVDlogMsg.str().c_str());

                status &= logStatus;

                if (dcvMode == CALIBRATE) {
                    int const dataIdx(baseIdx + pinIdx);
                    pinInfoStatusData1D[dataIdx].slot = slot;
                    pinInfoStatusData1D[dataIdx].chNum = chan;
                    pinInfoStatusData1D[dataIdx].expect1D.push_back(tp);
                    pinInfoStatusData1D[dataIdx].meas1D.push_back(tpFV);
                    pinInfoStatusData1D[dataIdx].isPass &= logStatus;
                }
            }

        }

        VI.InitializeMeasure(pinMLGrpChs);
        VIDIAG.ForceDCV(pinMLGrpChs, VI_FORCE_V, 0.0, mvRangeVoltage, 0.0); //set to 0mA Iclamp to reduce stress on power supplies
        VI.Disconnect(pinMLGrpChs);

        baseIdx += iPinsGrpChs.GetNumPins();
    }

    if (dcvMode == CALIBRATE) {
        std::set<int> calDataSlots;
        int vRange(-1);

        vRange = (pwrMode == 2) ? VRANGE_25V : VRANGE_12p5V;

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

                //TODO: temporary default for MT. Evans until offset problem is solved in newer version of IC
                std::vector<double> coeffsDflt1D;
                coeffsDflt1D.push_back(0.0);//offset
                coeffsDflt1D.push_back(1.0);//gain
                coeffsDflt1D.push_back(0.0);//c2
                coeffsDflt1D.push_back(0.0);//c3

                if (!fvCalForMI) {
                    if (vRange == VRANGE_25V) {
                        coeffsDflt1D[0] = pmuFvM2DftlMtEvansC0;
                        coeffsDflt1D[1] = pmuFvM2DftlMtEvansC1;
                    } else {
                        coeffsDflt1D[0] = pmuFvM1DftlMtEvansC0;
                        coeffsDflt1D[1] = pmuFvM1DftlMtEvansC1;
                    }
                }

                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

                // compute gain and offset using the linear regression
                if (!CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, coeffsDflt1D))
                    return false;

                Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.


                if (fvCalForMI) {
                    calData.ppmu.fvCalMI.accessElement()[vRange][chan].setDArray(coeffs);
                } else {
                    //FV, Vref, VclampH, VlampL will share the same cal coefficients
                    calData.ppmu.fv.accessElement()[vRange][chan].setDArray(coeffs);
                    calData.ppmu.vref.accessElement()[vRange][chan].setDArray(coeffs);
                    calData.ppmu.vClampH.accessElement()[vRange][chan].setDArray(coeffs);
                    calData.ppmu.vClampL.accessElement()[vRange][chan].setDArray(coeffs);
                }
            }
        }

        // write new real cal to hardware
        Core::HWContext hwc;
        for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
            PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

            //Restore previous Iload Src/Snk Cal when defaulted for FV Cal.
            if (fvInitCal) {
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

            {
                Core::Resource const & rsrc(calData.ppmu.fv.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.fv.writeDataToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.vref.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.vref.writeDataToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.vClampH.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.vClampH.writeDataToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.vClampL.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.vClampL.writeDataToHw(hwc);
            }

        }
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_ForceVoltage::Execute(const utl_IPinML& iPins)
{
    int dcvModeInt(0);
    bool fvInitCal(false);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
    DiagSupportLib::GetTaskParameter("FVInitCal", fvInitCal, false);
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

            //Default Iload Src/Snk to get consistent results for initial FV cal.
            //Final FV cal will use calibrated Iload values to get better accuracy.
            if (fvInitCal) {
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
            }

            {
                Core::Resource const & rsrc(calData.ppmu.fv.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.fv.writeDefaultsToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.vref.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.vref.writeDefaultsToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.vClampH.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.vClampH.writeDefaultsToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.ppmu.vClampL.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.ppmu.vClampL.writeDefaultsToHw(hwc);
            }

        }  // for SlotItr
    }

    IntM1D boardRev;
    isRev3orAbove = true;
    LTXC::PD3x::RuntimeManager::Reference().getBoardRevision(iPins, boardRev);
    isRev3orAbove = boardRev.AnyGreaterOrEqual(3);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins, dcvModeInt);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_ForceVoltage::TaskCleanup(const utl_IPinML& iPins)
{
    if (fvCalForMI) {
        PD3xDcvUtil::restorePmuVmid(iPins);
        PD3xDcvUtil::setPmuILenILAdjVrange(iPins, PMU_PARALLEL, PMU_VRANGE_SEL_WE, 0x0, 0x0, 0x3);
    }

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    // TODO: put back this line and remove the next line when FW supports power consumption
    //VI.SetClampsI(pins, 4.096e-3);
    VI.SetClampsI(pins, 2.048e-3);

    //8. Set PMU FV to 0V on all channels
    VI.ForceV(pins, 0.0);

    //9. Open K_PMU and K_PMU for all channels.
    //10. Set PMUs, and ADCs to Default state and Cal Switches to Open.
    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);
}
