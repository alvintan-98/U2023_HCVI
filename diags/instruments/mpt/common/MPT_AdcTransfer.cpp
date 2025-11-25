
/*************************************************************************\
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// File:        AdcTransfer.cpp
//
// History:     11/25/2012 Ravi Mirakhur  Rev. 1.0  Created/
//
// Description:
// This A/D transfer code for the checker, verifier, and calibrator share
// quite a bit of code in a common base class.  In order to avoid many
// development complexities the code for all three is located in this one file.
//
#include <iostream>
#include<SYSTEMDiag.h>
#include <math.h>
#include "MPT_AdcTransfer.h"
#include "dev/PinGroupFilter.h"
#include "DcvPmu.h"
#include "hwaccess/HWContext.h" // for HWContext and Register

using std::vector;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace UTL;
using namespace DCV;
using namespace LTXC::PHX_MP1::SEG0::CPIN;
using namespace LTXC::PHX_MP1::SEG1::PAT;


// Show additional information in the dataviewer window,
static bool
	debugPrint()
	{
  	 // static causes local variable to be "set on first _ZN3UTL17ThctlBoardCalData12isCalibratedEjcall".
   	// After first call, change this variable in the debugger
   	static bool debug_enable = (getenv("LTXC_DEBUG_EXAMPLEVIDIAG") != 0);
  	 return debug_enable;
	}

/****************************************************************************
Description		: This is the constructor. All global data members are initialized here
Input  		 		: none
return 				:  none
comment 			: pointer to Datalog nethods and diagutil methods initilaized
****************************************************************************/

AdcTransferBase::AdcTransferBase()
{
	 g_meterInitialized = false;
	 sim_mode = UTL_SYSTEMDIAG::IsSimulationMode();
	 dlog = new GenericDlog();
	 dcvUtil = TornadoDcvUtil::getInstance();
	 status = false;
   if (debugPrint()) std::cout << "In the constructor of base class" << std::endl;
}

/****************************************************************************
Description 	: virtual destructor
Input  				: none
return 				:  none
comment 			: This method is over-ridden in the derived classes
****************************************************************************/

AdcTransferBase::~AdcTransferBase (void)
{

}

/****************************************************************************
Description 	: meter set up
Input  				: slot and simulated value of voltage
return 				:  actual measured voltage
comment 			: This methed is called before any meater measurements
****************************************************************************/

void AdcTransferBase::meter_setup (void)
{
    if (g_dcv_meter->meter_reset() == true)
    {
            g_meterInitialized =  true;
    }
}
/****************************************************************************
Description	: Execute method as interface to SMC Diag
Input  			: pin List
return 			: DiagStatus
comment 		: This method is over-ridden in the derived classes
****************************************************************************/

LTXC::DCVAPI::DiagStatus AdcTransferBase ::Execute(const utl_IPinML& Pins)
{
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}
/****************************************************************************
Description	: measure_meter_Volt method
Input  			: Slot, simulated value for returning in simulation
return 			: measured value as a double
comment 		: This method is used for measuring voltage
****************************************************************************/
double AdcTransferBase::measure_meter_Volt (int slot, double simulated_value)
{
    double m_resolution = 0.01;
		double measureVoltage;   // for simualtion we return simulated_value
	 	if (g_meterInitialized)
    {
				g_dcv_meter->ConnectDVMVoltage(slot);   // connect the meter	to the slot
        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, m_resolution);
     		 g_dcv_meter->make_meter_measurement(measureVoltage,simulated_value);
				 return measureVoltage;

    }
		return 0.0;
}

/****************************************************************************
Description	: ForcePmuVoltage - this method is used to force THCTL voltage
Input  			: pin List, testpoint, low and high range
return 			: status true or false
comment 		: This method selects teh cages(s) depending upon teh pinlist and
							applies voltage to one lost in each cage.
****************************************************************************/

//////////////////////////////////////////////////////////////////////////////
// per one cage
//bool AdcTransferBase::ForcePmuVoltage(const utl_IPinML& iPins,double testpoint, double Lorange,double Hirange)

