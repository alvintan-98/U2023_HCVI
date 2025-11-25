
/*************************************************************************\
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.
*   *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Module: MPT_ChkMeasureADC.cpp
//
// Purpose: 
//
// History:
//          11/25/2012 Ravi Mirakhur  Rev. 1.0  Created
//
/*/////////////////////////////////////////////////////////////////////////
The MPT has seven on-board ADC's, one voltage reference and five current-
measure resistors. The ADC's will be tested using a voltage source from THCTL.
The voltage levels are then measured by all seven ADC's in parallel,(all
boards are done in parallel.
//////////////////////////////////////////////////////////////////////// */

#include <math.h>
#include <iostream>
#include "utl_PinML.h"               // for utl_IPinML
#include "dev/PinGroupFilter.h"
#include "/vobs/vars/include/user/PinVars.h"
#include "UnisonDiag.h"
#include "manager/ThreadInfo.h"
#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Resource::Instrument
#include "common/MPTDiagUtil.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                  // for GenericDlog::
#include "MPT_Check_TestID_Registry.h"    // for MPT_ck_Registry
#include "SYSTEMDiag.h"  //for UTL_SYSTEMDIAG access
#include "DcvPmu.h"
#include "DcvMeter.h"
#include "MPT_ChkMeasureADC.h"
#include "hwaccess/HWContext.h" // for HWContext and Register
#include "instrument_generic/generic/Instrument.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h" 
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs
#include "instrument_generic/generic/Instrument.h" // for Instrument
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "phx_mp1/MP1Globals.h"
#include "../common/MptPpmuTestSupport.h"


#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;

using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace LTXC::PHX_MP1::SEG0::CPIN;

int MPT_ChkMeasureADC :: increment_value  = 0;

/******************************************************************************
     Implementation of class member functions
 *****************************************************************************/
MPT_ChkMeasureADC::MPT_ChkMeasureADC()
{
}
MPT_ChkMeasureADC::~MPT_ChkMeasureADC()
{

}
/*****************************************************************************
Execute method for the ADC measure called by SMC+ MPT ADC measure Diag.
test points : -0.5V,2.75V 
1.Forece voltage on cal bus through THCTL
2.mesure voltage on Cal Bus with ADC. Use DiagUtil methods to acquire data from the 
ADC- All 7 ADC's per board and all boards are measured in parallel by the DiagUtil 
3.Disconnect
LTXC::DCVAPI::DiagStatus MPT_ChkMeasureADC::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_ChkMeasureADC::Execute(const utl_IPinML& iPins)
{ 
//    PERegisterDump(iPins);
       status = true;
	//Log test title
	dlog->useRegistry(MPT_ck_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
	// call internal ADCMeasure method
	status &= MeasureADC(iPins); 
//    PERegisterDump(iPins);

	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
/*****************************************************************************
Execute method for Vref/2 measurement called by SMC+ MPT ADC measure Diag
According to Nat only checker will measure the vref/2. Cal and verify does not
need the implementation.
1. Connect Vref/2 to THCTL via the cal bus (one per board)
2. Measure vref/2 with THCTL
3. Disconnect
LTXC::DCVAPI::DiagStatus MPT_ChkMeasureVref2::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_ChkMeasureVref2::Execute(const utl_IPinML& iPins)
{  
        status = true;
	// Log test title
	GenericDlog::useRegistry(MPT_ck_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// measure 
	status &= MeasureVref2(iPins);

	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
/*****************************************************************************
Execute method for resistor measurements called by SMC+ Resistor measurement
diag. There are five resistors per board to be measured.
1. Connect Calibration resistor on Cal Bus
2. Force Voltage through resistor using PPMU
3. Measure resultant current using the PPMU
4. Calculate resistor value R= FV/MI
5. Disconnect
LTXC::DCVAPI::DiagStatus MPT_ChkMeasureResistor::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_ChkMeasureResistor::Execute(const utl_IPinML& iPins)
{
//    PERegisterDump(iPins);
        status = true;
	// Log test title
	GenericDlog::useRegistry(MPT_ck_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// measure resistors
	status &= MeasureResistors(iPins);
//    PERegisterDump(iPins);

	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

/******************************************************************************
 *    Implementation of internal functions
 *****************************************************************************/

