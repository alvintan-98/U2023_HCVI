
/*************************************************************************\
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.
*
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_MeasureADC.cpp
//
// Purpose: Contains cal measurement for vrf.
//
// History:
//          11/30/2012 Ravi Mirakhur  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/
 ////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "utl_PinML.h"               // for utl_IPinML
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "common/MptPpmuTestSupport.h"
#include "include/user/UnisonDiag.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "MPT_Verify_TestID_Registry.h"
#include "core/testerbus/resource/SlotRsrcIter.h"

#include "MPT_VrfMeasureADC.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace LTXC::PHX_MP1::SEG0::CPIN;

std::vector<double> MPT_VrfMeasureResistor::cal_resistor_results;
int MPT_VrfMeasureADC :: increment_value = 0;
int MPT_VrfMeasureResistor :: increment_value = 0;
double MPT_VrfMeasureResistor :: resistor_resolution_high = 0.0;
double MPT_VrfMeasureResistor :: resistor_resolution_low = 0.0;
double const EXPECTED_RES_VRF(0.0);
double const RESISTOR_PERCENTAGE_LIMIT(0.0025);

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/
/*****************************************************************************
Execute method for the ADC measure called by SMC+ MPT ADC measure Diag.
test points : -1.5V,0.0,3.75V
1.Force voltage on cal bus using THCTL
2. Measure voltage on cal bus using DMM
3.Mesure voltage on Cal Bus with ADC. (all 7 ADC's per board and all boards in
	parallel)
4.Disconnect
	 testPoints	(-0.5 V, 2.75 V, 0.0 V
Use DiagUtil methods to acquire data from the
ADC- All 7 ADC's per board and all boards are measured in parallel by the DiagUtil
LTXC::DCVAPI::DiagStatus MPT_VrfMeasureADC::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/

LTXC::DCVAPI::DiagStatus MPT_VrfMeasureADC::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(MPT_vrf_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  // call the TornadoDcvUtil method
  // call internal ADCMeasure method
  status = MeasureADC(iPins);   // pass the full pin list
  return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

/*****************************************************************************
Execute method for resistor measurements called by SMC+ Resistor measurement
diag. There are five resistors per board to be measured.
1. Connect Calibration resistor on Cal Bus
2. Perform a four-wire resistor measurement usingthe DMM
3. Compare resistor value to the value stored in the calfile
4. Disconnect
LTXC::DCVAPI::DiagStatus MPT_ChkMeasureResistor::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_VrfMeasureResistor::Execute(const utl_IPinML& iPins)
{
  // Log test title
  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  status = MeasureResistor(iPins);
  return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
/*****************************************************************************

	Methods for ADC measurement
*******************************************************************************/

//constructor
MPT_VrfMeasureADC::MPT_VrfMeasureADC()
{
	dlog->useRegistry(MPT_vrf_Registry);
	increment_value = 0;
	test_id = 0;
}
//destructor
MPT_VrfMeasureADC::~MPT_VrfMeasureADC()
{

}

