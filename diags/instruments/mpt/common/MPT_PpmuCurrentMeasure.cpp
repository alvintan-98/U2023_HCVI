
/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     MTP_PpmuCurrentMeasure.cpp
/// \brief    MTP PPMU Current Measure Tasks
///
/////////////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <cmath>
#include "utl_PinML.h"               // for utl_IPinML
#include "MPT_PpmuCurrentMeasure.h"  //class definition.
#include "UDSDiagSupport.h"
#include "MPTDiagUtil.h"
#include "../cal/MPT_CalSupport.h" //InitCalData()
#include "MptPpmuTestSupport.h"  //DC specs and global vars
// These header files include various API's useful for diagnostics.

#include "genericDlog.h"              // for GenericDlog::
#include "../cal/MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry
#include "../verify/MPT_Verify_TestID_Registry.h"  // for MPT_verify_Registry
#include <SYSTEMDiag.h>  //for UTL_SYSTEMDIAG access
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "vi/diag/VIDiag.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace UTL;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool
debugPrint() {
   // static causes local variable to be "set on first call".
   // After first call, change this variable in the debugger
   static bool debug_enable = (getenv("MPT_PPMU_CURRENT_MEASURE") != 0);
   return debug_enable;
}


//-----------------------------------------------------------------------//
//               START PPMU Current MEASURE                              //
//-----------------------------------------------------------------------//
/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void
MPT_PpmuCurrentMeasure::InitParams(const utl_IPinML& iPins) {//GetTaskParameter gets value from xml
   if (debugPrint()) std::cout << "MPT_PpmuCurrentMeasure::InitParams(const utl_IPinML& iPins)" << std::endl;
   DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", TaskMode, 0);
   DCVAPI::DiagSupportAPI::GetTaskParameter("MI_high_pt", MI_high_pt, 20.0e-3);
   DCVAPI::DiagSupportAPI::GetTaskParameter("MI_low_pt", MI_low_pt, -20.0e-3);
   DCVAPI::DiagSupportAPI::GetTaskParameter("MI_num_pts", MI_num_pts, 4);
   DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
   DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
   DCVAPI::DiagSupportAPI::GetTaskParameter("DebugBitEnable", DebugBitEnable, 0x0);
   DCVAPI::DiagSupportAPI::GetTaskParameter("AddMeasDelay", AddMeasDelay, 0.0);
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void
MPT_PpmuCurrentMeasure::GetParams() {//GetCharParameter gets value from gui
   if (debugPrint()) std::cout << "MPT_PpmuCurrentMeasure::GetParams()" << std::endl;
   DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", TaskMode);
   DCVAPI::DiagSupportAPI::GetCharParameter("MI_high_pt", MI_high_pt);
   DCVAPI::DiagSupportAPI::GetCharParameter("MI_low_pt", MI_low_pt);
   DCVAPI::DiagSupportAPI::GetCharParameter("MI_num_pts", MI_num_pts);
   DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
   DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
   DCVAPI::DiagSupportAPI::GetCharParameter("DebugBitEnable", DebugBitEnable);
   DCVAPI::DiagSupportAPI::GetCharParameter("AddMeasDelay", AddMeasDelay);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void
MPT_PpmuCurrentMeasure::TaskSetup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuCurrentMeasure::TaskSetup(const utl_IPinML& iPins)" << std::endl;
   DIGITAL.Disconnect(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DCL_TO_DUT);
   TornadoDcvUtil *dcvUtil = TornadoDcvUtil::getInstance();
   dcvUtil->init(iPins);
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   //   viDriverWorkaround(iPins);
}

// PPMU Current Measure Calibration is done by forcing a voltage to the cal resistor.
// The voltage across the resistor is measured by the ADC and the current calculated.
// The current is also measured with the PPMU. Since there is one ADC per PE and 7 PE's
// we can test 7 pins on each card in parallel. All cards will be done in parallel.
LTXC::DCVAPI::DiagStatus
MPT_PpmuCurrentMeasure::Execute(const utl_IPinML& iPins) {
   // using namespace UTL;
   GetParams();
   bool dlogPassed(true);
   double iRange = 0.0;
   std::string iRangeStr;

   if (debugPrint()) std::cout << "MPT_PpmuCurrentMeasure::Execute()" << std::endl;

   std::string datastr;
   char  testattr[64];
   
   if (TaskMode == 1)//cal
      GenericDlog::useRegistry(MPT_cal_Registry);
   else//verify
      GenericDlog::useRegistry(MPT_vrf_Registry);

   std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

   float specIRange = 0.0;
   int taskRng = LTXC::MP1::RANGEI_40_mA;
   if(taskName.find("Range A") != std::string::npos){ taskRng = LTXC::MP1::RANGEI_40_mA; iRange = 40.96e-3; specIRange = 40.0e-3; iRangeStr = "Range A";}
   else if(taskName.find("Range B") != std::string::npos ){ taskRng = LTXC::MP1::RANGEI_4_mA; iRange = 4.096e-3; specIRange = 4.0e-3; iRangeStr = "Range B";}
   else if(taskName.find("Range C") != std::string::npos ){ taskRng = LTXC::MP1::RANGEI_400_uA; iRange = 409.6e-6; specIRange = 400.0e-6; iRangeStr = "Range C";}
   else if(taskName.find("Range D") != std::string::npos ){ taskRng = LTXC::MP1::RANGEI_40_uA; iRange = 40.96e-6;specIRange = 40.0e-6; iRangeStr = "Range D";}
   else if(taskName.find("Range E") != std::string::npos ){ taskRng = LTXC::MP1::RANGEI_4_uA; iRange = 4.096e-6;specIRange = 4.0e-6; iRangeStr = "Range E";}

   int numTestPoints = 2;//default 2 for CMRR

   float max_limit  = 0.0;
   float min_limit  = 0.0;

   int testIncr = 0;
   const unsigned int numSamples = 100;

   double tstPt = 0.0;
   
   TornadoDcvUtil *DCV_Util = TornadoDcvUtil::getInstance();
   DCV_Util->init(iPins);
   Core::Resource rsrc;

   double exp = 0.0;

   double specLo = 0.0;
   double specHi = 0.0;
   
   DiagSupportLib::GetTaskLimits("MI_Percent", exp, specLo, specHi, 0, 0, 0);
   
   // don't run if no pins are configured
   if (iPins.GetNumPins() > 0) {
      ResValMap resValMap;
      GetResistorValueMap(iPins, resValMap);

      MptPpmuMICalfactors data(taskRng);
      if (TaskMode == 1 && LoadDefaultCal)
         data.MptInitCal(iPins); //initialize and load calfactors

      data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData()); //std::vector for slot, channel, test pass/fail results, and actual measurements

      //////////////
      // START MI //
      //////////////
      testIncr = 0;
      double step = 0.0;
      utl_IPinML pin;
      FloatM1D resultM1D;

      utl_IPinMLIter pinItr(iPins.Begin());
      Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
      Core::Register &reg(hwc.getRegister());  //Used for register access
      reg.setResource(pinItr->GetTesterBusResourceItem());  //Set reg to current resource
      int peicRev((reg.read(LTXC::PHX_MP1::SEG1::PAT::PE_CEN_CHIP_ID) & LTXC::PHX_MP1::SEG1::PAT::PE_CEN_CHIP_ID_DIE_REV) >> LTXC::PHX_MP1::SEG1::PAT::PE_CEN_CHIP_ID_DIE_REV_OFFSET);

      GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

      if ((TaskMode == 2) && (peicRev < 7))  //if verify use different limits for older parts
         DiagSupportLib::GetTaskLimits("MI_Percent_Rev5", exp, specLo, specHi, 0, 0, 0);
      else
         DiagSupportLib::GetTaskLimits("MI_Percent", exp, specLo, specHi, 0, 0, 0);

      numTestPoints = MI_num_pts;
      if (MI_num_pts > 1) step = (MI_high_pt - MI_low_pt) / (MI_num_pts - 1);
      else step   = 0;

      bool vCalConnected = false;
      bool connectVcal = false;

      int tstPtIdx = 0;
      for (tstPtIdx = 0; tstPtIdx < numTestPoints; tstPtIdx++) { //tstPtIndex through test points
         testIncr++;
         int vectorIdx = 0;

         tstPt = MI_low_pt + (step * tstPtIdx);

         if ((TaskMode == 2) && (peicRev > 6))  //if verify use different limits for newer
         {
            double tmpDbl;
            double mi_rev7_offset = 0;
            if (DCVAPI::DiagSupportAPI::GetTaskParameter("MI_Rev7_Offset", tmpDbl, 0))
               mi_rev7_offset = tmpDbl;

            if (tstPt > 0)
            {
               max_limit = tstPt + (((specHi/100.0) * tstPt) + mi_rev7_offset);
               min_limit = tstPt - (((specHi/100.0) * tstPt) + mi_rev7_offset);
            }
            else
            {
               max_limit = tstPt + (((specHi/100.0) * (-tstPt)) + mi_rev7_offset);
               min_limit = tstPt - (((specHi/100.0) * (-tstPt)) + mi_rev7_offset);
            }
         }
         else
         {
            max_limit = tstPt + ((specHi/100.0)*specIRange);
            min_limit = tstPt + ((specLo/100.0)*specIRange);
         }
         UTL::FloatM simVal = tstPt;
         int chOffset = 0;
         
         double vforceOffset(0.0);
         if( (tstPt < 0.0) && (taskRng >= LTXC::MP1::RANGEI_4_mA) ) {
            connectVcal = true;
            vforceOffset = 2.048;
         } else {
            connectVcal = false;
         }


         double switchRes(0.0); // Instrument and PEIC switch resistance in path
         double idealRes(0.0);  // Ideal CAL range resistor
         switch(taskRng) {
         case LTXC::MP1::RANGEI_40_mA: 
            idealRes = 10.0;
            switchRes = 0.8  + 3.0 + 5;
            break;
         case LTXC::MP1::RANGEI_4_mA: 
            idealRes = 100.0;
            switchRes = 100 + 3.0 + 5;
            break;
         case LTXC::MP1::RANGEI_400_uA: 
            idealRes = 1000.0;
            switchRes = 100 + 3.0 + 5;
            break;
         case LTXC::MP1::RANGEI_40_uA: 
            idealRes = 10000.0;
            switchRes = 100 + 3.0 + 5;
            break;
         case LTXC::MP1::RANGEI_4_uA: 
            idealRes = 100000.0;
            switchRes = 100 + 3.0 + 5;
            break;
         default:
            break;
         }

         if((vCalConnected != connectVcal) || (tstPtIdx == 0)){
            switch(taskRng){
            case LTXC::MP1::RANGEI_40_mA:
               DCV_Util->connectResistorToCalBus(iPins,//pins
                                                 TornadoDcvUtil::CAL_RESISTOR_10_OHM,//cal resistor select
                                                 connectVcal ? (TornadoDcvUtil::VREF2_AND_BD_CAL_LS) : (TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS));//low-side connection
               break;
            case LTXC::MP1::RANGEI_4_mA:
               DCV_Util->connectResistorToCalBus(iPins,//pins
                                                 TornadoDcvUtil::CAL_RESISTOR_100_OHM,//cal resistor select
                                                 connectVcal ? (TornadoDcvUtil::VREF2_AND_BD_CAL_LS) : (TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS));//low-side connection
               break;
            case LTXC::MP1::RANGEI_400_uA:
               DCV_Util->connectResistorToCalBus(iPins,//pins
                                                 TornadoDcvUtil::CAL_RESISTOR_1K_OHM,//cal resistor select
                                                 connectVcal ? (TornadoDcvUtil::VREF2_AND_BD_CAL_LS) : (TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS));//low-side connection
               break;
            case LTXC::MP1::RANGEI_40_uA:
                DCV_Util->connectResistorToCalBus(iPins,//pins
                                                 TornadoDcvUtil::CAL_RESISTOR_10K_OHM,//cal resistor select
                                                 connectVcal ? (TornadoDcvUtil::VREF2_AND_BD_CAL_LS) : (TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS));//low-side connection
               break;
            case LTXC::MP1::RANGEI_4_uA:
               DCV_Util->connectResistorToCalBus(iPins,//pins
                                                 TornadoDcvUtil::CAL_RESISTOR_100K_OHM,//cal resistor select
                                                 connectVcal ? (TornadoDcvUtil::VREF2_AND_BD_CAL_LS) : (TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS));//low-side connection
               break;
            default:
               break;
            }
            DiagSupportAPI::secDly(iPins, vref2RelaySettlingDelay);
            vCalConnected = connectVcal;
         }

         for (chOffset = 0; chOffset < MPT_MAX_PINS_PER_SLOT; chOffset++) {
            PinGroupFilter filtOnePinPerSlot(iPins, MPT_MAX_PINS_PER_SLOT, chOffset);// use pin filter to get one pin per slot for testing.
            utl_IPinML onePinPerSlot(filtOnePinPerSlot.PinMLGroup());

            if (onePinPerSlot.GetNumPins() > 0){
               //connect PPMU to CALBUS
               DCV_Util->connectPpmutoCalBus(onePinPerSlot, TornadoDcvUtil::PPMU_CONNECT);
               DCV_Util->connectPpmuInternaltoPpmuBus(onePinPerSlot, TornadoDcvUtil::PPMU_CONNECT_INT_EF);//1 per channel
               DCV_Util->connectPpmuBustoPeCalBus(onePinPerSlot, TornadoDcvUtil::PPMU_DISCONNECT_ES);//1 per channel

               VI.Gate(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), VI_GATE_OFF_LOZ);
               VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), VI_TO_DUT, VI_MODE_REMOTE);
               VI.SetMeasureIRange(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), iRange); //should not need this

               double vforce(tstPt * (idealRes+switchRes) + vforceOffset);
               //call ppmu driver to force voltage
               VIDIAG.ForceDCV(
                  UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), //PinML
                  VI_FORCE_V,
                  vforce, //value
                  vforce, // voltage force range
                  MAX_ICLAMP,
                  MIN_ICLAMP
                  );
               if(DebugBitEnable & 0x10){
                  if (fabs(vforce) < 1.0e-3) std::cout<<"vForce1 = "<<vforce*1.0e6 <<"uV"<<std::endl;
                  else if (fabs(vforce) < 1.0) std::cout<<"vForce1 = "<<vforce*1.0e3 <<"mV"<<std::endl;
                  else std::cout<<"Vforce1 = "<<vforce<<"V"<<std::endl;
               }            
               DiagSupportAPI::secDly(onePinPerSlot, relaySettlingDelay+AddMeasDelay);
               //measure voltage across cal resistor with ADC
               FloatS1D initAdcMeasS1D(onePinPerSlot.GetNumPins());
               FloatS1D simValAdc(onePinPerSlot.GetNumPins(), /*defaultResistorValue */ tstPt);
               DCV_Util->readADCCurrentMeasure(onePinPerSlot, //pgid containing max 1 pin per ADC
                                               numSamples, //number of samples averaged
                                               initAdcMeasS1D, //returned ADC measurements    
                                               simValAdc); //sim value
               if(DebugBitEnable & 0x1000){
                  cout<<"raw RcalV1 meas"<<endl;
                  dumpRawAdcMeasMem(onePinPerSlot, numSamples);
               }
               utl_IPinMLIter pinItr;
               utl_IRFloatS1DIter initAdcMeasItr(initAdcMeasS1D, pinItr);
               for (pinItr = onePinPerSlot.Begin(); !pinItr.End(); ++pinItr) {
                  PinML pin(UTL_GetPinMLFromPgid((*pinItr).GetPgid()));
                  // re-calculate vforce
                  if (tstPt == 0.0) {
                     // vforce = vforceOffset;
                     vforce = vforceOffset - ((*initAdcMeasItr) * (1.0 + switchRes/idealRes));
                  } else {
                     vforce = (idealRes * tstPt / (*initAdcMeasItr)) * tstPt * (idealRes + switchRes) + vforceOffset;
                  }
                  VIDIAG.ForceDCV(
                     pin, //PinML
                     VI_FORCE_V,
                     vforce, //value
                     vforce, // voltage force range
                     MAX_ICLAMP,
                     MIN_ICLAMP
                     );
                  if(DebugBitEnable & 0x10){
                     if (fabs((*initAdcMeasItr)) < 1.0e-3) std::cout<<"Initial Vrcal = "<<(*initAdcMeasItr)*1.0e6 <<"uV"<<std::endl;
                     else if (fabs((*initAdcMeasItr)) < 1.0) std::cout<<"Initial Vrcal = "<<(*initAdcMeasItr)*1.0e3 <<"mV"<<std::endl;
                     else std::cout<<"Initial Vrcal = "<<(*initAdcMeasItr)<<"V"<<std::endl;
                     if (fabs(vforce) < 1.0e-3) std::cout<<"Vforce2 = "<<vforce*1.0e6 <<"uV"<<std::endl;
                     else if (fabs(vforce) < 1.0) std::cout<<"Vforce2 = "<<vforce*1.0e3 <<"mV"<<std::endl;
                     else std::cout<<"Vforce2 = "<<vforce<<"V"<<std::endl;
                  }
               }
               VI.SetMeasureIRange(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), iRange); //should not need this
               DiagSupportAPI::secDly(onePinPerSlot, relaySettlingDelay);
               VI.Gate(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), VI_GATE_ON);
               DiagSupportAPI::secDly(onePinPerSlot, dutSettlingDelay);

               if (fabs(tstPt) < 1.0e-6) sprintf(testattr, "MI @ %4.4f nA", tstPt * 1.0e9);
               else if (fabs(tstPt) < 1.0e-3) sprintf(testattr, "MI @ %4.4f uA", tstPt * 1.0e6);
               else sprintf(testattr, "MI @ %4.4f mA", tstPt * 1.0e3);

               simVal = tstPt;

               //measure current with ppmu
               VI.SetMeasureIRange(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), iRange); 
               DiagSupportAPI::secDly(onePinPerSlot, iRngSettlingDelay[taskRng]+AddMeasDelay);

