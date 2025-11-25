//******************************************************************************
//
//  Module : HSIO_DcLBConnectWrapper.cxx
//  Purpose: Source file for HSIO_DcLBConnect_Test
//
// 20111205 asawaya Created
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include <iostream>
#include <memory>

#include "HSIO_DcLBConnectTest.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"

#include "hsioRegistry_ck.hxx"

CCV_STATE HSIO_DcLBConnect_Test(int intPgid)
{  
  from_dcv_controller dcvData ;
	dcvData.type = DcvCheckType; 
	dcvData.registry= localHsioRegistry_ck ;

	EV_Pgid testPins = EV_Pgid(intPgid);
	dcvData.PinG = &testPins;

	dcvData.title= "hsiox_ck: DutIO LB Test"; 
	HSIO_DcLBConnectTest DutIoDiag(&dcvData, testPins, false); // false = The system is not calibrated (default cal is used).
	
	//Run task
	return DcvTask::convertStatus(DutIoDiag.runDcvTask());
  
}
