
/*************************************************************************
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: MPT_CalLevels.cpp
//
// Purpose: 
//
// History:
//          11/25/2012 Ravi Mirakhur  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "MPT_CalLevels.h"
#include "MPT_Cal_TestID_Registry.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "UnisonDlog.h"
#include "../common/MptPpmuTestSupport.h"  //DC specs and global vars
#include "UnisonDiagnosticDrivers.h"
#include "../common/MPT_ComparatorSearch.h"                     // for MPTcomparatorSearch()
#include "dev/UTLPropertyManager.h"                             // for UTL_PROPERTY_MANAGER

#include <math.h>

using namespace std;
using namespace LTXC;
using namespace DCV;
using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace LTXC::PHX_MP1::SEG0::CPIN;

using namespace DCVAPI; // for PinGroupFilter
using namespace Core;
using namespace LTXC::PHX_MP1::SEG1;


static void microSecDelay(const utl_IPinML& iPins, int waitMicroSec)
{
    PinGroupFilter	filtGrpBySlot(iPins, 1);	// Select all available channels on the slot
    utl_IPinML 		pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());
    SlotIPinMLMap	pinPerSlotMap(filtGrpBySlot.SlotPinMLGroupMap());

    LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext()); 

    SlotIPinMLMap::iterator slotItr;
    for (slotItr = pinPerSlotMap.begin(); slotItr != pinPerSlotMap.end(); slotItr++)
    {
        int	slot_id	= ((*slotItr).first);   

        LTXC::Core::TesterBus::InstrumentTable &iTbl(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable());
        LTXC::Core::Instrument *inst(iTbl.getInstrument(slot_id));
        if (inst)
        {
            const Core::Resource rsrc(inst->getInstrInfo().getRsrcId());
            LTXC::Core::HWContext::ResourcePusher push(hwc, rsrc);

            //queue delays for all segments
            for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr)
            {
                hwc.getRegister().setRegisterBus(*(segItr->currRegisterBus()));
                Core::Register &reg(hwc.getRegister());  //Used for register access
                hwc.usDelay() |= reg.getTag((int)waitMicroSec).get(); 
            }
        }
    }
    hwc.usDelay().wait(); 
}


/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************/
 /*******************************************************************************
Method :        LTXC::DCVAPI::DiagStatus MPT_LevelsVILChk::Execute(const utl_IPinML&
                                                iPins) 
Description: Execute method for measurement of VIL
*******************************************************************************/

