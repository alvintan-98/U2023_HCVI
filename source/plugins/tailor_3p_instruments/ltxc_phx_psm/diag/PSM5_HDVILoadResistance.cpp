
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
// Module: PSM5_HDVILoadResistance.cpp
//
// Purpose: Check load resistance using CBits to control switches to connect HDVI channels to resistors.
//
// History:
//          09/07/2021 Anthony Thongkham  Rev. 1.0  Created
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
#include "PSM5_HDVILoadResistance.h"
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
void PSM5_HDVILoadResistance::doMeasure(
    const utl_IPinML &iPinUsableCbit,
    const utl_IPinML &iPinHdviForce,
    const utl_IPinML &iPinHdviMeas,
    const utl_IPinML &iPinsHdviBoth,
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
    const PinML pinHdviForce(UTL_GetPinMLFromPgid(iPinHdviForce.GetPgid()));
    const PinML pinHdviMeas(UTL_GetPinMLFromPgid(iPinHdviMeas.GetPgid()));
    const PinML pinsHdviBoth(UTL_GetPinMLFromPgid(iPinsHdviBoth.GetPgid()));

    // Set measure samples, voltage/current clamps, connect local mode for force pin,
    // connect voltmeter mode for the measure pin
    VI.SetMeasureSamples(pinsHdviBoth, measSamples);
    VI.Force(pinsHdviBoth, VI_FORCE_I, 0.0, miRange, fvRange, vclampMax, vclampMin, UTL_VOID);
    VI.Force(pinHdviMeas, VI_FORCE_V, 0.0, fvRange, miRange, iclampMax, iclampMin, UTL_VOID);
    VI.Connect(pinHdviForce, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect(pinHdviMeas, VI_TO_DUT, VI_MODE_VM);
    VI.Gate(pinsHdviBoth, VI_GATE_ON);

    // close cbit to connect to the resistor on the loadboard
    CBIT.Close(pinUsableCbit);

    // force voltage on the force pin
    VI.Force(pinHdviForce, VI_FORCE_V, vforce, fvRange, miRange, iclampMax, iclampMin, UTL_VOID);

    int const numPins(pinHdviMeas.GetNumPins());
    FloatM1D vMeasM1D(numPins);
    FloatM1D iMeasM1D(numPins);
    FloatM1D vSimM1D(numPins);
    vSimM1D = UTL_VOID;
    FloatM1D iSimM1D(numPins);
    iSimM1D = UTL_VOID;

    VI.SetMeasureVRange(pinHdviMeas, fvRange);
    VI.SetMeasureIRange(pinHdviForce, miRange);
    TIME.Wait(100e-3);

    // measure voltage on the measure pin
    VI.MeasureVAverage(pinHdviMeas, vMeasM1D, vSimM1D);
    // measure current on the force pin
    VI.MeasureIAverage(pinHdviForce, iMeasM1D, iSimM1D);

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
    VI.ForceV(pinHdviForce, 0.0, fvRange);
    VI.Disconnect(pinsHdviBoth);
    VI.Gate(pinsHdviBoth, VI_GATE_OFF_LOZ);
    CBIT.Open(pinUsableCbit);
}

// Force 7V, measure current on HDVI channel 1, and measure voltage on channel 2 on slot 12 or 44.
void PSM5_HDVILoadResistance::measure1KOhms(const utl_IPinML& iPinsHdvi, const utl_IPinML& iPinsSduCbit, int cage)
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
    PinML pinHdviForce;
    PinML pinHdviMeas;
    PinML pinsHdviBoth;
    // Create CBIT pin for channel 32 to connect 1 KOhms
    bool foundCbit(Psm5DiagUtil::getSduCbitPin(iPinsSduCbit, cbitChan, pinUsableCbit));
    // Create HDVI pins for channel 1 & 2 on slot 12 or 44
    bool foundHdviPins(Psm5DiagUtil::getForceMeasPins(
        iPinsHdvi,
        slots[cage],
        forceChan,
        measChan,
        pinHdviForce,
        pinHdviMeas,
        pinsHdviBoth));
    if (foundCbit && foundHdviPins) { // both CBit and HDVI pins are found
        utl_IPinML iPinUsableCbit(UTL_GetInternalPinML(pinUsableCbit));
        utl_IPinML iPinHdviForce(UTL_GetInternalPinML(pinHdviForce));
        utl_IPinML iPinHdviMeas(UTL_GetInternalPinML(pinHdviMeas));
        utl_IPinML iPinsHdviBoth(UTL_GetInternalPinML(pinsHdviBoth));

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
            iPinHdviForce,
            iPinHdviMeas,
            iPinsHdviBoth,
            cbitChan,
            slots[cage],
            forceChan,
            measChan,
            dlogId,
            dlogMsg.str());
    }
}

