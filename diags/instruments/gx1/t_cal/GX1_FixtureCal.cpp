/*************************************************************************\
* (c) Copyright 2014, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : GX1_FixtureCal.cpp
// Purpose: GX1 Fixture Calibration with no-loadBoard
// History: 12/08/2014 Adel Sawaya  Rev. 1.0  Created
//
//
//- High Bias mode
//- VIL 1V VIL 1.8V (middle of swing region)
//- VOL 1.2V, VOH 1.6V ( 75% point, VOL is not actually used)
//- Pattern,  Alternating 1s and 0's  all pins.
//- Period 200ns ( long enough for good settling and for any reflections to die down)
//- Drive Edge at 10ns (needs to be offset from 0 so that the reference search won't fail)
//- Compare on High only on the 11th high pulse (21st vector) through the 110th high pulse (220th vector) nominally at 50ns, but we will search this from 0ns to 30ns 
//( or 2x times the max allowable load board electrical trace length plus 10ns)
//SEARCH:
// For each pin in the pinlist,  search the compare edge time from 0ns to 30ns, search for the 50 fail count  point using the typical generic search type procedure
//Sequence.
//1. Determine the pinlist to test (note: only "open" pins can be TDR'ed with this program, shorted or 50 ohm terminated pins can not be TDR'ed)
//2. Measure the "reference"  trace delay to the open contacts using the search above (up to 192 results per board, depending on the pin list )
//- Nominal result should be 10ns, (maybe use +/- 2ns limit on Alpha,  +/- 500ps on Beta)
//3. Calculate and datalog  each load pins trace length eg. ( "reference")/2 
//- Nominal result is 0ns to 10ns (assuming that 10ns is the max allowable loadboard path length)
//- Negative Limit -2ns for Alpha,  -150ps for Beta
//- Positive Limit +12ns for Alpha,  +10.150ns for Beta
//
// The the TDR will be half of measured minus expected. ie: TDR= (measVal - expect)/2.
// When there is no trace on the pogo (in this case will have no loadBoard), then measVal will be equal to expect and the TDR will be close to 0nS.
//////////////////////////////////////////////////////////////////////////

#include "GX1_FixtureCal.h"   // class definition (must be first #include)
#include "utl_PinML.h"       // creation of a singleton IPinMLs.
#include "UnisonDlog.h"       // for UnisonDlog::  the latest logging interface in /vobs/diags 
            // See also genericDlog.h for DCV::GenericDlog; complete description of its ancestor
#include "GX1_TCal_TestID_Registry.h"   // for GX1_TCal_Registry
#include "UDSDiagSupport.h"      // for DiagSupportLib::GetTaskParameter
            // and DiagSupportLib::GetTaskLimits
#include "GX1_TCal_Support.h"     // GX1 TCal support library
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
            // for Stinger diagnostic pattern loader API
            // for Core::Resource
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"  // GX1 Cal File Handler, aka Instrument CalData Facility
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "../common/GX1_DiagUtil.h"

#include "dcvFindLib.h"
#include <iostream>
#include <cmath> // for rint
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

using namespace LTXC;
using namespace DCV;		// for DLOG
using namespace DCVAPI;	
using namespace UTL; // for PinML
using namespace PHX_GX1; 
using namespace GX1; 
//------------------------------------------------------------------------
// private namespace support functions/variables
//------------------------------------------------------------------------
namespace {  // START of namespace for private variables 

  bool FixCal_DEBUG(true);	// Enables verbose mode
	int FixCal_VERBOSE(1);
	
  bool FixCal_isCAL(true);	// Enables cal mode

  bool debugPrint(int lvl){
    if (FixCal_DEBUG){
      if (lvl >= FixCal_VERBOSE)
        return true;
    }
    return false;
  }


  // The StgPat runs at 400 MHz on a master clock of 50 MHz and has a period of 2.5 ns
#define STG_PAT_PERIOD	(double) ( 1.0 / 400.0e6 )
  // There are 256 fine steps == 2 to the 8th power
#define N_FINE_STEPS 	(int) (1 << 8)
  // Each has a value of 9.7656250 psecs
#define STB_LSB 		(double) (STG_PAT_PERIOD / N_FINE_STEPS)
#define DRIVE_EXPECTED 		(double) (10e-9)
#define SAMPLE_COUNT 		(int) (100)
#define MASK_NOISE_PCT 		(int) (5) 

  // setResource has been set prior to this call.
  void SetupStep(Core::Register &reg, int strbValInLSB,  const Core::Resource &rsrc ){
    // Set the marker delay for the strobe markers on the current channel.
    using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.
    
    bool status=true;

    // We are using only one time set, the zero-th one.
    // So,assume TSA == TG_LTSA == 0, via the DPPL.
    //		TG_LTSA is indexed by TG_LTSA_P, which we assume is 0 via the DPL
    // TG_STB contains the expect markers (aka STrobe TimingGenerators). 
    // 		It is a that contains 64 markers per channel and is indexed by TG_TIMESET_P.
    // TG_TIMESET_P *must* be zeroed before writing because it may very well be non-zero due
    // to the previous write!
    reg.write(STG::TG_TIMESET_P, STG::TG_TIMESET_P_ADR_WE);
    
    // Now set the vector of ints to TG_STB with RegWrite;  
    reg.write(STG::TG_STB, strbValInLSB);

  // make sure that the Level and PE is not busy before reading the FailCount.
    Core::HwStatus::ItemPtr reset(rsrc.getRegisterBus().getStatusItem("LEVEL_BUSY").get());
    Core::HwStatus::TagPtr resetTag(reg.getTag(50));

    if (!LTXC::Core::TesterBusIf().isSimMode())
      resetTag->append(Core::HwStatus::Event(reset, Core::HwStatus::IsClear), 10000);
    reg.waitForTag(resetTag);
    
    if (reset->isSet()){
      reg.setResource(rsrc);
      int chNum   = rsrc.getInstrRelativeId();
      int stat = reg.read(STG::STATUS);
      int statVgen = reg.read(STG::VGEN_CSR);
      cout << " *** LEVEL_BUSY is not clear in status Poller STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
      cout << " Chan="<<chNum<< " STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
      status=false;
    }

    if (status == false){
      GenericDlog::DLogFailMessage(rsrc.getSlotId(), rsrc.getInstrRelativeId(), 50, "Failed in SetupStep.  ", " ");
    }
  }
  
  // setResource has been set prior to this call.
  // GetSampleCounts() reads the per-pin fail counters "samplesPerExec" times,
  void GetSampleCounts(Core::Register &reg, int &passCounts, const Core::Resource &rsrc )
  {
    bool status=true;

    using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.
    int stat = reg.read(STG::STATUS);
    int statVgen = reg.read(STG::VGEN_CSR);

   // make sure that the Pattern is not busy before reading the FailCount.
    Core::HwStatus::ItemPtr patBusy(rsrc.getRegisterBus().getStatusItem("PAT_BUSY").get());
    Core::HwStatus::TagPtr patTag(reg.getTag(10));
    if (!LTXC::Core::TesterBusIf().isSimMode())
      patTag->append(Core::HwStatus::Event(patBusy, Core::HwStatus::IsClear), 10000);
    reg.waitForTag(patTag);

    if (patBusy->isSet()){
      stat = reg.read(STG::STATUS);
      statVgen = reg.read(STG::VGEN_CSR);
      cout << " patBusy Status Poller is Busy STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
      status=false;
    }

    Core::HwStatus::ItemPtr patRunEn(rsrc.getRegisterBus().getStatusItem("PAT_RUN_EN").get());
    Core::HwStatus::TagPtr patTagDone(reg.getTag(10));
    if (!LTXC::Core::TesterBusIf().isSimMode())
      patTagDone->append(Core::HwStatus::Event(patRunEn, Core::HwStatus::IsClear), 10000);
    reg.waitForTag(patTagDone);

    if (patRunEn->isSet()){
      stat = reg.read(STG::STATUS);
      statVgen = reg.read(STG::VGEN_CSR);
      cout << " patRunEn Status Poller is not clear STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
      status=false;
    }

    Core::HwStatus::ItemPtr burstErr(reg.getStatusItem("BURST_ERR"));
    if (burstErr->isSet()) {
      stat = reg.read(STG::STATUS);
      statVgen = reg.read(STG::VGEN_CSR);
      cout << " BURST_ERR Status Poller is not clear STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
      status=false;
    }

    // failCounts..- per-pin fail counter values
    passCounts = reg.read(STG::PFC_FAIL_CNTA );
    // Reject the low duty cycle generated by 625khz noise bursts.
    if ( passCounts<= (SAMPLE_COUNT * (0.01 * MASK_NOISE_PCT))) //if the count is 5% or less then set to 0
      passCounts = 0;
    else if (passCounts >= (SAMPLE_COUNT * (1-(0.01 * MASK_NOISE_PCT )))) //if the count is 95% or more then set to max
      passCounts = SAMPLE_COUNT;   

    if (status == false)
      GenericDlog::DLogFailMessage(rsrc.getSlotId(), rsrc.getInstrRelativeId(), 50, "Failed in GetSampleCounts.  ", " ");

  }

  // do binary search then backup and do linear search.
  void locateEdge(Core::HWContext &hwc, Core::Register &reg, double &measVal, int slot, int chNum)
  {
    GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
    double low_end = 1e-9, high_end=40e-9; 
    int detectorState (0), increment(0), passCounts(0);
    int startSearch (0), stopSearch (0), history[100], searchStep (0);
    int latestOne (0), earliestZero (0), linearMidpoint (0);
    double midpoint = 0.0;


    double vernierLsb = STB_LSB * 1.0e12; // in picoSec
    int approximation = (int)(low_end * 1e12);
    // start is the midpoint of search window, expressed in psec
    int start = std::rint((high_end - low_end) * 500e9);
    int center = approximation + start;
    
		reg.setResource(hwc.getResource());

    // Binary search:  Perform successive approximation to find rising edge position 
    for(increment = start; increment > vernierLsb; increment /= 2) {
      
      // Set start edge time
      int positionInLSB = int (((approximation + increment) * 1.0e-12) / STB_LSB);
      SetupStep(reg, positionInLSB, hwc.getResource());
      
      if (!LTXC::Core::TesterBusIf().isSimMode()) 
        GX1DiagPatternLoader::instance()->start("EH00", hwc, 0.025, true/*isSendTrigger*/, true/*disableUnregisterEvent*/);
      
      // Test if edge is early or late relative to drive pin
       
      //The compare detector is read back via STG::PFC_FAIL_CNTA
      passCounts=0;

      reg.setResource(hwc.getResource());
      GetSampleCounts(reg, passCounts, hwc.getResource());
      detectorState=passCounts;
      
      if(debugPrint(1)){
        // std::cout<<"Binary Search: detectorState = "<<detectorState<<" approximation = "<<approximation
        //   <<" increment = "<<increment<<" start = "<<start
        //    <<" high_end = "<<high_end<<" low_end = "<<low_end<<" vernierLsb = "<<vernierLsb
        //    <<" offset = "<<approximation + increment<<endl;
        std::cout <<"Binary Search: detectorState "<<detectorState<<" at edge time " << (approximation + increment)<<" stbHWVal = "<<positionInLSB <<std::endl;
      }
            
      // If > 50% of samples were high include increment in approximation       
      if(detectorState > (SAMPLE_COUNT / 2)) { 
        approximation += increment;
      }
    }
    if(debugPrint(1)){
      std::cout <<"Binary Search result (pSec) = "<< (approximation + increment) <<std::endl;
    }

    //
    // Perform linear search to find rising edge position 
    //
    int lengthOfLinearSearch (26);
    startSearch = approximation - (int)((lengthOfLinearSearch/2) * (vernierLsb));
    stopSearch = approximation + (int)(((lengthOfLinearSearch/2)+1) * (vernierLsb));
    searchStep = 0;    
    
    // Begin linear search
    for(double position = startSearch; position < stopSearch; position += (vernierLsb)) {
      history[searchStep] = 0;
      
      // Set start edge time
      int positionInLSB = rint ((position * 1.0e-12) / STB_LSB);
      SetupStep(reg, positionInLSB, hwc.getResource());

      if (!LTXC::Core::TesterBusIf().isSimMode()) 
        GX1DiagPatternLoader::instance()->start("EH00", hwc, 0.025, true/*isSendTrigger*/, true/*disableUnregisterEvent*/);
           
      //The compare detector is read back via STG::PFC_FAIL_CNTA
      passCounts=0;

      reg.setResource(hwc.getResource());
      GetSampleCounts(reg, passCounts, hwc.getResource());
      history[searchStep]=passCounts;
      
      if(debugPrint(1))
        std::cout<<"In Linear Search. detectorState = "<<history[searchStep]<<" startSearch = "<<startSearch<<" stopSearch = "
                 <<stopSearch<<" searchStep = "<<searchStep<<" position = "<<position<<" stbHWVal = "<<positionInLSB<<std::endl;
      
      searchStep++;
    }

     // Find latest position where every sample was one
      for(latestOne = 0; latestOne < searchStep; latestOne++) {
        if(history[latestOne] != SAMPLE_COUNT) {
          break;
        }
      }
      latestOne -= 1;
      if(FixCal_isCAL)
        DCV::GenericDlog::DLog(10, "Latest All One", latestOne, 
                             -0.5, searchStep-1.5, U_NULL, "", slot, chNum);

      // Find earliest position where every sample was zero
      for(earliestZero = searchStep - 1; earliestZero >= 0; earliestZero--) {
        if(history[earliestZero] != 0) {
          break;
        }
      }
      earliestZero += 1;
      if(FixCal_isCAL)
        DCV::GenericDlog::DLog(20, "Earliest All Zero", earliestZero,
                             0.5, searchStep-0.5, U_NULL, "", slot, chNum);

      double foundCenterAdj(0.0);
      // finds the index that correspond to the count that is close to 50%
      gx1SuppRef.FindClosestTo50pct(  history,  searchStep, SAMPLE_COUNT,  foundCenterAdj, debugPrint(2));
      
      linearMidpoint= (foundCenterAdj * vernierLsb) + startSearch;
      measVal= (((linearMidpoint * 1e-12)- DRIVE_EXPECTED))/2.0; // TDR divide by 2 to get the real trace length
 
      if(debugPrint(2)){
        int limit=int(high_end * 1e12);
        std::cout<<"In Linear Search. Slot="<<slot<<" channel="<<chNum<<" Latest All One = "<<latestOne<<std::endl;
        std::cout<<"In Linear Search. Slot="<<slot<<" channel="<<chNum <<" foundCenterAdj = "<<foundCenterAdj<<std::endl;
        std::cout<<"In Linear Search. Earliest All Zero = "<<earliestZero<<std::endl;
        std::cout<<"In Linear Search. midpoint= "<<midpoint<<" linearMidpoint= "<<linearMidpoint<<" linearMidpoint Centered= "<<linearMidpoint-center<<std::endl;
        std::cout<<"In Linear Search. Slot="<<slot<<" channel="<<chNum<<" measVal = "<<measVal<<std::endl;
      }
	}
  
} // END of namespace for private variables and support functions

  //////////////////////////////////////////////////////////////////////////////////
  // Do Vih and VIL Levels measurements one pin at a time.
  //Force Driver output Low.   Use MV (no PMU) to Measure actual VIL (on a per pin basis)
  //Force Driver Output High.   Use MV (no PMU) to Measure actual VIH (on a per pin basis)
  //Compute 75% points (on a per pin basis) and set VOL and VOH appropriately (on a per pin basis)
  //////////////////////////////////////////////////////////////////////////////////