LTXC::DCVAPI::DiagStatus MPT_LevelsVIHCal::Execute(const utl_IPinML& iPins)
{
        char            comment1[128];
        double          vih;
        double          VIH_high_pt;   // input voltage charaterization parameter
        double          VIH_Low_pt;
        int             VIH_num_pts;
        bool            LoadDefaultCal(true);
        bool            ClearCoeffs_C2_C3(false);
        double          step_size = 0.0;
        int             testPoint = 0;
        double          exp = 0.0;
        double          specLo = 0.0;
        double          specHi = 0.0;
        double          tight_specLo = 0.0;
        double          tight_specHi = 0.0;
        double          Tight_range_Lo = 0.0;
        double          Tight_range_Hi = 0.0;
        int             testIndex = 0;

        int wrData = 2;  // bi-directional pin configurationMPT_CalLevels.cpp
        DisconnectPmu(iPins);
        status &= dcvUtil->init(iPins);

        MptLevelsVIHCalfactors LevelsCalData;
        AdcTransferBase *pAdcbase;
        std::vector<double> expectedValues1D; // vector of expected values 
        
        dlog->useRegistry(MPT_cal_Registry);
        DiagSupportLib::GetCharParameter("VIH_high_pt",VIH_high_pt);
        DiagSupportLib::GetCharParameter("VIH_Low_pt", VIH_Low_pt);
        DiagSupportLib::GetCharParameter("VIH_num_pts", VIH_num_pts);
        DiagSupportLib::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
        DiagSupportLib::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
        
        DiagSupportLib::GetTaskLimits("TightVIHLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
        DiagSupportLib::GetTaskLimits("WideVIHLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);

        DiagSupportLib::GetCharParameter("Tight_range_Lo",      Tight_range_Lo);
        DiagSupportLib::GetCharParameter("Tight_range_Hi",      Tight_range_Hi);
        dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
        //set pin direction as bi-directional
        set_pinConfiguration(iPins,wrData);
        PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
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

        status = true;
        for (testPoint = 0; testPoint < VIH_num_pts; testPoint++) 
        {
                vih = expectedValues1D[testPoint];
                snprintf(comment1, sizeof(comment1), "Cal VIH Level for : %f volts measured value",vih);
                status = MeasureCalLevels(
                        iPins,
                        dlog,
                        dcvUtil,
                        levelsUtil,
                        comment1,
                        MPTLevelsUtil::VIH,
                        LevelsCalData,
                        pAdcbase,
                        vih,
                        expectedValues1D,
                        specLo,
                        specHi,
                        tight_specLo,
                        tight_specHi,
                        Tight_range_Lo,
                        Tight_range_Hi,
                        testIndex,
                        LoadDefaultCal);
                testIndex++;
        }
        //calculate calfactors
        LevelsCalData.MptCalcAndStoreCal(ClearCoeffs_C2_C3);               

        // Cleanup and disconnect
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
        DisconnectPmu(iPins);
        status &= dcvUtil->init(iPins);
        
        return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

/*******************************************************************************
Method :        LTXC::DCVAPI::DiagStatus MPT_LevelsVILCal::Execute(const utl_IPinML&
                                                iPins) 
Description: Execute method for measurement of VIL
*******************************************************************************/

LTXC::DCVAPI::DiagStatus MPT_LevelsVILCal::Execute(const utl_IPinML& iPins)
{
        char comment1[128];
        double          vil;   // input voltage charaterization parameter
        double          VIL_high_pt;   // input voltage charaterization parameter
        double          VIL_Low_pt;
        int             VIL_num_pts;
        bool            LoadDefaultCal(true);
        bool            ClearCoeffs_C2_C3(false);
        double          step_size = 0.0;
        int             testPoint = 0;
        double          exp = 0.0;
        double          specLo = 0.0;
        double          specHi = 0.0;
        double          tight_specLo = 0.0;
        double          tight_specHi = 0.0;
        double          Tight_range_Lo = 0.0;
        double          Tight_range_Hi = 0.0;
        int             testIndex = 0;

        int wrData = 2;  // bi-directional pin configuration
        DisconnectPmu(iPins);
        status &= dcvUtil->init(iPins);


        MptLevelsVILCalfactors LevelsCalData;
        AdcTransferBase *pAdcbase;      
        std::vector<double> expectedValues1D; // vector of expected values 
        // Log test title
        dlog->useRegistry(MPT_cal_Registry);
        DiagSupportLib::GetCharParameter("VIL_high_pt",VIL_high_pt);
        DiagSupportLib::GetCharParameter("VIL_Low_pt", VIL_Low_pt);
        DiagSupportLib::GetCharParameter("VIL_num_pts", VIL_num_pts);
	DiagSupportLib::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
        DiagSupportLib::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);

        DiagSupportLib::GetTaskLimits("TightVILLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
        DiagSupportLib::GetTaskLimits("WideVILLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);
        DiagSupportLib::GetCharParameter("Tight_range_Lo",      Tight_range_Lo);
        DiagSupportLib::GetCharParameter("Tight_range_Hi",      Tight_range_Hi);


	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
        //set direction for pins as bi-directional
        set_pinConfiguration(iPins,wrData);

        PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);
        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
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
#if 0
        for (int i =0;i<VIL_num_pts;i++)
        {
                cout << "test_pt values "<<i<<" "<< test_pt[i] << " " << expectedValues1D[i];
        }
#endif

        status = true;
        for (testPoint = 0; testPoint < VIL_num_pts; testPoint++) 
        {
                vil = expectedValues1D[testPoint];
                snprintf(comment1, sizeof(comment1), "Cal VIL Level : %f volts measured value",vil);
                status = MeasureCalLevels(
                        iPins,
                        dlog,
                        dcvUtil,
                        levelsUtil,
                        comment1,
                        MPTLevelsUtil::VIL,
                        LevelsCalData,
                        pAdcbase,
                        vil,
                        expectedValues1D,
                        specLo,
                        specHi,
                        tight_specLo,
                        tight_specHi,
                        Tight_range_Lo,
                        Tight_range_Hi,
                        testIndex,
                        LoadDefaultCal);     
                testIndex++;
        }
        //calculate calfactors
        LevelsCalData.MptCalcAndStoreCal(ClearCoeffs_C2_C3);               

        // Cleanup and disconnect
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
        DisconnectPmu(iPins);
        status &= dcvUtil->init(iPins);

        return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus MPT_LevelsVTTCal::Execute(const utl_IPinML& iPins)
{
        char            comment1[128];
        double          vtt;   // input voltage charaterization parameter
        double          VTT_high_pt;   // input voltage charaterization parameter
        double          VTT_Low_pt;
        int             VTT_num_pts;
        bool            LoadDefaultCal(true);
        bool            ClearCoeffs_C2_C3(false);
        double          step_size = 0.0;
        int             testPoint = 0;
        int             wrData = 1;  // output pin configuration for VTT should be OUPUT =1
        double          exp = 0.0;
        double          specLo = 0.0;
        double          specHi = 0.0;
        double          tight_specLo = 0.0;
        double          tight_specHi = 0.0;
        double          Tight_range_Lo = 0.0;
        double          Tight_range_Hi = 0.0;
        int             testIndex = 0;

        MptLevelsVTTCalfactors LevelsCalData;
        AdcTransferBase *pAdcbase;
        DisconnectPmu(iPins);
        status &= dcvUtil->init(iPins);

        std::vector<double> expectedValues1D; // vector of expected values 

        // Log test title
        dlog->useRegistry(MPT_cal_Registry);
        DiagSupportLib::GetCharParameter("VTT_high_pt",VTT_high_pt);
        DiagSupportLib::GetCharParameter("VTT_Low_pt", VTT_Low_pt);
        DiagSupportLib::GetCharParameter("VTT_num_pts", VTT_num_pts);
	DiagSupportLib::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
        DiagSupportLib::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
        DiagSupportLib::GetTaskLimits("TightVTTLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
        DiagSupportLib::GetTaskLimits("WideVTTLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);
        DiagSupportLib::GetCharParameter("Tight_range_Lo",      Tight_range_Lo);
        DiagSupportLib::GetCharParameter("Tight_range_Hi",      Tight_range_Hi);
        //double    test_pt[VTT_num_pts]; 
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
        set_pinConfiguration(iPins,wrData); // set pin directiona as output
        PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);  //SPR 157939 - Force toggle to VTT
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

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

        status = true;
        for (testPoint = 0; testPoint < VTT_num_pts; testPoint++) 
        {
                vtt = expectedValues1D[testPoint];

                snprintf(comment1, sizeof(comment1), "Cal VTT Level : %f volts measured value",vtt);
                status =  MeasureCalLevels(
                        iPins,
                        dlog,dcvUtil,
                        levelsUtil,
                        comment1,
                        MPTLevelsUtil::VTT,
                        LevelsCalData,
                        pAdcbase,
                        vtt,
                        expectedValues1D,
                        specLo,
                        specHi,
                        tight_specLo,
                        tight_specHi,
                        Tight_range_Lo,
                        Tight_range_Hi,
                        testIndex,
                        LoadDefaultCal);     
                testIndex++;

        }
        //calculate calfactors
        LevelsCalData.MptCalcAndStoreCal(ClearCoeffs_C2_C3);               

        // Cleanup and disconnect
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
        DisconnectPmu(iPins);
        status &= dcvUtil->init(iPins);

        
        return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus MPT_LevelsANINCal::Execute(const utl_IPinML& iPins)
{
   char            comment1[128];
   double          ANIN_high_pt;   // input voltage charaterization parameter
   double          ANIN_Low_pt;
   int             ANIN_num_pts;
   bool            LoadDefaultCal(true);
   bool            ClearCoeffs_C2_C3(false);
   int             testPoint = 0;
   double          exp = 0.0;
   double          specLo = 0.0;
   double          specHi = 0.0;
   double          tight_specLo = 0.0;
   double          tight_specHi = 0.0;
   double          Tight_range_Lo = 0.0;
   double          Tight_range_Hi = 0.0;
   double          test_point_Buffer[10];

   double          low_Limit = -1.0;
   double          high_Limit = 1.0;
   double          simVal = 0.5;
   int             NumSamples = 1024;
   char            dlogMsg[80];
   int             test_id  = 0;   // test id      
   int             slot(0);
   int             chan(0);
   int             test_id_increment_value = 0;
   double          measVolts =  0.0;
   bool            status = false;
   double          voltage = 0.0;
   bool simMode =  UTL_SYSTEMDIAG::IsSimulationMode();

   // Core::Resource perCagegroupRsrc;
   FloatS1D results(iPins.GetNumPins());
   FloatS1D simResults( iPins.GetNumPins(),simVal);

   // Log test title
   dlog->useRegistry(MPT_cal_Registry);
   dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   DiagSupportLib::GetCharParameter("ANIN_high_pt",ANIN_high_pt);
   DiagSupportLib::GetCharParameter("ANIN_Low_pt", ANIN_Low_pt);
   DiagSupportLib::GetCharParameter("ANIN_num_pts", ANIN_num_pts);
   DiagSupportLib::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
   DiagSupportLib::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
   DiagSupportLib::GetTaskLimits("TightANINLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
   DiagSupportLib::GetTaskLimits("WideANINLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);
   DiagSupportLib::GetCharParameter("Tight_range_Lo",      Tight_range_Lo);
   DiagSupportLib::GetCharParameter("Tight_range_Hi",      Tight_range_Hi);

   CalculateStepsBuffer(ANIN_high_pt,ANIN_Low_pt,ANIN_num_pts,test_point_Buffer);
   ConnectAnalogInToCalBus(iPins,dcvUtil);
   // don't run if no pins are configured
   if (iPins.GetNumPins() > 0)
   {
      PinGroupFilter filtOnePinPerSlotGrp(iPins, MPT_MAX_PINS_PER_SLOT);
      utl_IPinML onePinPerSlot(filtOnePinPerSlotGrp.PinMLGroup());

      MptLevelsANINCalfactors LevelsCalData;
      LevelsCalData.pinInfoStatusData1D.assign(onePinPerSlot.GetNumPins(),DCV::PinInfoStatusData());
      if (LoadDefaultCal)
         LevelsCalData.MptInitCal(onePinPerSlot); //initialize and load calfactors

      for (testPoint = 0; testPoint < ANIN_num_pts; ++testPoint) 
      {
         int vectorIndex = 0;
         voltage = test_point_Buffer[testPoint];
         snprintf(comment1, sizeof(comment1), "Cal AN_IN Level tesPoint: %f measured value",voltage);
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

               status &= dlog->DLog(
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

               const Core::ResourceItem &rsrc(pinItr->GetTesterBusResourceItem());
               LevelsCalData.pinInfoStatusData1D[vectorIndex].slot = rsrc.getSlotId();
               LevelsCalData.pinInfoStatusData1D[vectorIndex].chNum =rsrc.getInstrRelativeId();
               LevelsCalData.pinInfoStatusData1D[vectorIndex].expect1D.push_back(measVolts);

               if (UTL_SYSTEMDIAG::IsSimulationMode())
               {
                  // LevelsCalData.pinInfoStatusData1D[vectorIndex].meas1D.push_back(voltage);
               }
               else
                  LevelsCalData.pinInfoStatusData1D[vectorIndex].meas1D.push_back(voltage);
               vectorIndex++;
            }  //slot loop
         }

	 test_id_increment_value++;

      }  //test point loop
      LevelsCalData.MptCalcAndStoreCal(ClearCoeffs_C2_C3);             
   }

   // Cleanup and disconnect
   PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
   //not necessary       DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
   //not necessary       DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
   //not necessary       DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
   //not necessary       DisconnectPmu(iPins);
   status &= dcvUtil->init(iPins);
   //this is hadled by the init() call above        dcvUtil->connectPpmuInternaltoPpmuBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT_INT_EF_AND_ES);
   //this is hadled by the init() call above        dcvUtil->connectPpmuBustoPeCalBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT_EF_AND_ES);//1 per PEIC
   //this is hadled by the init() call above        dcvUtil->connectCalBusToBackplane(iPins,TornadoDcvUtil::CAL_BUS_DISCONNECT );
   //this is hadled by the init() call above        dcvUtil->connectResistorToCalBus(iPins, TornadoDcvUtil::CAL_RESISTOR_DISCONNECT,TornadoDcvUtil::RESISTOR_LOW_DEFAULT);  

   DisConnectAnalogInToCalBus(iPins,dcvUtil);

   return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//******************************************************************************
// MeasureCalCVLevels()
//   Tests one Comparator Voltage (CV) test point
//   and collects the value into the LevelsCalData structure.
//  
// Bugs according to Lew:
// - Processes the data at every test point, which is invalid.
//   Processing should not occur until all test points are collected.
// Notes:
// - Derived from MeasureCalLevels(), above, including bugs.  Added VOH search.
//******************************************************************************
/********************************************************************************
******************************************************************************/
static bool MeasureCalCVLevels(
        const utl_IPinML&         iPins,
        double                    voltage,//VOH programmed value
        TornadoDcvUtil            *dcvUtil,
        double                    tight_specLo,
        double                    tight_specHi,
        double                    specLo,
        double                    specHi,
        double                    Tight_range_Lo,
        double                    Tight_range_Hi,
        unsigned int              testIndex,
        DCV::MptCalfactorBase     &LevelsCalData
)
{
        bool      status = true; // true = success
        bool      simMode =  UTL_SYSTEMDIAG::IsSimulationMode();
        char      comment1[128];
        double    low_Limit = -1.0;
        double    high_Limit = 1.0;
        double    expect(0.0);
        unsigned int vectorIndex = 0;
        std::vector<double> expectedValues1D; // vector of expected values(PPMU measurement of driver voltage(VOH)) 
        
        UTL::FloatM simResult(voltage);
        FloatM1D results(iPins.GetNumPins());
        FloatM1D result;
        UTL::FloatM FLM_testPt(expect);
        size_t numPins(iPins.GetNumPins());
        double measureArray[iPins.GetNumPins()];

        if (numPins == 0) {
	   std::cout
	      << "Error in MeasureChkCompLevels() - no pins to be tested"
	      << std::endl;
	   return false;
        }

	//measure driver voltage with PPMU
        VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_TO_DUT, VI_MODE_VM);//set PPMU in Voltmeter Mode
        VI.MeasureVAverage(UTL_GetPinMLFromPgid(iPins.GetPgid()), result, FLM_testPt);
	      
        utl_IPinMLIter pinItr;
        utl_IRFloatM1DIter valueItr(result, pinItr);
        int count = 0;
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) 
        {
	   expectedValues1D.push_back(*valueItr);
	   measureArray[count++] = *valueItr;
        }

        VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));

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

        FloatS1D srch_results;
        // Search between the loosest limits, for speed
        bool srch_ok = MPT_ComparatorSearch(iPins, voltage + specLo, voltage + specHi, srch_results);
        if (simMode) {
                srch_results = voltage;
                srch_ok = true;
        }
        status &= srch_ok;

	double expectedV;
	double measuredV;

	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
	{
	   const Core::ResourceItem &rsrc(pinIter->GetTesterBusResourceItem());
	   expectedV = measureArray[vectorIndex];//ppmu measured values of VOH
	   measuredV = srch_results[vectorIndex];
	   LevelsCalData.pinInfoStatusData1D[vectorIndex].slot = rsrc.getSlotId();
	   LevelsCalData.pinInfoStatusData1D[vectorIndex].chNum = rsrc.getInstrRelativeId();
	   LevelsCalData.pinInfoStatusData1D[vectorIndex].expect1D.push_back(expectedV);
	   
	   LevelsCalData.pinInfoStatusData1D[vectorIndex].meas1D.push_back(measuredV);
	   ++vectorIndex;
	}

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
        
//         unsigned int pinIdx(0); // Index into srch_results[] and adcMeas1D[]

//         for (pePinOffset = 0; pePinOffset < MPT_MAX_PINS_PER_PE; pePinOffset++)
//         {
//                 PinGroupFilter filtByPeGrpPinOffset(iPins, MPT_MAX_PINS_PER_PE, pePinOffset); 
//                 utl_IPinML pinInfoByPeGrpPinOffset(filtByPeGrpPinOffset.PinMLGroup());
//                 //pinIdx = 0; // Index into srch_results[] and adcMeas1D[]
//                 double expectedV;
//                 double measuredV;
//                 for (utl_IPinMLIter pinIter(pinInfoByPeGrpPinOffset.Begin()); !pinIter.End(); ++pinIter)
//                 {
// 		   const Core::ResourceItem &rsrc(pinIter->GetTesterBusResourceItem());
// 		   expectedV = measureArray[pinIdx];//ppmu measured values of VOH
// 		   LevelsCalData.pinInfoStatusData1D[vectorIndex].slot = rsrc.getSlotId();
// 		   LevelsCalData.pinInfoStatusData1D[vectorIndex].chNum = rsrc.getInstrRelativeId();
// 		   LevelsCalData.pinInfoStatusData1D[vectorIndex].expect1D.push_back(expectedV);
		   
// 		   LevelsCalData.pinInfoStatusData1D[vectorIndex].meas1D.push_back(measuredV);
// 		   ++vectorIndex;
// 		   ++pinIdx;
//                 }
// }
        VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
//no         VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_OFF_LOZ);
//duplicate  VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
//no         dcvUtil->connectPpmutoCalBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT);
//no         dcvUtil->connectPpmuInternaltoPpmuBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT_INT_EF);


        return status;

} // end MeasureCalCompLevels()



/*******************************************************************************
Method :         LTXC::DCVAPI::DiagStatus MPT_ComparatorChk::Execute(iPins)
Description: Execute method for measurement of CV
*******************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_LevelsCVCal::Execute(const utl_IPinML& iPins)
{
        bool            status(true);
        int             wrData = 2;  // bi-directional pin configuration
        double          test_point_Buffer[10];
        double          voh;
        double          Comp_high_pt;
        double          Comp_Low_pt;
        int             Comp_num_pts;
        bool            LoadDefaultCal(true);
        bool            ClearCoeffs_C2_C3(false);
        double          tight_specHi;
        double          tight_specLo;
        double          specLo;
        double          specHi;
        double          Tight_range_Lo;
        double          Tight_range_Hi;
        double          exp = 0.0;

        GenericDlog::useRegistry(MPT_cal_Registry);
        GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
        DiagSupportLib::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
        DiagSupportLib::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);

        set_pinConfiguration(iPins,wrData);

        PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);  //SPR 157939 - Force toggle to VTT
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

        DisconnectPmu(iPins);
	status &= dcvUtil->init(iPins);


        MptLevelsCVCalfactors LevelsCalData;
        if (LoadDefaultCal)
                LevelsCalData.MptInitCal(iPins); //initialize and load calfactors
	LevelsCalData.pinInfoStatusData1D.assign(iPins.GetNumPins(),DCV::PinInfoStatusData());

        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
  

	DiagSupportLib::GetCharParameter("Comp_high_pt",Comp_high_pt);
	DiagSupportLib::GetCharParameter("Comp_Low_pt", Comp_Low_pt);
	DiagSupportLib::GetCharParameter("Comp_num_pts", Comp_num_pts);
        DiagSupportLib::GetTaskLimits("TightCompLimit", exp, tight_specLo, tight_specHi, 0,0, 0);
        DiagSupportLib::GetTaskLimits("WideCompLimit", exp, specLo, specHi, 0.0, 0.0, 0.0);
        DiagSupportLib::GetCharParameter("Tight_range_Lo",      Tight_range_Lo);
        DiagSupportLib::GetCharParameter("Tight_range_Hi",      Tight_range_Hi);

        CalculateStepsBuffer(Comp_high_pt,Comp_Low_pt,Comp_num_pts,test_point_Buffer);
        for (unsigned int testPoint = 0; testPoint < Comp_num_pts; testPoint++) 
        {
                //expectedValues1D.push_back(test_point_Buffer[testPoint]);
                voh = test_point_Buffer[testPoint];
                levelsUtil->SetDriverLevels(iPins, MPTLevelsUtil::VIH, voh);

                status &= MeasureCalCVLevels(
                        /* const utl_IPinML&         iPins        */ iPins,
                        /* double                    voltage      */ voh,
                        /*TornadoDcvUtil *dcvUtil                 */ dcvUtil,
                        /* double                    lo_tolerance */ tight_specLo,
                        /* double                    hi_tolerance */ tight_specHi,
			specLo,
			specHi,
                        /* double                    Tight_range_Lo*/ Tight_range_Lo,
                        /* double                    Tight_range_Hi*/ Tight_range_Hi,
                        /* unsigned int              testIndex    */ testPoint,
			LevelsCalData);
        }

        LevelsCalData.MptCalcAndStoreCal(ClearCoeffs_C2_C3);     
        // Cleanup and disconnect
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

        DisconnectPmu(iPins);
        status &= dcvUtil->init(iPins);
        
        return DCVAPI::DIAGSTATUS_FAIL;
}

/********************************************************************************
*******************************************************************************/

void MPT_LevelsVIHCal::TaskSetup(const utl_IPinML& iPins)
{
   //TEMPORARY
	//disable constraint checking for comparator so that we can search the edges of the user range
	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(false);        
}
void MPT_LevelsVIHCal::TaskCleanup(const utl_IPinML& iPins)
{
   //TEMPORARY
 	//enable constraint checking
	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true);               
        
}
MPT_LevelsVIHCal :: MPT_LevelsVIHCal()
{
        
        
}
MPT_LevelsVIHCal ::~MPT_LevelsVIHCal()
{
        
        
}
void MPT_LevelsVILCal::TaskSetup(const utl_IPinML& iPins)
{
   //TEMPORARY
	//disable constraint checking for comparator so that we can search the edges of the user range
	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(false);  
}
void MPT_LevelsVILCal::TaskCleanup(const utl_IPinML& iPins)
{
   //TEMPORARY
 	//enable constraint checking
	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true);               
         
        
}
MPT_LevelsVILCal :: MPT_LevelsVILCal()
{
        
        
}

