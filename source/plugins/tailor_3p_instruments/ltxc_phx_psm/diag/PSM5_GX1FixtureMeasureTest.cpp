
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
// Module: PSM5_GX1FixtureMeasureTest.cpp
//
// Purpose: GX1 Fixture Timing Measure test
//
// History:
//  07/28/2021
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "UnisonDlog.h"
#include "UDSDiagSupport.h"                             // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "PSM5_GX1FixtureMeasureTest.h"
#include "dev/DcvApiGenericDlog.h"
#include "genericDlog.h"
#include "DcvApiDiagSupport.h"
#include "PSM_TestID_Registry.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "PSM5_DiagUtil.h"
#include "DcvDlogControl.h"
#include "PSM5_Dlog.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;

namespace
{
    std::map <std::string,double> diLengths;
}

bool PSM5_GX1FixtureMeasureTest::runtest(const utl_IPinML& allGx1Ipins)
{
    PinML allGx1Pins(UTL_GetPinMLFromPgid(allGx1Ipins.GetPgid()));
    bool isSim(TesterBusIf::isSimMode());
    int testID = 0;

    BoolS LoadFromFile(false);
    StringS CalibrationFile("PSM5GX1FixtureCalTdrMeas");

    setenv("ev_TcalNoPrompt", "1", 1); // don't ask to remove the part from the DUT

    DIGITAL.CalibrateFixture(allGx1Pins, CalibrationFile, LoadFromFile);

    Psm5DiagUtil::getGx1FixtureCalVal(allGx1Ipins, CalibrationFile, diLengths);

    DiagSupportLib::GetCharParameter("LogSTDF", logStdf);
    if (!logStdf)
        DcvDlogControl::SetStdfEnable(false);

    for (utl_IPinMLIter pIter = allGx1Ipins.Begin(); !pIter.End(); ++ pIter)
    {
        int slot(pIter->GetBoardSlot());
        int cage = slot/FIRST_THCTL_SLOT;
        int chan =  (*pIter).GetBoardChannel(); 
        double expect = 0;
        double loLim = 0;
        double hiLim = 0;

        if (chan < 128)
        {
            testID = 0;
            DiagSupportLib::GetTaskLimits("DILengthShort", expect, loLim, hiLim, 3.0e-9, 2.0e-9, 10.0e-9);
        }
        else
        {
            testID = 500;
            DiagSupportLib::GetTaskLimits("DILengthLong", expect, loLim, hiLim, 5.0e-9, 2.0e-9, 10.0e-9);
        }

        UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
        const char *res_name = RM -> GetResourceName((*pIter).GetResource());
        double diLength = diLengths[res_name];
        if (isSim)
            diLength = expect;
        const std::string logMsgStr("DI Length Measurement");

        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                       testID, slot, chan, diLength,
                                       expect, loLim, hiLim, 
                                       DLOG_SCALE_AUTO, DLOG_UNIT_SEC,
                                       logMsgStr.c_str());
    }

    if (!logStdf)
        DcvDlogControl::SetStdfEnable(true);
    return (statusPSM5Cage[0] & statusPSM5Cage[1]);
}


LTXC::DCVAPI::DiagStatus PSM5_GX1FixtureMeasureTest::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, false); // false is for no loadboard

    PinML allGx1Pins;
    if (skipPsm5Check) {
        validSlots.clear(); // skip slot validation since iPins contain the pins of this instrument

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
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
        {
            int slotNum(slotItr.getSlotId());
            int cage = slotNum/FIRST_THCTL_SLOT;

            if (statusPSM5Cage[cage])
                GenericDlog::DLogPassMessage(slotNum, 0, 0, "", "");
            else
                GenericDlog::DLogFailMessage(slotNum, 0, 0, "Failed Fixture Calibration", "");
        }
    }

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PSM5_GX1FixtureMeasureTest::TaskCleanup(const utl_IPinML& iPins)
{
    if (!logStdf)
        DcvDlogControl::SetStdfEnable(true);
}

