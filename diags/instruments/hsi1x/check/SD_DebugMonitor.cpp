
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2018 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD_DebugMonitor.cpp
// Description:
//   Implementation that check Debug Monitor signals.
//
//////////////////////////////////////////////////////////////////////////////////////


#include "SD_DebugMonitor.h"
#include "dev/TaskFactory.h"
#include "UDSTask.h"
#include "SD1_Check_TestID_Registry.h"

#include "genericDlog.h"                             // for GenericDlog
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
///#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dev/PinGroupFilter.h"

#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"
#include "testerbus/hwaccess/HWContext.h"


#include "config/phx_hsi1x/SV3D_RegDefinition.h"

#include "cosmlib/numeric/EngValue.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

#include "dev/UTLDriver.h"
#include "dev/UTLDriverManager.h"

#include "dev/DcvApiDiagSupport.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

#include "cosmlib/time/CpuTickTime.h"
#include "../common/SD1_DiagUtil.h"
#include "common/SD_PpmuUtil.h"
#include "DcvPmu.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

namespace{


}//end of namespace

//Generic initialize standard datalog parameters
SD_DebugMonitor::SD_DebugMonitor()
{
  Neg2V25_RawDlogId = 0;
  BDGSDlogId = 1000;
  Pos4V75_TempVDlogId = 2000;
  Pos4V75_TempDlogId = 3000;
  Neg2V25_TempVDlogId = 4000;
  Neg2V25_TempDlogId = 5000;

  Neg2V25_RawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Neg2V25 Raw ";
  BDGSDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", BDGS ";
  Pos4V75_TempVDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Pos4V75 Temperature in Volts ";
  Pos4V75_TempDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Pos4V75 Temperature ";
  Neg2V25_TempVDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Neg2V25 Temperature in Volts" ;
  Neg2V25_TempDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Neg2V25 Temperature ";
}

void SD_DebugMonitor::TaskSetup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, false);
  SD1DcvUtil::connectSwitchtoCalbus(iPins, N2V25_RAW | BDGS | CAL_DAC_MUX | V4V75_TEMP | NEG2V25_TEMP, OTHER_TYPE, DISCONNECT);
}

