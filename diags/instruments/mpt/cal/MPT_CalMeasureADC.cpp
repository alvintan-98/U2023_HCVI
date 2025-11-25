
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
// Module: MPT_MeasureADC.h
//
// Purpose:
//
// History:
//          11/25/2012 Ravi Mirakhur  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "utl_PinML.h"               // for utl_IPinML
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "MPT_CalMeasureADC.h"
#include "MPT_Cal_TestID_Registry.h"    // for MPT_cal_Registry
#include "../common/MptPpmuTestSupport.h"  //DC specs and global vars
#include "include/user/UnisonDiag.h"
#include "core/testerbus/resource/SlotRsrcIter.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace LTXC::PHX_MP1::SEG0::CPIN;
using namespace Core;
using namespace LTXC::PHX_MP1::SEG1;

std::vector<double> MPT_CalMeasureResistor::resistor_results;

int MPT_CalMeasureADC :: increment_value = 0;
int MPT_CalMeasureResistor :: increment_value = 0;
double MPT_CalMeasureResistor :: resistor_resolution_high = 0.0;
double MPT_CalMeasureResistor :: resistor_resolution_low = 0.0;


/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the ADC measure called by SMC+ MPT ADC measure Diag.
test points : -0.5V,2.75V
1.Force voltage on cal bus through THCTL
2. Measure voltage on cal bus using DMM
3.Mesure voltage on Cal Bus with ADC.
4.Disconnect
	 testPoints	(-0.5 V, 2.75 V, 0.0 V
Use DiagUtil methods to acquire data from the
ADC- All 7 ADC's per board and all boards are measured in parallel by the DiagUtil

LTXC::DCVAPI::DiagStatus MPT_CalMeasureADC::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_CalMeasureADC::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(MPT_cal_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// call internal ADCMeasure method
	status = MeasureADC(iPins);   // pass the full pin list

	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

/*****************************************************************************
Execute method for resistor measurements called by SMC+ Resistor measurement
diag. There are five resistors per board to be measured.
1. Connect Calibration resistor on Cal Bus
2. Perofrm a four-wire resistor measurement using the system DMM
3. Disconnect
LTXC::DCVAPI::DiagStatus MPT_ChkMeasureResistor::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_CalMeasureResistor::Execute(const utl_IPinML& iPins)
{
   // Log test title
   dlog->useRegistry(MPT_cal_Registry);
   dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
   status = MeasureResistor(iPins);
   return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
/******************************************************************************
 *    Implementation internal functions
 *****************************************************************************/
// Measure ADC values
bool MPT_CalMeasureADC::MeasureADC(const utl_IPinML& iPins)
{
   int 		testpointIndex;
   int 		testPoint;
   int 	 	Adc_num_pts;
   double 	Adc_high_pt;   // input voltage charaterization parameter
   double 	Adc_Low_pt;
   double	step_size = 0.0;
   double 	exp = 0.0;
   double 	specLo = 0.0;
   double 	specHi = 0.0;
   double 	loLimit = 0.0;
   double 	hiLimit = 0.0;
   double 	tight_specLo = 0.0;
   double	tight_specHi = 0.0;
   double       Tight_range_Lo = 0.0;
   double       Tight_range_Hi = 0.0;

   DiagSupportLib::GetCharParameter("Adc_high_pt",Adc_high_pt);
   DiagSupportLib::GetCharParameter("Adc_low_pt", Adc_Low_pt);
   DiagSupportLib::GetCharParameter("Adc_num_pts", Adc_num_pts);

   DiagSupportLib::GetTaskLimits("TightADCLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
   DiagSupportLib::GetTaskLimits("WideADCLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);

   DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
   DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);

   std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
   int adcRange = LTXC::MP1::ADC_GAIN_V;
   if(taskName.find("Range A") != std::string::npos){ adcRange = LTXC::MP1::ADC_GAIN_V;}
   else if(taskName.find("Range B") != std::string::npos ){ adcRange = LTXC::MP1::ADC_GAIN_I;}

   double test_pt[Adc_num_pts];  // array containing the test points

   if (Adc_num_pts > 1){
      step_size = ((Adc_high_pt) - (Adc_Low_pt)) / (Adc_num_pts - 1);
   }else{
      step_size   = 0;
   }

   PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
   DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
   DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
   DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

   DisconnectPmu(iPins);
   status &= dcvUtil->init(iPins);

   MptADCTransferCalfactors MptAdcCalData(adcRange);
   MptAdcCalData.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData()); //std::vector for slot, channel, test pass/fail results, and actual measurements
   MptAdcCalData.MptInitCal(iPins); //initialize and load calfactors

   for (testPoint = 0; testPoint < Adc_num_pts; testPoint++){
      test_pt[testPoint] = (double(Adc_Low_pt + step_size * testPoint)); //add an element
   }

   PinGroupFilter filtOnePinPerPe(iPins, MPT_MAX_PINS_PER_PE); // use pin filter to get one pin per PE for testing.
   utl_IPinML pinGrpOnePinPerPe(filtOnePinPerPe.PinMLGroup());

   if(pinGrpOnePinPerPe.GetNumPins() > 0){
      increment_value = 0;
      for ( testpointIndex = 0; testpointIndex < Adc_num_pts; testpointIndex++)
      {
	 loLimit = test_pt[testpointIndex] + specLo;
	 hiLimit = test_pt[testpointIndex] + specHi;

	 status &= AcquireAndLogData(
            pinGrpOnePinPerPe,
            test_pt[testpointIndex],
            adcRange,
            increment_value,
            loLimit,
            hiLimit,
            MptAdcCalData);
         increment_value += 200;
      }//for(testpoint)
   }
   g_dcv_meter->meter_reset();
   status &= dcvUtil->init(pinGrpOnePinPerPe); //opens all relays

   MptAdcCalData.MptCalcAndStoreCal();

   return status;
}

/*******************************************************************************************************************
// Acqquire and Log data method
***********************************************************
	//1. pass pinML to filter by group of 12 for each PE
	//2. Loop  through each slot
	//3. loop through pin groups
	//4. apply test points
	//5. put delay between samples
*********************************************************************************************************************/
bool MPT_CalMeasureADC::AcquireAndLogData(
   const utl_IPinML& onePinPerPe,
   double testpoint, int adcRange,
   int increment_value,
   double loLimit,
   double hiLimit,
   DCV::MptCalfactorBase &MptAdcCalData)
{
   char	comment1[128];
   char dlogMsg[80];
   double meterMeasuredValue = 0.0;
   const int numSamples = 1024;  // Number of samples required for averaging

   FloatS1D results(onePinPerPe.GetNumPins());
   FloatS1D simResults(onePinPerPe.GetNumPins(),testpoint);

   utl_IPinMLIter pinItr;

   meter_setup() ;// set up meter

   vectorIndex = 0;

   // get per slot PinML
   PinGroupFilter filtOnePinPerPe(onePinPerPe, MPT_MAX_PINS_PER_PE); // use pin filter to get one pin per PE for testing.
   utl_IPinML pinGrpOnePinPerPe(filtOnePinPerPe.PinMLGroup());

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
      double thctlVolt = 0.0;

      thctlVolt = testpoint;
      status &= ForcePmuVoltage(slotOnePinPerPe, thctlVolt);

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

      // PERegisterDump(slotOnePinPerPe);
      // PpmuRegisterDump(slotOnePinPerPe);
      // PpmuDacReferenceDump(slotOnePinPerPe);
      // PpmuCalfactorDump(slotOnePinPerPe);

      if(status)  return status; //don't run if DVM measurement failed
     	// dump routines - ToDo - Remove Me
		//	PpmuCalfactorDump(onePinPerPe);
        // void PpmuDacReferenceDump(utl_IPinML pins, bool writeEnable = false);
		//	PpmuRegisterDump(onePinPerPe);
        // void PpmuPowerStatusDump(utl_IPinML pins, bool writeEnable = false);
		//	void PpmuCalfactorDump(utl_IPinML pins, bool writeEnable = false);
		//	void PpmuInitialize(utl_IPinML pins);
        // PERegisterDump(onePinPerPe);
		//	void PpmuMeasureRefs(utl_IPinML pins);

      if(adcRange == LTXC::MP1::ADC_GAIN_I){
        dcvUtil->readADCCurrentMeasure(slotOnePinPerPe, numSamples, results, simResults );
      }else{
        dcvUtil->readADCVoltageMeasure(slotOnePinPerPe, numSamples, results, simResults );
      }

      if (results.GetSize()== 0)
      {
	 snprintf(dlogMsg, sizeof(dlogMsg), "No Data from ADC for Calibration " );
	 DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
	 dlog->DLogFailMessage(slot, chan, test_id + 12, "ADC transfer Calibration ","Failed to get Calibration ADC Data.");
      }
      else // log the data
      {
	 utl_IRFloatS1DIter adcMeasItr(results, pinItr);

         for(pinItr = slotOnePinPerPe.Begin(); !pinItr.End(); ++pinItr)
	 {
	    slot = (*pinItr).GetBoardSlot();
	    chan = (*pinItr).GetBoardChannel();
	    MptAdcCalData.pinInfoStatusData1D[vectorIndex].slot = slot;
	    MptAdcCalData.pinInfoStatusData1D[vectorIndex].chNum = chan;

	    //meter result is the expected value
	    MptAdcCalData.pinInfoStatusData1D[vectorIndex].expect1D.push_back(meterMeasuredValue);

	    // log ADC data here
	    sprintf(comment1, "ADC measured value for %f", testpoint);

	    MptAdcCalData.pinInfoStatusData1D[vectorIndex].meas1D.push_back(*adcMeasItr);

	    if (!dlog->DLog(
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
			   /*          */ DCV::STDF_RATIO_LINEAR)
		){
	       MptAdcCalData.pinInfoStatusData1D[vectorIndex].isPass = false;
	       status &= false;
	    }
	    vectorIndex++;
	 }//pinItr
      }
      //disconnect path to adc
      status &= dcvUtil->connectCalBusToBackplane(slotOnePinPerPe, TornadoDcvUtil::CAL_BUS_DISCONNECT);
      status &= dcvUtil->connectPpmutoCalBus(slotOnePinPerPe, TornadoDcvUtil::PPMU_DISCONNECT);
      status &= dcvUtil->connectCalBusToBackplane(slotOnePinPerPe, TornadoDcvUtil::CAL_BUS_DISCONNECT);
      g_dcv_meter->DisconnectDVM(slot); // disconnect meter
      DisconnectPmu(slotOnePinPerPe);
      TIME.Wait(100e-6);
   }//slotItr
   return status;
}

MPT_CalMeasureADC :: MPT_CalMeasureADC()
{
	dlog->useRegistry(MPT_cal_Registry);  // use cal registry
	test_id  = 0;
	increment_value = 0;
  chan = 0;
	vectorIndex = 0;
	tstPtIndex = 0;
	thctlchan = 1;


}

MPT_CalMeasureADC :: ~MPT_CalMeasureADC()
{

}

void  MPT_CalMeasureADC::TaskCleanup(const utl_IPinML& iPins)
{
	Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());

	Core::SlotRsrcIter slotItr(slotRsrc);
	int slotNum = (*slotItr).getSlotId();
	g_dcv_meter->DisconnectDVM(slotNum);

}