bool AdcTransferBase::ForcePmuVoltage(const utl_IPinML& iPins,double testpoint)
{
	 bool status=true;
   int gpmuChan= 1;
   Core::Resource rsrc;
   unsigned int gpmuSlot = 0;
 	// ThctlBoardCalData pthctl;
   // get per cage PinML
   PinGroupFilter filtGrpByPe(iPins, dcvUtil->MPT_NUM_CHANNELS_PER_PE);
   CageIPinMLMap cagePinGrpByPEMap(filtGrpByPe.CagePinMLGroupMap());
   CageIPinMLMap::iterator cageItr;

   //iterate through each cage
   for (cageItr = cagePinGrpByPEMap.begin(); cageItr!= cagePinGrpByPEMap.end(); cageItr++ )
   {
      gpmuSlot = ((*cageItr).first) ? SECOND_THCTL_SLOT : FIRST_THCTL_SLOT;

			//if cal file for thctl exists then proceed otherwise raise a warning
			//flag

			if(g_pmu->is_pmu_calibrated(gpmuSlot))
			{


     	 // required for each cage
				//       g_pmu->init(gpmuSlot);

    		//   UTL_SYSTEMDIAG::SetVoltageForceConfig(gpmuSlot, 8.0, 16.0);
				//       UTL_SYSTEMDIAG::ForceVoltageDAC(gpmuSlot, 8.0, 16.0);
				//       UTL_SYSTEMDIAG::ForceVoltageDAC(gpmuSlot, 0.0, 16.0);
     	 	g_pmu->force(gpmuSlot, gpmuChan, testpoint, -16.0, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);//must come before 'close_relay_cal_bus'

      	UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BHS_BHF", true); //manually switch K41 (THCTL). Connects CalBus HS to CalBus HF.
      	UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BLS_BLF", true); //manually switch K44 (THCTL). Connects CalBus LS to CalBus LF.

//       UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "O_BHF_DHF_N", true);  //0x7000 -- see /vobs/diags/libdiags/thctl_DcvPmu/thctl_DcvPmu.cpp
//       UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "O_BLF_DLF_N", true);

//       UTL_SYSTEMDIAG::SetVoltageForceConfig(gpmuSlot, testpoint, -16.0);
//       g_pmu->set_measure_mode_voltage(gpmuSlot, gpmuChan, 10.0);
//       g_pmu->force(gpmuSlot, gpmuChan, testpoint, -16.0, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);//must come before 'close_relay_cal_bus'
     	 	g_pmu->close_relay_cal_bus(gpmuSlot, gpmuChan);//vhs_bhs, vhf_bhf, vls_bls, vlf_blf
       	UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "VHS_BHS_N", true); //0x80000
       	UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "VHS_VHF_N", false);
      	//	WaituSec(500);
     	 	TIME.Wait(500e-6);
      	g_pmu->gate_on(gpmuSlot, gpmuChan);

      	return status;
			}
			else
			{
				 std::cout << "Warning:  Unable to read calibration file:" << "for slot: " << gpmuSlot << std::endl;
					return false;
			}

		}
		return status;
}

//////////////////////////////////////////////////////////////////////////////
// per one cage
//bool AdcTransferBase::ForcePmuVoltage(const utl_IPinML& iPins,double testpoint, double Lorange,double Hirange)

bool AdcTransferBase::ForcePmuVoltage(unsigned int gpmuSlot,double testpoint)
{
   int gpmuChan= 1;

   //if cal file for thctl exists then proceed otherwise raise a warning
   //flag
   if(g_pmu->is_pmu_calibrated(gpmuSlot))
   {
      g_pmu->force(gpmuSlot, gpmuChan, testpoint, -16.0, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);//must come before 'close_relay_cal_bus'

      UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BHS_BHF", true); //manually switch K41 (THCTL). Connects CalBus HS to CalBus HF.
      UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BLS_BLF", true); //manually switch K44 (THCTL). Connects CalBus LS to CalBus LF.

      g_pmu->close_relay_cal_bus(gpmuSlot, gpmuChan);//vhs_bhs, vhf_bhf, vls_bls, vlf_blf
      UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "VHS_BHS_N", true); //0x80000
      UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "VHS_VHF_N", false);
      TIME.Wait(500e-6);
      g_pmu->gate_on(gpmuSlot, gpmuChan);

      return true;
   }
   else
   {
      std::cout << "Warning:  Unable to read calibration file:" << "for slot: " << gpmuSlot << std::endl;
      return false;
   }
}
////////////////////////////////////////////////////////////////////////////////////