bool GX1_FixtureCal::getCompareLevelAt75pct(const utl_IPinML& iPins, FloatM1D& cmpLvl, double dVih, double dVil){
 
  bool dLogPassed(true), anyFail(false);
  
  if(FixCal_isCAL)
    GenericDlog::DLogSubtitle("Measure  VIH and VIL at 1.8 and 1.0 at high Bias");
  
  PinML allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  
	double EXPECTED_LevelVIH, LO_LevelVIH, HI_LevelVIH;
	double EXPECTED_LevelVIL, LO_LevelVIL, HI_LevelVIL;
  DiagSupportLib::GetTaskLimits("LevelVIHLimit",
                                EXPECTED_LevelVIH, LO_LevelVIH, HI_LevelVIH, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LevelVILLimit",
                                EXPECTED_LevelVIL, LO_LevelVIL, HI_LevelVIL, 0.0, 0.0, 0.0);
  
	DIGITAL.SetVref(allTCalPins, 0.0);
  
  DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_HIGH);
  DIGITAL.Connect(allTCalPins, DIGITAL_DCL_TO_DUT);
  GX1DcvUtil *dcv_util		= GX1DcvUtil::getInstance();

  // Force 0.0 current
  FloatM1D forceI(iPins.GetNumPins(), 0.0);
  FloatM1D rangeI(iPins.GetNumPins(), 20.0e-6);
  VI.ForceI(allTCalPins, forceI, rangeI);
  VI.Gate(allTCalPins, VI_GATE_ON);
  
  double lvlArr[]={dVih, dVil};
  string lvlArrString[]={" VIH at 1.8v", " VIL at 1.0v"};
  int testId[]={100, 1000};
  
  DIGITAL.SetVih(allTCalPins,lvlArr[0] ); 
  DIGITAL.SetVil(allTCalPins,lvlArr[1] );

  FloatM1D pmu_measVIH(iPins.GetNumPins(), lvlArr[0]); //ViH
  FloatM1D pmu_measVIL(iPins.GetNumPins(), lvlArr[1]); //VIL
  
  for (int lvlPoint=0; lvlPoint<2; lvlPoint++){ // measure VIH and then VIL
    
    if (lvlPoint==0){
      DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_HIGH);
    }
    else{
      DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_LOW);
    }
    
    dcv_util->selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT,
                                  PpmuToAdc, DRV_ML_DGS); 
    
    // Cofirm the ADC & level are not busy (1200uS)
    int status = dcv_util->checkLevAdcBusy(iPins);
    if (status == false){
      DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 0,
                                        "ADC is busy, measurements are not trustable.", "");
    }
    LTXC::Cosmos::MicroSecDelay::wait(500);
    
    FloatS timeout(0.1);
    VI.SetTimeout(timeout);
    static const int	SCount 			= 100;
    VI.SetMeasureSamples(allTCalPins, SCount);
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    
    VI.StartMeasure(allTCalPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    
    if (lvlPoint==0)
      VI.ReadMeasureAverage(allTCalPins, pmu_measVIH, lvlArr[lvlPoint]);
    else 
      VI.ReadMeasureAverage(allTCalPins, pmu_measVIL, lvlArr[lvlPoint]);
    
    
    double EXPECTED_Limit = (lvlPoint==0) ? EXPECTED_LevelVIH : EXPECTED_LevelVIL;
    double HI_Limit = (lvlPoint==0) ? HI_LevelVIH : HI_LevelVIL;
    double LO_Limit = (lvlPoint==0) ? LO_LevelVIH : LO_LevelVIL;
    int vec_index = 0;
    for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter, ++vec_index){
      int			slot = pinIter->GetBoardSlot();
      int			chan = pinIter->GetBoardChannel();
      double measVal=(lvlPoint==0) ? pmu_measVIH[SITE_1][vec_index] : pmu_measVIL[SITE_1][vec_index];
      
      if(FixCal_isCAL)
        dLogPassed = GenericDlog::DLog(testId[lvlPoint], slot, chan, 
                        measVal,
                        EXPECTED_Limit ,LO_Limit, HI_Limit, 
                        DCV::DLOG_SCALE_AUTO,
                        DCV::DLOG_UNIT_VOLT, lvlArrString[lvlPoint].c_str());
      
      if (!dLogPassed)
        anyFail=true;
    }
  }

  // Deselect ADC measure target
  dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, NO_CONNECTION,
                                DriverToAdc, NO_CONNECTION);

  cmpLvl = ((pmu_measVIH -pmu_measVIL) *0.75) + pmu_measVIL; //75% of vil to VIH
  
  return anyFail;
}

