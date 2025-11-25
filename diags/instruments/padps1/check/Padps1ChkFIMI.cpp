// Copyright (C) Xcerra Corporation 2016
//               All Rights Reserved
//
// File: Padps1ChkFIMI.cpp
// Description: Padps1ChkFIMI DCV source file
//

#include "Padps1ChkFIMI.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]
#include "common/PADPS1_DiagUtil.h"

#include <stdio.h> // for sprintf


#include "UnisonDiagnosticDrivers.h"
#include "utl_PinML.h"							// utl_IPinMLIter

#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "support_lib/padps1/PADps1CalData.h"

namespace {
    int DEBUG_PRINT(0);
    int SHOW_ALARMS(0);

    double const _iRangeVals[] = { 5e-6, 50e-6, 500e-6, 5.0e-3, 50e-3, 1.0};
    unsigned const _numIRanges = sizeof(_iRangeVals) / sizeof(_iRangeVals[0]);
    unsigned const _iDelay[]     = { 100, 1000, 10000, 10000, 100000, 100000 }; 

    void addIRange(int iRange, std::ostringstream *OSS)
    {
	switch(iRange)
	{
	case 0: //5uA
	case 1: //50uA
	case 2: //500uA
	    (*OSS) << (_iRangeVals[iRange] * 1e6) << "uA";
	    break;
	case 3: //5mA
	case 4: //50mA
	    (*OSS) << (_iRangeVals[iRange] * 1e3) << "mA";
	    break;
	case 5: //1mA
	     (*OSS) << _iRangeVals[iRange] << "A";
	    break;
	}
    }
}

using namespace DCV;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;


//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkFIMI::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkFIMI::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------