void  MPT_CalMeasureADC::TaskSetup(const utl_IPinML& iPins)
{

}
void MPT_CalMeasureADC :: SaveCalDataToFile(int slot,int channel, double value)
{
	return ;
}
/*####################################################################################

	Methods for resistor measurement

**************************************************************************************
   //resistance value ohms (10,100,1k,10k,100k)
//for each of the five resistors (boards run in parallel):
// for each resistor (one board at a time):
//1. Connect Calibration resistor on Cal Bus
//2. Perform a four-wire resistor measurement using the system DMM
//3. Disconnect
//4. Store measured resistor values into calfile

// Connections for cal resistor low side force and sense.
// There are 4 ways to connect 2 relays:
//       Force Low to Vref/2 and Sense Low floating
//       Force Low to Vref/2 and Sense Low to board cal bus LS
//       Force Low to board cal bus LF and Sense Low floating
//       Force Low to board cal bus LF and Sense Low to board cal bus LS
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
The Limit and resolution are as under:
   DCVM_10_OHM:	rLimit = tenOhm;      Limit_res = 0.00001;
   DCVM_100_OHM:	rLimit = hundredOhm;  Limit_res = 0.0001;
   DCVM_1K_OHM:	rLimit = oneKOhm;     Limit_res = 0.001;
   DCVM_10K_OHM:	rLimit = tenKOhm;     Limit_res = 0.01;
   DCVM_100K_OHM:	rLimit = hundredKOhm; Limit_res = 0.1;
   DCVM_1M_OHM:	rLimit = oneMOhm;     Limit_res = 1.0;
   DCVM_10M_OHM:	rLimit = tenMOhm;     Limit_res = 10.0;
   DCVM_100M_OHM:	rLimit = hundredMOhm; Limit_res = 100.0;
   DCVM_1G_OHM:

######################################################################################*/