MPT_LevelsVILCal :: ~MPT_LevelsVILCal()
{
        
        
}

void MPT_LevelsVTTCal::TaskSetup(const utl_IPinML& iPins)
{
   //TEMPORARY
	//disable constraint checking for comparator so that we can search the edges of the user range
	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(false);                  
}
void MPT_LevelsVTTCal::TaskCleanup(const utl_IPinML& iPins)
{
   //TEMPORARY
 	//enable constraint checking
	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true);               
         
}
MPT_LevelsVTTCal :: MPT_LevelsVTTCal()
{    
}
MPT_LevelsVTTCal :: ~MPT_LevelsVTTCal()
{
        
        
}
void MPT_LevelsANINCal::TaskSetup(const utl_IPinML& iPins)
{
        
}
void MPT_LevelsANINCal::TaskCleanup(const utl_IPinML& iPins)
{
         DisConnectAnalogInToCalBus(iPins,dcvUtil);        
}
MPT_LevelsANINCal :: MPT_LevelsANINCal()
{
        
        
}
MPT_LevelsANINCal :: ~MPT_LevelsANINCal()
{


}
void MPT_LevelsCVCal::TaskSetup(const utl_IPinML& iPins)
{
        
}
void MPT_LevelsCVCal::TaskCleanup(const utl_IPinML& iPins)
{
        
}
MPT_LevelsCVCal :: MPT_LevelsCVCal()
{
        
        
}
MPT_LevelsCVCal :: ~MPT_LevelsCVCal()
{


}

