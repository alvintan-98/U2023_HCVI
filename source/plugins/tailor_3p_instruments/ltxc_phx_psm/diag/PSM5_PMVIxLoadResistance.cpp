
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
// Module: PSM5_PMVIxLoadResistance.cpp
//
// Purpose: Check load resistance using CBits to control switches to connect PMVIx channels to resistors.
//
// History:
//          09/09/2021 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include "dev/PinGroupFilter.h"
#include "dev/DcvApiGenericDlog.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"
#include "DcvApiDiagSupport.h"
#include "PSM_TestID_Registry.h"
#include "PSM5_DiagUtil.h"
#include "PSM5_PMVIxLoadResistance.h"
#include "PSM5_Dlog.h"
#include <math.h>

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;

namespace {
    double ResContact(0.0);                // for contact resistance
}

// setup, measure, and datalog the resistance
void PSM5_PMVIxLoadResistance::doMeasure(
    const utl_IPinML &iPinUsableCbit,
    const utl_IPinML &iPinPmvixForce,
    const utl_IPinML &iPinPmvixMeas,
    const utl_IPinML &iPinsPmvixBoth,
    int cbitChan,
    int slot,
    int forceChan,
    int measChan,
    int dlogId,
    const std::string &dlogMsg)
{
    bool isSim(TesterBusIf::isSimMode());
    int const cage(slot/FIRST_THCTL_SLOT);
    const PinML pinUsableCbit(UTL_GetPinMLFromPgid(iPinUsableCbit.GetPgid()));
    const PinML pinPmvixForce(UTL_GetPinMLFromPgid(iPinPmvixForce.GetPgid()));
    const PinML pinPmvixMeas(UTL_GetPinMLFromPgid(iPinPmvixMeas.GetPgid()));
    const PinML pinsPmvixBoth(UTL_GetPinMLFromPgid(iPinsPmvixBoth.GetPgid()));

    // Set measure samples, voltage/current clamps, connect local mode for force pin,
    // connect voltmeter mode for the measure pin
    VI.SetMeasureSamples(pinsPmvixBoth, measSamples);
    VI.SetSamplesAverageCount(pinsPmvixBoth, samplesAvgCount);
    VI.SetMeasureDelay(pinsPmvixBoth, delayPerSampleAvg * samplesAvgCount);
    VI.SetClampsI(pinsPmvixBoth, iclampMax, iclampMin);
    VI.SetClampsV(pinsPmvixBoth, vclampMax, vclampMin);
    VI.Connect(pinPmvixForce, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect(pinPmvixMeas, VI_TO_DUT, VI_MODE_VM);
    VI.Gate(pinPmvixForce, VI_GATE_ON);

    // close cbit to connect to the resistor on the loadboard
    CBIT.Close(pinUsableCbit);

    // force voltage on the force pin
    VI.Force(pinPmvixForce, VI_FORCE_V, vforce, fvRange, miRange, iclampMax, iclampMin, UTL_VOID);

    int const numPins(pinPmvixMeas.GetNumPins());
    FloatM1D vMeasM1D(numPins);
    FloatM1D iMeasM1D(numPins);
    FloatM1D vSimM1D(numPins);
    vSimM1D = UTL_VOID;
    FloatM1D iSimM1D(numPins);
    iSimM1D = UTL_VOID;

    VI.SetMeasureVRange(pinPmvixMeas, fvRange);
    VI.SetMeasureIRange(pinPmvixForce, miRange);
    TIME.Wait(100e-3);

    // measure voltage on the measure pin
    VI.MeasureVAverage(pinPmvixMeas, vMeasM1D, vSimM1D);
    // measure current on the force pin
    VI.MeasureIAverage(pinPmvixForce, iMeasM1D, iSimM1D);

    // calculate the resistor value from the measured voltage and current.
    double const vMeas(isSim  ? mvExpect : vMeasM1D[SITE_1][0]);
    double const iMeas(isSim  ? miExpect : iMeasM1D[SITE_1][0]);
    double const loadRes(vMeas / iMeas);

    if (verbose & SUPPORT_INFO) {
        std::stringstream dlogMsgVMeas;
        dlogMsgVMeas  << "Meas-channel volage of " << forceChan
            << "/" << measChan << " channel pair & cbit " << cbitChan;
        std::stringstream dlogMsgIMeas;
        dlogMsgIMeas  << "Force-channel current of " << forceChan
            << "/" << measChan << " channel pair & cbit " << cbitChan;

        statusPSM5Cage[cage] &= GenericDlog::DLog(
            /* testID   */ dlogId + 100,
            /* slot     */ slot,
            /* chan     */ measChan,
            /* value    */ vMeas,
            /* expected */ mvExpect,
            /* loLim    */ mvLowLimit,
            /* hiLim    */ mvHighLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DLOG_UNIT_VOLT,
            /* comment  */ dlogMsgVMeas.str().c_str());

        statusPSM5Cage[cage] &= GenericDlog::DLog(
            /* testID   */ dlogId + 200,
            /* slot     */ slot,
            /* chan     */ forceChan,
            /* value    */ iMeas,
            /* expected */ miExpect,
            /* loLim    */ miLowLimit,
            /* hiLim    */ miHighLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DLOG_UNIT_AMP,
            /* comment  */ dlogMsgIMeas.str().c_str());
    }

    statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
        /* testID   */ dlogId,
        /* slot     */ slot,
        /* chan     */ forceChan,
        /* value    */ loadRes,
        /* expected */ rExpect,
        /* loLim    */ rLowLimit,
        /* hiLim    */ rHighLimit,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DLOG_UNIT_OHM,
        /* comment  */ dlogMsg.c_str());

    // Force 0V on force channel, disconnect/gate off on both channels, and open CBit.
    VI.ForceV(pinPmvixForce, 0.0, fvRange);
    VI.Disconnect(pinsPmvixBoth);
    VI.Gate(pinsPmvixBoth, VI_GATE_OFF_HIZ);
    CBIT.Open(pinUsableCbit);
}

