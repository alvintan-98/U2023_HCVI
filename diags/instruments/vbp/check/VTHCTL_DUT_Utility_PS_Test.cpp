//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2010 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: VTHCTL_DUT_Utility_PS_Test.cpp
// Created: Mar 10, 2016
// Description:
//             Implementation of class for VTHCTL DUT utility power supply test.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#include "TestIDRegistry.h"
#include "VTHCTL_DUT_Utility_PS_Test.h"
#include "system/diag/SYSTEMDiag.h"                             //for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info

#include <math.h>

//Define where the registers live to shorten the names being used
using namespace LTXC::PHX_VTAP::SEG2::VTMC;
using namespace std;

struct DCV_PS_CONV_INFO
{
      unsigned int psReadReg;  //Register to read DUT PS Value from
      unsigned int psEnable;   //Bit to enable DUT PS
      unsigned int psWE;       //Write enable bit for DUT PS enable
      float psMultVal;          //Value to multiply read back DUT PS value
      float psOffsetVal;        //Additional offset for DUT PS readback
};

static map <std::string, DCV_PS_CONV_INFO> psConvInfo;

struct DCV_PS_LIM_INFO
{
      const char *psLimName;  //
//      std::string psLimName;  //
      float expValDefault;      //
      float lowLimDefault;      //
      float highLimDefault;     //
};

static map <std::string, DCV_PS_LIM_INFO> psInfo;

//StuffLimitDefaults
//This function takes the PS name, a default value and a spec
//and stuffs the default limit array with the calculated limits
static void StuffLimitDefaults( std::string psRef,   //Index into map
                                map<std::string, DCV_PS_LIM_INFO> &inMap,
                                const char *limName,
                                float psDefault,
                                float psSpec )
{
   inMap[psRef].psLimName = limName;
   inMap[psRef].expValDefault  = psDefault;
   inMap[psRef].lowLimDefault  = inMap[psRef].expValDefault - (fabs(psDefault) * psSpec);
   inMap[psRef].highLimDefault = inMap[psRef].expValDefault + (fabs(psDefault) * psSpec);
}

void VTHCTL_DUT_Utility_PS_Test::InitParams()
{
}

void VTHCTL_DUT_Utility_PS_Test::TaskSetup()
{
}

//
//GetPS_Meas
//This mimics the way that the SDU bring-up panel makes DUT PS measurements.
//
static double GetPS_Meas(std::string psRef,
                         int slotNum)
{
   signed int readVal =  UTL_SYSTEMDIAG::ReadRegister(psConvInfo[psRef].psReadReg, slotNum, 2);

   double retVal = ((readVal * 0.0005) + psConvInfo[psRef].psOffsetVal) * psConvInfo[psRef].psMultVal;

   return retVal;
}
//extern DMDTesterApi *tester;

