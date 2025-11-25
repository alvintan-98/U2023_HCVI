
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2018 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Hossein Moghadam
// Module : SD_CalfileTask.cpp
// Created: 9/13/2018
// Description: 
//             Cal routine
//
//
///////////////////////////////////////////////////////////////////////////


#include "SD_CalfileTask.h"  //class definition.
#include <iostream>
#include <string>
#include "Unison.h"
#include "UnisonDiag.h"
#include "dev/PinGroupFilter.h"
// // These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "support_lib/hsix/cal_data/HSI1xCalData.h"
#include "support_lib/hsix/cal_dumper/HSIxCalDumperMrg.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "core/testerbus/hwaccess/HWContext.h" // for HWContext and Register
#include "core/instrument_generic/generic/Instrument.h"         // Core::Instrument
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/ThreadInfo.h"//LTXC::Core::TesterBus::ThreadInfo
#include "testerbus/resource/SlotRsrcIter.h"                    // for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"
#include "cal/SD1_Cal_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "genericDlog.h"                             // for GenericDlog
#include "SD1_DiagUtil.h"

using namespace LTXC;
using namespace DCV;
using namespace Core;

namespace{

  bool useCalfile() {
    static bool cal = !!::getenv("CAL_DONT_USE_EEPROM");
    return cal;
  }

  const char signature[] = "AaBbCcDdZz";  // String to identify the board has been calibrated.
};

// Load Default Calibration. This is called at the beginning of the Checker flow
LTXC::DCVAPI::DiagStatus SD_LoadDefaultCal::Execute(const utl_IPinML& iPins)
{
  int verbose(0);
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
    
    Helios::HSI2xCalData *calData = 0;

    if (useCalfile())
      calData = &Helios::HSI2xCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::READONLY_CAL, true, true);
    else
      calData = &Helios::HSI2xCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::READONLY_CAL, true, false, true);

    // need to write default for each field since the write default to all fields doesn't work
    // due to opening CalData in the read-only mode
    {
      Core::Resource const & rsrc(calData->factoryCal.mv.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData->factoryCal.mv.writeDefaultsToHw(hwc, true);
    }
    {
      Core::Resource const & rsrc(calData->factoryCal.dacOverlap.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData->factoryCal.dacOverlap.writeDefaultsToHw(hwc, true);
    }
    {
      Core::Resource const & rsrc(calData->factoryCal.fv.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData->factoryCal.fv.writeDefaultsToHw(hwc, true);
    }
    {
      Core::Resource const & rsrc(calData->factoryCal.cv.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData->factoryCal.cv.writeDefaultsToHw(hwc, true);
    }
    {
      Core::Resource const & rsrc(calData->factoryCal.fisrc.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData->factoryCal.fisrc.writeDefaultsToHw(hwc, true);
    }
    {
      Core::Resource const & rsrc(calData->factoryCal.fisnk.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData->factoryCal.fisnk.writeDefaultsToHw(hwc, true);
    }
    {
      Core::Resource const & rsrc(calData->factoryCal.mi.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData->factoryCal.mi.writeDefaultsToHw(hwc, true);
    }
    {
      Core::Resource const & rsrc(calData->factoryCal.cm.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData->factoryCal.cm.writeDefaultsToHw(hwc, true);
    }

    DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  //For SMC+ status
  }
  if (verbose & 0x2) {
    HSIxCalDumperMrg::getInstance()->dump();
    DCV::GenericDlog::DLog(
      1111,                    //const int testID
      2,     //const int slot
      0,                       //const int channel
      PASS,                     //const double value
      PASS,                    //const double expected
      PASS,                    //const double loLimit
      PASS,                    //const double hiLimit
      DCV::DLOG_SCALE_NONE,    //const DCV::DLOG_SCALE_ENUM  displayScaling
      DCV::DLOG_UNIT_INT,      //const DCV::DLOG_UNIT_ENUM   baseUnit
      "Debug loading default cal",  //const char *comment
      0                        //const int numDigits=6,
    );
  }

  return  DCVAPI::DIAGSTATUS_PASS ;
}

// Load Calibration. This is called at the beginning of the Calibration and the verify flow as a
// mandatory task
LTXC::DCVAPI::DiagStatus SD_LoadCal::Execute(const utl_IPinML& iPins)
{
  int taskMode(0);
  int verbose(0);
  bool isHsi2x = true;
  DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", taskMode);
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  std::string const taskName(DCVAPI::DiagSupportAPI::GetExternalName());

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents  

    if (taskName.compare("Load Calfile") == 0 || taskName.compare("LoadCalfileV") == 0) {

      Core::Resource hsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
      hsi2xRsrc &= *slotItr;
      if (hsi2xRsrc.any()) { //set HSI2x calmode
        Helios::HSI2xCalData *calData = 0;
        isHsi2x = true;
        if (taskMode == 2) {

          if (useCalfile())
            calData = &Helios::HSI2xCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL, true, true);
          else
            calData = &Helios::HSI2xCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FACTORY_CAL, true, false, true);

        } else {

          if (useCalfile())
            calData = &Helios::HSI2xCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::READONLY_CAL, true, true);
          else
            calData = &Helios::HSI2xCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::READONLY_CAL, true, false, true);

        }
        try { // catch the exception in case of bad calData from EPROM or file and outout the error message
          calData->writeDataToHw(hwc); //cal data written to HW, calstruct not modified.
        } catch (Cosmos::BaseException &exc) {
          std::cout<<std::endl
            <<"**** Warning: Error writing calData to hardware."<<std::endl
            <<" Instrument="<<slotItr.currInstrInfo()->getName()
            <<" Slot="<<slotItr.currInstrInfo()->getSlotId()
            <<", error:"<<exc.getErrorData().getDetail()
            <<std::endl;
          exc.reThrow();
        }
      } else { //set HSI1x calmode
        isHsi2x = false;
        if (taskMode == 2) {

          if (useCalfile())
            Helios::HSI1xCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL, true, true);
          else
            Helios::HSI1xCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FACTORY_CAL, true, false, true);
        }
      }

      DCV::GenericDlog::DLogPassMessage(slotItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
    }
  }
  if (verbose & 0x2 && isHsi2x) {
    HSIxCalDumperMrg::getInstance()->dump();
    DCV::GenericDlog::DLog(
      2222,                    //const int testID
      2,     //const int slot
      0,                       //const int channel
      PASS,                     //const double value
      PASS,                    //const double expected
      PASS,                    //const double loLimit
      PASS,                    //const double hiLimit
      DCV::DLOG_SCALE_NONE,    //const DCV::DLOG_SCALE_ENUM  displayScaling
      DCV::DLOG_UNIT_INT,      //const DCV::DLOG_UNIT_ENUM   baseUnit
      "Debug loading cal",  //const char *comment
      0                        //const int numDigits=6,
    );
  }

  return  DCVAPI::DIAGSTATUS_PASS ;
}

