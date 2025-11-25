
/*************************************************************************
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_ChkLevels.cpp
//
// Purpose: 
//
// History:
//          03/23/2013 Ravi Mirakhur  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#define WAIT_FOR_DELIVERY
#include <math.h>

#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "MPT_ChkLevels.h"
#include "MPT_Check_TestID_Registry.h" 
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "UnisonDlog.h"
#include "common/MptPpmuTestSupport.h" //for debug register dump
#include "include/user/UnisonDiag.h"
#include "../common/MPT_ComparatorSearch.h"                     // for MPTcomparatorSearch()
#include "dev/UTLDriver.h"                                      // for UTL_DRIVER


using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace LTXC::PHX_MP1::SEG0::CPIN;

/* *************************************************************************
     Implementation of class member functions
 ****************************************************************************/

 /*******************************************************************************
Method 			:	LTXC::DCVAPI::DiagStatus MPT_LevelsVIHChk::Execute(const 
							utl_IPinML& iPins)
Description	: Execute method for measurement of VIH
*******************************************************************************/

LTXC::DCVAPI::DiagStatus MPT_LevelsVIHChk::Execute(const utl_IPinML& iPins)
{
	char comment1[128];
	double 		vih;
	double 		VIH_high_pt;   // input voltage charaterization parameter
	double 		VIH_Low_pt;
	int 	 		VIH_num_pts;
	int 			testPoint = 0;
	double 		exp = 0.0;
	double 		specLo = 0.0;
	double 		specHi = 0.0;
	double 		tight_specLo = 0.0;
	double 		tight_specHi = 0.0;
	double 		Tight_range_Lo = 0.0;
	double    Tight_range_Hi = 0.0;
	int       increment_value = 0;

	AdcTransferBase *pAdcXbase;
	int wrData = 2;  // bi-directional pin configuration
	double test_point_Buffer[10];
	// Log test title
	dlog->useRegistry(MPT_ck_Registry);
		DiagSupportLib::GetCharParameter("VIH_high_pt",VIH_high_pt);
	DiagSupportLib::GetCharParameter("VIH_Low_pt", VIH_Low_pt);
	DiagSupportLib::GetCharParameter("VIH_num_pts", VIH_num_pts);
	
	DiagSupportLib::GetTaskLimits("TightVIHLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
	DiagSupportLib::GetTaskLimits("WideVIHLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);

	DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
	DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);

	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
	DiagSupportLib::GetCharParameter("VIH", vih);

// 	//set pin direction as bi-directional
 	set_pinConfiguration(iPins,wrData);
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	
		CalculateStepsBuffer(VIH_high_pt,VIH_Low_pt,VIH_num_pts,test_point_Buffer);


 	for (testPoint = 0; testPoint < VIH_num_pts; testPoint++) 
 	{
	   snprintf(comment1, sizeof(comment1), "VIH measured value for %g V",test_point_Buffer[testPoint]);
	   status = MeasureLevels(iPins,dlog,dcvUtil,levelsUtil,pAdcXbase,comment1,
				  specLo,specHi,tight_specLo,tight_specHi,Tight_range_Lo,
				  Tight_range_Hi,test_point_Buffer[testPoint],increment_value, MPTLevelsUtil::VIH);	
	   increment_value+=100;
	}

	// The dispatcher calls TaskCleanup(iPins) right after this
	
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
/*******************************************************************************
Method :  	LTXC::DCVAPI::DiagStatus MPT_LevelsVILChk::Execute(const utl_IPinML&
						iPins) 
Description: Execute method for measurement of VIL
*******************************************************************************/

LTXC::DCVAPI::DiagStatus MPT_LevelsVILChk::Execute(const utl_IPinML& iPins)
{
	char comment1[128];
	double 		vil;   // input voltage charaterization parameter
//	double 		lowrange = -16.0;
//	double 		highrange = 16.0;
	double 		VIL_high_pt;   // input voltage charaterization parameter
	double 		VIL_Low_pt;
	int 	 		VIL_num_pts;
	int 			testPoint = 0;
	double 		exp = 0.0;
	double 		specLo = 0.0;
	double 		specHi = 0.0;
	double 		tight_specLo = 0.0;
	double 		tight_specHi = 0.0;
	double 		Tight_range_Lo = 0.0;
	double    Tight_range_Hi = 0.0;
	int 			wrData = 2;  // bi-directional pin configuration
	double 		test_point_Buffer[10];
	int 			increment_value = 0;


	AdcTransferBase *pAdcXbase;
	// Log test title
	dlog->useRegistry(MPT_ck_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
	//DiagSupportLib::GetCharLimits("CV", voh); // get limits from XML file
	DiagSupportLib::GetCharParameter("VIL", vil);
	snprintf(comment1, sizeof(comment1), "VIL measured value");

	set_pinConfiguration(iPins,wrData);	
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	
	dlog->useRegistry(MPT_ck_Registry);
		DiagSupportLib::GetCharParameter("VIL_high_pt",VIL_high_pt);
	DiagSupportLib::GetCharParameter("VIL_Low_pt", VIL_Low_pt);
	DiagSupportLib::GetCharParameter("VIL_num_pts", VIL_num_pts);
	
	DiagSupportLib::GetTaskLimits("TightVILLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
	DiagSupportLib::GetTaskLimits("WideVILLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);

	DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
	DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);
		
	CalculateStepsBuffer(VIL_high_pt,VIL_Low_pt,VIL_num_pts,test_point_Buffer);


 	for (testPoint = 0; testPoint < VIL_num_pts; testPoint++) 
 	{

	    snprintf(comment1, sizeof(comment1), "VIL measured value for %g V",test_point_Buffer[testPoint]);

	    status = MeasureLevels(iPins,dlog,dcvUtil,levelsUtil,pAdcXbase,comment1,
				   specLo,specHi,tight_specLo,tight_specHi,Tight_range_Lo,
				   Tight_range_Hi,test_point_Buffer[testPoint],increment_value,MPTLevelsUtil::VIL);	

	    increment_value +=100;
	}
	
	// The dispatcher calls TaskCleanup(iPins) right after this
	
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}
/*******************************************************************************
Method :  	 LTXC::DCVAPI::DiagStatus MPT_LevelsVTTChk::Execute(const utl_IPinML&
						iPins)
Description: Execute method for measurement of VTT
*******************************************************************************/

LTXC::DCVAPI::DiagStatus MPT_LevelsVTTChk::Execute(const utl_IPinML& iPins)
{
	char comment1[128];
	double 		vtt;   // input voltage charaterization parameter
	double 		VTT_high_pt;   // input voltage charaterization parameter
	double 		VTT_Low_pt;
	int 	 		VTT_num_pts;
	int 			testPoint = 0;
	double 		exp = 0.0;
	double 		specLo = 0.0;
	double 		specHi = 0.0;
	double 		tight_specLo = 0.0;
	double 		tight_specHi = 0.0;
	double 		Tight_range_Lo = 0.0;
	double    Tight_range_Hi = 0.0;

 	int 			wrData = 1 ;  // output - pin configuration
	double 		test_point_Buffer[10];
	int 			increment_value = 0;


	AdcTransferBase *pAdcXbase;
	// Log test title
	dlog->useRegistry(MPT_ck_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

 	set_pinConfiguration(iPins,wrData);
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);  //SPR 157939 - Force toggle to VTT
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	//DiagSupportLib::GetCharLimits("CV", voh); // get limits from XML file
	DiagSupportLib::GetCharParameter("VTT", vtt);
	dlog->useRegistry(MPT_ck_Registry);
	DiagSupportLib::GetCharParameter("VTT_high_pt",VTT_high_pt);
	DiagSupportLib::GetCharParameter("VTT_Low_pt", VTT_Low_pt);
	DiagSupportLib::GetCharParameter("VTT_num_pts", VTT_num_pts);
	
	DiagSupportLib::GetTaskLimits("TightVTTLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
	DiagSupportLib::GetTaskLimits("WideVTTLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);

	DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
	DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);

 	CalculateStepsBuffer(VTT_high_pt,VTT_Low_pt,VTT_num_pts,test_point_Buffer);

	for (testPoint = 0; testPoint < VTT_num_pts; testPoint++) 
	{

	   snprintf(comment1, sizeof(comment1), "VTT measured value for %g V",test_point_Buffer[testPoint]);

	   status = MeasureLevels(iPins,dlog,dcvUtil,levelsUtil,pAdcXbase,comment1,
				  specLo,specHi,tight_specLo,tight_specHi,Tight_range_Lo,
				  Tight_range_Hi,test_point_Buffer[testPoint],increment_value,MPTLevelsUtil::VTT);	
	   increment_value += 100;
	}
	
	return DCVAPI::DIAGSTATUS_FAIL;	// Added to avoid compiler error.  Actural pass/fail is not handled via return value.
	// The dispatcher calls TaskCleanup(iPins) right after this
	
}
/*******************************************************************************
Method :  	 LTXC::DCVAPI::DiagStatus MPT_LevelsANINChk::Execute(const utl_IPinML& 
							iPins)
Description: Execute method for measurement if Analog In voltage
*******************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_LevelsANINChk::Execute(const utl_IPinML& iPins)
{
//    //initialize driver and update cache
   UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
   dvrMgr->GetDriver("mp1_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);

   char 	comment1[128];
   double	low_Limit = -1.0;
   double	high_Limit = 1.0;
   int 		NumSamples = 1024;
   char 	dlogMsg[80];
   int 		test_id  = 0;   // test id	
   int 		slot(0);
   int 		chan(0);
   int 	 	test_id_increment_value = 0;
   double 	measVolts =  0.0;
   bool 	status = false;
   double 	anin;   // input voltage charaterization parameter
   double 	TCAL_high_pt;   // input voltage charaterization parameter
   double 	TCAL_Low_pt;
   int 	 	TCAL_num_pts;
   int 		testPoint = 0;
   double 	exp = 0.0;
   double 	specLo = 0.0;
   double 	specHi = 0.0;
   double 	tight_specLo = 0.0;
   double 	tight_specHi = 0.0;
   double 	Tight_range_Lo = 0.0;
   double       Tight_range_Hi = 0.0;
   double 	test_point_Buffer[10];
   double 	voltage = 0.0;
	
   FloatS1D results(iPins.GetNumPins());
   dlog->useRegistry(MPT_ck_Registry);
   dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   DiagSupportLib::GetCharParameter("TCAL", anin);
   DiagSupportLib::GetCharParameter("TCAL_high_pt",TCAL_high_pt);
   DiagSupportLib::GetCharParameter("TCAL_Low_pt", TCAL_Low_pt);
   DiagSupportLib::GetCharParameter("TCAL_num_pts", TCAL_num_pts);
   
   DiagSupportLib::GetTaskLimits("TightTCALLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
   DiagSupportLib::GetTaskLimits("WideTCALLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);
   
   DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
   DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);
   
   CalculateStepsBuffer(TCAL_high_pt,TCAL_Low_pt,TCAL_num_pts,test_point_Buffer);
   
   ConnectAnalogInToCalBus(iPins, dcvUtil);

   for (testPoint = 0; testPoint < TCAL_num_pts; testPoint++) {
      voltage = test_point_Buffer[testPoint];
      levelsUtil->SetDriverLevels(iPins, MPTLevelsUtil::AN_IN, voltage);
	 
      snprintf(comment1, sizeof(comment1), "TCAL measured value for %g V", voltage);
      
      FloatS1D simResults(iPins.GetNumPins(), voltage);
      
      utl_IPinMLIter pinItr;
      // don't run if no pins are configured
      if (iPins.GetNumPins() > 0){
	 PinGroupFilter filtOnePinPerSlotGrp(iPins, MPT_MAX_PINS_PER_SLOT);
	 utl_IPinML onePinPerSlot(filtOnePinPerSlotGrp.PinMLGroup());
	 
	 dcvUtil->readADCVoltageMeasure(onePinPerSlot, NumSamples, results, simResults );

	 if (results.GetSize()== 0){
	    snprintf(dlogMsg, sizeof(dlogMsg), "No Data from ADC" );
	    DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
	    dlog->DLogFailMessage(slot, chan, test_id + 12, "ADC transfer  ","Failed to get Calibration ADC Data.");
	 } else {
	    utl_IPinMLIter pinItr;
	    utl_IRFloatM1DIter valueItr(results, pinItr);	
	    for(pinItr = onePinPerSlot.Begin();!pinItr.End();++pinItr){
	       slot = (*pinItr).GetBoardSlot();
	       chan = (*pinItr).GetBoardChannel();
	       measVolts = *valueItr;
	       
	       // calculate limits
	       if (( voltage<= Tight_range_Hi) && (voltage >= Tight_range_Lo)){
		  high_Limit = voltage + tight_specHi;
		  low_Limit =  voltage + tight_specLo;
	       } else {
		  high_Limit = voltage + specHi;
		  low_Limit =  voltage + specLo;
	       }
	       
	       status &= dlog->DLog(
				    /* testID   */ test_id+test_id_increment_value,
				    /* slot     */ slot,
				    /* chan     */ chan,
				    /* value    */ measVolts,
				    /* expected */ voltage,
				    /* loLim    */ low_Limit,
				    /* hiLim    */ high_Limit,
				    /* scaling  */ DCV::DLOG_SCALE_AUTO,
				    /* units    */ DCV::DLOG_UNIT_VOLT,
				    /* comment  */ comment1,
				    /* digits   */ 3);
	       
	    }//pinItr
	    test_id_increment_value++;
	 }
      }
   }
   return DCVAPI::DIAGSTATUS_FAIL;	// Added to avoid compiler error.  Actural pass/fail is not handled via return value.
   // The dispatcher calls TaskCleanup(iPins) right after this
}

