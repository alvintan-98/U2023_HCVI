
/*************************************************************************
* (c) Copyright 2012-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_VrfLevels.cpp
//
// Purpose:
//
// History:
//          11/25/2012 Ravi Mirakhur  Rev. 1.0  Created
//          06/02/2016 Glenn Schuman  Rev. 1.1  Fix SPR 162627
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "MPT_Verify_TestID_Registry.h"
#include "MPT_VrfLevels.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "../common/MptPpmuTestSupport.h"
#include "include/user/UnisonDiag.h"
#include "UnisonDlog.h"
#include "../common/MPT_ComparatorSearch.h"

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace LTXC::PHX_MP1::SEG0::CPIN;

namespace DCV {
  const double COMPARATOR_SEARCH_LIMIT_LO (-100.0);
  const double COMPARATOR_SEARCH_LIMIT_HI (100.0);
};

// Print debug info
//------------------------------------------------------------------------
#define DIAG_DEBUG(level, x, y)                                 \
do {                                                            \
    if (level <= verbose) {                                     \
        cout << left << setw(30) << (x) << ": " << (y) << endl; \
    }                                                           \
} while(false)


/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************/

/*******************************************************************************
Method 				:	LTXC::DCVAPI::DiagStatus MPT_LevelsVIHVrf::Execute(const utl_IPinML&
								iPins)
Description		: Execute method for VIH measurement

*******************************************************************************/

