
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
// Module: PSM5_PMVIxCurrentLeakage.cpp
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
#include "PSM5_PMVIxCurrentLeakage.h"
#include "PSM_TestID_Registry.h"
#include "DcvApiDiagSupport.h"
#include "PSM5_Dlog.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace UTL;

bool PSM5_PMVIxCurrentLeakage::runtest(const utl_IPinML& iPins)
{
    int verbose(0);
    double fvForAllPins(0.0);
    double fvForTestPin(0.0);
    double fvRange(0.0);
    double iforce(0.0);
    double fiRange(0.0);
    double miRange(0.0);
    double iclampMin(0.0);
    double iclampMax(0.0);
    double expect(0.0);
    double lowLimit(0.0);
    double highLimit(0.0);
    int measSamples(1);
    int samplesAvgCount(1);
    double delayPerSampleAvg(0.0);
    int const leakageDlogId(0);
    bool const isSim(TesterBusIf::isSimMode());

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("FvForAllPins", fvForAllPins);
    DiagSupportLib::GetCharParameter("FvForTestPin", fvForTestPin);
    DiagSupportLib::GetCharParameter("FvRange", fvRange);
    DiagSupportLib::GetCharParameter("MiRange", miRange);
    DiagSupportLib::GetCharParameter("IclampMin", iclampMin);
    DiagSupportLib::GetCharParameter("IclampMax", iclampMax);
    DiagSupportLib::GetTaskParameter("MeasSamples", measSamples, 0);
    DiagSupportLib::GetTaskParameter("SamplesAvgCount", samplesAvgCount, 0);
    DiagSupportLib::GetTaskParameter("DelayPerSampleAvg", delayPerSampleAvg, 0);
    DiagSupportLib::GetTaskLimits("Leakage", expect, lowLimit, highLimit, 0.0, 0.0, 0.0);

    PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    // 2. Initialize measure, connect, gate on, set measure range,
    // and set measure samples
    VI.InitializeMeasure(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ(pins, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetSamplesAverageCount(pins, samplesAvgCount);
    VI.SetMeasureDelay(pins, delayPerSampleAvg * samplesAvgCount);
    VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
    VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, 20e-9);

    // 3. FV 0V on all pins
    VI.Force(pins, VI_FORCE_V, fvForAllPins, fvRange, iclampMax, iclampMin);

    int pinIdx(0);
    for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr, ++pinIdx) {
        // loop through each channel to create pin group of same channels across all slots
        // to be tested in parallel
        int const testSlot((*pinItr).GetBoardSlot());
        int const testChan((*pinItr).GetBoardChannel()+1);
        int const testCage(testSlot/FIRST_THCTL_SLOT);
        PinM testPin(UTL_GetPinMFromPgid((*pinItr).GetPgid()));

        // 4. FV 2V on the test pin
        VI.ForceV(testPin, fvForTestPin, fvRange);
        TIME.Wait(200e-3);

        // 5. MI on all pins
        int const numPins(pins.GetNumPins());
        FloatM1D iMeasM1D(numPins, 0.0);
        FloatM1D iSimM1D(numPins, 0.0);
        // must set miRange after forcing voltage; otherwise, it will change to a bigger range.
        VI.SetMeasureIRange(pins, miRange);
        VI.MeasureIAverage(pins, iMeasM1D, iSimM1D);

        std::stringstream dlogMsg;
        dlogMsg << "FV " << fvForTestPin << "V on test slot " << testSlot << " chan " << testChan;

        // 6. Datalog all channels if the SUPPORT_INFO flag is set
        int ipinIdx(0);
        for (utl_IPinMLIter ipinItr(iPins.Begin()); !ipinItr.End(); ++ipinItr, ++ipinIdx) {
            int const slot((*ipinItr).GetBoardSlot());
            int const chan((*ipinItr).GetBoardChannel()+1);
            int const cage(slot/FIRST_THCTL_SLOT);
            double const iMeas(isSim ? expect : iMeasM1D[SITE_1][ipinIdx]);

            // TODO: a workaround fix for the incorrect schematic on DDIF tower for HDVI/PMVIx channel 45 & 46
            // Remove this code when he DDIF tower is fixed.
            double const lLimit((slot==2 && (chan==45||chan==46||chan==47||chan==48)) ? 100*lowLimit  : lowLimit);
            double const hLimit((slot==2 && (chan==45||chan==46||chan==47||chan==48)) ? 100*highLimit : highLimit);

            statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                /* testID   */ leakageDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ iMeas,
                /* expected */ expect,
                /* loLim    */ lLimit,
                /* hiLim    */ hLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DLOG_UNIT_AMP,
                /* comment  */ dlogMsg.str().c_str());
        }

        // 7. FV 0V on the test pin
        VI.ForceV(testPin, fvForAllPins, fvRange);

        // 8. Increment the test pin to the next pin
        // 9. Repeat steps 4 to 8 until all channels are tested.
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

   return (statusPSM5Cage[0] & statusPSM5Cage[1]);
}

LTXC::DCVAPI::DiagStatus PSM5_PMVIxCurrentLeakage::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    GenericDlog::useRegistry(PSM_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, false); // false is for no loadboard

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

void PSM5_PMVIxCurrentLeakage::TaskCleanup(const utl_IPinML& iPins)
{
    // 10. Clean up: initialize measure, force 0V, disconnect, gate off for all channels from DUT.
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
