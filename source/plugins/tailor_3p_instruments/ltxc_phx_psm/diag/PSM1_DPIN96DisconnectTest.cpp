/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Module: PSM1_DPIN96DisconnectTest.cpp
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

#include "PSM1_DPIN96DisconnectTest.h"
#include "PSM1_DiagUtil.h"

#include "dev/DcvApiGenericDlog.h"
#include "genericDlog.h"
#include "PSM_TestID_Registry.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/PinGroupFilter.h"

using namespace	LTXC;
using namespace LTXC::DCVAPI;
using namespace Core;
using LTXC::Cosmos::MicroSecDelay;

const int SAMPLE_COUNT = 30;

// ======================================================================
// ========= Board_ID_Test
// ======================================================================

void PSM1_DPIN96DisconnectTest::TaskCleanup(const utl_IPinML &psm1Ipins)
{
    // 'psm1Ipins' is the PSM1 pin list. Now find the DPIN96 pin list.
    // This will be all DPIN96 pins corresponding to PSM1 Disconnect channels, regardless
    // of what pins were selected in SMC+.
    const char *dpin96PinSelect;
    DiagSupportAPI::GetCharParameter("DPIN96_pin_list", dpin96PinSelect);
    // Due to a bug in GetCharParameter, must copy the string to a temp buffer
    // before calling GetCharParameter again.
    std::string buff2(dpin96PinSelect);
    PinML allDpin96Pins(buff2.c_str());
    Core::Resource psmDisconnectRsrcs("PSM_Disconnect");
    utl_IPinML allDpin96Ipins = UTL_GetInternalPinML(allDpin96Pins);
    utl_IPinML allDisDpin96Ipins = UTL_GetInternalPinML(allDpin96Pins);
    allDisDpin96Ipins.FilterToTesterBusRsrc(psmDisconnectRsrcs);
    Core::Resource psm1SelectedRsrc(psm1Ipins.GetFilteredTesterBusResource());

    PinML dpin96Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allDpin96Ipins, psm1SelectedRsrc, dpin96Pins);
    PinML disDpin96Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allDisDpin96Ipins, psm1SelectedRsrc, disDpin96Pins);

    PSM.Connect(disDpin96Pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    VI.ForceV(dpin96Pins, 0.0);
    VI.Disconnect(dpin96Pins);
}

DiagStatus PSM1_DPIN96DisconnectTest::Execute(const utl_IPinML &psm1Ipins)
{
    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // 'psm1Ipins' is the PSM1 pin list. Now find the DPIN96 pin list.
    // This will be all DPIN96 pins corresponding to PSM1 Disconnect channels, regardless
    // of what pins were selected in SMC+.
    const char *dpin96PinSelect;
    DiagSupportAPI::GetCharParameter("DPIN96_pin_list", dpin96PinSelect);
    // Due to a bug in GetCharParameter, must copy the string to a temp buffer
    // before calling GetCharParameter again.
    std::string buff2(dpin96PinSelect);
    PinML allDpin96Pins(buff2.c_str());
    Core::Resource psmDisconnectRsrcs("PSM_Disconnect");
    utl_IPinML allDpin96Ipins = UTL_GetInternalPinML(allDpin96Pins);
    utl_IPinML allDisDpin96Ipins = UTL_GetInternalPinML(allDpin96Pins);
    allDisDpin96Ipins.FilterToTesterBusRsrc(psmDisconnectRsrcs);
    Core::Resource psm1SelectedRsrc(psm1Ipins.GetFilteredTesterBusResource());

    PinML dpin96Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allDpin96Ipins, psm1SelectedRsrc, dpin96Pins);
    //std::cout << "dpin96Pins: " << dpin96Pins << std::endl;

    PinML disDpin96Pins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allDisDpin96Ipins, psm1SelectedRsrc, disDpin96Pins);
    //std::cout << "disDpin96Pins: " << disDpin96Pins << std::endl;

    utl_IPinML dpin96Ipins = UTL_GetInternalPinML(dpin96Pins);
    utl_IPinML disDpin96Ipins = UTL_GetInternalPinML(disDpin96Pins);

    if (disDpin96Ipins.GetNumPins() <= 0) {
        return DIAGSTATUS_FAIL;
    }

