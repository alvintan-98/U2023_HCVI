//                                                                                //
//          Confidential and Proprietary.  Copyright 2011 by LTX-Credence,        //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: HsioBIBBFaultAlarm.cxx
//
// Purpose: Contains HSIO BIBB Fault definition.
//
// History:
//          2009/09/16 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////
#include <string>

#include "HsioBIBBFaultAlarm.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "HsioDcvLibrary.hxx"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib
#include "XDB/Phoenix/derived/registers/HSIO.h"


void HSIO_BIBBFaultTest::setup()
{
}

void HSIO_BIBBFaultTest::cleanup()
{
}

// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone 
DcvStatus HSIO_BIBBFaultTest::Test()
{
	bool testStatus = true;
	int test_id = 0;

	HsioPinGroupFilter filtBySlot(_pinId, 5); //one per board
	evPinIterator pinInfo(filtBySlot.DlogGroup());

	std::string comment = std::string(" BFAULT reg, ") + std::string(_dlogComment);

	using namespace LTXC::PHX_HSIO::HSIO_HUGE;
	const int BFAULT_MSK = FX1::BFAULT_O0 | FX1::BFAULT_O1 | FX1::BFAULT_O2 | FX1::BFAULT_O3 |
	FX1::BFAULT_O4 | FX1::BFAULT_O5 | FX1::BFAULT_O6 | FX1::BFAULT_O7 | FX1::BFAULT_LF |
	FX1::BFAULT_SF | FX1::BFAULT_CF | FX1::BFAULT_AF;

	pinInfo.Start();
	for (EV_Pgid currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next())
	{
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted ) ;

		int32 hsioChan = currPin.GetTCResource(1);

		int slot = getDigitalSlotNum(hsioChan);
		int dPin = getPinNumberOnCard(hsioChan);

 		int read_BFault = tr_read_int(TPA_0, BFAULT, currPin, NULL) & BFAULT_MSK; // read the BFAULT reg value.

 		testStatus &= tester->DLog( test_id, "", read_BFault, 
								   0, 0, U_HEX32, comment.c_str(), slot, dPin);

	}

	return testStatus ? DcvPass : DcvFail ;
}

CCV_STATE HSIO_BIBBFaultAlarm_Core(int intPgid, DiagRegistry* registry, const char *taskName, const char *dlogComment)
{
	from_dcv_controller dcvData ;
	dcvData.registry = registry ;
	dcvData.title = taskName;

	EV_Pgid testPins = EV_Pgid(intPgid);

	//Create instance of task
	HSIO_BIBBFaultTest BIBBFaultDiag(&dcvData, testPins, dlogComment);
	//Run task
	return DcvTask::convertStatus(BIBBFaultDiag.runDcvTask());
}

CCV_STATE HSIO_BIBBFaultAlarm_Test(int intPgid, DiagRegistry* registry)
{

	const char *taskDlogComment;

	if (!DiagSupportLib::GetTaskParameter("DCV_TASK_DLOG_COMMENT", taskDlogComment, "DCV_TASK_DLOG_COMMENT")){
		cout << "DiagSupportLib::GetTaskParameter() for DCV_TASK_DLOG_COMMENT could not be found" << endl ;
		return CCV_NOT_RUN;  
	}

	const char *taskName;
	if (!DiagSupportLib::GetTaskParameter("DCV_TASK_NAME", taskName, "_NO_TASK_")){
		cout << "DiagSupportLib::GetTaskParameter() for DCV_TASK_NAME could not be found" << endl ;
		return CCV_NOT_RUN;  
	}

	return HSIO_BIBBFaultAlarm_Core(intPgid, registry, taskName, taskDlogComment);
}
