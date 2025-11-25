// Copyright (C) Xcerra Corporation 2016
//               All Rights Reserved
// 
// File: Padps1ChkVClamp.cpp
// Description: Padps1ChkVClamp DCV source file
//

#include <cmath>  //for fabs

#include "Padps1ChkVClamp.h"
#include "check/Padps1ChkIDRegistry.h"              // for checker registry
#include "common/PADPS1_Cal_Vrf_TestID_Registry.h"  // for verify registry
#include "common/PADPS1_DiagUtil.h"

#include <stdio.h> // for sprintf
#include "utl_PinML.h"							// utl_IPinMLIter

#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "support_lib/padps1/PADps1CalData.h"

using namespace DCV;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

namespace 
{
		// SPR173596:  decouple values used in limits calculations from constants
		// defined in the PADPS1 driver.
    double const PADPS1_VCLAMP_OFFSET_P(320e-3);
    double const PADPS1_VCLAMP_OFFSET_N(320e-3);
    double _vMax(16.0);

    int _checkerMode(0);

    bool _displayAlarms(false);
};

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkVClamp::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkVClamp::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

void Padps1ChkVClamp::runTest(const utl_IPinML& ipins)
{
    LTXC::Core::HWContext &hwc( LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    double rngSpec(0.0);
    DiagSupportLib::GetTaskParameter("RangeSpec", rngSpec, 0.005);

    double progValTweak(0.0);
    DiagSupportLib::GetTaskParameter("ProgValSpec", progValTweak, 0.03);

    bool testClampPos(true);
    DiagSupportLib::GetCharParameter("TestClampPos", testClampPos);

    bool testClampNeg(false);
    DiagSupportLib::GetCharParameter("TestClampNeg", testClampNeg);

    double startPercent(25);
    DiagSupportLib::GetCharParameter("StartPercent", startPercent);

    double stopPercent(100);
    DiagSupportLib::GetCharParameter("StopPercent", stopPercent);

    double percentIncr(25);
    DiagSupportLib::GetCharParameter("PercentIncr", percentIncr);

    int idNum(0);
    double Pvclamp, Nvclamp;
    double vClampHiLim, vClampLoLim;
    FloatM measV, simVal(0);
    int slotNum, chanNum;
    double rngVrfTweak = 16.32 * rngSpec; //0.5% of V clamp range for verify
    ostringstream OSS;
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
	    if (chanNum % 2)
	    {
		// set ganging by 2 on the master channel
		VI.SetConfig(singlePin, 8.0, 1.0 * gangMultiplier);
		slaveDpsPin = UTL_GetPinMFromPgid((*(++pinIter)).GetPgid());
	    }
	    else
	    {
		// skip on the slave channel
		continue;
	    }
	}

	int rngCnt(0);
	for (int per_range(startPercent) ; per_range <=  stopPercent; per_range += percentIncr)
	{
	    idNum = rngCnt * 1000;
	    VI.Gate(singlePin, VI_GATE_ON);

	    Pvclamp = _vMax * (float(per_range)/100.0);
	    Nvclamp = -2.0 * (float(per_range)/100.0);

	    VI.ForceV(singlePin, 0.0, _vMax);  //Make sure we're in 16V range so +20V rail is enabled

	    if (testClampPos)
	    {
		VI.Force(singlePin, VI_FORCE_I, 1e-3, 5e-3, Pvclamp, Nvclamp);

		PADPS1_DiagUtil::setCompensation(singlePin,
						 PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
						 PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
						 PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
		if (_checkerMode == DCV::verify4chan) {
			PADPS1_DiagUtil::setCompensation(slaveDpsPin,
							 PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
							 PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
							 PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
		}

		hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

		VI.MeasureVAverage(singlePin, measV, Pvclamp + (chanNum * 0.01) + PADPS1_VCLAMP_OFFSET_P);

		if (_checkerMode == DCV::checker)
		{
		    vClampLoLim = Pvclamp;
		    vClampHiLim = Pvclamp + (PADPS1_VCLAMP_OFFSET_P * 2);
		}
		else
		{
		    vClampLoLim = Pvclamp;
		    vClampHiLim = Pvclamp + PADPS1_VCLAMP_OFFSET_P + (Pvclamp * progValTweak) + rngVrfTweak;  //center around offset
		}

		OSS.clear();
		OSS.str("");
		OSS << "+VClamp @ " << per_range << "% of range";

		GenericDlog::DLog(idNum, slotNum, chanNum,
				  measV[SITE_1],  TR_NO_FLOAT, vClampLoLim, vClampHiLim,
				  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,
				  OSS.str().c_str(), 4);
	    }

	    if (testClampNeg)
	    {
		VI.Force(singlePin, VI_FORCE_I, -1e-3, 5e-3, Pvclamp, Nvclamp);

		PADPS1_DiagUtil::setCompensation(singlePin,
						 PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
						 PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
						 PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
		if (_checkerMode == DCV::verify4chan) {
			PADPS1_DiagUtil::setCompensation(slaveDpsPin,
							 PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
							 PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
							 PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);
		}


		hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

		VI.MeasureVAverage(singlePin, measV, Nvclamp - (chanNum * 0.01) - PADPS1_VCLAMP_OFFSET_N);

		if (_checkerMode == DCV::checker)
		{
		    vClampLoLim = Nvclamp - (PADPS1_VCLAMP_OFFSET_N * 2);
		    vClampHiLim = Nvclamp;
		}
		else
		{
		    vClampLoLim = Nvclamp - PADPS1_VCLAMP_OFFSET_N - (Pvclamp * progValTweak) - rngVrfTweak;  //center around offset
		    vClampHiLim = Nvclamp;
		}

		OSS.clear();
		OSS.str("");
		OSS << "-VClamp @ " << per_range << "% of range";

		GenericDlog::DLog(idNum += 100, slotNum, chanNum,
				  measV[SITE_1],  TR_NO_FLOAT, vClampLoLim, vClampHiLim,
				  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,
				  OSS.str().c_str(), 4);
	    }
	    VI.ForceV(singlePin, 0.0, 8.0); // avoid a current spike in gate-off
	    VI.Gate(singlePin, VI_GATE_OFF_HIZ);

	    rngCnt++;
	}  //percent of range loop

	if (_checkerMode == DCV::verify4chan)
	{
	    // unganging the channels
	    VI.SetConfigIndependent(singlePin);
	}
    }  //pin loop
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkVClamp::Execute(const utl_IPinML& ipins)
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
//   VI.Initialize(testPins);

    VI.Disconnect(testPins);
    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(testPins);

    VI.SetMeasureVRange(testPins, _vMax);
    VI.SetMeasureDelay (testPins, 5.04e-6);
    VI.SetMeasureSamples (testPins, 30);

    runTest(ipins);

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return(DIAGSTATUS_PASS);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkVClamp::TaskCleanup(const utl_IPinML& ipins)
{
   DCV_TRACE_BEGIN("Cleanup")
   int pgid = ipins.GetPgid();
   PinML dpsPins = UTL_GetPinMLFromPgid(pgid);

    // unganging the channels
    for (utl_IPinMLIter pinIter (ipins.Begin()); !pinIter.End(); ++pinIter)
    {
	int chanNum = (*pinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;    
	if (chanNum & 1)
	{
	    const PinM singlePin(UTL_GetPinMFromPgid((*pinIter).GetPgid()));
	    VI.SetConfigIndependent(singlePin);
	}
    }

   const PinML testPins(UTL_GetPinMLFromPgid(ipins.GetPgid()));
   VI.ForceV(testPins, 0.0, 8.0); // avoid a current spike in gate-off
   VI.Gate(testPins, VI_GATE_OFF_HIZ);
   VI.Disconnect(testPins);

//   utl_IPinMLIter pinIter (ipins.Begin());
//   int slotNum = (*pinIter).GetBoardSlot();
//   UTL_SYSTEMDIAG::WriteRegister(P20V_POS_RAIL_EN,  slotNum, 1, 0);

   DCV_TRACE_END("Cleanup")
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkVClamp::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}
