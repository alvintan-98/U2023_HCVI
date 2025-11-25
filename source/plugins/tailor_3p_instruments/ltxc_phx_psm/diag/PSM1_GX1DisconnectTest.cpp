/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Module: PSM1_GX1DisconnectTest.cpp
// Description:
//
// History:
//   2015/11/17  Create
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cstdlib>
#include "UnisonDiagnosticDrivers.h"
#include "UnisonDriver.h"
#include "include/Psm.h"             // adrivers

#include "PSM1_GX1DisconnectTest.h"
#include "PSM1_DiagUtil.h"

#include "dev/DcvApiGenericDlog.h"
#include "genericDlog.h"
#include "PSM_TestID_Registry.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/PinGroupFilter.h"

using namespace UTL;
using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace Core;
using LTXC::Cosmos::MicroSecDelay;

namespace {
    const int SAMPLE_COUNT = 30;
}; // namespace

PSM1_LoadGX1Cal::PSM1_LoadGX1Cal()
{
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus PSM1_LoadGX1Cal::Execute(const utl_IPinML& psm1Ipins)
{
    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // 'psm1Ipins' is the PSM1 pin list. Now find the GX1 pin list.
    // This will be all GX1 pins corresponding to PSM1 Disconnect channels, regardless
    // of what pins were selected in SMC+.
    const char *gx1PinSelect;
    DiagSupportAPI::GetCharParameter("GX_pin_list", gx1PinSelect);
    // Due to a bug in GetCharParameter, must copy the string to a temp buffer
    // before calling GetCharParameter again.
    std::string buff2(gx1PinSelect);
    PinML allGx1Pins(buff2.c_str());
    Core::Resource psmDisconnectRsrcs("PSM_Disconnect");
    utl_IPinML allGx1Ipins = UTL_GetInternalPinML(allGx1Pins);

    Core::Resource psm1SelectedRsrc(psm1Ipins.GetFilteredTesterBusResource());
    PinML gx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allGx1Ipins, psm1SelectedRsrc, gx1Pins);
    //std::cout << "gx1Pins: " << gx1Pins << std::endl;

#if 0
    for (PinMLIter pinItr = gx1Pins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetSlotNumber()[SITE_1];
        int chan = (*pinItr).GetSlotChannel()[SITE_1];
        std::cout << "PinML: gx1Slot = " << slot << ", chan = " << chan << std::endl;
    }
#endif

    utl_IPinML gx1Ipins = UTL_GetInternalPinML(gx1Pins);
    UTL_SYSTEMDIAG::LoadCal(gx1Pins, UTL_SYSTEMDIAG::DigitalPinType);

    for (utl_IPinMLIter pinItr = psm1Ipins.Begin(); !pinItr.End(); ++pinItr) {
        int psm1Slot = (*pinItr).GetBoardSlot();
        DLOG::DLogPassMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
    }

    return  DCVAPI::DIAGSTATUS_PASS;
}

// ======================================================================
// ========= PSM1_GX1DisconnectTest
// ======================================================================

