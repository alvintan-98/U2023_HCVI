
/*************************************************************************\
* (c) Copyright 2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     SD_PpmuCurrentMeasure.cpp
/// \brief    HSI2x PPMU Current Measure Tasks
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>
#include "Unison.h"
#include "shmem_struct.h"
#include "UnisonDiag.h"
#include "dev/PinSupport.h"
#include "PinSupport.h"
#include "SD_PpmuCurrentMeasure.h"  //class definition.
#include "UDSDiagSupport.h"
#include "SD_PpmuUtil.h"
#include "cal/SD_PpmuCalSupport.h" //InitCalData()
#include "SD_PpmuTestSupport.h"  //DC specs and global vars
#include "support_lib/hsix/cal_data/HSI1xCalData.h"
// These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"

#include "genericDlog.h"              // for GenericDlog::
#include "cal/SD1_Cal_TestID_Registry.h"  // for cal_Registry
#include "verify/SD1_Verify_TestID_Registry.h"  // for verify_Registry
#include <SYSTEMDiag.h>  //for UTL_SYSTEMDIAG access
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "vi/diag/VIDiag.h"
#include "SD1_DiagUtil.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace UTL;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool debugPrint()
{
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("HSI2x_PPMU_CURRENT_MEASURE") != 0);
  return debug_enable;
}


//-----------------------------------------------------------------------//
//               START PPMU Current MEASURE                              //
//-----------------------------------------------------------------------//
/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

SD_PpmuCurrentMeasure::SD_PpmuCurrentMeasure() 
{
  loadDefaultCal = true;
  clearCoeffsC2C3 = false;

  vlowGndDlogId = 1;
  vlow2v375DlogId  = vlowGndDlogId + 10;
  rawMiDlogId = vlow2v375DlogId + 10;
  vdropAcrossResDlogId = rawMiDlogId + 10;
  c0DlogId = vdropAcrossResDlogId + 10;
  c1DlogId = c0DlogId + 10;
  c2DlogId = c1DlogId + 10;
  c3DlogId = c2DlogId + 10;
  miDlogIdBase = c3DlogId + 10;
}

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void SD_PpmuCurrentMeasure::InitParams(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentMeasure::InitParams(const utl_IPinML& iPins)" << std::endl;
  DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", taskMode, 0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("MiHighPt", miHighPt, 20.0e-3);
  DCVAPI::DiagSupportAPI::GetTaskParameter("MiLowPt", miLowPt, -20.0e-3);
  DCVAPI::DiagSupportAPI::GetTaskParameter("NumTestPoints", numTestPoints, 4);
  DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", loadDefaultCal, true);
  DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffsC2C3", clearCoeffsC2C3, false);
  DCVAPI::DiagSupportAPI::GetTaskParameter("DebugBitEnable", DebugBitEnable, 0x0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("AddMeasDelay", AddMeasDelay, 0.0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("NumSamples", numSamples, 0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("NumOfSensePmus", numOfSensePmus, 9);
  DCVAPI::DiagSupportAPI::GetTaskParameter("MiPctLimit", miPctLimit, 0.0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("RawMiPctLimit", rawMiPctLimit, 0.0);
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void SD_PpmuCurrentMeasure::GetParams()
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentMeasure::GetParams()" << std::endl;
  DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", taskMode);
  DCVAPI::DiagSupportAPI::GetCharParameter("MiHighPt", miHighPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("MiLowPt", miLowPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("NumTestPoints", numTestPoints);
  DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", loadDefaultCal, true);
  DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffsC2C3", clearCoeffsC2C3, false);
  DCVAPI::DiagSupportAPI::GetCharParameter("DebugBitEnable", DebugBitEnable);
  DCVAPI::DiagSupportAPI::GetCharParameter("AddMeasDelay", AddMeasDelay);
  DCVAPI::DiagSupportAPI::GetCharParameter("NumSamples", numSamples);
  DCVAPI::DiagSupportAPI::GetCharParameter("NumOfSensePmus", numOfSensePmus);
  DCVAPI::DiagSupportAPI::GetCharParameter("MiPctLimit", miPctLimit);
  DCVAPI::DiagSupportAPI::GetCharParameter("RawMiPctLimit", rawMiPctLimit);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void SD_PpmuCurrentMeasure::TaskSetup(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentMeasure::TaskSetup(const utl_IPinML& iPins)" << std::endl;

  PpmuDcvUtil *dcvUtil = PpmuDcvUtil::getInstance();
  dcvUtil->init(iPins);
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  VI.Initialize(pins);
  dcvUtil->setDutsafe(iPins, false);
   
  SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_GND, OTHER_TYPE, CONNECT);
  SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_2V375 | VLOW_NEG1V125, OTHER_TYPE, DISCONNECT);
}

void SD_PpmuCurrentMeasure::doMiMv(
  const utl_IPinML & iPins,
  const utl_IPinML & onePinPerSlot,
  const UTL::FloatM & simVal,
  SlotIPinMLMap & slotPinsGrpBySlotMap,
  const std::stringstream & rawMiDlogMsg,
  int taskRng,
  int EFswitchSense,
  int writePeChMonCtl,
  double iRange,
  double tstPt,
  double idealRes,
  FloatM1D & resultM1D,
  FloatS1D & adcMeasS1D)
{
  // connect EF switches for sense pmu(s)
  SD1DcvUtil::connectSwitchtoCalbus(iPins, EFswitchSense, SENSE, CONNECT);

  // measure current with ppmu
  VI.SetMeasureIRange(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), iRange); 
  PpmuDcvUtil::getInstance()->checkLevelsBusy(onePinPerSlot, iRngSettlingDelay[taskRng]);

  VI.SetMeasureSamples(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), numSamples); 
  FloatM1D iMeasM1D;
  VI.MeasureIAverage(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), iMeasM1D, simVal);

  int pinIdx(0);
  for (utl_IPinMLIter pinItr = onePinPerSlot.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
    resultM1D[SITE_1][pinIdx] += iMeasM1D[SITE_1][pinIdx];
    if (DebugBitEnable & 0x1) {
      DCV::GenericDlog::DLog(
        rawMiDlogId, //testINumber
        pinItr->GetBoardSlot(), //slot
        (pinItr->GetTesterBusResourceItem()).getInstrRelativeId()+1, //channel
        iMeasM1D[SITE_1][pinIdx], //value
        rawMiExpect,  //expected
        rawMiLoLimit, //loLimit
        rawMiHiLimit, //hiLimit
        DCV::DLOG_SCALE_AUTO, //displayScaling
        DCV::DLOG_UNIT_AMP,   //baseUnit
        rawMiDlogMsg.str().c_str(), //comment
        DCV::DlogDefaultPrecision,  //numDigits
        DCV::STDF_RATIO_LINEAR);
    }
  }

  // measure voltage across cal resistor with ADC

  int slotIdx(0);
  for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr, ++slotIdx) {
    utl_IPinML iPinsMVADCs =((*slotItr).second); // this contains all the ADC pins for this slot
               
    int numMVADCs = iPinsMVADCs.GetNumPins();
         
    if (numMVADCs < 1) {
      std::cout << "No ADCs pins to perform measurement" << std::endl;
      continue;
    }
        
    FloatS1D adcMvMeasS1D(numMVADCs);
    FloatS1D simValueS1D(numMVADCs, /*defaultResistorValue */ tstPt * idealRes );
        
    PpmuDcvUtil::getInstance()->readADCVoltageMeasure(
      iPinsMVADCs,  //pgid containing max 1 pin per ADC
      numSamples,   //number of samples averaged
      adcMvMeasS1D, //returned ADC measurements
      simValueS1D,
      AddMeasDelay,
      true,
      -1,
      -1,
      writePeChMonCtl,
      true);
        
    Core::Resource rsrcMVADC(iPinsMVADCs.GetFilteredTesterBusResource());
        
    int measIdx = 0;
    double adcMeasSum(0.0);
    for (Core::RsrcItemIter rItr(rsrcMVADC); !rItr.atEnd(); ++rItr, ++measIdx) {
      adcMeasSum += adcMvMeasS1D[measIdx];

      if (DebugBitEnable & 0x1) {
        int const slot(rItr->getSlotId());
        int const chan(rItr->getInstrRelativeId());
        std::cout << "Slot " << slot << " ADC at channel " << chan+1 << " MV " << adcMvMeasS1D[measIdx] << " V " << std::endl;
      }
    }
    adcMeasS1D[slotIdx] += adcMeasSum / numMVADCs; //average all ADCs measurements
  }

  // disconnect EF switches for the sense pmu(s)
  SD1DcvUtil::connectSwitchtoCalbus(iPins, EFswitchSense, SENSE, DISCONNECT);
}