bool MPT_CalMeasureResistor :: MeasureResistor(const utl_IPinML& iPins)
{
	meter_setup();
	TIME.Wait(25e-6);

	//switch meter to ohm measurements
	switch_meter_Volt_To_Ohm ();
	SlotIPinMLMap::iterator slotItr;
	utl_IPinML ThisSlotPinMl;
	double exp = 0.0;
	resistor_resolution_low = 0.0;
	resistor_resolution_high  = 0.0;
  DiagSupportLib::GetTaskLimits("ResistorSpecPercent", exp, resistor_resolution_low, resistor_resolution_high, 0,0, 0);

	PinGroupFilter filtOnePinPerSlot(iPins, MPT_MAX_PINS_PER_SLOT);
	utl_IPinML onePinPerSlot(filtOnePinPerSlot.PinMLGroup());
	SlotIPinMLMap slotOnePinPerSlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
	MptResistorCalfactors MptResistorCalData;
        MptResistorCalData.pinInfoStatusData1D.assign(onePinPerSlot.GetNumPins(),DCV::PinInfoStatusData());
	/*************************************************************
	connect to individual resistors
	loop over the boards and 5 resistors per board
	 from pinML get the number of slots/boards
	*************************************************************/
	for (slotItr = slotOnePinPerSlotMap.begin();slotItr!=slotOnePinPerSlotMap.end(); slotItr++)
	{
		slot = (*slotItr).first;

		ThisSlotPinMl = (*slotItr).second;
			if (ThisSlotPinMl.GetNumPins() > 0)
			{
   			MptResistorCalData.MptInitCal(ThisSlotPinMl); //initialize and load calfactors
			}

		increment_value = 0;
                resistor_results.clear();
		status = MeasureResistorsWithMeter(ThisSlotPinMl,slot);
		status = saveResistorValuesToCalFile(ThisSlotPinMl,MptResistorCalData);
	}
	return status;
}