// Force 20V, measure current on PMVIx channel 1, and measure voltage on channel 2 on slot 12 or 44.
void PSM5_PMVIxLoadResistance::measure1KOhms(const utl_IPinML& iPinsPmvix, const utl_IPinML& iPinsSduCbit, int cage)
{
    const int cbitChan(32);
    const int slots[2] = {12, 44};
    const int forceChan(1);
    const int measChan(2);
    vforce = 0.0;
    fvRange = 0.0;
    miRange = 0.0;
    DiagSupportLib::GetCharParameter("Vforce1KOhms", vforce);
    DiagSupportLib::GetCharParameter("FvRange1KOhms", fvRange);
    DiagSupportLib::GetCharParameter("MiRange1KOhms", miRange);

    PinML pinUsableCbit;
    PinML pinPmvixForce;
    PinML pinPmvixMeas;
    PinML pinsPmvixBoth;
    // Create CBIT pin for channel 32 to connect 1 KOhms
    bool foundCbit(Psm5DiagUtil::getSduCbitPin(iPinsSduCbit, cbitChan, pinUsableCbit));
    // Create PMVIx pins for channel 1 & 2 on slot 12 or 44
    bool foundPmvixPins(Psm5DiagUtil::getForceMeasPins(
        iPinsPmvix,
        slots[cage],
        forceChan,
        measChan,
        pinPmvixForce,
        pinPmvixMeas,
        pinsPmvixBoth));
    if (foundCbit && foundPmvixPins) { // both CBit and PMVIx pins are found
        utl_IPinML iPinUsableCbit(UTL_GetInternalPinML(pinUsableCbit));
        utl_IPinML iPinPmvixForce(UTL_GetInternalPinML(pinPmvixForce));
        utl_IPinML iPinPmvixMeas(UTL_GetInternalPinML(pinPmvixMeas));
        utl_IPinML iPinsPmvixBoth(UTL_GetInternalPinML(pinsPmvixBoth));

        // MV expect and limits
        mvExpect = vforce;
        const double mvLimit(mvPctLimit * fabs(mvExpect));
        mvLowLimit  = mvExpect - mvLimit;
        mvHighLimit = mvExpect + mvLimit;
        // Res expect and limits
        rExpect = Res1KOhms + ResContact;
        const double rLimit((mvPctLimit + resPctLimit) * rExpect);
        rLowLimit  = rExpect - rLimit;
        rHighLimit = rExpect + rLimit;
        // MI expect and limits
        miExpect = mvExpect / rExpect;
        const double miLimit((mvPctLimit + resPctLimit) * fabs(miExpect));
        miLowLimit  = miExpect - miLimit;
        miHighLimit = miExpect + miLimit;

        int dlogId(1000);
        std::stringstream dlogMsg;
        dlogMsg << "Measure 1 KOhms + " << ResContact << " Ohms contact resistance";
        // setup, measure, and datalog the 1 KOhm resistor
        doMeasure(
            iPinUsableCbit,
            iPinPmvixForce,
            iPinPmvixMeas,
            iPinsPmvixBoth,
            cbitChan,
            slots[cage],
            forceChan,
            measChan,
            dlogId,
            dlogMsg.str());
    }
}

