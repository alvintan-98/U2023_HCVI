
/*************************************************************************
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: SD_PpmuResistor.cpp
//
// Purpose: 
//
// History:
//          10/11/2018 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include <algorithm>
#include <SYSTEMDiag.h>  //for UTL_SYSTEMDIAG access
#include "PinSupport.h"
#include "support_lib/hsix/cal_data/HSI1xCalData.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "dev/PinGroupFilter.h"
#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Resource::Instrument
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"

#include "cal/SD1_Cal_TestID_Registry.h"  // for SD1_cal_Registry
#include "verify/SD1_Verify_TestID_Registry.h"    // for SD1_vrf_Registry
#include "instrument_generic/generic/Instrument.h" // for Instrument
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"        // for SlotRsrcIter
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "DcvPmu.h"
#include "UnisonDlog.h"
#include "UTLDelayManager.h"

#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "SD1_DiagUtil.h"
#include "common/SD_PpmuUtil.h"
#include "SD_PpmuResistor.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

SD_PpmuResistor::SD_PpmuResistor()
{
  regValToResValVec.push_back(ResInfo(R24P9, 24.9,   DcvMeter::DCVM_100_OHM,  0.0001)); // 24.9 Ohms
  regValToResValVec.push_back(ResInfo(R100,  100.0,  DcvMeter::DCVM_1K_OHM,   0.001 )); // 100 Ohms
  regValToResValVec.push_back(ResInfo(R499,  499.0,  DcvMeter::DCVM_1K_OHM,   0.001 )); // 499 Ohms
  regValToResValVec.push_back(ResInfo(R2K37, 2.37e3, DcvMeter::DCVM_10K_OHM,  0.01  )); // 2.37 KOhms
  regValToResValVec.push_back(ResInfo(R10K2, 10.2e3, DcvMeter::DCVM_100K_OHM, 0.1   )); // 10.2 KOhms
  regValToResValVec.push_back(ResInfo(R47K5, 47.5e3, DcvMeter::DCVM_100K_OHM, 0.1   )); // 47.5 KOhms
  regValToResValVec.push_back(ResInfo(R200K, 200e3,  DcvMeter::DCVM_1M_OHM,   1.0   )); // 200 KOhms
  regValToResValVec.push_back(ResInfo(R953K, 953e3,  DcvMeter::DCVM_1M_OHM,   1.0   )); // 953 KOhms
}

bool SD_PpmuResistor::getRegValFromResVal(double resVal, ResInfo & resInfo)
{
  bool found(false);
  for (std::vector<ResInfo>::iterator itr(regValToResValVec.begin()); itr != regValToResValVec.end() && !found; ++itr) {
    if (resVal == itr->resVal) {
      found = true;
      resInfo = *itr;
    }
  }
  return found;
}

bool SD_PpmuResistor::runtest(const utl_IPinML& iPins, int dcvMode)
{
  bool status(true);
  bool logStatus(true);
  int const numTestPoints(5); // this is the maximum number of current ranges

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  utl_IPinMLIter pinItr;

  std::vector<ResInfo> resTestPoints;
  std::vector<double> measExpects;
  std::vector<double> measLoLimits;
  std::vector<double> measHiLimits;
  std::vector<double> specExpects;
  std::vector<double> specLoLimits;
  std::vector<double> specHiLimits;

  int verbose(0);
  double resRange4uA(0.0);
  double resRange40uA(0.0);
  double resRange400uA(0.0);
  double resRange4mA(0.0);
  double resRange25mA(0.0);
  double measPercentLimit(0.0);
  double specPercentLimit(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("ResRange4uA",   resRange4uA);
  DiagSupportLib::GetCharParameter("ResRange40uA",  resRange40uA);
  DiagSupportLib::GetCharParameter("ResRange400uA", resRange400uA);
  DiagSupportLib::GetCharParameter("ResRange4mA",   resRange4mA);
  DiagSupportLib::GetCharParameter("ResRange25mA",  resRange25mA);
  DiagSupportLib::GetCharParameter("MeasPercentLimit", measPercentLimit);
  DiagSupportLib::GetCharParameter("SpecPercentLimit", specPercentLimit);

  double measBaseLimit(0.0);
  double specBaseLimit(0.0);
  ResInfo resInfo;
  // 4 uA range
  if (getRegValFromResVal(resRange4uA, resInfo)) {
    resInfo.irange = 4e-6;
    measBaseLimit = resRange4uA * measPercentLimit;
    resTestPoints.push_back(resInfo);
    measExpects.push_back(resRange4uA);
    measLoLimits.push_back(resRange4uA - measBaseLimit);
    measHiLimits.push_back(resRange4uA + measBaseLimit);
    if (dcvMode == VERIFY) {
      specBaseLimit = resRange4uA * specPercentLimit;
      specExpects.push_back(0.0);
      specLoLimits.push_back(-specBaseLimit);
      specHiLimits.push_back( specBaseLimit);
    }
  }

  // 40 uA range
  if (getRegValFromResVal(resRange40uA, resInfo)) {
    resInfo.irange = 40e-6;
    measBaseLimit = resRange40uA * measPercentLimit;
    resTestPoints.push_back(resInfo);
    measExpects.push_back(resRange40uA);
    measLoLimits.push_back(resRange40uA - measBaseLimit);
    measHiLimits.push_back(resRange40uA + measBaseLimit);
    if (dcvMode == VERIFY) {
      specBaseLimit = resRange40uA * specPercentLimit;
      specExpects.push_back(0.0);
      specLoLimits.push_back(-specBaseLimit);
      specHiLimits.push_back( specBaseLimit);
    }
  }

  // 400 uA range
  if (getRegValFromResVal(resRange400uA, resInfo)) {
    resInfo.irange = 400e-6;
    measBaseLimit = resRange400uA * measPercentLimit;
    resTestPoints.push_back(resInfo);
    measExpects.push_back(resRange400uA);
    measLoLimits.push_back(resRange400uA - measBaseLimit);
    measHiLimits.push_back(resRange400uA + measBaseLimit);
    if (dcvMode == VERIFY) {
      specBaseLimit = resRange400uA * specPercentLimit;
      specExpects.push_back(0.0);
      specLoLimits.push_back(-specBaseLimit);
      specHiLimits.push_back( specBaseLimit);
    }
  }

  // 4 mA range
  if (getRegValFromResVal(resRange4mA, resInfo)) {
    resInfo.irange = 4e-3;
    measBaseLimit = resRange4mA * measPercentLimit;
    resTestPoints.push_back(resInfo);
    measExpects.push_back(resRange4mA);
    measLoLimits.push_back(resRange4mA - measBaseLimit);
    measHiLimits.push_back(resRange4mA + measBaseLimit);
    if (dcvMode == VERIFY) {
      specBaseLimit = resRange4mA * specPercentLimit;
      specExpects.push_back(0.0);
      specLoLimits.push_back(-specBaseLimit);
      specHiLimits.push_back( specBaseLimit);
    }
  }

  // 25 mA range
  if (getRegValFromResVal(resRange25mA, resInfo)) {
    resInfo.irange = 25e-3;
    measBaseLimit = resRange25mA * measPercentLimit;
    resTestPoints.push_back(resInfo);
    measExpects.push_back(resRange25mA);
    measLoLimits.push_back(resRange25mA - measBaseLimit);
    measHiLimits.push_back(resRange25mA + measBaseLimit);
    if (dcvMode == VERIFY) {
      specBaseLimit = resRange25mA * specPercentLimit;
      specExpects.push_back(0.0);
      specLoLimits.push_back(-specBaseLimit);
      specHiLimits.push_back( specBaseLimit);
    }
  }

  int const measValDlogIdBase(10);
  int const specValDlogIdBase(100);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  VI.Initialize(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
  for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
    const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    g_dcv_meter->meter_reset();

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
      utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 
      PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
      int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

      // Cal1/Vrf1. Close VLOW_NEG1V125 and open VLOW_2V375 and VLOW_GND switches (reg CAL_RLY_CAL_1B).
      SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, VLOW_GND /*VLOW_NEG1V125*/, OTHER_TYPE, CONNECT);
      SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, VLOW_2V375 | VLOW_NEG1V125 /*VLOW_GND*/, OTHER_TYPE, DISCONNECT);

      // Cal2/Vrf2. Connect 4-port DMM resistance measurement to HF, LF, HS, and LS.
      g_dcv_meter->ConnectDVMResistance(slot, true);
      SD1DcvUtil::connectCalBusToBackplane(iPinsPerSlot, HF | LF | HS | LS, CONNECT);

      int measValDlogId(measValDlogIdBase);
      int specValDlogId(specValDlogIdBase);
 
      int rangeIdx(0);
      for (int idx = 0; idx < numTestPoints; ++idx, ++rangeIdx) {
        ResInfo const &resTestPoint(resTestPoints[idx]);
        double const measExpect(measExpects[idx]);
        double const measLoLimit(measLoLimits[idx]);
        double const measHiLimit(measHiLimits[idx]);

        // config measure resistance
        if (!TesterBusIf::isSimMode()) {
          g_dcv_meter->set_meter_config(
            DcvMeter::DCVM_FOUR_RES,
            resTestPoint.dmmMeasRange,
            DcvMeter::DCVM_FAST_RATE,
            resTestPoint.dmmMeasResolution);
        }

        measValDlogId += 10;

        char tpStr[80];
        sprintf(tpStr, " @ TP %g Ohms and irange %g A", resTestPoint.resVal, resTestPoint.irange);
        std::stringstream measValDlogMsg;
        measValDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Meas Value" << (tpStr);

        // Cal3/Vrf3: Close R24P9_F and R24P9_S switches to connect the 24.9? resistor for measurement.
        SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, resTestPoint.regVal, FORCE, CONNECT);
        SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, resTestPoint.regVal, SENSE, CONNECT);

        // Delay 10 mS for DVM to settle before measuring
        hwc.usDelay().wait(reg.getTag(10000).get()); 

        // Cal4. Measure resistance and save.
        // Vrf4. Measure resistance, save, and calculate delta=verify-cal.
        double dmmMeas(0.0);
        g_dcv_meter->make_meter_measurement(dmmMeas, measExpect);
        if (TesterBusIf::isSimMode())
          dmmMeas = measExpect;

        logStatus &= GenericDlog::DLog(
          /* testID   */ measValDlogId,
          /* slot     */ slot,
          /* chan     */ 0,
          /* value    */ dmmMeas,
          /* expected */ measExpect,
          /* loLim    */ measLoLimit,
          /* hiLim    */ measHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_OHM,
          /* comment  */ measValDlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        status &= logStatus;
        if (dcvMode == CALIBRATE && logStatus) {
          Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
          calData.factoryCal.resistor.accessElement()[rangeIdx].setD(dmmMeas);
        }

        if (dcvMode == VERIFY) {
          double const specExpect(specExpects[idx]);
          double const specLoLimit(specLoLimits[idx]);
          double const specHiLimit(specHiLimits[idx]);

          specValDlogId += 10;
          std::stringstream specValDlogMsg;
            specValDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Spec Value" << (tpStr);

          Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
          double const &resCal(calData.factoryCal.resistor.getElement()[rangeIdx].getD());
          double const specVal(dmmMeas - resCal);
          logStatus = GenericDlog::DLog(
            /* testID   */ specValDlogId,
            /* slot     */ slot,
            /* chan     */ 0,
            /* value    */ specVal,
            /* expected */ specExpect,
            /* loLim    */ specLoLimit,
            /* hiLim    */ specHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_OHM,
            /* comment  */ specValDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          status &= logStatus;
        }
        // Cal5/Vrf5. Open R24P9_F and R24P9_S switches.
        SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, resTestPoint.regVal, FORCE, DISCONNECT);
        SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, resTestPoint.regVal, SENSE, DISCONNECT);

        // Cal6/Vrf6. Repeat steps 3 to 5 for the other 4 resistor values (100, 2.37K, 10.2K, and 200K ohms).
        // Cal7/Vrf7. Open 200K_F and 200K_S switches. This should be done in Cal5/Vrf5
      }

      // Cal8/Vrf8. Close VLOW_GND and open VLOW_NEG1V125 switches (reg CAL_RLY_CAL_1B).
      SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, VLOW_GND, OTHER_TYPE, CONNECT);
      SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, VLOW_NEG1V125, OTHER_TYPE, DISCONNECT);

      // Cal9/Vrf9. Disconnect DMM.
      SD1DcvUtil::connectCalBusToBackplane(iPinsPerSlot, HF | LF | HS | LS, DISCONNECT);
      g_dcv_meter->DisconnectDVM(slot); // disconnect meter
    } // for (slotItr = slotPinGrpBySlotMap.begin
  } // for (cageItr = cagePinGrpBy1Map

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the PPMU Resistor Calibration/Verify:
------------------------------------------------------------------------------
Resistor Cal:
Use DMM to measure cal reference resistor values. This is similar to the Tornado
routine except the switches that connect the resistors are different.
1. Close VLOW_ NEG1V125 and open VLOW_2V375 and VLOW_GND switches (reg CAL_RLY_CAL_1B).
2. Connect 4-port DMM resistance measurement to HF, LF, HS, and LS.
3. Close R24P9_F and R24P9_S switches to connect the 24.9? resistor for measurement.
4. Measure resistance and save.
5. Open R24P9_F and R24P9_S switches.
6. Repeat steps 3 to 5 for the other 4 resistor values (100, 2.37K, 10.2K, and 200K ohms).
7. Open 200K_F and 200K_S switches.
8. Close VLOW_GND and open VLOW_NEG1V125 switches (reg CAL_RLY_CAL_1B). 
9. Disconnect DMM.
------------------------------------------------------------------------------
Resistor Vrf:
Same procedure as cal except compares result to cal value, difference in bold. Use DMM
to measure cal reference resistor values.  This is similar to the Tornado routine 
except the switches that connect the resistors are different.
1. Close VLOW_NEG1V125 and open VLOW_2V375 and VLOW_GND switches (reg CAL_RLY_CAL_1B).
2. Connect 4-port DMM resistance measurement to HF, LF, HS, and LS.
3. Close R24P9_F and R24P9_S switches to connect the 24.9? resistor for measurement.
4. Measure resistance, save, and calculate delta=verify-cal.
5. Open R24P9_F and R24P9_S switches.
6. Repeat steps 3 to 5 for the other 7 resistor values (100, 499, 2.37K, 10.2K, 47.5K, 200K, and 953K ohms).
7. Open R953K_F and R953K_S switches.
8. Close VLOW_GND and open VLOW_NEG1V125 switches (reg CAL_RLY_CAL_1B). 
9. Disconnect DMM.
------------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus SD_PpmuResistor::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus SD_PpmuResistor::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
  case CALIBRATE:
    GenericDlog::useRegistry(SD1_cal_Registry);
    break;
  case VERIFY:
    GenericDlog::useRegistry(SD1_vrf_Registry);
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

void SD_PpmuResistor::TaskSetup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, false);
}

void SD_PpmuResistor::TaskCleanup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, true);
}