#if 0          // keep this code for future debug
               // A cludge until a fix in FPGA: due to some settling issue, take measurements and ignore the results
               if (taskRng == LTXC::MP1::RANGEI_40_uA) {
                  VI.SetMeasureSamples(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), 100);
                  VI.MeasureIAverage(
                     UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), //PinML
                     resultM1D,
                     simVal //simulated_value
                     );
               } else if (taskRng == LTXC::MP1::RANGEI_4_uA) {
                  VI.SetMeasureSamples(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), 500);
                  VI.MeasureIAverage(
                     UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), //PinML
                     resultM1D,
                     simVal //simulated_value
                     );
                  if(DebugBitEnable & 0x100){
                     cout<<"raw MI meas"<<endl;
                     dumpRawAdcMeasMem(onePinPerSlot, numSamples);
                  }
               }
#endif         
               VI.SetMeasureSamples(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), numSamples); 
               VI.MeasureIAverage(
                  UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), //PinML
                  resultM1D,
                  simVal //simulated_value
                  );
               if(DebugBitEnable & 0x100){
                  cout<<"raw MI meas"<<endl;
                  dumpRawAdcMeasMem(onePinPerSlot, numSamples);
               }

               //SPR 161182
               DiagSupportAPI::secDly(onePinPerSlot, iRngSettlingDelay[taskRng]+AddMeasDelay);

               //measure voltage across cal resistor with ADC
               FloatS1D adcMeasS1D(onePinPerSlot.GetNumPins());
               DCV_Util->readADCCurrentMeasure(onePinPerSlot, //pgid containing max 1 pin per ADC
                                               numSamples, //number of samples averaged
                                               adcMeasS1D, //returned ADC measurements    
                                               simValAdc); //sim value

               if(DebugBitEnable & 0x1)
                  PpmuRegisterDump(onePinPerSlot);

               if(DebugBitEnable & 0x1000){
                  cout<<"raw RcalV2 meas"<<endl;
                  dumpRawAdcMeasMem(onePinPerSlot, numSamples);
               }

               if(debugPrint()){
                  PERegisterDump(onePinPerSlot);
                  PpmuDacReferenceDump(onePinPerSlot);
                  PpmuCalfactorDump(onePinPerSlot);
               }

               int measIdx = 0;
               utl_IRFloatS1DIter adcMeasItr(adcMeasS1D, pinItr);
               for (pinItr = onePinPerSlot.Begin(); !pinItr.End(); ++pinItr) {
                  PinML pin(UTL_GetPinMLFromPgid((*pinItr).GetPgid()));
                  utl_IPinML iPin = UTL_GetInternalPinML(pin);

                  if (tr_sp->reset_flag != EVs_RUN_MODE) {return DCVAPI::DIAGSTATUS_NO_STATUS; }
                  rsrc = pinItr->GetTesterBusResourceItem();
                  data.pinInfoStatusData1D[vectorIdx].slot = rsrc.getSlotId();
                  data.pinInfoStatusData1D[vectorIdx].chNum = rsrc.getInstrRelativeId();
                  data.pinInfoStatusData1D[vectorIdx].expect1D.push_back((*adcMeasItr)/(resValMap.find(rsrc.getSlotId())->second[taskRng]));

                  double shiftVal = 0.0;
                  if (UTL_SYSTEMDIAG::IsSimulationMode()) {
                     shiftVal = 0.0;
                  } else {
                     shiftVal = tstPt - ((*adcMeasItr)/(resValMap.find(rsrc.getSlotId())->second[taskRng]));// Vadc/calResValue - tstPt
                     if(DebugBitEnable & 0x10){
                        if (fabs((*adcMeasItr)) < 1.0e-3) std::cout<<"Final Vrcal = "<<(*adcMeasItr)*1.0e6 <<"uV"<<std::endl;
                        else if (fabs((*adcMeasItr)) < 1.0) std::cout<<"Final Vrcal = "<<(*adcMeasItr)*1.0e3 <<"mV"<<std::endl;
                        else std::cout<<"Final Vrcal = "<<(*adcMeasItr)<<"V"<<std::endl;
                        if (fabs(shiftVal) < 1.0e-6) std::cout<<"shiftVal = "<<shiftVal*1.0e9 <<"nA"<<std::endl;
                        else if (fabs(shiftVal) < 1.0e-3) std::cout<<"shiftVal = "<<shiftVal*1.0e6 <<"uA"<<std::endl;
                        else std::cout<<"shiftVal = "<<shiftVal*1.0e3 <<"mA"<<std::endl;
                     }
                  }

                  data.pinInfoStatusData1D[vectorIdx].meas1D.push_back(resultM1D[SITE_1][measIdx]);

                  if (!DCV::GenericDlog::DLog(
                                              testIncr,    //testINumber
                                              data.pinInfoStatusData1D[vectorIdx].slot,   //slot
                                              data.pinInfoStatusData1D[vectorIdx].chNum,  //channel
                                              data.pinInfoStatusData1D[vectorIdx].meas1D[tstPtIdx] + shiftVal,   //value
                                              tstPt, //expected
                                              min_limit,  //loLimit
                                              max_limit,  //hiLimit
                                              DCV::DLOG_SCALE_AUTO,  //displayScaling
                                              DCV::DLOG_UNIT_AMP,   //baseUnit
                                              testattr,             //comment
                                              DCV::DlogDefaultPrecision, //numDigits
                                              DCV::STDF_RATIO_LINEAR
                                              ))
                  {
                     data.pinInfoStatusData1D[vectorIdx].isPass = false;
                     dlogPassed = false;
                  }
                  vectorIdx++;
                  measIdx++;
               }  //dlog pinIter

               VIDIAG.ForceVDCV(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), 0.0);
               VI.Gate(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), VI_GATE_OFF_LOZ);
               VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()));
               DCV_Util->connectPpmutoCalBus(onePinPerSlot, TornadoDcvUtil::PPMU_DISCONNECT);
               DCV_Util->connectPpmuInternaltoPpmuBus(onePinPerSlot, TornadoDcvUtil::PPMU_DISCONNECT_INT_EF);//1 per channel
            }  //if pins to test

            DCV_Util->resetAdcInput(iPins);  

         }//onePinPerSlot 
      } //end for(tstPtIndex through cal points)
      DCV_Util->connectResistorToCalBus(iPins, TornadoDcvUtil::CAL_RESISTOR_DISCONNECT, TornadoDcvUtil::RESISTOR_LOW_DEFAULT);  
      
      if (TaskMode == 1)
         data.MptCalcAndStoreCal(ClearCoeffs_C2_C3);//calculate and save calfactors

   }//if(numPins > 0)
   return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void
MPT_PpmuCurrentMeasure::TaskCleanup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuCurrentMeasure()" << std::endl;
   TornadoDcvUtil *dcvUtil = TornadoDcvUtil::getInstance();
   dcvUtil->init(iPins);
   DIGITAL.Disconnect(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DCL_TO_DUT);
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   //   viDriverWorkaround(iPins);
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void
MPT_PpmuCurrentMeasure::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuCurrentMeasure::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}// END PPMU Current MEASURE