// PPMU Current Measure Calibration is done by forcing a voltage to the cal resistor.
// The voltage across the resistor is measured by the ADC and the current calculated.
// The current is also measured with the PPMU. Since there is one ADC per PE and 7 PE's
// we can test 7 pins on each card in parallel. All cards will be done in parallel.
LTXC::DCVAPI::DiagStatus SD_PpmuCurrentMeasure::Execute(const utl_IPinML& iPins)
{
  // using namespace UTL;
  GetParams();
  bool dlogPassed(true);
  double iRange = 0.0;

  if (debugPrint())
    std::cout << "SD_PpmuCurrentMeasure::Execute()" << std::endl;

  std::string datastr;
  char  testattr[64];
   
  if (taskMode == 2)//cal
    GenericDlog::useRegistry(SD1_cal_Registry);
  else//verify
    GenericDlog::useRegistry(SD1_vrf_Registry);

  int const maxNumOfSensePmus(LTXC::Helios::MAX_PORTS_PER_BOARD - 1);
  if (numOfSensePmus < 1)
    numOfSensePmus = 1;
  else if (numOfSensePmus > maxNumOfSensePmus)
    numOfSensePmus = maxNumOfSensePmus;

  std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

  DiagSupportLib::GetTaskLimits("VlowGnd", vlowGndExpect, vlowGndLoLimit, vlowGndHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Vlow2v375", vlow2v375Expect, vlow2v375LoLimit, vlow2v375HiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("VdropAcrossRes", vdropAcrossResExpect, vdropAcrossResLoLimit, vdropAcrossResHiLimit, 0.0, 0.0, 0.0);

  std::stringstream vlowGndDlogMsg;
  vlowGndDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vlow gnd, dbg";
  std::stringstream vlow2v375DlogMsg;
  vlow2v375DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vlow 2v375, dbg";
  std::stringstream rawMiDlogMsg;
  rawMiDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Raw MI, dbg";
  std::stringstream vdropAcrossResDlogMsg;
  vdropAcrossResDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vdrop across res, dbg";

  std::vector <CoeffDlogInfo> coeffDlogInfoVec;
  if (taskMode == 2) {
    CoeffDlogInfo c0;
    DiagSupportLib::GetTaskLimits("Offset", c0.expect, c0.loLimit, c0.hiLimit, 0.0, 0.0, 0.0);
    std::stringstream c0DlogMsg;
    c0DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Offset";
    c0.dlogId  = c0DlogId;
    c0.dlogMsg = c0DlogMsg.str();
    coeffDlogInfoVec.push_back(c0);

    CoeffDlogInfo c1;
    DiagSupportLib::GetTaskLimits("Gain", c1.expect, c1.loLimit, c1.hiLimit, 0.0, 0.0, 0.0);
    std::stringstream c1DlogMsg;
    c1DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Gain";
    c1.dlogId  = c1DlogId;
    c1.dlogMsg = c1DlogMsg.str();
    coeffDlogInfoVec.push_back(c1);

    if (!clearCoeffsC2C3) {
      CoeffDlogInfo c2;
      DiagSupportLib::GetTaskLimits("C2", c2.expect, c2.loLimit, c2.hiLimit, 0.0, 0.0, 0.0);
      std::stringstream c2DlogMsg;
      c2DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 2nd order coeff (C2)";
      c2.dlogId  = c2DlogId;
      c2.dlogMsg = c2DlogMsg.str();
      coeffDlogInfoVec.push_back(c2);

      CoeffDlogInfo c3;
      DiagSupportLib::GetTaskLimits("C3", c3.expect, c3.loLimit, c3.hiLimit, 0.0, 0.0, 0.0);
      std::stringstream c3DlogMsg;
      c3DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 3rd order coeff (C3)";
      c3.dlogId  = c3DlogId;
      c3.dlogMsg = c3DlogMsg.str();
      coeffDlogInfoVec.push_back(c3);
    }
  }

  double tmpDbl;
  double miOffset(0.0);
  if (DCVAPI::DiagSupportAPI::GetTaskParameter("MiOffset", tmpDbl, 0))
    miOffset = tmpDbl;

  int taskRng = LTXC::Helios::RANGEI_25_mA;
  if(taskName.find("Range A") != std::string::npos) {
    taskRng = LTXC::Helios::RANGEI_25_mA;
    iRange = 25.0e-3;
  } else if(taskName.find("Range B") != std::string::npos) {
    taskRng = LTXC::Helios::RANGEI_4_mA;
    iRange = 4.096e-3;
  } else if(taskName.find("Range C") != std::string::npos) {
    taskRng = LTXC::Helios::RANGEI_400_uA;
    iRange = 409.6e-6;
  } else if(taskName.find("Range D") != std::string::npos) {
    taskRng = LTXC::Helios::RANGEI_40_uA;
    iRange = 40.96e-6;
  } else if(taskName.find("Range E") != std::string::npos) {
    taskRng = LTXC::Helios::RANGEI_4_uA;
    iRange = 4.096e-6;
  }

  double tstPt = 0.0;
   
  PpmuDcvUtil *DCV_Util = PpmuDcvUtil::getInstance();
  DCV_Util->init(iPins);
  Core::Resource rsrc;

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  // don't run if no pins are configured
  if (iPins.GetNumPins() > 0) {
    ResValMap resValMap;
    GetResistorValueMap(iPins, resValMap);

    PpmuMICalfactors data(taskRng);
    if (taskMode == 2 && loadDefaultCal)
      data.PpmuInitCal(iPins); //initialize and load calfactors

    //std::vector for slot, channel, test pass/fail results, and actual measurements
    data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());

    if (taskMode == 2)
      data.setCoeffDlogInfo(coeffDlogInfoVec);

    //////////////
    // START MI //
    //////////////
    double step = 0.0;
    utl_IPinML pin;

    utl_IPinMLIter pinItr(iPins.Begin());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access
    reg.setResource(pinItr->GetTesterBusResourceItem());  //Set reg to current resource

    if (numTestPoints > 1)
      step = (miHighPt - miLowPt) / (numTestPoints - 1);
    else
      step   = 0;

    bool vCalConnected = false;
    bool connectVcal = false;

    int miDlogId(miDlogIdBase);
    for (int tstPtIdx(0); tstPtIdx < numTestPoints; ++tstPtIdx, ++miDlogId) { //tstPtIdx through test points
      int vectorIdx = 0;
      tstPt = miLowPt + (step * tstPtIdx);

      if (tstPt > 0) {
        miHiLimit = tstPt + (((miPctLimit/100.0) * tstPt) + miOffset);
        miLoLimit = tstPt - (((miPctLimit/100.0) * tstPt) + miOffset);
      } else {
        miHiLimit = tstPt + (((miPctLimit/100.0) * (-tstPt)) + miOffset);
        miLoLimit = tstPt - (((miPctLimit/100.0) * (-tstPt)) + miOffset);
      }

      rawMiExpect = tstPt;
      double const rawMiLimit(rawMiPctLimit/100.0 * iRange);
      rawMiLoLimit = rawMiExpect - rawMiLimit;
      rawMiHiLimit = rawMiExpect + rawMiLimit;

      UTL::FloatM simVal = tstPt;
         
      double vforceOffset(0.0);
      if (tstPt < 0.0) {
        connectVcal = true;
        vforceOffset = 2.375;
      } else {
        connectVcal = false;
      }

      double switchRes(0.0); // Instrument and PEIC switch resistance in path
      double idealRes(0.0);  // Ideal CAL range resistor
      switch(taskRng) {
      case LTXC::Helios::RANGEI_25_mA: 
        idealRes = 24.9;
        switchRes = 9.7;/// 0.8  + 3.0 + 5;
        break;
      case LTXC::Helios::RANGEI_4_mA: 
        idealRes = 100.0;
        switchRes = 9.7;///100 + 3.0 + 5;
        break;
      case LTXC::Helios::RANGEI_400_uA: 
        idealRes = 2370.0;
        switchRes = 9.7;///100 + 3.0 + 5;
        break;
      case LTXC::Helios::RANGEI_40_uA: 
        idealRes = 10200.0;
        switchRes = 51.5;///100 + 3.0 + 5;
        break;
      case LTXC::Helios::RANGEI_4_uA: 
        idealRes = 200000.0;
        switchRes = 51.5;///100 + 3.0 + 5;
        break;
      default:
        break;
      }

      if ((vCalConnected != connectVcal) || (tstPtIdx == 0)) {
        switch(taskRng){
        case LTXC::Helios::RANGEI_25_mA:
          SD1DcvUtil::connectSwitchtoCalbus(iPins, R24P9, FORCE | SENSE, CONNECT);
          break;
        case LTXC::Helios::RANGEI_4_mA:
          SD1DcvUtil::connectSwitchtoCalbus(iPins, R100, FORCE | SENSE, CONNECT);
          break;
        case LTXC::Helios::RANGEI_400_uA:
          SD1DcvUtil::connectSwitchtoCalbus(iPins, R2K37, FORCE | SENSE, CONNECT);
          break;
        case LTXC::Helios::RANGEI_40_uA:
          SD1DcvUtil::connectSwitchtoCalbus(iPins, R10K2, FORCE | SENSE, CONNECT);
          break;
        case LTXC::Helios::RANGEI_4_uA:
          SD1DcvUtil::connectSwitchtoCalbus(iPins, R200K, FORCE | SENSE, CONNECT);
          break;
        default:
          break;
        }

        // connect voltage at the end of cal resistor depending of the direction of current
        if (connectVcal == true) {//neg test point
          SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_2V375, OTHER_TYPE, CONNECT);
          SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_GND | VLOW_NEG1V125, OTHER_TYPE, DISCONNECT);
        } else {//pos test point
          SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_GND, OTHER_TYPE, CONNECT);
          SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_2V375 | VLOW_NEG1V125, OTHER_TYPE, DISCONNECT);
        }
        PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, vref2RelaySettlingDelay);
        vCalConnected = connectVcal;
      }
      DCV_Util->connectPpmuBustoPeCalBus(iPins, PpmuDcvUtil::PPMU_CONNECT_EF_AND_ES);
    
      int writePeChMonCtl =
        PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (6 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) | 
        PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (6 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET);
    
      vector<int> adcMainChannelsList;
      SD1DcvUtil::getChanListofPmuChan(0, adcMainChannelsList);

      // Put switches in known state
      int allEFswitches = EF1 | EF2 | EF3 | EF4 | EF5 | EF6 | EF7 | EF8 | EF9 | EF10;
      SD1DcvUtil::connectSwitchtoCalbus(iPins, allEFswitches, FORCE | SENSE, DISCONNECT);

      for (int forcePmuIdx = 0; forcePmuIdx < LTXC::Helios::MAX_PORTS_PER_BOARD; ++forcePmuIdx) {//loop per PMU Chip
        int const oneSensePmuIdx((forcePmuIdx+1) == LTXC::Helios::MAX_PORTS_PER_BOARD ? 0 : (forcePmuIdx+1));
        vector<int> adcMVChannelList = adcMainChannelsList;
        adcMVChannelList[forcePmuIdx] = -1; //overwrite chan so iPinML for ADC of Pmu Chip doing MI cal is not selected
        PinGroupFilter filtMVADCsPerSlot(iPins, adcMVChannelList);
        for (int idx(0); idx < LTXC::Helios::MAX_PORTS_PER_BOARD; ++idx) {
          if (idx != oneSensePmuIdx)
            adcMVChannelList[idx] = -1;
        }
        PinGroupFilter filtMVADCsPerSlotOneSense(iPins, adcMVChannelList);

        vector<int> pmuPortChannelsList;
        SD1DcvUtil::getChanListofPmuPort(forcePmuIdx, pmuPortChannelsList);
        int EFswitchForce = SD1DcvUtil::getPpmuEFSwitch(pmuPortChannelsList[0]);
        int EFswitchSense = allEFswitches - EFswitchForce;
        vector<int> oneSensePmuPortChannelsList;
        SD1DcvUtil::getChanListofPmuPort(oneSensePmuIdx, oneSensePmuPortChannelsList);
        int EFswitchOneSense = SD1DcvUtil::getPpmuEFSwitch(oneSensePmuPortChannelsList[0]);
        SD1DcvUtil::connectSwitchtoCalbus(iPins, EFswitchForce, FORCE, CONNECT);
    
        int chOffset = 0;
        for (vector<int>::iterator it = pmuPortChannelsList.begin(); it != pmuPortChannelsList.end(); ++it, ++chOffset) { // loop per PMU channel

          PinGroupFilter filtOnePinPerSlot(iPins, 128, pmuPortChannelsList[chOffset]);// use pin filter to get one pin per slot for testing.
          utl_IPinML onePinPerSlot(filtOnePinPerSlot.PinMLGroup());

          if (onePinPerSlot.GetNumPins() > 0) {
            // connect one sense channel
            SD1DcvUtil::connectSwitchtoCalbus(iPins, EFswitchOneSense, SENSE, CONNECT);

            // connect PPMU to CALBUS
            DCV_Util->connectPpmuInternaltoPpmuBus(onePinPerSlot, PpmuDcvUtil::PPMU_CONNECT_INT_EF);//1 per channel
            VI.SetMeasureIRange(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), iRange); //should not need this

            double vforce(tstPt * (idealRes+switchRes) + vforceOffset);
            // call ppmu driver to force voltage
            VIDIAG.ForceDCV(
              UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), //PinML
              VI_FORCE_V,
              vforce, //value
              vforce, // voltage force range
              MAX_ICLAMP,
              MIN_ICLAMP);
            VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), VI_TO_DUT, VI_MODE_REMOTE);
            PpmuDcvUtil::getInstance()->checkLevelsBusy(onePinPerSlot, dutSettlingDelay);
 
            // measure voltage across cal resistor with ADC
            FloatS1D initAdcMeasS1D(onePinPerSlot.GetNumPins(), 0.0);

            SlotIPinMLMap slotPinsGrpBySlotOneSenseMap(filtMVADCsPerSlotOneSense.SlotPinMLGroupMap());
        
            int slotIdx = 0;
            for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotOneSenseMap.begin();
              slotItr!= slotPinsGrpBySlotOneSenseMap.end();
              ++slotItr, ++slotIdx)
            {
              utl_IPinML iPinsMVADCs =((*slotItr).second); // this contains all the ADC pins for this slot
              int numMVADCs = iPinsMVADCs.GetNumPins();
        
              if (numMVADCs < 1) {
                std::cout << "No ADCs pins to perform measurement" << std::endl;
                continue;
              }
        
              FloatS1D adcMvMeasS1D(numMVADCs);
              FloatS1D simValueS1D(numMVADCs, /*defaultResistorValue */ tstPt * idealRes );
        
              DCV_Util->readADCVoltageMeasure(
                iPinsMVADCs, //pgid containing max 1 pin per ADC
                numSamples, //number of samples averaged
                adcMvMeasS1D, //returned ADC measurements
                simValueS1D,//sim value
                AddMeasDelay,
                true,
                -1,
                -1,
                writePeChMonCtl,
                true);

              Core::Resource rsrcMVADC(iPinsMVADCs.GetFilteredTesterBusResource());
        
              int measIdx = 0;
              for (Core::RsrcItemIter rItr(rsrcMVADC); !rItr.atEnd(); ++rItr, ++measIdx) {
                initAdcMeasS1D[slotIdx] += adcMvMeasS1D[measIdx];

                if (DebugBitEnable & 0x1) {
                  int const slot(rItr->getSlotId());
                  int const chan(rItr->getInstrRelativeId());
                  std::cout << "Slot " << slot << " ADC at channel " << chan+1 << " MV " << adcMvMeasS1D[measIdx] << " V " << std::endl;
                }
              }
              initAdcMeasS1D[slotIdx] = initAdcMeasS1D[slotIdx]/numMVADCs; //average all ADCs measurements
            }

            // disconnect one sense channel
            SD1DcvUtil::connectSwitchtoCalbus(iPins, EFswitchOneSense, SENSE, DISCONNECT);

            utl_IPinMLIter pinItr;
            utl_IRFloatS1DIter initAdcMeasItr(initAdcMeasS1D, pinItr);
            for (pinItr = onePinPerSlot.Begin(); !pinItr.End(); ++pinItr) {
              PinML pin(UTL_GetPinMLFromPgid((*pinItr).GetPgid()));
              // re-calculate vforce
              if (tstPt == 0.0) {
                // vforce = vforceOffset;
                vforce = vforceOffset -((*initAdcMeasItr) * (1.0 + switchRes/idealRes));
              } else {
                vforce = (idealRes * tstPt / (*initAdcMeasItr)) * tstPt * (idealRes + switchRes) + vforceOffset;
              }
              if (connectVcal) { // vlow 2v375 (neg test point)
                bool const badVforce(vforce > vlow2v375HiLimit || vforce < vlow2v375LoLimit);
                if (DebugBitEnable & 0x1 || badVforce) {
                  DCV::GenericDlog::DLog(
                    vlow2v375DlogId, //testINumber
                    pinItr->GetBoardSlot(), //slot
                    (pinItr->GetTesterBusResourceItem()).getInstrRelativeId()+1, //channel
                    vforce,           //value
                    vlow2v375Expect,  //expected
                    vlow2v375LoLimit, //loLimit
                    vlow2v375HiLimit, //hiLimit
                    DCV::DLOG_SCALE_AUTO, //displayScaling
                    DCV::DLOG_UNIT_VOLT,  //baseUnit
                    vlow2v375DlogMsg.str().c_str(), //comment
                    DCV::DlogDefaultPrecision, //numDigits
                    DCV::STDF_RATIO_LINEAR);
                }
                if (badVforce) 
                  vforce = (vforce > vlow2v375HiLimit) ? vlow2v375HiLimit : (vforce < vlow2v375LoLimit) ? vlow2v375LoLimit : vforce;
              } else { // vlow gnd (pos test point)
                bool const badVforce(vforce > vlowGndHiLimit || vforce < vlowGndLoLimit);
                if (DebugBitEnable & 0x1 || badVforce) {
                  DCV::GenericDlog::DLog(
                    vlowGndDlogId, //testINumber
                    pinItr->GetBoardSlot(), //slot
                    (pinItr->GetTesterBusResourceItem()).getInstrRelativeId()+1, //channel
                    vforce,           //value
                    vlowGndExpect,  //expected
                    vlowGndLoLimit, //loLimit
                    vlowGndHiLimit, //hiLimit
                    DCV::DLOG_SCALE_AUTO, //displayScaling
                    DCV::DLOG_UNIT_VOLT,  //baseUnit
                    vlowGndDlogMsg.str().c_str(), //comment
                    DCV::DlogDefaultPrecision, //numDigits
                    DCV::STDF_RATIO_LINEAR);
                }
                if (badVforce) 
                  vforce = (vforce > vlowGndHiLimit) ? vlowGndHiLimit : (vforce < vlowGndLoLimit) ? vlowGndLoLimit : vforce;
              }

              VIDIAG.DisconnectDCV(pin);
              VIDIAG.ForceDCV(
                pin, //PinML
                VI_FORCE_V,
                vforce, //value
                vforce, // voltage force range
                MAX_ICLAMP,
                MIN_ICLAMP);
              VIDIAG.ConnectDCV(pin, VI_TO_DUT, VI_MODE_REMOTE);
              PpmuDcvUtil::getInstance()->checkLevelsBusy(onePinPerSlot, dutSettlingDelay);
            }

            if (fabs(tstPt) < 1.0e-6)
              sprintf(testattr, "MI @ %4.4f nA", tstPt * 1.0e9);
            else if (fabs(tstPt) < 1.0e-3)
              sprintf(testattr, "MI @ %4.4f uA", tstPt * 1.0e6);
            else
              sprintf(testattr, "MI @ %4.4f mA", tstPt * 1.0e3);
            simVal = tstPt;

            FloatS1D adcMeasS1D(onePinPerSlot.GetNumPins());
            FloatM1D resultM1D(onePinPerSlot.GetNumPins());

            int pinIdx(0);
            for (pinItr = onePinPerSlot.Begin(); !pinItr.End(); ++pinItr, ++pinIdx)
              resultM1D[SITE_1][pinIdx] = 0.0;

            SlotIPinMLMap slotPinsGrpBySlotMap(filtMVADCsPerSlot.SlotPinMLGroupMap());

            // ranges: A, B, and C
            if (taskRng == LTXC::Helios::RANGEI_25_mA || taskRng == LTXC::Helios::RANGEI_4_mA || taskRng == LTXC::Helios::RANGEI_400_uA) {
              doMiMv(
                iPins,
                onePinPerSlot,
                simVal,
                slotPinsGrpBySlotMap,
                rawMiDlogMsg,
                taskRng,
                EFswitchSense,
                writePeChMonCtl,
                iRange,
                tstPt,
                idealRes,
                resultM1D,
                adcMeasS1D);
            } else { // ranges: D and E
              int numOfPmus(0);
              for (int sensePmuIdx(0); sensePmuIdx < LTXC::Helios::MAX_PORTS_PER_BOARD; ++sensePmuIdx) {
                if (sensePmuIdx == forcePmuIdx)
                  continue; // skip if this pmu index is the force
                if (numOfPmus >= numOfSensePmus)
                  break;
                ++numOfPmus;

                vector<int> adcMVChannelList = adcMainChannelsList;
                for (int idx(0); idx < LTXC::Helios::MAX_PORTS_PER_BOARD; ++idx) {
                  if (idx != sensePmuIdx)
                    adcMVChannelList[idx] = -1;
                }
                PinGroupFilter filtMVADCsPerSlotSense(iPins, adcMVChannelList);
                SlotIPinMLMap slotPinsGrpBySlotSenseMap(filtMVADCsPerSlotSense.SlotPinMLGroupMap());

                vector<int> sensePmuPortChannelsList;
                SD1DcvUtil::getChanListofPmuPort(sensePmuIdx, sensePmuPortChannelsList);
                int const EFswitchPerSense(SD1DcvUtil::getPpmuEFSwitch(sensePmuPortChannelsList[0]));

                doMiMv(
                  iPins,
                  onePinPerSlot,
                  simVal,
                  slotPinsGrpBySlotSenseMap,
                  rawMiDlogMsg,
                  taskRng,
                  EFswitchPerSense,
                  writePeChMonCtl,
                  iRange,
                  tstPt,
                  idealRes,
                  resultM1D,
                  adcMeasS1D);
              }

              // calculate the average adc measure
              slotIdx = 0;
              for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr, ++slotIdx) {
                adcMeasS1D[slotIdx] = adcMeasS1D[slotIdx] / numOfPmus;
                if (DebugBitEnable & 0x1)
                  std::cout << "Slot " << (*slotItr).first << " ADC average MV " << adcMeasS1D[slotIdx] << " V " << std::endl;
              }
              // calculate the average currnet measure
              int measIdx = 0;
              for (pinItr = onePinPerSlot.Begin(); !pinItr.End(); ++pinItr, ++measIdx) {
                resultM1D[SITE_1][measIdx] = resultM1D[SITE_1][measIdx] / numOfPmus;
                if (DebugBitEnable & 0x1)
                  std::cout << "Slot " << (*pinItr).GetBoardSlot() << " ADC average MI " << resultM1D[SITE_1][measIdx] << " Amps " << std::endl;
              }
            }

            int measIdx = 0;
            utl_IRFloatS1DIter adcMeasItr(adcMeasS1D, pinItr);
            for (pinItr = onePinPerSlot.Begin(); !pinItr.End(); ++pinItr) {
              if (DebugBitEnable & 0x1) {
                DCV::GenericDlog::DLog(
                  vdropAcrossResDlogId, //testINumber
                  pinItr->GetBoardSlot(), //slot
                  (pinItr->GetTesterBusResourceItem()).getInstrRelativeId()+1, //channel
                  (*adcMeasItr),  //value
                  vdropAcrossResExpect,  //expected
                  vdropAcrossResLoLimit, //loLimit
                  vdropAcrossResHiLimit, //hiLimit
                  DCV::DLOG_SCALE_AUTO, //displayScaling
                  DCV::DLOG_UNIT_VOLT,  //baseUnit
                  vdropAcrossResDlogMsg.str().c_str(), //comment
                  DCV::DlogDefaultPrecision,    //numDigits
                  DCV::STDF_RATIO_LINEAR);
              }

              PinML pin(UTL_GetPinMLFromPgid((*pinItr).GetPgid()));
              utl_IPinML iPin = UTL_GetInternalPinML(pin);

              if (tr_sp->reset_flag != EVs_RUN_MODE)
                return DCVAPI::DIAGSTATUS_NO_STATUS;
              rsrc = pinItr->GetTesterBusResourceItem();
              data.pinInfoStatusData1D[vectorIdx].slot = rsrc.getSlotId();
              data.pinInfoStatusData1D[vectorIdx].chNum = rsrc.getInstrRelativeId();

              double shiftVal = 0.0;
              if (UTL_SYSTEMDIAG::IsSimulationMode()) {
                shiftVal = 0.0;
                data.pinInfoStatusData1D[vectorIdx].expect1D.push_back(tstPt);
                data.pinInfoStatusData1D[vectorIdx].meas1D.push_back(tstPt);
              } else {
                shiftVal = tstPt - ((*adcMeasItr)/(resValMap.find(rsrc.getSlotId())->second[taskRng]));// Vadc/calResValue - tstPt
                data.pinInfoStatusData1D[vectorIdx].expect1D.push_back((*adcMeasItr)/(resValMap.find(rsrc.getSlotId())->second[taskRng]));
                data.pinInfoStatusData1D[vectorIdx].meas1D.push_back(resultM1D[SITE_1][measIdx]);

                if (DebugBitEnable & 0x1) {
                  std::cout << "tstPt=" << tstPt
                    << ", resultM1D[" << measIdx << "]=" << resultM1D[SITE_1][measIdx]
                    << ", shiftVal=" << shiftVal
                    << std::endl;
                }

                if (DebugBitEnable & 0x10) {
                  if (fabs((*adcMeasItr)) < 1.0e-3)
                    std::cout<<"Final Vrcal = "<<(*adcMeasItr)*1.0e6 <<"uV"<<std::endl;
                  else if (fabs((*adcMeasItr)) < 1.0)
                    std::cout<<"Final Vrcal = "<<(*adcMeasItr)*1.0e3 <<"mV"<<std::endl;
                  else
                    std::cout<<"Final Vrcal = "<<(*adcMeasItr)<<"V"<<std::endl;
                  if (fabs(shiftVal) < 1.0e-6)
                    std::cout<<"shiftVal = "<<shiftVal*1.0e9 <<"nA"<<std::endl;
                  else if (fabs(shiftVal) < 1.0e-3)
                    std::cout<<"shiftVal = "<<shiftVal*1.0e6 <<"uA"<<std::endl;
                  else
                    std::cout<<"shiftVal = "<<shiftVal*1.0e3 <<"mA"<<std::endl;
                }
              }

              if (!DCV::GenericDlog::DLog(
                miDlogId,    //testINumber
                data.pinInfoStatusData1D[vectorIdx].slot,   //slot
                data.pinInfoStatusData1D[vectorIdx].chNum+1,  //channel
                data.pinInfoStatusData1D[vectorIdx].meas1D[tstPtIdx] + shiftVal,   //value
                tstPt, //expected
                miLoLimit,  //loLimit
                miHiLimit,  //hiLimit
                DCV::DLOG_SCALE_AUTO,  //displayScaling
                DCV::DLOG_UNIT_AMP,   //baseUnit
                testattr,             //comment
                DCV::DlogDefaultPrecision, //numDigits
                DCV::STDF_RATIO_LINEAR))
              {
                data.pinInfoStatusData1D[vectorIdx].isPass = false;
                dlogPassed = false;
              }
              vectorIdx++;
              measIdx++;
            }  //dlog pinIter

            VIDIAG.ForceVDCV(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), 0.0);
            VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()));
            DCV_Util->connectPpmuInternaltoPpmuBus(onePinPerSlot, PpmuDcvUtil::PPMU_DISCONNECT_INT_EF);//1 per channel
          }  //if pins to test

          DCV_Util->resetAdcInput(iPins);  
        } //end per PMU channel
        SD1DcvUtil::connectSwitchtoCalbus( iPins, EFswitchForce, FORCE, DISCONNECT);
      }//end of per PMU chip 
      DCV_Util->connectPpmuBustoPeCalBus(iPins, PpmuDcvUtil::PPMU_DISCONNECT_EF_AND_ES);
    } //end for(tstPtIndex through cal points)

    SD1DcvUtil::connectSwitchtoCalbus(iPins, R24P9 | R100 | R2K37 | R10K2 | R200K, FORCE | SENSE, DISCONNECT);

    if (taskMode == 2) {
      data.PpmuCalcAndStoreCal(clearCoeffsC2C3, loadDefaultCal);//calculate and save calfactors
    }
  } //if(numPins > 0)
  return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void SD_PpmuCurrentMeasure::TaskCleanup(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentMeasure()" << std::endl;
  PpmuDcvUtil *dcvUtil = PpmuDcvUtil::getInstance();
  dcvUtil->init(iPins);

  SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_GND, OTHER_TYPE, CONNECT);
  SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_2V375 | VLOW_NEG1V125, OTHER_TYPE, DISCONNECT);
  SD1DcvUtil::connectSwitchtoCalbus(iPins, 0xFFFFFFFF, FORCE | SENSE, DISCONNECT); //disconnect all force/sense EF and Rref switches

  dcvUtil->setDutsafe(iPins, true);
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  VI.Initialize(pins);
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void SD_PpmuCurrentMeasure::UpdateCharParams(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentMeasure::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}

