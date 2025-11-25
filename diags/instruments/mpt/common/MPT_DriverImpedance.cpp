//***************************************************************************
//* (c) Copyright 2013, LTX-Credence Corporation                            *
//*   This computer program includes Confidential, Proprietary Information  *
//*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
//*   writing by LTX-Credence, you have no license to use or exploit this   *
//*   program, and all use, disclosure, and/or reproduction is prohibited   *
//*   unless authorized in writing by an officer of LTX-Credence.           *
//*   All Rights Reserved.                                                  *
//***************************************************************************
//
/// \file     MTP_.DriverImpedance.cpp
/// \brief    MTP Driver Impedance Tasks
//
// History:
//            2013/09/08  -nbg- Created.
//***************************************************************************
#include <iostream>
#include <math.h>
#include "MPT_DriverImpedance.h"  //class definition.
#include "instruments/mpt/common/MPTDiagUtil.h"
#include "instruments/mpt/common/MPT_LevelsUtil.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"
#include "../cal//MPT_CalSupport.h" //InitCalData()
#include "MptPpmuTestSupport.h"
#include "UnisonDiagnosticDrivers.h"
// These header files include various API's useful for diagnostics.
#include "../cal/MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry
#include "../verify/MPT_Verify_TestID_Registry.h"  // for MPT_verify_Registry
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "support_lib/port_support/PortRsrcIter.h"

using namespace LTXC;
using namespace DCV;  //for DLOG
using namespace DCVAPI;
// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
//static bool
//debugPrint() {
   // static causes local variable to be "set on first call".
   // After first call, change this variable in the debugger
   //static bool debug_enable = (getenv("MPT_PPMU_VOLTAGE_FORCE") != 0);
   //return debug_enable;
//}

