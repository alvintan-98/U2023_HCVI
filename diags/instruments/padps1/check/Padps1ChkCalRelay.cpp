// Copyright (C) Xcerra Corporation 2016-2017
//               All Rights Reserved
// 
// File: Padps1ChkCalRelay.cpp
// Description: Padps1ChkCalRelay DCV source file
//

#include <stdio.h> // for sprintf

#include "Padps1ChkCalRelay.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]
#include "common/PADPS1_DiagUtil.h"
#include "support_lib/padps1/PADps1CalData.h"

#include "testerbus/resource/SlotRsrcIter.h"
#include "utl_PinML.h"							// utl_IPinMLIter

#include "Sba/Sba.h"             // 
#include "InitTester.h"          // For GetIDriverPointer()

#include "UnisonDiagnosticDrivers.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"


//using namespace UTL;
using namespace DCV;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkCalRelay::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkCalRelay::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//Padps1ChkCalRelay::TestCalRelays
//The objective of this test is to check the functionality the cal bus relay (1 per channel)
//This test will, on the channel being tested:
// 1) CLOSE the cal bus relay.
// 2) Force a voltage and GATE ON
// 3) Measure V using the OVI - we should measure the voltage we programmed.
// 4) GATE OFF 
// 5) OPEN the cal bus relay.
// 6) GATE ON 
// 7) Measure using the OVI - we should measure 0V.

bool Padps1ChkCalRelay::TestCalRelays(const utl_IPinML& ipins)
{
    LTXC::Core::HWContext &hwc( LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    const PinML testPins(UTL_GetPinMLFromPgid(ipins.GetPgid()));
    VI.Disconnect(testPins);
    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(testPins);

    VI.Gate(testPins, VI_GATE_OFF_HIZ);

    VI.Initialize(testPins);

    VI.SetClampsI(testPins, 0.001, -0.001);
    VI.ForceV(testPins, 4.0, 8.0);  //force 4V in 8V range

    int slotNum, chanNum;
    for (utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter)
    {
	slotNum = (*ipinIter).GetBoardSlot();
	chanNum = (*ipinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
	const PinM singlePin(UTL_GetPinMFromPgid((*ipinIter).GetPgid()));

	//Init and connect OVI
	PADPS1_DiagUtil::InitializeMeasure(singlePin,  DCV::checker /*checkerMode*/);
	PADPS1_DiagUtil::CalbusConnect(singlePin,  DCV::checker /*checkerMode*/, true /*voltage*/);

	PADPS1_DiagUtil::setCompensation(singlePin,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					 PADPS1_DiagUtil::PADPS1_COMP_TIME_9US, false);

	UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 1 << (chanNum - 1));
	VI.Gate(singlePin, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	//Measure V using the OVI
	double result = PADPS1_DiagUtil::MeasureVoltage(singlePin,
							DCV::checker /*checkerMode*/,
							4.123 /*simVal*/);

	DCV::GenericDlog::DLog(1000,
			       slotNum, chanNum,
			       result, 4.0, 3.5, 4.5,
			       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,   //INT HEX16,
			       "OVI MeasV CalBus relay closed", 3);

	VI.ForceV(singlePin, 0.0, 8.0);  //force 0V to prevent gate off spike
	VI.Gate(singlePin, VI_GATE_OFF_HIZ);

	UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);  //Open all cal bus relay

	VI.ForceV(singlePin, 4.0, 8.0);  //force 4V in 8V range
	VI.Gate(singlePin, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	//Measure V using the OVI
	result = PADPS1_DiagUtil::MeasureVoltage(singlePin,
						 DCV::checker /*checkerMode*/,
						 0.123 /*simVal*/);

	DCV::GenericDlog::DLog(2000,
			       slotNum, chanNum,
			       result, 0, -0.5, 0.5,
			       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,   //INT HEX16,
			       "OVI MeasV CalBus relay open", 3);

	VI.ForceV(singlePin, 0.0, 8.0);
	VI.Gate(singlePin, VI_GATE_OFF_HIZ);
	PADPS1_DiagUtil::CalbusDisconnect(singlePin, DCV::checker, true /*voltage*/);
    }

    return(true);
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkCalRelay::Execute(const utl_IPinML& ipins)
{
    GenericDlog::useRegistry(PADPS1_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    const PinML testPins(UTL_GetPinMLFromPgid(ipins.GetPgid()));
    VI.Disconnect(testPins);
    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(testPins);

    TestCalRelays(ipins);

    return( TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL );
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkCalRelay::TaskCleanup(const utl_IPinML& iPins)
{
    int slotNum(-1);
    int sbaSlot(-1);
    int sbaSlotPrev(-1);

    int pgid = iPins.GetPgid();
    PinML dpsPins = UTL_GetPinMLFromPgid(pgid);
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);

    for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
    {
	slotNum = slotItr.getSlotId();

	UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);

	sbaSlot = SbaSlotForCageSlot(slotNum);
	if (sbaSlot !=sbaSlotPrev)
	{ // only do this once per SSBA slot (once per cage)
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K4
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K10
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K8
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN); //SSBA relay K14 
	}
    }

    VI.Initialize(dpsPins);
//    utl_IPinMLIter ipinIter(iPins.Begin());
//    slotNum = (*ipinIter).GetBoardSlot();
//    UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);  //Open all cal bus relays

    for (PinMLIter pinItr(dpsPins.Begin()); !pinItr.End(); ++pinItr)
    {
	PADPS1_DiagUtil::CalbusDisconnect((*pinItr), DCV::checker, true /*voltage*/);
	PADPS1_DiagUtil::GSConnect((*pinItr), false);
    }
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkCalRelay::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}
