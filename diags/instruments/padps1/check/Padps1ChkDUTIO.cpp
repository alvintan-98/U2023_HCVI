// Copyright (C) LTX-Credence Corporation 2016-2017
//               All Rights Reserved
// Author: Adel Sawaya
// Date: August 18, 2016
// File: Padps1ChkDUTIO.cpp
// Description: Padps1ChkDUTIO DCV source file
//

#include "LbSupport.h"

#include "Padps1ChkDUTIO.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]
#include "UDSDiagSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "instruments/padps1/common/PADPS1_DiagUtil.h"

using namespace DCV;

namespace{

  double   ForceV_F1_F2 = 2.8; // 2.8V
  double   ForceV_S1 = 1;      // 1.0V
  double   ForceV_GS1 = 1;     // 1.0V

  enum measMode {
    F1Mode  = 1,
    F2Mode  = 2
  };

struct expectOpenStruct
{
  double  Low;
  double  Nominal;
  double  High;
  string DisconPins;        
};

  // the following is obtained from PA-DPS1x Chicklet document table3.
  // It shows the expect current measured when a specific signal is not connected.
expectOpenStruct ExpectOpenStructValuesF1[]=
  {
    //Low	  Nominal	  High		Disconnected Pins
    {0.00056,	0.000696,	0.00083,		"HF1A HF1B"},
    {0.00122,	0.00139,	0.00156,  	"HF1B HF1C"},
    {0.00188,	0.002086,	0.00229,		"HF1B"},
    {0.00256,	0.0028,	  0.00304,		"HF1A HF1C"},
    {0.00322,	0.003496,	0.00377,		"HF1A"},
    {0.00388,	0.00419,	0.0045,	  	"HF1C"},
  };

expectOpenStruct ExpectOpenStructValuesF2[]=
  {
    //Low	  Nominal	  High		Disconnected Pins
    {0.00056,	0.000696, 0.00083,		"HF1D HF1E"},
    {0.00122,	0.00139,	0.00156,  	"HF1E HF1F"},
    {0.00188,	0.002086,	0.00229,		"HF1E"},
    {0.00256,	0.0028,	  0.00304,		"HF1D HF1F"},
    {0.00322,	0.003496, 0.00377,  	"HF1D"},
    {0.00388,	0.00419,	0.0045,	  	"HF1F"}
  };

 const int numExpectOpenStructValuesF1(sizeof(ExpectOpenStructValuesF1 ) / sizeof( ExpectOpenStructValuesF1[ 0 ]));
 const int numExpectOpenStructValuesF2(sizeof(ExpectOpenStructValuesF2 ) / sizeof( ExpectOpenStructValuesF2[ 0 ]));

  // this function is called whenever we have a failing measurement.
  // It will return the pin that failed based on the measurement.
  void getDisconnectedPin(int measMode, double IMeas, string *failingPinStr){

    if (measMode == F1Mode){
      for (int idx=0; idx < numExpectOpenStructValuesF1; idx++){
        if ((IMeas >= ExpectOpenStructValuesF1[idx].Low) && (IMeas <= ExpectOpenStructValuesF1[idx].High)){
          *failingPinStr=ExpectOpenStructValuesF1[idx].DisconPins; // found the disconnected pin
          return; 
        }
      } // for (int idx=0, idx 
    }//if (measMode == F1Mode){

    else if (measMode == F2Mode){
      for (int idx=0; idx < numExpectOpenStructValuesF2; idx++){
        if ((IMeas >= ExpectOpenStructValuesF2[idx].Low) && (IMeas <= ExpectOpenStructValuesF2[idx].High)){
          *failingPinStr=ExpectOpenStructValuesF2[idx].DisconPins; // found the disconnected pin
          return; 
        }
      } // for (int idx=0, idx 
    }//if (measMode == F2Mode){
    
    // if we get here it means we could not find the failing pin.
    *failingPinStr=" One or more pins are disconnected";
  }

  using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

