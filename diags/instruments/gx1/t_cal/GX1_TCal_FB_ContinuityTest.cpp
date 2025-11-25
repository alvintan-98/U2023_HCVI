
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
// Module: GX1_TCal_FB_Continuity.cpp
//
// Purpose: GX1 Timing Cal FingerBoard continuity test
//
// History:
//  05/20/2021
//      Created
//
//////////////////////////////////////////////////////////////////////////


#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"              //for MainStreet access.
#include "UnisonDiag.h"
#include "GX1_TCal_TestID_Registry.h"   // for GX1_TCal_Registry
#include "testerbus/manager/TesterBusIf.h"
#include "UnisonDlog.h"
#include "../common/GX1_DiagUtil.h"
#include "GX1_TCal_FB_ContinuityTest.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace DCV::GX1;                   // for the support functions
using namespace PHX_GX1;                    // general Phoenix registers


bool GX1_TCal_FB_Continuity::runtest(const utl_IPinML& iPins)
{
    bool status(true);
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
    DiagSupportLib::GetCharParameter("SkipFBCheck", skipFBCheck);
    DiagSupportLib::GetCharParameter("SwitchDriveLoadChs", switchDriveLoadChs);
    DiagSupportLib::GetCharParameter("FIRangeCurrent", fiRangeCurrent);
    DiagSupportLib::GetCharParameter("MIRangeCurrent", miRangeCurrent);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("FVLoadVoltage", fvLoadVoltage);
    DiagSupportLib::GetCharParameter("FIDriveCurrent", fiDriveCurrent);


    DiagSupportLib::GetTaskLimits("ChPairEvenOddResLimit", chPairEvenOddResExpect, chPairEvenOddResLoLimit, chPairEvenOddResHiLimit, 0.0, 0.0, 0.0);

    int selEvenOddRole = (switchDriveLoadChs) ? 1 : 0;

    PinGroupFilter filtGrpBy1(iPins, 1); 
    SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
    std::string fbName  = "LTXC_FB_GX1_ODDEVEN";
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());

    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){

        utl_IPinML thisSlotiPins = (*slotItr).second;
        int slot=(*slotItr).first;

        // check for correct FB.
        if ((!LTXC::Core::TesterBusIf().isSimMode()) && (skipFBCheck==false)){
            int module;
            translator.systemSlot2physicalCageSlot(slot, module);
            if (Phx_digitalUtils::rightFingerBoard(Phx_digitalUtils::getMainStreet(module), slot, fbName) == false)
            {
                std::string errMsg = "GX1 Odd/Even is required.";
                GenericDlog::DLogFailMessage(slot, 0, 1, "ERROR ", errMsg.c_str());
                return status;
            }
        }
    }

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    PinGroupFilter filtGrpDriveChs(iPins, 2, selEvenOddRole);
    utl_IPinML iPinsDriveChs = filtGrpDriveChs.PinMLGroup();
    PinML pinMLDriveChs(UTL_GetPinMLFromPgid(iPinsDriveChs.GetPgid()));

    PinGroupFilter filtGrpLoadChs(iPins, 2, ((selEvenOddRole+1)%2));
    utl_IPinML iPinsLoadChs = filtGrpLoadChs.PinMLGroup();
    PinML pinMLLoadChs(UTL_GetPinMLFromPgid(iPinsLoadChs.GetPgid()));


    //Set to a defined initial state
    DIGITAL.SetInstrumentMode(pins, "GX1:PWRMODE:HISPEED");
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

    VI.InitializeMeasure(pins);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

    //Set Load channels to FV
    VI.ForceV(pinMLLoadChs, fvLoadVoltage);

    //Set Drive channels to FI
    VI.ForceI(pinMLDriveChs, fiDriveCurrent, fiRangeCurrent);

    //MV on all pins
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureVRange(pins, fvLoadVoltage);


    VI.ClearMeasurements(pins);//Clear measurement buffer/fifo 
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);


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

        int pairNum = chan/2;

        double driveChsMV(*driveChsMVM1DIter);

        chPairDeltaMV[slot][pairNum] = driveChsMV;


        if (verbose & SUPPORT_INFO) {

            if(isSim) {
                driveChsMV = fvLoadVoltage;
                chPairDeltaMV[slot][pairNum] = fvLoadVoltage;
            }

            status &= GenericDlog::DLog(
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

        int pairNum = chan/2;

        double loadChsMV(*loadChsMVM1DIter);

        chPairDeltaMV[slot][pairNum] -= loadChsMV;


        if (verbose & SUPPORT_INFO) {

            if(isSim) {
                loadChsMV = fvLoadVoltage;
                chPairDeltaMV[slot][pairNum] = fvLoadVoltage;
            }

            status &= GenericDlog::DLog(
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
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureIRange(pins, fiRangeCurrent);


    VI.ClearMeasurements(pins);//Clear measurement buffer/fifo 
    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);


    FloatM1D driveChsMIM1D(pinMLDriveChs.GetNumPins(), 0.0);
    VI.ReadMeasureAverage(pinMLDriveChs, driveChsMIM1D, 0.0);

    FloatM1D loadChsMIM1D(pinMLLoadChs.GetNumPins(), 0.0);
    VI.ReadMeasureAverage(pinMLLoadChs, loadChsMIM1D, 0.0);


    //Calculate average current going through Drive and Load channels (abs(MIeven) + abs(MIodd))
    utl_IRWFloatM1DIter driveChsMIM1DIter(driveChsMIM1D, pinItr);

    for (pinItr = iPinsDriveChs.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();

        int pairNum = chan/2;

        double driveChsMI(*driveChsMIM1DIter);

        chPairAvgMI[slot][pairNum] = driveChsMI;


        if (verbose & SUPPORT_INFO) {

            if(isSim) {
                driveChsMI = fiDriveCurrent;
                chPairAvgMI[slot][pairNum] = fiDriveCurrent;
            }

            status &= GenericDlog::DLog(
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

        int pairNum = chan/2;

        double loadChsMI(*loadChsMIM1DIter);

        chPairAvgMI[slot][pairNum] = (chPairAvgMI[slot][pairNum] - loadChsMI)/2; //get average current from driver and load channels


        if (verbose & SUPPORT_INFO) {

            if(isSim) {
                loadChsMI = fiDriveCurrent;
                chPairAvgMI[slot][pairNum] = fiDriveCurrent;
            }

            status &= GenericDlog::DLog(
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

        int pairNum = chan/2;

        double chPairEvenOddRes = chPairDeltaMV[slot][pairNum]/chPairAvgMI[slot][pairNum];

        if(isSim)
            chPairEvenOddRes = chPairEvenOddResExpect;


        status &= GenericDlog::DLog(
                /* testID   */ chPairEvenOddResDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ chPairEvenOddRes,
                /* expected */ chPairEvenOddResExpect,
                /* loLim    */ TR_NO_FLOAT,
                /* hiLim    */ chPairEvenOddResHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_OHM,
                /* comment  */ "Odd-Even channel connection path resistance.");

        if (chPairEvenOddRes < 0.0)
            GenericDlog::DLogFailMessage(slot, chan, chPairEvenOddResDlogId, "", "Resistance value is negative.");

    }

    return status;
}


LTXC::DCVAPI::DiagStatus GX1_TCal_FB_Continuity::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(GX1_TCal_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void GX1_TCal_FB_Continuity::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //Clean up
    VI.ForceV(pins, 0.0);

    VI.Disconnect(pins);
    VI.InitializeMeasure(pins);
}