//******************************************************************************
// MeasureCalLevels()
//   Measures one VIH, VIL, or VTT test point using the PMU,
//   and collects the value into the LevelsCalData structure.
//  
// Bugs according to Lew:
// - Processes the data at every test point, which is invalid.
//   Processing should not occur until all test points are collected.
//******************************************************************************

/*******************************************************************************
Method :         bool MeasureLevels(const utl_IPinML& Pins,DCV::GenericDlog *dlog,
                                                        TornadoDcvUtil *dcvUtil,MPTLevelsUtil  *levelsUtil, char * comment1,
                                                        double voltage, double highLimit,double lowLimit)
Description: Common metnod for measurement and datalogging of Levels depending on
                                                 the input parameters.
*******************************************************************************/
bool MeasureCalLevels(
   const utl_IPinML& iPins,
   DCV::GenericDlog *dlog,
   TornadoDcvUtil *dcvUtil,
   MPTLevelsUtil  *levelsUtil,
   char * comment1,
   MPTLevelsUtil::LevelType LT,
   DCV::MptCalfactorBase &LevelsCalData,
   AdcTransferBase *pAdcbase,
   double voltage,
   std::vector<double> expectedValues1D,
   double specLo,
   double specHi,
   double tight_specLo,
   double tight_specHi,
   double Tight_range_Lo,
   double Tight_range_Hi,
   int testIndex,
   bool loadDftCal)
{
//   int        test_id  = 0;   // test id      
//   int        test_id_increment_value = 0;
   bool       status = false;
   int        tstPtIndex = 0;
   int        pePinOffset = 0;
   double     highLimit, lowLimit;
   int        numSamples = 100;
   double     measVolts;
   bool simMode =  UTL_SYSTEMDIAG::IsSimulationMode();
   tstPtIndex = testIndex;
   FloatM1D result;
   UTL::FloatM simResult(voltage);
   utl_IPinMLIter pinItr;

   PpmuDriverControl ppmuDriveControl;

   if (iPins.GetNumPins() > 0)
   {
      LevelsCalData.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
      if (loadDftCal)
          LevelsCalData.MptInitCal(iPins); //initialize and load calfactors
      FloatM1D results(iPins.GetNumPins());
      ComputeLimits(voltage,specLo,specHi,tight_specLo,tight_specHi,Tight_range_Lo,Tight_range_Hi,highLimit ,lowLimit );
      
      status = levelsUtil->SetDriverLevels(iPins,LT,voltage);
      
      unsigned int vectorIndex = 0;
      for (pePinOffset = 0; pePinOffset < MPT_MAX_PINS_PER_PE; pePinOffset++)
      {
         PinGroupFilter filtByPeGrpPinOffset(iPins, MPT_MAX_PINS_PER_PE, pePinOffset); 
         utl_IPinML pinInfoByPeGrpPinOffset(filtByPeGrpPinOffset.PinMLGroup());
         
         if (pinInfoByPeGrpPinOffset.GetNumPins() >0 )
         { 
            FloatS1D simValueS1D(pinInfoByPeGrpPinOffset.GetNumPins(), voltage);                           
            FloatS1D adcMeas1D(pinInfoByPeGrpPinOffset.GetNumPins());
            
            dcvUtil->connectPpmuInternaltoPpmuBus(pinInfoByPeGrpPinOffset, TornadoDcvUtil::PPMU_CONNECT_INT_EF_AND_ES);//1 per channel
            dcvUtil->connectPpmuBustoPeCalBus(pinInfoByPeGrpPinOffset, TornadoDcvUtil::PPMU_CONNECT_EF_AND_ES);//1 per PEIC

            ppmuDriveControl.Disconnect(pinInfoByPeGrpPinOffset);       
            
			microSecDelay(iPins, 1000);

            //make measurement
            dcvUtil->readADCVoltageMeasure(pinInfoByPeGrpPinOffset, //pgid containing max 1 pin per ADC
                                           numSamples, //number of samples averaged
                                           adcMeas1D, //returned ADC measurements
                                           simValueS1D);//sim value
            
            UTL::RWFloatS1DIter adcMeasItr = adcMeas1D.Begin();
            for (utl_IPinMLIter pinIter(pinInfoByPeGrpPinOffset.Begin()); !pinIter.End(); ++pinIter)
            {
               const Core::ResourceItem &rsrc(pinIter->GetTesterBusResourceItem());
               LevelsCalData.pinInfoStatusData1D[vectorIndex].slot = rsrc.getSlotId();
               LevelsCalData.pinInfoStatusData1D[vectorIndex].chNum = rsrc.getInstrRelativeId();
               LevelsCalData.pinInfoStatusData1D[vectorIndex].expect1D.push_back(expectedValues1D.at(tstPtIndex));
               LevelsCalData.pinInfoStatusData1D[vectorIndex].meas1D.push_back(*adcMeasItr);
               measVolts = *adcMeasItr;
               if(simMode) measVolts = voltage;

               status &= dlog->DLog(
				/* testID   */ testIndex, //test_id+test_id_increment_value,
                                /* slot     */ rsrc.getSlotId(),
                                /* chan     */ rsrc.getInstrRelativeId(),
                                /* value    */ measVolts,
                                /* expected */ voltage,
                                /* loLim    */ lowLimit,
                                /* hiLim    */ highLimit,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ comment1,
                                /* digits   */ 3);

               ++adcMeasItr;
               vectorIndex++;
            }
            ppmuDriveControl.Restore(pinInfoByPeGrpPinOffset);       
            dcvUtil->connectPpmuInternaltoPpmuBus(pinInfoByPeGrpPinOffset, TornadoDcvUtil::PPMU_DISCONNECT_INT_EF_AND_ES);
            dcvUtil->connectPpmuBustoPeCalBus(pinInfoByPeGrpPinOffset, TornadoDcvUtil::PPMU_DISCONNECT_EF_AND_ES);//1 per PEIC

         }
      }
   }
   return status;
}