void PSM1_GX1DisconnectTest::TaskCleanup(const utl_IPinML &psm1Ipins)
{
    // 'psm1Ipins' is the PSM1 pin list. Now find the GX1 pin list.
    // This will be all GX1 pins corresponding to PSM1 Disconnect channels, regardless
    // of what pins were selected in SMC+.
    const char *gx1PinSelect;
    DiagSupportAPI::GetCharParameter("GX_pin_list", gx1PinSelect);
    // Due to a bug in GetCharParameter, must copy the string to a temp buffer
    // before calling GetCharParameter again.
    std::string buff2(gx1PinSelect);
    PinML allGx1Pins(buff2.c_str());
    Core::Resource psmDisconnectRsrcs("PSM_Disconnect");
    Core::Resource psmAttconnectRsrcs("PSM_Attenuate");
    utl_IPinML allGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    utl_IPinML allDisGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    allDisGx1Ipins.FilterToTesterBusRsrc(psmDisconnectRsrcs);
    utl_IPinML allAttnGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    allAttnGx1Ipins.FilterToTesterBusRsrc(psmAttconnectRsrcs);

    Core::Resource psm1SelectedRsrc(psm1Ipins.GetFilteredTesterBusResource());
    PinML gx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allGx1Ipins, psm1SelectedRsrc, gx1Pins);

    PinML disGx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allDisGx1Ipins, psm1SelectedRsrc, disGx1Pins);
    PinML attnGx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allAttnGx1Ipins, psm1SelectedRsrc, attnGx1Pins);

    PSM.Connect(disGx1Pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    PSM.Connect(attnGx1Pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    MicroSecDelay::wait(100);

    VI.Force(gx1Pins, VI_FORCE_V, 0.0, 5.7, 75e-3);
    VI.Disconnect(gx1Pins);
}

DiagStatus PSM1_GX1DisconnectTest::Execute(const utl_IPinML &psm1Ipins)
{
    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // 'psm1Ipins' is the PSM1 pin list. Now find the GX1 pin list.
    // This will be all GX1 pins corresponding to PSM1 Disconnect channels, regardless
    // of what pins were selected in SMC+.
    const char *gx1PinSelect;
    DiagSupportAPI::GetCharParameter("GX_pin_list", gx1PinSelect);
    // Due to a bug in GetCharParameter, must copy the string to a temp buffer
    // before calling GetCharParameter again.
    std::string buff2(gx1PinSelect);
    PinML allGx1Pins(buff2.c_str());
    Core::Resource psmDisconnectRsrcs("PSM_Disconnect");
    Core::Resource psmAttconnectRsrcs("PSM_Attenuate");
    utl_IPinML allGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    utl_IPinML allDisGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    allDisGx1Ipins.FilterToTesterBusRsrc(psmDisconnectRsrcs);
    utl_IPinML allAttnGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    allAttnGx1Ipins.FilterToTesterBusRsrc(psmAttconnectRsrcs);

    Core::Resource psm1SelectedRsrc(psm1Ipins.GetFilteredTesterBusResource());
    PinML gx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allGx1Ipins, psm1SelectedRsrc, gx1Pins);
    //std::cout << "gx1Pins: " << gx1Pins << std::endl;

    PinML disGx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allDisGx1Ipins, psm1SelectedRsrc, disGx1Pins);
    PinML attnGx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allAttnGx1Ipins, psm1SelectedRsrc, attnGx1Pins);
    //std::cout << "disGx1Pins: " << disGx1Pins << std::endl;

    utl_IPinML gx1Ipins = UTL_GetInternalPinML(gx1Pins);
    utl_IPinML disGx1Ipins = UTL_GetInternalPinML(disGx1Pins);
    utl_IPinML attnGx1Ipins = UTL_GetInternalPinML(attnGx1Pins);

    if (disGx1Ipins.GetNumPins() <= 0) {
        return DIAGSTATUS_FAIL;
    }

#if 0
    for (PinMLIter pinItr = disGx1Pins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetSlotNumber()[SITE_1];
        int chan = (*pinItr).GetSlotChannel()[SITE_1];
        std::cout << "PinML: gx1Slot = " << slot << ", chan = " << chan << std::endl;
    }
    std::cout << std::endl;
    for (utl_IPinMLIter pinItr = disGx1Ipins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();
        std::cout << "IPinML: gx1Slot = " << slot << ", chan = " << chan << std::endl;
    }