// Force 6V, measure current on PMVIx channel 33, and measure voltage on channel 34 on slot 12 or 44.
void PSM5_PMVIxLoadResistance::measure12Ohms(const utl_IPinML& iPinsPmvix, const utl_IPinML& iPinsSduCbit, int cage)
{
    const int cbitChan(34);
    const int slots[2] = {12, 44};
    const int forceChan(33);
    const int measChan(34);
    vforce = 0.0;
    fvRange = 0.0;
    miRange = 0.0;
    DiagSupportLib::GetCharParameter("Vforce12Ohms", vforce);
    DiagSupportLib::GetCharParameter("FvRange12Ohms", fvRange);
    DiagSupportLib::GetCharParameter("MiRange12Ohms", miRange);

    PinML pinUsableCbit;
    PinML pinPmvixForce;
    PinML pinPmvixMeas;
    PinML pinsPmvixBoth;
    // Create CBIT pin for channel 34 to connect 12 Ohms
    bool foundCbit(Psm5DiagUtil::getSduCbitPin(iPinsSduCbit, cbitChan, pinUsableCbit));
    // Create PMVIx pins for channel 33 & 34 on slot 12 or 44
    bool foundPmvixPins(Psm5DiagUtil::getForceMeasPins(
        iPinsPmvix,
        slots[cage],
        forceChan,
        measChan,
        pinPmvixForce,
        pinPmvixMeas,
        pinsPmvixBoth));
    if (foundCbit && foundPmvixPins) { // both CBit and PMVIx pins are found
        utl_IPinML iPinUsableCbit(UTL_GetInternalPinML(pinUsableCbit));
        utl_IPinML iPinPmvixForce(UTL_GetInternalPinML(pinPmvixForce));
        utl_IPinML iPinPmvixMeas(UTL_GetInternalPinML(pinPmvixMeas));
        utl_IPinML iPinsPmvixBoth(UTL_GetInternalPinML(pinsPmvixBoth));

        // MV expect and limits
        mvExpect = vforce;
        const double mvLimit(mvPctLimit * fabs(mvExpect));
        mvLowLimit  = mvExpect - mvLimit;
        mvHighLimit = mvExpect + mvLimit;
        // Res expect and limits
        rExpect = Res12Ohms + ResContact;
        const double rLimit((mvPctLimit + resPctLimit) * rExpect);
        rLowLimit  = rExpect - rLimit;
        rHighLimit = rExpect + rLimit;
        // MI expect and limits
        miExpect = mvExpect / rExpect;
        const double miLimit((mvPctLimit + resPctLimit) * fabs(miExpect));
        miLowLimit  = miExpect - miLimit;
        miHighLimit = miExpect + miLimit;

        int dlogId(2000);
        std::stringstream dlogMsg;
        dlogMsg << "Measure 12 Ohms + " << ResContact << " Ohms contact resistance";
        // setup, measure, and datalog the 12 Ohm resistor
        doMeasure(
            iPinUsableCbit,
            iPinPmvixForce,
            iPinPmvixMeas,
            iPinsPmvixBoth,
            cbitChan,
            slots[cage],
            forceChan,
            measChan,
            dlogId,
            dlogMsg.str());
    }
}