//-----------------------------------------------------------------------//
//               START DRIVER IMPEDANCE MEASUREMENT                                //
//-----------------------------------------------------------------------//
/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void
MPT_DriverImpedance::InitParams(const utl_IPinML& iPins) {

   DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", TaskMode, 0);
   DCVAPI::DiagSupportAPI::GetTaskParameter("Imp_high_pt", Imp_high_pt, 1.5);
   DCVAPI::DiagSupportAPI::GetTaskParameter("Imp_low_pt", Imp_low_pt, -0.5);
   DCVAPI::DiagSupportAPI::GetTaskParameter("Imp_num_pts", Imp_num_pts, 4);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.


void
MPT_DriverImpedance::TaskSetup(const utl_IPinML& iPins) {
}
/***********************************************************************************************
1. Set Drive HIGH at 1.0V.
2. Force voltage test point 1(V1) with PPMU.
3. Measure resultant current(I1) with PPMU.
4. Force voltage test point 2(V2) with PPMU.
5. Measure resultant current(I2) with PPMU.
6. Disconnect.
7. Driver Output Impedance = (V2-V1)/(I2-I1).
8. Calculate offset correction value and store in register and cal data strucure.
****************************************************************************************************/

LTXC::DCVAPI::DiagStatus
MPT_DriverImpedance::Execute(const utl_IPinML& iPins)
{
   using namespace std;
   using namespace UTL;
   using namespace PHX_MP1::SEG1::PAT;
   MPTLevelsUtil  *levelsUtil;
   bool dlogPassed(true);
   levelsUtil = MPTLevelsUtil::getInstance();
   //	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
   bool simMode = 	UTL_SYSTEMDIAG::IsSimulationMode();
   double expectedImp = 48.5; //ohms
   UTL::FloatM simResult(expectedImp);
   FloatM1D V1_results(iPins.GetNumPins());
   FloatM1D V2_results(iPins.GetNumPins());
   std::vector<std::vector<double> > accumulator; // two dimensional vector array
   std::vector<int> slotVec;
   std::vector<int> chanVec;
   std::vector<double> searchVec;
   int tstPtIndex = 0;
   char comment1[128];
   double test_id = 0, increment_value = 100;
   utl_IPinML pin;
   int wrData = 2;
   double		exp = 0.0;
   double 		specLo = 0.0;
   double 		specHi = 0.0;
   double 		tight_specLo = 0.0;
   double 		tight_specHi = 0.0;
   double 		Tight_range_Lo = 0.0;
   double		Tight_range_Hi = 0.0;
   double currF_buffer[2];
   double expect = 0.0;
   bool status = false;
   double high_Limit;
   int slot,chan;
   double measImp;
   double low_Limit;
   int vectorIndex = 0;
   double iRange = 100.0e-3;
   currF_buffer[0] = 10.0e-3;  // 10 mA
   currF_buffer[1] = -10.0e-3; // -10mA
   int reg_offset = 0;
   int reg_offset_limit = 32;
   int number_of_pins_per_board = MPT_MAX_PINS_PER_SLOT;
   std::vector<double> allImpData;
   int count = 0;
   int outerLoop = 0;
   int minIdx = 0;
   int actualIndex = 0;
   std::vector<unsigned int> minIdxVec;
   double difference;
   double next_value;
   MptImpedanceCalfactors ImpCalData;
   std::vector<double> measData ;
   std::vector<double >trueImpVec;
   std::vector<double> expect1D; //std::vector double for expected values
   // don't run if no pins are configured
   if (iPins.GetNumPins() > 0)
   {
      number_of_pins_per_board = iPins.GetNumPins();
      utl_IPinMLIter pinItr;
      utl_IRFloatM1DIter V1_valueItr(V1_results, pinItr);
      utl_IRFloatM1DIter V2_valueItr(V2_results, pinItr);
      // set driver VIH level tp 1.5 volts
      levelsUtil->set_pinConfiguration(iPins,wrData);
      PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
      DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
      DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
      DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
      status = levelsUtil->SetDriverLevels(iPins,MPTLevelsUtil::VIH,1.5);
      DiagSupportLib::GetTaskLimits("TightImpLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
      DiagSupportLib::GetTaskLimits("WideImpLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);
      DiagSupportLib::GetCharParameter("Tight_range_Lo",	Tight_range_Lo);
      DiagSupportLib::GetCharParameter("Tight_range_Hi",	Tight_range_Hi);
      DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", TaskMode);

      if(TaskMode == 1) //cal
      {
         GenericDlog::useRegistry(MPT_cal_Registry);
         ImpCalData.MptInitCal(iPins); //initialize and load calfactors
         ImpCalData.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusDataMix());
      }
      if (TaskMode == 2)//verify
      {
         GenericDlog::useRegistry(MPT_vrf_Registry);
         reg_offset_limit = 1; // single loop read only
      }
      GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

      dcvUtil->connectPpmutoCalBus(iPins, TornadoDcvUtil::PPMU_CONNECT);
      dcvUtil->connectPpmuInternaltoPpmuBus(iPins, TornadoDcvUtil::PPMU_CONNECT_INT_EF);
      VIDIAG.ForceIDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), 0.0, iRange);
      VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_TO_DUT, VI_MODE_LOCAL);
      VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_ON);
      UTL::FloatM FLM_testPt(expect);

      for (int registerValue = reg_offset;registerValue < reg_offset_limit; registerValue++)
      {
         if (TaskMode == 1)
         {
	    // If calibration
            // Get HW context
            Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register  &reg(hwc.getRegister());

            for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
            {
               Core::HWContext::ResourcePusher pushit(hwc, *segItr);
               reg.setResource(hwc.getResource());

	       int peicRev((reg.read(PE_CEN_CHIP_ID) & PE_CEN_CHIP_ID_DIE_REV) >> PE_CEN_CHIP_ID_DIE_REV_OFFSET);
	       if (peicRev == 7)
		   reg.write(PE_CH_ANALOG_CTL_REV7,
			     PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ_WE |
			     (registerValue << PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ_OFFSET));
	       else
		   reg.write(PE_CH_ANALOG_CTL,
			     PE_CH_ANALOG_CTL_R_OUT_ADJ_WE |
			     (registerValue << PE_CH_ANALOG_CTL_R_OUT_ADJ_OFFSET));
            }
         }
         for (tstPtIndex = 0; tstPtIndex < 2; tstPtIndex++)
         {
            VI.SetClampsV(UTL_GetPinMLFromPgid(iPins.GetPgid()), 3.0, -1.0);

            VIDIAG.ForceIDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), currF_buffer[tstPtIndex], iRange);
            if (tstPtIndex == 0)
               VI.MeasureVAverage(UTL_GetPinMLFromPgid(iPins.GetPgid()), V1_results, FLM_testPt);
            else
               VI.MeasureVAverage(UTL_GetPinMLFromPgid(iPins.GetPgid()), V2_results, FLM_testPt);
         }

         for(pinItr = iPins.Begin();!pinItr.End();++pinItr)
         {
            if(registerValue != 0)
            {
            }
            else
            {
               slot = (*pinItr).GetBoardSlot();
               chan = (*pinItr).GetBoardChannel();
               slotVec.push_back(slot);
               chanVec.push_back(chan);
            }
            measImp = (*V1_valueItr - *V2_valueItr)/(2*currF_buffer[0] );
            if(TaskMode == 1)
            {
               //measData.push_back(measImp);
               allImpData.push_back(measImp);
            }
            if(TaskMode == 2)
            {
               measData.push_back(measImp);
               //allImpData.push_back(measImp);
            }
         }
      } // registerValue

      if(TaskMode == 1)
      {
         for( outerLoop = 0; outerLoop <number_of_pins_per_board; outerLoop++)
         {
            //cout <<  "allImpData "<< allImpData.size()<<endl;

            for ( count = count+outerLoop; count <  allImpData.size(); count = count+number_of_pins_per_board)
            {
               minIdx++;
               //cout << "minIdx = "<< minIdx << endl;
               if(minIdx == 1)
               {
                  difference  = fabs(allImpData[count]- expectedImp);
                  // cout << "difference = "<< difference<< endl;
                  next_value = allImpData[count];
                  actualIndex = minIdx;
               }
               else
               {
                  if (difference  > fabs(allImpData[count]- expectedImp))
                  {
                     difference = fabs(allImpData[count]- expectedImp);
                     next_value = allImpData[count];  // the best value of impeddance
                                                      // close to 50 ohm
                     actualIndex = minIdx;
                  }
               }
            }
            // cout << "next_val = "<<next_val <<"  actualIndex" << actualIndex<<endl;
            trueImpVec.push_back(next_value);
            minIdxVec.push_back(actualIndex-1);
            actualIndex = 0;
            count = 0;
            minIdx = 0;
         }
      } // end  if(TaskMode == 1)

      unsigned int writeVal;
