/*************************************************************************\
* (c) Copyright 2022-2022, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_InputImpedanceVoltageModeAndInputBiasCurrent.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_InputImpedanceVoltageModeAndInputBiasCurrent.h"
#include "VI100_SCPI.h"
#include "config/phx_vi100/VI100Globals.h"
#include "UDSDiagSupport.h"
#include "genericDlog.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "../../common/VI100_DiagUtil.h"
#include "../../check/VI100_Check_TestID_Registry.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "system/diag/SYSTEMDiag.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include "dev/PinGroupFilter.h"
//#include "DcvMeter.h"
//#include <string.h>
//#include <ctime>

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace VI100SHARKFIN;
using namespace std;
//=============================================================================

//=============================================================================
LTXC::DCVAPI::DiagStatus VI100_InputImpedanceVoltageModeAndInputBiasCurrent::Execute(const utl_IPinML& iPins)
{
    struct impedanceStruct
    {
        int idx;
        double vForce;
        double vRange;
        double slewTime;

        // Constructor
        impedanceStruct(
                int idx,
                double vForce,
                double vRange,
                double slewTime) :
            idx(idx),
            vForce(vForce),
            vRange(vRange),
            slewTime(slewTime)
        {}
    };
    
    std::vector<impedanceStruct> impedanceStructs = {
        //  idx   vForce  vRange    slewTime
        //  ---   ------  ------    --------
        //{    1,     1.0,     2.5,     1e-3 },
        //{    2,     2.0,     2.5,     1e-3 },
        {    3,    10.0,   100.0,     50e-3},
        {    4,   100.0,   100.0,     50e-3},
    };
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    UTL::PinML viASegPins;
    utl_IPinML viAiSegPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int verbose = 0;
    int samples = 0;
    double selectRange = 0.0;
    bool connectSharkfin(true);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("ConnectSharkfin", connectSharkfin);
    
    double mvTolerance(0.0);
    double miTolerance(0.0);
    double dummyVar(0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTolerance, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTolerance, 0.0, 0.0, 0.0);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    VI.SetRailsV(viAPins, 100, -45);
    VI.Wait(viAPins);
    bool disconnectHf(false);

    PinGroupFilter filtGrpBy1(viAiPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
      int thisCage = (*cageItr).first;//use cage # to know what thctl to control
      const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
      utl_IPinML oddIPinML;
      utl_IPinML evenIPinML;
      PinML oddPinML;
      PinML evenPinML;
      VI100_DcvUtil::GetPairPins(thisCageiPinML, oddPinML, evenPinML, oddIPinML, evenIPinML);
      if(verbose == 2) {
        std::cout << "All Odd Pins: " << oddPinML << std::endl;
        std::cout << "All Even Pins: " << evenPinML << std::endl;
      }
      
      int sharkfinDutPwrDly = 1e+6;
      //int sharkfinRlyDly = 3e+6;
      int sharkfinRlyDly = 30e3;
      if(VI100_DcvUtil::isSim()) {
        sharkfinDutPwrDly = 0;
        sharkfinRlyDly = 0;
      }
      VI100Sharkfin sharkfinObj;
      bool enableSharkfinTrace {false};
      if (verbose >= 1)
        enableSharkfinTrace = true;

      if (connectSharkfin) {
        if (thisCage == 0) {
          sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace);
          sharkfinObj.SharkfinDutPowerEnable();
        }
        else {
          sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace, 32);
          sharkfinObj.SharkfinDutPowerEnable(32);
        }
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
        sharkfinObj.SharkfinReset();
      }
      StringS dmmMiRelayName[8] = {
        "K21,U8",
        "K23,U8",
        "K25,U12",
        "K7,U12",
        "K11,U16",
        "K17,U16",
        "K37,U20",
        "K39,U20"};

      double inputImpedanceMin[6] = { 1e9, 100e6, 10e6, 1e6, 100e3, 10e3};
      double iBias[6] = { 2e-9, 20e-9, 200e-9, 2e-6, 20e-6, 200e-6};
      
      for(int pinIdx = 0; pinIdx < oddPinML.GetNumPins(); ++pinIdx) {
          for(int setUp = 0; setUp < 2; ++setUp) {
              UTL::PinML pinMLTestCh;
              UTL::PinML pinMLDriverCh;
              UTL::PinML pinMLPairCh;
              utl_IPinML ipinMLTestCh;
              utl_IPinML ipinMLDriverCh;
              utl_IPinML ipinMLPairCh;

              VI.SetMeasureSamples(viAPins, samples);
              if(setUp == 0) {
                  pinMLTestCh = oddPinML[pinIdx];
                  pinMLDriverCh = evenPinML[pinIdx];

                  ipinMLTestCh = UTL_GetInternalPinML(pinMLTestCh);
                  ipinMLDriverCh = UTL_GetInternalPinML(pinMLDriverCh);

                  if(verbose == 2) {
                      std::cout << "pinMLTestCh:" << pinMLTestCh << std::endl;
                      std::cout << "pinMLDriverCh:" << pinMLDriverCh << std::endl;
                  }
              }
              else {
                  pinMLTestCh = evenPinML[pinIdx];
                  pinMLDriverCh = oddPinML[pinIdx];

                  ipinMLTestCh = UTL_GetInternalPinML(pinMLTestCh);
                  ipinMLDriverCh = UTL_GetInternalPinML(pinMLDriverCh);

                  if(verbose == 2) {
                      std::cout << "pinMLTestCh:" << pinMLTestCh << std::endl;
                      std::cout << "pinMLDriverCh:" << pinMLDriverCh << std::endl;
                  }
              }
              //check pin
              for(utl_IPinMLIter testChPinItr = ipinMLTestCh.Begin(), driverChPinItr = ipinMLDriverCh.Begin(); !testChPinItr.End(), !driverChPinItr.End(); ++testChPinItr, ++driverChPinItr) {
                  int testChSlot = (*testChPinItr).GetBoardSlot();
                  int testChChan = (*testChPinItr).GetBoardChannel() + 1;
                  int driverChSlot = (*driverChPinItr).GetBoardSlot();
                  int driverChChan = (*driverChPinItr).GetBoardChannel() + 1;

                  if(testChSlot != driverChSlot) {
                    std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
                    continue;
                  }
                  if(setUp == 0 && ((testChChan >= driverChChan) || (abs(driverChChan - testChChan) != 1))) {
                    std::cout << "testChChan" << testChChan << std::endl;
                    std::cout << "driverChChan" << driverChChan << std::endl;
                    std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
                    continue;
                  }
                  if(setUp == 1 && ((testChChan <= driverChChan) || (abs(driverChChan - testChChan) != 1))) {
                    std::cout << "testChChan" << testChChan << std::endl;
                    std::cout << "driverChChan" << driverChChan << std::endl;
                    std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
                    continue;
                  }
              }
              
              pinMLPairCh += pinMLTestCh;
              pinMLPairCh += pinMLDriverCh;
              ipinMLPairCh = UTL_GetInternalPinML(pinMLPairCh);
              
              double expectVal = 0.0;
              FloatM1D testChMeasI(ipinMLTestCh.GetNumPins(), 0.0);
              FloatM1D testChMeasV(ipinMLTestCh.GetNumPins(), 0.0);
              FloatM1D driverChMeasI(ipinMLDriverCh.GetNumPins(), 0.0);
              FloatM1D driverChMeasV(ipinMLDriverCh.GetNumPins(), 0.0);
              
              FloatS1D testChMeasIArray(4);
              FloatS1D testChMeasVArray(4);
              FloatS1D driverChMeasIArray(4);
              FloatS1D driverChMeasVArray(4);
              
              VI100_DcvUtil::SafeMode(ipinMLPairCh);
              if(disconnectHf)
                VI100_DcvUtil::ConnectChannelSwitches(ipinMLTestCh, VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
              else
                VI100_DcvUtil::ConnectChannelSwitches(ipinMLTestCh, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
              VI100_DcvUtil::ConnectChannelSwitches(ipinMLDriverCh, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
              VI100_DcvUtil::ConnectKelvinSwitches(ipinMLPairCh, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
              if (!connectSharkfin) {
                VI100_DcvUtil::ConnectKelvinSwitches(ipinMLPairCh, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
              }
              
              if (connectSharkfin) {
                for(utl_IPinMLIter testChPinItr = ipinMLTestCh.Begin(); !testChPinItr.End(); ++testChPinItr) {
                  int testChChan = (*testChPinItr).GetBoardChannel() + 1;
                  sharkfinObj.SharkfinRelayClearAll();
                  StringS sharkfinChRly("ChRly");
                  sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
                  sharkfinObj.SharkfinGroupSet(sharkfinChRly);
                  int relayIdx = (testChChan - 1) / 4;
                  sharkfinObj.SharkfinRelay(sharkfinChRly, dmmMiRelayName[relayIdx], RLY_CLOSE);
                  sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                  Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                  if (verbose) {
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                  }
                }
              }
              
              for(int iRng = 0; iRng < MAX_MI_RANGES - 1; ++iRng) {
                  if((selectRange != 0) && (VI100_DcvUtil::MIRanges[iRng] != selectRange))
                      continue;
                  
                  //test channel
                  VI.SetClampsI(pinMLTestCh, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                  VI.SetMeasureIRange(pinMLTestCh, VI100_DcvUtil::MIRanges[iRng]);
                  if(VI100_DcvUtil::MIRanges[iRng] >= 50e-3)
                      VI.SetClampsI(pinMLTestCh, 20e-3, -20e-3);
                  else
                      VI.SetClampsI(pinMLTestCh, VI100_DcvUtil::MIRanges[iRng], -VI100_DcvUtil::MIRanges[iRng]);
                  VI.SetMeasureVRange(pinMLTestCh, 100);
                  VI.Force(pinMLTestCh, VI_FORCE_I, 0.0, VI100_DcvUtil::MIRanges[iRng], 2.5, 2.5, 0, UTL_VOID);
                  VI.SetBandwidth(pinMLTestCh, 20e3);
                  
                  //driver channel
                  VI.SetBandwidth(pinMLDriverCh, 5e3);
                  VI.ForceV(pinMLDriverCh, 0.0, VI100_DcvUtil::r2p5V);
                  VI.Gate(pinMLPairCh, VI_GATE_ON);
                  for(auto tp : impedanceStructs) {    
                      VI.SetMeasureVRange(pinMLTestCh, tp.vRange);
                      VI.SetClampsV(pinMLTestCh, tp.vRange, 0);
                      VI.SetMeasureIRange(pinMLDriverCh, VI100_DcvUtil::r5mA);
                      VI.SetClampsI(pinMLDriverCh, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
                      VI.ForceV(pinMLDriverCh, tp.vForce, tp.vRange);
                      VI.Wait(pinMLDriverCh);

                      Cosmos::MicroSecDelay::wait(tp.slewTime * 1e6);

                      double range(500e-9);
                      if(VI100_DcvUtil::MIRanges[iRng] >= 50e-3) {
                        range = 50e-6;
                        VI.SetClampsI(pinMLDriverCh, range, -range);
                        VI.SetMeasureIRange(pinMLDriverCh, range);
                      }
                      else if (VI100_DcvUtil::MIRanges[iRng] >= 5e-3){
                        range = 5e-6;
                        VI.SetClampsI(pinMLDriverCh, range, -range);
                        VI.SetMeasureIRange(pinMLDriverCh, range);
                      }
                      else {
                        range = 500e-9;
                        VI.SetClampsI(pinMLDriverCh, range, -range);
                        VI.SetMeasureIRange(pinMLDriverCh, range);
                      }
                       
                      Cosmos::MicroSecDelay::wait(50000);

                      VI.MeasureVAverage(pinMLTestCh, testChMeasV, expectVal);
                      VI.MeasureIAverage(pinMLTestCh, testChMeasI, expectVal);
                      VI.MeasureVAverage(pinMLDriverCh, driverChMeasV, expectVal);
                      VI.MeasureIAverage(pinMLDriverCh, driverChMeasI, expectVal);
                      
                      testChMeasVArray[tp.idx-1] = testChMeasV[SITE_1][0];
                      testChMeasIArray[tp.idx-1] = testChMeasI[SITE_1][0];
                      driverChMeasVArray[tp.idx-1] = driverChMeasV[SITE_1][0];
                      driverChMeasIArray[tp.idx-1] = driverChMeasI[SITE_1][0];
                      
                      int measureDlogId = iRng * 10000 + tp.idx * 100;
                      double expectedValue(tp.vForce);
                      double loLim = expectedValue - fabs(expectedValue) * mvTolerance;
                      double hiLim = expectedValue + fabs(expectedValue) * mvTolerance;
                      std::stringstream measureDlogMsg;
                      measureDlogMsg << "Test channel ADC MV Range " << tp.vRange << "V";
                      if (VI100_DcvUtil::isSim())
                          testChMeasV[SITE_1] = expectedValue;
                      testPassed &= VI100_DcvUtil::DLog(
                          /* testID    */ measureDlogId,
                          /* utl_IPinML*/ ipinMLTestCh,
                          /* FloatS1D  */ testChMeasV[SITE_1],
                          /* expected  */ expectedValue,
                          /* loLim     */ loLim,
                          /* hiLim     */ hiLim,
                          /* scaling   */ DCV::DLOG_SCALE_AUTO,
                          /* units     */ DCV::DLOG_UNIT_VOLT,
                          /* comment   */ measureDlogMsg.str().c_str(),
                          /* numDigits */ DCV::DlogDefaultPrecision,
                          /*           */ DCV::STDF_RATIO_LINEAR);
                      
                      measureDlogId += 10;
                      expectedValue = 0.0;
                      loLim = -VI100_DcvUtil::MIRanges[iRng]*0.05;
                      hiLim = VI100_DcvUtil::MIRanges[iRng]*0.05;
                      measureDlogMsg.str("");
                      measureDlogMsg << "Test channel ADC MI Range " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
                      if (VI100_DcvUtil::isSim())
                          testChMeasI[SITE_1] = expectedValue;
                      testPassed &= VI100_DcvUtil::DLog(
                          /* testID    */ measureDlogId,
                          /* utl_IPinML*/ ipinMLTestCh,
                          /* FloatS1D  */ testChMeasI[SITE_1],
                          /* expected  */ expectedValue,
                          /* loLim     */ loLim,
                          /* hiLim     */ hiLim,
                          /* scaling   */ DCV::DLOG_SCALE_NANO,
                          /* units     */ DCV::DLOG_UNIT_AMP,
                          /* comment   */ measureDlogMsg.str().c_str(),
                          /* numDigits */ DCV::DlogDefaultPrecision,
                          /*           */ DCV::STDF_RATIO_LINEAR);
                      
                      measureDlogId += 10;
                      expectedValue = tp.vForce;
                      loLim = expectedValue - fabs(expectedValue) * mvTolerance;
                      hiLim = expectedValue + fabs(expectedValue) * mvTolerance;
                      measureDlogMsg.str("");
                      measureDlogMsg << "Driver channel ADC MV Range " << tp.vRange << "V";
                      if (VI100_DcvUtil::isSim())
                          driverChMeasV[SITE_1] = expectedValue;
                      testPassed &= VI100_DcvUtil::DLog(
                          /* testID    */ measureDlogId,
                          /* utl_IPinML*/ ipinMLDriverCh,
                          /* FloatS1D  */ driverChMeasV[SITE_1],
                          /* expected  */ expectedValue,
                          /* loLim     */ loLim,
                          /* hiLim     */ hiLim,
                          /* scaling   */ DCV::DLOG_SCALE_AUTO,
                          /* units     */ DCV::DLOG_UNIT_VOLT,
                          /* comment   */ measureDlogMsg.str().c_str(),
                          /* numDigits */ DCV::DlogDefaultPrecision,
                          /*           */ DCV::STDF_RATIO_LINEAR);
                      
                      measureDlogId += 10;
                      expectedValue = 0.0;
                      loLim = -VI100_DcvUtil::MIRanges[iRng]*0.05;
                      hiLim = VI100_DcvUtil::MIRanges[iRng]*0.05;
                      measureDlogMsg.str("");
                      measureDlogMsg << "Driver channel ADC MI Range " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
                      if (VI100_DcvUtil::isSim())
                          driverChMeasI[SITE_1] = expectedValue;
                      testPassed &= VI100_DcvUtil::DLog(
                          /* testID    */ measureDlogId,
                          /* utl_IPinML*/ ipinMLDriverCh,
                          /* FloatS1D  */ driverChMeasI[SITE_1],
                          /* expected  */ expectedValue,
                          /* loLim     */ loLim,
                          /* hiLim     */ hiLim,
                          /* scaling   */ DCV::DLOG_SCALE_NANO,
                          /* units     */ DCV::DLOG_UNIT_AMP,
                          /* comment   */ measureDlogMsg.str().c_str(),
                          /* numDigits */ DCV::DlogDefaultPrecision,
                          /*           */ DCV::STDF_RATIO_LINEAR);
                  }
                  VI.SetMeasureIRange(pinMLDriverCh, VI100_DcvUtil::r5mA);
                  VI.SetClampsI(pinMLDriverCh, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
                  VI.ForceV(pinMLDriverCh, 0.0, VI100_DcvUtil::r100V);
                  Cosmos::MicroSecDelay::wait(50e3); 
                  VI.SetMeasureVRange(pinMLDriverCh, 2.5);
                  VI.ForceI(pinMLTestCh, 0.0, VI100_DcvUtil::r5mA);
                  VI.Gate(pinMLDriverCh, VI_GATE_OFF_LOZ);
                  VI.Gate(pinMLTestCh, VI_GATE_OFF_HIZ);
                  VI.Wait(pinMLDriverCh);
                  
                  if(verbose > 1) {
                      std::cout << "driverChMeasVArray[0]: " << driverChMeasVArray[0] << std::endl;
                      std::cout << "driverChMeasVArray[1]: " << driverChMeasVArray[1] << std::endl;
                      std::cout << "driverChMeasVArray[2]: " << driverChMeasVArray[2] << std::endl;
                      std::cout << "driverChMeasVArray[3]: " << driverChMeasVArray[3] << std::endl;
                      
                      std::cout << "driverChMeasIArray[0]: " << driverChMeasIArray[0] << std::endl;
                      std::cout << "driverChMeasIArray[1]: " << driverChMeasIArray[1] << std::endl;
                      std::cout << "driverChMeasIArray[2]: " << driverChMeasIArray[2] << std::endl;
                      std::cout << "driverChMeasIArray[3]: " << driverChMeasIArray[3] << std::endl;
                      
                      std::cout << "testChMeasIArray[0]: " << testChMeasIArray[0] << std::endl;
                      std::cout << "testChMeasIArray[1]: " << testChMeasIArray[1] << std::endl;
                      std::cout << "testChMeasIArray[2]: " << testChMeasIArray[2] << std::endl;
                      std::cout << "testChMeasIArray[3]: " << testChMeasIArray[3] << std::endl;
                  }
                  
                  FloatS1D mLow(1);
                  FloatS1D mHigh(1);
                  FloatS1D ibLow(1);
                  FloatS1D ibHigh(1);
                  mLow = (driverChMeasVArray[1] - driverChMeasVArray[0]) / (driverChMeasIArray[1] - driverChMeasIArray[0]);
                  mHigh = (driverChMeasVArray[3] - driverChMeasVArray[2]) / (driverChMeasIArray[3] - driverChMeasIArray[2]);
                  //std::cout << "driverChMeasIArray[0]: " << driverChMeasIArray[0] << "\t(1.0/mLow): " << (1.0/mLow) << "\tdriverChMeasVArray[0]: " << driverChMeasVArray[0] << std::endl;
                  ibLow = driverChMeasIArray[0] -  driverChMeasVArray[0]/mLow[0];
                  ibHigh = driverChMeasIArray[2] - driverChMeasVArray[2]/mHigh[0];
                  
                  int measureDlogId = iRng * 10000 + 1000;
                  double expectedValue(0.0);
                  double loLim = inputImpedanceMin[iRng];
                  double hiLim = 1000e9;
                  std::stringstream measureDlogMsg;
                  measureDlogMsg << "Input resistance low voltage IRange: " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
                  if (VI100_DcvUtil::isSim())
                      mLow = expectedValue;
#if 0
                  testPassed &= VI100_DcvUtil::DLog(
                      /* testID    */ measureDlogId,
                      /* utl_IPinML*/ ipinMLDriverCh,
                      /* FloatS1D  */ mLow,
                      /* expected  */ TR_NO_FLOAT,
                      /* loLim     */ TR_NO_FLOAT,
                      /* hiLim     */ TR_NO_FLOAT,
                      /* scaling   */ DCV::DLOG_SCALE_AUTO,
                      /* units     */ DCV::DLOG_UNIT_OHM,
                      /* comment   */ measureDlogMsg.str().c_str(),
                      /* numDigits */ DCV::DlogDefaultPrecision,
                      /*           */ DCV::STDF_RATIO_LINEAR);
                  
                  FloatS1D mLoAbs = MATH.Abs(mLow); 

                  testPassed &= VI100_DcvUtil::DLog(
                      /* testID    */ measureDlogId+1,
                      /* utl_IPinML*/ ipinMLDriverCh,
                      /* FloatS1D  */ mLoAbs,
                      /* expected  */ expectedValue,
                      /* loLim     */ loLim,
                      /* hiLim     */ TR_NO_FLOAT,
                      /* scaling   */ DCV::DLOG_SCALE_AUTO,
                      /* units     */ DCV::DLOG_UNIT_OHM,
                      /* comment   */ measureDlogMsg.str().c_str(),
                      /* numDigits */ DCV::DlogDefaultPrecision,
                      /*           */ DCV::STDF_RATIO_LINEAR);
#endif
                      
                  measureDlogId += 1000;
                  measureDlogMsg.str("");
                  measureDlogMsg << "Input resistance high voltage IRange: " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
                  if (VI100_DcvUtil::isSim())
                      mHigh = expectedValue;
#if 0
                  testPassed &= VI100_DcvUtil::DLog(
                      /* testID    */ measureDlogId,
                      /* utl_IPinML*/ ipinMLDriverCh,
                      /* FloatS1D  */ mHigh,
                      /* expected  */ TR_NO_FLOAT,
                      /* loLim     */ TR_NO_FLOAT,
                      /* hiLim     */ TR_NO_FLOAT,
                      /* scaling   */ DCV::DLOG_SCALE_AUTO,
                      /* units     */ DCV::DLOG_UNIT_OHM,
                      /* comment   */ measureDlogMsg.str().c_str(),
                      /* numDigits */ DCV::DlogDefaultPrecision,
                      /*           */ DCV::STDF_RATIO_LINEAR);
#endif

                  FloatS1D mHiAbs = MATH.Abs(mHigh); 
                  if (VI100_DcvUtil::isSim())
                    mHiAbs = expectedValue;
                  testPassed &= VI100_DcvUtil::DLog(
                      /* testID    */ measureDlogId+1,
                      /* utl_IPinML*/ ipinMLDriverCh,
                      /* FloatS1D  */ mHiAbs,
                      /* expected  */ expectedValue,
                      /* loLim     */ loLim,
                      /* hiLim     */ TR_NO_FLOAT,
                      /* scaling   */ DCV::DLOG_SCALE_AUTO,
                      /* units     */ DCV::DLOG_UNIT_OHM,
                      /* comment   */ measureDlogMsg.str().c_str(),
                      /* numDigits */ DCV::DlogDefaultPrecision,
                      /*           */ DCV::STDF_RATIO_LINEAR);

                  measureDlogId += 1000;
                  expectedValue = 0.0;
                  loLim = -iBias[iRng];
                  hiLim = iBias[iRng];
#if 0
                  measureDlogMsg.str("");
                  measureDlogMsg << "Input bias current low voltage IRange: " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
                  if (VI100_DcvUtil::isSim())
                      mHigh = expectedValue;
                  testPassed &= VI100_DcvUtil::DLog(
                      /* testID    */ measureDlogId,
                      /* utl_IPinML*/ ipinMLDriverCh,
                      /* FloatS1D  */ ibLow,
                      /* expected  */ expectedValue,
                      /* loLim     */ loLim,
                      /* hiLim     */ hiLim,
                      /* scaling   */ DCV::DLOG_SCALE_NANO,
                      /* units     */ DCV::DLOG_UNIT_AMP,
                      /* comment   */ measureDlogMsg.str().c_str(),
                      /* numDigits */ DCV::DlogDefaultPrecision,
                      /*           */ DCV::STDF_RATIO_LINEAR);
#endif
                  measureDlogId += 1000;
                  measureDlogMsg.str("");
                  measureDlogMsg << "Input bias current high voltage IRange: " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
                  if (VI100_DcvUtil::isSim())
                      mHigh = expectedValue;
                  testPassed &= VI100_DcvUtil::DLog(
                      /* testID    */ measureDlogId,
                      /* utl_IPinML*/ ipinMLDriverCh,
                      /* FloatS1D  */ ibHigh,
                      /* expected  */ expectedValue,
                      /* loLim     */ loLim,
                      /* hiLim     */ hiLim,
                      /* scaling   */ DCV::DLOG_SCALE_NANO,
                      /* units     */ DCV::DLOG_UNIT_AMP,
                      /* comment   */ measureDlogMsg.str().c_str(),
                      /* numDigits */ DCV::DlogDefaultPrecision,
                      /*           */ DCV::STDF_RATIO_LINEAR);
                  
              }
              VI.Gate(pinMLPairCh, VI_GATE_OFF_LOZ);
              VI100_DcvUtil::SafeMode(ipinMLPairCh);
              VI100_DcvUtil::ConnectChannelSwitches(ipinMLTestCh, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
              VI100_DcvUtil::ConnectChannelSwitches(ipinMLDriverCh, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
              VI100_DcvUtil::ConnectKelvinSwitches(ipinMLPairCh, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
              
              if (connectSharkfin) {
                sharkfinObj.SharkfinRelaySet(RLY_OPEN);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
              }
          } // setup loop
      } // pinIdx loop
      if (connectSharkfin) {
        sharkfinObj.SharkfinReset();
        if (thisCage == 0)
          sharkfinObj.SharkfinDutPowerDisable();
        else
          sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
      }
    } // cageItr

    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_InputImpedanceVoltageModeAndInputBiasCurrent::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