bool MPT_VrfMeasureADC :: MeasureADC(const utl_IPinML& iPins)
{
  double 		Adc_high_pt;   // input voltage charaterization parameter
	double 		Adc_Low_pt;
	int 	 		Adc_num_pts;
	double		step_size = 0.0;
	double 		exp = 0.0;
	double 		specLo = 0.0;
	double 		specHi = 0.0;
	double 		tight_specLo = 0.0;
	double 		tight_specHi = 0.0;
	double 		Tight_range_Lo = 0.0;
	double    Tight_range_Hi = 0.0;
	int 			MaxTestPoints = 4;
	int 			testPoint;
	int 			testpointIndex;
	double    loLimit,hiLimit;

	DiagSupportLib::GetTaskLimits("TightADCLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
	DiagSupportLib::GetTaskLimits("WideADCLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);
	DiagSupportLib::GetCharParameter("Adc_high_pt",Adc_high_pt);
	DiagSupportLib::GetCharParameter("Adc_low_pt", Adc_Low_pt);
	DiagSupportLib::GetCharParameter("Adc_num_pts", Adc_num_pts);
	DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
	DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
	int adcRange = LTXC::MP1::ADC_GAIN_V;
	if(taskName.find("Range A") != std::string::npos){ adcRange = LTXC::MP1::ADC_GAIN_V;}
	else if(taskName.find("Range B") != std::string::npos ){ adcRange = LTXC::MP1::ADC_GAIN_I;}

	double test_pt[Adc_num_pts];  // array containing the test points
// if ( Adc_num_pts <4) Adc_num_pts = 4; // minimum number of data points
	                                         // required for calculating cal values
	//caculate step size
	if (Adc_num_pts > 2)
		step_size = ((Adc_high_pt) - (Adc_Low_pt)) / (Adc_num_pts - 1);
  else step_size   = 0;
	test_pt[0] = Adc_Low_pt;
	test_pt[Adc_num_pts-1] = Adc_high_pt ;

	if (Adc_num_pts > 2)
	{
 		for (testPoint = 1; testPoint < Adc_num_pts-1; testPoint++)
 		{
			test_pt[testPoint] = (double(Adc_Low_pt + step_size * testPoint)); //add an element
		}
	}
	MaxTestPoints = Adc_num_pts;
//	init(iPins);

   PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
   DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
   DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
   DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

   DisconnectPmu(iPins);
   status &= dcvUtil->init(iPins);
   PinGroupFilter filtOnePinPerPe(iPins, MPT_MAX_PINS_PER_PE); // use pin filter to get one pin per PE for testing.
   utl_IPinML pinGrpOnePinPerPe(filtOnePinPerPe.PinMLGroup());

   if(pinGrpOnePinPerPe.GetNumPins() > 0){

      increment_value = 0;
	for ( testpointIndex =0; testpointIndex < MaxTestPoints; testpointIndex++)
	{
	 loLimit = test_pt[testpointIndex] + specLo;
	 hiLimit = test_pt[testpointIndex] + specHi;

         status = AcquireAndLogData(
            pinGrpOnePinPerPe,
            test_pt[testpointIndex],
            adcRange,
            increment_value,
            loLimit,
            hiLimit,
            tight_specLo,
            tight_specHi,
            Tight_range_Lo,
            Tight_range_Hi);
         increment_value += 200;
	}
   }
   g_dcv_meter->meter_reset();
   status &= dcvUtil->init(pinGrpOnePinPerPe); //opens all relays

	status = dcvUtil->connectCalBusToBackplane(iPins,TornadoDcvUtil::CAL_BUS_DISCONNECT );

		return status;
}

/************************************************************************************************
DataLog on Slot, Channel, meas low high Comment
Loop through the measurement array received from the driver
data log
Acqquire and Log data
 read ADC
 1. pass pinML to filter by group of 12 foe each PE
 2. Loop  through each slot
 3. loop through pin groups
 4. apply test points
 5. put delay between samples
**************************************************************************************************/
bool MPT_VrfMeasureADC::AcquireAndLogData(const utl_IPinML& onePinPerPe,double testpoint,int adcRange,int increment_value,double loLimit,double hiLimit,double tight_specLo,double tight_specHi,double Tight_range_Lo,double Tight_range_Hi)
{
	char	comment1[128];
	char dlogMsg[80];
	//double simulatedVoltageValue = 2.0;
	//double simVal = 2.2;
	double simValGnd = 2.2;
	double meterMeasuredValue;
	unsigned int numSamples = 1024;  // Number of samples required for averaging
	//bool simMode = UTL_SYSTEMDIAG::IsSimulationMode();

	std::vector<double> expectedValues1D; // vector of expected values
	expectedValues1D.push_back(testpoint); //add an element
	//simulatedVoltageValue = testpoint;
	//simVal = testpoint;
	// use FloatS1D as the data container
	FloatS1D results(onePinPerPe.GetNumPins());
	FloatS1D simResults(onePinPerPe.GetNumPins(),testpoint);
	FloatS1D resultsGnd(onePinPerPe.GetNumPins());
	FloatS1D simResultsGnd(onePinPerPe.GetNumPins(),simValGnd);
	utl_IPinMLIter pinItr;

	std::vector<double>meter_results;

	std::vector<double>::iterator	meter_itr;
	std::vector<double>meter_resultsGnd;
	std::vector<double>::iterator	meterGnd_itr;
  std::vector<double> MeasuredAdcValues; // measureADCvalues

	meter_setup() ;// set up meter
//	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	//Core::Register &reg(hwc.getRegister());
	Core::Resource rsrc;


   // get per slot PinML
   PinGroupFilter filtOnePinPerPe(onePinPerPe, DCV::MPT_MAX_PINS_PER_PE); // use pin filter to get one pin per PE for testing.
   SlotIPinMLMap slotPinGrpByPEMap(filtOnePinPerPe.SlotPinMLGroupMap());
   SlotIPinMLMap::iterator slotItr;
   utl_IPinML slotOnePinPerPe;

   // Iterate over slots
   for (slotItr = slotPinGrpByPEMap.begin(); slotItr!= slotPinGrpByPEMap.end(); slotItr++ )
   {
      int chan = 0;
      slotOnePinPerPe =((*slotItr).second); // this contains all the pins for this slot
      int slot = (*(slotOnePinPerPe.Begin())).GetBoardSlot();

      //setup path to adc
      status &= dcvUtil->connectCalBusToBackplane(slotOnePinPerPe, TornadoDcvUtil::CAL_BUS_CONNECT);
      status &= dcvUtil->connectPpmutoCalBus(slotOnePinPerPe, TornadoDcvUtil::PPMU_CONNECT);
      status &= dcvUtil->connectPpmuBustoPeCalBus(slotOnePinPerPe, TornadoDcvUtil::PPMU_DISCONNECT_EF_AND_ES);
      status &= dcvUtil->connectCalBusToBackplane(slotOnePinPerPe, TornadoDcvUtil::CAL_BUS_CONNECT);
      TIME.Wait(100e-6);


  // force THCTL voltage
      status &= ForcePmuVoltage(slotOnePinPerPe, testpoint);

    // measure voltage with meter
      meterMeasuredValue = measure_meter_Volt(slot, testpoint);

      sprintf(comment1, "Meter measured value for %f", testpoint);

      status &= dlog->DLog(
			   /* testID   */ test_id+increment_value,
			   /* slot     */ slot,
			   /* chan     */ chan,
			   /* value    */ meterMeasuredValue,
			   /* expected */ testpoint,
			   /* loLim    */ loLimit,
			   /* hiLim    */ hiLimit,
			   /* scaling  */ DCV::DLOG_SCALE_AUTO,
			   /* units    */ DCV::DLOG_UNIT_VOLT,
			   /* comment  */ comment1,
			   /* numDigits*/ DCV::DlogDefaultPrecision,
			   /*          */ DCV::STDF_RATIO_LINEAR);

      if(adcRange == LTXC::MP1::ADC_GAIN_I){
         dcvUtil->readADCCurrentMeasure(slotOnePinPerPe, numSamples, results, simResults );
      }else{
         dcvUtil->readADCVoltageMeasure(slotOnePinPerPe, numSamples, results, simResults );
      }

      if (results.GetSize()== 0)
      {
	 snprintf(dlogMsg, sizeof(dlogMsg), "No Data from ADC for Calibration " );
	 DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
	 dlog->DLogFailMessage(slot, chan, test_id + 12, "ADC transfer Verify ","Failed to get Calibration ADC Data.");
      }
      else // log the data
      {
	 utl_IRFloatS1DIter adcMeasItr(results, pinItr);

         for(pinItr = slotOnePinPerPe.Begin(); !pinItr.End(); ++pinItr)
	 {
	    int slot = (*pinItr).GetBoardSlot();
	    chan = (*pinItr).GetBoardChannel();

	    // log ADC data here
	    sprintf(comment1, "ADC measured value for %f", testpoint);


            dlog->DLog(
               /* testID   */ test_id+increment_value+100,
			   /* slot     */ slot,
			   /* chan     */ chan,
			   /* value    */ *adcMeasItr,
			   /* expected */ testpoint,
			   /* loLim    */ loLimit,
			   /* hiLim    */ hiLimit,
			   /* scaling  */ DCV::DLOG_SCALE_AUTO,
			   /* units    */ DCV::DLOG_UNIT_VOLT,
			   /* comment  */ comment1,
			   /* numDigits*/ DCV::DlogDefaultPrecision,
               /*          */ DCV::STDF_RATIO_LINEAR);
         }
      }

      status &= dcvUtil->connectCalBusToBackplane(slotOnePinPerPe, TornadoDcvUtil::CAL_BUS_DISCONNECT);
      status &= dcvUtil->connectPpmutoCalBus(slotOnePinPerPe, TornadoDcvUtil::PPMU_DISCONNECT);
      status &= dcvUtil->connectCalBusToBackplane(slotOnePinPerPe, TornadoDcvUtil::CAL_BUS_DISCONNECT);

      Core::Resource slotRsrc(onePinPerPe.GetFilteredTesterBusResource());
      Core::SlotRsrcIter slotItr(slotRsrc);
      int slotNum = (*slotItr).getSlotId();

      g_dcv_meter->DisconnectDVM(slotNum); // disconnect meter
      DisconnectPmu(slotOnePinPerPe);
      TIME.Wait(100e-6);
	}
	return status;
}

void MPT_VrfMeasureADC::TaskSetup(const utl_IPinML& iPins)
{


}
void MPT_VrfMeasureADC::TaskCleanup(const utl_IPinML& iPins)
{
  //PinGroupFilter filtGrpBy12(iPins, 12);
  //utl_IPinML pinInfoGrpBy12(filtGrpBy12.PinMLGroup());

 	// disconnect to cal bus
	//	status = dcvUtil->connectCalBusToBackplane(pins,TornadoDcvUtil::CAL_BUS_DISCONNECT)CAL_BUS_DISCONNECT );
}


/**************************************************************************************
	Methods for resistor measurement
	***************************************************************************************

for each of the five resistors (boards run in parallel):
	1.  connect calibation resistor on cal Bus
  2. Perform a four-wire resistor measurement using the system DMM
	3. Compare the resistor value to the value sored in calfile
	4. Disconnect
***************************************************************************************
   //resistance value ohms (10,100,1k,10k,100k)
enum TornadoResistorLowConnections {
	BD_CAL_LF_GND_AND_BD_CAL_LS,     // 0 0
	RESISTOR_LOW_DEFAULT = BD_CAL_LF_GND_AND_BD_CAL_LS,
	BD_CAL_LF_GND_AND_SENSE_FLOAT,   // 0 1
	VREF2_AND_BD_CAL_LS,             // 1 0
	VREF2_AND_SENSE_FLOAT            // 1 1
};

enum TornadoResistorHighConnections {
	CAL_RESISTOR_10_OHM,
	CAL_RESISTOR_100_OHM,
	CAL_RESISTOR_1000_OHM,
	CAL_RESISTOR_1K_OHM = CAL_RESISTOR_1000_OHM,
	CAL_RESISTOR_10000_OHM,
	CAL_RESISTOR_10K_OHM = CAL_RESISTOR_10000_OHM,
	CAL_RESISTOR_100000_OHM,
	CAL_RESISTOR_100K_OHM = CAL_RESISTOR_100000_OHM,
	CAL_RESISTOR_DISCONNECT
};
	meter_setup();
	TIME.Wait(25e-6);
	//switch meter to ohm measurements
	switch_meter_Volt_To_Ohm ();
	status = MeasureResistorsWithMeter(iPins);
	return status;


**************************************************************************************/

bool MPT_VrfMeasureResistor::MeasureResistor(const utl_IPinML& iPins)
{
	meter_setup();
	TIME.Wait(25e-6);
	utl_IPinML ThisSlotPinMl;
	//switch meter to ohm measurements
	switch_meter_Volt_To_Ohm ();
//	status = MeasureResistorsWithMeter(iPins);
	PinGroupFilter filtOnePinPerSlot(iPins, TornadoDcvUtil::MPT_MAX_PINS_PER_SLOT);
	utl_IPinML pinInfoOnePinPerSlot(filtOnePinPerSlot.PinMLGroup());
	SlotIPinMLMap SlotPinOnePinPerSlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
	//int numOfSlots = SlotPinOnePinPerSlotMap.size();
	//	cout<<" numOfSlots = "<<numOfSlots<<endl;  // for debugging
	SlotIPinMLMap::iterator slotItr;
	double exp = 0.0;
	resistor_resolution_low = 0.0;
	resistor_resolution_high  = 0.0;
	DiagSupportLib::GetTaskLimits("ResistorSpecPercent", exp, resistor_resolution_low, resistor_resolution_high, 0,0, 0);

	/*************************************************************
	connect to individual resistors
	loop over the boards and 5 resistors per board
	 from pinML get the number of slots/boards
	*************************************************************/
	for (slotItr = SlotPinOnePinPerSlotMap.begin();slotItr!=SlotPinOnePinPerSlotMap.end(); slotItr++)
	{
		int slot = (*slotItr).first;
		ThisSlotPinMl = (*slotItr).second;
		cal_resistor_results.clear();//clear the vector
		getCalFileResistorData(slot);
		status = MeasureResistorsWithMeter(ThisSlotPinMl,slot);
		increment_value = 0;

	}
		return status;

}

bool MPT_VrfMeasureResistor :: DisconnectResistors(const utl_IPinML& iPins)
{
	//Disconnect the resistor
	dcvUtil->connectResistorToCalBus(iPins,TornadoDcvUtil::CAL_RESISTOR_DISCONNECT,TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS);
	dcvUtil->connectCalBusToBackplane(iPins, TornadoDcvUtil::CAL_BUS_DISCONNECT);
	TIME.Wait(1e-3);
	return status;

}

void MPT_VrfMeasureResistor::TaskSetup(const utl_IPinML& iPins)
{


}
void MPT_VrfMeasureResistor::TaskCleanup(const utl_IPinML& iPins)
{


}

MPT_VrfMeasureResistor :: ~MPT_VrfMeasureResistor()
{



}
MPT_VrfMeasureResistor :: MPT_VrfMeasureResistor()
{
		test_id  = 0;   // test id
		increment_value = 0;
		chan =0;
}


/*******************************************************************************************************************
method: 			void  MPT_VrfMeasureResistor::getCalFileResistorData(int thisSlot, std::vector<double> CalRessitorValues)
Description:	Get calibration resistor values from the cal file
*********************************************************************************************************************/

void  MPT_VrfMeasureResistor::getCalFileResistorData(int thisSlot)
{
	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));
	LTXC::MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	int rngIdx = 0;
	typedef std::vector<double> resVal1D;
	double CalVal = 0;

	resVal1D resTmp(LTXC::MP1::RANGEI_MAX, 0.0); //temporary storage
	 resTmp[rngIdx] = caldata.adcTransfer.resistor.accessElement()[rngIdx].getD();

	for(rngIdx = 0; rngIdx < LTXC::MP1::RANGEI_MAX; rngIdx++)
	{

	   CalVal = caldata.adcTransfer.resistor.accessElement()[rngIdx].getD();
			cal_resistor_results .push_back(CalVal);

#if 0
			cout << "cal reistor results  :"<< cal_resistor_results[rngIdx]<<endl;
#endif

	}
}