LTXC::DCVAPI::DiagStatus MPT_LevelsVIHVrf::Execute(const utl_IPinML& iPins)
{
	char 			comment1[128];
	double 		vih;
	double 		VIH_high_pt;   // input voltage charaterization parameter
	double 		VIH_Low_pt;
	int 	 		VIH_num_pts;
	double		step_size = 0.0;
	int 			testPoint = 0;
	double 		exp = 0.0;
	double 		specLo = 0.0;
	double 		specHi = 0.0;
	double 		tight_specLo = 0.0;
	double 		tight_specHi = 0.0;
	double 		Tight_range_Lo = 0.0;
	double    Tight_range_Hi = 0.0;
 	int 	    testIndex = 0;

	int wrData = 2;  // bi-directional pin configuration
	DisconnectPmu(iPins);
  status &= dcvUtil->init(iPins);

	AdcTransferBase *pAdcbase;
	std::vector<double> expectedValues1D; // vector of expected values
	DiagSupportLib::GetCharParameter("VIH_high_pt",VIH_high_pt);
	DiagSupportLib::GetCharParameter("VIH_Low_pt", VIH_Low_pt);
	DiagSupportLib::GetCharParameter("VIH_num_pts", VIH_num_pts);

	DiagSupportLib::GetTaskLimits("TightVIHLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
	DiagSupportLib::GetTaskLimits("WideVIHLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);

	DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
	DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);

	// Log test title
	dlog->useRegistry(MPT_vrf_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
	set_pinConfiguration(iPins,wrData);
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	 DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	//double    test_pt[VIH_num_pts];  // array containing the test points

	if (VIH_num_pts > 2)
	{
		step_size = ((VIH_high_pt) - (VIH_Low_pt)) / (VIH_num_pts - 1);
	}
  else step_size   = 0;

	expectedValues1D.push_back(double(VIH_Low_pt)); //add an element

	//test_pt[0] = VIH_Low_pt;

	if ((VIH_num_pts) > 2)
	{
 		for (testPoint = 1; testPoint < VIH_num_pts-1; testPoint++)
		{
				//test_pt[testPoint] = (double(VIH_Low_pt + step_size * testPoint)); //add an element

				expectedValues1D.push_back(double(VIH_Low_pt + step_size * testPoint)); //add an element
		}
					expectedValues1D.push_back(double(VIH_high_pt)); //add an element
					//test_pt[VIH_num_pts-1] = VIH_high_pt ; // put in the highest test point in
	                                        //the buffer
	}
	for (testPoint = 0; testPoint < VIH_num_pts; testPoint++)
 	{
		vih = expectedValues1D[testPoint];
		snprintf(comment1, sizeof(comment1), "Verify VIH Level for : %f volts measured value",vih);
		status = MeasureVrfLevels(iPins,dlog,dcvUtil,levelsUtil,comment1,MPTLevelsUtil::VIH,pAdcbase, vih,expectedValues1D,specLo,specHi,tight_specLo,tight_specHi,Tight_range_Lo,Tight_range_Hi,testIndex);
		testIndex++;
 	}



	// Cleanup and disconnect
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	 DisconnectPmu(iPins);
   status &= dcvUtil->init(iPins);



	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
/*******************************************************************************
Method 				:	LTXC::DCVAPI::DiagStatus MPT_LevelsVILVrf::Execute(const utl_IPinML&
								iPins)
Description		: Execute method for VIL measurement

*******************************************************************************/

LTXC::DCVAPI::DiagStatus MPT_LevelsVILVrf::Execute(const utl_IPinML& iPins)
{
	char 			comment1[128];
	double 		vil;
	double 		VIL_high_pt;   // input voltage charaterization parameter
	double 		VIL_Low_pt;
	int 	 		VIL_num_pts;
	double		step_size = 0.0;
	int 			testPoint = 0;
	double 		exp = 0.0;
	double 		specLo = 0.0;
	double 		specHi = 0.0;
	double 		tight_specLo = 0.0;
	double 		tight_specHi = 0.0;
	double 		Tight_range_Lo = 0.0;
	double    Tight_range_Hi = 0.0;
 	int 	    testIndex = 0;
 	DisconnectPmu(iPins);
  status &= dcvUtil->init(iPins);

	int wrData = 2;  // bi-directional pin configuration

		// Log test title
	dlog->useRegistry(MPT_vrf_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	AdcTransferBase *pAdcbase;
	std::vector<double> expectedValues1D; // vector of expected values
	DiagSupportLib::GetCharParameter("VIL_high_pt",VIL_high_pt);
	DiagSupportLib::GetCharParameter("VIL_Low_pt", VIL_Low_pt);
	DiagSupportLib::GetCharParameter("VIL_num_pts", VIL_num_pts);

	DiagSupportLib::GetTaskLimits("TightVILLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
	DiagSupportLib::GetTaskLimits("WideVILLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);

	DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
	DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);

	set_pinConfiguration(iPins,wrData);
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	 DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);
	 DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	//double    test_pt[VIL_num_pts];  // array containing the test points

	if (VIL_num_pts > 2)
	{
		step_size = ((VIL_high_pt) - (VIL_Low_pt)) / (VIL_num_pts - 1);
	}
  else step_size   = 0;

	expectedValues1D.push_back(double(VIL_Low_pt)); //add an element

	//test_pt[0] = VIL_Low_pt;

	if ((VIL_num_pts) > 2)
	{
 		for (testPoint = 1; testPoint < VIL_num_pts-1; testPoint++)
		{
				//test_pt[testPoint] = (double(VIL_Low_pt + step_size * testPoint)); //add an element

				expectedValues1D.push_back(double(VIL_Low_pt + step_size * testPoint)); //add an element
		}
					expectedValues1D.push_back(double(VIL_high_pt)); //add an element
					//test_pt[VIL_num_pts-1] = VIL_high_pt ; // put in the highest test point in
	                                        //the buffer
	}
	for (testPoint = 0; testPoint < VIL_num_pts; testPoint++)
 	{
		vil = expectedValues1D[testPoint];
		snprintf(comment1, sizeof(comment1), "Verify VIL Level for : %f volts measured value",vil);
		status = MeasureVrfLevels(iPins,dlog,dcvUtil,levelsUtil,comment1,MPTLevelsUtil::VIL,pAdcbase, vil,expectedValues1D,specLo,specHi,tight_specLo,tight_specHi,Tight_range_Lo,Tight_range_Hi,testIndex);
		testIndex++;
 	}





	// Cleanup and disconnect
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	 DisconnectPmu(iPins);
   status &= dcvUtil->init(iPins);

	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
/*******************************************************************************
Method 				:	LTXC::DCVAPI::DiagStatus MPT_LevelsVTTVrf::Execute(const
								utl_IPinML& iPins)

Description		: This method is execute method VTT

*******************************************************************************/

LTXC::DCVAPI::DiagStatus MPT_LevelsVTTVrf::Execute(const utl_IPinML& iPins)
{
		char 			comment1[128];
	double 		vtt;
	double 		VTT_high_pt;   // input voltage charaterization parameter
	double 		VTT_Low_pt;
	int 	 		VTT_num_pts;
	double		step_size = 0.0;
	int 			testPoint = 0;
	double 		exp = 0.0;
	double 		specLo = 0.0;
	double 		specHi = 0.0;
	double 		tight_specLo = 0.0;
	double 		tight_specHi = 0.0;
	double 		Tight_range_Lo = 0.0;
	double    Tight_range_Hi = 0.0;
 	int 	    testIndex = 0;

	int wrData = 1;  // bi-directional pin configuration
 	DisconnectPmu(iPins);
  status &= dcvUtil->init(iPins);

		// Log test title
	dlog->useRegistry(MPT_vrf_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	AdcTransferBase *pAdcbase;
	std::vector<double> expectedValues1D; // vector of expected values
	DiagSupportLib::GetCharParameter("VTT_high_pt",VTT_high_pt);
	DiagSupportLib::GetCharParameter("VTT_Low_pt", VTT_Low_pt);
	DiagSupportLib::GetCharParameter("VTT_num_pts", VTT_num_pts);

	DiagSupportLib::GetTaskLimits("TightVTTLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
	DiagSupportLib::GetTaskLimits("WideVTTLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);

	DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
	DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);

	// Log test title
	set_pinConfiguration(iPins,wrData);
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);  //SPR 157939 - Force toggle to VTT
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	// DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
	//double    test_pt[VTT_num_pts];  // array containing the test points

	if (VTT_num_pts > 2)
	{
		step_size = ((VTT_high_pt) - (VTT_Low_pt)) / (VTT_num_pts - 1);
	}
  else step_size   = 0;

	expectedValues1D.push_back(double(VTT_Low_pt)); //add an element

	//test_pt[0] = VTT_Low_pt;

	if ((VTT_num_pts) > 2)
	{
 		for (testPoint = 1; testPoint < VTT_num_pts-1; testPoint++)
		{
				//test_pt[testPoint] = (double(VTT_Low_pt + step_size * testPoint)); //add an element

				expectedValues1D.push_back(double(VTT_Low_pt + step_size * testPoint)); //add an element
		}
					expectedValues1D.push_back(double(VTT_high_pt)); //add an element
					//test_pt[VTT_num_pts-1] = VTT_high_pt ; // put in the highest test point in
	                                        //the buffer
	}
	for (testPoint = 0; testPoint < VTT_num_pts; testPoint++)
 	{
		vtt = expectedValues1D[testPoint];
		snprintf(comment1, sizeof(comment1), "Verify VTT Level for : %f volts measured value",vtt);
		status = MeasureVrfLevels(iPins,dlog,dcvUtil,levelsUtil,comment1,MPTLevelsUtil::VTT,pAdcbase, vtt,expectedValues1D,specLo,specHi,tight_specLo,tight_specHi,Tight_range_Lo,Tight_range_Hi,testIndex);
		testIndex++;
 	}

	// Cleanup and disconnect
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	 DisconnectPmu(iPins);
   status &= dcvUtil->init(iPins);

	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
/*******************************************************************************
Method 				:	LTXC::DCVAPI::DiagStatus MPT_LevelsANINVrf::Execute(const
								utl_IPinML& iPins)

Description		: Execute method for AN_IN measurement

*******************************************************************************/

LTXC::DCVAPI::DiagStatus MPT_LevelsANINVrf::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(MPT_vrf_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
	status = MeasureANINLevels(iPins);   // pass the full pin list

	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
/*******************************************************************************
Method 				:	LTXC::DCVAPI::DiagStatus MPT_LevelsCVVrf::Execute(const
								utl_IPinML& iPins)

Description		: Execute method for CV measurement

*******************************************************************************/
static bool MeasureVrfCVLevels(
	const utl_IPinML&         iPins,
	double                    voltage,
	TornadoDcvUtil 						*dcvUtil,
	double                    tight_specLo,
	double                    tight_specHi,
	double                    specLo,
	double                    specHi,
	double                    pctPrgValueLo,
	double                    pctPrgValueHi,
	double 									  Tight_range_Lo,
	double 										Tight_range_Hi,
	unsigned int              testIndex
)
{
	bool      status = true; // true = success
	bool      simMode =  UTL_SYSTEMDIAG::IsSimulationMode();
	char      comment1[128];
	double    low_Limit = -1.0;
	double    high_Limit = 1.0;
	double    expect(0.0);

	UTL::FloatM simResult(2.0);
	FloatM1D results(iPins.GetNumPins());
	FloatM1D result;
	UTL::FloatM FLM_testPt(expect);
	size_t numPins(iPins.GetNumPins());
	//double measureArray[iPins.GetNumPins()];

	if (numPins == 0) {
		std::cout
			<< "Error in MeasureChkCompLevels() - no pins to be tested"
			<< std::endl;
		return false;
	}

	//connect ppmu to cal bus
	dcvUtil->connectPpmutoCalBus(iPins, TornadoDcvUtil::PPMU_CONNECT);
	dcvUtil->connectPpmuInternaltoPpmuBus(iPins, TornadoDcvUtil::PPMU_CONNECT_INT_EF);
	VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_TO_DUT, VI_MODE_LOCAL);
	VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_ON);
	VI.MeasureVAverage(UTL_GetPinMLFromPgid(iPins.GetPgid()), result, FLM_testPt);
	utl_IPinMLIter pinItr;
	utl_IRFloatM1DIter valueItr(result, pinItr);
	int count = 0;
	/*for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr)
	{
		measureArray[count++] = *valueItr;
	}*/

	// calculate limits
	double pctPrgValue(fabs(voltage) / 100.0);  /* percent of programmed value */
	pctPrgValueLo *= pctPrgValue;
	pctPrgValueHi *= pctPrgValue;
	if (( voltage<= Tight_range_Hi) && (voltage >= Tight_range_Lo))
	{
		high_Limit = voltage + pctPrgValueHi + tight_specHi;
		low_Limit =  voltage + pctPrgValueLo + tight_specLo;
	}
	else
	{
		high_Limit = voltage + pctPrgValueHi + specHi;
		low_Limit =  voltage + pctPrgValueLo + specLo;
	}

	VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
	FloatS1D srch_results;
	// Search between the loosest limits, for speed
	bool srch_ok = MPT_ComparatorSearch(iPins, voltage + COMPARATOR_SEARCH_LIMIT_LO, voltage + COMPARATOR_SEARCH_LIMIT_HI, srch_results);
	if (simMode) {
		srch_results = voltage;
		srch_ok = true;
	}
	status &= srch_ok;

	snprintf(comment1, sizeof(comment1), "Testpoint %f", voltage);
	status &= UnisonDlog::DLog(
		/* testID    */ 10000 * testIndex + 2000,
		/* iPins     */ iPins,
		/* value     */ srch_results,
		/* expected  */ voltage,// expectedValues1D,//voltage,
		/* loLimit   */ low_Limit,
		/* hiLimit   */ high_Limit,
		/* scale     */ DLOG_SCALE_AUTO,
		/* baseUnit  */ DLOG_UNIT_VOLT,
		/* comment   */ comment1,
		/* digits    */ 3);

	VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
	VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_OFF_LOZ);
	VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
	dcvUtil->connectPpmutoCalBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT);
	dcvUtil->connectPpmuInternaltoPpmuBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT_INT_EF);

	return status;

} // end MeasureVrfCompLevels()



/*******************************************************************************
Method :  	 LTXC::DCVAPI::DiagStatus MPT_ComparatorChk::Execute(iPins)
Description: Execute method for measurement of CV
*******************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_LevelsCVVrf::Execute(const utl_IPinML& iPins)
{
	bool 			status(true);
	int 			wrData = 2;  // bi-directional pin configuration
	double 		test_point_Buffer[10];
	double 		voh;
	double 		Comp_high_pt;
	double 		Comp_Low_pt;
	int		 		Comp_num_pts;
	double 		tight_specHi;
	double 		tight_specLo;
	double		specLo;
	double		specHi;
	double 		Tight_range_Lo;
	double		Tight_range_Hi;
	double 		exp = 0.0;
	double		pctPrgValueLo;
	double		pctPrgValueHi;

	set_pinConfiguration(iPins,wrData);

	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
	DisconnectPmu(iPins);
  status &= dcvUtil->init(iPins);


	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	GenericDlog::useRegistry(MPT_vrf_Registry);
	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
  DiagSupportLib::GetCharParameter("Comp_high_pt",Comp_high_pt);
  DiagSupportLib::GetCharParameter("Comp_Low_pt", Comp_Low_pt);
  DiagSupportLib::GetCharParameter("Comp_num_pts", Comp_num_pts);
	DiagSupportLib::GetTaskLimits("TightCompLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
	DiagSupportLib::GetTaskLimits("WideCompLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("PctPrgValue", exp, pctPrgValueLo, pctPrgValueHi, 0.0, 0.0, 0.0); /* percent of programmed value */
	DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
	DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);

	CalculateStepsBuffer(Comp_high_pt,Comp_Low_pt,Comp_num_pts,test_point_Buffer);
	for (unsigned int testPoint = 0; testPoint < Comp_num_pts; testPoint++)
 	{
		//expectedValues1D.push_back(test_point_Buffer[testPoint]);
		voh = test_point_Buffer[testPoint];
		levelsUtil->SetDriverLevels(iPins, MPTLevelsUtil::VIH, voh);

		status &= MeasureVrfCVLevels(
			/* const utl_IPinML&         iPins        */ iPins,
			/* double                    voltage      */ voh,
			/*TornadoDcvUtil *dcvUtil                 */ dcvUtil,
			/* double                    lo_tolerance */ tight_specLo,
			/* double                    hi_tolerance */ tight_specHi,
			                                             specLo,
			                                             specHi,
			                                             pctPrgValueLo,
			                                             pctPrgValueHi,
			/* double                    Tight_range_Lo*/ Tight_range_Lo,
			/* double                    Tight_range_Hi*/ Tight_range_Hi,
			/* unsigned int              testIndex    */ testPoint);
	}

	// Cleanup and disconnect
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	status &= dcvUtil->connectCalBusToBackplane(iPins, TornadoDcvUtil::CAL_BUS_DISCONNECT);
  status &= dcvUtil->connectPpmutoCalBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT);
  status &= dcvUtil->connectCalBusToBackplane(iPins, TornadoDcvUtil::CAL_BUS_DISCONNECT);

	DisconnectPmu(iPins);
  status &= dcvUtil->init(iPins);
	 DisconnectPmu(iPins);
   status &= dcvUtil->init(iPins);

  return DCVAPI::DIAGSTATUS_FAIL;	// Return 0 to satisfy compiler, not used for pass/fail status


}