/******************************************************************************************************************
bool MPT_CalMeasureResistor :: DisconnectResistors(const utl_IPinML& iPins)

********************************************************************************************************************/

bool MPT_CalMeasureResistor :: DisconnectResistors(const utl_IPinML& iPins)
{
	dcvUtil->connectResistorToCalBus(iPins,TornadoDcvUtil::CAL_RESISTOR_DISCONNECT, TornadoDcvUtil::RESISTOR_LOW_DEFAULT);
	dcvUtil->connectCalBusToBackplane(iPins, TornadoDcvUtil::CAL_BUS_DISCONNECT);
	TIME.Wait(1e-3);

	return status;
}
void MPT_CalMeasureResistor::TaskSetup(const utl_IPinML& iPins)
{


}

void MPT_CalMeasureResistor::TaskCleanup(const utl_IPinML& iPins)
{
	Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());

	Core::SlotRsrcIter slotItr(slotRsrc);
	int slotNum = (*slotItr).getSlotId();
	g_dcv_meter->DisconnectDVM(slotNum);
	//DisconnectPmu();
}
// constructor
MPT_CalMeasureResistor :: MPT_CalMeasureResistor()
{
	dlog->useRegistry(MPT_cal_Registry);  // use cal registry
	test_id  = 0;
	increment_value = 0;
	//	slot = 0;
  chan = 0;

}
// virtual destructor
MPT_CalMeasureResistor :: ~MPT_CalMeasureResistor()
{

}
void MPT_CalMeasureResistor :: SaveCalDataToFile(int slot,int channel, double value)
{
	return ;
}
/*******************************************************************************************************************

bool MPT_CalMeasureResistor :: MeasureResistorAndLogData(const utl_IPinML& iPins,int slot,
TornadoDcvUtil::TornadoResistorHighConnections highconnection,TornadoDcvUtil::TornadoResistorLowConnections lowconnection,
TornadoDcvUtil::TornadoCalBusConnections connectstate,DcvMeter::Measure_Limit,char* commentMsg)

*********************************************************************************************************************/
bool MPT_CalMeasureResistor :: MeasureResistorAndLogData(const utl_IPinML& iPins,int slot, TornadoDcvUtil::TornadoResistorHighConnections highconnection,TornadoDcvUtil::TornadoResistorLowConnections lowconnection,TornadoDcvUtil::TornadoCalBusConnections connectstate,DcvMeter::Measure_Range measure_range,DcvMeter::Measure_Type measure_type,double resolution,char* commentMsg, double expected_res_val)
{
	double resistanceValue;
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
	resistor_results.push_back(resistanceValue);
	high_limit = resistor_resolution_high*expected_res_val/100.0;
	low_limit =  resistor_resolution_low*expected_res_val/100.0;

	// limit = 0.05*expected_res_val; // 5 percent resolution
	if(simMode)    resistanceValue =  expected_res_val;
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
		/* comment  */ commentMsg,
		/* digits   */ 3);