  void connectF1F2Mode(const utl_IPinML& iPins){

    int SE_data = ((1) << SE_RELAY_GS_TO_GND_OFFSET) & SE_RELAY_GS_TO_GND; //K4=1(Ch1), K8=1(Ch2)
    SE_data |= 0x0 & SE_RELAY_SENSE_RLY; // 0xff. K1=0(Ch1), K5=0(Ch2)

    int FO_data =  FO_RELAY_FORCE_RLY; // K2=1(Ch1), K6=1(Ch2)

    int DIFF_data =  DIFF_RELAY_CH; // K3=1(Ch1), K7=1(Ch2)

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
      
      reg.setResource(*sItr);
      reg.write(SE_RELAY, SE_data);
      reg.write(FO_RELAY, FO_data);
      reg.write(DIFF_RELAY, DIFF_data);
      
    }
  }

  void connectSenseMode(const utl_IPinML& iPins){

    int SE_data = ((1) << SE_RELAY_GS_TO_GND_OFFSET) & SE_RELAY_GS_TO_GND;
    SE_data |= SE_RELAY_SENSE_RLY; // 0xff. K1=1(Ch1), K5=1(Ch2)

    int FO_data = 0x55 & FO_RELAY_FORCE_RLY; // K2=1(Ch1), K6=0(Ch2)

    int DIFF_data = 0x0 & DIFF_RELAY_CH; // K3=0(Ch1), K7=0(Ch2)

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
      
      reg.setResource(*sItr);
      reg.write(SE_RELAY, SE_data);
      reg.write(FO_RELAY, FO_data);
      reg.write(DIFF_RELAY, DIFF_data);
    }
  }

  void connectGS1Mode(const utl_IPinML& iPins){

    int SE_data = ((0) << SE_RELAY_GS_TO_GND_OFFSET) & SE_RELAY_GS_TO_GND;
    SE_data |= SE_RELAY_SENSE_RLY; // 0xff. K1=1(Ch1), K5=1(Ch2)

    int FO_data = 0x55 & FO_RELAY_FORCE_RLY; // K2=1(Ch1), K6=0(Ch2)

    int DIFF_data = 0x0 & DIFF_RELAY_CH; // K3=0(Ch1), K7=0(Ch2)

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
      reg.setResource(*sItr);
      reg.write(SE_RELAY, SE_data);
      reg.write(FO_RELAY, FO_data);
      reg.write(DIFF_RELAY, DIFF_data);
    }
  }

  std::map< int /*slot*/ , int /*value*/ > RlyState_SE;
  std::map< int /*slot*/ , int /*value*/ > RlyState_FO;
  std::map< int /*slot*/ , int /*value*/ > RlyState_DIFF;


  void saveRly(const utl_IPinML& iPins){

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
      int slot = sItr.getSlotId();
      reg.setResource(*sItr);
      RlyState_SE[slot]=reg.read(SE_RELAY);
      RlyState_FO[slot]=reg.read(FO_RELAY);
      RlyState_DIFF[slot]=reg.read(DIFF_RELAY);
    }
  }

  void restoreRly(const utl_IPinML& iPins){

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
      int slot = sItr.getSlotId();
      reg.setResource(*sItr);
      reg.write(SE_RELAY, RlyState_SE[slot]);
      reg.write(FO_RELAY, RlyState_FO[slot]);
      reg.write(DIFF_RELAY, RlyState_DIFF[slot]);
    }
  }

  void setForceRlyState(const utl_IPinML& iPins, bool connect){

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
      //int slot = sItr.getSlotId();
        reg.setResource(*sItr);
        int rlyState = reg.read(FO_RELAY);
        int setRlyData(0);
        for (Core::RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr) {
          const int chan(rItr.getInstrRelativeId());
          setRlyData |= 1 << chan;
        }
        if (connect)
          rlyState |= setRlyData;
        else
          rlyState &= ~setRlyData;

        reg.write(FO_RELAY, rlyState);
    }
  }

}

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkDUTIO::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkDUTIO::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkDUTIO::RunTest(const utl_IPinML& iPins, int slotToTest)
{
  // DCV_TRACE_BEGIN("RunTest")

  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

  ostringstream comment;
  double expectF=0.0, loLimitF=0.0, hiLimitF=1.0;

  DiagSupportLib::GetTaskLimits("F1F2IMeas",
                               expectF , loLimitF, hiLimitF, 0.0, 0.0, 0.0);

  PinML allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

  VI.ForceV (allPins, 0 ); // safer to put to 0 before connecting?
  VI.Gate(allPins, VI_GATE_OFF_HIZ);
  VI.Connect(allPins, VI_TO_DUT, VI_MODE_LOCAL);
  connectF1F2Mode(iPins);
  VI.Gate(allPins, VI_GATE_ON);
  VI.SetMeasureDelay(allPins, 5.04e-6);
  // An average of 10 samples, delayed by 5.04usec each:
  VI.SetMeasureSamples(allPins, 10);

  VI.SetBandwidthV(allPins, VI_COMP_MIN_SETTLING_TIME, 0.01e-6); 

  VI.SetMeasureIRange (allPins, 10e-3);

  // Do F1 and F2 tests. This includes HF1A-C and HF1D-F
  UnisonDlog::DLogSubtitle(" F1 and F2 test. Local mode Connection. FV= 2.8V");

  VI.SetClampsV(allPins, 6.0, -2.0);
  VI.ForceV(allPins, ForceV_F1_F2);
  VI.SetClampsI(allPins, 0.01, -0.01);

  PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);

  FloatM resultM;
  // Vmeasure cal & verify uses the DMM, so iterate through each pin serially.
  for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr)
  {
    int slot = (*iPinItr).GetBoardSlot();
    int chan = (*iPinItr).GetTesterBusResourceItem().getInstrRelativeId()+1;
    PinM dpsPin = UTL_GetPinMFromPgid((*iPinItr).GetPgid());
    if (slotToTest != slot)
      continue;
    comment.clear();
    comment.str("");
    //comment << "Local mode Connection FV=" << ForceV_F1_F2 << "V";
    if ((chan & 1) == 1) // Odd channels are F1. Channels starts from 1.
      comment << " Force1 Mode. ";
    else
      comment << " Force2 Mode. ";

     VI.MeasureIAverage(dpsPin, resultM, expectF);

    //if failed report the failing pin.
    if ((resultM[SITE_1] > hiLimitF) || (resultM[SITE_1] <loLimitF)) {
      measMode mMode = F1Mode;
      string failingPinStr;
      if ((chan & 1) == 1) // Odd channels are F1. Channels starts from 1.
        mMode = F1Mode;
      else
        mMode = F2Mode;

      getDisconnectedPin( mMode, resultM[SITE_1], &failingPinStr);
      comment << " Possible disconnect pin: " <<failingPinStr;
    }
    
    PADPS1_DiagUtil::DLog(
                                   /* testID    */ 200,
                                   /* PinM      */ dpsPin,
                                   /* double    */ resultM[SITE_1],
                                   /* expected  */ expectF,
                                   /* loLim     */ loLimitF,
                                   /* hiLim     */ hiLimitF,
                                   /* scaling   */ DCV::DLOG_SCALE_MILLI,   //  5mA range,
                                   /* units     */ DCV::DLOG_UNIT_AMP,
                                   /* comment   */ comment.str().c_str(),
                                   /* numDigits */ DCV::DlogDefaultPrecision,
                                   /*           */ DCV::STDF_RATIO_LINEAR);
  }

  // Do F1 and F2 tests with relays open.
  UnisonDlog::DLogSubtitle(" F1 and F2 open relay test. FV= 2.8V");

  double expectFOpen=0.0, loLimitFOpen=0.0, hiLimitFOpen=1.0;

  DiagSupportLib::GetTaskLimits("F1F2OpenIMeas",
                               expectFOpen , loLimitFOpen, hiLimitFOpen, 0.0, 0.0, 0.0);

  VI.Gate(allPins, VI_GATE_OFF_LOZ);
  PADPS1_DiagUtil::hdwWait(groupRsrc, 15000 /*usec*/);

  setForceRlyState(iPins, false); //disconnect force relay

  VI.Gate(allPins, VI_GATE_ON);
  PADPS1_DiagUtil::hdwWait(groupRsrc, 15000 /*usec*/);

  for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr)
  {
    int slot = (*iPinItr).GetBoardSlot();
    int chan = (*iPinItr).GetTesterBusResourceItem().getInstrRelativeId()+1;
    PinM dpsPin = UTL_GetPinMFromPgid((*iPinItr).GetPgid());
    if (slotToTest != slot)
      continue;
    comment.clear();
    comment.str("");

    if ((chan & 1) == 1) // Odd channels are F1. Channels starts from 1.
      comment << " Force1 Open. ";
    else
      comment << " Force2 Open. ";

     VI.MeasureIAverage(dpsPin, resultM, expectFOpen);
    
    PADPS1_DiagUtil::DLog(
                                   /* testID    */ 250,
                                   /* PinM      */ dpsPin,
                                   /* double    */ resultM[SITE_1],
                                   /* expected  */ expectFOpen,
                                   /* loLim     */ loLimitFOpen,
                                   /* hiLim     */ hiLimitFOpen,
                                   /* scaling   */ DCV::DLOG_SCALE_MILLI,   //  5mA range,
                                   /* units     */ DCV::DLOG_UNIT_AMP,
                                   /* comment   */ comment.str().c_str(),
                                   /* numDigits */ DCV::DlogDefaultPrecision,
                                   /*           */ DCV::STDF_RATIO_LINEAR);
  }

  VI.Gate(allPins, VI_GATE_OFF_LOZ);
  PADPS1_DiagUtil::hdwWait(groupRsrc, 15000 /*usec*/);

  setForceRlyState(iPins, true); //reconnect force relay for next tests

  VI.Gate(allPins, VI_GATE_ON);
  PADPS1_DiagUtil::hdwWait(groupRsrc, 15000 /*usec*/);

  //////////////////////////////////////////////////////////////////////////////////////
  // Do S1 test. 
  //////////////////////////////////////////////////////////////////////////////////////
  double expectS=0.0, loLimitS=0.0, hiLimitS=1.0;
  DiagSupportLib::GetTaskLimits("S1IMeas",
                               expectS , loLimitS, hiLimitS, 0.0, 0.0, 0.0);

  UnisonDlog::DLogSubtitle(" Sense test. Remote mode Connection. FV=1.0V");

  // VI.ForceV ( allPins, 0 ); // safer to put to 0 before connecting?
  connectSenseMode(iPins);

  VI.SetMeasureIRange (allPins, 10e-3);

  VI.SetClampsV(allPins, 6.0, -2.0);
  VI.ForceV(allPins, ForceV_S1);

  VI.Gate(allPins, VI_GATE_ON);

  // An average of 10 samples, delayed by 10usec each:
  VI.SetMeasureSamples(allPins, 10);
  
  PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);

  FloatM resultMS1;
  // Vmeasure cal & verify uses the DMM, so iterate through each pin serially.
  for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr)
  {
    int slot = (*iPinItr).GetBoardSlot();
    int chan = (*iPinItr).GetTesterBusResourceItem().getInstrRelativeId()+1;
    PinM dpsPin = UTL_GetPinMFromPgid((*iPinItr).GetPgid());
    if (slotToTest != slot)
      continue;
    
    if ((chan & 1) == 0) // Do Odd channels only?.
      continue;

    comment.clear();
    comment.str("");
    comment << " Sense S1 ";

    VI.MeasureIAverage(dpsPin, resultMS1, expectS);
     
    PADPS1_DiagUtil::DLog(
                                   /* testID    */ 300,
                                   /* PinM      */ dpsPin,
                                   /* double    */ resultMS1[SITE_1],
                                   /* expected  */ expectS,
                                   /* loLim     */ loLimitS,
                                   /* hiLim     */ hiLimitS,
                                   /* scaling   */ DCV::DLOG_SCALE_MILLI,   //  5mA range,
                                   /* units     */ DCV::DLOG_UNIT_AMP,
                                   /* comment   */ comment.str().c_str(),
                                   /* numDigits */ DCV::DlogDefaultPrecision,
                                   /*           */ DCV::STDF_RATIO_LINEAR);
  }
  //////////////////////////////////////////////////////////////////////////////////////
  // Do GS1 test. 
  //////////////////////////////////////////////////////////////////////////////////////
  double expectGS1=0.0, loLimitGS1=0.0, hiLimitGS1=1.0;
  DiagSupportLib::GetTaskLimits("GS1IMeas",
                               expectGS1 , loLimitGS1, hiLimitGS1, 0.0, 0.0, 0.0);

  UnisonDlog::DLogSubtitle(" Ground Sense test. Local DZ mode Connection. FV=1.0V");
  VI.ForceV(allPins, 0.0, 8.0); // avoid a current spike in gate-off
  VI.Gate(allPins, VI_GATE_OFF_HIZ); // Is this turning Off??
  connectGS1Mode(iPins);

  VI.SetMeasureIRange (allPins, 10e-3);

  VI.SetClampsV(allPins, 6.0, -2.0);
  VI.ForceV(allPins, ForceV_GS1);

  VI.Gate(allPins, VI_GATE_ON);

  // An average of 10 samples, delayed by 10usec each:
  VI.SetMeasureSamples(allPins, 10);

  PADPS1_DiagUtil::hdwWait(groupRsrc, 1000 /*usec*/);

  FloatM resultMGS1;
  // Vmeasure cal & verify uses the DMM, so iterate through each pin serially.
  for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr)
  {
    int slot = (*iPinItr).GetBoardSlot();
    int chan = (*iPinItr).GetTesterBusResourceItem().getInstrRelativeId()+1;
    PinM dpsPin = UTL_GetPinMFromPgid((*iPinItr).GetPgid());
    if (slotToTest != slot)
      continue;
    
    if ((chan & 1) == 0) // Do Odd channels only?.
      continue;

    comment.clear();
    comment.str("");
    comment << " Dut Ground GS1 ";

    VI.MeasureIAverage(dpsPin, resultMGS1, expectGS1);
     
    PADPS1_DiagUtil::DLog(
                                   /* testID    */ 400,
                                   /* PinM      */ dpsPin,
                                   /* double    */ resultMGS1[SITE_1],
                                   /* expected  */ expectGS1,
                                   /* loLim     */ loLimitGS1,
                                   /* hiLim     */ hiLimitGS1,
                                   /* scaling   */ DCV::DLOG_SCALE_MILLI,   //  5mA range,
                                   /* units     */ DCV::DLOG_UNIT_AMP,
                                   /* comment   */ comment.str().c_str(),
                                   /* numDigits */ DCV::DlogDefaultPrecision,
                                   /*           */ DCV::STDF_RATIO_LINEAR);
  }

  VI.ForceV(allPins, 0.0, 8.0); // avoid a current spike in gate-off
  VI.Disconnect(allPins);
  VI.Gate(allPins, VI_GATE_OFF_HIZ);

  if (TaskSetupPass == false) return(DIAGSTATUS_FAIL);
  TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

  // Trace
  DCV_TRACE_VAR("TaskPassed", TaskPassed);
  DCV_TRACE_END("Execute")

  return( TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL );
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkDUTIO::TaskCleanup(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Cleanup")

   DCV_TRACE_END("Cleanup")
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkDUTIO::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1SmcDUTIO::Execute(const utl_IPinML& iPins)
{
  // DCV_TRACE_BEGIN("Execute")
  DiagStatus status(DIAGSTATUS_PASS);
  GenericDlog::useRegistry(PADPS1_ck_Registry);

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
	bool using_sim(Core::TesterBusIf().isSimMode());

  saveRly(iPins);

  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    int slot = sItr.getSlotId();

    bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(slot);
    cout << endl;
    if ( (!chickletOK) && (!using_sim))
    {
      DCV::GenericDlog::DLogFailMessage(slot,1,0, "Chicklet Compatibility", "Failed");
      status = DIAGSTATUS_FAIL;
      continue;
    }

    DiagStatus stat = RunTest(iPins, slot);
    if (stat == DIAGSTATUS_FAIL)
      status = DIAGSTATUS_FAIL;
  }

  restoreRly(iPins);

  return status;
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1XDUTIO::Execute(const utl_IPinML& iPins)
{
  // DCV_TRACE_BEGIN("Execute")
  DiagStatus status(DIAGSTATUS_PASS);
  GenericDlog::useRegistry(PADPS1_ck_Registry);

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
	bool using_sim(Core::TesterBusIf().isSimMode());

  saveRly(iPins);

  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

  // Force the correct loadboard loaded
  DcvLoadboardList LbList;
  LbList.push_back(LB_EX_UILB);
  LbList.push_back(LB_EX_UILBII);
  LbList.push_back(LB_CX_UILB);

  bool lbOK = DcvLoadboardInterface::AskForLoadboard(LbList);
  if (!lbOK)
  {
     return DIAGSTATUS_FAIL;
  }

  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    int slot = sItr.getSlotId();

    bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(slot);
    cout << endl;
    if ( (!chickletOK) && (!using_sim)) 
    {
      DCV::GenericDlog::DLogFailMessage(slot,1,0, "Chicklet Compatibility", "Failed");
      status = DIAGSTATUS_FAIL;
      continue;
    }

    DiagStatus stat = RunTest(iPins, slot);
    if (stat == DIAGSTATUS_FAIL)
      status = DIAGSTATUS_FAIL;
  }

  restoreRly(iPins);

  return status;
}





