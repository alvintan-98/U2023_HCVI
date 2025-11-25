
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
/// \file     SD_PpmuCurrentForce.cpp
/// \brief    HSI2x PPMU Current Force Calibration, Verification Tasks
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <math.h>
#include "Unison.h"
#include "shmem_struct.h"
#include "UnisonDiag.h"
#include "dev/PinSupport.h"
#include "dev/PinGroupFilter.h"
#include "PinSupport.h"
#include "SD_PpmuCurrentForce.h"  //class definition.
#include "UDSDiagSupport.h"
#include "SD_PpmuUtil.h"
#include "cal/SD_PpmuCalSupport.h" //InitCalData()
#include "SD_PpmuTestSupport.h"
#include "support_lib/hsix/cal_data/HSI1xCalData.h"
// These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"

#include "genericDlog.h"              // for GenericDlog::
#include "cal/SD1_Cal_TestID_Registry.h"  // for cal_Registry
#include "verify/SD1_Verify_TestID_Registry.h"  // for verify_Registry
#include <SYSTEMDiag.h>  //for UTL_SYSTEMDIAG access
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "vi/diag/VIDiag.h"
#include "SD1_DiagUtil.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool debugPrint()
{
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("MPT_PPMU_CURRENT_FORCE") != 0);
  return debug_enable;
}

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

void setChMonCtlToVMForIF(const utl_IPinML & iPins)
{
  Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources: regFmt=0, bus register, set the right segment
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    reg.write(PE_CH_MON_CTL, PE_CH_MON_CTL_SEL_AUX_MON_N_WE | PE_CH_MON_CTL_SEL_AUX_MON_P_WE);
  }
}

