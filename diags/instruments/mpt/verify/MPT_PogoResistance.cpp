
/*************************************************************************\
* (c) Copyright 2016, Xcerra Corporation                                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_PogoResistance.cpp
//
// Purpose: Contains MPT Resistance test IO Test definition. Code based on DutIOTest
//
// History:
//          06/16/2016 Adel Sawaya.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "MPT_PogoResistance.h"                // class definition.
#include "MPT_Verify_TestID_Registry.h"    // for MPT_ck_Registry
#include "check/MPT_CheckerSupport.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"
#include "common/MptPpmuTestSupport.h"
#include "UnisonDiagnosticDrivers.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_MP1::SEG1;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {
  // return true is on simulator
  bool isSim() {
    static bool isSim = TesterBusIf::isSimMode();
    return isSim;
  }
  
  double _shift_HI_exp = 0;
  double _shift_HI_hiLim = 0;
  double _shift_HI_loLim = 0;
  double _Mi_exp = 0;
  double _Mi_hiLim = 0;
  double _Mi_loLim = 0;
  double _Res_exp = 0;
  double _Res_hiLim = 0;
  double _Res_loLim = 0;

  ChkUtils PogoResistance;

  double    _StartLvl, _DeltaLvl=0.0;
  
  void  measVBOthers(const utl_IPinML& iPins, int pinIdxPerPeInit, double AllPinsForceVal,
                     std::map <int, std::map<int, double> >& MVMapMeasVB, int verbose){

    bool   status=true;
    char   dlogMsg[256];
    char   dlogExtraMsg[256];

    double resolutionV = 0.50; // 50% of expected value
    double exptVal;
    const unsigned int numSamples = 100;

    ////////////////////////////////////// MVB for 1 channel looping at all channels at a time without forcing any V/////////// 
    
    int MeasVOnlyPin (pinIdxPerPeInit+1);
    if (MeasVOnlyPin >11)
      MeasVOnlyPin=0; //reset Meas only pin

    for (int idx=0, measVPin=MeasVOnlyPin; idx < MPT_MAX_PINS_PER_PE; ++idx, ++measVPin){
      if (measVPin >11)
        measVPin=0; //reset pin

      if (pinIdxPerPeInit== measVPin)
        continue;

      // filter the pins with group of 12 (ie: 0,12,24,36,..)
      PinGroupFilter filtPerPe(iPins, 12, measVPin);
      utl_IPinML testPins_iPinML(filtPerPe.PinMLGroup());
      if (testPins_iPinML.GetNumPins() > 0){
        // Convert an IPinML to PinML.
        PinML testPins_PinML = UTL_GetPinMLFromPgid(testPins_iPinML.GetPgid());
        
        FloatM1D noPollingResults; // no pulling voltage (2 V or 0 V) on test pin
        FloatM1D withPollingResults; // with pulling voltage (2 V or 0 V) on test pin
        UTL::FloatM simVal = AllPinsForceVal;
        //Lets put the current pin in VM mode
        VIDIAG.ConnectDCV(testPins_PinML, VI_TO_DUT, VI_MODE_VM); 
     
        TIME.Wait(0.5e-3);
        // Measure voltage with PPMU
        VI.StartMeasure(testPins_PinML,       //PinML
                        VI_MEASURE_V,
                        VI_MEASURE_AVERAGE,
                        MAX_VFORCE_RANGE,     //voltage force range
                        numSamples,           //number of samples averaged
                        0.5);                 //delay
        
        
        VI.ReadMeasureAverage(testPins_PinML, noPollingResults, simVal);
        
        // Check measurements
        exptVal = _StartLvl;
        snprintf(dlogMsg, sizeof(dlogMsg), "VB%d (%0.2fV) for Slice_%2d ", idx, AllPinsForceVal, pinIdxPerPeInit);

        //  status &= PogoResistance.CheckMeasures(300, testPins_iPinML, dlogMsg, exptVal,
        //                                  noPollingResults, resolutionV, U_V);
 
        utl_IPinMLIter pinItr;
        utl_IRFloatM1DIter valueItr(noPollingResults, pinItr);
        string strMsg (dlogMsg);
        for (pinItr = testPins_iPinML.Begin(); !pinItr.End(); ++pinItr)
          {
            int    slot   = (*pinItr).GetBoardSlot();
            int    chNum  = (*pinItr).GetBoardChannel();
            
            double measVal = isSim() ? exptVal : *valueItr;
            int chNumMod12 = (chNum/12) *12; //0,12,14...
            MVMapMeasVB[slot][chNumMod12]+=measVal; 
            //  std::cout << " chNumMod12 ="<<chNumMod12<< "  MVMapMeasVB="<<MVMapMeasVB[slot][chNumMod12]<<endl;

            double loExptVal = exptVal * (1 - resolutionV);
            double hiExptVal = exptVal * (1 + resolutionV);


            if ((verbose & 0x2)==0x2)
              snprintf(dlogExtraMsg, sizeof(dlogExtraMsg), "S_%2d Ch_%2d ",slot, chNum);
            else
              *dlogExtraMsg = '\0';
             
            string chName (dlogExtraMsg);  //

            status &=GenericDlog::DLog(300, strMsg, measVal, loExptVal, hiExptVal,
                                        U_V, chName, slot, chNum);
          }   
        
        //Lets put the current pin in VM mode
        VIDIAG.ConnectDCV(testPins_PinML, VI_TO_DUT, VI_MODE_LOCAL); 
        
      }
    }
  }

// Connect tight loop (set FB bit to 0 on PMU_CTL).
void connectPPMUTightLoop(const utl_IPinML& iPins)
{
  Resource thisSlotRsrc;
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources (segnum=1, regFmt=1)
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    thisSlotRsrc = hwc.getResource();
    reg.setResource(thisSlotRsrc);
    reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_SEL_PMU_FB_WE);
  }
}

//*************************************************************************
// Check Finger board
//*************************************************************************
bool CheckFingerBoard(const utl_IPinML& iPins)
{
  bool status=true;
  string fbName  = "LTXC_FB_MP1";

  if (isSim()) {
    return status;
  }

  // Get Slot of the board being tested
  std::vector<int> vSlot;
  std::map<int, std::string> fbsInstalled;

  DiagSupportLib::GetTargetLocation(vSlot);
  if (vSlot.size() < 1) {
    GenericDlog::DLogFailMessage(-1,0,0,"No slot found","");
    return false;
  }

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  // Loop on all slots of the board being tested
  for (int i=0; i<vSlot.size(); ++i) {
    int iSlot = vSlot[i];
    int module;
    translator.systemSlot2physicalCageSlot(iSlot, module);
    //DIAG_DEBUG("Slot", iSlot);

    if (Phx_digitalUtils::rightFingerBoard(Phx_digitalUtils::
        getMainStreet(module), iSlot, fbName) == false)
    {
      GenericDlog::DLogFailMessage(iSlot, 0, 0, "Finger board does not "
            "match what the test expects", fbName.c_str());
      return false;
    }
  }

  return status;
}

} // namespace

//*************************************************************************
// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
//*************************************************************************
static bool debugPrint() {
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("DIAG_DEBUG") != 0);
  return debug_enable;
}

//*************************************************************************
// InitParams is intended for initializing task data, such as
// characterization parameters.  It is called once per session.
//*************************************************************************
void MPT_PogoResistance::InitParams(const utl_IPinML& iPins) {
  if (debugPrint()) std::cout << "MPT_PogoResistance::InitParams(const utl_IPinML& iPins)" << std::endl;
  DCVAPI::DiagSupportAPI::GetTaskParameter("Verbose", verbose, 0);
}

//*************************************************************************
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
//*************************************************************************
void MPT_PogoResistance::GetParams() {
  if (debugPrint()) std::cout << "MPT_PogoResistance::GetParams()" << std::endl;
  DCVAPI::DiagSupportAPI::GetCharParameter("Verbose", verbose);
}

//*************************************************************************
// Setup is intended for initializing hardware.
// It is called once per task execution.
//*************************************************************************
void MPT_PogoResistance::TaskSetup(const utl_IPinML& iPins) {
  if (debugPrint()) std::cout << "MPT_PogoResistance::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

//*************************************************************************
// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
//*************************************************************************
void MPT_PogoResistance::TaskCleanup(const utl_IPinML& iPins) {
  if (debugPrint()) std::cout << "MPT_PogoResistance::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

//*************************************************************************
// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
//*************************************************************************
void MPT_PogoResistance::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PogoResistance::UpdateCharParams(const utl_IPinML& iPins)" <<
                     std::endl;
}

//*************************************************************************
// PogoResistance Test
//*************************************************************************

//*************************************************************************
// RunPogoResistance(): using VIDIAG.ForceDCV
//*************************************************************************
static bool RunPogoResistanceUsingViDriver(const utl_IPinML& iPins,
                                      double AllPinsForceVal,
                                      double TestPinForceVal,
                                      double pollingExptVal,
                                      double loLimit,
                                      double hiLimit,
                                           int testNum,
                                           int verbose)
{
  bool   status=true;
  char   dlogMsg[256];
  char   dlogMsgRes[256];
  char   dlogExtraMsg[256];
  double resolutionV = 0.50; // 50% of expected value
  double exptVal;
  const unsigned int numSamples = 100;

  //===================================================================
  // Force All Pins to AllPinsForceVal
  //===================================================================
  // Convert an IPinML to PinML.
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

  // make sure to disconnect from digital
  DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
  // connect PPMU to DUT
  VIDIAG.ConnectDCV(pins, VI_TO_DUT, VI_MODE_LOCAL);

  // Force voltage with PPMU
  VIDIAG.ForceDCV(pins,
           VI_FORCE_V,
           AllPinsForceVal,
           MAX_VFORCE_RANGE,
           MAX_ICLAMP,
           MIN_ICLAMP);

  // Initializing the measurement must me done before setting range.
  VI.InitializeMeasure(pins);

  FloatM1D iMeasRange(VI.GetMeasureIRange(pins));
  // set current measure range to 40mA for better accuracy on voltage measure
  VI.SetMeasureIRange(pins, MAX_IRANGE);

// connect tight loop  (set FB bit to 0 on PMU_CTL)
  connectPPMUTightLoop(iPins);

  //==================================================================
  // Force Test Pins to TestPinForceVal
  //==================================================================
  // Select the first pins from each of 7 PEs (ie: 0,12,24,36,...,72),
  // force these pins to 2V, then measure the currents. After done
  // the measurement, set these pins back to 1V. Then select the
  // next 7 pins from each of PEs (ie: 1,13,25,37,...,73), and do
  // the same measurement. Repeat above steps till the last
  // pins are selected (ie: 11,23,35,47,...,83)
  for (int pinIdxPerPe=0; pinIdxPerPe<MPT_MAX_PINS_PER_PE; pinIdxPerPe++)
  {
    // filter the pins with group of 12 (ie: 0,12,24,36,..)
    PinGroupFilter filtPerPe(iPins, 12, pinIdxPerPe);
    utl_IPinML testPins_iPinML(filtPerPe.PinMLGroup());
    if (testPins_iPinML.GetNumPins() <= 0)
      continue;
    // Convert an IPinML to PinML.
    PinML testPins_PinML = UTL_GetPinMLFromPgid(testPins_iPinML.GetPgid());

    FloatM1D noPollingResults; // no pulling voltage (2 V or 0 V) on test pin
    FloatM1D withPollingResults; // with pulling voltage (2 V or 0 V) on test pin
    UTL::FloatM simVal = AllPinsForceVal;

    TIME.Wait(0.5e-3);
    // Measure voltage with PPMU
    VI.StartMeasure(testPins_PinML,       //PinML
		    VI_MEASURE_V,
		    VI_MEASURE_AVERAGE,
		    MAX_VFORCE_RANGE,     //voltage force range
		    numSamples,           //number of samples averaged
		    0.5);                 //delay


    VI.ReadMeasureAverage(testPins_PinML, noPollingResults, simVal);

    // Check measurements

    std::map <int, std::map<int, double> > MVMapMeas_VB; 
    // initialize the maps
    for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr)
      {
        int    slot   = (*pinItr).GetBoardSlot();
        int    chNum  = (*pinItr).GetBoardChannel();
        
        int chNumMod12 = (chNum/12) *12; //0,12,14...
        MVMapMeas_VB[slot][chNumMod12]=0.0; 
        
      }

 ///////////////////////////////////////////////////////////////////////////////////////////////////

    // Force the test pins
    VIDIAG.ForceDCV(testPins_PinML,
             VI_FORCE_V,
             TestPinForceVal,
             MAX_VFORCE_RANGE,
             MAX_ICLAMP,
             MIN_ICLAMP);

    TIME.Wait(0.5e-3);
    // Measure voltage with PPMU
    VI.StartMeasure(testPins_PinML,       //PinML
                    VI_MEASURE_V,
                    VI_MEASURE_AVERAGE,
                    MAX_VFORCE_RANGE,     //voltage force range
                    numSamples,           //number of samples averaged
                    0.5);                 //delay

    VI.ReadMeasureAverage(testPins_PinML, withPollingResults, simVal);
    
    // Check measurements
    exptVal = AllPinsForceVal;
    snprintf(dlogMsg, sizeof(dlogMsg), "VA (%0.2fV) ", TestPinForceVal);
    //status &= PogoResistance.CheckMeasures(testNum + 50, testPins_iPinML, dlogMsg, exptVal,
    //                                  withPollingResults, resolutionV, U_V);
    
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter valueItr(withPollingResults, pinItr);
    string strMsg (dlogMsg);
    for (pinItr = testPins_iPinML.Begin(); !pinItr.End(); ++pinItr)
      {
        int    slot   = (*pinItr).GetBoardSlot();
        int    chNum  = (*pinItr).GetBoardChannel();
        
        double measVal = isSim() ? exptVal : *valueItr;
        
        double loExptVal = exptVal * (1 - resolutionV);
        double hiExptVal = exptVal * (1 + resolutionV);
        
        if ((verbose & 0x2)==0x2)
          snprintf(dlogExtraMsg, sizeof(dlogExtraMsg), "S_%2d Ch_%2d ",slot, chNum);
        else
          *dlogExtraMsg = '\0';
        
        string chName (dlogExtraMsg);
        status &=GenericDlog::DLog(testNum + 50, strMsg, measVal, loExptVal, hiExptVal,
                                   U_V, chName, slot, chNum);
      }   
    
    measVBOthers(iPins, pinIdxPerPe, AllPinsForceVal, MVMapMeas_VB, verbose);

    //////////////////////////////////////MI for 11 channels/////////////////////////////
    {
        FloatM1D withPollingResultsMi; // with pulling voltage (2 V or 0 V) on test pin
        UTL::FloatM simVal = AllPinsForceVal;
        
        TIME.Wait(0.5e-3);
        // Measure Current with PPMU
        
        VI.SetMeasureSamples(testPins_PinML, numSamples); 
        // 		  MicroSecDelay(1e3);
        VI.MeasureIAverage(testPins_PinML, //PinML
                           withPollingResultsMi,
                           simVal //simulated_value
                           );
        
        // Check measurements
        exptVal = 0.0;
        //snprintf(dlogMsg, sizeof(dlogMsg), "FV_MI I_AB (%0.2fV) ", AllPinsForceVal);
        snprintf(dlogMsg, sizeof(dlogMsg), "FV_MI I_AB ");
        // status &= PogoResistance.CheckMeasures(340, testPins_iPinML, dlogMsg, exptVal,
        //                                  withPollingResultsMi, _Mi_loLim, _Mi_hiLim, U_MA);

        char dlogMsgOverCurrent[128];
        char dlogMsgNegRes[128];

        sprintf(dlogMsgOverCurrent, " Current measurement exceeds %g A ", _Mi_hiLim);
        sprintf(dlogMsgNegRes, " Negative Resistance ");

        utl_IPinMLIter pinItr;
        utl_IRFloatM1DIter valueItrMI(withPollingResultsMi, pinItr);
        utl_IRFloatM1DIter valueItrVA(withPollingResults, pinItr);
        for (pinItr = testPins_iPinML.Begin(); !pinItr.End(); ++pinItr)
          {
            int    slot   = (*pinItr).GetBoardSlot();
            int    chNum  = (*pinItr).GetBoardChannel();
            
            double measValVA = isSim() ? exptVal : *valueItrVA;
            double measValMI = isSim() ? exptVal : *valueItrMI;
            int chNumMod12 = (chNum/12) *12; //0,12,14...

            double AvgVB = MVMapMeas_VB[slot][chNumMod12] / 11.0; // average
            
            double Resistance = (measValVA - AvgVB) / measValMI;
            if ((verbose & 0x2)==0x2)
              snprintf(dlogExtraMsg, sizeof(dlogExtraMsg), "S_%2d Ch_%2d ",slot, chNum);
            else
              *dlogExtraMsg = '\0';

            string chName (dlogExtraMsg);
            string dlogStr(dlogMsg);
            
            GenericDlog::DLog(340, dlogStr, measValMI, _Mi_loLim, TR_NO_FLOAT,
                              U_MA, chName, slot, chNum); //MI

            if (measValMI > _Mi_hiLim) {
              GenericDlog::DLogFailMessage(slot, chNum, 340, dlogMsg, dlogMsgOverCurrent);
            }
            
            snprintf(dlogMsgRes, sizeof(dlogMsgRes), "Resistance ");
            if ((verbose & 0x1)==0x1)
              std::cout << "  measValVA="<<measValVA<< " AvgVB ="<<AvgVB<< " measValMI ="<<measValMI<<endl;
            
            
            string dlogStrRes(dlogMsgRes);
            
            GenericDlog::DLog(testNum, dlogStrRes, Resistance, TR_NO_FLOAT, _Res_hiLim,
                              U_Ohms, chName, slot, chNum);

            if (Resistance < 0.0) {
              GenericDlog::DLogFailMessage(slot, chNum, testNum, dlogMsgRes, dlogMsgNegRes);
            }
          }
    }
    

   // Force the test pins back to low voltage
    VIDIAG.ForceDCV(pins,
             VI_FORCE_V,
             AllPinsForceVal,
             MAX_VFORCE_RANGE,
             MAX_ICLAMP,
             MIN_ICLAMP);

  }

  //=========================================================
  // Clean up
  //=========================================================
  VIDIAG.ForceDCV(pins,
           VI_FORCE_V,
           AllPinsForceVal,
           MAX_VFORCE_RANGE,
           MAX_ICLAMP,
           MIN_ICLAMP);

  // restore the current measure range
  VI.SetMeasureIRange(pins, iMeasRange);

  // disconnect pins from DUT
  VIDIAG.DisconnectDCV(pins);

  return status;
}

//*************************************************************************
// MPT_PogoResistance::Execute()
//*************************************************************************
LTXC::DCVAPI::DiagStatus MPT_PogoResistance::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    double vForceAllPins=0.0;
    double vForceTestPin=0.0;

    GenericDlog::useRegistry(MPT_vrf_Registry);
    GenericDlog::DLogTestTitle("PogoResistance");

    //=====================================================
    // Init and Setup
    //=====================================================
    GetParams();

    //load real cal
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

   for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
       Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
       LTXC::MP1::MP1BoardCalData *calData = 0;
       calData = &MP1::MP1BoardCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::READONLY_CAL, true);
       calData->writeDataToHw(hwc);  //cal data written to HW
   }

    // Check Finger board
    status &= CheckFingerBoard(iPins);
    if (!status) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

 
    DiagSupportLib::GetTaskLimits("Shift_HI_Limits", _shift_HI_exp, _shift_HI_loLim, _shift_HI_hiLim, 0, 0, 0);
    DiagSupportLib::GetTaskLimits("Mi_Limits", _Mi_exp, _Mi_loLim, _Mi_hiLim, 0, 0, 0);
    DiagSupportLib::GetTaskLimits("Res_Limits", _Res_exp, _Res_loLim, _Res_hiLim, 0, 0, 0);
    DiagSupportLib::GetCharParameter("StartLvl",_StartLvl);
    DiagSupportLib::GetCharParameter("DeltaLvl",_DeltaLvl);

    status &= RunPogoResistanceUsingViDriver(iPins,
                                        vForceAllPins=_StartLvl,
                                        vForceTestPin=_StartLvl+_DeltaLvl,
                                        _shift_HI_exp,
                                        _shift_HI_loLim,
                                        _shift_HI_hiLim,
                                        0,
                                        verbose);

    if (!status) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