// Force 3V, measure current on HDVI channel 33, and measure voltage on channel 34 on slot 12 or 44.
void PSM5_HDVILoadResistance::measure12Ohms(const utl_IPinML& iPinsHdvi, const utl_IPinML& iPinsSduCbit, int cage)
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
    PinML pinHdviForce;
    PinML pinHdviMeas;
    PinML pinsHdviBoth;
    // Create CBIT pin for channel 34 to connect 12 Ohms
    bool foundCbit(Psm5DiagUtil::getSduCbitPin(iPinsSduCbit, cbitChan, pinUsableCbit));
    // Create HDVI pins for channel 33 & 34 on slot 12 or 44
    bool foundHdviPins(Psm5DiagUtil::getForceMeasPins(
        iPinsHdvi,
        slots[cage],
        forceChan,
        measChan,
        pinHdviForce,
        pinHdviMeas,
        pinsHdviBoth));
    if (foundCbit && foundHdviPins) { // both CBit and HDVI pins are found
        utl_IPinML iPinUsableCbit(UTL_GetInternalPinML(pinUsableCbit));
        utl_IPinML iPinHdviForce(UTL_GetInternalPinML(pinHdviForce));
        utl_IPinML iPinHdviMeas(UTL_GetInternalPinML(pinHdviMeas));
        utl_IPinML iPinsHdviBoth(UTL_GetInternalPinML(pinsHdviBoth));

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
            iPinHdviForce,
            iPinHdviMeas,
            iPinsHdviBoth,
            cbitChan,
            slots[cage],
            forceChan,
            measChan,
            dlogId,
            dlogMsg.str());
    }
}

// Force 625 mV, measure current on HDVI channel 1, and measure voltage on channel 2 on slot 2 or 34.
void PSM5_HDVILoadResistance::measure3Ohms(const utl_IPinML& iPinsHdvi, const utl_IPinML& iPinsSduCbit, int cage)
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
    PinML pinHdviForce;
    PinML pinHdviMeas;
    PinML pinsHdviBoth;
    // Create CBIT pin for channel 36 to connect 3 Ohms
    bool foundCbit(Psm5DiagUtil::getSduCbitPin(iPinsSduCbit, cbitChan, pinUsableCbit));
    // Create HDVI pins for channels 1 & 2 on slot 2 or 34
    bool foundHdviPins(Psm5DiagUtil::getForceMeasPins(
        iPinsHdvi,
        slots[cage],
        forceChan,
        measChan,
        pinHdviForce,
        pinHdviMeas,
        pinsHdviBoth));
    if (foundCbit && foundHdviPins) { // both CBit and HDVI pins are found
        utl_IPinML iPinUsableCbit(UTL_GetInternalPinML(pinUsableCbit));
        utl_IPinML iPinHdviForce(UTL_GetInternalPinML(pinHdviForce));
        utl_IPinML iPinHdviMeas(UTL_GetInternalPinML(pinHdviMeas));
        utl_IPinML iPinsHdviBoth(UTL_GetInternalPinML(pinsHdviBoth));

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
            iPinHdviForce,
            iPinHdviMeas,
            iPinsHdviBoth,
            cbitChan,
            slots[cage],
            forceChan,
            measChan,
            dlogId,
            dlogMsg.str());
    }
}

// Force 6.25V, measure current on HDVI channel 33, and measure voltage on channel 34 on slot 2 or 34
void PSM5_HDVILoadResistance::measure50Ohms(const utl_IPinML& iPinsHdvi, const utl_IPinML& iPinsSduCbit, int cage)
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
    PinML pinHdviForce;
    PinML pinHdviMeas;
    PinML pinsHdviBoth;
    // Create CBIT pin for channel 40 to connect 50 Ohms
    bool foundCbit(Psm5DiagUtil::getSduCbitPin(iPinsSduCbit, cbitChan, pinUsableCbit));
    // Create HDVI pins for channels 33 & 34 on slot 2 or 34
    bool foundHdviPins(Psm5DiagUtil::getForceMeasPins(
        iPinsHdvi,
        slots[cage],
        forceChan,
        measChan,
        pinHdviForce,
        pinHdviMeas,
        pinsHdviBoth));
    if (foundCbit && foundHdviPins) { // both CBit and HDVI pins are found
        utl_IPinML iPinUsableCbit(UTL_GetInternalPinML(pinUsableCbit));
        utl_IPinML iPinHdviForce(UTL_GetInternalPinML(pinHdviForce));
        utl_IPinML iPinHdviMeas(UTL_GetInternalPinML(pinHdviMeas));
        utl_IPinML iPinsHdviBoth(UTL_GetInternalPinML(pinsHdviBoth));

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
            iPinHdviForce,
            iPinHdviMeas,
            iPinsHdviBoth,
            cbitChan,
            slots[cage],
            forceChan,
            measChan,
            dlogId,
            dlogMsg.str());
    }
}