SD_PpmuCurrentForce::SD_PpmuCurrentForce()
{
  loadDefaultCal = true;
  clearCoeffsC2C3 = false;

  c0DlogId = 1;
  c1DlogId = c0DlogId + 10;
  c2DlogId = c1DlogId + 10;
  c3DlogId = c2DlogId + 10;
  fiDlogIdBase = c3DlogId + 10;
}

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void SD_PpmuCurrentForce::InitParams(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentForce::InitParams(const utl_IPinML& iPins)" << std::endl;
  DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", taskMode, 0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("FiHighPt", fiHighPt, 20.0e-3);
  DCVAPI::DiagSupportAPI::GetTaskParameter("FiLowPt", fiLowPt, -20.0e-3);
  DCVAPI::DiagSupportAPI::GetTaskParameter("NumTestPoints", numTestPoints, 4);
  DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", loadDefaultCal, true);
  DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffsC2C3", clearCoeffsC2C3, false);
  DCVAPI::DiagSupportAPI::GetTaskParameter("DebugBitEnable", debugBitEnable, 0x0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("AddMeasDelay", addMeasDelay, 0.0);
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void SD_PpmuCurrentForce::GetParams()
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentForce::GetParams()" << std::endl;
  DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", taskMode);
  DCVAPI::DiagSupportAPI::GetCharParameter("FiHighPt", fiHighPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("FiLowPt", fiLowPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("NumTestPoints", numTestPoints);
  DCVAPI::DiagSupportAPI::GetCharParameter("NumSamples", numSamples);
  DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", loadDefaultCal, true);
  DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffsC2C3", clearCoeffsC2C3, false);
  DCVAPI::DiagSupportAPI::GetCharParameter("DebugBitEnable", debugBitEnable);
  DCVAPI::DiagSupportAPI::GetCharParameter("AddMeasDelay", addMeasDelay);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void SD_PpmuCurrentForce::TaskSetup(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentForce::TaskSetup(const utl_IPinML& iPins)" << std::endl;
  PpmuDcvUtil *dcvUtil = PpmuDcvUtil::getInstance();
  dcvUtil->init(iPins);

  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  VI.Initialize(pins);
  dcvUtil->setDutsafe(iPins, false);

  SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_GND, OTHER_TYPE, CONNECT);
  SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_2V375 | VLOW_NEG1V125, OTHER_TYPE, DISCONNECT);
}

// PPMU Current Force Calibration is done by forcing a current through the cal resistor 
// with the PPMU and measuring the resultant voltage across the resistor with the ADC. 
// Since there are only one set of cal resistors, only one pin per card can be tested
// at a time. All cards will be done in parallel.
LTXC::DCVAPI::DiagStatus SD_PpmuCurrentForce::Execute(const utl_IPinML& iPins)
{
  GetParams();
  using namespace UTL;
  bool dlogPassed(true);
  const int MAX_ISRC_ISNK_INDEX = 2; //Isrc,Isnk
  bool isSim = Core::TesterBusIf::isSimMode();

  if (debugPrint())
    std::cout << "SD_PpmuCurrentForce::Execute()" << std::endl;

  //   char  datastr[1024];
  char  fiDlogMsg[64];
  std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

  double iRange = 0.0;
  float specIRange = 0.0;
  int taskRng = LTXC::Helios::RANGEI_25_mA;
  if(taskName.find("Range A") != std::string::npos) {
    taskRng = LTXC::Helios::RANGEI_25_mA; iRange = 25.0e-3; specIRange = 25.0e-3;
  } else if(taskName.find("Range B") != std::string::npos ) {
    taskRng = LTXC::Helios::RANGEI_4_mA; iRange = 4.096e-3; specIRange = 4.0e-3;
  } else if(taskName.find("Range C") != std::string::npos ) {
    taskRng = LTXC::Helios::RANGEI_400_uA; iRange = 409.6e-6;specIRange = 400.0e-6;
  } else if(taskName.find("Range D") != std::string::npos ) {
    taskRng = LTXC::Helios::RANGEI_40_uA; iRange = 40.96e-6;specIRange = 40.0e-6;
  } else if(taskName.find("Range E") != std::string::npos ) {
    taskRng = LTXC::Helios::RANGEI_4_uA; iRange = 4.096e-6;specIRange = 4.0e-6;
  }

  utl_IPinMLIter pinItr(iPins.Begin());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());  //Used for register access
  reg.setResource(pinItr->GetTesterBusResourceItem());  //Set reg to current resource

  if (taskMode == 2)//cal
    GenericDlog::useRegistry(SD1_cal_Registry);
  else//verify
    GenericDlog::useRegistry(SD1_vrf_Registry);

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
 
  double fiMaxLimit(0.0);
  double fiMinLimit(0.0);
  double exp = 0.0;
  double specLo = 0.0;
  double specHi = 0.0;
  
  DiagSupportLib::GetTaskLimits("FiPctLimit", exp, specLo, specHi, 0, 0, 0);

  CoeffDlogInfo c0;
  CoeffDlogInfo c1;
  CoeffDlogInfo c2;
  CoeffDlogInfo c3;

  if (taskMode == 2) {
    DiagSupportLib::GetTaskLimits("Offset", c0.expect, c0.loLimit, c0.hiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("Gain", c1.expect, c1.loLimit, c1.hiLimit, 0.0, 0.0, 0.0);
    if (!clearCoeffsC2C3) {
      DiagSupportLib::GetTaskLimits("C2", c2.expect, c2.loLimit, c2.hiLimit, 0.0, 0.0, 0.0);
      DiagSupportLib::GetTaskLimits("C3", c3.expect, c3.loLimit, c3.hiLimit, 0.0, 0.0, 0.0);
    }
  }

  // don't run if no pins are configured
  if (iPins.GetNumPins() > 0) {
    ResValMap resValMap;
    GetResistorValueMap(iPins, resValMap);

    int fiDlogId(0);

    int isrcIsnkSelect = 0;
   
    //used for cal to generate 2 sets of unique calfactors one for Isrc and one for Isnk
    for(isrcIsnkSelect = 0; isrcIsnkSelect < MAX_ISRC_ISNK_INDEX; ++isrcIsnkSelect) {
      PpmuFICalfactors data(taskRng, isrcIsnkSelect);
      int isrcIsnkOffsetId = 10000 * isrcIsnkSelect;

      if (taskMode == 2) {
        if (loadDefaultCal)
          data.PpmuInitCal(iPins); //initialize and load calfactors

        std::vector <CoeffDlogInfo> coeffDlogInfoVec;

        std::stringstream c0DlogMsg;
        c0DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", " << (isrcIsnkSelect ? "Snk" : "Src") << ", Offset";
        c0.dlogMsg = c0DlogMsg.str();
        c0.dlogId  = c0DlogId + isrcIsnkOffsetId;
        coeffDlogInfoVec.push_back(c0);

        std::stringstream c1DlogMsg;
        c1DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", " << (isrcIsnkSelect ? "Snk" : "Src") << ", Gain";
        c1.dlogMsg = c1DlogMsg.str();
        c1.dlogId  = c1DlogId + isrcIsnkOffsetId;
        coeffDlogInfoVec.push_back(c1);

        if (!clearCoeffsC2C3) {
          std::stringstream c2DlogMsg;
          c2DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", " << (isrcIsnkSelect ? "Snk" : "Src") << ", 2nd order coeff (C2)";
          c2.dlogMsg = c2DlogMsg.str();
          c2.dlogId  = c2DlogId + isrcIsnkOffsetId;
          coeffDlogInfoVec.push_back(c2);

          std::stringstream c3DlogMsg;
          c3DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", " << (isrcIsnkSelect ? "Snk" : "Src") << ", 3rd order coeff (C3)";
          c3.dlogMsg = c3DlogMsg.str();
          c3.dlogId  = c3DlogId + isrcIsnkOffsetId;
          coeffDlogInfoVec.push_back(c3);
        }
        data.setCoeffDlogInfo(coeffDlogInfoVec);
      }
 
      fiDlogId = fiDlogIdBase + isrcIsnkOffsetId;

      int tstPtIndex = 0;
      double tstPt = 0.0;

      double step = 0.0;
      utl_IPinML pin;

      bool vCalConnected = false;
      bool connectVcal = false;
      
      PpmuDcvUtil *DCV_Util = PpmuDcvUtil::getInstance();

      Core::Resource rsrc;

      data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData()); //std::vector for slot, channel, test pass/fail results, and actual measurements

      if (numTestPoints > 1)
        step = (fiHighPt - fiLowPt) / (numTestPoints - 1);
      else
        step   = 0;

      for (tstPtIndex = 0; tstPtIndex < numTestPoints; ++tstPtIndex, ++fiDlogId) { //tstPtIndex through test points
        int vectorIdx = 0;

        tstPt = fiLowPt + (step * tstPtIndex);

        if (isrcIsnkSelect == 1) {//Isnk
          tstPt = -tstPt;   
          SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_2V375, OTHER_TYPE, CONNECT);
          SD1DcvUtil::connectSwitchtoCalbus(iPins, VLOW_GND | VLOW_NEG1V125, OTHER_TYPE, DISCONNECT);
        }

        fiMaxLimit = tstPt + ((specHi/100.0)*specIRange);
        fiMinLimit = tstPt + ((specLo/100.0)*specIRange);

        if (taskRng < LTXC::Helios::RANGEI_4_mA) 
          connectVcal = true;
        else if (tstPt < 0.0)
          connectVcal = true;
        else
          connectVcal = false;

        if ((vCalConnected != connectVcal) || (tstPtIndex == 0)) {
          switch(taskRng) {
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
          PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, vref2RelaySettlingDelay);
          vCalConnected = connectVcal;
        }

        DCV_Util->connectPpmuBustoPeCalBus(iPins, PpmuDcvUtil::PPMU_CONNECT_EF_AND_ES);

        int writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                              PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

        vector<int> adcMainChannelsList;
        SD1DcvUtil::getChanListofPmuChan(0, adcMainChannelsList);

        //Put switches in known state
        int allEFswitches = EF1 | EF2 | EF3 | EF4 | EF5 | EF6 | EF7 | EF8 | EF9 | EF10;
        SD1DcvUtil::connectSwitchtoCalbus( iPins, allEFswitches, FORCE | SENSE, DISCONNECT);

        for (int pmuIdx = 0; pmuIdx < LTXC::Helios::MAX_PORTS_PER_BOARD; pmuIdx++) {//loop per PMU Chip
          vector<int> adcMVChannelList = adcMainChannelsList;
          adcMVChannelList[pmuIdx] = -1; //overwrite chan so iPinML for ADC of Pmu Chip doing FI is not selected
          PinGroupFilter filtMVADCsPerSlot(iPins, adcMVChannelList);

          vector<int> pmuPortChannelsList;
          SD1DcvUtil::getChanListofPmuPort(pmuIdx, pmuPortChannelsList);
          int EFswitchForce = SD1DcvUtil::getPpmuEFSwitch(pmuPortChannelsList[0]);
          int EFswitchSense = allEFswitches - EFswitchForce;
          SD1DcvUtil::connectSwitchtoCalbus( iPins, EFswitchSense, SENSE, CONNECT);
          SD1DcvUtil::connectSwitchtoCalbus( iPins, EFswitchForce, FORCE, CONNECT);

          int chOffset = 0;
          for (vector<int>::iterator it = pmuPortChannelsList.begin(); it != pmuPortChannelsList.end(); ++it, ++chOffset) { // loop per PMU channel
            PinGroupFilter filtOnePinPerSlot(iPins, 128, pmuPortChannelsList[chOffset]);// use pin filter to get one pin per slot for testing.
            utl_IPinML onePinPerSlot(filtOnePinPerSlot.PinMLGroup());

            if (onePinPerSlot.GetNumPins() > 0) {
              //connect PPMU to CALBUS
              DCV_Util->connectPpmuInternaltoPpmuBus(onePinPerSlot, PpmuDcvUtil::PPMU_CONNECT_INT_EF);//1 per channel

              VI.SetMeasureIRange(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), iRange); 
              VI.Force(
                UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), //PinML
                VI_FORCE_I,
                tstPt,//value
                iRange, // current force range
                MAX_VCLAMP,
                MIN_VCLAMP);
              VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), VI_TO_DUT, VI_MODE_LOCAL);

              PpmuDcvUtil::getInstance()->checkLevelsBusy(onePinPerSlot,
                dutSettlingDelay+iRngSettlingDelay[taskRng]+addMeasDelay);

              if (fabs(tstPt) < 1.0e-6)
                sprintf(fiDlogMsg, "FI @ %4.4f nA", tstPt * 1.0e9);
              else if (fabs(tstPt) < 1.0e-3)
                sprintf(fiDlogMsg, "FI @ %4.4f uA", tstPt * 1.0e6);
              else
                sprintf(fiDlogMsg, "FI @ %4.4f mA", tstPt * 1.0e3);

              FloatS1D adcMeasS1D(onePinPerSlot.GetNumPins(), 0.0); 

              SlotIPinMLMap slotPinsGrpBySlotMap(filtMVADCsPerSlot.SlotPinMLGroupMap());

              int slotIdx = 0;
              for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr, ++slotIdx) {
                utl_IPinML iPinsMVADCs =((*slotItr).second); // this contains all the ADC pins for this slot
            
                int numMVADCs = iPinsMVADCs.GetNumPins();

                if (numMVADCs < 1) {
                  std::cout << "No ADCs pins to perform measurement" << std::endl;
                  continue;
                }

                FloatS1D adcMvMeasS1D(numMVADCs);
                FloatS1D simValueS1D(numMVADCs, /*defaultResistorValue */ tstPt );

                DCV_Util->readADCVoltageMeasure(
                  iPinsMVADCs, //pgid containing max 1 pin per ADC
                  numSamples, //number of samples averaged
                  adcMvMeasS1D, //returned ADC measurements
                  simValueS1D,//sim value
                  0,
                  true,
                  -1,
                  -1,
                  writePeChMonCtl,
                  true);

                Core::Resource rsrcMVADC(iPinsMVADCs.GetFilteredTesterBusResource());

                int measIdx = 0;
                for (Core::RsrcItemIter rItr(rsrcMVADC); !rItr.atEnd(); ++rItr, ++measIdx) {
                  adcMeasS1D[slotIdx] += adcMvMeasS1D[measIdx];

                  if (debugBitEnable & 0x1) {
                    int const slot(rItr->getSlotId());
                    int const chan(rItr->getInstrRelativeId());
                    std::cout << "Slot " << slot << " ADC at channel " << chan+1 << " MV " << adcMvMeasS1D[measIdx] << " V " << std::endl;
                  }
                }

                adcMeasS1D[slotIdx] = adcMeasS1D[slotIdx]/numMVADCs; //average all ADCs measurements

                if (debugBitEnable & 0x1)
                  std::cout << "Slot " << (*iPinsMVADCs.Begin()).GetBoardSlot() << " ADC average MV " << adcMeasS1D[slotIdx] << " V " << std::endl;
              }

              utl_IPinMLIter pinIter;
              utl_IRFloatS1DIter adcMeasItr(adcMeasS1D, pinIter);

              for (pinIter = onePinPerSlot.Begin(); !pinIter.End(); ++pinIter) {  //change to iterate on vector
                if (tr_sp->reset_flag != EVs_RUN_MODE)
                  return DCVAPI::DIAGSTATUS_NO_STATUS;
                rsrc = pinIter->GetTesterBusResourceItem();
                data.pinInfoStatusData1D[vectorIdx].slot = rsrc.getSlotId();
                data.pinInfoStatusData1D[vectorIdx].chNum = rsrc.getInstrRelativeId();
                data.pinInfoStatusData1D[vectorIdx].expect1D.push_back(tstPt);

                if (isSim)
                  data.pinInfoStatusData1D[vectorIdx].meas1D.push_back(tstPt);
                else
                  data.pinInfoStatusData1D[vectorIdx].meas1D.push_back((*adcMeasItr) / (resValMap.find(rsrc.getSlotId())->second[taskRng]));
         
                if (!DCV::GenericDlog::DLog(
                  fiDlogId,    //testINumber
                  data.pinInfoStatusData1D[vectorIdx].slot,   //slot
                  data.pinInfoStatusData1D[vectorIdx].chNum+1,  //channel
                  data.pinInfoStatusData1D[vectorIdx].meas1D[tstPtIndex],   //value
                  data.pinInfoStatusData1D[vectorIdx].expect1D[tstPtIndex], //expected
                  fiMinLimit,  //loLimit
                  fiMaxLimit,  //hiLimit
                  DCV::DLOG_SCALE_AUTO,  //displayScaling
                  DCV::DLOG_UNIT_AMP,   //baseUnit
                  fiDlogMsg,            //comment
                  DCV::DlogDefaultPrecision, //numDigits
                  DCV::STDF_RATIO_LINEAR
                ))
                {
                  data.pinInfoStatusData1D[vectorIdx].isPass = false;
                } else if (dlogPassed != false)
                  dlogPassed = true;
                vectorIdx++;
              }//pinIter

              //Disconnect FI
              VI.Force(
                UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), //PinML
                VI_FORCE_I,
                0.0,//value
                iRange, // current force range
                MAX_VCLAMP,
                MIN_VCLAMP);
              VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()));
     
              DCV_Util->connectPpmuInternaltoPpmuBus(onePinPerSlot, PpmuDcvUtil::PPMU_DISCONNECT_INT_EF);//1 per channel
            }
          } //end per PMU channel
          SD1DcvUtil::connectSwitchtoCalbus( iPins, EFswitchSense, SENSE, DISCONNECT);
          SD1DcvUtil::connectSwitchtoCalbus( iPins, EFswitchForce, FORCE, DISCONNECT);
        }//end of per PMU chip
        DCV_Util->connectPpmuBustoPeCalBus(iPins, PpmuDcvUtil::PPMU_DISCONNECT_EF_AND_ES);
      } //end for(tstPtIndex through cal points)

      SD1DcvUtil::connectSwitchtoCalbus(iPins, R24P9 | R100 | R2K37 | R10K2 | R200K, FORCE | SENSE, DISCONNECT);  
      DCV_Util->resetAdcInput(iPins);  
      
      if (taskMode == 2)
        data.PpmuCalcAndStoreCal(clearCoeffsC2C3, loadDefaultCal); // Calculate calibration factors   
    } 
  }//if(numPins > 0)
  return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void SD_PpmuCurrentForce::TaskCleanup(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentForce()" << std::endl;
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
void SD_PpmuCurrentForce::UpdateCharParams(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentForce::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}

