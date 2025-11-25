/*************************************************************************\
* (c) Copyright 2007-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//******************************************************************************
//
//  Module : DutIoTest.cxx
//  Purpose: Source file for DutIoTest
//
// Revision History:
//   20110707 - SPR 136087 vkurkchi
//      ovi->g_pmu and meterMan->g_dcv_meter conversion
//   20110706 SPR 135749 vkurkchi
//      test_method to testscape refactor
//******************************************************************************

#include "StdAfx.h"
#include "Pca9501.h"
// The real tests are in "QfviDutIOTest.cpp",
// which is shared with Connect_ck
#include "QfviDutIOTest.h"
#include "LbSupport.h"
#include "DcvPmu.h"

extern double g_QfviDutIO_guardband;
extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;

void loadDutIoTestParams()
{
	if(tester->GParmExists("StartChannel")){
		StartChannel = tester->GetGParmInt("StartChannel");
	}
	if(tester->GParmExists("EndChannel")){
		EndChannel = tester->GetGParmInt("EndChannel");
	}
}

//------------------------------------------------------------------------------
// This interface to the DutIoTest is used by qtmu_ck(), not Connect_ck

CCV_STATE DutIoTest( UINT slot )
{

	loadDutIoTestParams();

  int testPassed = 1;
  int channel;
  int rail_time = 30;  // mSec

  if(!g_sysPhx) //x-series
  {
	  tester->DLogTestTitle("DutIO and Ripple Tests");

	//////////////////////////////////////
	// Check the Loadboard and Chicklet
	//////////////////////////////////////

	bool lbOk = DcvLoadboardInterface::IsInstrumentCompatible(slot);
	if (!lbOk)
	{
#ifndef  WIN32
		// Return early, with "not tested", without talking to the Qfvi
		tester->DLogTestMessage(1, "  Skipping DutIO and Ripple tests");
		return CCV_NOT_RUN;
#else  /* WIN32 */
		tester->DLogFailMessage(slot,0,0, "Loadboard Compatibility", "Failed");
		return CCV_FAILED;
#endif /* WIN32 */
	}

	int chickletSlot = instrumentSlotToLbSlot(slot);
	bool chickletOk = DcvLoadboardInterface::IsChickletCompatible(slot);
	if ( !chickletOk)
	{
		// Return early, without talking to the Qfvi
#ifndef  WIN32
		tester->DLogFailMessage(slot,0,0, "Chicklet Compatibility", "Failed");
		return CCV_FAILED;
#else  /* WIN32 */
		tester->DLogTestMessage(1,
			"  Skipping DUT Sync Bus SSBA master trigger Test - Wrong or Missing Chicklet");
		return CCV_NOT_RUN;
#endif /* WIN32 */
	}

//  UINT sbaSlot = SbaSlotForCageSlot(slot);

//  StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  /* Guardband initialization/definition */
  // (stored in a global in QfviDutIOTest.cpp)

  double GuardBandChecker = 0.5; //50%
  double GuardBandCal = 0.25;
  g_QfviDutIO_guardband = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

  // Initialize SBA board
//  sba->BoardInit(sbaSlot);

  // Initialize board
  qfvi-> BoardInit(slot);
    qfvi->UseCalibrationBus(slot);  
	qfvi->WaitWithSlotWrite(1000 * rail_time, slot);

  // Initialize PMU board
	g_pmu->init(slot);

  //////////////////////////////////////////////////
  // Sanity test to prevent loadboard damage
  //////////////////////////////////////////////////

  tester->DLogTestSubtitle("Sanity Test");
  for (channel = StartChannel ; channel <= EndChannel ; channel++)
  {
		if (RESET_PUSHED()) break;
		testPassed &= QfviTestForceVMeasVTestForSanity(slot, channel);
  }

	if (!testPassed)
  {
    // Bail out early without connecting any Qfvi channel to the loadboard
    qfvi->BoardInit(slot);
    qfvi->UseCalibrationBus(slot);    
	qfvi->WaitWithSlotWrite(1000 * rail_time, slot);

		tester->DLogTestMessage(1, "Slot %d skipping DutIO and Ripple tests due to Sanity Test failures", slot);
		return CCV_FAILED;
  }

  //////////////////////////////////////////////////
  // Tests using the Chicklet start here
  //////////////////////////////////////////////////

  // All chicklet circuits off, except LED On
  Chicklet Ilbtm(chickletSlot);
  Ilbtm.WritePort(0xfe);

  //////////////////////////////////////////////////
  // DutIO
  //////////////////////////////////////////////////

  tester->DLogTestSubtitle("DutIO Test");
  for (channel = StartChannel ; channel <= EndChannel ; channel++)
  {

    if (RESET_PUSHED()) break;
		testPassed &= QfviNForceChannel (Ilbtm, slot, chickletSlot, channel);

    if (RESET_PUSHED()) break;
		testPassed &= QfviNForceRtnA (Ilbtm, slot, chickletSlot, channel);

    if (RESET_PUSHED()) break;
		testPassed &= QfviNSenseChannel(Ilbtm, slot, chickletSlot, channel);

    if (RESET_PUSHED()) break;
		testPassed &= QfviNSenseRtnA (Ilbtm, slot, chickletSlot, channel);

  }

	if (!testPassed)
	{
		// Bail out early without running the ripple test
		Ilbtm.WritePort(0xff);
		qfvi->BoardInit(slot);
		qfvi->UseCalibrationBus(slot);
		qfvi->WaitWithSlotWrite(1000 * rail_time, slot);
		tester->DLogTestMessage(1, "Slot %d skipping Ripple tests due to DUT IO Test failures\n", slot);
		return CCV_FAILED;
	}

  //////////////////////////////////////////////////
  // Ripple
  //////////////////////////////////////////////////

  tester->DLogTestSubtitle("Ripple Test");
  for (channel = StartChannel ; channel <= EndChannel ; channel++)
  {
		testPassed &= QfviRippleTest (Ilbtm, slot, chickletSlot, channel);
  }

  // All chicklet circuits (and LED) off
  Ilbtm.WritePort(0xff);

  // Initialize board
  qfvi-> BoardInit(slot);
    
	qfvi->WaitWithSlotWrite(1000 * rail_time, slot);   // Let Power supply rails settle
  }
  else //phoenix
  {
	  tester->DLogTestTitle("DutIO and Ripple Tests");

	  if (!isFingerBoardOK(slot, "LTXC_PHX_FINGER_QFVIX"))
	  {
		  // Return early, without talking to the Qfvi
//		  tester->DLogTestMessage(1,  "  Skipping QFVIx DUT IO Test");
		  tester->DLogFailMessage(slot,0,0, "Fingerboard Compatibility", " Failed");
		  return CCV_FAILED;
	  }
	  testPassed &= DelayValidation(slot);
	  testPassed &= BusyValidation(slot);
	  testPassed &= ErrorValidation(slot);

	  for (channel = 1 ; channel <= 8 ; ++channel)
	  {
		  testPassed &= QFVIX_SmartMatrix_Test(slot, channel);
	  }
  }

	return testPassed ? CCV_PASSED : CCV_FAILED;
 
} // DutIoTest(UINT Slot)*/