//******************************************************************************
// MeasureChkCompLevels()
//   Tests one Comparator Voltage (CV) test point
//  
// Notes:
// - Derived from MeasureLevels(), below.  Added VOH search.
//******************************************************************************

static bool MeasureChkCompLevels(
	const utl_IPinML&         iPins,
	double                    voltage,
	double                    lo_tolerance,
	double                    hi_tolerance,
	unsigned int              testIndex)
{
   bool      	status = true; // true = success
   bool      	simMode =  UTL_SYSTEMDIAG::IsSimulationMode();
   char      	comment1[128];
   double	low_Limit = -1.0;
   double	high_Limit = 1.0;
   double 	comp;   // input voltage charaterization parameter
   double 	Comp_high_pt;   // input voltage charaterization parameter
   double 	Comp_Low_pt;
   int 	 	Comp_num_pts;
   double 	exp = 0.0;
   double 	specLo = 0.0;
   double 	specHi = 0.0;
   double 	tight_specLo = 0.0;
   double 	tight_specHi = 0.0;
   double 	Tight_range_Lo = 0.0;
   double       Tight_range_Hi = 0.0;
   UTL::FloatM simResult(2.0);
   FloatM1D results(iPins.GetNumPins());


   DiagSupportLib::GetCharParameter("CV", comp);
   DiagSupportLib::GetCharParameter("Comp_high_pt",Comp_high_pt);
   DiagSupportLib::GetCharParameter("Comp_Low_pt", Comp_Low_pt);
   DiagSupportLib::GetCharParameter("Comp_num_pts", Comp_num_pts);
   
   DiagSupportLib::GetTaskLimits("TightCompLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
   DiagSupportLib::GetTaskLimits("WideCompLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);
   
   DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
   DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);
   
   size_t numPins(iPins.GetNumPins());
   if (numPins == 0) {
      std::cout
	 << "Error in MeasureChkCompLevels() - no pins to be tested"
	 << std::endl;
      return false;
   }

	// calculate limits
	if (( voltage<= Tight_range_Hi) && (voltage >= Tight_range_Lo))
	{
		high_Limit = voltage + tight_specHi;
		low_Limit =  voltage + tight_specLo;
	
	} 
	else 
	{
		high_Limit = voltage + specHi;
		low_Limit =  voltage + specLo;
	}

	VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));

	FloatS1D srch_results;
	// Search between the loosest limits, for speed
	bool srch_ok = MPT_ComparatorSearch(iPins, voltage + specLo, voltage + specHi, srch_results);
	if (simMode) {
		srch_results = voltage;
		srch_ok = true;
	}
	status &= srch_ok;

	snprintf(comment1, sizeof(comment1), "Testpoint %g V", voltage);
	status &= UnisonDlog::DLog(
		/* testID    */ 10000 * testIndex + 2000,
		/* iPins     */ iPins,
		/* value     */ srch_results,
		/* expected  */ voltage,
		/* loLimit   */ low_Limit,
		/* hiLimit   */ high_Limit,
		/* scale     */ DLOG_SCALE_AUTO,
		/* baseUnit  */ DLOG_UNIT_VOLT,
		/* comment   */ comment1,
		/* digits    */ 3);