/*******************************************************************************************************************
bool MPT_VrfMeasureResistor :: MeasureResistorAndLogData(const utl_IPinML& iPins,int slot, TornadoDcvUtil::TornadoResistorHighConnections highconnection,
TornadoDcvUtil::TornadoResistorLowConnections lowconnection,TornadoDcvUtil::TornadoCalBusConnections connectstate,
double resistance_measure_Limit,char* commentMsg)
*********************************************************************************************************************/
bool MPT_VrfMeasureResistor :: MeasureResistorAndLogData(const utl_IPinML& iPins,int slot, TornadoDcvUtil::TornadoResistorHighConnections highconnection,TornadoDcvUtil::TornadoResistorLowConnections lowconnection,TornadoDcvUtil::TornadoCalBusConnections connectstate,DcvMeter::Measure_Range measure_range,DcvMeter::Measure_Type measure_type,double resolution,char* commentMsg, double expected_res_val)
{
	double resistanceValue;
	//double limit;
	double cal_resistance;
	double low_limit,high_limit;
	bool simMode = UTL_SYSTEMDIAG::IsSimulationMode();


	test_id =0;
	status = dcvUtil->connectCalBusToBackplane(iPins,connectstate);
	g_dcv_meter->ConnectDVMResistance(slot,true);
	dcvUtil->connectResistorToCalBus(iPins,highconnection,lowconnection);
	//measure resistance
	if (!sim_mode)
	{
		g_dcv_meter->set_meter_config(measure_type, measure_range, DcvMeter::DCVM_FAST_RATE, resolution);

	}
	g_dcv_meter->make_meter_measurement(resistanceValue,expected_res_val);


	switch(highconnection)
	{
		case TornadoDcvUtil::CAL_RESISTOR_10_OHM :
		cal_resistance =  cal_resistor_results[4];
		break;
		case TornadoDcvUtil::CAL_RESISTOR_100_OHM :
		cal_resistance =  cal_resistor_results[3];
		break;
		case TornadoDcvUtil::CAL_RESISTOR_1000_OHM :
		cal_resistance =  cal_resistor_results[2];
		break;
		case TornadoDcvUtil::CAL_RESISTOR_10K_OHM :
		cal_resistance =  cal_resistor_results[1];
		break;
		case TornadoDcvUtil::CAL_RESISTOR_100K_OHM :
		cal_resistance =  cal_resistor_results[0];
		break;
		default:
		cal_resistance =  cal_resistor_results[0];
		break;

	}

 	high_limit = resistor_resolution_high*expected_res_val/100.0; //percent

	low_limit =  resistor_resolution_low*expected_res_val/100.0;


	//limit = 0.01*cal_resistance; // 1 percent resolution - need to confirm
	if(simMode)    resistanceValue =  cal_resistance;

        std::string calCommentMsg(std::string("Cal File ") + commentMsg);
	status &= dlog->DLog(
		/* testID   */ test_id+increment_value,
		/* slot     */ slot,
		/* chan     */ chan,
		/* value    */ cal_resistance,
		/* expected */ expected_res_val,
		/* loLim    */ expected_res_val+low_limit,
		/* hiLim    */ expected_res_val+high_limit,
		/* scaling  */ DCV::DLOG_SCALE_NONE,
		/* units    */ DCV::DLOG_UNIT_OHM,
		/* comment  */ calCommentMsg.c_str(),
		/* digits   */ 3);
	increment_value+=50;

        std::string measCommentMsg(std::string("Measured ") + commentMsg);
	status &= dlog->DLog(
		/* testID   */ test_id+increment_value,
		/* slot     */ slot,
		/* chan     */ chan,
		/* value    */ resistanceValue,
		/* expected */ expected_res_val,
		/* loLim    */ expected_res_val+low_limit,
		/* hiLim    */ expected_res_val+high_limit,
		/* scaling  */ DCV::DLOG_SCALE_NONE,
		/* units    */ DCV::DLOG_UNIT_OHM,
		/* comment  */ measCommentMsg.c_str(),
		/* digits   */ 3);
	increment_value+=50;

        std::string vrfCommentMsg(std::string("Verified ") + commentMsg);
	status &= dlog->DLog(
		/* testID   */ test_id+increment_value,
		/* slot     */ slot,
		/* chan     */ chan,
		/* value    */ (resistanceValue - cal_resistance),
		/* expected */ EXPECTED_RES_VRF,
		/* loLim    */ -(expected_res_val * RESISTOR_PERCENTAGE_LIMIT),
		/* hiLim    */ (expected_res_val * RESISTOR_PERCENTAGE_LIMIT),
		/* scaling  */ DCV::DLOG_SCALE_NONE,
		/* units    */ DCV::DLOG_UNIT_OHM,
		/* comment  */ vrfCommentMsg.c_str(),
		/* digits   */ 3);
	increment_value+=100;
	g_dcv_meter->DisconnectDVM(slot);

	return status;
}