// Force 2.5 V, measure current on PMVIx channel 1, and measure voltage on channel 2 on slot 2 or 34.
void PSM5_PMVIxLoadResistance::measure3Ohms(const utl_IPinML& iPinsPmvix, const utl_IPinML& iPinsSduCbit, int cage)
{
    const int cbitChan(36);
    const int slots[2] = {2, 34};
    const int forceChan(1);
    const int measChan(2);
    vforce = 0.0;
    fvRange = 0.0;
    miRange = 0.0;
    DiagSupportLib::GetCharParameter("Vforce3Ohms", vforce);
    DiagSupportLib::GetCharParameter("FvRange3Ohms", fvRange);
    DiagSupportLib::GetCharParameter("MiRange3Ohms", miRange);

    PinML pinUsableCbit;
    PinML pinPmvixForce;
    PinML pinPmvixMeas;
    PinML pinsPmvixBoth;
    // Create CBIT pin for channel 36 to connect 3 Ohms
    bool foundCbit(Psm5DiagUtil::getSduCbitPin(iPinsSduCbit, cbitChan, pinUsableCbit));
    // Create PMVIx pins for channels 1 & 2 on slot 2 or 34
    bool foundPmvixPins(Psm5DiagUtil::getForceMeasPins(
        iPinsPmvix,
        slots[cage],
        forceChan,
        measChan,
        pinPmvixForce,
        pinPmvixMeas,
        pinsPmvixBoth));
    if (foundCbit && foundPmvixPins) { // both CBit and PMVIx pins are found
        utl_IPinML iPinUsableCbit(UTL_GetInternalPinML(pinUsableCbit));
        utl_IPinML iPinPmvixForce(UTL_GetInternalPinML(pinPmvixForce));
        utl_IPinML iPinPmvixMeas(UTL_GetInternalPinML(pinPmvixMeas));
        utl_IPinML iPinsPmvixBoth(UTL_GetInternalPinML(pinsPmvixBoth));

        // MV expect and limits
        mvExpect = vforce;
        const double mvLimit(mvPctLimit * fabs(mvExpect));
        mvLowLimit  = mvExpect - mvLimit;
        mvHighLimit = mvExpect + mvLimit;
        // Res expect and limits
        rExpect = Res3Ohms + ResContact;
        const double rLimit((mvPctLimit + resPctLimit) * rExpect);
        rLowLimit  = rExpect - rLimit;
        rHighLimit = rExpect + rLimit;
        // MI expect and limits
        miExpect = mvExpect / rExpect;
        const double miLimit((mvPctLimit + resPctLimit) * fabs(miExpect));
        miLowLimit  = miExpect - miLimit;
        miHighLimit = miExpect + miLimit;

        int dlogId(3000);
        std::stringstream dlogMsg;
        dlogMsg << "Measure 3 Ohms + " << ResContact << " Ohms contact resistance";
        // setup, measure, and datalog the 3 Ohm resistor
        doMeasure(
            iPinUsableCbit,
            iPinPmvixForce,
            iPinPmvixMeas,
            iPinsPmvixBoth,
            cbitChan,
            slots[cage],
            forceChan,
            measChan,
            dlogId,
            dlogMsg.str());
    }
}

