/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Module: PSM1_GX1AttenuateTest.cpp
// Description:
//
// History:
//   2015/11/17  Create
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cstdlib>
#include "UnisonDriver.h"
#include "include/Psm.h"             // adrivers

#include "PSM1_GX1AttenuateTest.h"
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

// ======================================================================
// ========= GX1AttenuateSwitchTest
// ======================================================================

void PSM1_GX1AttenuateSwitchTest::TaskCleanup(const utl_IPinML &psm1Ipins)
{
    // 'psm1Ipins' is the PSM1 pin list. Now find the GX1 pin list.
    // This will be all GX1 pins corresponding to PSM1 Attenuate channels, regardless
    // of what pins were selected in SMC+.
    const char *gx1PinSelect;
    DCVAPI::DiagSupportAPI::GetCharParameter("GX_pin_list", gx1PinSelect);
    // Due to a bug in GetCharParameter, must copy the string to a temp buffer
    // before calling GetCharParameter again.
    std::string buff2(gx1PinSelect);
    PinML allGx1Pins(buff2.c_str());
    Core::Resource psmAttconnectRsrcs("PSM_Attenuate");
    utl_IPinML allGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    utl_IPinML allAttnGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    allAttnGx1Ipins.FilterToTesterBusRsrc(psmAttconnectRsrcs);

    Core::Resource psm1SelectedRsrc(psm1Ipins.GetFilteredTesterBusResource());
    PinML gx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allGx1Ipins, psm1SelectedRsrc, gx1Pins);

    PinML attnGx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allAttnGx1Ipins, psm1SelectedRsrc, attnGx1Pins);

    utl_IPinML gx1Ipins = UTL_GetInternalPinML(gx1Pins);
    utl_IPinML attnGx1Ipins = UTL_GetInternalPinML(attnGx1Pins);

    PSM.Connect(attnGx1Pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    MicroSecDelay::wait(100);

    VI.Force(gx1Pins, VI_FORCE_V, 0.0, 5.7, 75e-3);
    VI.Disconnect(gx1Pins);
}

LTXC::DCVAPI::DiagStatus PSM1_GX1AttenuateSwitchTest::Execute(const utl_IPinML &psm1Ipins)
{
    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // 'psm1Ipins' is the PSM1 pin list. Now find the GX1 pin list.
    // This will be all GX1 pins corresponding to PSM1 Attenuate channels, regardless
    // of what pins were selected in SMC+.
    const char *gx1PinSelect;
    DCVAPI::DiagSupportAPI::GetCharParameter("GX_pin_list", gx1PinSelect);
    // Due to a bug in GetCharParameter, must copy the string to a temp buffer
    // before calling GetCharParameter again.
    std::string buff2(gx1PinSelect);
    PinML allGx1Pins(buff2.c_str());
    Core::Resource psmAttconnectRsrcs("PSM_Attenuate");
    utl_IPinML allGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    utl_IPinML allAttnGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    allAttnGx1Ipins.FilterToTesterBusRsrc(psmAttconnectRsrcs);

    Core::Resource psm1SelectedRsrc(psm1Ipins.GetFilteredTesterBusResource());
    PinML gx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allGx1Ipins, psm1SelectedRsrc, gx1Pins);
    //std::cout << "gx1Pins: " << gx1Pins << std::endl;

    PinML attnGx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allAttnGx1Ipins, psm1SelectedRsrc, attnGx1Pins);
    //std::cout << "attnGx1Pins: " << attnGx1Pins << std::endl;

    utl_IPinML gx1Ipins = UTL_GetInternalPinML(gx1Pins);
    utl_IPinML attnGx1Ipins = UTL_GetInternalPinML(attnGx1Pins);

    if (attnGx1Ipins.GetNumPins() <= 0) {
        return DIAGSTATUS_FAIL;
    }

#if 0
    for (PinMLIter pinItr = attnGx1Pins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetSlotNumber()[SITE_1];
        int chan = (*pinItr).GetSlotChannel()[SITE_1];
        std::cout << "PinML: gx1Slot = " << slot << ", chan = " << chan << std::endl;
    }
    std::cout << std::endl;
    for (utl_IPinMLIter pinItr = attnGx1Ipins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();
        std::cout << "IPinML: gx1Slot = " << slot << ", chan = " << chan << std::endl;
    }