bool AdcTransferBase::MeasurePmuVoltage(Core::HWContext &hwc, int gpmuSlot, double& voltage)
{
   UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "O_BHF_DHF_N", false);
   UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "O_BLF_DLF_N", false);
   UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "VHS_BHS_N", false);

   UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "O_MLF_BLF_N", true);
   UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "O_MHF_BHF_N", true);
   UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "O_MHF_BHG_N", true);

   // flush/dummy read before wait
   Core::Register &reg(hwc.getRegister());
   reg.setResource(hwc.getResource());
   reg.read(CAL_LOAD_CTL);

   TIME.Wait(5e-3);

   double meas_volts;
   g_pmu->measure(gpmuSlot, 1, &meas_volts);
   voltage = meas_volts;
   return true;
}

/****************************************************************************
Description	: DisconnectTHCTL
Input  			: pin List
return 			: none
comment 		: This method is to disconnect THCTL
****************************************************************************/
void AdcTransferBase :: DisconnectPmu(const utl_IPinML& iPins )
{
   int gpmuChan= 1;
   int gpmuSlot;
   PinGroupFilter filtGrpByPe(iPins, dcvUtil->MPT_NUM_CHANNELS_PER_PE);
   CageIPinMLMap cagePinGrpByPEMap(filtGrpByPe.CagePinMLGroupMap());
   CageIPinMLMap::iterator cageItr;
//    Core::Resource rsrc;
   for (cageItr = cagePinGrpByPEMap.begin(); cageItr!= cagePinGrpByPEMap.end(); cageItr++ )
   {
      gpmuSlot = ((*cageItr).first) ? SECOND_THCTL_SLOT : FIRST_THCTL_SLOT;

      g_pmu->open_relay_cal_bus(gpmuSlot, gpmuChan);//vhs_bhs, vhf_bhf, vls_bls, vlf_blf
      //need to remove and use gpmu driver to activate relays
      UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BHS_BHF", false); //manually switch K41 (THCTL). Connects CalBus HS to CalBus HF.
      UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BLS_BLF", false); //manually switch K44 (THCTL). Connects CalBus LS to CalBus LF.
//       UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "O_BHF_DHF_N", false);  //0x7000
//       UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "O_BLF_DLF_N", false);
//       UTL_SYSTEMDIAG::SetRelay(gpmuSlot, "VHS_BHS_N", false); //0x80000

      // required for each cage
      g_pmu->init(gpmuSlot);
   }
}

void AdcTransferBase :: DisconnectPmu(unsigned int gpmuSlot )
{
   int const gpmuChan(1);

   g_pmu->open_relay_cal_bus(gpmuSlot, gpmuChan);//vhs_bhs, vhf_bhf, vls_bls, vlf_blf
   //need to remove and use gpmu driver to activate relays
   UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BHS_BHF", false); //manually switch K41 (THCTL). Connects CalBus HS to CalBus HF.
   UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BLS_BLF", false); //manually switch K44 (THCTL). Connects CalBus LS to CalBus LF.

   g_pmu->gate_off(gpmuSlot, gpmuChan);
}

