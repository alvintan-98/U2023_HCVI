// Copyright (C) Xcerra Corporation 2016-2017
//               All Rights Reserved
//
// File: Padps1ChkIClamp.cpp
// Description: Padps1ChkIClamp DCV source file
//

#include "Padps1ChkIClamp.h"
#include "check/Padps1ChkIDRegistry.h"              // for checker registry
#include "common/PADPS1_Cal_Vrf_TestID_Registry.h"  // for verify registry
#include "common/PADPS1_DiagUtil.h"

#include <stdio.h> // for sprintf

#include "testerbus/resource/SlotRsrcIter.h"

//#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument
#include "UnisonDiagnosticDrivers.h"
#include "utl_PinML.h"							// utl_IPinMLIter
//#include "Ssba_Wrapper.h"
#include "Sba/Sba.h"
#include "InitTester.h"               // For GetIDriverPointer()

#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "support_lib/padps1/PADps1CalData.h"

using namespace DCV;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

namespace 
{
    double PADPS1_ICLAMP_OFFSET_ISRC(PADPS1::iSrcClampsDefault[Core::InstrCal::COEFF_C0]);
    double PADPS1_ICLAMP_OFFSET_ISNK(PADPS1::iSinkClampsDefault[Core::InstrCal::COEFF_C0]);

    int _checkerMode(0);

    bool _displayAlarms(false);
};

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkIClamp::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkIClamp::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------