#if 0
    for (PinMLIter pinItr = disDpin96Pins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetSlotNumber()[SITE_1];
        int chan = (*pinItr).GetSlotChannel()[SITE_1];
        std::cout << "PinML: dpin96Slot = " << slot << ", chan = " << chan << std::endl;
    }
    std::cout << std::endl;
#endif
#if 0
    for (utl_IPinMLIter pinItr = disDpin96Ipins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();
        std::cout << "IPinML: dpin96Slot = " << slot << ", chan = " << chan << std::endl;
    }
#endif

    //************************************************************************
    //* Verify the proper finger cards are mounted.
    //************************************************************************

    if ( ! Psm1DiagUtil::CheckFingerBoard(disDpin96Ipins, "LTXC_PHX_FINGER_DPIN96", "LTXC_FB_DPIN96", "974-1393") ) {
        for (utl_IPinMLIter pinItr = psm1Ipins.Begin(); !pinItr.End(); ++pinItr) {
            int psm1Slot = (*pinItr).GetBoardSlot();
            DLOG::DLogFailMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
        }
        return DIAGSTATUS_FAIL;
    }

    //FloatM1D measM1D(dpin96Ipins.GetNumPins(), 0.0);
    FloatM1D measM1D;
    FloatM1D utlVoidM1D(dpin96Pins.GetNumPins());
    utlVoidM1D = UTL_VOID; 

    bool check;
    int  testId = 0;
    double vForce = 0.0;     // 0 V force
    double iForce = 1e-3;    // 1 mA force
    double iRange = 2e-3;    // 2 mA range
    double vClampMax = 2.0;  // 2V vclamp
    double vClampMin = -1.0; // -1V vclamp

    double connExpectValue(0.0);
    double connLoLim(-0.100);
    double connHiLim(0.100);
    double discExpectValue(2.0);
    double discLoLim(1.800);
    double discHiLim(2.200);

    DiagSupportAPI::GetTaskLimits("CONN_LIMITS",
        /* outputs  */ connExpectValue, connLoLim, connHiLim,
        /* defaults */ connExpectValue, connLoLim, connHiLim);
    DiagSupportAPI::GetTaskLimits("DISC_LIMITS",
        /* outputs  */ discExpectValue, discLoLim, discHiLim,
        /* defaults */ discExpectValue, discLoLim, discHiLim);

    // map < psm1Slot, pass/fail >
    typedef std::map <int, bool> Psm1PassedMap;
    Psm1PassedMap psm1PassedMap;

    for (utl_IPinMLIter pinItr = psm1Ipins.Begin(); !pinItr.End(); ++pinItr) {
        int psm1Slot = (*pinItr).GetBoardSlot();
        psm1PassedMap[psm1Slot] = true;
    }

    UTL_SYSTEMDIAG::LoadDiamondResource(
        dpin96Pins,
        UTL_SYSTEMDIAG::DigitalPinType | UTL_SYSTEMDIAG::ViPinType);

    //**********************************************************************************
    //* PSM1 connect test starts
    //**********************************************************************************
    PSM.Initialize();
    // connect PSM1
    PSM.Connect(disDpin96Pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    MicroSecDelay::wait(100);

    // Driver on and data=0
    DIGITAL.Connect(dpin96Pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(dpin96Pins, DIGITAL_DRV_MODE_HIGH);
    DIGITAL.Initialize(dpin96Pins);
    DIGITAL.Disconnect(dpin96Pins, DIGITAL_DCL_TO_DUT);

    VI.Initialize(dpin96Pins);
    VI.Connect(dpin96Pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ForceV(dpin96Pins, vForce);
    MicroSecDelay::wait(100);

    FloatS timeout(0.1);
    VI.SetTimeout(timeout);
    VI.SetMeasureSamples(dpin96Pins, SAMPLE_COUNT);
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.MeasureVAverage(dpin96Pins, measM1D, FloatM1D (allDpin96Pins.GetNumPins(), 5.62 ) );
#if 0
    {
        int numPins(dpin96Pins.GetNumPins());
        for (int i = 0; i < numPins; ++i)
          std::cout << measM1D[SITE_1][i] << " ";
        std::cout << std::endl;
    }
#endif

    int index = 0;
    for (utl_IPinMLIter  pinItr = dpin96Ipins.Begin(); !pinItr.End(); ++pinItr, ++index) 
    {
        char message[128];
        int chanId = (*pinItr).GetBoardChannel();
        int slotId = (*pinItr).GetBoardSlot();
	
        sprintf(message, "DPIN96 Connect check with PSM1.");
        double meas(measM1D[SITE_1][index]);
        if (TesterBusIf::isSimMode())
            meas = connExpectValue;
        check = DLOG::DLog(
            testId,
            slotId,
            chanId,
            meas,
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
    //* PSM1 disconnect test starts
    //**********************************************************************************

    for (int chan = 0; chan < 32; chan++)
    {
        PinGroupFilter filtGrpBy32(disDpin96Ipins, 32, chan);
        utl_IPinML pinInfoGrpBy32(filtGrpBy32.PinMLGroup());
        int pinCount = pinInfoGrpBy32.GetNumPins();

       	if (pinCount == 0) continue;	// Do not have pin in the group

        PinML testPins = UTL_GetPinMLFromPgid(pinInfoGrpBy32.GetPgid());

        // disconnect the PSM1 for the test pins
        PSM.Disconnect(testPins);
        MicroSecDelay::wait(500);
        VI.Force(testPins, VI_FORCE_I, iForce, iRange, vClampMax, vClampMin);
        MicroSecDelay::wait(100);
        VI.MeasureVAverage(dpin96Pins, measM1D, FloatM1D(allDpin96Pins.GetNumPins(), 5.62 ) );
#if 0
        {
            int numPins(dpin96Pins.GetNumPins());
            for (int i = 0; i < numPins; ++i)
                std::cout << measM1D[SITE_1][i] << " ";
            std::cout << std::endl;
        }
#endif

        int index = 0;
        for (utl_IPinMLIter  pinItr = dpin96Ipins.Begin(); !pinItr.End(); ++pinItr, ++index) 
        {
            char message[128];
            int chanId = (*pinItr).GetBoardChannel();
            int slotId = (*pinItr).GetBoardSlot();

            bool isTestChan(chanId % 32 == chan);
	
            if (isTestChan)
                sprintf(message, "DPIN96 Disconnect check with PSM1.");
            else
                sprintf(message, "DPIN96 Connect check with PSM1.");
            double meas(measM1D[SITE_1][index]);
            if (TesterBusIf::isSimMode())
                meas = isTestChan ? discExpectValue : connExpectValue;
            check = DLOG::DLog(
                testId + (isTestChan ? 10 : 20),
                slotId,
                chanId,
                meas,
                isTestChan ? discExpectValue : connExpectValue,
                isTestChan ? discLoLim : connLoLim,
                isTestChan ? discHiLim : connHiLim,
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
        VI.ForceV(testPins, 0.0);
        PSM.Connect(testPins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
        MicroSecDelay::wait(100);
    }

    for (Psm1PassedMap::iterator itr(psm1PassedMap.begin()); itr != psm1PassedMap.end(); ++itr) {
        int psm1Slot = itr->first;
        if (itr->second) // passing
            DLOG::DLogPassMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
        else // failing
            DLOG::DLogFailMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
    }

    VI.Disconnect(dpin96Pins);

    return DIAGSTATUS_DONE;
};
