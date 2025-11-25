
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2017 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Adel Sawaya
// Module : AT1x_CalfileTask.cpp
// Created: 10/03/2017
// Description: 
//             Common Cal routine
//
// History:
//           10/03/2017   -asawaya- Created.
//
///////////////////////////////////////////////////////////////////////////


#include "AT1x_CalfileTask.h"  //class definition.
#include <iostream>
#include <string>
// // These header files include various API's useful for diagnostics.
#include "common/AT1x_DiagUtil.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/ThreadInfo.h"//LTXC::Core::TesterBus::ThreadInfo
#include "testerbus/resource/SlotRsrcIter.h"                    // for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"
#include "support_lib/at1x_config_support/cal_applicator/AT1xCalApplicatorMrg.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
    
#include "genericDlog.h"										// for GenericDlog::
   

using namespace LTXC;
using namespace Core;

// Load Default Calibration. This is called at the beginning of the Checker flow
LTXC::DCVAPI::DiagStatus AT1x_LoadDefaultCal::Execute(const utl_IPinML& iPins) {


  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
    
   AT1x::AT1xCalData *calData = 0;
    
    //std::cout<<"AT1x_LoadDefaultCal::Execute - creating cal instance for slot = " <<  (*slotItr).getSlotId() << std::endl;
    // Levels Cal
    calData = &AT1x::AT1xCalData::reference(*(slotItr.currInstrInfo()));
    calData->writeDefaultsToHw(hwc);//defaults written to HW, calstruct not modified.

    DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  //For SMC+ status
  }

  return  DCVAPI::DIAGSTATUS_PASS ;
}

// Load Calibration. This is called at the beginning of the Calibration and the verify flow as a
// mandatory task
LTXC::DCVAPI::DiagStatus AT1x_LoadCal::Execute(const utl_IPinML& iPins)
{
  std::string const taskName(DCVAPI::DiagSupportAPI::GetExternalName());

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents  

    AT1x::AT1xCalData *calData = 0;

    if (taskName.compare("Load Calfile") == 0 || taskName.compare("LoadCalfileV") == 0) {
      calData = &AT1x::AT1xCalData::reference(*(slotItr.currInstrInfo()));
      calData->writeDataToHw(hwc); //cal data written to HW, calstruct not modified.
      DCV::GenericDlog::DLogPassMessage(slotItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
    }
  }
  return  DCVAPI::DIAGSTATUS_PASS ;
}