//setup
void MPT_LevelsVIHVrf::TaskSetup(const utl_IPinML& iPins)
{

}
//cleanup
void MPT_LevelsVIHVrf::TaskCleanup(const utl_IPinML& iPins)
{



}
// constructor
MPT_LevelsVIHVrf :: MPT_LevelsVIHVrf()
{


}
//virtual destructor
MPT_LevelsVIHVrf ::~MPT_LevelsVIHVrf()
{


}

/*******************************************************************************
Method 				:	bool MPT_LevelsVIHVrf :: MeasureVIHLevels(const utl_IPinML& Pins)

Description		: Helper method for VIH measurement

*******************************************************************************/

//setup
void MPT_LevelsVILVrf::TaskSetup(const utl_IPinML& iPins)
{

}
//cleanup
void MPT_LevelsVILVrf::TaskCleanup(const utl_IPinML& iPins)
{



}
// constructor
MPT_LevelsVILVrf :: MPT_LevelsVILVrf()
{


}
//virtual destructor
MPT_LevelsVILVrf ::~MPT_LevelsVILVrf()
{


}

/*******************************************************************************
Method 				:	bool MPT_LevelsVTTVrf:: MeasureVTTLevels(const utl_IPinML& Pins)
Description		: This method is a helper method for VTT measurement
*******************************************************************************/