/*####################################################################################
	
	Methods for ADC measurement

######################################################################################*/

void MPT_ChkMeasureADC::InitParams(const utl_IPinML& iPins)
{
	

}

void MPT_ChkMeasureADC::UpdateCharParams(const utl_IPinML& iPins)
{
	

}
void MPT_ChkMeasureADC::TaskSetup(const utl_IPinML& iPins)
{
	
	
}
/************************************begin************************************************/

/********************************************************************************
bool MPT_ChkMeasureADC::MeasureADC(const utl_IPinML& iPins) 
*********************************************************************************/
bool MPT_ChkMeasureADC::MeasureADC(const utl_IPinML& iPins) 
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
   double 	tight_specLo = 0.0;
   double	tight_specHi = 0.0;
   double       Tight_range_Lo = 0.0;
   double       Tight_range_Hi = 0.0;	
	
   increment_value = 0;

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

   for (testPoint = 0; testPoint < Adc_num_pts; testPoint++){
      test_pt[testPoint] = (double(Adc_Low_pt + step_size * testPoint)); //add an element
   }
 
   PinGroupFilter filtOnePinPerPe(iPins, MPT_MAX_PINS_PER_PE); // use pin filter to get one pin per PE for testing.
   utl_IPinML pinGrpOnePinPerPe(filtOnePinPerPe.PinMLGroup());
   
   if(pinGrpOnePinPerPe.GetNumPins() > 0){
      //setup path to adc
      status &= dcvUtil->connectCalBusToBackplane(pinGrpOnePinPerPe, TornadoDcvUtil::CAL_BUS_CONNECT);
      status &= dcvUtil->connectPpmutoCalBus(pinGrpOnePinPerPe, TornadoDcvUtil::PPMU_CONNECT);
      status &= dcvUtil->connectPpmuBustoPeCalBus(pinGrpOnePinPerPe, TornadoDcvUtil::PPMU_DISCONNECT_EF_AND_ES);
      status &= dcvUtil->connectCalBusToBackplane(pinGrpOnePinPerPe, TornadoDcvUtil::CAL_BUS_CONNECT);

      CageIPinMLMap cagePinGrpMap(filtOnePinPerPe.CagePinMLGroupMap()); // pins sorted by cage
      CageIPinMLMap::iterator cageItr;
      for ( testpointIndex = 0; testpointIndex < Adc_num_pts; testpointIndex++)
      {
         for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++) {  //loop through all cages under test
            utl_IPinML thisCageIPinMl = ((*cageItr).second); // this contains all the pins for this cage
            unsigned int gpmuSlot = ((*cageItr).first) ? SECOND_THCTL_SLOT : FIRST_THCTL_SLOT;

            // force THCTL voltage 
            status &= ForcePmuVoltage(gpmuSlot, test_pt[testpointIndex]);
            increment_value = increment_value + 100 * testpointIndex;
	 
            TIME.Wait(100e-6);
            status &= AcquireAndLogData(
               thisCageIPinMl,
               test_pt[testpointIndex],
               adcRange,
               increment_value,
               specLo,
               specHi,
               tight_specLo,
               tight_specHi,
               Tight_range_Lo,
               Tight_range_Hi);
            DisconnectPmu(gpmuSlot);
         }
      }//for(testpoint)
   }
   status &= dcvUtil->init(pinGrpOnePinPerPe); //opens all relays
   return status;
}

/****************************************************************************************

bool MPT_ChkMeasureADC::AcquireAndLogData(const utl_IPinML& ThisCagePinMl,double testpoint, 
double Lowrange,double Highrange)

******************************************************************************************/