bool PSM5_HDVILoadResistance::runtest(const utl_IPinML& iPinsHdvi, const utl_IPinML& iPinsSduCbit, const utl_IPinML& iPinsSduPowerSupply, int cage)
{
    // common parameters all resistances
    verbose = 0;
    iclampMin = 0.0;
    iclampMax = 0.0;
    vclampMin = 0.0;
    vclampMax = 0.0;
    mvPctLimit = 0.0;
    resPctLimit = 0.0;
    measSamples = 1;
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("IclampMin", iclampMin);
    DiagSupportLib::GetCharParameter("IclampMax", iclampMax);
    DiagSupportLib::GetCharParameter("VclampMin", vclampMin);
    DiagSupportLib::GetCharParameter("VclampMax", vclampMax);
    DiagSupportLib::GetCharParameter("MvPctLimit", mvPctLimit);
    DiagSupportLib::GetCharParameter("ResPctLimit", resPctLimit);
    DiagSupportLib::GetTaskParameter("MeasSamples", measSamples, 0);

    PinML pinsHdvi(UTL_GetPinMLFromPgid(iPinsHdvi.GetPgid()));
    PinML pinsSduCbit(UTL_GetPinMLFromPgid(iPinsSduCbit.GetPgid()));
    PinML pinsSduPowerSupply(UTL_GetPinMLFromPgid(iPinsSduPowerSupply.GetPgid()));

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    // 5. Set boards to default state and enable SDU power supply R5V.
    VI.SetSource(pinsHdvi, VI_SOURCE_VIS);
    VI.InitializeMeasure(pinsHdvi);
    VI.Disconnect(pinsHdvi);
    VI.Gate(pinsHdvi, VI_GATE_OFF_LOZ);
    SYS.EnableDUTPower(pinsSduPowerSupply);
    TIME.Wait(0.1);

    // 6. Open all CBIT channels before measuring resistor values.
    CBIT.Open(pinsSduCbit);

    // 7. Measure the 1 KOhm resistor
    measure1KOhms(iPinsHdvi, iPinsSduCbit, cage);

    // 8. Measure the 12 Ohm resistor
    measure12Ohms(iPinsHdvi, iPinsSduCbit, cage);

    // 9. Measure the 3 Ohm resistor
    measure3Ohms(iPinsHdvi, iPinsSduCbit, cage);

    // 10. Measure the 50 Ohm resistor
    measure50Ohms(iPinsHdvi, iPinsSduCbit, cage);

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return (statusPSM5Cage[cage]);
}