#if 1
	VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
#endif /* 0 */
	return status;

} // end MeasureChkCompLevels()






/*********************************************************************************
********************************************************************************
********************************************************************************/

/*******************************************************************************
Method :  	 LTXC::DCVAPI::DiagStatus MPT_ComparatorChk::Execute(iPins)
Description: Execute method for measurement of CV
*******************************************************************************/

LTXC::DCVAPI::DiagStatus MPT_ComparatorChk::Execute(const utl_IPinML& iPins)
{
	bool status(true);
	double lo_tolerance(-0.5);
	double hi_tolerance(+0.5);
//	double 		lowrange = -16.0;
//	double 		highrange = 16.0; 

	int wrData = 2;  // bi-directional pin configuration
 	set_pinConfiguration(iPins,wrData);
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	levelsUtil->ComparatorEnable(iPins);
	GenericDlog::useRegistry(MPT_ck_Registry);
	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// DiagSupportLib::GetCharParameter("CV", voh);
	// DiagSupportLib::GetTaskLimits("CVLimit", exp, lo_tolerance, hi_tolerance, 0.0,0.0, 0.0);

	unsigned int numPoints = 3;
	for (unsigned int idx = 0; idx < numPoints; ++idx)
	{
		double voh = 0.5 + (idx * 1.0);

		levelsUtil->SetDriverLevels(iPins, MPTLevelsUtil::VIH, voh);

		status &= MeasureChkCompLevels(
			/* const utl_IPinML&         iPins        */ iPins,
			/* double                    voltage      */ voh,
			/* double                    lo_tolerance */ lo_tolerance,
			/* double                    hi_tolerance */ hi_tolerance,
			/* unsigned int              testIndex    */ idx);
	}

	return  DCVAPI::DIAGSTATUS_FAIL;	// Added to avoid compiler error.  Actural pass/fail is not handled via return value.
	// Cleanup and disconnect
	// The dispatcher calls TaskCleanup(iPins) right after this
}