bool MPT_ChkMeasureADC::AcquireAndLogData(const utl_IPinML& onePinPerPe, double testpoint,
					  int adcRange, int increment_value,double specLo,
					  double specHi,double tight_specLo,double tight_specHi,
					  double Tight_range_Lo,double Tight_range_Hi	)
{
	unsigned int NumSamples = 1024;
	int    slot;
	int    chan;
	char   dlogMsg[128];
	double measVolts = 0.0;
	double high_Limit;
	double low_Limit;

	FloatS1D results(onePinPerPe.GetNumPins());
	FloatS1D simResults(onePinPerPe.GetNumPins(), testpoint);
	int     test_id  = 0;   // test id	
	char	comment1[128];
	bool	status = TRUE;

        if(adcRange == LTXC::MP1::ADC_GAIN_I){
	  dcvUtil->readADCCurrentMeasure(onePinPerPe, NumSamples, results, simResults);
	}else{
	  dcvUtil->readADCVoltageMeasure(onePinPerPe, NumSamples, results, simResults);
        }

	if (results.GetSize()== 0)
	{
		snprintf(dlogMsg, sizeof(dlogMsg), "No Data from ADC for Checker " );
		DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
		dlog->DLogFailMessage(slot, chan, test_id + 12, "ADC transfer checker ", 
                                            "Failed to get checker ADC.");
	}
	else // log the data
	{
		
		utl_IPinMLIter pinItr;
		utl_IRFloatS1DIter valueItr(results, pinItr);
		 
		for(pinItr = onePinPerPe.Begin();!pinItr.End();++pinItr)
		{
		   slot = (*pinItr).GetBoardSlot();
		   chan = (*pinItr).GetBoardChannel();
		   measVolts = *valueItr;

		   if (( measVolts<= Tight_range_Hi) && (measVolts >= Tight_range_Lo))
		   {
		      high_Limit = testpoint + tight_specHi;
		      low_Limit =  testpoint + tight_specLo;
		   }else{
		      high_Limit = testpoint + specHi;
		      low_Limit =  testpoint + specLo;
		   }
		   // log ADC data here
		   snprintf(comment1, sizeof(comment1), "ADC measured value for %f",testpoint);
     
		   status &= dlog->DLog(
					/* testID   */ test_id+increment_value,
					/* slot     */ slot,
					/* chan     */ chan,
					/* value    */ measVolts,
					/* expected */ testpoint,
					/* loLim    */ low_Limit,
					/* hiLim    */ high_Limit,
					/* scaling  */ DCV::DLOG_SCALE_NONE,
					/* units    */ DCV::DLOG_UNIT_VOLT,
					/* comment  */ comment1,
					/* digits   */ 3);
		   
		}
		return status;
	}
	return status;
}
void MPT_ChkMeasureADC::TaskCleanup(const utl_IPinML& iPins)
{

}
/*####################################################################################
	
	Methods for vref2 measurement

######################################################################################*/
MPT_ChkMeasureVref2::MPT_ChkMeasureVref2()
{
		dlog->useRegistry(MPT_ck_Registry);
}
MPT_ChkMeasureVref2::~MPT_ChkMeasureVref2()
{

}
/****************************************************************************************
	1.  connect Vref/2 to THCTL via the cal Bus (One per board)
	2. Measure Voltage with THCTL
	3. Disconnect
****************************************************************************************/
bool MPT_ChkMeasureVref2::MeasureVref2(const utl_IPinML& iPins)
{
	
   bool	status = TRUE;
   int 			test_id  = 0;   // test id
   char			comment1[128];
   int 			increment_value = 0;
   double 		measureVoltage;
   double 		expected = 2.048;
   double 		low_Limit = 1.900;
   double 		high_Limit = 2.100;
   unsigned int data = 0; 
   bool simMode = UTL_SYSTEMDIAG::IsSimulationMode();
   dcvUtil->connectResistorToCalBus(iPins,TornadoDcvUtil::CAL_RESISTOR_DISCONNECT,TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS);

   PinGroupFilter filtGrpByPe(iPins, dcvUtil->MPT_NUM_CHANNELS_PER_PE);
   CageIPinMLMap cagePinGrpByPEMap(filtGrpByPe.CagePinMLGroupMap());
   for (CageIPinMLMap::iterator cageItr = cagePinGrpByPEMap.begin(); cageItr!= cagePinGrpByPEMap.end(); cageItr++ )
   {
      unsigned int thctlSlot = ((*cageItr).first) ? SECOND_THCTL_SLOT : FIRST_THCTL_SLOT;

   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_BHF_DHF_N", false);
   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_BLF_DLF_N", false);
   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "VHS_BHS_N", false);
   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MLF_BLF_N", false);
   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHF_N", false);
   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHG_N", false);
   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", false); 

   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "VHF_BHF",   false);
   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_VLS_VLF_N", false);
   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "R_VLF_BLF",   false);
   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "R_VLF_GND",   false);

   }

   //wait 100 usecs
   TIME.Wait(100e-6);

   // Log test title
   SlotIPinMLMap slotPinGrpByPEMap(filtGrpByPe.SlotPinMLGroupMap());
   SlotIPinMLMap::iterator slotItr;
   utl_IPinML ThisSlotPinMl;
   Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

   // Define HWContext and register once, before writing to registers.
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());

   //open all switch ctl bits 
   for (slotItr = slotPinGrpByPEMap.begin(); slotItr!= slotPinGrpByPEMap.end(); slotItr++ )
   {
      ThisSlotPinMl =((*slotItr).second); // this contains all the pins for this slot
      Core::Resource perSlotgroupRsrc(ThisSlotPinMl.GetFilteredTesterBusResource());

      for (Core::SegmentRsrcIter sItr(perSlotgroupRsrc); !sItr.atEnd(); ++sItr)
      {
         // Push resource into the hardware context for access.
         Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
         reg.setResource(hwc.getResource());
         data = (CAL_SWITCH_CTL_BD_CHF_WE |
         CAL_SWITCH_CTL_BD_CHS_WE  );

         reg.write(CAL_SWITCH_CTL, data);
      }
   }
		

   PinGroupFilter filtOnePinPerPe(iPins, 1);
   CageIPinMLMap cagePinGrpMap(filtOnePinPerPe.CagePinMLGroupMap()); // pins sorted by cage
   CageIPinMLMap::iterator cageItr;
   for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++) {  //loop through all cages under test
      utl_IPinML thisCageIPinMl = ((*cageItr).second); // this contains all the pins for this cage
      unsigned int gpmuSlot = ((*cageItr).first) ? SECOND_THCTL_SLOT : FIRST_THCTL_SLOT;

      PinGroupFilter filtGrpByBoard(thisCageIPinMl,84);
      SlotIPinMLMap slotPinGrpByBoardMap(filtGrpByBoard.SlotPinMLGroupMap());

      // get per slot PinML 
      for (slotItr = slotPinGrpByBoardMap.begin(); slotItr!= slotPinGrpByBoardMap.end(); slotItr++ )
      {
         ThisSlotPinMl =((*slotItr).second); // this contains all the pins for this slot 
         // connect to Cal bus
         status &= dcvUtil->connectCalBusToBackplane(ThisSlotPinMl,TornadoDcvUtil::CAL_BUS_CONNECT );  
         status &= dcvUtil->connectResistorToCalBus(ThisSlotPinMl, TornadoDcvUtil::CAL_RESISTOR_10K_OHM,TornadoDcvUtil::VREF2_AND_SENSE_FLOAT);

         // measure the vref2 voltage with the help of THCTL for each slot
         utl_IPinMLIter pinItr;
         Core::Resource perSlotgroupRsrc(ThisSlotPinMl.GetFilteredTesterBusResource());
         //iterate per resource which is filtered one per slot
         for (Core::RsrcItemIter rItr(perSlotgroupRsrc); !rItr.atEnd(); ++rItr)
         {
            int slot = rItr.getSlotId();  
            int chan = rItr.getInstrRelativeId();
            // Push resource into the hardware context for access.
            Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
            reg.setResource(hwc.getResource());
            data |= CAL_LOAD_CTL_RCAL_LOAD_SWS_WE;
            reg.write(CAL_LOAD_CTL, data);
            status &= MeasurePmuVoltage(hwc, gpmuSlot,measureVoltage);
            if(simMode) measureVoltage = expected;
            // Vref is supposed to be 2.048 volts
            sprintf(comment1, "Vref/2 measured value for slot : %d" ,slot );
            //dlog->DLog(test_id + increment_value, slot,chan, measureVoltage,0.0,1.900, 2.100,DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment1);
            status &= dlog->DLog(
               /* testID   */ test_id+increment_value,
               /* slot     */ slot,
               /* chan     */ chan,
               /* value    */ measureVoltage,
               /* expected */ expected,
               /* loLim    */ low_Limit,
               /* hiLim    */ high_Limit,
               /* scaling  */ DCV::DLOG_SCALE_NONE,
               /* units    */ DCV::DLOG_UNIT_VOLT,
               /* comment  */ comment1,
               /* digits   */ 3);
            increment_value+=100;
         }
         //cleanup
         dcvUtil->connectCalBusToBackplane(ThisSlotPinMl,TornadoDcvUtil::CAL_BUS_DISCONNECT );
         dcvUtil->connectResistorToCalBus(ThisSlotPinMl, TornadoDcvUtil::CAL_RESISTOR_DISCONNECT,TornadoDcvUtil::RESISTOR_LOW_DEFAULT); 
      }
      // these are set as part of measurePmu and need to be opened
      UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "O_MLF_BLF_N", false);
      UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "O_MHF_BHF_N", false);
      UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "O_MHF_BHG_N", false);
   }

   return status;// ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//  cleanup 