// Save Calibration. This is called at the end of the calibration flow as a mandatory task.
// NOTE: This method has nothing to do with the Timing Cal Applicator.
LTXC::DCVAPI::DiagStatus SD_SaveCal::Execute(const utl_IPinML& iPins)
{
  bool status(true);
  int verbose(0);
  bool isHsi2x = true;
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  DCV::GenericDlog::useRegistry(SD1_cal_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
  
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
    tm_rslt ret = PASS;
    // std::cout<<"SD_SaveCal::Execute - creating cal instance for slot = " <<  (*slotItr).getSlotId() << std::endl;

    Core::Resource hsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
    hsi2xRsrc &= *slotItr;
    if (hsi2xRsrc.any()) { //set HSI2x calmode
      Helios::HSI2xCalData *calData = 0;
      isHsi2x = true;

      calData = &Helios::HSI2xCalData::reference(*(slotItr.currInstrInfo()));

      if (!SD1DcvUtil::isCphyExecutionFlow()) { //these cal block are irrelevant for non-cphy usage
        calData->factoryCal.preCalcmcphy.accessElement().markForUpdate(Core::CalData::Element::Inactive);
        calData->factoryCal.cmcphy.accessElement().markForUpdate(Core::CalData::Element::Inactive);
      }

      try {
        calData->save();
      } catch ( std::exception &e )
      {
        std::cout << e.what() << std::endl;
        ret = FAIL;
      }
    } else {
      Helios::HSI1xCalData *calData = 0;
      isHsi2x = false;

      calData = &Helios::HSI1xCalData::reference(*(slotItr.currInstrInfo()));
      try {
        calData->save();
      } catch ( std::exception &e )
      {
        std::cout << e.what() << std::endl;
        ret = FAIL;
      }
    }
    status &= DCV::GenericDlog::DLog(
      1000,                    //const int testID
      slotItr.getSlotId(),     //const int slot
      0,                       //const int channel
      ret,                     //const double value
      PASS,                    //const double expected
      PASS,                    //const double loLimit
      PASS,                    //const double hiLimit
      DCV::DLOG_SCALE_NONE,    //const DCV::DLOG_SCALE_ENUM  displayScaling
      DCV::DLOG_UNIT_INT,      //const DCV::DLOG_UNIT_ENUM   baseUnit
      "Cal File Save Status",  //const char *comment
      0                        //const int numDigits=6,
    );
  }
  if (verbose & 0x2 && isHsi2x) {
    HSIxCalDumperMrg::getInstance()->dump();
    DCV::GenericDlog::DLog(
      3333,                    //const int testID
      2,     //const int slot
      0,                       //const int channel
      PASS,                     //const double value
      PASS,                    //const double expected
      PASS,                    //const double loLimit
      PASS,                    //const double hiLimit
      DCV::DLOG_SCALE_NONE,    //const DCV::DLOG_SCALE_ENUM  displayScaling
      DCV::DLOG_UNIT_INT,      //const DCV::DLOG_UNIT_ENUM   baseUnit
      "Debug saving cal",  //const char *comment
      0                        //const int numDigits=6,
    );
  }

  return (status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL);
}