LTXC::DCVAPI::DiagStatus GX1_FixtureCal::Execute(const utl_IPinML& iPins)
{
  GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
  DiagSupportLib::GetCharParameter("Verbose", FixCal_VERBOSE);
  DiagSupportLib::GetCharParameter("isCal",FixCal_isCAL);
  DiagSupportLib::GetCharParameter("Debug",FixCal_DEBUG);
  
  if (FixCal_DEBUG == false) { FixCal_VERBOSE = 0; }  // Shut off any verbosity if DEBUG is disabled.
  
  bool dLogPassed(true), anyFail(false);
  // true == PASS;  false == FAIL; accumulate this with &=
  // results of limit checking when logging.
  
  UnisonDlog::useRegistry(GX1_TCal_Registry);
  if(FixCal_isCAL){
       UnisonDlog::DLogTestTitle("TCal: Fixture Cal"); 
       // Must be the same as the Description in the registry. 
  }
  else {
       UnisonDlog::DLogTestTitle("TDR Measure"); 
       // Must be the same as the Description in the registry.   
  }
   
  PinML allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());  
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  // Get the resources for the PinML.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
  Core::HWContext::ResourcePusher myPush(hwc, rsrc);
  Core::Register &reg(hwc.getRegister());   

  using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.
  int mode=1;
  gx1SuppRef.updateCal(iPins, mode); // make sure to load the Hi-speed cal table. The setup needs to be the same as the runtime FixtureCal
  DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HIVOLTAGE");
  DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");
  // set the power mode to high Bias.
  //  Change the Spear PWRCTL BIAS field from 0b01 to 0b11 ( leave SLEW field at 0b11) on all the pins 
  gx1SuppRef.setSuperSpeedMode(iPins);

  double dVih = 1.8, dVil = 1.0; 
  double dVoh = 1.6, dVol = 1.2;
  DIGITAL.SetVih(allTCalPins, dVih);
  DIGITAL.SetVil(allTCalPins, dVil);
  DIGITAL.SetVref(allTCalPins, 0.0);

  FloatM1D cmpLvl(  iPins.GetNumPins(), 1.6);

  anyFail = getCompareLevelAt75pct(iPins, cmpLvl, dVih, dVil);

  //////////////////////////////////////////////////////////////////////////////////
  //Do the setup for the TDR measurements
  //////////////////////////////////////////////////////////////////////////////////
  GenericDlog::DLogSubtitle("Do TDR measurements");
   
  DIGITAL.SetVoh(allTCalPins, cmpLvl); // set the 75% comparator
  DIGITAL.SetVol(allTCalPins, dVol);
  
  // Set the pin drivers so that the I/O is under pattern control.
  DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_LOW); 
  DIGITAL.SetDriveState(allTCalPins, DIGITAL_DRV_STATE_LOW); 
  DIGITAL.SetLoadMode(allTCalPins, DIGITAL_LD_MODE_VTT);
  
  DIGITAL.Connect(allTCalPins, DIGITAL_DCL_TO_DUT); 

 
  GXModesCache *calCache(GXModesCache::instance());
  // Load default Drive and Compare Cal to HW. Same default calibration will be loaded in the user Fixture Cal.
  calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_DRV, true);
  calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_STB, true);
  
  // Get the test limits from the .xml file.
  
	double EXPECTED_FixtureCal, LO_FixtureCal, HI_FixtureCal;
	double EXPECTED_Delta, LO_Delta, HI_Delta;
  DiagSupportLib::GetTaskLimits("FixtureCalLimit",
                                             EXPECTED_FixtureCal, LO_FixtureCal, HI_FixtureCal, 0.0, 0.0, 0.0);
  if(!FixCal_isCAL){					     
       DiagSupportLib::GetTaskLimits("DeltaLimit",
                                             EXPECTED_Delta, LO_Delta, HI_Delta, 0.0, 0.0, 0.0);
  }
  //////////////////////////////////////////////////////////////////////////////////
  //LOAD the pattern(s) on all the GX1 boards.
  //////////////////////////////////////////////////////////////////////////////////
  std::string fileName = GetPatternFilePath("gx1","GX1_FixtureCalPattern.xml");
  GX1DiagPatternLoader *loader(GX1DiagPatternLoader::instance());
 
  //Making sure that any pattern is stopped *and* unloaded..." << std::endl;
  loader->stop(hwc);
  loader->unloadPatterns(hwc);
  
  loader->load(fileName.c_str(), hwc); // load per instrument
    
  // MAIN ROUTINE
  
  //////////////////////////////////////////////////////////////////////////////////
  // Do TDR measurements one pin at a time.
  //////////////////////////////////////////////////////////////////////////////////
  int vec_index=0;
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    int slot    = slotItr.getSlotId();
    // Get the cal data ready for the current slot
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    GX1BoardCalData &calData(GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
    for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr, ++vec_index){

      int chNum   = rItr.getInstrRelativeId();
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      double measVal=0.0;
      double delta=0.0; //Difference between TDR Cal Data without TopHat and measured value with TopHat.
      double caldata=0.0;
      //std::ostringstream logMsg;

      utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
      int resTable=pinRec.GetResource();
      UTL::PinML const &pinML=UTL_GetPinMLFromResources(&resTable, 1);  

      //Trun on this pin 
      DIGITAL.SetDriveMode(pinML, DIGITAL_DRV_MODE_PATTERN); 
      // in the Cmd line
      //setenv SIM_TRACE_FILE dumpThing
      //setenv SIM_TRACE_ENABLE "0,Process=utlrt"
      //
      //Core::TesterBusIf().enableLog();
      locateEdge(hwc, reg, measVal, slot, chNum);
      
      if(!FixCal_isCAL){
           caldata = calData.timing.fixtureCal.tdr.getElement()[chNum].getD(Core::InstrCal::COEFF_C0);
           delta = measVal - caldata;
      }
      
      //Core::TesterBusIf().disableLog();      
      if (LTXC::Core::TesterBusIf().isSimMode()) 
        measVal= EXPECTED_FixtureCal+(0.121e-12 * (chNum%32));
      
      std::ostringstream logMsg, logMsg2;
      double lvlVal=cmpLvl[SITE_1][vec_index];
      logMsg << "Fixture Cal meas (already divided by 2. Includes RTD).";
      if(debugPrint(1))
        logMsg << " CmpH @75%= "<< lvlVal;
       

      dLogPassed = GenericDlog::DLog(
                                     10000, slot, chNum, measVal,
                                     EXPECTED_FixtureCal, LO_FixtureCal, HI_FixtureCal, 
                                     DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                     logMsg.str().c_str());
				     
      if(!FixCal_isCAL){
           logMsg2 << "Delta (TopHat Measured - Cal Data Measured (No TopHat)).";
           GenericDlog::DLog(
                              15000, slot, chNum, delta,
                              EXPECTED_Delta, LO_Delta, HI_Delta, 
                              DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                              logMsg2.str().c_str());
      }

      DIGITAL.SetDriveMode(pinML, DIGITAL_DRV_MODE_LOW); //turnoff the pins. Keeps the Dut from noise
      if(dLogPassed ){
        if(FixCal_isCAL){
          calData.timing.fixtureCal.tdr.accessElement()[chNum].setD(measVal, Core::InstrCal::COEFF_C0);
          calData.timing.fixtureCal.lvl.accessElement()[chNum].setD(lvlVal, Core::InstrCal::COEFF_C0);
	}
      }
      else 
        anyFail=true;
    }
  }
  
  if (anyFail==false){
    return DIAGSTATUS_PASS;
  } else {
    return DIAGSTATUS_FAIL;
  }
}

void GX1_FixtureCal::TaskCleanup(const utl_IPinML& iPins){

  PinML allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());  
 //Restore the PWR mode. toggle the driver so that it really updates and not just use saved caches.
  DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HIVOLTAGE");
  DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");

  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  // Get the resources for the PinML.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
  Core::HWContext::ResourcePusher myPush(hwc, rsrc);

  GXModesCache *calCache(GXModesCache::instance());
  calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false); //restore Cal
  GX1DiagPatternLoader::instance()->stop(hwc);// Unregister Events
}