void MPT_ChkMeasureVref2::TaskCleanup(const utl_IPinML& iPins)
{
	TIME.Wait(100e-6);
	//DisconnectPmu(); //TODO
	TIME.Wait(100e-6);
}
void MPT_ChkMeasureVref2::TaskSetup(const utl_IPinML& iPins)
{
	
	
}


/*####################################################################################
	
	Methods for resistor measurement

######################################################################################*/

MPT_ChkMeasureResistor::MPT_ChkMeasureResistor()
{
	dlog->useRegistry(MPT_ck_Registry);
	test_id  = 0;   // test id	
	increment_value = 0;
	slot = 0;
	chan = 0;
	ForceVoltage = 2.0;
}
//virtual destructor
MPT_ChkMeasureResistor::~MPT_ChkMeasureResistor()
{

}
/****************************************************************************
resistance value ohms (10,100,1k,10k,100k)
for each of the five resistors (boards run in parallel):
1. Connect calibation resistor on cal Bus
2. Force Voltage through resistor using PPMU
3. Measure resultant current using the PPMU/ADC
4. Calculate resistor value (R=FV/MI)
5. Disconnect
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
**********************************************************************************/
bool MPT_ChkMeasureResistor::MeasureResistors(const utl_IPinML& iPins)
{
   char comment[128];
   increment_value = 0;
   
   int calResIdx;
   double resistorValue = 0.0;
   double currentForceValue = 0.0;
   double currentRange = 0.0;
   TornadoDcvUtil::TornadoResistorHighConnections highConnection;
   TornadoDcvUtil::TornadoResistorLowConnections lowConnection;

   //select one pin per PE for testing
   PinGroupFilter filtOnePinPerSlot(iPins, MPT_MAX_PINS_PER_SLOT);
   utl_IPinML onePinPerSlot(filtOnePinPerSlot.PinMLGroup());
   
   for(calResIdx = TornadoDcvUtil::CAL_RESISTOR_MIN_INDEX; calResIdx < TornadoDcvUtil::CAL_RESISTOR_MAX_INDEX; calResIdx++){
      
      switch(calResIdx){
      case TornadoDcvUtil::CAL_RESISTOR_10_OHM://40mA
	 sprintf(comment, "10 OHM Resistor measured value" );
	 resistorValue = 10.0;
	 currentForceValue = 25.0e-3;
	 currentRange = 38.0e-3;
	 break;
	
      case TornadoDcvUtil::CAL_RESISTOR_100_OHM://4mA
	 sprintf(comment, "100 OHM Resistor measured value" );
	 resistorValue = 100.0;
	 currentForceValue = 2.5e-3;
	 currentRange = 3.8e-3;
	 break;
	 
      case TornadoDcvUtil::CAL_RESISTOR_1K_OHM://400uA
	 sprintf(comment, "1000 OHM Resistor measured value" );
	 resistorValue = 1.0e3;
	 currentForceValue = 250.0e-6;
	 currentRange = 380.0e-6;
	 break;
	 
      case TornadoDcvUtil::CAL_RESISTOR_10K_OHM://40uA
         sprintf(comment, "10K OHM Resistor measured value" );
	 resistorValue = 10.0e3;
	 currentForceValue = 25.0e-6;
	 currentRange = 38.0e-6;
	 break;
	 
      case TornadoDcvUtil::CAL_RESISTOR_100K_OHM://4uA
	 sprintf(comment, "100K OHM Resistor measured value" );
	 resistorValue = 100.0e3;
	 currentForceValue = 2.5e-6;
	 currentRange = 3.8e-6;
	 break;
      
      default:
	 return false;
      }
      
      highConnection = (TornadoDcvUtil::TornadoResistorHighConnections)calResIdx;
      lowConnection = TornadoDcvUtil::BD_CAL_LF_GND_AND_SENSE_FLOAT;

      //connect resistor to cal bus
      dcvUtil->connectResistorToCalBus(onePinPerSlot, highConnection, lowConnection);
 
      ResistorLogData(onePinPerSlot, comment, currentForceValue, currentRange, resistorValue);

      //Disconnect the resistor
      dcvUtil->connectResistorToCalBus(onePinPerSlot,TornadoDcvUtil::CAL_RESISTOR_DISCONNECT,TornadoDcvUtil::RESISTOR_LOW_DEFAULT);	
   }
   return status;
}

