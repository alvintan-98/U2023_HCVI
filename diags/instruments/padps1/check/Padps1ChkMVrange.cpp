// Copyright (C) XCerra 2016
//               All Rights Reserved
//
// File: Padps1ChkMVrange.cpp
// Description: Padps1ChkMVrange DCV source file
//

#include "Padps1ChkMVrange.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]
#include "common/PADPS1_DiagUtil.h"

#include <stdio.h> // for sprintf


#include "UnisonDiagnosticDrivers.h"
#include "utl_PinML.h"						// utl_IPinMLIter

#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "support_lib/padps1/PADps1CalData.h"

namespace {
    int DEBUG_PRINT(0);
};

using namespace DCV;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkMVrange::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkMVrange::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkMVrange::Execute(const utl_IPinML& ipins)
{
    GenericDlog::useRegistry(PADPS1_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    LTXC::Core::HWContext &hwc( LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    int slotNum, chanNum;
    //int prevSlotNum(-1);
    const PinML testPins(UTL_GetPinMLFromPgid(ipins.GetPgid()));

    VI.SetMeasureIRange(testPins, 1.0);  //1A range
    VI.SetSamplesAverageCount(testPins, 1);

    VI.Disconnect(testPins);
    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(testPins);

    double const vrangeMax[3] = { 4.0,  8.0, 16.0};
    double const forceV(500e-3);
    unsigned const numRanges = sizeof(vrangeMax) / sizeof(vrangeMax[0]);
    FloatM measV;
    std::ostringstream OSS;

    for (utl_IPinMLIter pinIter (ipins.Begin()); !pinIter.End(); ++pinIter)
    {
	slotNum = (*pinIter).GetBoardSlot();
	chanNum = (*pinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;    
    
	//SPR167686: removed if statement and prevSlotNum variable to run test in all channels
	//if (slotNum == prevSlotNum)
	    //continue;  //only tes one channel per slot

	const PinM dpsPin(UTL_GetPinMFromPgid((*pinIter).GetPgid()));

	VI.Gate(dpsPin, VI_GATE_ON);

	//======================================================
	// Test Volt Meter (ADC Circuit) Measure Voltage Ranges 
	//======================================================
	VI.Force(dpsPin, VI_FORCE_V, forceV, 16.0, 500e-6, -500e-6);

	PADPS1_DiagUtil::setCompensation(dpsPin,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					 PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);

	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	for (int rngNum(0); rngNum < numRanges; rngNum++)
	{
	    VI.SetMeasureVRange(dpsPin, vrangeMax[rngNum]);
	    hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	    if (DEBUG_PRINT)
	    {
		unsigned readReg(PADPS1_DiagUtil::getChannelRegAddr(dpsPin, PAR_CSR_1));
		printf("PAR_CSR_%d MRANGE = 0x%x\n", chanNum, (((unsigned)UTL_SYSTEMDIAG::ReadRegister(readReg, slotNum, 1)) & PAR_CSR_1_MRANGE) >> PAR_CSR_1_MRANGE_OFFSET);
	    }
	    VI.MeasureVAverage(dpsPin, measV, forceV + (rngNum * 10e-3));

	    OSS << "Testing " << vrangeMax[rngNum] << "V range";

	    GenericDlog::DLog(rngNum * 100, slotNum, chanNum,
			      measV[SITE_1],  500e-3, 250e-3, 750e-3,
			      DCV::DLOG_SCALE_MILLI, DCV::DLOG_UNIT_VOLT,
			      OSS.str().c_str(), 3);
	    OSS.clear();
	    OSS.str("");
	}  //range loop
	VI.ForceV(dpsPin, 0.0, 8.0); // avoid a current spike in gate-off
	VI.Gate(dpsPin, VI_GATE_OFF_HIZ);

       //prevSlotNum = slotNum;
    }  //pin loop

   return(DIAGSTATUS_PASS);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkMVrange::TaskCleanup(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Cleanup")

   DCV_TRACE_END("Cleanup")
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkMVrange::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}






