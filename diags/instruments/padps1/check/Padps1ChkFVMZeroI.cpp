// Copyright (C) LTX-Credence Corporation 2016-2017
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: Padps1ChkFVMZeroI.cpp
// Description: Padps1ChkFVMZeroI DCV source file
//

#include "Padps1ChkFVMZeroI.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]
// Copyright (C) XCerra 2016
//               All Rights Reserved
//
// File: Padps1ChkMVrange.cpp
// Description: Padps1ChkMVrange DCV source file
//

#include "common/PADPS1_DiagUtil.h"

#include <stdio.h> // for sprintf

#include "testerbus/resource/SlotRsrcIter.h"

#include "UnisonDiagnosticDrivers.h"
#include "utl_PinML.h"						// utl_IPinMLIter

#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "support_lib/padps1/PADps1CalData.h"

namespace {
    int DEBUG_PRINT(0);

    double const _vRangeMax[3] = { 4.0,  8.0, 16.0};
    unsigned const _numVRanges = sizeof(_vRangeMax) / sizeof(_vRangeMax[0]);
    double const _iRangeMax[6] = { 5e-6, 50e-6, 500e-6, 5.0e-3, 50e-3, 1.0};
    unsigned const _numIRanges = sizeof(_iRangeMax) / sizeof(_iRangeMax[0]);

    void addIRange(int iRange, std::ostringstream *OSS)
    {
	switch(iRange)
	{
	case 0: //5uA
	case 1: //50uA
	case 2: //500uA
	    (*OSS) << (_iRangeMax[iRange] * 1e6) << "uA range";
	    break;
	case 3: //5mA
	case 4: //50mA
	    (*OSS) << (_iRangeMax[iRange] * 1e3) << "mA range";
	    break;
	case 5: //1mA
	     (*OSS) << _iRangeMax[iRange] << "A range";
	    break;
	}
    }