void MPT_ComparatorChk::TaskSetup(const utl_IPinML& iPins)
{
	
}
MPT_ComparatorChk :: MPT_ComparatorChk()
{
		
}
MPT_ComparatorChk ::~MPT_ComparatorChk()
{	
	
}
void MPT_ComparatorChk::TaskCleanup(const utl_IPinML& iPins)
{
	PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}


void MPT_LevelsVIHChk::TaskSetup(const utl_IPinML& iPins)
{
	
}
void MPT_LevelsVIHChk::TaskCleanup(const utl_IPinML& iPins)
{
	PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}
MPT_LevelsVIHChk :: MPT_LevelsVIHChk()
{
		
}
MPT_LevelsVIHChk ::~MPT_LevelsVIHChk()
{	
	
}


void MPT_LevelsVILChk::TaskSetup(const utl_IPinML& iPins)
{
}
void MPT_LevelsVILChk::TaskCleanup(const utl_IPinML& iPins)
{	
	PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);	
}
MPT_LevelsVILChk :: MPT_LevelsVILChk()
{
	
}

MPT_LevelsVILChk :: ~MPT_LevelsVILChk()
{
	
}


void MPT_LevelsVTTChk::TaskSetup(const utl_IPinML& iPins)
{
	
}
void MPT_LevelsVTTChk::TaskCleanup(const utl_IPinML& iPins)
{
	PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);		
}
MPT_LevelsVTTChk :: MPT_LevelsVTTChk()
{
		
}
MPT_LevelsVTTChk :: ~MPT_LevelsVTTChk()
{	
	
}