void VTHCTL_DUT_Utility_PS_Test::DCVTaskExecute()
{

   FloatS expVal, limLow, limHigh, measVal;

   const int DLOG_INCREMENT = 10;
   int testID = 0;

   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle("DUT Board Utility Power Test");

   //============================================================
   //Stuff limit structure with default values.

   const char *DCV_SDUP5V_NAME   = "P5V";
   const char *DCV_SDUP15V_NAME  = "P15V";
   const char *DCV_SDUN15V_NAME  = "N15V";
   // const char *DCV_SDUP48V_NAME  = "P48V";

   //These limit names MUST match the ones used in the XML file
   //const char *DCV_P3_3V_LIM     = "SDUP3_3V_LIM";
   const char *DCV_P5V_UTIL_LIM  = "SDUP5V_LIM";
   const char *DCV_P15V_UTIL_LIM = "SDUP15V_LIM";
   const char *DCV_N15V_UTIL_LIM = "SDUN15V_LIM";

   //Nominal supply values
   const double DCV_P5V_UTIL_NOM  = 5.0;
   const double DCV_P15V_UTIL_NOM = 15.0;
   const double DCV_N15V_UTIL_NOM = -15.0;

   const double DCV_BOARD_P3_3V_ERROR_SPEC = 0.05;  //Arbitrary 5% limit - need real number
   const double DCV_DUT_PS_ERROR_SPEC = 0.20;  //20% limit for PS measurements

   //psInfo is a STL map with the PS name used as the index.
   StuffLimitDefaults(DCV_SDUP5V_NAME,  psInfo, DCV_P5V_UTIL_LIM, DCV_P5V_UTIL_NOM, DCV_DUT_PS_ERROR_SPEC);

   StuffLimitDefaults(DCV_SDUP15V_NAME, psInfo, DCV_P15V_UTIL_LIM, DCV_P15V_UTIL_NOM, DCV_DUT_PS_ERROR_SPEC);

   StuffLimitDefaults(DCV_SDUN15V_NAME, psInfo, DCV_N15V_UTIL_LIM, DCV_N15V_UTIL_NOM, DCV_DUT_PS_ERROR_SPEC);

   //============================================================

   psConvInfo[DCV_SDUP5V_NAME].psReadReg   = LBPS_5V;
   psConvInfo[DCV_SDUP5V_NAME].psEnable    = LBPS_CSR_PWR_EN_5V;
   psConvInfo[DCV_SDUP5V_NAME].psWE        = LBPS_CSR_PWR_EN_5V_WE;
   psConvInfo[DCV_SDUP5V_NAME].psMultVal   = 4.01;
   psConvInfo[DCV_SDUP5V_NAME].psOffsetVal = 0.0;

   psConvInfo[DCV_SDUP15V_NAME].psReadReg   = LBPS_15V;
   psConvInfo[DCV_SDUP15V_NAME].psEnable    = LBPS_CSR_PWR_EN_15V;
   psConvInfo[DCV_SDUP15V_NAME].psWE        = LBPS_CSR_PWR_EN_15V_WE;
   psConvInfo[DCV_SDUP15V_NAME].psMultVal   = 14.3;
   psConvInfo[DCV_SDUP15V_NAME].psOffsetVal = 0.0;

   psConvInfo[DCV_SDUN15V_NAME].psReadReg   = LBPS_M15V;
   psConvInfo[DCV_SDUN15V_NAME].psEnable    = LBPS_CSR_PWR_EN_M15V;
   psConvInfo[DCV_SDUN15V_NAME].psWE        = LBPS_CSR_PWR_EN_M15V_WE;
   psConvInfo[DCV_SDUN15V_NAME].psMultVal   = -10.0;
   psConvInfo[DCV_SDUN15V_NAME].psOffsetVal = 0;

   //============================================================

   double PS_Enable_Delay = 100e-3;
   const char *PS_Delay_Name ="PS_Delay";
   std::string dlogComment;

   //Get all pins that match the Hardware Type Attribute in Task Description
   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

   int curSlot = -1;
   int slotNum = -1;

   curSlot = -1;

   for (utl_IPinMLIter taskConfiguredPinsIter = taskConfiguredIPinML.Begin(); !taskConfiguredPinsIter.End(); taskConfiguredPinsIter++)
   {
      const StringS pinName = EV_Pgid((*taskConfiguredPinsIter).GetPgid()).GetName();
      slotNum = (*taskConfiguredPinsIter).GetBoardSlot();
      if (slotNum != curSlot)
      {
         testID = 0;  //reset testID
         curSlot = slotNum;
      }

      int psNum = (*taskConfiguredPinsIter).GetBoardChannel();
      int nameCnt = 0;
      double measVal = 0.0;
      for (std::map<std::string, DCV_PS_LIM_INFO>::iterator it=psInfo.begin(); it!=psInfo.end(); ++it){

        std::string baseName(it->first);
      dlogComment = "Testing SDU DUT utility power supply " + baseName + " ON";

      //Enable diag mode
      UTL_SYSTEMDIAG::WriteRegister(LB_CSR, slotNum, 2, LB_CSR_DIAG_MODE | LB_CSR_DIAG_MODE_WE);

      //Enable supply being tested
      int psWrVal = psConvInfo[baseName].psEnable | psConvInfo[baseName].psWE;
      UTL_SYSTEMDIAG::WriteRegister(LBPS_CSR, slotNum, 2, psWrVal);
      TIME.QueueDelay(PS_Delay_Name, PS_Enable_Delay);
      TIME.Wait(PS_Delay_Name);

      // Get TaskLimits 
      if (!GetTaskLimits (psInfo[baseName].psLimName,       //Limit name based on pin name
                          expVal, limLow, limHigh,          //Limits returned by function
                          psInfo[baseName].expValDefault,   //Default expected
                          psInfo[baseName].lowLimDefault,   //Default low limit
                          psInfo[baseName].highLimDefault)) //Default high limit
      {
         std::cout << "Limit Parameter " << psInfo[baseName].psLimName << " not found." << endl;
         TaskNoError = false;
         return;
      }

      measVal = GetPS_Meas(baseName, slotNum);
      if (UTL_SYSTEMDIAG::TesterSimulated())
        measVal=expVal;

      m_dlog->DLog(testID,      //const int testID
                                 slotNum,   //const int slot
                                 psNum,       //const int channel
                                 measVal,   //const double value
                                 expVal,    //const double expected
                                 limLow,    //const double loLimit
                                 limHigh,    //const double hiLimit
                                 DCV::DLOG_SCALE_NONE,  //const DCV::DLOG_SCALE_ENUM  displayScaling
                                 DCV::DLOG_UNIT_VOLT,   //const DCV::DLOG_UNIT_ENUM   baseUnit
                                 dlogComment.c_str(),  //const char *comment
                                 3     //const int numDigits=6,
         );     //const DCV::STDF_RATIO_ENUM  stdfRatio=DCV::STDF_RATIO_LINEAR

      testID += DLOG_INCREMENT;

      //Disable supply being tested
      UTL_SYSTEMDIAG::WriteRegister(LBPS_CSR, slotNum, 2, psConvInfo[baseName].psWE);
      TIME.QueueDelay(PS_Delay_Name, PS_Enable_Delay);
      TIME.Wait(PS_Delay_Name);

//The original intent here was to shut down the power supply and see that
//it does indeed turn off.  The issue is that it takes a very long time
//(> 1 sec) for the unloaded PS to get to zero so I'm leaving this test 
//out for the time being.
//      dlogComment = "Testing SDU DUT utility power supply " + pinName + " OFF";
//
//      //Remeasure power supply to make sure it turned off
//      measVal = GetPS_Meas(baseName, slotNum);
//      m_dlog->DLog(testID, slotNum, psNum,
//                                 measVal, 0.0, -100e-3, 100e-3,
//                                 DCV::DLOG_SCALE_NONE,
//                                 DCV::DLOG_UNIT_VOLT,
//                                 dlogComment.c_str(),  //const char *comment
//                                 3     //const int numDigits=6,
//         );     //const DCV::STDF_RATIO_ENUM  stdfRatio=DCV::STDF_RATIO_LINEAR

      testID += DLOG_INCREMENT;

      //Disable diag mode
      UTL_SYSTEMDIAG::WriteRegister(LB_CSR, slotNum, 2, LB_CSR_DIAG_MODE_WE);
      }
   }  //input pin loop
}


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void VTHCTL_DUT_Utility_PS_Test::TaskCleanup(bool /*is_reset*/)
{
}


void VTHCTL_DUT_Utility_PS_Test::UpdateCharParams()
{
}