//	dlog->DLog(test_id + increment_value,commentMsg,resistanceValue ,expected_res_val-limit ,expected_res_val+limit, U_Ohms,NULL,slot,chan);
	increment_value+=200;
	g_dcv_meter->DisconnectDVM(slot);


	return status;
}


bool MPT_CalMeasureResistor::saveResistorValuesToCalFile(const utl_IPinML&  ThisSlotPinMl,DCV::MptCalfactorBase &MptResistorCalData)
{
   utl_IPinMLIter pinItr;
   int vectorPinIdx = 0;
   int calResIdx = 0;
   MptResistorCalData.pinInfoStatusData1D[vectorPinIdx].meas1D.clear();

   for(pinItr = ThisSlotPinMl.Begin();!pinItr.End();++pinItr)
   {
      for(calResIdx = TornadoDcvUtil::CAL_RESISTOR_MIN_INDEX; calResIdx < TornadoDcvUtil::CAL_RESISTOR_MAX_INDEX; calResIdx++)
      {
         const Core::ResourceItem &rsrc(pinItr->GetTesterBusResourceItem());
	 MptResistorCalData.pinInfoStatusData1D[vectorPinIdx].slot = rsrc.getSlotId();
	 MptResistorCalData.pinInfoStatusData1D[vectorPinIdx].chNum = rsrc.getInstrRelativeId();
	 if (UTL_SYSTEMDIAG::IsSimulationMode())
	 {
	    MptResistorCalData.pinInfoStatusData1D[vectorPinIdx].meas1D.push_back(resistor_results.at(calResIdx));
	 }
	 else MptResistorCalData.pinInfoStatusData1D[vectorPinIdx].meas1D.push_back(resistor_results.at(calResIdx));
      }
   }
   MptResistorCalData.MptCalcAndStoreCal();
   return true;
}
