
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
// Module: PSM5_HSI2xPathResistance.cpp
//
// Purpose: Measures the resistance of instrument's path connection cables. 
//
// History:
//          08/10/2021 Anthony Thongkham  Rev. 1.0  Created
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
#include "PSM5_DiagUtil.h"
#include "PSM5_HSI2xPathResistance.h"
#include "PSM_TestID_Registry.h"
#include "PSM5_Dlog.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;

bool PSM5_HSI2xPathResistance::runtest(const utl_IPinML& iPins)
{
    PinML pins;
    PinML pinsA;
    PinML pinsB;
    if (skipPsm5Check) {
        validSlots.clear(); // skip slot validation since iPins contain the pins of this instrument

        // filter out unused channels
        const PinML allViPins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidOrderViPinML(iPins, allViPins, Psm5DiagUtil::Hsi2x, validSlots, pins, pinsA, pinsB, skipPsm5Check);
    } else {
        const char *pinList;
        DCVAPI::DiagSupportAPI::GetCharParameter("PinList", pinList);
        // Due to a bug in GetCharParameter, must copy the string to a temp buffer
        // before calling GetCharParameter again.
        pinListBuff = std::string(pinList);
        PinML allViPins(pinListBuff.c_str());

        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("SlotList", slotList);
        std::string const slotListBuff(slotList);
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);
        // 2. Separate pins into two pin groups (A and B)
        Psm5DiagUtil::GetValidOrderViPinML(iPins, allViPins, Psm5DiagUtil::Hsi2x, validSlots, pins, pinsA, pinsB, skipPsm5Check);
    }

    if (pins.GetNumPins() <= 0 || pinsA.GetNumPins() <= 0 || pinsB.GetNumPins() <= 0) {
        statusPSM5Cage[0] = statusPSM5Cage[1] = false;
        return false;
    }
    utl_IPinML iPinsA(UTL_GetInternalPinML(pinsA));
    utl_IPinML iPinsB(UTL_GetInternalPinML(pinsB));

    int verbose(0);
    double vforce(0.0);
    double fvRange(0.0);
    double iforce(0.0);
    double fiRange(0.0);
    double mvRange(0.0);
    double miRange(0.0);
    double iclampMin(0.0);
    double iclampMax(0.0);
    double vclampMin(0.0);
    double vclampMax(0.0);
    double vExpect(0.0);
    double vLowLimit(0.0);
    double vHighLimit(0.0);
    double iExpect(0.0);
    double iLowLimit(0.0);
    double iHighLimit(0.0);
    double rExpect(0.0);
    double rLowLimit(0.0);
    double rHighLimit(0.0);
    int measSamples(1);
    int const chAbPairResDlogId(0);
    bool const isSim(TesterBusIf::isSimMode());

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Vforce", vforce);
    DiagSupportLib::GetCharParameter("FvRange", fvRange);
    DiagSupportLib::GetCharParameter("Iforce", iforce);
    DiagSupportLib::GetCharParameter("FiRange", fiRange);
    DiagSupportLib::GetCharParameter("MvRange", mvRange);
    DiagSupportLib::GetCharParameter("MiRange", miRange);
    DiagSupportLib::GetCharParameter("IclampMin", iclampMin);
    DiagSupportLib::GetCharParameter("IclampMax", iclampMax);
    DiagSupportLib::GetCharParameter("VclampMin", vclampMin);
    DiagSupportLib::GetCharParameter("VclampMax", vclampMax);
    DiagSupportLib::GetTaskParameter("MeasSamples", measSamples, 0);
    DiagSupportLib::GetTaskLimits("Voltage", vExpect, vLowLimit, vHighLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("Current", iExpect, iLowLimit, iHighLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("PathResistance", rExpect, rLowLimit, rHighLimit, 0.0, 0.0, 0.0);

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    // 3. Initialize measure, connect, gate on, set measure samples,
    // and set measure samples (8)
    VI.InitializeMeasure(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureSamples(pins, measSamples);
    // Force 0A to set fiRange (25mA) and vclamps on pinsA; otherwise, the default fiRange is 4.096mA
    // and the miRange cannot be set to 25mA.
    VI.Force(pinsA, VI_FORCE_I, 0.0, fiRange, vclampMax, vclampMin);

    // 4. FV 0V on pin group A
    VI.Force(pinsA, VI_FORCE_V, vforce, fvRange, iclampMax, iclampMin);

    // 5. FI 20mA on pin group B
    VI.Force(pinsB, VI_FORCE_I, iforce, fiRange, vclampMax, vclampMin);
    TIME.Wait(100e-3);

    // 6. MV and MI on both odd and even pin groups
    int const numPins(pins.GetNumPins());
    FloatM1D vMeasM1D(numPins);
    FloatM1D iMeasM1D(numPins);
    FloatM1D vSimM1D(numPins);
    vSimM1D = UTL_VOID;
    FloatM1D iSimM1D(numPins);
    iSimM1D = UTL_VOID;
    VI.SetMeasureVRange(pins, mvRange);
    VI.SetMeasureIRange(pins, miRange);
    VI.MeasureVAverage(pins, vMeasM1D, vSimM1D);
    VI.MeasureIAverage(pins, iMeasM1D, iSimM1D);

    utl_IPinMLIter pinAItr(iPinsA.Begin());
    utl_IPinMLIter pinBItr(iPinsB.Begin());
    int pinIdx(0);
    for ( ; !pinAItr.End() && !pinBItr.End(); ++pinAItr, ++pinBItr) {
        int const slot((*pinAItr).GetBoardSlot());
        const Core::ResourceItem &rsrcA(pinAItr->GetTesterBusResourceItem());
        int const aChan(rsrcA.getInstrRelativeId()+1);
        const Core::ResourceItem &rsrcB(pinBItr->GetTesterBusResourceItem());
        int const bChan(rsrcB.getInstrRelativeId()+1);
        int const cage(slot/FIRST_THCTL_SLOT);
        std::string const pinNameA(UTL_GetPinName(*pinAItr));
        std::string const chanStrA(pinNameA.substr(pinNameA.find("_")+1));
        std::string const pinNameB(UTL_GetPinName(*pinBItr));
        std::string const chanStrB(pinNameB.substr(pinNameB.find("_")+1));
        std::stringstream dlogMsgRes;
        dlogMsgRes << chanStrA << "/" << chanStrB << " channel pair path resistance";
        std::stringstream dlogMsgVMeasA;
        dlogMsgVMeasA << "A-channel volage on "  << chanStrA << "/" << chanStrB << " channel pair";
        std::stringstream dlogMsgVMeasB;
        dlogMsgVMeasB << "B-channel volage on "  << chanStrA << "/" << chanStrB << " channel pair";
        std::stringstream dlogMsgIMeasA;
        dlogMsgIMeasA << "A-channel current on " << chanStrA << "/" << chanStrB << " channel pair";
        std::stringstream dlogMsgIMeasB;
        dlogMsgIMeasB << "B-channel current on " << chanStrA << "/" << chanStrB << " channel pair";
        int const testIdAdd(aChan*1000);

        double const vExpectSim(rExpect*iExpect/2.0);
        double const vMeasA(isSim ? -vExpectSim : vMeasM1D[SITE_1][pinIdx]);
        double const iMeasA(isSim ? -iExpect    : iMeasM1D[SITE_1][pinIdx]);
        ++pinIdx;
        double const vMeasB(isSim ? vExpectSim  : vMeasM1D[SITE_1][pinIdx]);
        double const iMeasB(isSim ? iExpect     : iMeasM1D[SITE_1][pinIdx]);
        ++pinIdx;

        // 7. For each A and B pin pair, calculate delta voltage and average delta current
        double const vDelta(vMeasB-vMeasA);
        double const iDelta((iMeasB-iMeasA)/2);

        if (verbose & SUPPORT_INFO) {
            statusPSM5Cage[cage] &= GenericDlog::DLog(
                /* testID   */ chAbPairResDlogId + testIdAdd + 100,
                /* slot     */ slot,
                /* chan     */ aChan,
                /* value    */ vMeasA,
                /* expected */ vExpect,
                /* loLim    */ vLowLimit,
                /* hiLim    */ vHighLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DLOG_UNIT_VOLT,
                /* comment  */ dlogMsgVMeasA.str().c_str());
            statusPSM5Cage[cage] &= GenericDlog::DLog(
                /* testID   */ chAbPairResDlogId + testIdAdd + 200,
                /* slot     */ slot,
                /* chan     */ bChan,
                /* value    */ vMeasB,
                /* expected */ vExpect,
                /* loLim    */ vLowLimit,
                /* hiLim    */ vHighLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DLOG_UNIT_VOLT,
                /* comment  */ dlogMsgVMeasB.str().c_str());
            statusPSM5Cage[cage] &= GenericDlog::DLog(
                /* testID   */ chAbPairResDlogId + testIdAdd + 300,
                /* slot     */ slot,
                /* chan     */ aChan,
                /* value    */ iMeasA,
                /* expected */ -iExpect,
                /* loLim    */ -iHighLimit,
                /* hiLim    */ -iLowLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DLOG_UNIT_AMP,
                /* comment  */ dlogMsgIMeasA.str().c_str());
            statusPSM5Cage[cage] &= GenericDlog::DLog(
                /* testID   */ chAbPairResDlogId + testIdAdd + 400,
                /* slot     */ slot,
                /* chan     */ bChan,
                /* value    */ iMeasB,
                /* expected */ iExpect,
                /* loLim    */ iLowLimit,
                /* hiLim    */ iHighLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DLOG_UNIT_AMP,
                /* comment  */ dlogMsgIMeasB.str().c_str());
        }

        // 8. Calculate and datalog the path resistance
        double const pathRes(vDelta/iDelta);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
            /* testID   */ chAbPairResDlogId + testIdAdd,
            /* slot     */ slot,
            /* chan     */ aChan,
            /* value    */ pathRes,
            /* expected */ rExpect,
            /* loLim    */ TR_NO_FLOAT,
            /* hiLim    */ rHighLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DLOG_UNIT_OHM,
            /* comment  */ dlogMsgRes.str().c_str());

        if (pathRes < 0.0)
            GenericDlog::DLogFailMessage(slot, aChan, chAbPairResDlogId + testIdAdd, "", "Resistance value is negative.");
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

   return (statusPSM5Cage[0] & statusPSM5Cage[1]);
}

LTXC::DCVAPI::DiagStatus PSM5_HSI2xPathResistance::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    GenericDlog::useRegistry(PSM_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, true); // true is for loadboard

    runtest(iPins);   // pass in PSM5 pin group or HSI2x pin group if no PSM5

    if (!skipPsm5Check) {
        // Datalog PSM5 for status
        const Core::Resource psm5Rsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(psm5Rsrc); !slotItr.atEnd(); ++slotItr) {
            int const slot(slotItr.getSlotId());
            int const cage(slot/FIRST_THCTL_SLOT);

            //For SMC+ status
            if (statusPSM5Cage[cage])
                GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
            else
                GenericDlog::DLogFailMessage(slot, 0, 0, "", "");
        }
    }

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}

void PSM5_HSI2xPathResistance::TaskCleanup(const utl_IPinML& iPins)
{
    // 9. Clean up: initialize measure, force 0V, disconnect, gate off for all channels from DUT.
    PinML allViPins(skipPsm5Check ? UTL_GetPinMLFromPgid(iPins.GetPgid()) : pinListBuff.c_str());
    PinML validViPins;
    Psm5DiagUtil::GetValidViPinML(iPins, allViPins, Psm5DiagUtil::Hsi2x, validSlots, validViPins, skipPsm5Check);

    if (validViPins.GetNumPins() > 0) {
        VI.InitializeMeasure(validViPins);
        VI.Force(validViPins, VI_FORCE_V, 0.0, 3.5, 4.096e-3, 31.25e-3, -31.25e-3, UTL_VOID);
        VI.Disconnect(validViPins);
        VI.Gate(validViPins, VI_GATE_OFF_LOZ);
    }
}