void MPT_LevelsANINChk::TaskSetup(const utl_IPinML& iPins)
{
	
}
void MPT_LevelsANINChk::TaskCleanup(const utl_IPinML& iPins)
{
   DisconnectAnalogInToCalBus(iPins, dcvUtil);
   UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
   dvrMgr->GetDriver("mp1_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
}
MPT_LevelsANINChk :: MPT_LevelsANINChk()
{
	
}
MPT_LevelsANINChk :: ~MPT_LevelsANINChk()
{
	
}

/*******************************************************************************
Method :  	 bool MeasureLevels(const utl_IPinML& iPins,DCV::GenericDlog *dlog,
				TornadoDcvUtil *dcvUtil,MPTLevelsUtil  *levelsUtil,AdcTransferBase 
				*pAdcXbase,char * comment1,double specLo,double specHi,double tight_specLo,
				double tight_specHi,double Tight_range_Lo,double Tight_range_Hi,double voltage)

Description: Common metnod for measurement and datalogging of Levels depending on
						 the input parameters.
*******************************************************************************/
bool MeasureLevels(const utl_IPinML& iPins,DCV::GenericDlog *dlog,
				TornadoDcvUtil *dcvUtil,MPTLevelsUtil  *levelsUtil,AdcTransferBase 
				*pAdcXbase,char * comment1,double specLo,double specHi,double tight_specLo,
				double tight_specHi,double Tight_range_Lo,double Tight_range_Hi,
		   double voltage,int increment_value, MPTLevelsUtil::LevelType levelType)
{
	int     	test_id  = 0;   // test id	
	int 			slot;
	int 			chan;
	double 		measVolts = 0.0;
	double 		high_Limit;
	double		low_Limit;
	bool 			status;
	double    expect = 2.0;
	int numSamples = 100;
	bool simMode = 	UTL_SYSTEMDIAG::IsSimulationMode();

	UTL::FloatM simResult(expect);
	FloatM1D results(iPins.GetNumPins());
	
	// calculate limits
	if (( voltage<= Tight_range_Hi) && (voltage >= Tight_range_Lo))
			{
				high_Limit = voltage + tight_specHi;
	    	low_Limit =  voltage + tight_specLo;
			}
			else
			{
					high_Limit = voltage + specHi;
	    		low_Limit =  voltage + specLo;
				}

	// force voltage level with driver and measure with ppmu and log
	//iterate through each cage
	
	status = levelsUtil->SetDriverLevels(iPins,levelType,voltage);
	VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_TO_DUT, VI_MODE_VM);
	VI.InitializeMeasure(UTL_GetPinMLFromPgid(iPins.GetPgid()));
 	VI.StartMeasure(
			 UTL_GetPinMLFromPgid(iPins.GetPgid()), //PinML
			 VI_MEASURE_V,
			 VI_MEASURE_AVERAGE,
			 MAX_VFORCE_RANGE, // voltage force range
			 numSamples, //number of samples averaged
			  0.1); //delay
	VI.ReadMeasureAverage(UTL_GetPinMLFromPgid(iPins.GetPgid()) , results, simResult);

		utl_IPinMLIter pinItr;
		for(pinItr = iPins.Begin();!pinItr.End();++pinItr)
		{
			slot = (*pinItr).GetBoardSlot();
			chan = (*pinItr).GetBoardChannel();
			utl_IRFloatM1DIter valueItr(results,pinItr);
			measVolts = *valueItr;
			if(simMode) measVolts = voltage;

					status &= dlog->DLog(
				/* testID   */ test_id+increment_value,
				/* slot     */ slot,
				/* chan     */ chan,
				/* value    */ measVolts,
				/* expected */ voltage,
				/* loLim    */ low_Limit,
				/* hiLim    */ high_Limit,
				/* scaling  */ DCV::DLOG_SCALE_NONE,
				/* units    */ DCV::DLOG_UNIT_VOLT,
				/* comment  */ comment1,
				/* digits   */ 3);

		//	dlog->DLog(test_id + increment_value,comment1, measVolts,low_Limit,high_Limit, U_V,NULL,slot,chan);
		}
	VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
	

	return status;	
}