// Force -2.5 V, measure current on PMVIx channel 1, and measure voltage on channel 2 on slot 2 or 34.
void PSM5_PMVIxLoadResistance::measure50Ohms(const utl_IPinML& iPinsPmvix, const utl_IPinML& iPinsSduCbit, int cage)
{
    const int cbitChan(40);
    const int slots[2] = {2, 34};
    const int forceChan(33);
    const int measChan(34);
    vforce = 0.0;
    fvRange = 0.0;
    miRange = 0.0;
    DiagSupportLib::GetCharParameter("Vforce50Ohms", vforce);
    DiagSupportLib::GetCharParameter("FvRange50Ohms", fvRange);
    DiagSupportLib::GetCharParameter("MiRange50Ohms", miRange);

    PinML pinUsableCbit;
    PinML pinPmvixForce;
    PinML pinPmvixMeas;
    PinML pinsPmvixBoth;
    // Create CBIT pin for channel 40 to connect 50 Ohms
    bool foundCbit(Psm5DiagUtil::getSduCbitPin(iPinsSduCbit, cbitChan, pinUsableCbit));
    // Create PMVIx pins for channels 33 & 34 on slot 2 or 34
    bool foundPmvixPins(Psm5DiagUtil::getForceMeasPins(
        iPinsPmvix,
        slots[cage],
        forceChan,
        measChan,
        pinPmvixForce,
        pinPmvixMeas,
        pinsPmvixBoth));
    if (foundCbit && foundPmvixPins) { // both CBit and PMVIx pins are found
        utl_IPinML iPinUsableCbit(UTL_GetInternalPinML(pinUsableCbit));
        utl_IPinML iPinPmvixForce(UTL_GetInternalPinML(pinPmvixForce));
        utl_IPinML iPinPmvixMeas(UTL_GetInternalPinML(pinPmvixMeas));
        utl_IPinML iPinsPmvixBoth(UTL_GetInternalPinML(pinsPmvixBoth));

        // MV expect and limits
        mvExpect = vforce;
        const double mvLimit(mvPctLimit * fabs(mvExpect));
        mvLowLimit  = mvExpect - mvLimit;
        mvHighLimit = mvExpect + mvLimit;
        // Res expect and limits
        rExpect = Res50Ohms + ResContact;
        const double rLimit((mvPctLimit + resPctLimit) * rExpect);
        rLowLimit  = rExpect - rLimit;
        rHighLimit = rExpect + rLimit;
        // MI expect and limits
        miExpect = mvExpect / rExpect;
        const double miLimit((mvPctLimit + resPctLimit) * fabs(miExpect));
        miLowLimit  = miExpect - miLimit;
        miHighLimit = miExpect + miLimit;

        int dlogId(4000);
        std::stringstream dlogMsg;
        dlogMsg << "Measure 50 Ohms + " << ResContact << " Ohms contact resistance";
        // setup, measure, and datalog the 50 Ohm resistor
        doMeasure(
            iPinUsableCbit,
            iPinPmvixForce,
            iPinPmvixMeas,
            iPinsPmvixBoth,
            cbitChan,
            slots[cage],
            forceChan,
            measChan,
            dlogId,
            dlogMsg.str());
    }
}

bool PSM5_PMVIxLoadResistance::runtest(const utl_IPinML& iPinsPmvix, const utl_IPinML& iPinsSduCbit, const utl_IPinML& iPinsSduPowerSupply, int cage)
{
    // common parameters for all resistances
    verbose = 0;
    iclampMin = 0.0;
    iclampMax = 0.0;
    vclampMin = 0.0;
    vclampMax = 0.0;
    mvPctLimit = 0.0;
    resPctLimit = 0.0;
    measSamples = 1;
    samplesAvgCount = 1;
    delayPerSampleAvg = 0.0;
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("IclampMin", iclampMin);
    DiagSupportLib::GetCharParameter("IclampMax", iclampMax);
    DiagSupportLib::GetCharParameter("VclampMin", vclampMin);
    DiagSupportLib::GetCharParameter("VclampMax", vclampMax);
    DiagSupportLib::GetCharParameter("MvPctLimit", mvPctLimit);
    DiagSupportLib::GetCharParameter("ResPctLimit", resPctLimit);
    DiagSupportLib::GetTaskParameter("MeasSamples", measSamples, 0);
    DiagSupportLib::GetTaskParameter("SamplesAvgCount", samplesAvgCount, 0);
    DiagSupportLib::GetTaskParameter("DelayPerSampleAvg", delayPerSampleAvg, 0);

    PinML pinsPmvix(UTL_GetPinMLFromPgid(iPinsPmvix.GetPgid()));
    PinML pinsSduCbit(UTL_GetPinMLFromPgid(iPinsSduCbit.GetPgid()));
    PinML pinsSduPowerSupply(UTL_GetPinMLFromPgid(iPinsSduPowerSupply.GetPgid()));

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    // 5. Set boards to default state and enable SDU power supply R5V.
    VI.InitializeMeasure(pinsPmvix);
    VI.Gate(pinsPmvix, VI_GATE_OFF_HIZ);
    VI.Disconnect(pinsPmvix);
    SYS.EnableDUTPower(pinsSduPowerSupply);
    TIME.Wait(0.1);

    // 6. Open all CBIT channels before measuring resistor values.
    CBIT.Open(pinsSduCbit);

    // 7. Measure the 1 KOhm resistor
    measure1KOhms(iPinsPmvix, iPinsSduCbit, cage);

    // 8. Measure the 12 Ohm resistor
    measure12Ohms(iPinsPmvix, iPinsSduCbit, cage);

    // 9. Measure the 3 Ohm resistor
    measure3Ohms(iPinsPmvix, iPinsSduCbit, cage);

    // 10. Measure the 50 Ohm resistor
    measure50Ohms(iPinsPmvix, iPinsSduCbit, cage);

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return (statusPSM5Cage[cage]);
}

