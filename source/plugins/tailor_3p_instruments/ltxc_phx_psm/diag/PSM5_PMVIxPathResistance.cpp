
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
// Module: PSM5_PMVIxPathResistance.cpp
//
// Purpose: Measures the resistance of instrument's path connection cables. 
//
// History:
//          08/01/2021 Anthony Thongkham  Rev. 1.0  Created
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
#include "PSM5_PMVIxPathResistance.h"
#include "PSM_TestID_Registry.h"
#include "PSM5_Dlog.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;

bool PSM5_PMVIxPathResistance::runtest(const utl_IPinML& iPins)
{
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
    int samplesAvgCount(1); 
    double delayPerSampleAvg(0.0);
    int const chPairEvenOddResDlogId(0);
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
    DiagSupportLib::GetTaskParameter("SamplesAvgCount", samplesAvgCount, 0);
    DiagSupportLib::GetTaskParameter("DelayPerSampleAvg", delayPerSampleAvg, 0);
    DiagSupportLib::GetTaskLimits("Voltage", vExpect, vLowLimit, vHighLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("Current", iExpect, iLowLimit, iHighLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("PathResistance", rExpect, rLowLimit, rHighLimit, 0.0, 0.0, 0.0);

    PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));

    // 2. Separate pins into two pin groups (odd and even)
    PinGroupFilter filtGrpOddChs(iPins, 2, 0);
    utl_IPinML iPinsOddChs = filtGrpOddChs.PinMLGroup();
    PinML pinMLOddChs(UTL_GetPinMLFromPgid(iPinsOddChs.GetPgid()));
    utl_IPinML iPinMLOddChs = UTL_GetInternalPinML(pinMLOddChs);

    PinGroupFilter filtGrpEvenChs(iPins, 2, 1);
    utl_IPinML iPinsEvenChs = filtGrpEvenChs.PinMLGroup();
    PinML pinMLEvenChs(UTL_GetPinMLFromPgid(iPinsEvenChs.GetPgid()));
    utl_IPinML iPinMLEvenChs = UTL_GetInternalPinML(pinMLEvenChs);

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    // 3. gate off, disconnect, initialize measure, and set measure samples, set measure delay
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetSamplesAverageCount(pins, samplesAvgCount);
    VI.SetMeasureDelay(pins, delayPerSampleAvg * samplesAvgCount);
    VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
    VI.SetClampsI(pins, iclampMax, iclampMin);
    VI.SetClampsV(pins, vclampMax, vclampMin);

    utl_IPinMLIter oddPinItr(iPinMLOddChs.Begin());
    utl_IPinMLIter evenPinItr(iPinMLEvenChs.Begin());
    for ( ; !oddPinItr.End() && !evenPinItr.End(); ++oddPinItr, ++evenPinItr) {
        int const slot((*oddPinItr).GetBoardSlot());
        int const oddChan((*oddPinItr).GetBoardChannel()+1);
        int const evenChan((*evenPinItr).GetBoardChannel()+1);
        int const cage(slot/FIRST_THCTL_SLOT);

        std::stringstream dlogMsgRes;
        dlogMsgRes << oddChan << "/" << evenChan << " channel pair";
        std::stringstream dlogMsgVMeasOdd;
        dlogMsgVMeasOdd  << "Odd-channel volage on "   << oddChan << "/" << evenChan << " channel pair";
        std::stringstream dlogMsgVMeasEven;
        dlogMsgVMeasEven << "Even-channel volage on "  << oddChan << "/" << evenChan << " channel pair";
        std::stringstream dlogMsgIMeasOdd;
        dlogMsgIMeasOdd  << "Odd-channel current on "  << oddChan << "/" << evenChan << " channel pair";
        std::stringstream dlogMsgIMeasEven;
        dlogMsgIMeasEven << "Even-channel current on " << oddChan << "/" << evenChan << " channel pair";

        PinM oddPin(UTL_GetPinMFromPgid((*oddPinItr).GetPgid()));
        PinM evenPin(UTL_GetPinMFromPgid((*evenPinItr).GetPgid()));
        PinML bothPins(oddPin+evenPin);

        // 4. FV 0V on odd pin group
        VI.ForceV(oddPin, vforce, fvRange);

        // 5. FI 20mA on even pin group
        VI.ForceI(evenPin, iforce, fiRange);

        VI.Connect(bothPins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(bothPins, VI_MODE_LOCAL);
        VI.Gate(bothPins, VI_GATE_ON);

        VI.InitializeMeasure(bothPins);
        VI.SetBandwidthV(bothPins, VI_COMP_MIN_OVERSHOOT, 20e-9);

        // 6. MV and MI on both odd and even pin groups
        int const numPins(bothPins.GetNumPins());
        FloatM1D vMeasM1D(numPins);
        FloatM1D iMeasM1D(numPins);
        FloatM1D vSimM1D(numPins);
        vSimM1D = UTL_VOID;
        FloatM1D iSimM1D(numPins);
        iSimM1D = UTL_VOID;
        // set voltage/current meas ranges (1.8V/128mA)
        VI.SetMeasureVRange(bothPins, mvRange);
        VI.SetMeasureIRange(bothPins, miRange);
        TIME.Wait(100e-3);
        VI.MeasureVAverage(bothPins, vMeasM1D, vSimM1D);
        VI.MeasureIAverage(bothPins, iMeasM1D, iSimM1D);

        double const vExpectSim(rExpect*iExpect/2.0);
        double const vMeasOdd(isSim  ? -vExpectSim : vMeasM1D[SITE_1][0]);
        double const iMeasOdd(isSim  ? -iExpect    : iMeasM1D[SITE_1][0]);
        double const vMeasEven(isSim ? vExpectSim  : vMeasM1D[SITE_1][1]);
        double const iMeasEven(isSim ? iExpect     : iMeasM1D[SITE_1][1]);

        // 7. For each Odd and Even pin pair, calculate delta voltage and average delta current
        double const vDelta(vMeasEven-vMeasOdd);
        double const iDelta((iMeasEven-iMeasOdd)/2);

        if (verbose & SUPPORT_INFO) {
            statusPSM5Cage[cage] &= GenericDlog::DLog(
                /* testID   */ chPairEvenOddResDlogId + 100,
                /* slot     */ slot,
                /* chan     */ oddChan,
                /* value    */ vMeasOdd,
                /* expected */ vExpect,
                /* loLim    */ vLowLimit,
                /* hiLim    */ vHighLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DLOG_UNIT_VOLT,
                /* comment  */ dlogMsgVMeasOdd.str().c_str());
            statusPSM5Cage[cage] &= GenericDlog::DLog(
                /* testID   */ chPairEvenOddResDlogId + 200,
                /* slot     */ slot,
                /* chan     */ evenChan,
                /* value    */ vMeasEven,
                /* expected */ vExpect,
                /* loLim    */ vLowLimit,
                /* hiLim    */ vHighLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DLOG_UNIT_VOLT,
                /* comment  */ dlogMsgVMeasEven.str().c_str());
            statusPSM5Cage[cage] &= GenericDlog::DLog(
                /* testID   */ chPairEvenOddResDlogId + 300,
                /* slot     */ slot,
                /* chan     */ oddChan,
                /* value    */ iMeasOdd,
                /* expected */ -iExpect,
                /* loLim    */ -iHighLimit,
                /* hiLim    */ -iLowLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DLOG_UNIT_AMP,
                /* comment  */ dlogMsgIMeasOdd.str().c_str());
            statusPSM5Cage[cage] &= GenericDlog::DLog(
                /* testID   */ chPairEvenOddResDlogId + 400,
                /* slot     */ slot,
                /* chan     */ evenChan,
                /* value    */ iMeasEven,
                /* expected */ iExpect,
                /* loLim    */ iLowLimit,
                /* hiLim    */ iHighLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DLOG_UNIT_AMP,
                /* comment  */ dlogMsgIMeasEven.str().c_str());
        }

        // 8. Calculate and datalog the path resistance
        double const pathRes(vDelta/iDelta);

        // TODO: a workaround fix for the incorrect schematic on DDIF tower for HDVI/PMVIx channel 45 & 46
        // Remove this code when he DDIF tower is fixed.
        double const rlLimit(slot==2 && oddChan==47 ? 100*rLowLimit  : rLowLimit);
        double const rhLimit(slot==2 && oddChan==47 ? 100*rHighLimit : rHighLimit);
        int const rTestId(slot==2 && oddChan==47 ? 1000 : 0);

        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
            /* testID   */ chPairEvenOddResDlogId + rTestId,
            /* slot     */ slot,
            /* chan     */ oddChan,
            /* value    */ pathRes,
            /* expected */ rExpect,
            /* loLim    */ rlLimit,
            /* hiLim    */ rhLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DLOG_UNIT_OHM,
            /* comment  */ dlogMsgRes.str().c_str());

        VI.Gate(bothPins, VI_GATE_OFF_LOZ);
        VI.Disconnect(bothPins);
        VI.ForceV(bothPins, 0.0, fvRange);
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

   return (statusPSM5Cage[0] & statusPSM5Cage[1]);
}

LTXC::DCVAPI::DiagStatus PSM5_PMVIxPathResistance::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    GenericDlog::useRegistry(PSM_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, true); // true is for loadboard

    PinML validViPins;
    if (skipPsm5Check) {
        validSlots.clear(); // skip slot validation since iPins contain the pins of this instrument

        // filter out unused channels
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidViPinML(iPins, pins, Psm5DiagUtil::Pmvix, validSlots, validViPins, skipPsm5Check);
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
        PinML allViPins(pinListBuff.c_str());
        Psm5DiagUtil::GetValidViPinML(iPins, allViPins, Psm5DiagUtil::Pmvix, validSlots, validViPins, skipPsm5Check);
    }

    if (validViPins.GetNumPins() > 0) {
        utl_IPinML validViIPins(UTL_GetInternalPinML(validViPins));
        runtest(validViIPins);   // pass the valid PMVIx pin group
    } else {
        statusPSM5Cage[0] = statusPSM5Cage[1] = false;
    }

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

void PSM5_PMVIxPathResistance::TaskCleanup(const utl_IPinML& iPins)
{
    // 9. Clean up: initialize measure, force 0V, disconnect, gate off for all channels from DUT.
    PinML allViPins(skipPsm5Check ? UTL_GetPinMLFromPgid(iPins.GetPgid()) : pinListBuff.c_str());
    PinML validViPins;
    Psm5DiagUtil::GetValidViPinML(iPins, allViPins, Psm5DiagUtil::Pmvix, validSlots, validViPins, skipPsm5Check);

    if (validViPins.GetNumPins() > 0) {
        VI.InitializeMeasure(validViPins);
        VI.Force(validViPins, VI_FORCE_V, 0.0, 20.0, 25e-3, 25e-3, -25e-3, UTL_VOID);
        VI.Disconnect(validViPins);
        VI.Gate(validViPins, VI_GATE_OFF_LOZ);
    }
}