//*********************************************************************************
bool MPT_LevelsANINChk :: DisconnectAnalogInToCalBus(const utl_IPinML& iPins, TornadoDcvUtil *dcvUtil)
{
   return ConnectAnalogInToCalBus(iPins, dcvUtil, false);

}
//*******************************************************************************
bool MPT_LevelsANINChk :: ConnectAnalogInToCalBus(const utl_IPinML& iPins, TornadoDcvUtil *dcvUtil, bool connect)
{
   unsigned int data;

   if(connect){
      dcvUtil->connectPpmutoCalBus(iPins, TornadoDcvUtil::PPMU_CONNECT);
   }else{
      dcvUtil->connectPpmutoCalBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT);
      dcvUtil->resetAdcInput(iPins);
   }
   //   TIME.Wait(15e-3);   
   // Iterate through each board represented in the pin list.
   // Translate utl_IPinML to Core::Resource
   Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
   
   // Define HWContext and register once, before writing to registers.
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());
   //   TIME.Wait(15e-3);   
   
   // Loop through all selected boards.
   // This iterator selects one pin per board from the pin
   // (resource) list.  That's appropriate, because the cal resistors, and the
   // cal bus relays, are per-board resources.
   for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
      // Push resource into the hardware context for access.
      Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
      reg.setResource(hwc.getResource());
      //      TIME.Wait(15e-3);   
     
      if(connect){
	 data = LTXC::PHX_MP1::SEG1::PAT::CAL_LOAD_CTL_CON_D_CAL_WE | 
	    LTXC::PHX_MP1::SEG1::PAT::CAL_LOAD_CTL_CON_D_CAL ;
      }else{//disconnect
	 data = LTXC::PHX_MP1::SEG1::PAT::CAL_LOAD_CTL_CON_D_CAL_WE;
      }
      
      //      TIME.Wait(15e-3);   
      reg.write(CAL_LOAD_CTL, data);
   }
   return(status);
}

//CalculateStepsBuffer(double high_test_pt,double Low_test_pt,int number_test_pts,double *test_Buffer);
/*************************************************************************************
Method      : void set_pinConfiguration(int wrData)

Description :  set the pin direction in register DUT_PIN_CFG
*******************************************************************************/
/*
void set_pinConfiguration(const utl_IPinML& pins,int wrData)
{
	int regAddr = DUT_PIN_CFG;

	// Translate utl_IPinML to Core::Resource
	Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// The INT_EF / ES switches are one per pin.  No pin list filtering is
	// necessary.

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());
		reg.write(regAddr, wrData);
  }
	
}
*/