void MPT_ChkMeasureResistor::InitParams(const utl_IPinML& iPins)
{
}

void MPT_ChkMeasureResistor::UpdateCharParams(const utl_IPinML& iPins)
{
}


/****************************************************************************

bool MPT_ChkMeasureResistor::DisconnectResistors(const utl_IPinML& Pins)

******************************************************************************/
bool MPT_ChkMeasureResistor::DisconnectResistors(const utl_IPinML& iPins)
{
		//status = dcvUtil->connectPpmutoCalBus(iPins,TornadoDcvUtil::PPMU_DISCONNECT);//disconnect PPMU from calbus
		return status;
	
}
void MPT_ChkMeasureResistor::TaskCleanup(const utl_IPinML& iPins)
{
   dcvUtil->init(iPins);	
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));
}
void MPT_ChkMeasureResistor::TaskSetup(const utl_IPinML& iPins)
{
   dcvUtil->init(iPins);	
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));

   //Default state of hardware with new firmware is with Driver enabled - not sure if that is correct/desired 
   //behavior. This insures it's not connected to the pin for now.
   DIGITAL.SetDriveMode(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DRV_MODE_OFF);
   DIGITAL.SetDriveState(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DRV_STATE_OFF);
   DIGITAL.Disconnect(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DCL_TO_DUT);
}
/**********************************************************************************************
void MPT_ChkMeasureResistor :: ResistorLogData(const utl_IPinML& iPins,
								TornadoDcvUtil::TornadoResistorHighConnections highconnection,
									TornadoDcvUtil::TornadoResistorLowConnections lowconnection,char* comment) 
********************************a****************************************************************/
void MPT_ChkMeasureResistor :: ResistorLogData(const utl_IPinML& iPins,
					       char* comment,
					       double currentForceValue,
					       double iRange,
					       int resistorValue) 
{
   double resistanceMeasValue;
   double exp = 0.0;
   double specLo = 0.0;
   double specHi = 0.0;
   double minLimit = 0.0;
   double maxLimit = 0.0;
   FloatM1D result;
   int TwoPoints = 2;
   double expect = 0.0;
   double currentForceArray[2] ;
   double measureVoltArray[2];
   int DeltaLoop;
   int numSamples = 512;
   double simVal = 1.5;
   bool simMode = UTL_SYSTEMDIAG::IsSimulationMode();

   UTL::FloatM1D measuredCurrentValue;

   currentForceArray[0] = currentForceValue;
   currentForceArray[1] = -currentForceValue;

   DiagSupportLib::GetTaskLimits("ResistorSpecPercent", exp, specLo, specHi, 0.0, -10.0, 10.0);
   
   maxLimit = resistorValue + ((specHi/100.0)*resistorValue);
   minLimit = resistorValue + ((specLo/100.0)*resistorValue);
    
   double relaySettlingDelay = 0.5e-3;  //need to find real value
   double dutSettlingDelay   = 0.5e-3;  //need to find real value

   PinGroupFilter filtOnePinPerSlot(iPins, MPT_MAX_PINS_PER_SLOT);// use pin filter to get one pin per slot for testing.
      utl_IPinML onePinPerSlot(filtOnePinPerSlot.PinMLGroup());
      
      int numPins = onePinPerSlot.GetNumPins();
      if(numPins > 0){
	 FloatS1D adcResults(numPins);
	 FloatS1D simResults(numPins, simVal);      

	 //connect ppmu to cal bus
	 dcvUtil->connectPpmutoCalBus(onePinPerSlot, TornadoDcvUtil::PPMU_CONNECT);
	 dcvUtil->connectPpmuInternaltoPpmuBus(onePinPerSlot, TornadoDcvUtil::PPMU_CONNECT_INT_EF);

	 VI.Gate(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), VI_GATE_OFF_LOZ);
	 VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), VI_TO_DUT, VI_MODE_LOCAL);

	 // take two measurements over a close linear range 
	 for ( DeltaLoop = 0; DeltaLoop < TwoPoints; DeltaLoop++)
	 {
	    UTL::FloatM FLM_testPt(expect);
	    
	    //force current with PPMU
	    VI.SetMeasureIRange(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), iRange);
	    VIDIAG.ForceDCV(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()),//pins
		     VI_FORCE_I,//force type
		     currentForceArray[DeltaLoop],//value
		     iRange,//current force range
		     MAX_VCLAMP, 
		     MIN_VCLAMP
		     );
	    TIME.Wait(relaySettlingDelay);
 	    VI.Gate(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), VI_GATE_ON);
	    TIME.Wait(dutSettlingDelay);
	    VI.SetMeasureIRange(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), iRange);//this should not be needed

	    //measure voltage with ADC
	    dcvUtil->readADCVoltageMeasure(onePinPerSlot, numSamples, adcResults, simResults);

         //if(debug){