    void setupCompensation(const PinM &dpsPin, int iRange)
    {
	PADPS1_DiagUtil::setCompensation(dpsPin,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					 PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
    }
};

using namespace DCV;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkFVMZeroI::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkFVMZeroI::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------

// =========================================================================
// Force Voltage Measure Zero Current Check
// ========================================================================= 
// =========================================================================
// This test will Force a voltage on the 4V, 8V, and ranges and will
// measure the Current on all the ammeter ranges with onload present. 
// There should not be any current flow therefore Zero Current should be measured. 
// ========================================================================= 
DiagStatus Padps1ChkFVMZeroI::Execute(const utl_IPinML& ipins)
{
    GenericDlog::useRegistry(PADPS1_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    LTXC::Core::HWContext &hwc( LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    int slotNum, chanNum;
    int prevSlotNum(-1);
    const PinML testPins(UTL_GetPinMLFromPgid(ipins.GetPgid()));

    VI.SetMeasureIRange(testPins, 1.0);  //1A range
    VI.SetSamplesAverageCount(testPins, 64);

    VI.Disconnect(testPins);
    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(testPins);

    int idNum(0);
    double iMax, iMaxLow, iMaxHigh;
    FloatM measI;
    std::ostringstream OSS;

    for (utl_IPinMLIter pinIter (ipins.Begin()); !pinIter.End(); ++pinIter)
    {
	slotNum = (*pinIter).GetBoardSlot();
	chanNum = (*pinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
	const PinM dpsPin(UTL_GetPinMFromPgid((*pinIter).GetPgid()));

	if (slotNum != prevSlotNum)
	{
	    UTL_SYSTEMDIAG::WriteRegister(SE_RELAY,  slotNum, 1, 0x8000);  //Connect all channels to Sense low to local gnd, open all DUT sense relays.
	    UTL_SYSTEMDIAG::WriteRegister(AB_RELAY,  slotNum, 1, 0x10);
	    prevSlotNum = slotNum;
	}

	for (int iRange(0); iRange < _numIRanges; iRange++)
	{
	    iMax = _iRangeMax[iRange];
	    iMaxLow = -iMax / 100.0;  //low limit
	    iMaxHigh = iMax / 100.0;   //high limit

	    switch (iRange)
	    {
	    case 0:  //5uA
		iMaxLow -=  10e-9;  //low limit
		iMaxHigh += 10e-9;   //high limit
		break;
	    case 5:  //1A
		iMaxLow *= 2.2;    //low limit based on different PADPS1 spec for 1A range
		iMaxHigh *= 2.2;   //high limit based on different PADPS1 spec for 1A range
		break;
	    }

	    if (DEBUG_PRINT)
	    {
		printf("IMax = %g\n", iMax);
		printf("IMaxLow = %g\n", iMaxLow);
		printf("IMaxHigh = %g\n", iMaxHigh);
	    }

	    for (int vRange(0); vRange < _numVRanges; vRange++)
	    {
		VI.Gate(dpsPin, VI_GATE_ON);

		VI.Force(dpsPin, VI_FORCE_V, 0, 4.0, 5e-6, -5e-6);

		OSS.clear();
		OSS.str("");

		switch(vRange)
		{
		case 0:  //4V
		    VI.Force(dpsPin, VI_FORCE_V, 4.0, 4.0, iMax, -iMax);
		    break;
		case 1:  //8V
		    VI.Force(dpsPin, VI_FORCE_V, 8.0, 8.0, iMax, -iMax);
		    break;
		case 2:  //16V
		    VI.Force(dpsPin, VI_FORCE_V, 16.0, 16.0, iMax, -iMax);
		    break;
		}

		VI.SetMeasureIRange(dpsPin, _iRangeMax[iRange]);

		setupCompensation(dpsPin, iRange);

		hwc.usDelay().wait(reg.getTag(5000).get());  //5mS delay

		VI.MeasureIAverage(dpsPin, measI, iMax / 200);

		 if (DEBUG_PRINT)
		 {
		     unsigned readReg(PADPS1_DiagUtil::getChannelRegAddr(dpsPin, PAR_CSR_1));
		     printf("PAR_CSR_%d = 0x%x\n", chanNum, (unsigned)UTL_SYSTEMDIAG::ReadRegister(readReg, slotNum, 1));
		     printf("PAR_CSR_%d MRANGE = 0x%x\n", chanNum, (((unsigned)UTL_SYSTEMDIAG::ReadRegister(readReg, slotNum, 1)) & PAR_CSR_1_MRANGE) >> PAR_CSR_1_MRANGE_OFFSET);
		     readReg = PADPS1_DiagUtil::getChannelRegAddr(dpsPin, CH1_CSR);
		     printf("CH%d_CSR = 0x%x\n", chanNum, (unsigned)UTL_SYSTEMDIAG::ReadRegister(readReg, slotNum, 1));
		 }

		idNum = (iRange * 10000) + (vRange * 1000);
		OSS << "Force " << _vRangeMax[vRange] << "V Measure Zero I, " << _vRangeMax[vRange] << "V range, ";
		addIRange(iRange, &OSS);

		GenericDlog::DLog(idNum, slotNum, chanNum,
				  measI[SITE_1],  0.0, iMaxLow, iMaxHigh,				
				  DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
				  OSS.str().c_str(), 3);

		OSS.clear();
		OSS.str("");

		switch(vRange)
		{
		case 0:  //4V
		    VI.Force(dpsPin, VI_FORCE_V, -2.0, 4.0, iMax, -iMax);
		    break;
		case 1:  //8V
		    VI.Force(dpsPin, VI_FORCE_V, -2.0, 8.0, iMax, -iMax);
		    break;
		case 2:  //16V
		    VI.Force(dpsPin, VI_FORCE_V, -2.0, 16.0, iMax, -iMax);
		    break;
		}

		VI.SetMeasureIRange(dpsPin, _iRangeMax[iRange]);

		setupCompensation(dpsPin, iRange);

		hwc.usDelay().wait(reg.getTag(5000).get());  //5mS delay

		VI.MeasureIAverage(dpsPin, measI, iMax / 200);

		 if (DEBUG_PRINT)
		 {
		     unsigned readReg(PADPS1_DiagUtil::getChannelRegAddr(dpsPin, PAR_CSR_1));
		     printf("PAR_CSR_%d = 0x%x\n", chanNum, (unsigned)UTL_SYSTEMDIAG::ReadRegister(readReg, slotNum, 1));
		     printf("PAR_CSR_%d MRANGE = 0x%x\n", chanNum, (((unsigned)UTL_SYSTEMDIAG::ReadRegister(readReg, slotNum, 1)) & PAR_CSR_1_MRANGE) >> PAR_CSR_1_MRANGE_OFFSET);
		     readReg = PADPS1_DiagUtil::getChannelRegAddr(dpsPin, CH1_CSR);
		     printf("CH%d_CSR = 0x%x\n", chanNum, (unsigned)UTL_SYSTEMDIAG::ReadRegister(readReg, slotNum, 1));
		 }

		idNum += 100;
		OSS << "Force -2V Measure Zero I, " << _vRangeMax[vRange] << "V range, ";
		addIRange(iRange, &OSS);
		GenericDlog::DLog(idNum, slotNum, chanNum,
				  measI[SITE_1],  0.0, iMaxLow, iMaxHigh,
				  DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
				  OSS.str().c_str(), 3);

		VI.Force(dpsPin, VI_FORCE_V, -0, 4.0, 0, 0);
		VI.SetMeasureIRange(dpsPin, 5e-6);
		VI.Gate(dpsPin, VI_GATE_OFF_HIZ);

	    }  //V range loop
	}  //I range loop
    }  //pin loop

    return(DIAGSTATUS_PASS);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkFVMZeroI::TaskCleanup(const utl_IPinML& iPins)
{
    int slotNum(0);
    int pgid = iPins.GetPgid();
    PinML dpsPins = UTL_GetPinMLFromPgid(pgid);
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

    for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
    {
	slotNum = slotItr.getSlotId();
	UTL_SYSTEMDIAG::WriteRegister(SE_RELAY,  slotNum, 1, 0x0);
    }
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkFVMZeroI::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}