#if 0
      for(int index = 0; index < MPT_MAX_PINS_PER_SLOT; index++)
      {
         cout << " true impedance and index : = " << trueImpVec[index]<< "  " <<minIdxVec[index] <<endl;
      }
#endif
      pinItr = iPins.Begin();
      for (int counter = 0; !pinItr.End(); ++counter, ++pinItr)
      {
         if(TaskMode == 1)
         {
            measImp = trueImpVec[counter];
         }
         if(TaskMode == 2)
         {
            measImp = measData[counter];
         }
         chan = chanVec[counter];
         slot = slotVec[counter];
         if(TaskMode == 1)
            writeVal = minIdxVec[counter];

         // calculate limits
         if ((measImp <= Tight_range_Hi) && (measImp >= Tight_range_Lo))
         {
            high_Limit = expectedImp + tight_specHi;
            low_Limit =  expectedImp + tight_specLo;
         }
         else
         {
            high_Limit = expectedImp + specHi;
            low_Limit =  expectedImp + specLo;
         }
         // log impedance data here
         if(TaskMode == 1)
            snprintf(comment1, sizeof(comment1), "Driver register value is %d",writeVal);
         if(TaskMode == 2)
            //snprintf(comment1, sizeof(comment1), "Impedance value for verify");
            *comment1 = '\0';

         if(simMode) measImp = expectedImp;
         status &= dlog->DLog(
            /* testID   */ test_id+increment_value,
            /* slot     */ slot,
            /* chan     */ chan,
            /* value    */ measImp,
            /* expected */ expectedImp,
            /* loLim    */ low_Limit,
            /* hiLim    */ high_Limit,
            /* scaling  */ DCV::DLOG_SCALE_NONE,
            /* units    */ DCV::DLOG_UNIT_OHM,
            /* comment  */ comment1,
            /* digits   */ 3);

         if(TaskMode == 1)
         {
            ImpCalData.pinInfoStatusData1D[vectorIndex].slot = slot;
            ImpCalData.pinInfoStatusData1D[vectorIndex].chNum = chan;
            ImpCalData.pinInfoStatusData1D[vectorIndex].expect1D.push_back(writeVal); // write register value for the pin
            ImpCalData.pinInfoStatusData1D[vectorIndex].meas1D.push_back(measImp);
            //ImpCalData.pinInfoStatusData1D[vectorIndex].meas1D.push_back(measData[counter]);
            vectorIndex++;
         }
      }

      //cleanup
      //PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
      DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
      DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
      DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
      status &= dcvUtil->init(iPins);
      VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_OFF_LOZ);
      VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   }//if number of pins >0

   //calculate calfactors
   if (TaskMode == 1)//Cal
   {
#if 0
      for (int i = 0; i < MPT_MAX_PINS_PER_SLOT; i++)
      cout <<ImpCalData.pinInfoStatusData1D[i].expect1D[0] << endl;
#endif
      ImpCalData.MptCalcAndStoreCal();

      //Write cal factors to HW
      Core::HWContext hwc;
      const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
      for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
      {
	  MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));
	  Core::HWContext::ResourcePusher pushit(hwc, *portItr);
	  calData.factoryCal.impedance.writeDataToHw(hwc);
      }
   }

   return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

} // execute



// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void MPT_DriverImpedance::TaskCleanup(const utl_IPinML& iPins) {
   //if (debugPrint()) std::cout << "MPT_DriverImpedance::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void
MPT_DriverImpedance::UpdateCharParams(const utl_IPinML& iPins) {
   //if (debugPrint()) std::cout << "MPT_DriverImpedance::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
//  END PPMU VOLTAGE FORCE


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