/****************************************************************************
Description	: setup method
Input  			: none
return 			: none
comment 		: This method is used for initial setup if any
****************************************************************************/
void AdcTransferBase::TaskSetup(const utl_IPinML& iPins)
{


}
/****************************************************************************
Description	: clenaup method
Input  			: none
return 			: none
comment 		: This method is called in the end after measurements are done
****************************************************************************/
void AdcTransferBase::TaskCleanup(const utl_IPinML& iPins)
{
	  // implementation in the derived class, iterate over slot and channel
		// put adequate delays between each call


	// 	g_dcv_meter->DisconnectDVM(slot);

	    //g_pmu->gate_off(slot, g_pmuChan1);
		  //g_pmu->disconnect_channel(slot, g_pmuChan1);
		  //g_pmu->gate_off(slot, g_pmuChan2);
		  //g_pmu->disconnect_channel(slot, g_pmuChan2);
		  //tester->WaituSec(1);



}
/****************************************************************************
Description	: SavecalDataToFile
Input  			: slot,channel,value to be saved to the file
return 			: status
comment 		: This method saves calibration data to a container and eventually
							to calfile
****************************************************************************/
void AdcTransferBase::SaveCalDataToFile(int slot,int channel, double value)
{
	// save to cal file
//	UTL::TornadoBoardCalData::FullList *cal =
	//tornadoCal.getcalObject(slot)->data();
	 //cal->adc->halfVref = voltage;
//	 calFileContainer = tornadoCal.getcalObject(slot)->data();  // pointer to
																															//calfile container object

}
/****************************************************************************
Description	: AcquireAndLogData
Input  			: pin List,testpoint,low and high range
return 			: status
comment 		: This method is used to acquire and log data. Overridden in the
							derived class
****************************************************************************/


bool AdcTransferBase::AcquireAndLogData(const utl_IPinML& ThisCagePinMl,double testpoint,
																						int increment_value,double specLo,
																						double specHi,double tight_specLo,double tight_specHi,
			double Tight_range_Lo,double Tight_range_Hi	)


{
		return false;

}
/****************************************************************************
Description	: CompareCaldata
Input  			: none
return 			: none
comment 		:  compare the cal data with data stored in cal file.
							This method is over-ridden in the derived classes
****************************************************************************/

void AdcTransferBase :: CompareCalData()
{


}

/****************************************************************************
Description	: MeasureResistors
Input  			: pin List
return 			: statusO_MLF_BLF
comment 		: This method us used to measure resistors and is over-ridden in the
							derived classes
****************************************************************************/

bool AdcTransferBase ::MeasureResistors(const utl_IPinML& Pins)
{
	return false;
}
/****************************************************************************
Description	: DisconnectResistors
Input  			: pin List
return 			: status
comment 		: This method is used to disconnect resistors after they have been
							measured and over-ridden in the derived classes
****************************************************************************/

bool AdcTransferBase ::DisconnectResistors(const utl_IPinML& Pins)
{
	return false;
}
/****************************************************************************
Description	: MeasureADC
Input  			: pin List
return 			: status
comment 		: This method is used to measure ADC. This method is over-ridden
							in the derived classes
****************************************************************************/