#endif

    //************************************************************************
    //* Verify the proper finger cards are mounted.
    //************************************************************************

    if ( ! Psm1DiagUtil::CheckFingerBoard(attnGx1Ipins, "LTXC_GX1_Finger_Board", "LTXC_FB_GX1", "974-1635")) {
        for (utl_IPinMLIter pinItr = psm1Ipins.Begin(); !pinItr.End(); ++pinItr) {
            int psm1Slot = (*pinItr).GetBoardSlot();
            DLOG::DLogFailMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
        }
        return DIAGSTATUS_FAIL;
    }

    bool check;
    int  testId = 0;
    double vforce = 3.0;
    double iforce = -50e-6;
    double vrange = 5.7;
    double irange = 200e-6;
    double irangeLarge = 50e-3;
    double iclamp = 75e-3;
    double vClampMax = 5.8;
    double vclampMin = -1.6;
    
    double connExpectValue = 3.0;
    double connLoLim       = 2.5;
    double connHiLim       = 3.5;
    double attnExpectValue = 0.1;
    double attnLoLim       = 0.0;
    double attnHiLim       = 0.2;

    DiagSupportAPI::GetTaskLimits("CONN_LIMITS",
        /* outputs  */ connExpectValue, connLoLim, connHiLim,
        /* defaults */ connExpectValue, connLoLim, connHiLim);
    DiagSupportAPI::GetTaskLimits("ATTN_LIMITS",
        /* outputs  */ attnExpectValue, attnLoLim, attnHiLim,
        /* defaults */ attnExpectValue, attnLoLim, attnHiLim);

    // map < psm1Slot, pass/fail >
    typedef std::map <int, bool> Psm1PassedMap;
    Psm1PassedMap psm1PassedMap;

    for (utl_IPinMLIter pinItr = psm1Ipins.Begin(); !pinItr.End(); ++pinItr) {
        int psm1Slot = (*pinItr).GetBoardSlot();
        psm1PassedMap[psm1Slot] = true;
    }

    FloatM1D meas(gx1Pins.GetNumPins(), 0.0);

    //**********************************************************************************
    //* PSM1 connect test starts
    //**********************************************************************************

    PSM.Initialize();
    // connect PSM1
    PSM.Connect(attnGx1Pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    MicroSecDelay::wait(100);

    DIGITAL.SetInstrumentMode(gx1Pins, "GX1:PWRMODE:HISPEED");
    DIGITAL.Disconnect(gx1Pins, DIGITAL_DCL_TO_DUT);

    VI.Connect(gx1Pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Force(gx1Pins, VI_FORCE_V, vforce, vrange, iclamp);
    VI.SetMeasureIRange(gx1Pins, irangeLarge);

    VI.StartMeasure(
        gx1Pins,
        VI_MEASURE_V,
        VI_MEASURE_AVERAGE,
        vrange,
        256,
        10e-6);
    VI.Wait(gx1Pins);
    VI.ReadMeasureAverage(gx1Pins, meas, connExpectValue);

    int index = 0;
    for (utl_IPinMLIter  pinItr = gx1Ipins.Begin(); !pinItr.End(); ++pinItr, ++index) 
    {
        char message[128];
        int chanId = (*pinItr).GetBoardChannel();
        int slotId = (*pinItr).GetBoardSlot();
	
        double measure(meas[SITE_1][index]);
        if (TesterBusIf::isSimMode())
            measure = connExpectValue;
        sprintf(message, "GX1 Connect check with PSM.");
        check = DLOG::DLog(
            testId,
            slotId,
            chanId,
            measure,
            connExpectValue,
            connLoLim,
            connHiLim,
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

    //**********************************************************************************
    //* PSM1 Attenuate Switch function test starts
    //**********************************************************************************

    for (int chan = 0; chan < 16; chan++)
    {
        PinGroupFilter filtGrpBy16(attnGx1Ipins, 16, chan);
        utl_IPinML pinInfoGrpBy16(filtGrpBy16.PinMLGroup());
        int pinCount = pinInfoGrpBy16.GetNumPins();

       	if (pinCount == 0) continue;	// Do not have pin in the group

        PinML testPins = UTL_GetPinMLFromPgid(pinInfoGrpBy16.GetPgid());
        Core::Resource testPinsRsrc(pinInfoGrpBy16.GetFilteredTesterBusResource());

        VI.Force(testPins, VI_FORCE_I, iforce, irange, vClampMax, vclampMin);
        MicroSecDelay::wait(100);

        // connect to attenuator on the PSM1 for the test pins
        PSM.Connect(testPins, PSM_ConnectMode_ENUM::PSM_Attenuate);
        MicroSecDelay::wait(500);

        VI.StartMeasure(gx1Pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(gx1Pins, meas, attnExpectValue);

        int index = 0;
        for (utl_IPinMLIter  pinItr = gx1Ipins.Begin(); !pinItr.End(); ++pinItr, ++index) 
        {
            char message[128];
            int chanId = (*pinItr).GetBoardChannel();
            int slotId = (*pinItr).GetBoardSlot();
            Core::Resource pinRsrc((*pinItr).GetTesterBusResourceItem());
            bool isTestChan((chanId % 16) == chan && testPinsRsrc.hasIntersect(pinRsrc));
	
            if (isTestChan)
                sprintf(message, "GX1 Attenuate Switch on test channel with PSM.");
            else
                sprintf(message, "GX1 Attenuate Switch on nontest channel with PSM.");

            double measure(meas[SITE_1][index]);
            if (TesterBusIf::isSimMode())
                measure = isTestChan ? attnExpectValue : connExpectValue;
            check = DLOG::DLog(
                testId + (isTestChan ? 10 : 20),
                slotId,
                chanId,
                measure,
                isTestChan ? attnExpectValue : connExpectValue,
                isTestChan ? attnLoLim : connLoLim,
                isTestChan ? attnHiLim : connHiLim,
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
        PSM.Connect(testPins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
        MicroSecDelay::wait(100);

        VI.Force(testPins, VI_FORCE_V, vforce, vrange, iclamp);
        VI.SetMeasureIRange(testPins, irangeLarge);
    }

    for (Psm1PassedMap::iterator itr(psm1PassedMap.begin()); itr != psm1PassedMap.end(); ++itr) {
        int psm1Slot = itr->first;
        if (itr->second) // passing
            DLOG::DLogPassMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
        else // failing
            DLOG::DLogFailMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
    }

    return DCVAPI::DIAGSTATUS_DONE;
};

// ======================================================================
// ========= GX1AttenuateAccuracyTest
// ======================================================================

void PSM1_GX1AttenuateAccuracyTest::TaskCleanup(const utl_IPinML &psm1Ipins)
{
    // 'psm1Ipins' is the PSM1 pin list. Now find the GX1 pin list.
    // This will be all GX1 pins corresponding to PSM1 Attenuate channels, regardless
    // of what pins were selected in SMC+.
    const char *gx1PinSelect;
    DCVAPI::DiagSupportAPI::GetCharParameter("GX_pin_list", gx1PinSelect);
    // Due to a bug in GetCharParameter, must copy the string to a temp buffer
    // before calling GetCharParameter again.
    std::string buff2(gx1PinSelect);
    PinML allGx1Pins(buff2.c_str());
    Core::Resource psmAttconnectRsrcs("PSM_Attenuate");
    utl_IPinML allGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    utl_IPinML allAttnGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    allAttnGx1Ipins.FilterToTesterBusRsrc(psmAttconnectRsrcs);

    Core::Resource psm1SelectedRsrc(psm1Ipins.GetFilteredTesterBusResource());
    PinML gx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allGx1Ipins, psm1SelectedRsrc, gx1Pins);
    PinML attnGx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allAttnGx1Ipins, psm1SelectedRsrc, attnGx1Pins);

    PSM.Connect(attnGx1Pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    MicroSecDelay::wait(100);

    VI.Force(gx1Pins, VI_FORCE_V, 0.0, 5.7, 75e-3);
    VI.Disconnect(gx1Pins);
}

LTXC::DCVAPI::DiagStatus PSM1_GX1AttenuateAccuracyTest::Execute(const utl_IPinML &psm1Ipins)
{
    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // 'psm1Ipins' is the PSM1 pin list. Now find the GX1 pin list.
    // This will be all GX1 pins corresponding to PSM1 Attenuate channels, regardless
    // of what pins were selected in SMC+.
    const char *gx1PinSelect;
    DCVAPI::DiagSupportAPI::GetCharParameter("GX_pin_list", gx1PinSelect);
    // Due to a bug in GetCharParameter, must copy the string to a temp buffer
    // before calling GetCharParameter again.
    std::string buff2(gx1PinSelect);
    PinML allGx1Pins(buff2.c_str());
    Core::Resource psmAttconnectRsrcs("PSM_Attenuate");
    utl_IPinML allGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    utl_IPinML allAttnGx1Ipins = UTL_GetInternalPinML(allGx1Pins);
    allAttnGx1Ipins.FilterToTesterBusRsrc(psmAttconnectRsrcs);

    Core::Resource psm1SelectedRsrc(psm1Ipins.GetFilteredTesterBusResource());
    PinML gx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allGx1Ipins, psm1SelectedRsrc, gx1Pins);
    //std::cout << "gx1Pins: " << gx1Pins << std::endl;

    PinML attnGx1Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allAttnGx1Ipins, psm1SelectedRsrc, attnGx1Pins);
    //std::cout << "attnGx1Pins: " << attnGx1Pins << std::endl;

    utl_IPinML gx1Ipins = UTL_GetInternalPinML(gx1Pins);
    utl_IPinML attnGx1Ipins = UTL_GetInternalPinML(attnGx1Pins);

    if (attnGx1Ipins.GetNumPins() <= 0) {
        return DIAGSTATUS_FAIL;
    }

    //************************************************************************
    //* Verify the proper finger cards are mounted.
    //************************************************************************

    if ( ! Psm1DiagUtil::CheckFingerBoard(attnGx1Ipins, "LTXC_GX1_Finger_Board", "LTXC_FB_GX1", "974-1635")) {
        for (utl_IPinMLIter pinItr = psm1Ipins.Begin(); !pinItr.End(); ++pinItr) {
            int psm1Slot = (*pinItr).GetBoardSlot();
            DLOG::DLogFailMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
        }
        return DIAGSTATUS_FAIL;
    }

    bool check;
    int  testId = 0;
    double vforce1 = 0.0;
    double vforce2 = 3.0;
    double iforce = -50e-6;
    double vrange = 5.7;
    double irange = 200e-6;
    double irangeLarge = 50e-3;
    double iclamp = 75e-3;
    double vClampMax = 5.8;
    double vclampMin = -1.6;
    
    double connExpectValue = 3.0;
    double connLoLim       = 2.5;
    double connHiLim       = 3.5;
    double attnExpectValue = 149.25e-3;
    double attnLoLim       = 141.79e-3;
    double attnHiLim       = 156.712e-3;

    DiagSupportAPI::GetTaskLimits("CONN_LIMITS",
        /* outputs  */ connExpectValue, connLoLim, connHiLim,
        /* defaults */ connExpectValue, connLoLim, connHiLim);
    DiagSupportAPI::GetTaskLimits("ATTN_LIMITS",
        /* outputs  */ attnExpectValue, attnLoLim, attnHiLim,
        /* defaults */ attnExpectValue, attnLoLim, attnHiLim);

    // map < psm1Slot, pass/fail >
    typedef std::map <int, bool> Psm1PassedMap;
    Psm1PassedMap psm1PassedMap;

    for (utl_IPinMLIter pinItr = psm1Ipins.Begin(); !pinItr.End(); ++pinItr) {
        int psm1Slot = (*pinItr).GetBoardSlot();
        psm1PassedMap[psm1Slot] = true;
    }

    FloatM1D meas1(gx1Pins.GetNumPins(), 0.0);
    FloatM1D meas2(gx1Pins.GetNumPins(), 0.0);

    //**********************************************************************************
    //* PSM1 connect test starts
    //**********************************************************************************

    PSM.Initialize();
    // connect PSM1
    PSM.Connect(attnGx1Pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    MicroSecDelay::wait(100);

    DIGITAL.SetInstrumentMode(gx1Pins, "GX1:PWRMODE:HISPEED");
    DIGITAL.Disconnect(gx1Pins, DIGITAL_DCL_TO_DUT);

    VI.Connect(gx1Pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Force(gx1Pins, VI_FORCE_V, vforce2, vrange, iclamp);
    VI.SetMeasureIRange(gx1Pins, irangeLarge);

    VI.StartMeasure(
        gx1Pins,
        VI_MEASURE_V,
        VI_MEASURE_AVERAGE,
        vrange,
        256,
        10e-6);
    VI.Wait(gx1Pins);
    VI.ReadMeasureAverage(gx1Pins, meas1, connExpectValue);

    int index = 0;
    for (utl_IPinMLIter  pinItr = gx1Ipins.Begin(); !pinItr.End(); ++pinItr, ++index) 
    {
        char message[128];
        int chanId = (*pinItr).GetBoardChannel();
        int slotId = (*pinItr).GetBoardSlot();
	
        sprintf(message, "GX1 Connect check with PSM.");
        double measure(meas1[SITE_1][index]);
        if (TesterBusIf::isSimMode())
            measure = connExpectValue;
        check = DLOG::DLog(
            testId,
            slotId,
            chanId,
            measure,
            connExpectValue,
            connLoLim,
            connHiLim,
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

    //**********************************************************************************
    //* PSM1 Attenuate Accuracy test starts
    //**********************************************************************************

    VI.Connect(gx1Pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Force(gx1Pins, VI_FORCE_V, vforce1, vrange, iclamp);
    VI.SetMeasureIRange(gx1Pins, irangeLarge);

    for (int chan = 0; chan < 16; chan++)
    {
        PinGroupFilter filtGrpBy16(attnGx1Ipins, 16, chan);
        utl_IPinML pinInfoGrpBy16(filtGrpBy16.PinMLGroup());
        int pinCount = pinInfoGrpBy16.GetNumPins();

       	if (pinCount == 0) continue;	// Do not have pin in the group

        PinML testPins = UTL_GetPinMLFromPgid(pinInfoGrpBy16.GetPgid());
        Core::Resource testPinsRsrc(pinInfoGrpBy16.GetFilteredTesterBusResource());

        // connect ppmu for VM mode on the test pins
        VI.Connect(testPins, VI_TO_DUT, VI_MODE_VM);

        // connect to attenuator on the PSM1 for the test pins
        PSM.Connect(testPins, PSM_ConnectMode_ENUM::PSM_Attenuate);
        MicroSecDelay::wait(500);

        // make the measure on the first test point (force 0V)
        VI.StartMeasure(gx1Pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(gx1Pins, meas1, attnExpectValue);

        // restore back the PSM connection
        PSM.Connect(testPins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
        MicroSecDelay::wait(500);
        // restore back the VI connection to LOCAL
        VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);

        // force 3V for all GX1 pins
        VI.Force(gx1Pins, VI_FORCE_V, vforce2, vrange, iclamp);

        // connect the ppmu for VM on the test pins
        VI.Connect(testPins, VI_TO_DUT, VI_MODE_VM);

        // connect to attenuator on the PSM1 for the test pins
        PSM.Connect(testPins, PSM_ConnectMode_ENUM::PSM_Attenuate);
        MicroSecDelay::wait(500);

        // make the measure on the second test point (force 3V)
        VI.StartMeasure(gx1Pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(gx1Pins, meas2, attnExpectValue);

        // restore back the PSM connection
        PSM.Connect(testPins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
        MicroSecDelay::wait(500);
        // restore back the VI connection to LOCAL
        VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);

        // restore force 0V for all GX1 pins
        VI.Force(gx1Pins, VI_FORCE_V, vforce1, vrange, iclamp);

        int index = 0;
        for (utl_IPinMLIter  pinItr = gx1Ipins.Begin(); !pinItr.End(); ++pinItr, ++index) 
        {
            char message[128];
            int chanId = (*pinItr).GetBoardChannel();
            int slotId = (*pinItr).GetBoardSlot();
            Core::Resource pinRsrc((*pinItr).GetTesterBusResourceItem());

            bool isTestChan((chanId % 16) == chan && testPinsRsrc.hasIntersect(pinRsrc));
	
            if (isTestChan)
                sprintf(message, "GX1 Attenuate Accuracy on test channel with PSM.");
            else
                sprintf(message, "GX1 Attenuate Accuracy on nontest channel with PSM.");

            double measure(meas2[SITE_1][index] - meas1[SITE_1][index]);
            if (TesterBusIf::isSimMode())
                measure = isTestChan ? attnExpectValue : connExpectValue;
            check = DLOG::DLog(
                testId + (isTestChan ? 10 : 20),
                slotId,
                chanId,
                measure,
                isTestChan ? attnExpectValue : connExpectValue,
                isTestChan ? attnLoLim : connLoLim,
                isTestChan ? attnHiLim : connHiLim,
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
    }

    for (Psm1PassedMap::iterator itr(psm1PassedMap.begin()); itr != psm1PassedMap.end(); ++itr) {
        int psm1Slot = itr->first;
        if (itr->second) // passing
            DLOG::DLogPassMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
        else // failing
            DLOG::DLogFailMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
    }

    return DCVAPI::DIAGSTATUS_DONE;
};