LTXC::DCVAPI::DiagStatus SD_DefaultCalInEeprom::Execute(const utl_IPinML& iPins)
{
  bool status(true);
  bool enable(false);
  DiagSupportLib::GetCharParameter("Enable", enable);

  DCV::GenericDlog::useRegistry(SD1_cal_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  if (!enable) {
    std::cout << std::endl << "Char parameter (Enable) is not set, no action is taken."
      << std::endl << std::endl;
    return DCVAPI::DIAGSTATUS_PASS;
  }

  std::string const taskName(DCVAPI::DiagSupportAPI::GetExternalName());

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents  
    tm_rslt ret(PASS);
    Core::Resource hsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
    hsi2xRsrc &= *slotItr;
    if (hsi2xRsrc.any()) { //set HSI2x calmode
      Helios::HSI2xCalData *calData(&Helios::HSI2xCalData::reference(
        *(slotItr.currInstrInfo()),
        Core::InstrCal::FACTORY_CAL | Core::InstrCal::FACTORY_DEFAULT,
        true,
        false,
        true));
      try {
        calData->save();
      } catch ( std::exception &e )
      {
        std::cout << e.what() << std::endl;
        ret = FAIL;
      }
    } else { //set HSI1x calmode
      Helios::HSI1xCalData *calData(&Helios::HSI1xCalData::reference(
        *(slotItr.currInstrInfo()),
        Core::InstrCal::FACTORY_CAL | Core::InstrCal::FACTORY_DEFAULT,
        true,
        false,
        true));
      try {
        calData->save();
      } catch ( std::exception &e )
      {
        std::cout << e.what() << std::endl;
        ret = FAIL;
      }
    }
    status &= DCV::GenericDlog::DLog(
      2000,                    //const int testID
      slotItr.getSlotId(),     //const int slot
      0,                       //const int channel
      ret,                     //const double value
      PASS,                    //const double expected
      PASS,                    //const double loLimit
      PASS,                    //const double hiLimit
      DCV::DLOG_SCALE_NONE,    //const DCV::DLOG_SCALE_ENUM  displayScaling
      DCV::DLOG_UNIT_INT,      //const DCV::DLOG_UNIT_ENUM   baseUnit
      taskName.c_str(),        //const char *comment
      0                        //const int numDigits=6,
    );
  }

  return (status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL);
}