void Padps1ChkFIMI::RunTest(const UTL::PinM &firstPin, const UTL::PinM &secPin, const utl_IPinML& allPinsSlot)
{
    LTXC::Core::HWContext &hwc( LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    int slotNum, chanNum;

    utl_IPinML firstTestPin = UTL_GetInternalPinML(firstPin);
    utl_IPinMLIter firstPinIter(firstTestPin.Begin());
    int firstPinChan = (*firstPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;

    utl_IPinML secTestPin = UTL_GetInternalPinML(secPin);
    utl_IPinMLIter secPinIter(secTestPin.Begin());
    int secPinChan = (*secPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;

//    printf("firstPinChan = %d, secPinChan = %d\n", firstPinChan, secPinChan);

    //This doesn't work - throws an error due to invalid Pgid
    //const PinML slotPins(UTL_GetPinMLFromPgid(allPinsSlot.GetPgid()));

    //Build slotPins from allPinsSlot
    PinML slotPins;
    for (utl_IPinMLIter iPinIter(allPinsSlot.Begin()); !iPinIter.End(); ++iPinIter)
    {
	PinM tempPinM = UTL_GetPinMFromPgid((*iPinIter).GetPgid());
	slotPins += tempPinM;
    }

    VI.SetSamplesAverageCount(slotPins, 1);
    VI.Disconnect(slotPins);
    VI.Connect(slotPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(slotPins);

    PinM forcePin, measPin;
    PinML testPins;
    int forcePinChan, measPinChan;
    unsigned rlyDat(0);
    FloatM measI, simVal(0);
    double iMax, iMaxLow, iMaxHigh;
    std::ostringstream OSS;

    for (utl_IPinMLIter iPinIter(allPinsSlot.Begin()); !iPinIter.End(); ++iPinIter)
    {
	slotNum = (*iPinIter).GetBoardSlot();
	chanNum = (*iPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;

	if (chanNum == firstPinChan)
	{
	    forcePin = firstPin;
	    measPin = secPin;
	    measPinChan = secPinChan;
	}
	else
	{
	    forcePin = UTL_GetPinMFromPgid((*iPinIter).GetPgid());
	    measPin = firstPin;
	    measPinChan = firstPinChan;
	}

	forcePinChan = chanNum;
	testPins = forcePin + measPin;
	if (DEBUG_PRINT)
	{ printf("Testing slot %d, channel %d using channel %d\n", slotNum, forcePinChan, measPinChan); }

	//if first pin use second pin to mesure, otherwise use
	//first pin to measure
	rlyDat = (1 << (chanNum - 1)) | (1 << (measPinChan - 1));
	if (DEBUG_PRINT)
	{ printf("rlyDat = 0x%X\n", rlyDat); }

	UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, rlyDat);
	UTL_SYSTEMDIAG::WriteRegister(SE_RELAY, slotNum, 1, 0x8000);  //local ground sense
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	for (int iRange(0); iRange < _numIRanges; iRange++)
	{
	    iMax = _iRangeVals[iRange];
	    iMaxLow = -iMax / 100.0;  //low limit
	    iMaxHigh = iMax / 100.0;   //high limit
	    if (DEBUG_PRINT)
	    {
		printf("IMax = %g\n", iMax);
		printf("IMaxLow = %g\n", iMaxLow);
		printf("IMaxHigh = %g\n", iMaxHigh);
	    }

	    VI.Force(measPin, VI_FORCE_V, 0.0, 8.0, _iRangeVals[iRange], -_iRangeVals[iRange]);

	    // ===========================================
	    // Force zero current
	    // ===========================================
	    VI.Force(forcePin, VI_FORCE_I, 0.0, _iRangeVals[iRange], 8.0, -2.0);

	    VI.InitializeMeasure (testPins);
	    VI.SetMeasureIRange(testPins, _iRangeVals[iRange]);

	    VI.Gate(testPins, VI_GATE_ON);

	    PADPS1_DiagUtil::setCompensation(forcePin,
					     PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					     PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					     PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);

	    PADPS1_DiagUtil::setCompensation(measPin,
					     PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					     PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					     PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);

	    hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	    // Read alarms once to clear stale flags, and a second time to see if
	    // any alarm conditions persist.
	    (void) VI.ReadAlarms(forcePin);
	    IntM alarms = VI.ReadAlarms(forcePin);
	    if ((alarms[SITE_1] != 0) && SHOW_ALARMS)
		printf("FORCE pin alarms = 0x%X after force 0mA\n", (unsigned)alarms[SITE_1]);

	    (void) VI.ReadAlarms(measPin);
	    alarms = VI.ReadAlarms(measPin);
	    if ((alarms[SITE_1] != 0) && SHOW_ALARMS)
		printf("MEAS pin alarms = 0x%X after force 0mA\n", (unsigned)alarms[SITE_1]);

	    // ===========================================
	    // Measure I on LOAD channel
	    // ===========================================
	    VI.MeasureIAverage(measPin, measI, 0.0);

	    OSS.clear();
	    OSS.str("");
	    OSS << "FI 0mA, MI on LOAD channel in ";
	    addIRange(iRange, &OSS);
	    OSS << " Range";

	    //SPR 146370 - Per HW engineering, allow more margin on load channel
	    double loadChanLowLim(iMaxLow * 2);
	    double loadChanHighLim(iMaxHigh * 2);

	    GenericDlog::DLog((iRange * 1000) + 100, slotNum, measPinChan,
			      measI[SITE_1],  0.0, loadChanLowLim, loadChanHighLim,				
			      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
			      OSS.str().c_str(), 3);

	    // ===========================================
	    // Measure I on FORCE channel
	    // ===========================================
	    VI.MeasureIAverage(forcePin, measI, 0.0);

	    OSS.clear();
	    OSS.str("");
	    OSS << "FI 0mA, MI on FORCE channel in ";
	    addIRange(iRange, &OSS);
	    OSS << " Range";

	    GenericDlog::DLog((iRange * 1000) + 200, slotNum, forcePinChan,
			      measI[SITE_1], 0.0, iMaxLow, iMaxHigh,				
			      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
			      OSS.str().c_str(), 3);

	    // ===========================================
	    // Force +FS current
	    // ===========================================
	    iMaxLow = iMax * 0.90;	// low limit
	    iMaxHigh = iMax * 1.10;	// high limit

	    VI.Force(forcePin, VI_FORCE_I, _iRangeVals[iRange], _iRangeVals[iRange], 8.0, -2.0);
	    hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	    (void) VI.ReadAlarms(forcePin);
	    alarms = VI.ReadAlarms(forcePin);
	    if ((alarms[SITE_1] != 0) && SHOW_ALARMS)
		printf("FORCE pin alarms = 0x%X after force +FS\n", (unsigned)alarms[SITE_1]);

	    (void) VI.ReadAlarms(measPin);
	    alarms = VI.ReadAlarms(measPin);
	    if ((alarms[SITE_1] != 0) && SHOW_ALARMS)
		printf("MEAS pin alarms = 0x%X after force +FS\n", (unsigned)alarms[SITE_1]);

	    OSS.clear();
	    OSS.str("");
	    OSS << "FI ";
	    addIRange(iRange, &OSS);
	    OSS << ", MI on LOAD channel in ";
	    addIRange(iRange, &OSS);
	    OSS << " Range";

	    // ===========================================
	    // Measure I on LOAD channel
	    // ===========================================
	    VI.MeasureIAverage(measPin, measI, -_iRangeVals[iRange]);

	    GenericDlog::DLog((iRange * 1000) + 300, slotNum, measPinChan,
			      -measI[SITE_1],  _iRangeVals[iRange], iMaxLow, iMaxHigh,
			      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
			      OSS.str().c_str(), 3);

	    // ===========================================
	    // Measure I on FORCE channel
	    // ===========================================
	    VI.MeasureIAverage(forcePin, measI, _iRangeVals[iRange]);

	    OSS.clear();
	    OSS.str("");
	    OSS << "FI ";
	    addIRange(iRange, &OSS);
	    OSS << ", MI on FORCE channel in ";
	    addIRange(iRange, &OSS);
	    OSS << " Range";

	    GenericDlog::DLog((iRange * 1000) + 400, slotNum, forcePinChan,
			      measI[SITE_1],  _iRangeVals[iRange], iMaxLow, iMaxHigh,
			      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
			      OSS.str().c_str(), 3);

	    // ===========================================
	    // Force -FS current
	    // ===========================================
	    iMaxLow = (-iMax) * 1.10;	// low limit
	    iMaxHigh = (-iMax) * 0.90;	// high limit

	    VI.Force(forcePin, VI_FORCE_I, -_iRangeVals[iRange], _iRangeVals[iRange], 8.0, -2.0);
	    hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	    (void) VI.ReadAlarms(forcePin);
	    alarms = VI.ReadAlarms(forcePin);
	    if ((alarms[SITE_1] != 0) && SHOW_ALARMS)
		printf("FORCE pin alarms = 0x%X after force -FS\n", (unsigned)alarms[SITE_1]);

	    (void) VI.ReadAlarms(measPin);
	    alarms = VI.ReadAlarms(measPin);
	    if ((alarms[SITE_1] != 0) && SHOW_ALARMS)
		printf("MEAS pin alarms = 0x%X after force -FS\n", (unsigned)alarms[SITE_1]);

	    OSS.clear();
	    OSS.str("");
	    OSS << "FI ";
	    addIRange(iRange, &OSS);
	    OSS << ", MI on LOAD channel in ";
	    addIRange(iRange, &OSS);
	    OSS << " Range";

	    // ===========================================
	    // Measure I on LOAD channel
	    // ===========================================
	    VI.MeasureIAverage(measPin, measI, _iRangeVals[iRange]);

	    GenericDlog::DLog((iRange * 1000) + 500, slotNum, measPinChan,
			      -measI[SITE_1],  -_iRangeVals[iRange], iMaxLow, iMaxHigh,
			      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
			      OSS.str().c_str(), 3);

	    // ===========================================
	    // Measure I on FORCE channel
	    // ===========================================
	    VI.MeasureIAverage(forcePin, measI, -_iRangeVals[iRange]);

	    OSS.clear();
	    OSS.str("");
	    OSS << "FI ";
	    addIRange(iRange, &OSS);
	    OSS << ", MI on FORCE channel in ";
	    addIRange(iRange, &OSS);
	    OSS << " Range";

	    GenericDlog::DLog((iRange * 1000) + 600, slotNum, forcePinChan,
			      measI[SITE_1],  -_iRangeVals[iRange], iMaxLow, iMaxHigh,
			      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
			      OSS.str().c_str(), 3);

	    VI.Force(forcePin, VI_FORCE_I, 0.0, _iRangeVals[iRange], 8.0, -2.0);
	    VI.ForceV(forcePin, 0.0, 8.0); // avoid a current spike in gate-off
	    VI.Gate(testPins, VI_GATE_OFF_HIZ);

	}  //IRange loop

	UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);  //Open cal bus relays

    }  //pin loop

    UTL_SYSTEMDIAG::WriteRegister(SE_RELAY, slotNum, 1, 0);  //Open local ground sense

}

// =========================================================================
// This test will Force Current Measure current on all the force current 
// ranges (5uA, 50uA, 500uA, 5mA, 50mA,1A). Two Channels on the HCOVI will be
// used for this test, One channel will be used as a load channel and will be 
// in FV mode forcing 0V, another channel will be used as test channel and 
// will be in FI mode. Current measurements will be done with both the load 
// channel and the test channel.
//
// Channel 2 will be the load channel for channel 1 and channel 1 will be
// the load channels 2 through 8.
// ========================================================================= 
DiagStatus Padps1ChkFIMI::Execute(const utl_IPinML& ipins)
{
    GenericDlog::useRegistry(PADPS1_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    PinML slotPinML;
    int slotNum, chanNum;
    int curSlotNum(-1);
    int numSlots(0);
    bool firstSlot(true);
    std::vector<utl_IPinML> iPiMlVec;

    //Iterate over all pins and store pins by slot in iPiMlVec
    for (utl_IPinMLIter iPinIter (ipins.Begin()); !iPinIter.End(); ++iPinIter)
    {
	//Populate PinML from iPins
	slotNum = (*iPinIter).GetBoardSlot();
	chanNum = (*iPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
	if (slotNum != curSlotNum)
	{
	    if (firstSlot)
	    {
		if (DEBUG_PRINT)
		{ printf("Adding FIRST slot %d\n", slotNum); }
		firstSlot = false;
	    }
	    else
	    {
		if (DEBUG_PRINT)
		{ printf("Adding NEW slot %d\n", slotNum);}
		iPiMlVec.push_back(UTL_GetInternalPinML(slotPinML));
		slotPinML.Clear();
 	    }
	    curSlotNum = slotNum;
	    numSlots++;
	}

	if (DEBUG_PRINT)
	{ printf("Adding slot %d, channel %d\n", slotNum, chanNum); }

	PinM tempPinM(utl_PinMCast((*iPinIter).GetPgid()));
	if (tempPinM.ValidPin())
	{ slotPinML += tempPinM; }
    }  //end pin group setup loop

    //close out last slot
    iPiMlVec.push_back(UTL_GetInternalPinML(slotPinML));
    slotPinML.Clear();

    //Iterate through iPiMlVec and call RunTest for each instance (slot) found
    bool firstPin, secPin;
    std::vector<utl_IPinML>::iterator slotItr(iPiMlVec.begin());
    for (; slotItr != iPiMlVec.end(); ++slotItr)
    {
	PinM firstPinM, secPinM;
	firstPin = false;
	secPin = false;
	int slotNum(-1);
	for (utl_IPinMLIter iPinIter((*slotItr).Begin()); !iPinIter.End(); ++iPinIter)
	{
	    slotNum = (*iPinIter).GetBoardSlot();
	    if (!firstPin)
	    {
		firstPinM = UTL_GetPinMFromPgid((*iPinIter).GetPgid());
		firstPin = true;
	    }
 	    else if (!secPin)
	    {
		secPinM = UTL_GetPinMFromPgid((*iPinIter).GetPgid());
		secPin = true;
	    }

	    if (firstPin && secPin)
		break;
	}

	if (firstPin && secPin)
	    RunTest(firstPinM, secPinM, *slotItr);
	else
	    printf("Slot %d didn't have at least two pins to test\n", slotNum);
    }  //iPiMlVec (slot) loop

    return(DIAGSTATUS_PASS);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkFIMI::TaskCleanup(const utl_IPinML& iPins)
{
    int slotNum(-1);
    int prevSlotNum(-1);

    int pgid = iPins.GetPgid();
    PinML dpsPins = UTL_GetPinMLFromPgid(pgid);

    VI.Force(dpsPins, VI_FORCE_I, 0.0, 5.0e-3, 8.0, -2.0);

    VI.Gate(dpsPins, VI_GATE_OFF_HIZ);

    for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter)
    {
	slotNum = (*pinIter).GetBoardSlot();
	if (slotNum != prevSlotNum)
	{
	    UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);  //Open cal bus relays
	    UTL_SYSTEMDIAG::WriteRegister(SE_RELAY, slotNum, 1, 0);  //Open local ground sense
	}
    }
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkFIMI::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}