//  	       PpmuRegisterDump(onePinPerSlot);
//  	       PpmuDacReferenceDump(onePinPerSlot);
	 //   PpmuCalfactorDump(onePinPerSlot);
         //}

	    utl_IPinMLIter pinItr;
	    utl_IRFloatS1DIter valueItr(adcResults, pinItr);
	    
	    for (pinItr = onePinPerSlot.Begin(); !pinItr.End(); ++pinItr) {
	       int slot = (*pinItr).GetBoardSlot();
	       int chan = (*pinItr).GetBoardChannel();

	       measureVoltArray[DeltaLoop] = *valueItr;
	  
	       if( DeltaLoop == TwoPoints - 1 )
	       {
		  resistanceMeasValue = (measureVoltArray[0] - measureVoltArray[1])/(currentForceArray[0] - currentForceArray[1]);
		  
		  if(simMode) resistanceMeasValue = resistorValue;

//  		  std::cout<<"I0 = "<<currentForceArray[0]<<"  I1 = "<<currentForceArray[1]<<"  M0 = "<<measureVoltArray[0]<<"  M1 = "<<measureVoltArray[1]<<std::endl;		  

		  // logging resistor values
		  dlog->DLog(test_id + increment_value, slot, chan, resistanceMeasValue, resistorValue,
			     minLimit, maxLimit, DLOG_SCALE_NONE, DLOG_UNIT_OHM, comment);
            }
         }
         increment_value+=100;
	 }//delta loop
	 //cleanup
	 //Disconnect FI
	 VIDIAG.ForceIDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), 0.0);
	 VI.Gate(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), VI_GATE_OFF_LOZ);
	 VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()));
	 dcvUtil->connectPpmutoCalBus(onePinPerSlot, TornadoDcvUtil::PPMU_DISCONNECT);
	 dcvUtil->connectPpmuInternaltoPpmuBus(onePinPerSlot, TornadoDcvUtil::PPMU_DISCONNECT_INT_EF);
	 dcvUtil->resetAdcInput(onePinPerSlot);
      }//numpins
}