void MPT_LevelsVTTVrf::TaskSetup(const utl_IPinML& iPins)
{


}
void MPT_LevelsVTTVrf::TaskCleanup(const utl_IPinML& iPins)
{

}
MPT_LevelsVTTVrf :: MPT_LevelsVTTVrf()
{


}
MPT_LevelsVTTVrf :: ~MPT_LevelsVTTVrf()
{


}
/*******************************************************************************
Method 				:	bool MPT_LevelsANINVrf :: MeasureANINLevels(const utl_IPinML&
									Pins)
Description		: This method is a helper method for measurement of Analog In
								voltage
*******************************************************************************/

bool MPT_LevelsANINVrf :: MeasureANINLevels(const utl_IPinML& iPins)
{
   char 			comment1[128];
   double 		ANIN_high_pt;   // input voltage charaterization parameter
   double 		ANIN_Low_pt;
   int 	 		ANIN_num_pts;
   int 			testPoint = 0;
   double 		exp = 0.0;
   double 		specLo = 0.0;
   double 		specHi = 0.0;
   double 		tight_specLo = 0.0;
   double 		tight_specHi = 0.0;
   double 		Tight_range_Lo = 0.0;
   double    Tight_range_Hi = 0.0;
   double 		test_point_Buffer[10];

   double 		low_Limit = -1.0;
   double 		high_Limit = 1.0;
   double 		simVal = 0.5;
   int 			NumSamples = 1024;
   char 			dlogMsg[80];
   int 			test_id  = 0;   // test id
   int 			slot(0);
   int 			chan(0);
   int 	 		test_id_increment_value = 0;
   double 		measVolts =  0.0;
   bool 			status = false;
   double 		voltage = 0.0;
   bool simMode = 	UTL_SYSTEMDIAG::IsSimulationMode();
   PpmuDriverControl ppmuDriveControl;

   DisconnectPmu(iPins);
   status &= dcvUtil->init(iPins);

   FloatS1D results(iPins.GetNumPins());
   FloatS1D simResults( iPins.GetNumPins(),simVal);

   DiagSupportLib::GetCharParameter("ANIN_high_pt",ANIN_high_pt);
   DiagSupportLib::GetCharParameter("ANIN_Low_pt", ANIN_Low_pt);
   DiagSupportLib::GetCharParameter("ANIN_num_pts", ANIN_num_pts);
   DiagSupportLib::GetTaskLimits("TightANINLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
   DiagSupportLib::GetTaskLimits("WideANINLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);
   DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
   DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);

   CalculateStepsBuffer(ANIN_high_pt,ANIN_Low_pt,ANIN_num_pts,test_point_Buffer);
   ConnectAnalogInToCalBus(iPins,dcvUtil);
   if (iPins.GetNumPins() > 0)
   {
      PinGroupFilter filtOnePinPerSlotGrp(iPins, MPT_MAX_PINS_PER_SLOT);
      utl_IPinML onePinPerSlot(filtOnePinPerSlotGrp.PinMLGroup());

      for (testPoint = 0; testPoint < ANIN_num_pts; ++testPoint)
      {
         voltage = test_point_Buffer[testPoint];
         snprintf(comment1, sizeof(comment1), "Verify TCAL Level tesPoint: %f measured value",voltage);
         status = levelsUtil->SetDriverLevels(iPins,MPTLevelsUtil::AN_IN,voltage);

         dcvUtil->readADCVoltageMeasure(onePinPerSlot, NumSamples,results,simResults );
         if (results.GetSize()== 0)
         {
            snprintf(dlogMsg, sizeof(dlogMsg), "No Data from ADC" );
            DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
            dlog->DLogFailMessage(slot, chan, test_id + 12, "ADC transfer  ","Failed to get Calibration ADC Data.");
         }
         else
         {
            // earlier needed to measure only one channel , in this case channel 0 but now
            // all channels according to George W
            utl_IPinMLIter pinItr;
            utl_IRFloatM1DIter valueItr(results,pinItr);
            for(pinItr = onePinPerSlot.Begin();!pinItr.End();++pinItr)
            {
               slot = (*pinItr).GetBoardSlot();
               chan = (*pinItr).GetBoardChannel();
               measVolts = *valueItr;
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

               if(simMode) measVolts = voltage;

               status = dlog->DLog(
                  /* testID   */ test_id+test_id_increment_value,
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

               // dlog->DLog(test_id + test_id_increment_value,comment1, measVolts, low_Limit ,high_Limit, U_V,NULL,slot,chan);
            }
         }
	 test_id_increment_value++;
      }
   }
   // Log test title
   // Cleanup and disconnect
   PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
   DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
   DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
   DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
   DisconnectPmu(iPins);
   status &= dcvUtil->init(iPins);
   ppmuDriveControl.Disconnect(iPins);
   dcvUtil->connectPpmuInternaltoPpmuBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT_INT_EF_AND_ES);
   dcvUtil->connectPpmuBustoPeCalBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT_EF_AND_ES);//1 per PEIC
   dcvUtil->connectCalBusToBackplane(iPins,TornadoDcvUtil::CAL_BUS_DISCONNECT );
   dcvUtil->connectResistorToCalBus(iPins, TornadoDcvUtil::CAL_RESISTOR_DISCONNECT,TornadoDcvUtil::RESISTOR_LOW_DEFAULT);

   DisConnectAnalogInToCalBus(iPins,dcvUtil);
   return status;// ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

/*******************************************************************************
Method 				:	bool MPT_LevelsANINVrf :: SaveDataToFile(int slot,int channel,
								double value)
Description		: This method saves the calibration data to a file to be used
								later
*******************************************************************************/

// setup
void MPT_LevelsANINVrf::TaskSetup(const utl_IPinML& iPins)
{


}
//cleanup
void MPT_LevelsANINVrf::TaskCleanup(const utl_IPinML& iPins)
{
   DisConnectAnalogInToCalBus(iPins,dcvUtil);
}
//constructor
MPT_LevelsANINVrf :: MPT_LevelsANINVrf()
{

}
//virtual; destructor
MPT_LevelsANINVrf :: ~MPT_LevelsANINVrf()
{
}

/*******************************************************************************
Method 				:	bool MPT_LevelsCVVrf :: SaveDataToFile(int slot,int channel,
								double value)
Description		: This method saves the calibration data to a file
*******************************************************************************/

//setup
void MPT_LevelsCVVrf::TaskSetup(const utl_IPinML& iPins)
{


}
//cleanup
void MPT_LevelsCVVrf::TaskCleanup(const utl_IPinML& iPins)
{

}
//constructor
MPT_LevelsCVVrf :: MPT_LevelsCVVrf()
{

}
//Virtual destructor
MPT_LevelsCVVrf :: ~MPT_LevelsCVVrf()
{
}
/*******************************************************************************
Method :  	 bool MeasureLevels(const utl_IPinML& Pins,DCV::GenericDlog *dlog,
							TornadoDcvUtil *dcvUtil,MPTLevelsUtil  *levelsUtil, char * comment1,
							double voltage, double highrange,double lowrange)
Description: Common metnod for measurement and datalogging of Levels depending on
						 the input parameters.
*******************************************************************************/

bool MeasureVrfLevels(const utl_IPinML& iPins,DCV::GenericDlog *dlog,TornadoDcvUtil *dcvUtil,MPTLevelsUtil  *levelsUtil, char * comment1,MPTLevelsUtil::LevelType LT, AdcTransferBase *pAdcbase, double voltage,std::vector<double> expectedValues1D,double specLo,double specHi,double tight_specLo,double tight_specHi,double Tight_range_Lo,double Tight_range_Hi,int testIndex	)
{
 	int 			test_id  = 0;   // test id
// 	int 	 		increment_value = 0;
	bool 			status = false;
	double 		highLimit, lowLimit;
	int       pePinOffset = 0;
	int  			numSamples = 1024;
	double		measVolts;
  bool simMode = 	UTL_SYSTEMDIAG::IsSimulationMode();
PpmuDriverControl ppmuDriveControl;


	Core::Resource rsrc;
	status = levelsUtil->SetDriverLevels(iPins,LT,voltage);
	ComputeLimits(voltage,specLo,specHi,tight_specLo,tight_specHi,
			Tight_range_Lo,Tight_range_Hi,highLimit ,lowLimit );

	for (pePinOffset = 0; pePinOffset < MPT_MAX_PINS_PER_PE; pePinOffset++)
	 {
	    PinGroupFilter filtByPeGrpPinOffset(iPins, MPT_MAX_PINS_PER_PE, pePinOffset);
	    utl_IPinML pinInfoByPeGrpPinOffset(filtByPeGrpPinOffset.PinMLGroup());

	    if (pinInfoByPeGrpPinOffset.GetNumPins() >0 ){


	    FloatS1D simValueS1D(pinInfoByPeGrpPinOffset.GetNumPins(), voltage);
	    FloatS1D adcMeas1D(pinInfoByPeGrpPinOffset.GetNumPins());

	    dcvUtil->connectPpmuInternaltoPpmuBus(pinInfoByPeGrpPinOffset, TornadoDcvUtil::PPMU_CONNECT_INT_EF_AND_ES);//1 per channel
	    dcvUtil->connectPpmuBustoPeCalBus(pinInfoByPeGrpPinOffset, TornadoDcvUtil::PPMU_CONNECT_EF_AND_ES);//1 per PEIC
	    ppmuDriveControl.Disconnect(pinInfoByPeGrpPinOffset);
	    //make measurement
	    dcvUtil->readADCVoltageMeasure(pinInfoByPeGrpPinOffset, //pgid containing max 1 pin per ADC
						   numSamples, //number of samples averaged
						   adcMeas1D, //returned ADC measurements
						   simValueS1D);//sim value



	    UTL::RWFloatS1DIter adcMeasItr = adcMeas1D.Begin();
            for (utl_IPinMLIter pinIter(pinInfoByPeGrpPinOffset.Begin()); !pinIter.End(); ++pinIter) {  //change to iterate on vector?
             //ToDo  if (tr_sp->reset_flag != EVs_RUN_MODE) {return DCVAPI::DIAGSTATUS_NO_STATUS; }

				rsrc = pinIter->GetTesterBusResourceItem();
				measVolts = 	*adcMeasItr;
				if(simMode) measVolts = voltage;

				status &= dlog->DLog(
			        /* testID   */ test_id+testIndex,  //increment_value,
				/* slot     */ rsrc.getSlotId(),
				/* chan     */ rsrc.getInstrRelativeId(),
				/* value    */ measVolts,
				/* expected */ voltage,
				/* loLim    */ lowLimit,
				/* hiLim    */ highLimit,
				/* scaling  */ DCV::DLOG_SCALE_NONE,
				/* units    */ DCV::DLOG_UNIT_VOLT,
				/* comment  */ comment1,
				/* digits   */ 3);

	      			++adcMeasItr;
            }

	    ppmuDriveControl.Disconnect(pinInfoByPeGrpPinOffset);
	    dcvUtil->connectPpmuInternaltoPpmuBus(pinInfoByPeGrpPinOffset, TornadoDcvUtil::PPMU_DISCONNECT_INT_EF_AND_ES);
	    dcvUtil->connectPpmuBustoPeCalBus(pinInfoByPeGrpPinOffset, TornadoDcvUtil::PPMU_DISCONNECT_EF_AND_ES);//1 per PEIC
			dcvUtil->connectCalBusToBackplane(iPins,TornadoDcvUtil::CAL_BUS_DISCONNECT );
			dcvUtil->connectResistorToCalBus(iPins, TornadoDcvUtil::CAL_RESISTOR_DISCONNECT,TornadoDcvUtil::RESISTOR_LOW_DEFAULT);


	    }

	  }


	return status;

}

void MPT_LevelsANINVrf :: ConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil)
{


		double 		simVal = 0.5;
		//bool 			status = false;
		unsigned int data;


		PinGroupFilter filtGrpByPe(iPins,dcvUtil->MPT_NUM_CHANNELS_PER_PE);
	CageIPinMLMap cagePinGrpByPEMap(filtGrpByPe.CagePinMLGroupMap());
	CageIPinMLMap::iterator cageItr;
	utl_IPinML ThisCagePinMl;
	Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
	FloatS1D results(iPins.GetNumPins());
	FloatS1D simResults( iPins.GetNumPins(),simVal);

	// disconnect any resistoras and switches
	dcvUtil->connectResistorToCalBus(iPins,TornadoDcvUtil::CAL_RESISTOR_DISCONNECT,TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS);
		//wait 100 usecs
	TIME.Wait(100e-6);

	for (cageItr = cagePinGrpByPEMap.begin(); cageItr!= cagePinGrpByPEMap.end(); cageItr++ )
	{
		ThisCagePinMl =((*cageItr).second); // this contains all the pins for this cage
		Core::Resource perCagegroupRsrc(ThisCagePinMl.GetFilteredTesterBusResource());

			  for (Core::SegmentRsrcIter sItr(perCagegroupRsrc); !sItr.atEnd(); ++sItr)
    		{
        	//int slot = sItr.getSlotId();
					// Push resource into the hardware context for access.
					Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
					reg.setResource(hwc.getResource());	data = CAL_LOAD_CTL_RCAL_LOAD_SWS_WE | (CAL_LOAD_CTL_RCAL_LOAD_SWS);


				//	data = (CAL_SWITCH_CTL_BD_CHF_WE |
				//	CAL_SWITCH_CTL_BD_CHS_WE );
					data = (CAL_SWITCH_CTL_BD_CHF_WE |CAL_SWITCH_CTL_BD_CHF |
					CAL_SWITCH_CTL_BD_CHS |
					CAL_SWITCH_CTL_BD_CHS_WE );

    		  reg.write(CAL_SWITCH_CTL, data);


    		      // reg.write(CAL_SWITCH_CTL, data);
		  	}

	}



			status = dcvUtil->connectCalBusToBackplane(iPins,TornadoDcvUtil::CAL_BUS_CONNECT );


		TIME.Wait(100e-6);


		data = LTXC::PHX_MP1::SEG1::PAT::CAL_LOAD_CTL_CON_D_CAL_WE | LTXC::PHX_MP1::SEG1::PAT::CAL_LOAD_CTL_CON_D_CAL ;

		// Loop through all selected boards.
		for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
		reg.setResource(hwc.getResource());
		reg.write(CAL_LOAD_CTL, data);
	}
			// Wait 100us
		TIME.Wait(100e-6);


}

void MPT_LevelsANINVrf :: DisConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil)
{
   // Get HW context
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

   // Get resources
   Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

   for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
      Core::HWContext::ResourcePusher pushit(hwc, *sItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());

      reg.write(CAL_LOAD_CTL, CAL_LOAD_CTL_CON_D_CAL_WE);

      // Wait 100us
      TIME.Wait(100e-6);
   }
}