/*************************************************************************************
Method      : bool GetSpecRangeAndLimt(double specLo,double specHi,double tight_specLo,
double tight_specHi,double Wide_range_Lo,double Wide_range_Hi,double Tight_range_Lo,
double Tight_range_Hi);
         
Description :  pass the limit specs and  range the input parameters.
*******************************************************************************/

void ComputeLimits(double measVolts, double specLo,double specHi,double tight_specLo,double tight_specHi,
                double Tight_range_Lo,double Tight_range_Hi,double& high_Limit ,double& low_Limit )
{               
                if ((measVolts <= Tight_range_Hi) && (measVolts >= Tight_range_Lo))
                {
                                high_Limit = measVolts + tight_specHi;
                low_Limit =  measVolts + tight_specLo;
                }
                else
                {
                                high_Limit = measVolts + specHi;
                low_Limit =  measVolts + specLo;
                }       
        
}

/*************************************************************************************
Method      : void set_pinConfiguration(int wrData)

Description :  set the pin direction in register DUT_PIN_CFG
*******************************************************************************/

void set_pinConfiguration(const utl_IPinML& pins,int wrData)
{
        int regAddr = DUT_PIN_CFG;

        // Translate utl_IPinML to Core::Resource
        const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

        // The INT_EF / ES switches are one per pin.  No pin list filtering is
        // necessary.

        // Define HWContext and register once, before writing to registers.
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

        // Loop through all selected PPMU's.
        for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
                // Push resource into the hardware context for aLTXC_PHX_MP1_SN11434490.xmlccess.
                Core::HWContext::ResourcePusher pushit(hwc, *rItr);
                reg.setResource(hwc.getResource());
                reg.write(regAddr, wrData);
  }
        
}

