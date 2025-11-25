/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Module: PSM1_HDVIDisconnectTest.cpp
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

#include "PSM1_HDVIDisconnectTest.h"
#include "PSM1_DiagUtil.h"

#include "dev/DcvApiGenericDlog.h"
#include "genericDlog.h"
#include "PSM_TestID_Registry.h"
#include "dev/DcvApiDiagSupport.h"

using namespace	LTXC;
using namespace LTXC::DCVAPI;
using namespace Core;
using LTXC::Cosmos::MicroSecDelay;

const int SAMPLE_COUNT = 30;

// ======================================================================
// ========= Board_ID_Test
// ======================================================================

void PSM1_HDVIDisconnectTest::TaskCleanup(const utl_IPinML &psm1Ipins)
{
    // 'psm1Ipins' is the PSM1 pin list. Now find the HDVI pin list.
    // This will be all HDVI pins corresponding to PSM1 Disconnect channels, regardless
    // of what pins were selected in SMC+.
    const char *hdviPinSelect;
    DiagSupportAPI::GetCharParameter("HDVI_pin_list", hdviPinSelect);
    // Due to a bug in GetCharParameter, must copy the string to a temp buffer
    // before calling GetCharParameter again.
    std::string buff2(hdviPinSelect);
    PinML allHdviPins(buff2.c_str());
    Core::Resource psmDisconnectRsrcs("PSM_Disconnect");
    utl_IPinML allHdviIpins = UTL_GetInternalPinML(allHdviPins);
    utl_IPinML allDisHdviIpins = UTL_GetInternalPinML(allHdviPins);
    allDisHdviIpins.FilterToTesterBusRsrc(psmDisconnectRsrcs);
    Core::Resource psm1SelectedRsrc(psm1Ipins.GetFilteredTesterBusResource());

    PinML hdviPins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allHdviIpins, psm1SelectedRsrc, hdviPins);
    PinML disHdviPins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allDisHdviIpins, psm1SelectedRsrc, disHdviPins);

    PSM.Connect(disHdviPins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
    VI.ForceV(hdviPins, 0.0);
    VI.Disconnect(hdviPins);
}

DiagStatus PSM1_HDVIDisconnectTest::Execute(const utl_IPinML &psm1Ipins)
{
    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // 'psm1Ipins' is the PSM1 pin list. Now find the HDVI pin list.
    // This will be all HDVI pins corresponding to PSM1 Disconnect channels, regardless
    // of what pins were selected in SMC+.
    const char *hdviPinSelect;
    DiagSupportAPI::GetCharParameter("HDVI_pin_list", hdviPinSelect);
    // Due to a bug in GetCharParameter, must copy the string to a temp buffer
    // before calling GetCharParameter again.
    std::string buff2(hdviPinSelect);
    PinML allHdviPins(buff2.c_str());
    Core::Resource psmDisconnectRsrcs("PSM_Disconnect");
    utl_IPinML allHdviIpins = UTL_GetInternalPinML(allHdviPins);
    utl_IPinML allDisHdviIpins = UTL_GetInternalPinML(allHdviPins);
    allDisHdviIpins.FilterToTesterBusRsrc(psmDisconnectRsrcs);
    Core::Resource psm1SelectedRsrc(psm1Ipins.GetFilteredTesterBusResource());

    PinML hdviPins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allHdviIpins, psm1SelectedRsrc, hdviPins);
    //std::cout << "hdviPins: " << hdviPins << std::endl;

    PinML disHdviPins;
    Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(allDisHdviIpins, psm1SelectedRsrc, disHdviPins);
    //std::cout << "disHdviPins: " << disHdviPins << std::endl;

    //utl_IPinML hdviIpins = UTL_GetInternalPinML(hdviPins);
    utl_IPinML disHdviIpins = UTL_GetInternalPinML(disHdviPins);

    if (disHdviIpins.GetNumPins() <= 0) {
        return DIAGSTATUS_FAIL;
    }

#if 0
    for (PinMLIter pinItr = disHdviPins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetSlotNumber()[SITE_1];
        int chan = (*pinItr).GetSlotChannel()[SITE_1];
        std::cout << "PinML: hdviSlot = " << slot << ", chan = " << chan << std::endl;
    }
    std::cout << std::endl;
#endif
#if 0
    for (utl_IPinMLIter pinItr = disHdviIpins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();
        std::cout << "IPinML: hdviSlot = " << slot << ", chan = " << chan << std::endl;
    }
