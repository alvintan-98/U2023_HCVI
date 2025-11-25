/*************************************************************************\
* (c) Copyright 2021-2025, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_CurrentClamps.cpp
//
// Purpose:
// Current Clamps verify and checker. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_CurrentClamps.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"             // VI100 registers
#include "VI100_Cal_Vrf_TestID_Registry.h"                       // for VI100_ck_Registry
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include <iomanip>
#include "cosmlib/numeric/EngValue.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using LTXC::VI100_SUP_LIB::ClampsI;

// ---------------------------------------------------------------------------
LTXC::DCVAPI::DiagStatus VI100_CurrentClamps::Execute(const utl_IPinML& iPins)
{
  UTL::PinML viAPins;
  utl_IPinML viAiPins;

  bool testPassed = true;
  int dcvMode = 0;
  int samples = 0;
  double selectIRange = 0.0;
  double selectBw = 5000;
  // TODO: Skip Alarms check until FW support is ready
  bool checkAlarms(true);
  bool doPlots(false);    
  int verbose(0);
  int numTestPoints(5);  
  bool skipOffset(true);

  struct iClampStruct
  {
    double vForce;
    double vRange;
    double iClamp;
    double resistor;
    double iRange;
    int iRangeIdx;

    // Constructor
    iClampStruct(
        double vForce,
        double vRange,
        double iClamp,
        double resistor,
        double iRange,
        int iRangeIdx) :
      vForce(vForce),
      vRange(vRange),
      iClamp(iClamp),
      resistor(resistor),
      iRange(iRange),
      iRangeIdx(iRangeIdx)
    {} 
  };

  std::vector<iClampStruct> iClampStructs = {
    //vforce           vRange          iClamp    resistor            iRange           iRangeIdx
    //------  ---------------------  ---------   ---------     --------------------   ---------
    {     3,     VI100_DcvUtil::r5V,    500e-9,        1e6,     VI100_DcvUtil::r500nA,         0},
    {     3,     VI100_DcvUtil::r5V,    5.5e-6,      100e3,       VI100_DcvUtil::r5uA,         1},
    {     3,     VI100_DcvUtil::r5V,     50e-6,       10e3,      VI100_DcvUtil::r50uA,         2},
    {     3,     VI100_DcvUtil::r5V,    500e-6,        1e3,     VI100_DcvUtil::r500uA,         3},
    {     1,   VI100_DcvUtil::r2p5V,      5e-3,        100,       VI100_DcvUtil::r5mA,         4},
    {     1,   VI100_DcvUtil::r2p5V,     50e-3,         10,      VI100_DcvUtil::r50mA,         5},
    {   0.7,   VI100_DcvUtil::r2p5V,    500e-3,          1,     VI100_DcvUtil::r500mA,         6},
  };

  VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

  DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("SelectRange", selectIRange);
  DiagSupportLib::GetCharParameter("SelectBw", selectBw);  
  DiagSupportLib::GetCharParameter("Samples", samples);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("PlotData", doPlots);
  DiagSupportLib::GetCharParameter("Skip0", skipOffset);
  
  if(numTestPoints%2 != 0)
      numTestPoints += 1;

  if (dcvMode == DCV::checker)
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
  else
    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);

  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  VI100_DcvUtil::SafeMode(viAPins);
  VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
  VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
  VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r500nA);    
  VI.SetBandwidth(viAPins, selectBw);  
  int numOfPins = viAPins.GetNumPins();
  UnsignedM1D alarmMask, alarmUnmask;

  for(auto tp : iClampStructs) {
    if((selectIRange != 0) && (tp.iRange != selectIRange))
      continue;

    FloatS2D clampErrorPlot(numOfPins+3, numTestPoints);
    FloatS1D recordSlot(numOfPins);
    FloatS1D recordChan(numOfPins);

    utl_IPinML srciPinStore;
    int pinCount(0);
    PinML srcMsrPin;
    utl_IPinML srcMsriPin;
    for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
      VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, srcMsrPin, srcMsriPin, pin);
      if(srcMsrPin.GetNumPins() == 0)
          continue;

      utl_IPinML srcMsriPin(UTL_GetInternalPinML(srcMsrPin));

      FloatM1D measureV(srcMsrPin.GetNumPins());
      FloatM1D measureI(srcMsrPin.GetNumPins());
      FloatM simM = (float) tp.vForce;

      // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
      VI.SetClampsI(srcMsrPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
      VI.SetMeasureIRange(srcMsrPin, VI100_DcvUtil::r500nA);
      VI100_DcvUtil::ConnectVI100CalResistor(srcMsriPin, tp.resistor, VI100_DcvUtil::CONNECT);
      VI100_DcvUtil::ConnectChannelSwitches(srcMsriPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
      for (int testPoint(0); testPoint < numTestPoints; ++testPoint) {
        double minIClamp(-tp.iClamp);
        double maxIClamp(tp.iClamp);
        double iClamp(0.0);
        if (dcvMode == DCV::checker && numTestPoints < 4)
          iClamp = minIClamp + (testPoint * ((maxIClamp - minIClamp) / (numTestPoints - 1)));
        else {
          if(testPoint < numTestPoints/2) {
            iClamp = minIClamp + (testPoint * ((0 - minIClamp) / (numTestPoints/2 - 1)));
            if(iClamp < minIClamp)
              iClamp = minIClamp;
            else if(iClamp > 0)
              iClamp = 0;
          }
          else {
            iClamp = 0 + ((testPoint - numTestPoints/2) * ((maxIClamp - 0) / (numTestPoints/2 - 1)));
            if(iClamp < 0)
              iClamp = 0;
            else if(iClamp > maxIClamp)
              iClamp = maxIClamp;
          }
        }
        //std::cout << "iClamp: " << std::setprecision(30) << iClamp << std::endl;
        if (skipOffset) {
          // Cannot set clamps to 0A +/- some offset (20nA at 500nA range,
          // scales with range)
          double offset = tp.iRange / 25.0;
          if ((iClamp <= offset) && (iClamp >= -offset))
            continue;
        }
        double vForce(tp.vForce);
        if (testPoint >= numTestPoints/2) {
          maxIClamp =  iClamp;
          minIClamp = -iClamp;
        }
        else {
          vForce *= -1;
          maxIClamp = -iClamp;
          minIClamp =  iClamp;
        }

        VI.SetMeasureSamples(srcMsrPin, samples);
        double posClamp = ClampsI::GetAdjustedClampImax(maxIClamp, tp.iRange);
        double negClamp = ClampsI::GetAdjustedClampImin(minIClamp, tp.iRange);
        VI.Force(srcMsrPin, VI_FORCE_V, vForce, tp.vRange, maxIClamp, minIClamp);
        VI.SetMeasureVRange(srcMsrPin, tp.vRange);
        VI.SetMeasureIRange(srcMsrPin, tp.iRange);
        VI.Gate(srcMsrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
        Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
        // TODO: Do a concurrent V/I capture
        if (verbose)
          VI.MeasureVAverage(srcMsrPin, measureV, simM);
        VI.MeasureIAverage(srcMsrPin, measureI, simM);

        stringstream limitName;
        double loLim  = 0.0;
        double hiLim  = 0.0;
        double vexpect(0.0);
        double dummyVar(0.0);
        double iClampOffsetSpec = 0.0;
        double iClampGainSpec = 0.0;
        double miTolerance(0.0);
        double mvTolerance(0.0);
        if(dcvMode == DCV::verify) {
          limitName << "IClampOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange);
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, iClampOffsetSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "IClampGainSpec";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, iClampGainSpec, 0.0, 0.0, 0.0);
        }
        else {
          DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTolerance, 0.0, 0.0, 0.0);
          DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTolerance, 0.0, 0.0, 0.0);
        }

        std::stringstream DlogMsg;
        int const measureVPDlogId(tp.iRangeIdx * 10000 + 10000 + testPoint * 20);
        double clamp = (testPoint >= numTestPoints/2) ? posClamp : negClamp;
        vexpect = clamp * tp.resistor;
        if (verbose) { 
          if(dcvMode == DCV::verify) {
            if (testPoint >= numTestPoints/2) {
              double toleranceSpec = (clamp * iClampGainSpec + iClampOffsetSpec) * tp.resistor;
              loLim = vexpect - toleranceSpec;
              hiLim = vexpect + toleranceSpec;
            }
            else {
              double toleranceSpec = (clamp * iClampGainSpec - iClampOffsetSpec) * tp.resistor;
              loLim = vexpect + toleranceSpec;
              hiLim = vexpect - toleranceSpec;
            }

          }
          else {
            double toleranceSpec = vexpect * mvTolerance;
            if (testPoint >= numTestPoints/2) {
              loLim = vexpect - toleranceSpec;
              hiLim = vexpect + toleranceSpec;
            }
            else {
              loLim = vexpect + toleranceSpec;
              hiLim = vexpect - toleranceSpec;
            }
          }
          DlogMsg << "IClamp " << Cosmos::AmperageValue(iClamp) << ": Force " << vForce << "V MV " << std::setprecision(2) << Cosmos::VoltageValue(tp.vRange) << " Range";
          if(VI100_DcvUtil::isSim())
            measureV[SITE_1] =  vexpect;
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ measureVPDlogId,
                /* utl_IPinML*/ srcMsriPin,
                /* FloatS1D  */ measureV[SITE_1],
                /* expected  */ vexpect,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_NONE,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ DlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
        } // if verbose

        DlogMsg.str("");
        DlogMsg << "IClamp " << Cosmos::AmperageValue(iClamp) << ": Force " << vForce<< "V MI " << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " Range";

        vexpect = clamp;
        if(dcvMode == DCV::verify) {
          if (testPoint >= numTestPoints/2) {
            double toleranceSpec = vexpect * iClampGainSpec + iClampOffsetSpec;
            loLim = vexpect - toleranceSpec;
            hiLim = vexpect + toleranceSpec;
          }
          else {
            double toleranceSpec = vexpect * iClampGainSpec - iClampOffsetSpec;
            loLim = vexpect + toleranceSpec;
            hiLim = vexpect - toleranceSpec;
          }
        }
        else {
          double toleranceSpec = vexpect * miTolerance;
          if (testPoint >= numTestPoints/2) {
            loLim = vexpect - toleranceSpec;
            hiLim = vexpect + toleranceSpec;
          }
          else {
            loLim = vexpect + toleranceSpec;
            hiLim = vexpect - toleranceSpec;
          }
        }

        if (doPlots) {
          clampErrorPlot[1][testPoint] = clamp - loLim;
          clampErrorPlot[2][testPoint] = clamp - hiLim;
          int dataIdx(0);
          for(utl_IPinMLIter pinIter = srcMsriPin.Begin(); !pinIter.End(); ++pinIter, ++dataIdx) {
              int slot = (*pinIter).GetBoardSlot();
              int chan = (*pinIter).GetBoardChannel() + 1;
              clampErrorPlot[pinCount+dataIdx+3][testPoint] = clamp - measureI[SITE_1][dataIdx];
              if(testPoint == (numTestPoints-1)) {
                  recordSlot[pinCount+dataIdx] = slot;
                  recordChan[pinCount+dataIdx] = chan;
              }
          }
          // Program X-Axis
          clampErrorPlot[0][testPoint] = clamp;
          if(testPoint == (numTestPoints-1))
              pinCount += srcMsriPin.GetNumPins();
        } //doPlots


        if(VI100_DcvUtil::isSim())
          measureI[SITE_1] = clamp;
        int const measureIPDlogId(measureVPDlogId + 10);
        testPassed &= VI100_DcvUtil::DLog(
            /* testID    */ measureIPDlogId,
            /* utl_IPinML*/ srcMsriPin,
            /* FloatS1D  */ measureI[SITE_1],
            /* expected  */ clamp,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_AMP,
            /* comment   */ DlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);

        // Alarm check: VI_ALARM_CLAMP_MAX/VI_ALARM_CLAMP_MIN
        if (dcvMode == DCV::checker && checkAlarms) {
          //SPR 191562
          //The temperature in CalData will be read when using VI.ReadAlarms().
          //The CalData isn't used in the DCV checker. It needs to add VI.ManageAlarms() to mask temperature bit.
          alarmMask = UnsignedM1D(viAPins.GetNumPins(), VI_ALARM_TEMP);
          alarmUnmask = UnsignedM1D(viAPins.GetNumPins(), UTL_VOID);
          VI.ManageAlarms(viAPins, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask);
          VI.ReadAlarms(srcMsrPin);//clear alarm status
          IntM1D alarms = VI.ReadAlarms(srcMsrPin, VI_ALARM_NONE);
          //for(int pinIdx = 0; pinIdx < srcMsrPin.GetNumPins(); pinIdx++)
          int pinIdx = 0;
          for(utl_IPinMLIter pinIter = srcMsriPin.Begin(); !pinIter.End(); ++pinIter, ++pinIdx) {
              int slot = (*pinIter).GetBoardSlot();
              int chan = (*pinIter).GetBoardChannel() + 1;
              double expVal(0.0);
              DlogMsg.str("");
              bool triggerAlarm = true;
    
              if (iClamp >= 0) {
                triggerAlarm = (alarms[pinIdx] & VI_ALARM_CLAMP_MAX).AnyEqual(VI_ALARM_CLAMP_MAX);
                DiagSupportLib::GetTaskLimits("AlarmClampMax", expVal, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                DlogMsg << "Alarm Check: VI_ALARM_CLAMP_MAX" << std::endl;
              }
              else if (iClamp < 0) {
                triggerAlarm = (alarms[pinIdx] & VI_ALARM_CLAMP_MIN).AnyEqual(VI_ALARM_CLAMP_MIN);
                DiagSupportLib::GetTaskLimits("AlarmClampMin", expVal, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                DlogMsg << "Alarm Check: VI_ALARM_CLAMP_MIN" << std::endl;
              }
              if(verbose)
                std::cout << std::dec << "Slot: " << slot << " chan: " << chan << " alarm: " << std::hex << alarms[pinIdx] << std::endl;
    
              if (VI100_DcvUtil::isSim())
                triggerAlarm = expVal;
    
              int const alarmDlogId(measureIPDlogId + 5);
              testPassed &= GenericDlog::DLog(
                  /* testID   */ alarmDlogId,
                  /* slot     */ slot,
                  /* chan     */ chan,
                  /* value    */(triggerAlarm == true) ? 1.0 : 0.0,
                  /* expected */ expVal,
                  /* loLim    */ expVal, // expVal = loLim = hiLim for bool type
                  /* hiLim    */ expVal,
                  /* scaling  */ DCV::DLOG_SCALE_NONE,
                  /* units    */ DCV::DLOG_UNIT_INT,
                  /* comment  */ DlogMsg.str().c_str());
          }
        } // if (dcvMode == DCV::checker)
        VI.Gate(srcMsrPin, VI_GATE_OFF_LOZ);
        Cosmos::MicroSecDelay::wait(3000); // 3ms delay
        VI.ReadAlarms(srcMsrPin);//clear alarm status
      } // testPoint loop                
      VI.SetClampsV(srcMsrPin, 1.25, -1.25);
      VI.ForceI(srcMsrPin, 0, VI100_DcvUtil::r50uA);   
      VI.Gate(srcMsrPin, VI_GATE_ON);
      
      VI100_DcvUtil::ConnectVI100CalResistor(srcMsriPin, tp.resistor, VI100_DcvUtil::DISCONNECT);
      VI100_DcvUtil::ConnectChannelSwitches(srcMsriPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
      VI.ForceV(srcMsrPin, 0);
      Cosmos::MicroSecDelay::wait(1000); // 1ms delay      
      VI.Gate(srcMsrPin, VI_GATE_OFF_LOZ);
    } // pinLoop  
    //SPR 191562 Unmask the temperature bit to the VI.ReadAlarms().
    alarmMask = UnsignedM1D(viAPins.GetNumPins(), VI_ALARM_NONE);
    alarmUnmask = UnsignedM1D(viAPins.GetNumPins(), VI_ALARM_TEMP);
    VI.ManageAlarms(viAPins, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask);
    if (doPlots) {
      // Actually plot the data
#if 0
      const Core::Resource gRsrc(viAiPins.GetFilteredTesterBusResource());
      int slot = gRsrc.getFirstResourceItem().getSlotId();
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
      outFileName << "/tmp/" << "/Iclamp_Error_IRange" << tp.iRange << ".csv";
      StringS1D headers(numOfPins+3);
      headers[0] = "Clamps (A)";
      headers[1] = "LoLim";
      headers[2] = "HiLim";

      int chanOffset(3);
      for (int pinIdx = 0; pinIdx < recordSlot.GetSize(); ++pinIdx, ++chanOffset) {
        int slot = recordSlot[pinIdx];
        int chan = recordChan[pinIdx];
        chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);                    
        headers[chanOffset] = chanNum.c_str();
      }

      // Plot Clamp Error
      VI100_DcvUtil::WriteSVArray(clampErrorPlot, headers, outFileName.str(), "\t");                
      std::string cmd = VI100_DcvUtil::composePlotCmd(clampErrorPlot, outFileName.str(), 0 /*lines*/, headers);
      std::ostringstream buff;
      buff << "IClamp Error I-Range: " << Cosmos::AmperageValue(tp.iRange);
      VI100_DcvUtil::xyPlot(cmd.c_str(),
          outFileName.str().c_str(),
          "Clamp (I)",          // x-axis label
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

  } // range loop   

  //Initialize the VI100
  VI.Initialize(viAPins);
  VI.EnableAutomaticRails(viAPins);

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_CurrentClamps::TaskCleanup(const utl_IPinML& iPins)
{
  //if (showDebug)
  //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