void MPT_LevelsANINCal :: ConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil)
{
   double          simVal = 0.5;
   unsigned int    data;


        PinGroupFilter filtGrpByPe(iPins,dcvUtil->MPT_NUM_CHANNELS_PER_PE);
        CageIPinMLMap cagePinGrpByPEMap(filtGrpByPe.CagePinMLGroupMap());
        CageIPinMLMap::iterator cageItr;
        utl_IPinML ThisCagePinMl;
        Core::Resource perCagegroupRsrc;
        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

        // Define HWContext and register once, before writing to registers.
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
        FloatS1D results(iPins.GetNumPins());
        FloatS1D simResults( iPins.GetNumPins(),simVal);
        
        // disconnect any resistoras and switches
//not necessary        dcvUtil->connectResistorToCalBus(iPins,TornadoDcvUtil::CAL_RESISTOR_DISCONNECT,TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS);    
                //wait 100 usecs
        TIME.Wait(100e-6);

        for (cageItr = cagePinGrpByPEMap.begin(); cageItr!= cagePinGrpByPEMap.end(); cageItr++ )
        {
                ThisCagePinMl =((*cageItr).second); // this contains all the pins for this cage
                const Core::Resource perCagegroupRsrc(ThisCagePinMl.GetFilteredTesterBusResource());


                          for (Core::SegmentRsrcIter sItr(perCagegroupRsrc); !sItr.atEnd(); ++sItr)
                {
                //int slot = sItr.getSlotId();  
                                        // Push resource into the hardware context for access.
                                        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
                                        reg.setResource(hwc.getResource());     
					data = CAL_LOAD_CTL_RCAL_LOAD_SWS_WE | (CAL_LOAD_CTL_RCAL_LOAD_SWS);


                                //      data = (CAL_SWITCH_CTL_BD_CHF_WE |
                                //      CAL_SWITCH_CTL_BD_CHS_WE );
					//this should be a driver call dcvUtil
                                        data = (CAL_SWITCH_CTL_BD_CHF_WE |CAL_SWITCH_CTL_BD_CHF |
                                        CAL_SWITCH_CTL_BD_CHS |
                                        CAL_SWITCH_CTL_BD_CHS_WE );

                  reg.write(CAL_SWITCH_CTL, data);

                      // reg.write(CAL_SWITCH_CTL, data);
                        }
        
        }

                TIME.Wait(100e-6);
        
                                                                                         
                data = LTXC::PHX_MP1::SEG1::PAT::CAL_LOAD_CTL_CON_D_CAL_WE | 
                                                                                         LTXC::PHX_MP1::SEG1::PAT::CAL_LOAD_CTL_CON_D_CAL ;
                                                                                         

                // Loop through all selected boards.
                for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
                // Push resource into the hardware context for access.
                Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
                reg.setResource(hwc.getResource());
                reg.write(CAL_LOAD_CTL, data);
        }
                        // Wait 100us
                TIME.Wait(1000e-6);
        
		return ;
}

void MPT_LevelsANINCal :: DisConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil)
{
   // Get HW context
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());  
   
   // Get resources
   const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
   
   for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
      Core::HWContext::ResourcePusher pushit(hwc, *sItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());    
      
      reg.write(CAL_LOAD_CTL, CAL_LOAD_CTL_CON_D_CAL_WE);
      
      // Wait 100us
      TIME.Wait(100e-6);
   }   
}