LTXC::DCVAPI::DiagStatus PSM5_PMVIxLoadResistance::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, true); // true is for loadboard

    const char *pinListSduCbit;
    const char *pinListSduPowerSupply;

    DCVAPI::DiagSupportAPI::GetCharParameter("PinListSduCbit", pinListSduCbit);
    pinListSduCbitBuff = std::string(pinListSduCbit);

    DCVAPI::DiagSupportAPI::GetCharParameter("PinListSduPowerSupply", pinListSduPowerSupply);
    pinListSduPowerSupplyBuff = std::string(pinListSduPowerSupply);

    const char *slotListSdu;
    DCVAPI::DiagSupportAPI::GetCharParameter("SlotListSdu", slotListSdu);
    std::string const slotListSduBuff(slotListSdu);
    Psm5DiagUtil::getSlotSet(slotListSduBuff, validSlotsSdu);

    PinML allSduCbitPins(pinListSduCbitBuff.c_str());
    PinML allSduPowerSupply(pinListSduPowerSupplyBuff.c_str());

    PinML validPmvixPins;
    PinML validSduCbitPins;
    PinML validSduPowerSupplyPins;

    ResContact = (skipPsm5Check) ? 0.2 : 0.7;

    if (skipPsm5Check) { // No DDIF Tower but Square Loadboard
        validSlotsPmvix.clear(); // skip slot validation since iPins contain the pins of this instrument
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));

        for (int cage(0); cage < MAX_NUM_OF_CAGES; ++cage) {
            std::set<int> validSlotsPmvixByCage;
            if (!Psm5DiagUtil::getSlotSetByCage(iPins, cage, validSlotsPmvixByCage))
                continue;
            std::set<int> validSlotsSduByCage;
            if (!Psm5DiagUtil::getSlotSetByCage(validSlotsSdu, cage, validSlotsSduByCage))
                continue;

            // 2. Create all valid PMVIx pins based on the specified PMVIx SlotList and PMVIx PinList.
            Psm5DiagUtil::GetValidViPinML(iPins, pins, Psm5DiagUtil::Pmvix, validSlotsPmvixByCage, validPmvixPins, skipPsm5Check);
            if (validPmvixPins.GetNumPins() <= 0)
                continue;
            utl_IPinML validPmvixIPins = UTL_GetInternalPinML(validPmvixPins);

            // 3. Create all valid CBit pins based on the specified SDU CBit SlotList and CBit PinList.
            Psm5DiagUtil::GetValidSDUPinML(iPins, allSduCbitPins, validSlotsSduByCage, validSduCbitPins, skipPsm5Check);
            if (validSduCbitPins.GetNumPins() <= 0)
                continue;
            utl_IPinML validSduCbitIPins = UTL_GetInternalPinML(validSduCbitPins);

            // 4. Create the power supply pin based on the specified SDU SlotList and power supply PinList.
            Psm5DiagUtil::GetValidSDUPinML(iPins, allSduPowerSupply, validSlotsSduByCage, validSduPowerSupplyPins, skipPsm5Check);
            if (validSduPowerSupplyPins.GetNumPins() <= 0)
                continue;
            utl_IPinML validSduPowerSupplyIPins = UTL_GetInternalPinML(validSduPowerSupplyPins);

            runtest(validPmvixIPins, validSduCbitIPins, validSduPowerSupplyIPins, cage); // pass the full pin list
        }
    } else {
        const char *pinList;
        // Due to a bug in GetCharParameter, must copy the string to a temp buffer
        // before calling GetCharParameter again.
        DCVAPI::DiagSupportAPI::GetCharParameter("PinList", pinList);
        pinListBuff = std::string(pinList);

        const char *slotListPmvix;
        DCVAPI::DiagSupportAPI::GetCharParameter("SlotListPmvix", slotListPmvix);
        std::string const slotListPmvixBuff(slotListPmvix);
        Psm5DiagUtil::getSlotSet(slotListPmvixBuff, validSlotsPmvix);

        PinML allPmvixPins(pinListBuff.c_str());

        const Core::Resource psm5Rsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(psm5Rsrc); !slotItr.atEnd(); ++slotItr) {
            int const slot(slotItr.getSlotId());
            int const cage(slot/FIRST_THCTL_SLOT);

            std::set<int> validSlotsPmvixByCage;
            if (!Psm5DiagUtil::getSlotSetByCage(iPins, validSlotsPmvix, cage, validSlotsPmvixByCage))
                continue;
            std::set<int> validSlotsSduByCage;
            if (!Psm5DiagUtil::getSlotSetByCage(iPins, validSlotsSdu, cage, validSlotsSduByCage))
                continue;

            // 2. Create all valid PMVIx pins based on the specified PMVIx SlotList.
            Psm5DiagUtil::GetValidViPinML(iPins, allPmvixPins, Psm5DiagUtil::Pmvix, validSlotsPmvixByCage, validPmvixPins, skipPsm5Check);
            if (validPmvixPins.GetNumPins() <= 0)
                continue;
            utl_IPinML validPmvixIPins = UTL_GetInternalPinML(validPmvixPins);

            // 3. Create all valid CBIT pins based on the specified SDU CBIT SlotList.
            Psm5DiagUtil::GetValidSDUPinML(iPins, allSduCbitPins, validSlotsSduByCage, validSduCbitPins, skipPsm5Check);
            if (validSduCbitPins.GetNumPins() <= 0)
                continue;
            utl_IPinML validSduCbitIPins = UTL_GetInternalPinML(validSduCbitPins);

            // 4. Create the power supply pin based on the specified SDU SlotList and power supply PinList.
            Psm5DiagUtil::GetValidSDUPinML(iPins, allSduPowerSupply, validSlotsSduByCage, validSduPowerSupplyPins, skipPsm5Check);
            if (validSduPowerSupplyPins.GetNumPins() <= 0)
                continue;
            utl_IPinML validSduPowerSupplyIPins = UTL_GetInternalPinML(validSduPowerSupplyPins);

            runtest(validPmvixIPins, validSduCbitIPins, validSduPowerSupplyIPins, cage); // pass the full pin list

            //Datalog PSM5 for status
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

void PSM5_PMVIxLoadResistance::TaskCleanup(const utl_IPinML& iPins)
{
    PinML allPmvixPins(skipPsm5Check ? UTL_GetPinMLFromPgid(iPins.GetPgid()) : pinListBuff.c_str());
    PinML allSduCbitPins(pinListSduCbitBuff.c_str());
    PinML allSduPowerSupply(pinListSduPowerSupplyBuff.c_str());

    PinML validPmvixPins;
    PinML validSduCbitPins;
    PinML validSduPowerSupplyPins;

    Psm5DiagUtil::GetValidViPinML(iPins, allPmvixPins, Psm5DiagUtil::Pmvix, validSlotsPmvix, validPmvixPins, skipPsm5Check);
    if (validPmvixPins.GetNumPins() <= 0)
        return;

    Psm5DiagUtil::GetValidSDUPinML(iPins, allSduCbitPins, validSlotsSdu, validSduCbitPins, skipPsm5Check);
    if (validSduCbitPins.GetNumPins() <= 0)
        return;

    Psm5DiagUtil::GetValidSDUPinML(iPins, allSduPowerSupply, validSlotsSdu, validSduPowerSupplyPins, skipPsm5Check);
    if (validSduPowerSupplyPins.GetNumPins() <= 0)
        return;

    // 11. Clean up: initialize measure, force 0V, disconnect, gate off, CBIT open, and power supply off.
    VI.InitializeMeasure(validPmvixPins);
    VI.Force(validPmvixPins, VI_FORCE_V, 0.0, 20.0, 25e-3, 25e-3, -25e-3, UTL_VOID);
    VI.Disconnect(validPmvixPins);
    VI.Gate(validPmvixPins, VI_GATE_OFF_LOZ);

    CBIT.Open(validSduCbitPins);

    SYS.DisableDUTPower(validSduPowerSupplyPins);
    TIME.Wait(0.1);
}