#endif

    //************************************************************************
    //* Verify the proper finger cards are mounted.
    //************************************************************************
    if ( ! Psm1DiagUtil::CheckFingerBoard(disHdviIpins, "LTXC_PHX_FINGER_HDVI", "LTXC_FB_HDVI", "974-1396")) {
        for (utl_IPinMLIter pinItr = psm1Ipins.Begin(); !pinItr.End(); ++pinItr) {
            int psm1Slot = (*pinItr).GetBoardSlot();
            DLOG::DLogFailMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
        }
        return DIAGSTATUS_FAIL;
    }

    bool check;
    int  testId = 0;
    double const vforce(1.0);   // 1V
    double const vrange(1.8);   // 1.8V
    double const iclamp(5e-3);  // 5mA 
    double const imrange(1e-3); // 1mA
    double connExpectValue(500e-6); // 500uA
    double connLoLim(450e-6);
    double connHiLim(550e-6);
    double discExpectValue(200e-6); // 0A
    double discLoLim(-180e-6);
    double discHiLim(220e-6);
    int const measSamples(14);
    FloatM1D measM1D;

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

    UTL_SYSTEMDIAG::LoadDiamondResource(hdviPins, UTL_SYSTEMDIAG::ViPinType);

    PSM.Initialize();

    VI.DisconnectMeasureTrigger(hdviPins, VI_TRIGGER_START);
    VI.SetAccuracy(hdviPins, VI_ACCURACY_LOW);

    char message[128];
    utl_IPinMLIter  ipinItr = disHdviIpins.Begin();
    for (PinMLIter pinItr = disHdviPins.Begin(); !pinItr.End(); ++pinItr, ++ipinItr) 
    {
        int chanId = (*ipinItr).GetBoardChannel();
        int slotId = (*ipinItr).GetBoardSlot();
        PinML pins(*pinItr);

        // connect PSM1 for the HDVI disconnect channels
        PSM.Connect(pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
        MicroSecDelay::wait(100);

        VI.Disconnect(pins);
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);
        VI.InitializeMeasure(pins);

        VI.Force(pins, VI_FORCE_V, vforce, vrange, iclamp);

        VI.StartMeasure(
            pins,
            VI_MEASURE_V,
            VI_MEASURE_AVERAGE,
            vrange,
            measSamples,
            10e-6);
        VI.Wait(pins);
        VI.ReadMeasureAverage(pins, measM1D, vforce);
#if 0
        {
        int numPins(pins.GetNumPins());
        std::cout << "MeasV: ";
        for (int i = 0; i < numPins; ++i)
          std::cout << measM1D[SITE_1][i] << " ";
        std::cout << std::endl;
        }
#endif

        VI.StartMeasure(
            pins,
            VI_MEASURE_I,
            VI_MEASURE_AVERAGE,
            imrange,
            measSamples,
            10e-6);
        VI.Wait(pins);
        VI.ReadMeasureAverage(pins, measM1D, connExpectValue);
#if 0
        {
        int numPins(pins.GetNumPins());
        std::cout << "MeasI: ";
        for (int i = 0; i < numPins; ++i)
          std::cout << measM1D[SITE_1][i] << " ";
        std::cout << std::endl;
        }
#endif

        sprintf(message, "HDVI Connect check with PSM.");
        double meas(measM1D[SITE_1][0]);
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
            DLOG::DLOG_SCALE_AUTO,
            DLOG::DLOG_UNIT_AMP,
            message);
        int psm1Slot = Psm1DiagUtil::GetPsm1Slot(slotId);
        Psm1PassedMap::iterator psm1PassedMapItr(psm1PassedMap.find(psm1Slot));
        if (psm1PassedMapItr != psm1PassedMap.end()) // found it
            psm1PassedMapItr->second &= check;
        else
            psm1PassedMap[psm1Slot] = check; // new one

        // disconnect the PSM1 for the disconnect HDVI channels
        PSM.Disconnect(pins);
        MicroSecDelay::wait(500);

        VI.StartMeasure(
            pins,
            VI_MEASURE_I,
            VI_MEASURE_AVERAGE,
            imrange,
            measSamples,
            10e-6);
        VI.Wait(pins);
        VI.ReadMeasureAverage(pins, measM1D, discExpectValue);

        sprintf(message, "HDVI Disconnect check with PSM.");
        meas = measM1D[SITE_1][0];
        if (TesterBusIf::isSimMode())
            meas = discExpectValue;
        check = DLOG::DLog(
            testId + 10,
            slotId,
            chanId,
            meas,
            discExpectValue,
            discLoLim,
            discHiLim,
            DLOG::DLOG_SCALE_AUTO,
            DLOG::DLOG_UNIT_AMP,
            message);
        psm1PassedMapItr = psm1PassedMap.find(psm1Slot);
        if (psm1PassedMapItr != psm1PassedMap.end())
            psm1PassedMapItr->second &= check; // found it
        else
            psm1PassedMap[psm1Slot] = check; // new one

        PSM.Connect(pins, PSM_ConnectMode_ENUM::PSM_DirectConnect);
        MicroSecDelay::wait(100);
        VI.ForceV(pins, 0.0);
        VI.Disconnect(pins);
    }

    for (Psm1PassedMap::iterator itr(psm1PassedMap.begin()); itr != psm1PassedMap.end(); ++itr) {
        int psm1Slot = itr->first;
        if (itr->second) // passing
            DLOG::DLogPassMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
        else // failing
            DLOG::DLogFailMessage(psm1Slot, 0 /*chan*/, 0 /*testID*/, "", "");
    }

    return DIAGSTATUS_DONE;
};