LTXC::DCVAPI::DiagStatus SD_LoadCalFromFileToEeprom::Execute(const utl_IPinML& iPins)
{
  bool status(true);
  bool enable(false);
  const char *loadFromFileName(0);
  DiagSupportLib::GetCharParameter("Enable", enable);
  DiagSupportLib::GetCharParameter("LoadFromFileName", loadFromFileName);
  std::string const loadFromFile(loadFromFileName);

  DCV::GenericDlog::useRegistry(SD1_cal_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  if (!enable || loadFromFile.empty()) {
    if (!enable && loadFromFile.empty()) { // both Enable and LoadFromFileName are not set
      std::cout << std::endl << "Char parameters (Enable and LoadFromFileName) are not set, no action is taken."
        << std::endl;
    } else { // either Enable or LoadFromFileName is not set
      if (!enable)
        std::cout << std::endl << "Char parameter (Enable) is not set, no action is taken."
          << std::endl;
      if (loadFromFile.empty())
        std::cout << std::endl << "Char parameter (LoadFromFileName) is not set, no action is taken."
          << std::endl;
    }
    std::cout << std::endl;
    return DCVAPI::DIAGSTATUS_PASS;
  }

  std::string const taskName(DCVAPI::DiagSupportAPI::GetExternalName());

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents  
    tm_rslt ret(PASS);
    Core::Resource hsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
    hsi2xRsrc &= *slotItr;
    if (hsi2xRsrc.any()) { //set HSI2x calmode
      Helios::HSI2xCalData *calData(&Helios::HSI2xCalData::reference(
        *(slotItr.currInstrInfo()),
        Core::InstrCal::FACTORY_CAL,
        true,
        false,
        true));
      calData = (&Helios::HSI2xCalData::reference(
        *(slotItr.currInstrInfo()),
        Core::InstrCal::PREVIOUS_CALMODE,
        false,
        false,
        false,
        loadFromFile));

      try {
        calData->save();
      } catch ( std::exception &e )
      {
        std::cout << e.what() << std::endl;
        ret = FAIL;
      }
    } else { //set HSI1x calmode
      Helios::HSI1xCalData *calData(&Helios::HSI1xCalData::reference(
        *(slotItr.currInstrInfo()),
        Core::InstrCal::FACTORY_CAL,
        true,
        false,
        true));
      calData = (&Helios::HSI1xCalData::reference(
        *(slotItr.currInstrInfo()),
        Core::InstrCal::PREVIOUS_CALMODE,
        false,
        false,
        false,
        loadFromFile));

      try {
        calData->save();
      } catch ( std::exception &e )
      {
        std::cout << e.what() << std::endl;
        ret = FAIL;
      }
    }
    status &= DCV::GenericDlog::DLog(
      3000,                    //const int testID
      slotItr.getSlotId(),     //const int slot
      0,                       //const int channel
      ret,                     //const double value
      PASS,                    //const double expected
      PASS,                    //const double loLimit
      PASS,                    //const double hiLimit
      DCV::DLOG_SCALE_NONE,    //const DCV::DLOG_SCALE_ENUM  displayScaling
      DCV::DLOG_UNIT_INT,      //const DCV::DLOG_UNIT_ENUM   baseUnit
      taskName.c_str(),        //const char *comment
      0                        //const int numDigits=6,
    );
  }

  return (status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL);
}

LTXC::DCVAPI::DiagStatus SD_SaveCalFromEepromToFile::Execute(const utl_IPinML& iPins)
{
  bool status(true);

  DCV::GenericDlog::useRegistry(SD1_cal_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  std::string const taskName(DCVAPI::DiagSupportAPI::GetExternalName());

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents  
    tm_rslt ret(PASS);
    Core::Resource hsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
    hsi2xRsrc &= *slotItr;
    if (hsi2xRsrc.any()) { //set HSI2x calmode
      Helios::HSI2xCalData *calData(&Helios::HSI2xCalData::reference(
        *(slotItr.currInstrInfo()),
        Core::InstrCal::FACTORY_CAL,
        true,
        false,
        true));

      try {
        calData->save();
      } catch ( std::exception &e )
      {
        std::cout << e.what() << std::endl;
        ret = FAIL;
      }
    } else { //set HSI1x calmode
      Helios::HSI1xCalData *calData(&Helios::HSI1xCalData::reference(
        *(slotItr.currInstrInfo()),
        Core::InstrCal::FACTORY_CAL,
        true,
        false,
        true));

      try {
        calData->save();
      } catch ( std::exception &e )
      {
        std::cout << e.what() << std::endl;
        ret = FAIL;
      }
    }

    status &= DCV::GenericDlog::DLog(
      4000,                    //const int testID
      slotItr.getSlotId(),     //const int slot
      0,                       //const int channel
      ret,                     //const double value
      PASS,                    //const double expected
      PASS,                    //const double loLimit
      PASS,                    //const double hiLimit
      DCV::DLOG_SCALE_NONE,    //const DCV::DLOG_SCALE_ENUM  displayScaling
      DCV::DLOG_UNIT_INT,      //const DCV::DLOG_UNIT_ENUM   baseUnit
      taskName.c_str(),        //const char *comment
      0                        //const int numDigits=6,
    );
  }

  return (status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL);
}