// Load Calibration. This is called at the beginning of the Calibration and the verify flow as a
// mandatory task
LTXC::DCVAPI::DiagStatus AT1x_LoadDefaultTimingCal::Execute(const utl_IPinML& iPins)
{
  bool status(true);
  std::string const taskName(DCVAPI::DiagSupportAPI::GetExternalName());
  DCV::GenericDlog::useRegistry(AT1x_cal_vrf_Registry);
  DCV::GenericDlog::DLogTestTitle(taskName.c_str());
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  int verbose(0);
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  std::vector<double> t_digp2digV1s;
  dcvUtil->parseCommaSepString("T_digp2digV1", t_digp2digV1s);
#if 0
  std::cout << "T_digp2digV1:";
  int i(0);
  for (std::vector<double>::iterator itr(t_digp2digV1s.begin()); itr != t_digp2digV1s.end(); ++itr, ++i) {
    std::cout << (i != 0 ? "," : "") << (*itr);
  }
  std::cout << std::endl;
#endif

  std::vector<double> t_dig2acV1s;
  dcvUtil->parseCommaSepString("T_dig2acV1", t_dig2acV1s);
#if 0
  std::cout << "T_dig2acV1:";
  i = 0;
  for (std::vector<double>::iterator itr(t_dig2acV1s.begin()); itr != t_dig2acV1s.end(); ++itr, ++i) {
    std::cout << (i != 0 ? "," : "") << (*itr);
  }
  std::cout << std::endl;
#endif

  std::vector<double> t_dig2wfmsV1s;
  dcvUtil->parseCommaSepString("T_dig2wfmsV1", t_dig2wfmsV1s);
#if 0
  std::cout << "T_dig2wfmsV1:";
  i = 0;
  for (std::vector<double>::iterator itr(t_dig2wfmsV1s.begin()); itr != t_dig2wfmsV1s.end(); ++itr, ++i) {
    std::cout << (i != 0 ? "," : "") << (*itr);
  }
  std::cout << std::endl;
#endif

  std::vector<double> t_p2acV1s;
  dcvUtil->parseCommaSepString("T_p2acV1", t_p2acV1s);
#if 0
  std::cout << "T_p2acV1:";
  i = 0;
  for (std::vector<double>::iterator itr(t_p2acV1s.begin()); itr != t_p2acV1s.end(); ++itr, ++i) {
    std::cout << (i != 0 ? "," : "") << (*itr);
  }
  std::cout << std::endl;
#endif

  std::vector<double> t_wfms2acV1s;
  dcvUtil->parseCommaSepString("T_wfms2acV1", t_wfms2acV1s);
#if 0
  std::cout << "T_wfms2acV1:";
  i = 0;
  for (std::vector<double>::iterator itr(t_wfms2acV1s.begin()); itr != t_wfms2acV1s.end(); ++itr, ++i) {
    std::cout << (i != 0 ? "," : "") << (*itr);
  }
  std::cout << std::endl;
#endif

  std::vector<double> t_ch2tref_tcV1s;
  dcvUtil->parseCommaSepString("T_ch2tref_tcV1", t_ch2tref_tcV1s);
#if 0
  std::cout << "T_ch2tref_tcV1:";
  i = 0;
  for (std::vector<double>::iterator itr(t_ch2tref_tcV1s.begin()); itr != t_ch2tref_tcV1s.end(); ++itr, ++i) {
    std::cout << (i != 0 ? "," : "") << (*itr);
  }
  std::cout << std::endl;
#endif

  double t_trp2trefV1(0.0);
  DiagSupportLib::GetCharParameter("T_trp2trefV1", t_trp2trefV1);
  //std::cout << "T_trp2trefV1:" << t_trp2trefV1 << std::endl;

  double t_wfms2fpgaV1(0.0);
  DiagSupportLib::GetCharParameter("T_wfms2fpgaV1", t_wfms2fpgaV1);
  //std::cout << "T_wfms2fpgaV1:" << t_wfms2fpgaV1 << std::endl;

  double t_tref2fpgaV1(0.0);
  DiagSupportLib::GetCharParameter("T_tref2fpgaV1", t_tref2fpgaV1);
  //std::cout << "T_tref2fpgaV1:" << t_tref2fpgaV1 << std::endl;

  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    int const slotId((*slotItr).getInstrInfo().getSlotId());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
    tm_rslt ret = PASS;

    try {
      std::vector<double> coeffs1D(1, 0.0);
      for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
        int const chanId(rItr.getInstrRelativeId());

        coeffs1D[0] = t_digp2digV1s[chanId];
        Cosmos::ConstArrayOfDouble coeffs1(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
        calData.timingCal.t_digp2dig.accessElement()[chanId].setDArray(coeffs1);

        coeffs1D[0] = t_dig2acV1s[chanId];
        Cosmos::ConstArrayOfDouble coeffs2(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
        calData.timingCal.t_dig2ac.accessElement()[chanId].setDArray(coeffs2);

        coeffs1D[0] = t_dig2wfmsV1s[chanId];
        Cosmos::ConstArrayOfDouble coeffs3(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
        calData.timingCal.t_dig2wfms.accessElement()[chanId].setDArray(coeffs3);

        coeffs1D[0] = t_p2acV1s[chanId];
        Cosmos::ConstArrayOfDouble coeffs4(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
        calData.timingCal.t_p2ac.accessElement()[chanId].setDArray(coeffs4);

        coeffs1D[0] = t_wfms2acV1s[chanId];
        Cosmos::ConstArrayOfDouble coeffs5(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
        calData.timingCal.t_wfms2ac.accessElement()[chanId].setDArray(coeffs5);

        coeffs1D[0] = t_ch2tref_tcV1s[chanId];
        Cosmos::ConstArrayOfDouble coeffs6(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
        calData.timingCal.t_ch2tref_tc.accessElement()[chanId].setDArray(coeffs6);
      }
      coeffs1D[0] = t_trp2trefV1;
      Cosmos::ConstArrayOfDouble coeffs7(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
      calData.timingCal.t_trp2tref.accessElement()[0].setDArray(coeffs7);

      coeffs1D[0] = t_wfms2fpgaV1;
      Cosmos::ConstArrayOfDouble coeffs8(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
      calData.timingCal.t_wfms2fpga.accessElement()[0].setDArray(coeffs8);

      coeffs1D[0] = t_tref2fpgaV1;
      Cosmos::ConstArrayOfDouble coeffs9(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
      calData.timingCal.t_tref2fpga.accessElement()[0].setDArray(coeffs9);
    } catch ( std::exception &e ) {
      std::cout << e.what() << std::endl;
      ret = FAIL;
    }

    status &= DCV::GenericDlog::DLog(
      1000,                    //const int testID
      slotId,                  //const int slot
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
  if (status) {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    AT1xCalApplicatorMrg::getInstance()->update(hwc);
    if (verbose)
      AT1xCalApplicatorMrg::getInstance()->dump(hwc, 1);
  }

  return (status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL);
}

// Load default path resistance. This is called at the beginning of the Calibration and the verify flow as a
// mandatory task
LTXC::DCVAPI::DiagStatus AT1x_LoadDefaultPathResistance::Execute(const utl_IPinML& iPins)
{
  bool status(true);
  std::string const taskName(DCVAPI::DiagSupportAPI::GetExternalName());
  DCV::GenericDlog::useRegistry(AT1x_cal_vrf_Registry);
  DCV::GenericDlog::DLogTestTitle(taskName.c_str());
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  int verbose(0);
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  std::vector<double> r_dc2dutV1s;
  dcvUtil->parseCommaSepString("R_dc2dutV1", r_dc2dutV1s);
#if 0
  std::cout << "R_dc2dutV1:";
  int i(0);
  for (std::vector<double>::iterator itr(r_dc2dutV1s.begin()); itr != r_dc2dutV1s.end(); ++itr, ++i) {
    std::cout << (i != 0 ? "," : "") << (*itr);
  }
  std::cout << std::endl;
#endif

  std::vector<double> r_dig2dutV1s;
  dcvUtil->parseCommaSepString("R_dig2dutV1", r_dig2dutV1s);
#if 0
  std::cout << "R_dig2dutV1:";
  i = 0;
  for (std::vector<double>::iterator itr(r_dig2dutV1s.begin()); itr != r_dig2dutV1s.end(); ++itr, ++i) {
    std::cout << (i != 0 ? "," : "") << (*itr);
  }
  std::cout << std::endl;
#endif

  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    int const slotId((*slotItr).getInstrInfo().getSlotId());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
    tm_rslt ret = PASS;

    try {
      std::vector<double> coeffs1D(1, 0.0);
      for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
        int const chanId(rItr.getInstrRelativeId());

        coeffs1D[0] = r_dc2dutV1s[chanId];
        Cosmos::ConstArrayOfDouble coeffs1(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
        calData.pathResistance.r_dc2dut.accessElement()[chanId].setDArray(coeffs1);

        coeffs1D[0] = r_dig2dutV1s[chanId];
        Cosmos::ConstArrayOfDouble coeffs2(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
        calData.pathResistance.r_dig2dut.accessElement()[chanId].setDArray(coeffs2);
      }
    } catch ( std::exception &e ) {
      std::cout << e.what() << std::endl;
      ret = FAIL;
    }

    status &= DCV::GenericDlog::DLog(
      1000,                    //const int testID
      slotId,                  //const int slot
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
  if (status) {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    AT1xCalApplicatorMrg::getInstance()->update(hwc);
    if (verbose)
      AT1xCalApplicatorMrg::getInstance()->dump(hwc, 1);
  }

  return (status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL);
}

// Save Calibration. This is called at the end of the calibration flow as a mandatory task.
// NOTE: This method has nothing to do with the Timing Cal Applicator.
LTXC::DCVAPI::DiagStatus AT1x_SaveCal::Execute(const utl_IPinML& iPins)
{
  bool status(true);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
  
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
    AT1x::AT1xCalData *calData = 0;
    tm_rslt ret = PASS;
    
    // std::cout<<"AT1x_SaveCal::Execute - creating cal instance for slot = " <<  (*slotItr).getSlotId() << std::endl;
    calData = &AT1x::AT1xCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL);
    try {
      calData->wfmsAdc.adc.accessElement().markForUpdate(CalData::Element::Inactive);
      calData->centralCal.resistor.accessElement().markForUpdate(CalData::Element::Inactive);

      calData->save();
    } catch ( std::exception &e )
    {
      std::cout << e.what() << std::endl;
      ret = FAIL;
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
  
  return (status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL);
}

