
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
// Module: GX1_CurrentLeakageTest.cpp
//
// Purpose: Do leakage check.
//
// History:
//          07/22/2021   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "dev/PinGroupFilter.h"
#include "UnisonDlog.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "PSM5_GX1CurrentLeakageTest.h"
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "dev/DcvApiGenericDlog.h"
#include "genericDlog.h"
#include "PSM_TestID_Registry.h"
#include "DcvApiDiagSupport.h"
#include "PSM5_DiagUtil.h"
#include "PSM5_Dlog.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace UTL;

void PSM5_GX1CurrentLeakageTest::InitParams(const utl_IPinML& /*iPins*/)
{
}

void PSM5_GX1CurrentLeakageTest::GetParams()
{
}

bool PSM5_GX1CurrentLeakageTest::runtest(const utl_IPinML& allGx1Ipins)
{
    int         test_id         = 0;
    int         numSamples;

    GetParams();

    numSamples = 30;

    PinML allGx1Pins(UTL_GetPinMLFromPgid(allGx1Ipins.GetPgid()));

    DIGITAL.SetDriveMode(allGx1Pins, DIGITAL_DRV_MODE_OFF); // Low Leakage mode?

    VI.Disconnect(allGx1Pins);

    const Core::Resource rsrc(allGx1Ipins.GetFilteredTesterBusResource());

    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    VI.SetMeasureIRange(allGx1Pins, 2e-6); // set IRange to 2uA
    VI.Connect(allGx1Pins, VI_TO_DUT, VI_MODE_LOCAL);

    // Force 0V to all chan
    VI.ForceV(allGx1Pins, 0);
    VI.Gate(allGx1Pins, VI_GATE_ON);

    PinGroupFilter filtGrpBySlot(allGx1Ipins, 1); 
    SlotIPinMLMap slotPinGrpBySlotMap(filtGrpBySlot.SlotPinMLGroupMap());

    // Force 2.5V on channel under test
    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBySlotMap.begin(); slotItr != slotPinGrpBySlotMap.end(); slotItr++ )
    {
        utl_IPinML thisSlotiPins = (*slotItr).second;
        PinML thisSlotPins(UTL_GetPinMLFromPgid(thisSlotiPins.GetPgid()));

        for (utl_IPinMLIter pinItr = ((*slotItr).second.Begin()); !pinItr.End(); ++pinItr)
        {
            // loop through each channel to create pin group of same channels across all slots
            // to be tested in parallel
            const int testSlot((*pinItr).GetBoardSlot());
            const int testChan((*pinItr).GetBoardChannel());
            const int cage(testSlot/FIRST_THCTL_SLOT);

            PinM pin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML iPin(UTL_GetInternalPinML(pin));

            // Force 2.5V to channel under test
            VI.ForceV(pin, 2.5);
            hwc.usDelay().wait(reg.getTag(25000).get()); // 25ms wait

            const std::string comment("FV 2.5V on test chan " + std::to_string(testChan));

            FloatM1D currMeas(thisSlotiPins.GetNumPins(), 0.0);
            double simVal = 0.0;
            FloatS timeout(0.1);
            VI.SetTimeout(timeout);
            VI.SetMeasureSamples(thisSlotPins,numSamples);  
        
            VI.StartMeasure(thisSlotPins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(thisSlotPins, currMeas, simVal);

            int ipinIdx(0);
            for (utl_IPinMLIter ipinItr(thisSlotiPins.Begin()); !ipinItr.End(); ++ipinItr, ++ipinIdx) {
                int const slot((*ipinItr).GetBoardSlot());
                int const chan((*ipinItr).GetBoardChannel());
                int const cage(slot/FIRST_THCTL_SLOT);

                statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                    /* testID   */ test_id,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ currMeas[SITE_1][ipinIdx],
                    /* expected */ 0.0,
                    /* loLim    */ -20e-9,
                    /* hiLim    */ 20e-9,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DLOG_UNIT_AMP,
                    /* comment  */ comment.c_str());
            }

            // Force 0V to channel under test
            VI.ForceV(pin, 0);
        }    // for pinItr
    } // for slotItr
    VI.Gate(allGx1Pins, VI_GATE_OFF_LOZ);

    return (statusPSM5Cage[0] & statusPSM5Cage[1]);
}

LTXC::DCVAPI::DiagStatus PSM5_GX1CurrentLeakageTest::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DCVAPI::DiagSupportAPI::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, false); // false is for no loadboard

    PinML allGx1Pins;
    if (skipPsm5Check) {
        validSlots.clear(); // skip slot validation since iPins contain the pins of this instrument

        // filter out unused channels
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidViPinML(iPins, pins, Psm5DiagUtil::Gx1, validSlots, allGx1Pins, skipPsm5Check);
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

        PinML pinListPins(pinListBuff.c_str());
        Psm5DiagUtil::GetValidViPinML(iPins, pinListPins, Psm5DiagUtil::Gx1, validSlots, allGx1Pins, skipPsm5Check);
    }

    if (allGx1Pins.GetNumPins() > 0) {
        utl_IPinML allGx1Ipins(UTL_GetInternalPinML(allGx1Pins));
        runtest(allGx1Ipins);
    } else {
        statusPSM5Cage[0] = statusPSM5Cage[1] = false;
    }

    if (!skipPsm5Check) {
        //Datalog PSM5 for status
        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
            int slotNum(slotItr.getSlotId());
            int cage = slotNum/FIRST_THCTL_SLOT;

            if (statusPSM5Cage[cage])
                GenericDlog::DLogPassMessage(slotNum, 0, 0, "", "");
            else
                GenericDlog::DLogFailMessage(slotNum, 0, 0, "", "");
        }
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

void PSM5_GX1CurrentLeakageTest::TaskCleanup(const utl_IPinML& iPins)
{
    PinML allGx1Pins;
    if (skipPsm5Check) {
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidViPinML(iPins, pins, Psm5DiagUtil::Gx1, validSlots, allGx1Pins, skipPsm5Check);
    } else {
        PinML pinListPins(pinListBuff.c_str());
        Psm5DiagUtil::GetValidViPinML(iPins, pinListPins, Psm5DiagUtil::Gx1, validSlots, allGx1Pins, skipPsm5Check);
    }
    if (allGx1Pins.GetNumPins() > 0) {
        // Force 0V to all chan
        VI.InitializeMeasure(allGx1Pins); // Needed?

        VI.ForceV(allGx1Pins, 0);

        VI.Disconnect(allGx1Pins);

        VI.Gate(allGx1Pins, VI_GATE_OFF_LOZ);
    }
}