#endif

    //************************************************************************
    //* Verify the proper finger cards are mounted.
    //************************************************************************

    if ( ! Psm1DiagUtil::CheckFingerBoard(disGx1Ipins, "LTXC_GX1_Finger_Board", "LTXC_FB_GX1", "974-1635")) {
        for (utl_IPinMLIter pinItr = psm1Ipins.Begin(); !pinItr.End(); ++pinItr) {
            int psm1Slot = (*pinItr).GetBoardSlot();
            DLOG::DLogFailMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
        }
        return DIAGSTATUS_FAIL;
    }

    FloatM1D meas0(gx1Ipins.GetNumPins(), 0.0);
    FloatM1D meas1(gx1Ipins.GetNumPins(), 0.0);

    bool check;
    int  testId = 0;

    double connOnNonTestChanExpect   = 0.061;
    double connOnNonTestChanLoLim    = 0.007;
    double connOnNonTestChanHiLim    = 0.115;

    double connOnDiscTestChanExpect  = 0.162;
    double connOnDiscTestChanLoLim   = 0.068;
    double connOnDiscTestChanHiLim   = 0.208;

    double connOnAttnTestChanExpect  = 0.2465;
    double connOnAttnTestChanLoLim   = 0.116;
    double connOnAttnTestChanHiLim   = 0.377;

    double discTestChanExpect        = 0.750;
    double discTestChanLoLim         = 0.650;
    double discTestChanHiLim         = 0.850;

    double discNonTestChanExpect     = 0.0;
    double discNonTestChanLoLim      = -0.006;
    double discNonTestChanHiLim      = 0.006;

    DiagSupportAPI::GetTaskLimits("CONN_ON_DISC_TEST_CHAN_LIMITS",
        /* outputs  */ connOnDiscTestChanExpect, connOnDiscTestChanLoLim, connOnDiscTestChanHiLim,
        /* defaults */ connOnDiscTestChanExpect, connOnDiscTestChanLoLim, connOnDiscTestChanHiLim);
    DiagSupportAPI::GetTaskLimits("CONN_ON_ATTN_TEST_CHAN_LIMITS",
        /* outputs  */ connOnAttnTestChanExpect, connOnAttnTestChanLoLim, connOnAttnTestChanHiLim,
        /* defaults */ connOnAttnTestChanExpect, connOnAttnTestChanLoLim, connOnAttnTestChanHiLim);
    DiagSupportAPI::GetTaskLimits("CONN_ON_NON_TEST_CHAN_LIMITS",
        /* outputs  */ connOnNonTestChanExpect, connOnNonTestChanLoLim, connOnNonTestChanHiLim,
        /* defaults */ connOnNonTestChanExpect, connOnNonTestChanLoLim, connOnNonTestChanHiLim);
    DiagSupportAPI::GetTaskLimits("DISC_TEST_CHAN_LIMITS",
        /* outputs  */ discTestChanExpect, discTestChanLoLim, discTestChanHiLim,
        /* defaults */ discTestChanExpect, discTestChanLoLim, discTestChanHiLim);
    DiagSupportAPI::GetTaskLimits("DISC_NON_TEST_CHAN_LIMITS",
        /* outputs  */ discNonTestChanExpect, discNonTestChanLoLim, discNonTestChanHiLim,
        /* defaults */ discNonTestChanExpect, discNonTestChanLoLim, discNonTestChanHiLim);

    // map < psm1Slot, pass/fail >GX
    typedef std::map <int, bool> Psm1PassedMap;
    Psm1PassedMap psm1PassedMap;

    for (utl_IPinMLIter pinItr = psm1Ipins.Begin(); !pinItr.End(); ++pinItr) {
        int psm1Slot = (*pinItr).GetBoardSlot();
        psm1PassedMap[psm1Slot] = true;
    }

    //**********************************************************************************
    //* PSM1 connect test starts
    //**********************************************************************************

    PSM.Initialize();
    // connect PSM1
    PSM.Connect(disGx1Pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    PSM.Connect(attnGx1Pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    MicroSecDelay::wait(100);

    DIGITAL.SetInstrumentMode(gx1Pins, "GX1:PWRMODE:HISPEED");
    DIGITAL.SetVih (gx1Pins, 0.75);
    DIGITAL.SetVil (gx1Pins, 0.0);
    DIGITAL.SetVref(gx1Pins, 0.0);

    // Driver on and data=0
    DIGITAL.SetDriveMode(gx1Pins, DIGITAL_DRV_MODE_LOW);
    DIGITAL.Connect(gx1Pins, DIGITAL_DCL_TO_DUT);
    VI.Connect(gx1Pins, VI_TO_DUT, VI_MODE_VM);
    MicroSecDelay::wait(100);

    FloatS timeout(0.1);
    VI.SetTimeout(timeout);
    VI.SetMeasureSamples(gx1Pins, SAMPLE_COUNT);
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.StartMeasure(gx1Pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(gx1Pins, meas0, 0.0);

    for (int chan = 0; chan < 16; chan++)
    {
        PinGroupFilter filtGrpBy16(gx1Ipins, 16, chan);
        utl_IPinML pinInfoGrpBy16(filtGrpBy16.PinMLGroup());
        int pinCount = pinInfoGrpBy16.GetNumPins();

       	if (pinCount == 0) continue;	// Do not have pin in the group

        PinML testPins = UTL_GetPinMLFromPgid(pinInfoGrpBy16.GetPgid());
        // Set test pins driver on and data=1
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_HIGH);
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
        MicroSecDelay::wait(100);

        VI.StartMeasure(gx1Pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(gx1Pins, meas1, 0.0);

        Core::Resource disPinRsrc(disGx1Ipins.GetFilteredTesterBusResource());
        Core::Resource attnPinRsrc(attnGx1Ipins.GetFilteredTesterBusResource());

        int index = 0;
        for (utl_IPinMLIter  pinItr = gx1Ipins.Begin(); !pinItr.End(); ++pinItr, ++index)
        {
            char message[128];
            int chanId = (*pinItr).GetBoardChannel();
            int slotId = (*pinItr).GetBoardSlot();
            //bool isTestChan((chanId % 16) == chan);
            Core::Resource pinRsrc((*pinItr).GetTesterBusResourceItem());
            TestChanType testChanType(nonTestChan);
            if ((chanId % 16) == chan && disPinRsrc.hasIntersect(pinRsrc))
                testChanType = discTestChan;
            else if ((chanId % 16) == chan && attnPinRsrc.hasIntersect(pinRsrc))
                testChanType = attnTestChan;

            double meas(meas1[SITE_1][index] - meas0[SITE_1][index]);
            double expect(connOnNonTestChanExpect);
            double loLim(connOnNonTestChanLoLim);
            double hiLim(connOnNonTestChanHiLim);
            if (testChanType == nonTestChan) {
                testId = 0;
                sprintf(message, "GX1 Connect on nontest channel with PSM.");
                if (TesterBusIf::isSimMode())
                    meas = connOnNonTestChanExpect;
            } else if (testChanType == discTestChan) {
                testId = 10;
                sprintf(message, "GX1 Connect on disconnect test channel with PSM.");
                expect = connOnDiscTestChanExpect;
                loLim = connOnDiscTestChanLoLim;
                hiLim = connOnDiscTestChanHiLim;
                if (TesterBusIf::isSimMode())
                    meas = connOnDiscTestChanExpect;
            } else {
                testId = 20;
                sprintf(message, "GX1 Connect on attenuate test channel with PSM.");
                expect = connOnAttnTestChanExpect;
                loLim = connOnAttnTestChanLoLim;
                hiLim = connOnAttnTestChanHiLim;
                if (TesterBusIf::isSimMode())
                    meas = connOnAttnTestChanExpect;
            }

            check = DLOG::DLog(
                testId,
                slotId,
                chanId,
                meas,
                expect,
                loLim,
                hiLim,
                DLOG::DLOG_SCALE_NONE,
                DLOG::DLOG_UNIT_VOLT,
                message);
            int psm1Slot = Psm1DiagUtil::GetPsm1Slot(slotId);
            Psm1PassedMap::iterator psm1PassedMapItr(psm1PassedMap.find(psm1Slot));
            if (psm1PassedMapItr != psm1PassedMap.end())
                psm1PassedMapItr->second &= check;
            else
                psm1PassedMap[psm1Slot] = check;
        }
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_LOW);
    }

    //**********************************************************************************
    //* PSM1 disconnect test starts
    //**********************************************************************************

    for (int chan = 0; chan < 16; chan++)
    {
        PinGroupFilter filtGrpBy16(disGx1Ipins, 16, chan);
        utl_IPinML pinInfoGrpBy16(filtGrpBy16.PinMLGroup());
        int pinCount = pinInfoGrpBy16.GetNumPins();

       	if (pinCount == 0) continue;	// Do not have pin in the group

        PinML testPins = UTL_GetPinMLFromPgid(pinInfoGrpBy16.GetPgid());
        Core::Resource testPinsRsrc(pinInfoGrpBy16.GetFilteredTesterBusResource());

        // disconnect the PSM1 for the test pins
        PSM.Disconnect(testPins);
        MicroSecDelay::wait(500);

        // Set test pins driver on and data=1
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_HIGH);
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
        MicroSecDelay::wait(100);

        VI.StartMeasure(gx1Pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(gx1Pins, meas1, 0.0);

        int index = 0;
        for (utl_IPinMLIter  pinItr = gx1Ipins.Begin(); !pinItr.End(); ++pinItr, ++index) 
        {
            char message[128];
            int chanId = (*pinItr).GetBoardChannel();
            int slotId = (*pinItr).GetBoardSlot();
            Core::Resource pinRsrc((*pinItr).GetTesterBusResourceItem());
            bool isTestChan((chanId % 16) == chan && testPinsRsrc.hasIntersect(pinRsrc));
	
            if (isTestChan)
                sprintf(message, "GX1 Disconnect on test channel with PSM.");
            else
                sprintf(message, "GX1 Disconnect on nontest channel with PSM.");

            double meas(meas1[SITE_1][index] - meas0[SITE_1][index]);
            if (TesterBusIf::isSimMode())
                meas = isTestChan ? discTestChanExpect : discNonTestChanExpect;
            check = DLOG::DLog(
                testId + (isTestChan ? 30 : 40),
                slotId,
                chanId,
                meas,
                isTestChan ? discTestChanExpect : discNonTestChanExpect,
                isTestChan ? discTestChanLoLim : discNonTestChanLoLim,
                isTestChan ? discTestChanHiLim : discNonTestChanHiLim,
                DLOG::DLOG_SCALE_NONE,
                DLOG::DLOG_UNIT_VOLT,
                message);
            int psm1Slot = Psm1DiagUtil::GetPsm1Slot(slotId);
            Psm1PassedMap::iterator psm1PassedMapItr(psm1PassedMap.find(psm1Slot));
            if (psm1PassedMapItr != psm1PassedMap.end())
                psm1PassedMapItr->second &= check;
            else
                psm1PassedMap[psm1Slot] = check;
        }
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_LOW);
        PSM.Connect(testPins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
        MicroSecDelay::wait(100);
    }

    //************************************************************
    // Test PSM1 GX1 related relays can be closed in time.
    //************************************************************
    // Open all relays connect to GX1
    PSM.Disconnect(attnGx1Pins);
    PSM.Disconnect(disGx1Pins);
    printf("Disconnect relays, wait for 120 seconds");
    for (int n = 0; n < 12; n++)
    {
        printf(".");
        MicroSecDelay::wait(10000000);  // Wait 10 seconds
    }
    printf("\n");

    // PSM.Initialize();
    // connect PSM1
    PSM.Connect(disGx1Pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    PSM.Connect(attnGx1Pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    MicroSecDelay::wait(100);

    // Driver on and data=0
    DIGITAL.SetDriveMode(gx1Pins, DIGITAL_DRV_MODE_LOW);
    DIGITAL.Connect(gx1Pins, DIGITAL_DCL_TO_DUT);
    VI.Connect(gx1Pins, VI_TO_DUT, VI_MODE_VM);
    MicroSecDelay::wait(100);

    timeout = 0.1;
    VI.SetTimeout(timeout);
    VI.SetMeasureSamples(gx1Pins, SAMPLE_COUNT);
    VI.SetMeasureMethod(MEASURE_PARALLEL);

    for (int chan = 0; chan < 16; chan++)
    {
        PinGroupFilter filtGrpBy16(gx1Ipins, 16, chan);
        utl_IPinML pinInfoGrpBy16(filtGrpBy16.PinMLGroup());
        int pinCount = pinInfoGrpBy16.GetNumPins();

        if (pinCount == 0) continue;    // Do not have pin in the group
        PinML testPins = UTL_GetPinMLFromPgid(pinInfoGrpBy16.GetPgid());

        // Set test pins driver on and data=1
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_HIGH);

        MicroSecDelay::wait(100);

        VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(testPins, meas1, 0.0);

        int     index = 0;
        char    message[128];

        double expect(0.17);
        double loLim(8.589934592e9);
        double hiLim(0.30);

        sprintf(message, "120 seconds delay to re-close switches");
        for (utl_IPinMLIter  pinItr = pinInfoGrpBy16.Begin(); !pinItr.End(); ++pinItr, ++index)
        {
            int chanId = (*pinItr).GetBoardChannel();
            int slotId = (*pinItr).GetBoardSlot();

            double meas(meas1[SITE_1][index]);

            if (TesterBusIf::isSimMode()) meas = connOnNonTestChanExpect;

            check = DLOG::DLog(
                100,
                slotId,
                chanId,
                meas,
                expect,
                loLim,
                hiLim,
                DLOG::DLOG_SCALE_NONE,
                DLOG::DLOG_UNIT_VOLT,
                message);

            int psm1Slot = Psm1DiagUtil::GetPsm1Slot(slotId);
            Psm1PassedMap::iterator psm1PassedMapItr(psm1PassedMap.find(psm1Slot));
            if (psm1PassedMapItr != psm1PassedMap.end())
                psm1PassedMapItr->second &= check;
            else
                psm1PassedMap[psm1Slot] = check;

        }
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_LOW);
    }

    for (Psm1PassedMap::iterator itr(psm1PassedMap.begin()); itr != psm1PassedMap.end(); ++itr) {
        int psm1Slot = itr->first;
        if (itr->second) // passing
            DLOG::DLogPassMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
        else // failing
            DLOG::DLogFailMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
    }

    DIGITAL.SetVih (gx1Pins, 0.0);
    DIGITAL.SetVil (gx1Pins, 0.0);
    DIGITAL.SetVref(gx1Pins, 0.0);

    VI.Disconnect(gx1Pins);

    // Disconnect driver
    DIGITAL.Disconnect(gx1Pins, DIGITAL_DCL_TO_DUT);
    MicroSecDelay::wait(100);

    return DIAGSTATUS_DONE;
};