bool SD_DebugMonitor::runtest(const utl_IPinML& iPins, int dcvMode)
{
  bool status(true);
  isSim = LTXC::Core::TesterBusIf().isSimMode();

  // generic parameters
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  DiagSupportLib::GetTaskLimits("Neg2V25_Raw", Neg2V25_RawExpect, Neg2V25_RawLoLimit, Neg2V25_RawHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("BDGS", BDGSExpect, BDGSLoLimit, BDGSHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Pos4V75_TempV", Pos4V75_TempVExpect, Pos4V75_TempVLoLimit, Pos4V75_TempVHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Pos4V75_Temp", Pos4V75_TempExpect, Pos4V75_TempLoLimit, Pos4V75_TempHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Neg2V25_TempV", Neg2V25_TempVExpect, Neg2V25_TempVLoLimit, Neg2V25_TempVHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Neg2V25_Temp", Neg2V25_TempExpect, Neg2V25_TempLoLimit, Neg2V25_TempHiLimit, 0.0, 0.0, 0.0);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinML = ((*cageItr).second); // this contains all the selected pins for this cage
    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

    //1.  Connect THCTL MV to HF and LF.

    int thcSlotNum(FIRST_THCTL_SLOT);
    if (cageNum==1)
      thcSlotNum = SECOND_THCTL_SLOT;
    g_pmu->init(thcSlotNum);

    // Iterate over slots
    for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
      utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
      PinML PinMSlotFirstPin(UTL_GetPinMFromPgid((*iPinsPerSlot.Begin()).GetPgid()));
      utl_IPinML iPinsSlotFirstPin = UTL_GetInternalPinML(PinMSlotFirstPin);

      //PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
      int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());
      int const chan((*iPinsPerSlot.Begin()).GetBoardChannel());

      double Neg2V25_RawMeas = 0.0;
      double BDGSMeas = 0.0;
      double Pos4V75_TempVMeas = 0.0;
      double Pos4V75_TempMeas = 0.0;
      double Neg2V25_TempVMeas = 0.0;
      double Neg2V25_TempMeas = 0.0;

      g_pmu->gate_off(slot, 1);
      g_pmu->close_relay_cal_bus(slot, 1);
      g_pmu->gate_on(slot, 1);
      g_pmu->set_measure_mode_voltage(slot, 1, 10.0);

      SD1DcvUtil::connectCalBusToBackplane(iPinsSlotFirstPin, HF | LF, CONNECT);

      //2.  Close switches MONITOR_TO_HF and N2V25_RAW (reg CAL_RLY_CAL_1A).

      SD1DcvUtil::connectSwitchtoCalbus( iPinsSlotFirstPin, MONITOR_TO_HF | N2V25_RAW, OTHER_TYPE, CONNECT);
      hwc.usDelay().wait(reg.getTag(10000).get()); // Delay 10 mS before doing the THCTL measure

      //3.  MV on THCTL and save as N2V25_RAW.

      g_pmu->measure(slot, 1, &Neg2V25_RawMeas);

      if(isSim)
        Neg2V25_RawMeas = Neg2V25_RawExpect;

      status &= GenericDlog::DLog(
          /* testID   */ Neg2V25_RawDlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ Neg2V25_RawMeas,
          /* expected */ Neg2V25_RawExpect,
          /* loLim    */ Neg2V25_RawLoLimit,
          /* hiLim    */ Neg2V25_RawHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ Neg2V25_RawDlogMsg.str().c_str());

      //4.  Open switch N2V25_RAW and close BDGS.

      SD1DcvUtil::connectSwitchtoCalbus( iPinsSlotFirstPin, N2V25_RAW, OTHER_TYPE, DISCONNECT);
      SD1DcvUtil::connectSwitchtoCalbus( iPinsSlotFirstPin, BDGS, OTHER_TYPE, CONNECT);
      hwc.usDelay().wait(reg.getTag(10000).get()); // Delay 10 mS before doing the THCTL measure

      //5.  MV on THCTL and save as BDGS.

      g_pmu->measure(slot, 1, &BDGSMeas);

      if(isSim)
        BDGSMeas = BDGSExpect;

      status &= GenericDlog::DLog(
        /* testID   */ BDGSDlogId,
        /* slot     */ slot,
        /* chan     */ chan+1,
        /* value    */ BDGSMeas,
        /* expected */ BDGSExpect,
        /* loLim    */ BDGSLoLimit,
        /* hiLim    */ BDGSHiLimit,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ BDGSDlogMsg.str().c_str());

      //6.  Open switch BDGS and close V4V75_TEMP.

      SD1DcvUtil::connectSwitchtoCalbus( iPinsSlotFirstPin, BDGS, OTHER_TYPE, DISCONNECT);
      SD1DcvUtil::connectSwitchtoCalbus( iPinsSlotFirstPin, V4V75_TEMP, OTHER_TYPE, CONNECT);
      hwc.usDelay().wait(reg.getTag(10000).get()); // Delay 10 mS before doing the THCTL measure

      //7.  MV on THCTL, save as V4V75_TEMP, and calculate
      //T4V75 = V4V75_TEMP/0.0095 - 1.32 in degrees Celsius.

      g_pmu->measure(slot, 1, &Pos4V75_TempVMeas);

      if(isSim)
        Pos4V75_TempVMeas = Pos4V75_TempVExpect;

      Pos4V75_TempMeas = Pos4V75_TempVMeas/0.0095 - 1.32;

      status &= GenericDlog::DLog(
          /* testID   */ Pos4V75_TempVDlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ Pos4V75_TempVMeas,
          /* expected */ Pos4V75_TempVExpect,
          /* loLim    */ Pos4V75_TempVLoLimit,
          /* hiLim    */ Pos4V75_TempVHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ Pos4V75_TempVDlogMsg.str().c_str());

      status &= GenericDlog::DLog(
          /* testID   */ Pos4V75_TempDlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ Pos4V75_TempMeas,
          /* expected */ Pos4V75_TempExpect,
          /* loLim    */ Pos4V75_TempLoLimit,
          /* hiLim    */ Pos4V75_TempHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_DEGREE,
          /* comment  */ Pos4V75_TempDlogMsg.str().c_str());

      //8.  Open switch V4V75_TEMP and close NEG2V25_TEMP.

      SD1DcvUtil::connectSwitchtoCalbus( iPinsSlotFirstPin, V4V75_TEMP, OTHER_TYPE, DISCONNECT);
      SD1DcvUtil::connectSwitchtoCalbus( iPinsSlotFirstPin, NEG2V25_TEMP, OTHER_TYPE, CONNECT);
      hwc.usDelay().wait(reg.getTag(10000).get()); // Delay 10 mS before doing the THCTL measure

      //9.  MV on THCTL and save as NEG2V25_TEMP, and calculate
      //TN2V25 = (NEG2V25_TEMP – N2V25_RAW)/0.0095 - 1.32 in degrees Celsius.

      g_pmu->measure(slot, 1, &Neg2V25_TempVMeas);
      Neg2V25_TempVMeas -= Neg2V25_RawMeas;

      if (isSim)
        Neg2V25_TempVMeas = Neg2V25_TempVExpect;

      Neg2V25_TempMeas = Neg2V25_TempVMeas / 0.0095 - 1.32;

      status &= GenericDlog::DLog(
        /* testID   */ Neg2V25_TempVDlogId,
        /* slot     */ slot,
        /* chan     */ chan+1,
        /* value    */ Neg2V25_TempVMeas,
        /* expected */ Neg2V25_TempVExpect,
        /* loLim    */ Neg2V25_TempVLoLimit,
        /* hiLim    */ Neg2V25_TempVHiLimit,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ Neg2V25_TempVDlogMsg.str().c_str());

      status &= GenericDlog::DLog(
        /* testID   */ Neg2V25_TempDlogId,
        /* slot     */ slot,
        /* chan     */ chan+1,
        /* value    */ Neg2V25_TempMeas,
        /* expected */ Neg2V25_TempExpect,
        /* loLim    */ Neg2V25_TempLoLimit,
        /* hiLim    */ Neg2V25_TempHiLimit,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_DEGREE,
        /* comment  */ Neg2V25_TempDlogMsg.str().c_str());

      //10.  Open switch NEG2V25_TEMP.

      SD1DcvUtil::connectSwitchtoCalbus( iPinsSlotFirstPin, NEG2V25_TEMP, OTHER_TYPE, DISCONNECT);

      //11. Disconnect THCTL

      SD1DcvUtil::connectCalBusToBackplane(iPinsSlotFirstPin, HF | LF, DISCONNECT);

      g_pmu->gate_off(slot, 1);
      g_pmu->open_relay_cal_bus(slot, 1);     
    }
  } //for cageItr

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

LTXC::DCVAPI::DiagStatus SD_DebugMonitor::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
    case CHECKER:
      DCV::GenericDlog::useRegistry(SD1_ck_Registry);
      break;
  default:
    break;
  }

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list

  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void SD_DebugMonitor::TaskCleanup(const utl_IPinML& iPins){
  SD1DcvUtil::safeDisconnect(iPins);
  SD1DcvUtil::connectSwitchtoCalbus(iPins, 0xFFFF, OTHER_TYPE, DISCONNECT); //disconnect all non-force/sense switches
  SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_GND, OTHER_TYPE, CONNECT);
  SD1DcvUtil::connectCalBusToBackplane(iPins, CALBUS_ALL, DISCONNECT);

  PpmuDcvUtil::getInstance()->setDutsafe(iPins, true);
}
