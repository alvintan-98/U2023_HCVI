
/*************************************************************************\
* (c) Copyright 2016-2017, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_CurrentComplianceVrf.cpp
//
// Purpose: Do Comparator level calibration.
//
// History:
//          12/19/2016   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <vector>
#include "dev/UTLPropertyManager.h"
#include "GX1_CurrentComplianceVrf.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"             
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "libdiags/DcvUtils/DcvZoneSearch.h"

#include <math.h>

#define FILT_OUT_SEARCH_DATA            1
#define VRF_LINEAR_SEARCH_STEP          1
#define DRIVER_VALIDATION_DISABLE       1
#define HOT_ZONE_TESTING                1   // 0: all in one zone; 1: one zone per slot

#define DISPLAY_HOT_ZONE       0
#define DISPLAY_VTT_VALUE      0

using namespace LTXC;
using namespace DCV;
using namespace DCV::GX1;
using namespace DCVAPI;
using namespace UTL;
using namespace LTXC::Core;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace LTXC::PHX_GX1::SEG1::STG;

static const int    SEARCH_SAMPLE_COUNT(3);
static const double SEARCH_FILT_RATE(0.5);
static const int    SAMPLE_COUNT(100);
static const int    NUM_OF_LSB(10);

static int verbose  = 0;

// add some padding steps to the linear search to search 8 wider steps further than the hotzone.
static const int LINEAR_STEP_ZONE_PADDING(8);

class VrefStep : public DCV::DcvSearchStep
{
private:
  double currentTarget;
  double vref;

public:
  //******************************************************
  //* Constructor
  //******************************************************
  VrefStep(
    const utl_IPinML   &iPins,
    unsigned int        pinsPerHotzone,
    unsigned int        samplesPerExec,
    double              LSB
  ) : DcvSearchStep(iPins, pinsPerHotzone, samplesPerExec, LSB, LINEAR_STEP_ZONE_PADDING) {}

  //******************************************************
  //* Destructor
  //******************************************************
  ~VrefStep() {}

  //******************************************************
  //*
  //******************************************************
  void SetCurrentTarget(double value)
  {
    currentTarget = value;
  }

  //******************************************************
  //*
  //******************************************************
  virtual bool SetupStep(const utl_IPinML &zonePin, int vrefVal)
  {
    bool  waitStatus;
    PinML pins = UTL_GetPinMLFromPgid(zonePin.GetPgid());

    vref = LSB * vrefVal - 1.4;
    DIGITAL.SetVref(pins, LSB * vrefVal - 1.4);

    waitStatus = GX1DcvUtil::checkLevAdcBusy(zonePin);
    if (waitStatus == false)
    {
      DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 10,
        "ADC is busy, measurements may not be trustable.", "");
    }

#   if (DISPLAY_VTT_VALUE)
    char ss[128];
    sprintf(ss, "SetupStep: VTT=%X val=%e", vrefVal, (LSB * vrefVal - 1.4));
    GenericDlog::DLog(50000, ss, 0, 0, 0, U_INT, "", 0, 0); // CWLEE Debug statement
#   endif

    return true;
  }

  //******************************************************
  //* Use default
  //******************************************************
  bool ExecuteStep()
  {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    hwc.usDelay().wait(reg.getTag(5).get());

    return true;
  };

  //******************************************************
  //*
  //******************************************************
  virtual void GetSampleCounts(const utl_IPinML &zonePin, UTL::UnsignedS1D &count)
  {
    //  Cosmos::CpuTickTime exec_time;
    int const pinCount(zonePin.GetNumPins());
    PinML pins = UTL_GetPinMLFromPgid(zonePin.GetPgid());

    count.Resize(pinCount, 0);

    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50e-3, SAMPLE_COUNT, 10e-6);
    for (int execIdx(0); execIdx < samplesPerExec; ++execIdx) {
      FloatM1D measM1D;
      FloatM1D simM1D(pinCount);
      simM1D = UTL_VOID;
      VI.MeasureIAverage(pins, measM1D, simM1D);

      for (int pinIdx(0); pinIdx < pinCount; ++pinIdx) {
        double const meas(fabs(measM1D[SITE_1][pinIdx]));
        if (meas >= currentTarget) {
          ++count[pinIdx];
        }
      }
    }

#   if (FILT_OUT_SEARCH_DATA)
    // In order to speed up searching speed, this aproach may reduce the linear search range
    int pinIdx = 0;
    int llim  = SEARCH_SAMPLE_COUNT * SEARCH_FILT_RATE;
    int ulim  = SEARCH_SAMPLE_COUNT * (1 - SEARCH_FILT_RATE);

    for (utl_IPinMLIter pIter=zonePin.Begin(); !pIter.End(); ++pIter, ++pinIdx) {
      if (count[pinIdx] <= llim) {
        count[pinIdx] = 0;
      } else if (count[pinIdx] >= ulim) {
        count[pinIdx] = SEARCH_SAMPLE_COUNT;
      }
    }
#   endif // FILT_OUT_SEARCH_DATA

    return;
  }

}; // class VrefStep

/*
** Today DCV does not verify the PMU current compliance at multiple voltages.
** This test verifies the current compliance at the 1 voltage roughly in the middle of the high
** current range.
**
** FV/MV accuracy is checked with no-load at all voltages
**
** FI/MI accuracy is checked in the range between 0V and 2.5V and only with current between
** -25ma to +35mA (excessive drop in the Spear internal Force cal tree means we cannot get
** to 50mA without going out of compliance).
** FV and FI compliance to 50mA are checked with a special test that uses the driver as 
** a load somewhere in the middle of the compliance range. (not at the corners).
**
** New set of FV current compliance verify tests:
** 1. For each test point (3.6V/50mA, 4V/40mA, 4.5V/29mA, 5V/18mA, 5.5V/6mA, 5.7V/2mA):
**    - program FV to a test voltage (eg 3.6V)
**    - Program Driver to High Voltage mode, drive VTT
**    - Binary seach on VTT (or VREF) while monitoring MI current with a target 
**      of the test compliance current (eg 50mA)
**    - If the seach fails because we cannot meet the or exceed the test current,
**      then the pin fails (detalog highest current achieved)
**    - Once the current load is set to the test current, do MI and MV
**      MI limits: target current +/- 5% +/-100uA
**      MV limits: target voltage +/- 100mV
**
** Notes:
**    - Since doing binary/linear searches on multiple GX1 boards in parallel,
**      need more zone padding (100 steps wider) and cause more time 
**      (average 37 sec per board). When doing serial (on GX1 at the time), we
**      can reduce the zone padding to 8 steps and the average time is 15 sec per board
**    - To minimize the power used per ADC (8 channels), we divide to half (4 channels per ADC).
**      The prefer channel pattern:
**      + Channels for the pingroup 1: 0, 1, 4, 5, 8, 9, ...
**      + Channels for the pingroup 2: 2, 3, 6, 7, 10, 11, ...
*/
LTXC::DCVAPI::DiagStatus GX1_CurrentComplianceVrf::Execute(const utl_IPinML& ipins)
{
  bool status = true;
  bool waitStatus;
  int  testId = 0;
  double offsetV;
  double percentV;
  double offsetI;
  double percentI;
  int dbgVerbose;

  int const numLoops(2); 
  int const numTestPoints(6);
  double vTestPoints[numTestPoints] = {3.6,   4.0,   4.5,   5.0,   5.5,  5.7 };
  double iTestPoints[numTestPoints] = {50e-3, 40e-3, 29e-3, 18e-3, 6e-3, 2e-3};

  std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

  GenericDlog::useRegistry(localRegistry);

  DCVAPI::DiagSupportAPI::GetCharParameter("OffsetI",     offsetI);
  DCVAPI::DiagSupportAPI::GetCharParameter("PercentI",    percentI);
  DCVAPI::DiagSupportAPI::GetCharParameter("OffsetV",     offsetV);
  DCVAPI::DiagSupportAPI::GetCharParameter("PercentV",    percentV);
  DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",        dbgVerbose);

# if (DRIVER_VALIDATION_DISABLE)
  UTL_PROPERTY_MANAGER::SetPropertyValidation(false);
# endif

  GenericDlog::DLogTestTitle("Current Compliance Vrf");

  // Disconnect all PPMU pins
  PinML allPins = UTL_GetPinMLFromPgid(ipins.GetPgid());
  VI.Initialize(allPins);
  VI.Disconnect(allPins);

  // Set driver to 0.0V
  DIGITAL.SetVih(allPins,  0.0);
  DIGITAL.SetVil(allPins,  0.0);
  DIGITAL.SetVref(allPins, 0.0);

  // filter all pins per slot
  PinGroupFilter filtPinsPerSlot(ipins, 1);
  SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
  // Iterate over slots
  for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); slotItr++)
  {
    utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 
    PinGroupFilter filtFirstEvenOdd(iPinsPerSlot, FirstEvenOddPins);
    utl_IPinML     firstEvenOddPins(filtFirstEvenOdd.PinMLGroup()); // Channels: 0,1,4,5,8, 9, 12,13,...
    PinGroupFilter filtNextEvenOdd(iPinsPerSlot, NextEvenOddPins);
    utl_IPinML	 nextEvenOddPins(filtNextEvenOdd.PinMLGroup());	  // Channels: 2,3,6,7,10,11,14,15,.. 
    std::map <int, utl_IPinML> iPinsMap;
    iPinsMap[0] = firstEvenOddPins;
    iPinsMap[1] = nextEvenOddPins;

    for (int loopIdx = 0; loopIdx < numLoops; ++loopIdx) {
      utl_IPinML iPins(iPinsMap[loopIdx]);
      PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());

      verbose = dbgVerbose;

      char errMessage[128];
      unsigned int const pinCount(iPins.GetNumSRecs());

      DIGITAL.SetInstrumentMode(pins, "GX1:PWRMODE:HIVOLTAGE");

      // Use VTT as the load
      DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
      DIGITAL.SetLoadMode(pins,DIGITAL_LD_MODE_VTT);
      DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

      VI.ForceV(pins, 0);
      VI.Gate(pins, VI_GATE_ON);

      VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
      VI.SetMeasureIRange(pins, 2.0e-3);

      // Connect all PPMU pins
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

      VrefStep searchStep(iPins, HOT_ZONE_TESTING, SEARCH_SAMPLE_COUNT, NUM_OF_LSB * STG::VTERM_REF_VAL_LSB);

      for (int tpIdx = 0; tpIdx < numTestPoints; tpIdx++) {
        UTL::IntS1D bottomResult;
        UTL::IntS1D topResult;
        UTL::FloatS1D pinResult;

        double const vTestPoint(vTestPoints[tpIdx]);
        double const iTestPoint(iTestPoints[tpIdx]);
        double const iOffset(fabs(iTestPoint) * percentI + offsetI);
        double const vOffset(fabs(vTestPoint) * percentV + offsetV);

        // Force voltage test point
        VI.ForceV(pins, vTestPoint);

        searchStep.SetCurrentTarget(iTestPoint); // current target
        int const searchStart((vTestPoint + 1.4) / (NUM_OF_LSB * STG::VTERM_REF_VAL_LSB) + 0.5);
        int const searchStop((0.0 + 1.4) / (NUM_OF_LSB * STG::VTERM_REF_VAL_LSB) + 0.5);

        status = DcvSearchFindZoneBoundaries(searchStep, searchStart, searchStop, 1,
          SEARCH_SAMPLE_COUNT, bottomResult, topResult);

#       if (DISPLAY_HOT_ZONE)
        {
          if (HOT_ZONE_TESTING == 0) {
            printf("top=%d bottom=%d diff=%d\n",  topResult[0], bottomResult[0], topResult[0] - bottomResult[0]);
          } else {
            int index = 0;
            const Core::Resource slotrsrc(iPins.GetFilteredTesterBusResource());
            for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr) {
              int slot = slotItr.getSlotId();

              printf("slot=%d top=%d bottom=%d diff=%d\n", slot, topResult[index], bottomResult[index], topResult[index] - bottomResult[index]);
              index++;
            }
          }
        }
#       endif  // DISPLAY_HOT_ZONE

        status = DcvLinearSearch(searchStep, bottomResult, topResult, VRF_LINEAR_SEARCH_STEP, SEARCH_SAMPLE_COUNT, pinResult);

        if (status == false) {
          const Core::Resource slotrsrc(iPins.GetFilteredTesterBusResource());
          for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr) {
            int slot = slotItr.getSlotId();
            sprintf(errMessage, "Current compliance searching failed on (%2.2f V, %2.2f mA)", vTestPoint, (iTestPoint*1e3));
            GenericDlog::DLogFailMessage(slot, 0, -1, errMessage, "");
          }
        } else {
          char iTestPointStr[256];
          sprintf(iTestPointStr, "%2.2f mA", (iTestPoint*1e3));
          std::stringstream iMessage;
          iMessage << DCVAPI::DiagSupportAPI::GetExternalName()
            << " @ " << (iTestPointStr);
          char vTestPointStr[256];
          sprintf(vTestPointStr, "%2.2f V", vTestPoint);
          std::stringstream vMessage;
          vMessage << DCVAPI::DiagSupportAPI::GetExternalName()
            << " @ " << (vTestPointStr);

          FloatM1D vset(pinResult);
          vset -= 1.4;
          DIGITAL.SetVref(pins, vset);

          waitStatus = GX1DcvUtil::checkLevAdcBusy(iPins);
          if (waitStatus == false) {
            DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, testId,
              "ADC is busy, measurements may not be trustable.", "");
          }
          hwc.usDelay().wait(reg.getTag(500).get());

          FloatM1D vMeasM1D;
          FloatM1D iMeasM1D;
          FloatM1D simM1D(pinCount);
          simM1D = UTL_VOID;

          VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50e-3, SAMPLE_COUNT, 10e-6);
          VI.ReadMeasureAverage(pins, iMeasM1D, simM1D);

          VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5.7, SAMPLE_COUNT, 10e-6);
          VI.ReadMeasureAverage(pins, vMeasM1D, simM1D);
        
          int pinIdx = 0;
          for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {
            int slotId = pinIter->GetBoardSlot();
            int chanId = pinIter->GetBoardChannel();
            //bool check;

            /*check =*/ GenericDlog::DLog(
              testId + 1000 + tpIdx * 5,
              slotId,
              chanId,
              iMeasM1D[SITE_1][pinIdx],
              iTestPoint,
              iTestPoint - iOffset,
              iTestPoint + iOffset,
              DCV::DLOG_SCALE_AUTO,
              DCV::DLOG_UNIT_AMP,
              iMessage.str().c_str());

            /*check =*/ GenericDlog::DLog(
              testId + 4000 + tpIdx * 5,
              slotId,
              chanId,
              vMeasM1D[SITE_1][pinIdx],
              vTestPoint,
              vTestPoint - vOffset,
              vTestPoint + vOffset,
              DCV::DLOG_SCALE_AUTO,
              DCV::DLOG_UNIT_VOLT,
              vMessage.str().c_str());
          }
        }
        VI.ForceV(pins, 0.0);
      }

      DIGITAL.SetVref(pins, 0.0);
      // Disconnect all PMU paths
      VI.Gate(pins, VI_GATE_OFF_LOZ);
      VI.Disconnect(pins);

      DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
      DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
  }
  
# if (DRIVER_VALIDATION_DISABLE)
    UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
# endif

  return DCVAPI::DIAGSTATUS_PASS;
}

void GX1_CurrentComplianceVrf::TaskCleanup(const utl_IPinML& Pins){
# if (DRIVER_VALIDATION_DISABLE)
    UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
# endif
}