LTXC::DCVAPI::DiagStatus PSM5_HDVILoadResistance::Execute(const utl_IPinML& iPins)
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

    PinML validHdviPins;
    PinML validSduCbitPins;
    PinML validSduPowerSupplyPins;

    ResContact = (skipPsm5Check) ? 0.2 : 0.7;

    if (skipPsm5Check) { // No DDIF Tower but Square Loadboard
        validSlotsHdvi.clear(); // skip slot validation since iPins contain the pins of this instrument
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));

        for (int cage(0); cage < MAX_NUM_OF_CAGES; ++cage) {
            std::set<int> validSlotsHdviByCage;
            if (!Psm5DiagUtil::getSlotSetByCage(iPins, cage, validSlotsHdviByCage))
                continue;
            std::set<int> validSlotsSduByCage;
            if (!Psm5DiagUtil::getSlotSetByCage(validSlotsSdu, cage, validSlotsSduByCage))
                continue;

            // 2. Create all valid HDVI pins based on the specified HDVI SlotList and HDVI PinList.
            Psm5DiagUtil::GetValidViPinML(iPins, pins, Psm5DiagUtil::Hdvi, validSlotsHdviByCage, validHdviPins, skipPsm5Check);
            if (validHdviPins.GetNumPins() <= 0)
                continue;
            utl_IPinML validHdviIPins = UTL_GetInternalPinML(validHdviPins);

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

            //this will regenerate the HDVI pins. It is needed so we don't get an exception if non-PSM diags are run first.
            UTL_SYSTEMDIAG::LoadDiamondResource(validHdviPins, UTL_SYSTEMDIAG::ViPinType);

            runtest(validHdviIPins, validSduCbitIPins, validSduPowerSupplyIPins, cage); // pass the full pin list
        }
    } else { // DDIF Tower and Checker Loadboard
        const char *pinList;
        // Due to a bug in GetCharParameter, must copy the string to a temp buffer
        // before calling GetCharParameter again.
        DCVAPI::DiagSupportAPI::GetCharParameter("PinList", pinList);
        pinListBuff = std::string(pinList);

        const char *slotListHdvi;
        DCVAPI::DiagSupportAPI::GetCharParameter("SlotListHdvi", slotListHdvi);
        std::string const slotListHdviBuff(slotListHdvi);
        Psm5DiagUtil::getSlotSet(slotListHdviBuff, validSlotsHdvi);

        PinML allHdviPins(pinListBuff.c_str());

        //this will regenerate the HDVI pins. It is needed so we don't get an exception if non-PSM diags are run first.
        UTL_SYSTEMDIAG::LoadDiamondResource(allHdviPins, UTL_SYSTEMDIAG::ViPinType);

        const Core::Resource psm5Rsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(psm5Rsrc); !slotItr.atEnd(); ++slotItr) {
            int const slot(slotItr.getSlotId());
            int const cage(slot/FIRST_THCTL_SLOT);

            std::set<int> validSlotsHdviByCage;
            if (!Psm5DiagUtil::getSlotSetByCage(iPins, validSlotsHdvi, cage, validSlotsHdviByCage))
                continue;
            std::set<int> validSlotsSduByCage;
            if (!Psm5DiagUtil::getSlotSetByCage(iPins, validSlotsSdu, cage, validSlotsSduByCage))
                continue;

            // 2. Create all valid HDVI pins based on the specified HDVI SlotList and HDVI PinList.
            Psm5DiagUtil::GetValidViPinML(iPins, allHdviPins, Psm5DiagUtil::Hdvi, validSlotsHdviByCage, validHdviPins, skipPsm5Check);
            if (validHdviPins.GetNumPins() <= 0)
                continue;
            utl_IPinML validHdviIPins = UTL_GetInternalPinML(validHdviPins);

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

            runtest(validHdviIPins, validSduCbitIPins, validSduPowerSupplyIPins, cage); // pass the full pin list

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

void PSM5_HDVILoadResistance::TaskCleanup(const utl_IPinML& iPins)
{
    PinML allHdviPins(skipPsm5Check ? UTL_GetPinMLFromPgid(iPins.GetPgid()) : pinListBuff.c_str());
    PinML allSduCbitPins(pinListSduCbitBuff.c_str());
    PinML allSduPowerSupply(pinListSduPowerSupplyBuff.c_str());

    PinML validHdviPins;
    PinML validSduCbitPins;
    PinML validSduPowerSupplyPins;

    Psm5DiagUtil::GetValidViPinML(iPins, allHdviPins, Psm5DiagUtil::Hdvi, validSlotsHdvi, validHdviPins, skipPsm5Check);
    if (validHdviPins.GetNumPins() <= 0)
        return; 

    Psm5DiagUtil::GetValidSDUPinML(iPins, allSduCbitPins, validSlotsSdu, validSduCbitPins, skipPsm5Check);
    if (validSduCbitPins.GetNumPins() <= 0)
        return;

    Psm5DiagUtil::GetValidSDUPinML(iPins, allSduPowerSupply, validSlotsSdu, validSduPowerSupplyPins, skipPsm5Check);
    if (validSduPowerSupplyPins.GetNumPins() <= 0)
        return;

    // 11. Clean up: initialize measure, force 0V, disconnect, gate off, open CBit, and disable power supply.
    VI.InitializeMeasure(validHdviPins);
    VI.Force(validHdviPins, VI_FORCE_I, 0.0, 0.256, 7.0, 7.0, -7.0, UTL_VOID);
    VI.Force(validHdviPins, VI_FORCE_V, 0.0, 7.0, 0.256, 0.2, -0.2, UTL_VOID);
    VI.Disconnect(validHdviPins);
    VI.Gate(validHdviPins, VI_GATE_OFF_LOZ);

    CBIT.Open(validSduCbitPins);

    SYS.DisableDUTPower(validSduPowerSupplyPins);
    TIME.Wait(0.1);
}

