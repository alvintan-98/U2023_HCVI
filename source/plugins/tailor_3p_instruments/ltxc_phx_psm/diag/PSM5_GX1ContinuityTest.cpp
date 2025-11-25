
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
// Module: PSM5_GX1ContinuityTest.cpp
//
// Purpose: GX1 Timing Cal FingerBoard continuity test
//
// History:
//  05/20/2021
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/PinGroupFilter.h"
#include "UnisonDlog.h"
#include "UDSDiagSupport.h"                             // DiagSupportLib::GetTaskParameter
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"      //for MainStreet access.
#include "UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "PSM5_GX1ContinuityTest.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "dev/DcvApiGenericDlog.h"
#include "genericDlog.h"
#include "PSM_TestID_Registry.h"
#include "dev/DcvApiDiagSupport.h"
#include "PSM5_DiagUtil.h"
#include "dev/PinGroupFilter.h"
#include "PSM5_Dlog.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;

bool PSM5_GX1ContinuityTest::runtest(const utl_IPinML& allGx1Ipins)
{
    const PinML allGx1Pins(UTL_GetPinMLFromPgid(allGx1Ipins.GetPgid()));
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);
    bool skipFBCheck(false);
    bool switchDriveLoadChs(false);
    double fiRangeCurrent(0.0);
    double miRangeCurrent(0.0);
    int measSamples(1);
    double fvLoadVoltage(0.0);
    double fiDriveCurrent(0.0);
    double tpIloadPercentLimit(0.0);
    double tpIloadOffsetLimit(0.0);

    const int SUPPORT_INFO(0x1);

    std::map<int,std::map<int,double>> chPairDeltaMV; //indexed by slot and channel pair number;
    std::map<int,std::map<int,double>> chPairAvgMI; //indexed by slot and channel pair number;

    double chPairEvenOddResExpect(0.0);
    double chPairEvenOddResLoLimit(0.0);
    double chPairEvenOddResHiLimit(0.0);
    int chPairEvenOddResDlogId(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("FIRangeCurrent", fiRangeCurrent);
    DiagSupportLib::GetCharParameter("MIRangeCurrent", miRangeCurrent);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("FVLoadVoltage", fvLoadVoltage);
    DiagSupportLib::GetCharParameter("FIDriveCurrent", fiDriveCurrent);
    DiagSupportLib::GetTaskLimits("ChPairEvenOddResLimit", chPairEvenOddResExpect, chPairEvenOddResLoLimit, chPairEvenOddResHiLimit, 0.0, 0.0, 0.0);

    int selEvenOddRole = (switchDriveLoadChs) ? 1 : 0;

    PinGroupFilter filtGrpDriveChs(allGx1Ipins, 2, selEvenOddRole);
    utl_IPinML iPinsDriveChs = filtGrpDriveChs.PinMLGroup();
    PinML pinMLDriveChs(UTL_GetPinMLFromPgid(iPinsDriveChs.GetPgid()));

    PinGroupFilter filtGrpLoadChs(allGx1Ipins, 2, ((selEvenOddRole+1)%2));
    utl_IPinML iPinsLoadChs = filtGrpLoadChs.PinMLGroup();
    PinML pinMLLoadChs(UTL_GetPinMLFromPgid(iPinsLoadChs.GetPgid()));


    //Set to a defined initial state
    DIGITAL.SetInstrumentMode(allGx1Pins, "GX1:PWRMODE:HISPEED");
    DIGITAL.Disconnect(allGx1Pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(allGx1Pins, DIGITAL_DRV_MODE_OFF);

    VI.InitializeMeasure(allGx1Pins);
    VI.Connect(allGx1Pins, VI_TO_DUT, VI_MODE_LOCAL);

    //Set Load channels to FV
    VI.ForceV(pinMLLoadChs, fvLoadVoltage);

    //Set Drive channels to FI
    VI.ForceI(pinMLDriveChs, fiDriveCurrent, fiRangeCurrent);

    //MV on all pins
    VI.SetMeasureSamples(allGx1Pins, measSamples);
    VI.SetMeasureVRange(allGx1Pins, fvLoadVoltage);


    VI.ClearMeasurements(allGx1Pins);//Clear measurement buffer/fifo 
    VI.StartMeasure(allGx1Pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);


    FloatM1D driveChsMVM1D(pinMLDriveChs.GetNumPins(), 0.0);
    VI.ReadMeasureAverage(pinMLDriveChs, driveChsMVM1D, 0.0);

    FloatM1D loadChsMVM1D(pinMLLoadChs.GetNumPins(), 0.0);
    VI.ReadMeasureAverage(pinMLLoadChs, loadChsMVM1D, 0.0);


    //Calculate Voltage difference between Drive and Load channels (MVeven - MVodd)
    utl_IPinMLIter pinItr;

    utl_IRWFloatM1DIter driveChsMVM1DIter(driveChsMVM1D, pinItr);

    for (pinItr = iPinsDriveChs.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();
        int cage = slot/FIRST_THCTL_SLOT;

        int pairNum = chan/2;

        double driveChsMV(*driveChsMVM1DIter);

        chPairDeltaMV[slot][pairNum] = driveChsMV;


        if (verbose & SUPPORT_INFO) {

            if(isSim) {
                driveChsMV = fvLoadVoltage;
                chPairDeltaMV[slot][pairNum] = fvLoadVoltage;
            }

            statusPSM5Cage[cage] &= GenericDlog::DLog(
                    /* testID   */ chPairEvenOddResDlogId+1000,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ driveChsMV,
                    /* expected */ TR_NO_FLOAT,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ TR_NO_FLOAT,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ "VERBOSE Voltage at Drive channel");

        }
    }


    utl_IRWFloatM1DIter loadChsMVM1DIter(loadChsMVM1D, pinItr);

    for (pinItr = iPinsLoadChs.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();
        int cage = slot/FIRST_THCTL_SLOT;

        int pairNum = chan/2;

        double loadChsMV(*loadChsMVM1DIter);

        chPairDeltaMV[slot][pairNum] -= loadChsMV;


        if (verbose & SUPPORT_INFO) {

            if(isSim) {
                loadChsMV = fvLoadVoltage;
                chPairDeltaMV[slot][pairNum] = fvLoadVoltage;
            }

            statusPSM5Cage[cage] &= GenericDlog::DLog(
                    /* testID   */ chPairEvenOddResDlogId+2000,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ loadChsMV,
                    /* expected */ TR_NO_FLOAT,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ TR_NO_FLOAT,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ "VERBOSE Voltage at Load channel");

        }
    }


    //MI on all pins
    VI.SetMeasureSamples(allGx1Pins, measSamples);
    VI.SetMeasureIRange(allGx1Pins, fiRangeCurrent);


    VI.ClearMeasurements(allGx1Pins);//Clear measurement buffer/fifo 
    VI.StartMeasure(allGx1Pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);


    FloatM1D driveChsMIM1D(pinMLDriveChs.GetNumPins(), 0.0);
    VI.ReadMeasureAverage(pinMLDriveChs, driveChsMIM1D, 0.0);

    FloatM1D loadChsMIM1D(pinMLLoadChs.GetNumPins(), 0.0);
    VI.ReadMeasureAverage(pinMLLoadChs, loadChsMIM1D, 0.0);


    //Calculate average current going through Drive and Load channels (abs(MIeven) + abs(MIodd))
    utl_IRWFloatM1DIter driveChsMIM1DIter(driveChsMIM1D, pinItr);

    for (pinItr = iPinsDriveChs.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();
        int cage = slot/FIRST_THCTL_SLOT;

        int pairNum = chan/2;

        double driveChsMI(*driveChsMIM1DIter);

        chPairAvgMI[slot][pairNum] = driveChsMI;


        if (verbose & SUPPORT_INFO) {

            if(isSim) {
                driveChsMI = fiDriveCurrent;
                chPairAvgMI[slot][pairNum] = fiDriveCurrent;
            }

            statusPSM5Cage[cage] &= GenericDlog::DLog(
                    /* testID   */ chPairEvenOddResDlogId+3000,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ driveChsMI,
                    /* expected */ TR_NO_FLOAT,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ TR_NO_FLOAT,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ "VERBOSE Current at Drive channel");

        }
    }


    utl_IRWFloatM1DIter loadChsMIM1DIter(loadChsMIM1D, pinItr);

    for (pinItr = iPinsLoadChs.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();
        int cage = slot/FIRST_THCTL_SLOT;

        int pairNum = chan/2;

        double loadChsMI(*loadChsMIM1DIter);

        chPairAvgMI[slot][pairNum] = (chPairAvgMI[slot][pairNum] - loadChsMI)/2; //get average current from driver and load channels


        if (verbose & SUPPORT_INFO) {

            if(isSim) {
                loadChsMI = fiDriveCurrent;
                chPairAvgMI[slot][pairNum] = fiDriveCurrent;
            }

            statusPSM5Cage[cage] &= GenericDlog::DLog(
                    /* testID   */ chPairEvenOddResDlogId+4000,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ loadChsMI,
                    /* expected */ TR_NO_FLOAT,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ TR_NO_FLOAT,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ "VERBOSE Current at Load channel");

        }
    }


    //Calculate resistance between Drive(Even) and Load(Odd) channels.
    for (pinItr = iPinsDriveChs.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();
        int cage = slot/FIRST_THCTL_SLOT;

        int pairNum = chan/2;

        double chPairEvenOddRes = chPairDeltaMV[slot][pairNum]/chPairAvgMI[slot][pairNum];

        int testID = chPairEvenOddResDlogId;
        double expectedVal = chPairEvenOddResExpect;
        double lowLim = chPairEvenOddResLoLimit;
        double highLim = chPairEvenOddResHiLimit;
        if (127 < chan && !skipPsm5Check)
        {
            testID = chPairEvenOddResDlogId + 500;
            expectedVal += 22.0; // 13.5 Ohm resistance on path to the DUT for each paired channel.
            lowLim += 22.0; // 13.5 Ohm resistance on path to the DUT for each paired channel.
            highLim += 22.0; // 13.5 Ohm resistance on path to the DUT for each paired channel.
        }

        if(isSim)
            chPairEvenOddRes = expectedVal;

        std::stringstream dlogMsgRes;
        dlogMsgRes << chan << "/" << (chan+1) << " channel pair";

        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                /* testID   */ testID,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ chPairEvenOddRes,
                /* expected */ expectedVal,
                /* loLim    */ (skipPsm5Check) ? TR_NO_FLOAT : lowLim,
                /* hiLim    */ highLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_OHM,
                /* comment  */ dlogMsgRes.str().c_str());

        if (chPairEvenOddRes < 0.0)
            GenericDlog::DLogFailMessage(slot, chan, chPairEvenOddResDlogId, "", "Resistance value is negative.");

    }

    return (statusPSM5Cage[0] & statusPSM5Cage[1]);
}

LTXC::DCVAPI::DiagStatus PSM5_GX1ContinuityTest::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, true); // true is for loadboard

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

        const PinML pinListPins(pinListBuff.c_str());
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

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PSM5_GX1ContinuityTest::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pinListPins(skipPsm5Check ? UTL_GetPinMLFromPgid(iPins.GetPgid()) : pinListBuff.c_str());
    PinML allGx1Pins;
    Psm5DiagUtil::GetValidViPinML(iPins, pinListPins, Psm5DiagUtil::Gx1, validSlots, allGx1Pins, skipPsm5Check);

    //Clean up
    if (allGx1Pins.GetNumPins() > 0) {
        VI.InitializeMeasure(allGx1Pins);

        VI.ForceV(allGx1Pins, 0.0);

        VI.Disconnect(allGx1Pins);

        VI.Gate(allGx1Pins, VI_GATE_OFF_LOZ);
    }
}