void Padps1ChkIClamp::runTest(const utl_IPinML& ipins)
{
    LTXC::Core::HWContext &hwc( LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    double expectValue;
    double hiError(100e-3),  loError(100e-3);
    DiagSupportLib::GetTaskLimits("IclampErrorSpec",  expectValue, loError, hiError, 0.0, 100e-3, 100e-3);

    StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    int sbaSlotPrev(-1);
    int slotNum, chanNum;
    UINT sbaSlot(-1);
    std::ostringstream OSS;

    for (utl_IPinMLIter pinIter (ipins.Begin()); !pinIter.End(); ++pinIter)
    {
	slotNum = (*pinIter).GetBoardSlot();
	chanNum = (*pinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;    
	const PinM singlePin(UTL_GetPinMFromPgid((*pinIter).GetPgid()));
	PinM slaveDpsPin;
	unsigned gangMultiplier(1);
	if (_checkerMode == DCV::verify4chan)
	{
	    gangMultiplier = 2;
	    if (chanNum % 2) {
//		utl_PinSRec dpsPinSRec(*iPinItr);
		// set ganging by 2 on the master channel
		VI.SetConfig(singlePin, 8.0, 1.0 * gangMultiplier);
		slaveDpsPin = UTL_GetPinMFromPgid((*(++pinIter)).GetPgid());
	    } else {
		// skip on the slave channel
		continue;
	    }
	}

	sbaSlot = SbaSlotForCageSlot(slotNum);
	if (sbaSlot !=sbaSlotPrev)
	{ // only do this once per SSBA slot (once per cage)
       
	    sba->BoardInit(sbaSlot);
	    hwc.usDelay().wait(reg.getTag(1000).get());

	    // connect the channel to GND via the CAL bus. 
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K4
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K10
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K8
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE); //SSBA relay K14 
	    sbaSlotPrev=sbaSlot;
	}

	// connect the channel to GND via the CAL bus (through the SSBA). 
	if (_checkerMode == DCV::verify4chan)
	    UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 3 << (chanNum - 1));
	else
	    UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 1 << (chanNum - 1));

	int per_range, rngCnt(0), idNum(0);
	double iclamp, iclampNom, iclampHi, iclampLo;
	FloatM measI, simVal(0);
	for ( per_range = 10 ; per_range < 51 ; per_range= per_range + 10)  // Don't force more than 0.5A through the calbus
	{
	    idNum = rngCnt * 1000;
	    iclamp = 1.0;  //hcovi->RangeMaximum((HCOVI_RANGES)irange); //the olde code returns 1.0

	    iclampNom = iclamp * (float(per_range)/100.0);
	    expectValue = iclampNom + PADPS1_ICLAMP_OFFSET_ISRC;
	    iclampLo = expectValue - loError;// - PADPS1_ICLAMP_OFFSET_ISRC;
	    iclampHi = expectValue + hiError; 

	    VI.Gate(singlePin, VI_GATE_ON);

	    VI.Force(singlePin, VI_FORCE_V, 2.0, 8.0, iclampNom, -iclampNom);
	    VI.SetMeasureIRange(singlePin, 1.0);  //1A range

	    PADPS1_DiagUtil::setCompensation(singlePin,
					     PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					     PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					     PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
	    if (_checkerMode == DCV::verify4chan)
	    {
		PADPS1_DiagUtil::setCompensation(slaveDpsPin,
						 PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
						 PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
						 PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
	    }

	    hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	    VI.MeasureIAverage(singlePin, measI, iclampNom + (chanNum * 1e-4));

	    OSS.clear();
	    OSS.str("");
	    OSS << "+IClamps, Force V Measure I, clamps at " << per_range << "% of 1A range" << endl;
	    GenericDlog::DLog(idNum, slotNum, chanNum,
			      measI[SITE_1],  TR_NO_FLOAT, iclampLo, iclampHi,
			      DCV::DLOG_SCALE_MILLI, DCV::DLOG_UNIT_AMP,
			      OSS.str().c_str(), 3);
 
//    VI.MeasureVAverage(singlePin, measI, 2.0);
//    OSS.clear();
//    OSS.str("");
//    OSS << "+IClamps, Measure V, I clamps at " << per_range << "% of 1A range" << endl;
//    GenericDlog::DLog(idNum, slotNum, chanNum,
//		      measI[SITE_1],  0, -0.1, 0.1,
//		      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
//		      OSS.str().c_str(), 3);
 
	    VI.Force(singlePin, VI_FORCE_V, -2.0, 8.0, iclampNom, -iclampNom);
	    VI.SetMeasureIRange(singlePin, 1.0);  //1A range

	    hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	    VI.MeasureIAverage(singlePin, measI, -iclampNom - (chanNum * 1e-4));

	    expectValue = -iclampNom + PADPS1_ICLAMP_OFFSET_ISNK;
	    iclampLo = expectValue + loError;
	    iclampHi = expectValue - hiError; 

	    OSS.clear();
	    OSS.str("");
	    OSS << "-IClamps, Force V Measure I, clamps at " << per_range << "% of 1A range" << endl;
	    idNum += 100;
	    GenericDlog::DLog(idNum, slotNum, chanNum,
			      measI[SITE_1],  TR_NO_FLOAT, iclampHi, iclampLo,
			      DCV::DLOG_SCALE_MILLI, DCV::DLOG_UNIT_AMP,
			      OSS.str().c_str(), 3);

//    VI.MeasureVAverage(singlePin, measI, iclampNom);
//    OSS.clear();
//    OSS.str("");
//    OSS << "-IClamps, Measure V, I clamps at " << per_range << "% of 1A range" << endl;
//    GenericDlog::DLog(idNum, slotNum, chanNum,
//		      measI[SITE_1],  0, -0.1, 0.1,
//		      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
//		      OSS.str().c_str(), 3);
	    VI.ForceV(singlePin, 0.0, 8.0); // avoid a current spike in gate-off
	    VI.Gate(singlePin, VI_GATE_OFF_HIZ);

	    rngCnt++;
	}  //% of range loop

	UTL_SYSTEMDIAG::SetVoltageForceRelays(slotNum, false);
	UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);

	if (_checkerMode == DCV::verify4chan)
	{
	    // unganging the channels
	    VI.SetConfigIndependent(singlePin);
	}
    }  //pin loop   

    if (sbaSlot != -1)
    {
	sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K4
	sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K10
	sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K8
	sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN); //SSBA relay K14 
    }
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkIClamp::Execute(const utl_IPinML& ipins)
{
    DiagSupportLib::GetCharParameter("displayAlarms", _displayAlarms);
    DiagSupportLib::GetTaskParameter("CCV_MODE", _checkerMode, 0 /*default*/);
    switch (_checkerMode) {
    case DCV::checker:
	GenericDlog::useRegistry(PADPS1_ck_Registry);
	break;
    case DCV::verify:
    case DCV::verify4chan:
	GenericDlog::useRegistry(PADPS1_cal_vrf_Registry);
	break;
    }

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    const PinML testPins(UTL_GetPinMLFromPgid(ipins.GetPgid()));
    VI.SetMeasureIRange(testPins, 1.0);  //1A range
    VI.SetSamplesAverageCount(testPins, 1);

    VI.Disconnect(testPins);
    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(testPins);

    runTest(ipins);

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return(DIAGSTATUS_PASS);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkIClamp::TaskCleanup(const utl_IPinML& iPins)
{
    int slotNum(-1);
    int sbaSlot(-1);
    int sbaSlotPrev(-1);

    int pgid = iPins.GetPgid();
    PinML dpsPins = UTL_GetPinMLFromPgid(pgid);
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);

    // unganging the channels
    for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter)
    {
	int chanNum = (*pinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;    
	if (chanNum & 1)
	{
	    const PinM singlePin(UTL_GetPinMFromPgid((*pinIter).GetPgid()));
	    VI.SetConfigIndependent(singlePin);
	}
    }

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
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkIClamp::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}