bool AdcTransferBase::MeasureADC(const utl_IPinML& Pins)
{
  return false;
}
bool AdcTransferBase::MeasureResistorsWithMeter(const utl_IPinML& iPins,int slot)
{
	char 	commentMsg[128];
	int calResIdx = 0;
	double resistance_value = 0;
	double range_resolution = 0;
	// fill the resolution arraY
// 	for (int j =0; j<5;j++)
// 	{
// 			range_resolution[j] = 0.00001*(pow(10,(j+1)));

// 	}

	/*************************************************************
	connect to individual resistors
	loop over the boards and 5 resistors per board
	 from pinML get the number of slots/boards
	*************************************************************/

	for(calResIdx = TornadoDcvUtil::CAL_RESISTOR_MIN_INDEX; calResIdx < TornadoDcvUtil::CAL_RESISTOR_MAX_INDEX; calResIdx++){
	   resistance_value = pow(10,(TornadoDcvUtil::CAL_RESISTOR_MAX_INDEX-calResIdx));
	   sprintf(commentMsg,"%1f OHM Resistor measured value",resistance_value /*pow(10,(calResIdx+1))*/);

	   switch(calResIdx)
	   {
	   case  TornadoDcvUtil::CAL_RESISTOR_10_OHM://40mA
	      range_resolution = 0.0001;
	      MeasureResistorAndLogData(iPins,slot,TornadoDcvUtil::CAL_RESISTOR_10_OHM,TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS,
					TornadoDcvUtil::CAL_BUS_CONNECT,DcvMeter::DCVM_100_OHM,DcvMeter::DCVM_FOUR_RES,range_resolution,commentMsg,resistance_value);
	      status = DisconnectResistors(iPins);
	      break;

	   case TornadoDcvUtil::CAL_RESISTOR_100_OHM://4mA
	      range_resolution = 0.001;
	      MeasureResistorAndLogData(iPins,slot,TornadoDcvUtil::CAL_RESISTOR_100_OHM,TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS,
					TornadoDcvUtil::CAL_BUS_CONNECT,DcvMeter::DCVM_1K_OHM,DcvMeter::DCVM_FOUR_RES,range_resolution,commentMsg,resistance_value);
	      status = DisconnectResistors(iPins);
	      break;

	   case TornadoDcvUtil::CAL_RESISTOR_1K_OHM://400uA
	      range_resolution = 0.01;
	      MeasureResistorAndLogData(iPins,slot,TornadoDcvUtil::CAL_RESISTOR_1000_OHM,TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS,
					TornadoDcvUtil::CAL_BUS_CONNECT,DcvMeter::DCVM_10K_OHM,DcvMeter::DCVM_FOUR_RES,range_resolution,commentMsg,resistance_value);
	      status = DisconnectResistors(iPins);
	      break;

	   case TornadoDcvUtil::CAL_RESISTOR_10K_OHM://40uA
	      range_resolution = 0.1;
	      MeasureResistorAndLogData(iPins,slot,TornadoDcvUtil::CAL_RESISTOR_10K_OHM,TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS,
					TornadoDcvUtil::CAL_BUS_CONNECT,DcvMeter::DCVM_100K_OHM,DcvMeter::DCVM_FOUR_RES,range_resolution,commentMsg,resistance_value);
	      status = DisconnectResistors(iPins);
	      break;

	   case TornadoDcvUtil::CAL_RESISTOR_100K_OHM://4uA
	      range_resolution = 1.0;
	      MeasureResistorAndLogData(iPins,slot,TornadoDcvUtil::CAL_RESISTOR_100K_OHM,TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS,
					TornadoDcvUtil::CAL_BUS_CONNECT,DcvMeter::DCVM_1M_OHM,DcvMeter::DCVM_FOUR_RES,range_resolution,commentMsg,resistance_value);
	      status = DisconnectResistors(iPins);
	      break;

	   default:
	      break;

	   }
	}
	return status;
}
/******************************************************************************************************************
bool AdcTransferBase :: MeasureResistorAndLogData(const utl_IPinML& iPins,int slot,
				 TornadoDcvUtil::TornadoResistorHighConnections highconnection,
			   TornadoDcvUtil::TornadoResistorLowConnections lowconnection,TornadoDcvUtil::TornadoCalBusConnections connectstate,
				 DcvMeter::Measure_Range measure_range,DcvMeter::Measure_Type measure_type,double resolution,char* commentMsg)
*********************************************************************************************************************/

bool AdcTransferBase :: MeasureResistorAndLogData(const utl_IPinML& iPins,int slot,
				 TornadoDcvUtil::TornadoResistorHighConnections highconnection,
			   TornadoDcvUtil::TornadoResistorLowConnections lowconnection,TornadoDcvUtil::TornadoCalBusConnections connectstate,
				 DcvMeter::Measure_Range measure_range,DcvMeter::Measure_Type measure_type,double resolution,char* commentMsg,double expected_res_val)
{


	return false;



}

bool AdcTransferBase :: CalculateStepsBuffer(double high_test_pt,double Low_test_pt,int number_test_pts,double *test_Buffer)
{
	double step_size;
	int testPoint;

	if (number_test_pts > 2)
	{
		step_size = ((high_test_pt) - (Low_test_pt)) / (number_test_pts - 1);
	}
  else
		step_size   = 0;

	test_Buffer[0] = Low_test_pt;
	test_Buffer[number_test_pts-1] = high_test_pt ;

	if (number_test_pts > 2)
	{
 		for (testPoint = 1; testPoint < number_test_pts -1; testPoint++)
 		{
			test_Buffer[testPoint] = (double(Low_test_pt + step_size * testPoint)); //add an element
		}

	}


	return false;


}


void AdcTransferBase :: ConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil)
{
	// TODO:  Implementation for this function seems to be missing.
	return ;

}

