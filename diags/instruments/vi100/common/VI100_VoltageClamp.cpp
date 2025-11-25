/*************************************************************************\
 * (c) Copyright 2021-, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_VoltageClamp.cpp
//
// Purpose:
// Voltage Clamps verify and checker.
//
// History:
//          05/27/2021  -Wayne Wang  -Rev. 1.0 Created
//          07/23/2021  -Wayne Wang  -Rev.     Alarm Check
//////////////////////////////////////////////////////////////////////////

#include "VI100_VoltageClamp.h"
#include "VI100_Cal_Vrf_TestID_Registry.h"          // for VI100_ck_Registry
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "dev/PinSupport.h"
#include "genericDlog.h"                           // for GenericDlog::
#include "UDSDiagSupport.h"                        // DiagSupportLib::GetTaskParameter
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include <iomanip>

using namespace LTXC;
using namespace UTL;
using namespace DCV;
using LTXC::VI100_SUP_LIB::ClampsV;

// -----------------------------------------------------------------------------
// Voltage Clamps
// 1. SetBandwidth use 20.9KHZ bandwidth
// 2. For all Test points 
//    a. Set VClamps to TP
//    b. ForceI +5 or -5 mA with VI100
//    c. Gate on
//    d. MeasureVAverage with VI100
//    e. Dlog measured V
//    f. Alarm checker
//    g. Force 0A
//    h. Gate off
// -----------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------------

namespace {

#if 0
  struct vClampStruct {
    double iForce;
    double vClampMax;
    double vClampMin;
    bool   enableChecker;
    bool   checkAlarm;
  };
#endif

  int TESTID_CLAMP = 0;
  int TESTID_ALARM_CLAMP = 5000;
}

// -----------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_VoltageClamp::Execute(const utl_IPinML& iPins)
{

  int dcvMode = 0;
  DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);

  int samples = 0;
  int verbose = 0;
  bool doPlots(true);
  bool skipOffset(true);    
  int numTestPoints(6);    
  double selectBw(20000);

  DiagSupportLib::GetCharParameter("Samples", samples);
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("PlotData", doPlots);
  DiagSupportLib::GetCharParameter("Skip0", skipOffset);
  DiagSupportLib::GetCharParameter("SelectBw", selectBw);  
  if(numTestPoints%2 != 0)
    numTestPoints += 1;

  // TODO: Skip alarms checks until FW support is available
  bool checkAlarms(true);

  double vClampAccuracyByGain = 0.0;
  double vClampAccuracyByOffset = 0.0;
  double dummyVar = 0.0; // for GetTaskLimits unused limit

#if 0
  std::vector<vClampStruct> vClampStructs = {
    // iForce | vClampMax | vClampMin | checkerEnable  |checkAlarm
    { 5.0e-3,      100.0,       -2.0,           true,         true}, // Source current
    { 5.0e-3,       75.0,       -2.0,          false,        false},
    { 5.0e-3,       50.0,       -2.0,          false,        false},
    { 5.0e-3,       25.0,       -2.0,           true,         true},
    {-5.0e-3,        4.5,      -25.0,           true,         true}, // Sink Current
    {-5.0e-3,        4.5,      -45.0,           true,         true}
  };
#endif

  if (dcvMode == DCV::checker) {
    DiagSupportLib::GetTaskLimits("ClampAccuracyByGain", vClampAccuracyByGain, dummyVar, dummyVar, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("ClampAccuracyByOffset", vClampAccuracyByOffset, dummyVar, dummyVar, 0.0, 0.0, 0.0);
  }
  else {
    DiagSupportLib::GetTaskLimits("VClampGainSpec", vClampAccuracyByGain, dummyVar, dummyVar, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("VClampOffsetSpec", vClampAccuracyByOffset, dummyVar, dummyVar, 0.0, 0.0, 0.0);
  }

  if (dcvMode == DCV::checker)
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
  else
    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);

  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  UTL::PinML viAPins;
  utl_IPinML viAiPins;
  VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
  // Initialize
  VI.Initialize(viAPins);
  VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);    
  VI.ForceV(viAPins, 0, VI100_DcvUtil::r100V);

  bool testPassed = true;
  int  testIdClampCnt(0);
  int  testIdAlarmCnt(0);
  std::stringstream DlogMsg;
  DlogMsg.str("");

  //VI.InitializeMeasure(viAPins);
  VI.SetMeasureSamples(viAPins, samples);
  VI.SetMeasureVRange(viAPins, VI100_DcvUtil::r100V);
  // 1. SetBandwidth use 20KHZ bandwidth
  VI.SetBandwidth(viAPins, selectBw);

  int numOfPins = viAPins.GetNumPins();
  FloatS2D clampErrorPlot(numOfPins+3, numTestPoints);
  int testPoint(0);
  UnsignedM1D alarmMask, alarmUnmask;
  // 2. Iterate all Test points
  for (int tp(0); tp < numTestPoints; ++tp) {

    //if(dcvMode == DCV::checker && tp.enableChecker == false && checkAlarms == true)
    //    continue;

    ++testIdClampCnt;
    FloatM offsetSpec = 0.0;
    FloatM vClamp = 0.0;
    FloatM loLim  = 0.0;
    FloatM hiLim  = 0.0;
    double iForce(5e-3);
    double minVClamp(-45.0);
    double maxVClamp(100.0);
    if(dcvMode == DCV::checker && numTestPoints < 4)
      vClamp = minVClamp + (tp * ((maxVClamp - minVClamp) / (numTestPoints - 1)));
    else {
      if(tp < numTestPoints/2) {
        vClamp = minVClamp + (tp * ((0 - minVClamp) / (numTestPoints/2 - 1)));
        if(vClamp < minVClamp)
          vClamp = minVClamp;
        else if(vClamp > 0)
          vClamp = 0;
      }
      else {
        vClamp = 0 + ((tp - numTestPoints/2) * ((maxVClamp - 0) / (numTestPoints/2 - 1)));
        if(vClamp < 0)
          vClamp = 0;
        else if(vClamp > maxVClamp)
          vClamp = maxVClamp;
      }
    }
//    std::cout << "vClamp: " << std::setprecision(30) << vClamp[SITE_1] << std::endl;
    if (skipOffset) {
      // Cannot set clamps to 0V +/- 750mV
      double offset = 0.750;
      //std::cout << "offset: " << offset << std::endl;
      if ((vClamp <= offset) && (vClamp >= -offset))
        continue;
    }
    if (tp < numTestPoints/2) {
      iForce = -5e-3; // source current
      maxVClamp = 4.5;
      minVClamp = vClamp[SITE_1];
      
    }
    else {
      maxVClamp = vClamp[SITE_1];
      minVClamp = -2.0;
    }
    
    double posClamp = ClampsV::GetAdjustedClampVmax(maxVClamp); 
    double negClamp = ClampsV::GetAdjustedClampVmin(minVClamp);
    double clamp = (tp < numTestPoints/2) ? negClamp : posClamp;
    loLim = clamp - (fabs(clamp) * vClampAccuracyByGain + vClampAccuracyByOffset);
    hiLim = clamp + (fabs(clamp) * vClampAccuracyByGain + vClampAccuracyByOffset);

    // 2a.Set VClamps to TP
    VI.SetMeasureVRange(viAPins, VI100_DcvUtil::r100V);
    VI.SetMeasureSamples(viAPins, samples);
    VI.SetClampsV(viAPins, maxVClamp, minVClamp);
    // 2b.ForceI +5 or -5 mA with VI100
    VI.ForceI(viAPins, iForce);
    // 2c.Gate on
    VI.Gate(viAPins, VI_GATE_ON);
    
    FloatM1D measureV(viAPins.GetNumPins(), 0.0);
    FloatM simM = clamp;

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
    // 2d.MeasureVAverage with VI100, use 20.9KHZ bandwidth
    // Throw away first measurement due to measure V Range not settling
    VI.MeasureVAverage(viAPins, measureV, simM);
    Cosmos::MicroSecDelay::wait(25000); // 25ms delay    
    VI.MeasureVAverage(viAPins, measureV, simM);
    if (verbose)
      std::cout << "MeasureV[SITE_1]= " << measureV[SITE_1] << std::endl;

    if (doPlots) {
      int pinCount(0);
      for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
        clampErrorPlot[1][testPoint] = clamp - loLim[SITE_1];
        clampErrorPlot[2][testPoint] = clamp - hiLim[SITE_1];
        clampErrorPlot[pinCount+3][testPoint] = clamp - measureV[SITE_1][pinCount];
        if (pinCount == 0) {
          // Program X-Axis
          clampErrorPlot[0][testPoint] = clamp;
        }
      }
    } //doPlots

    DlogMsg.str("");
    DlogMsg << "VClamp = " << vClamp << "V: Force " << iForce<< "A, MV ";
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ TESTID_CLAMP + testIdClampCnt * 100,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ measureV[SITE_1],
        /* expected  */ clamp,
        /* loLim     */ loLim[SITE_1],
        /* hiLim     */ hiLim[SITE_1],
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ DlogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    // 2f.Alarm check: VI_ALARM_CLAMP_MAX/VI_ALARM_CLAMP_MIN
    if (dcvMode == DCV::checker &&  checkAlarms) {

      ++testIdAlarmCnt;
      //SPR 191562
      //The temperature in CalData will be read when using VI.ReadAlarms().
      //The CalData isn't used in the DCV checker. It needs to add VI.ManageAlarms() to mask temperature bit.
      alarmMask = UnsignedM1D(viAPins.GetNumPins(), VI_ALARM_TEMP);
      alarmUnmask = UnsignedM1D(viAPins.GetNumPins(), UTL_VOID);
      VI.ManageAlarms(viAPins, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask);
      VI.ReadAlarms(viAPins);//clear alarm status
      IntM1D alarms = VI.ReadAlarms(viAPins, VI_ALARM_NONE);
      double expVal(0.0);

      DlogMsg.str("");
      if (iForce > 0) {
        DiagSupportLib::GetTaskLimits("AlarmClampMax", expVal, dummyVar, dummyVar, 0.0, 0.0, 0.0);
        DlogMsg << "Alarm Check: VI_ALARM_CLAMP_MAX" << std::endl;
      }
      else {
        DiagSupportLib::GetTaskLimits("AlarmClampMin", expVal, dummyVar, dummyVar, 0.0, 0.0, 0.0);
        DlogMsg << "Alarm Check: VI_ALARM_CLAMP_MIN" << std::endl;
      }

      bool triggerAlarm = true;
      int  iPinsItrIdx(0);
      int  slot(0);
      int  chan(0);
      for (utl_IPinMLIter iPinsItr = viAiPins.Begin(); !iPinsItr.End(); ++iPinsItr, ++iPinsItrIdx) {

        slot = (*iPinsItr).GetBoardSlot();
        chan = (*iPinsItr).GetBoardChannel() + 1; // VI100 start from 1

        if (iForce > 0)
          triggerAlarm = (alarms[iPinsItrIdx] & VI_ALARM_CLAMP_MAX).AnyEqual(VI_ALARM_CLAMP_MAX);
        else
          triggerAlarm = (alarms[iPinsItrIdx] & VI_ALARM_CLAMP_MIN).AnyEqual(VI_ALARM_CLAMP_MIN);
        if(verbose)
          std::cout << std::dec << "Slot: " << slot << " chan: " << chan << " alarm: " << std::hex << alarms[iPinsItrIdx] << std::endl;

        if (VI100_DcvUtil::isSim())
          triggerAlarm = expVal;

        testPassed &= GenericDlog::DLog(
            /* testID   */ TESTID_ALARM_CLAMP + testIdAlarmCnt * 100,
            /* slot     */ slot,
            /* chan     */ chan,
            /* value    */(triggerAlarm == true) ? 1.0 : 0.0,
            /* expected */ expVal,
            /* loLim    */ expVal, // expVal = loLim = hiLim for bool type
            /* hiLim    */ expVal,
            /* scaling  */ DCV::DLOG_SCALE_NONE,
            /* units    */ DCV::DLOG_UNIT_INT,
            /* comment  */ DlogMsg.str().c_str());
      } // utl_IPinMLIter
    } // Alarm check

    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
    VI.ReadAlarms(viAPins);//clear alarm status
    ++testPoint;
  } // Iterate over test point
  //SPR 191562 Unmask the temperature bit to the VI.ReadAlarms().
  alarmMask = UnsignedM1D(viAPins.GetNumPins(), VI_ALARM_NONE);
  alarmUnmask = UnsignedM1D(viAPins.GetNumPins(), VI_ALARM_TEMP);
  VI.ManageAlarms(viAPins, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask);

  if (doPlots) {
    // Actually plot the data
    const Core::Resource gRsrc(viAiPins.GetFilteredTesterBusResource());
    int slot = gRsrc.getFirstResourceItem().getSlotId();                  
#if 0
    // Get VI100 SN
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    if (instr) {
      if (verbose) std::cout << "VI100 Info: " << (*instr) << std::endl;
    }
    else {
      std::cout << "Error: VI100 Not Found on slot " << slot 
        << ". The correct SN will not be appended to the filenames" << std::endl;
    }
#endif
    std::stringstream outFileName;
    std::string chanNum;                
    outFileName << "/tmp/" << "/Vclamp_Error.csv";
    StringS1D headers(numOfPins+3);
    headers[0] = "Clamps (V)";
    headers[1] = "LoLim";
    headers[2] = "HiLim";

    int chanOffset(3);
    for (Core::RsrcItemIter rItr(gRsrc); !rItr.atEnd(); ++rItr, ++chanOffset) {
      int chan = (rItr.getInstrRelativeId() / LTXC::PHX_VI100::NUM_RESOURCES_PER_CHANNEL) + 1;
      chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);                    
      headers[chanOffset] = chanNum.c_str();
    }

    // Plot Clamp Error
    VI100_DcvUtil::WriteSVArray(clampErrorPlot, headers, outFileName.str(), "\t");                
    std::string cmd = VI100_DcvUtil::composePlotCmd(clampErrorPlot, outFileName.str(), 0 /*lines*/, headers);
    std::ostringstream buff;
    buff << "VClamp Error";
    VI100_DcvUtil::xyPlot(cmd.c_str(),
        outFileName.str().c_str(),
        "Clamp (V)",          // x-axis label
        "ADC Meas",               // y-axis label
        buff.str().c_str(),  // title
        false,            // logarithmic scale for X
        false,           // logarithmic scale for Y
        0,        // X-min
        0,    // X-max
        0,      // Y-min
        0,      // Y-Max
        "",             // Y2 label
        false,          // noPersist
        0,             // Y2-min
        0,             // Y2-max
        true,          //Autoscale X
        true);         // Autoscale Y
  }

  VI.Initialize(viAPins);
  // Reset rails back to SW default safely
  VI100_DcvUtil::ResetRails(viAiPins);

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_VoltageClamp::TaskCleanup(const utl_IPinML& iPins)
{
  //if (showDebug)
  //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------

