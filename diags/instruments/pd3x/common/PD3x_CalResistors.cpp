
/**************************************************************************
 * (c) Copyright 2020, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_CalResistors.h
//
// Purpose: 
//
// History:
//          02/25/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include <algorithm>
#include <SYSTEMDiag.h>  //for UTL_SYSTEMDIAG access
#include "dev/PinGroupFilter.h"
#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Resource::Instrument
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"

#include "../cal/PD3x_Cal_TestID_Registry.h"  // for PD3x_cal_Registry
#include "../verify/PD3x_Vrf_TestID_Registry.h"    // for PD3x_vrf_Registry
#include "instrument_generic/generic/Instrument.h" // for Instrument
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"        // for SlotRsrcIter
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "DcvPmu.h"
#include "UnisonDlog.h"
#include "UTLDelayManager.h"
#include "PD3x_DiagUtil.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "PD3x_CalResistors.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


PD3x_CalResistors::PD3x_CalResistors()
{
    regValToResValVec.push_back(ResInfo(RES_200,   R24P9F | R24P9S, 200.0,  DcvMeter::DCVM_1K_OHM,   0.001,  4e-3)); // 200 Ohms
    regValToResValVec.push_back(ResInfo(RES_100,   R100F  | R100S,  100.0,  DcvMeter::DCVM_1K_OHM,   0.001,  4e-3)); // 100 Ohms
    regValToResValVec.push_back(ResInfo(RES_499,   R499F  | R499S,  499.0,  DcvMeter::DCVM_1K_OHM,   0.001,  4e-3 )); // 499 Ohms
    regValToResValVec.push_back(ResInfo(RES_2p37K, R2K37F | R2K37S, 2.37e3, DcvMeter::DCVM_10K_OHM,  0.01,   400e-6)); // 2.37 KOhms
    regValToResValVec.push_back(ResInfo(RES_10p2K, R10K2F | R10K2S, 10.2e3, DcvMeter::DCVM_100K_OHM, 0.1,    40e-6)); // 10.2 KOhms
    regValToResValVec.push_back(ResInfo(RES_47p5K, R47K5F | R47K5S, 47.5e3, DcvMeter::DCVM_100K_OHM, 0.1,    40e-6)); // 47.5 KOhms
    regValToResValVec.push_back(ResInfo(RES_200K,  R200KF | R200KS, 200e3,  DcvMeter::DCVM_1M_OHM,   1.0,    4e-6)); // 200 KOhms
    regValToResValVec.push_back(ResInfo(RES_953K,  R953KF | R953KS, 953e3,  DcvMeter::DCVM_1M_OHM,   1.0,    4e-6)); // 953 KOhms
}

bool PD3x_CalResistors::getRegValFromResVal(double resVal, ResInfo & resInfo)
{
    bool found(false);
    for (std::vector<ResInfo>::iterator itr(regValToResValVec.begin()); itr != regValToResValVec.end() && !found; ++itr) {
        if (resVal == itr->resVal) {
            found = true;
            resInfo = *itr;
        }
    }
    return found;
}

bool PD3x_CalResistors::runtest(const utl_IPinML& iPins, int dcvMode)
{
    bool status(true);
    bool logStatus(true);
    bool isSim(TesterBusIf::isSimMode());
    const int numResistors(8); // this is the number of resistor to be calibrated
    int numResToCal(8); // this is the number of resistor that can be calibrated

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    utl_IPinMLIter pinItr;

    std::vector<ResInfo> resTestPoints;
    std::vector<double> measExpects;
    std::vector<double> measLoLimits;
    std::vector<double> measHiLimits;
    std::vector<double> specExpects;
    std::vector<double> specLoLimits;
    std::vector<double> specHiLimits;

    int verbose(0);
    double dummyVar(0.0);
    double measPercentLimit(0.0);
    double specPercentLimit(0.0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetTaskLimits("MeasPercentLimit", dummyVar, dummyVar, measPercentLimit, 0, 0, 0);
    DiagSupportLib::GetTaskLimits("SpecPercentLimit", dummyVar, dummyVar, specPercentLimit, 0, 0, 0);

    double measBaseLimit(0.0);
    double specBaseLimit(0.0);
    ResInfo resInfo;

    std::string resBaseStr("CalResistor");
    for (int resIdx = 1; resIdx <= numResistors; ++resIdx) {
        std::stringstream resNumStr;
        std::string resStr(resBaseStr);
        double valResistor(0.0);
        resNumStr << resIdx;
        resStr += resNumStr.str();
        DiagSupportLib::GetTaskParameter(resStr.c_str(), valResistor, 0.0);

        if (!getRegValFromResVal(valResistor, resInfo))
            continue;

        measBaseLimit = valResistor * measPercentLimit;
        resTestPoints.push_back(resInfo);
        measExpects.push_back(valResistor);
        measLoLimits.push_back(valResistor - measBaseLimit);
        measHiLimits.push_back(valResistor + measBaseLimit);
        if (dcvMode == VERIFY) {
            specBaseLimit = valResistor * specPercentLimit;
            specExpects.push_back(0.0);
            specLoLimits.push_back(-specBaseLimit);
            specHiLimits.push_back( specBaseLimit);
        }

    }
    numResToCal = resTestPoints.size();
    int const measValDlogIdBase(10);
    int const specValDlogIdBase(100);

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);
    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    // iterate per cage. S2S aligns the slots within a cage to each others.
    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());

    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        //int const cageNum((*cageItr).first);
        const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

        // get per slot PinML 
        PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;

        g_dcv_meter->meter_reset();

        // Iterate over slots
        for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
            utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 
            PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
            int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

            // Cal1/Vrf1. Open R_2P5V and close R_0V and R_COM_LS switches.
            PD3xDcvUtil::connectResistorSwitch(iPinsPerSlot, R_2P5V, DISCONNECT);
            PD3xDcvUtil::connectResistorSwitch(iPinsPerSlot, R_0V | R_COM_LS, CONNECT);

            // Cal2/Vrf2. Connect 4-port DMM resistance measurement to HF, LF, HS, and LS.
            g_dcv_meter->ConnectDVMResistance(slot, true);
            PD3xDcvUtil::connectCalBusToBackplane(iPinsPerSlot, HF | LF | HS | LS, CONNECT);

            int measValDlogId(measValDlogIdBase);
            int specValDlogId(specValDlogIdBase);

            for (int idx = 0; idx < numResToCal; ++idx) {
                ResInfo const &resTestPoint(resTestPoints[idx]);
                double const measExpect(measExpects[idx]);
                double const measLoLimit(measLoLimits[idx]);
                double const measHiLimit(measHiLimits[idx]);

                // config measure resistance
                if (!isSim) {
                    g_dcv_meter->set_meter_config(
                            DcvMeter::DCVM_FOUR_RES,
                            resTestPoint.dmmMeasRange,
                            DcvMeter::DCVM_FAST_RATE,
                            resTestPoint.dmmMeasResolution);
                }

                measValDlogId += 10;

                char tpStr[80];
                sprintf(tpStr, " @ TP %g Ohms and irange %g A", resTestPoint.resVal, resTestPoint.irange);
                std::stringstream measValDlogMsg;
                measValDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Meas Value" << (tpStr);

                // Cal3/Vrf3: Close R24P9_F and R24P9_S switches to connect the 24.9 resistor for measurement.
                PD3xDcvUtil::connectResistorSwitch(iPinsPerSlot, resTestPoint.regVal, CONNECT);

                // Delay 10 mS for DVM to settle before measuring
                hwc.usDelay().wait(reg.getTag(10000).get()); 

                // Cal4. Measure resistance and save.
                // Vrf4. Measure resistance, save, and calculate delta=verify-cal.
                double dmmMeas(0.0);
                g_dcv_meter->make_meter_measurement(dmmMeas, measExpect);
                if (isSim)
                    dmmMeas = measExpect;

                logStatus &= GenericDlog::DLog(
                        /* testID   */ measValDlogId,
                        /* slot     */ slot,
                        /* chan     */ 0,
                        /* value    */ dmmMeas,
                        /* expected */ measExpect,
                        /* loLim    */ measLoLimit,
                        /* hiLim    */ measHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_OHM,
                        /* comment  */ measValDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                status &= logStatus;
                if (dcvMode == CALIBRATE && logStatus) {
                    PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));
                    calData.resistor.accessElement()[resTestPoint.resNum].setD(dmmMeas);
                }

                if (dcvMode == VERIFY) {
                    double const specExpect(specExpects[idx]);
                    double const specLoLimit(specLoLimits[idx]);
                    double const specHiLimit(specHiLimits[idx]);

                    specValDlogId += 10;
                    std::stringstream specValDlogMsg;
                    specValDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Spec Value" << (tpStr);

                    PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));
                    double const &resCal(calData.resistor.getElement()[resTestPoint.resNum].getD());
                    double const specVal(dmmMeas - resCal);
                    logStatus = GenericDlog::DLog(
                            /* testID   */ specValDlogId,
                            /* slot     */ slot,
                            /* chan     */ 0,
                            /* value    */ specVal,
                            /* expected */ specExpect,
                            /* loLim    */ specLoLimit,
                            /* hiLim    */ specHiLimit,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_OHM,
                            /* comment  */ specValDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                    status &= logStatus;
                }
                // Cal5/Vrf5. Open R24P9_F and R24P9_S switches.
                PD3xDcvUtil::connectResistorSwitch(iPinsPerSlot, resTestPoint.regVal, DISCONNECT);

                // Cal6/Vrf6. Repeat steps 3 to 5 for the other 4 resistor values (100, 2.37K, 10.2K, and 200K ohms).
                // Cal7/Vrf7. Open 200K_F and 200K_S switches. This should be done in Cal5/Vrf5
            }

            // Cal8/Vrf8. Open R_COM_LS switch.
            PD3xDcvUtil::connectResistorSwitch(iPins, R_COM_LS, DISCONNECT);

            // Cal9/Vrf9. Disconnect DMM.
            PD3xDcvUtil::connectCalBusToBackplane(iPinsPerSlot, HF | LF | HS | LS, DISCONNECT);
            g_dcv_meter->DisconnectDVM(slot); // disconnect meter
        } // for (slotItr = slotPinGrpBySlotMap.begin
    } // for (cageItr = cagePinGrpBy1Map

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_CalResistors::Execute(const utl_IPinML& iPins)
{
    int dcvModeInt(0);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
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

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins, dcvMode);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_CalResistors::TaskCleanup(const utl_IPinML& iPins)
{
    PD3xDcvUtil::connectResistorSwitch(iPins, AllResistors | R_2P5V | R_COM_LS, DISCONNECT);
    PD3xDcvUtil::connectCalBusToBackplane(iPins, HF | LF | HS | LS, DISCONNECT);
}

