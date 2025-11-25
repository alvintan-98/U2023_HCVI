/*************************************************************************\
* (c) Copyright 2015, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : GX1_IncidentEdge_DriveAlign.cpp
// Purpose: GX1 IncidentEdge DriveAlign with no-loadBoard
// History: 06/03/2015 Adel Sawaya  Rev. 1.0  Created
//
//

//////////////////////////////////////////////////////////////////////////

#include "GX1_IncidentEdge_DriveAlign.h"   // class definition (must be first #include)
#include "utl_PinML.h"       // creation of a singleton IPinMLs.
#include "libdiags/DcvUtils/DcvUtils.h"   // RegWrite(), RegRead(), RegWriteVector()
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
#include "DcvDlogControl.h"                     // for DcvDlogControl
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "../common/GX1_DiagUtil.h"
#include "dcvFindLib.h"
#include <iostream>
#include <cmath> // for rint

#include "dev/UTLPropertyManager.h"                             // for UTL_PROPERTY_MANAGER

#include <string>     // std::string, std::to_string
#include <boost/lexical_cast.hpp>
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

  bool IncEdge_DEBUG(true);	// Enables verbose mode
	int IncEdge_VERBOSE(1);	

  bool debugPrint(int lvl){
    if (IncEdge_DEBUG){
      if (lvl >= IncEdge_VERBOSE)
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
#define PAT_PERIOD 		(double) (100e-9)
#define DRIVE_EXPECTED 		(double) (20e-9)

#define SAMPLE_COUNT 		(int) (100)
#define MASK_NOISE_PCT 		(int) (5) 

	enum DRV_MODE { DH=0, DL, DH2,DL2, DL_VTT,VTT_DL,DH_VTT,VTT_DH, nDrvModes }; // Normal, Clock Mode, Terminated, Tristated
  bool    skipDriveMode[]={ false, false, false, false,   false,   false ,     false,    false }; // hi-speed lo swing
  // bool    skipDriveMode[]={ false, false, false,   true,   false,   true ,   true  ,    true }; // hi-speed lo swing
	string DRV_MODE_Str []= { "DH",  "DL",  "DH2", "DL2", "DL_VTT", "VTT_DL", "DH_VTT", "VTT_DH"}; // superSpeed Hi swing

  enum PWR_MODE { SS=0, HS, HV, nPwrModes };			// SuperSpeed,  Hi-Speed, Hi-Voltage
  bool skipPwrMode[]={ false, false, false}; // SuperSpeed,  Hi-Speed, Hi-Voltage
  string PWR_MODE_Str[]={"Super-Speed","High-Speed","High-Voltage"};

	enum POINT { hiV=0, loV, nPoints};	// this is the swing
  bool skipPoint[]={ false, false}; // hi-speed lo swing
  string POINT_Str[]={ "hiV", "loV"};
  double POINT_Dbl[]={ 3.0, 1.5};
  double POINT_DblSS[]={ 3.0, 1.5};

	enum POLARITY {RISE = 0, FALL, nPolarities};		// The polarities of the edge: rising and falling

	DRV_MODE     theDrvMode;        // there are 8 edge drive modes
	PWR_MODE     thePwrMode;        // SS, HS, HV
	POINT        thePoint;        //there are 2 swings
	POLARITY     theEdgePolarity; // if falling reverse the passing to failing
  bool         searchSecondPeriod; // if true search in  110nS region instead of 10nS (falling edge for most modes))
  string       thePattern;
  int TestID=0;


  // setResource has been set prior to this call.
  void SetupStep(Core::Register &reg, int strbValInLSB,  const Core::Resource &rsrc  ){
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
    int tset=0;
    if ((theDrvMode == DH2) || (theDrvMode == DL2))// the clock mode uses Tset2 to strobe
      tset=2;
      
    reg.write(STG::TG_TIMESET_P, STG::TG_TIMESET_P_ADR_WE + tset);
    // Now set the vector of ints to TG_STB with RegWrite;  
    reg.write(STG::TG_STB,strbValInLSB );
  
    if ((theDrvMode == DH2) || (theDrvMode == DL2))//for TSet3 
      reg.write(STG::TG_STB, strbValInLSB);  

    // make sure that the Level and PE are not busy before reading the FailCount.
    Core::HwStatus::ItemPtr reset(rsrc.getRegisterBus().getStatusItem("LEVEL_BUSY").get());
    Core::HwStatus::TagPtr resetTag(reg.getTag(60));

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
    using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.
    //bool status=true;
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
      //status=false;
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
      //status=false;
    }
    Core::HwStatus::ItemPtr burstErr(reg.getStatusItem("BURST_ERR"));
    if (burstErr->isSet()) {
      stat = reg.read(STG::STATUS);
      statVgen = reg.read(STG::VGEN_CSR);
      cout << " BURST_ERR Status Poller is not clear STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
      //status=false;
    }

    // failCounts..- per-pin fail counter values
    passCounts = reg.read(STG::PFC_FAIL_CNTA );

    if (theEdgePolarity== FALL)
      passCounts= SAMPLE_COUNT - passCounts;

    // Reject the low duty cycle generated by 625khz noise bursts.
    if ( passCounts<= (SAMPLE_COUNT * (0.01 * MASK_NOISE_PCT))) //if the count is 5% or less then set to 0
      passCounts = 0;
    else if (passCounts >= (SAMPLE_COUNT * (1-(0.01 * MASK_NOISE_PCT )))) //if the count is 95% or more then set to max
      passCounts = SAMPLE_COUNT;      
  }
  
  // do binary search then backup and do linear search.
  void locateEdge(Core::HWContext &hwc, Core::Register &reg, double &measVal, int slot, int chNum, std::ostringstream &logMsg)
  {
    GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
    double low_end = 1e-9, high_end=30e-9; 
    int detectorState (0), increment(0), passCounts(0);
    int startSearch (0), stopSearch (0), history[100], searchStep (0);
    int latestOne (0), earliestZero (0), linearMidpoint (0);
    double midpoint = 0.0;

    if (searchSecondPeriod){
      low_end  += PAT_PERIOD;
      high_end += PAT_PERIOD; 
    } 

    double vernierLsb = STB_LSB * 1.0e12; // in picoSec
    int approximation = (int)(low_end * 1e12);
    // start is the midpoint of search window, expressed in psec
    int start = std::rint((high_end - low_end) * 500e9);
    int center = approximation + start;
    
		reg.setResource(hwc.getResource());

    // Binary search:  Perform successive approximation to find rising edge position 
    for(increment = start; increment > vernierLsb; increment /= 2) {
      
      // Set start edge time
      int positionInLSB = rint (((approximation + increment) * 1.0e-12) / STB_LSB);
      SetupStep(reg, positionInLSB, hwc.getResource());
  
      // Cosmos::CpuTickTime start_GX1DiagPatternLoader_StartPat;
      
      if (!LTXC::Core::TesterBusIf().isSimMode()) 
        //  GX1DiagPatternLoader::instance()->start(thePattern, hwc, 0.025);
        GX1DiagPatternLoader::instance()->start(thePattern, hwc, 0.025, true/*isSendTrigger*/, true/*disableUnregisterEvent*/);
      //	double deltaGX1DiagPatternLoader_StartPat(Cosmos::CpuTickTime().time(start_GX1DiagPatternLoader_StartPat));
    // 	std::cout<<" deltaGX1DiagPatternLoader  Time is: "<< Cosmos::SecondsValue(deltaGX1DiagPatternLoader_StartPat)<<std::endl;
      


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
    int lengthOfLinearSearch (10);
    bool enabledlog=false; // don't report a fail the first time. report it at the second time.
    int     numOfLoops=2; //re-try

    for (int runNum=0; runNum<numOfLoops; ++runNum){

    startSearch = approximation - (int)((lengthOfLinearSearch/2) * (vernierLsb));
    stopSearch = approximation + (int)(((lengthOfLinearSearch/2)+2) * (vernierLsb));
    searchStep = 0;    
    
    latestOne=-1; earliestZero=-1;
    // Begin linear search
    for(double position = startSearch; position < stopSearch; position += (vernierLsb)) {
      history[searchStep] = 0;
      
      // Set start edge time
      int positionInLSB = rint ((position * 1.0e-12) / STB_LSB);
      SetupStep(reg, positionInLSB, hwc.getResource());
      //   Cosmos::CpuTickTime start_GX1DiagPatternLoader_StartPat;

      if (!LTXC::Core::TesterBusIf().isSimMode()) 
        //   GX1DiagPatternLoader::instance()->start(thePattern, hwc, 0.025);
       GX1DiagPatternLoader::instance()->start(thePattern, hwc, 0.025, true/*isSendTrigger*/, true/*disableUnregisterEvent*/);

      //	double deltaGX1DiagPatternLoader_StartPat(Cosmos::CpuTickTime().time(start_GX1DiagPatternLoader_StartPat));
      // 	std::cout<<" Linear deltaGX1DiagPatternLoader  Time is: "<< Cosmos::SecondsValue(deltaGX1DiagPatternLoader_StartPat)<<std::endl;
          
      //The compare detector is read back via STG::PFC_FAIL_CNTA
      passCounts=0;

      reg.setResource(hwc.getResource());
      GetSampleCounts(reg, passCounts, hwc.getResource());
      history[searchStep]=passCounts;

      if ((passCounts < SAMPLE_COUNT) && (latestOne==-1))
        latestOne =searchStep-1;
      
      if ((passCounts == 0) && (earliestZero==-1))
         earliestZero=searchStep;
      
      if(debugPrint(1))
        std::cout<<"In Linear Search. detectorState = "<<history[searchStep]<<" startSearch = "<<startSearch<<" stopSearch = "
                 <<stopSearch<<" searchStep = "<<searchStep<<" position = "<<position<<" stbHWVal = "<<positionInLSB<<std::endl;
      
      searchStep++;
    }

    if ((latestOne<-0.5)|| (latestOne > (searchStep-1.5))){ // to reduce Datalogging.
      lengthOfLinearSearch=30;
      if (enabledlog){
        string logMsgStr="Latest All One. latestOne= "+boost::lexical_cast<std::string>(latestOne)+" " + logMsg.str();
        cout<<endl;
        GenericDlog::DLogFailMessage(slot, chNum, 10, logMsgStr.c_str(), " ");
        cout<<" startSearch = "<<startSearch<<" stopSearch = " <<stopSearch<<endl;
        for (int idx=0; idx<=(lengthOfLinearSearch+1); idx++)
          cout <<" "<<history[idx];
        cout<<endl;
      }
      enabledlog=true; // so next time it fails it will dlog the fail
    }
    else if ((earliestZero<0.5)|| (earliestZero > (searchStep-0.5))){// to reduce Datalogging
      lengthOfLinearSearch=30;
      if (enabledlog){
          string logMsgStr="Earliest All Zero. earliestZero= "+ boost::lexical_cast<std::string>(earliestZero)+" " + logMsg.str();
          cout<<endl;
          GenericDlog::DLogFailMessage(slot, chNum, 20, logMsgStr.c_str(), "");
          cout<<" startSearch = "<<startSearch<<" stopSearch = " <<stopSearch<<endl;
          for (int idx=0; idx<=(lengthOfLinearSearch+1); idx++)
            cout <<" "<<history[idx];
          cout<<endl;
        }
        enabledlog=true;// so next time it fails it will dlog the fail
      }
      else 
        ++runNum;
      
    }//for (int runNum=0; 

    double foundCenterAdj(0.0);
    // finds the index that correspond to the count that is close to 50%
    gx1SuppRef.FindClosestTo50pct(  history,  searchStep, SAMPLE_COUNT,  foundCenterAdj , debugPrint(2));
    
    linearMidpoint= (foundCenterAdj * vernierLsb) + startSearch;
    
    if (searchSecondPeriod)
      measVal= ((linearMidpoint * 1e-12)- (DRIVE_EXPECTED + PAT_PERIOD));
    else
      measVal= ((linearMidpoint * 1e-12)- DRIVE_EXPECTED);
    
    if(debugPrint(2)){
      int limit=int(high_end * 1e12);
      std::cout<<"In Linear Search. Slot="<<slot<<" channel="<<chNum <<" foundCenterAdj = "<<foundCenterAdj
                 <<"  linearMidpoint= "<<linearMidpoint<<std::endl;
      std::cout<<"In Linear Search. Slot="<<slot<<" channel="<<chNum<<" measVal = "<<measVal<<std::endl;
    }
	}

} // END of namespace for private variables and support functions


void GX1_IncidentEdge_DriveAlign::setupMode(const utl_IPinML& iPins, int mode, int pwrMode, int point, std::ostringstream &logMsg){
  GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());

  PinML allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());  

  theDrvMode= (DRV_MODE) mode;
  thePwrMode= (PWR_MODE) pwrMode;
  thePoint  = (POINT) point;
  if (thePwrMode == SS) 
    logMsg << DRV_MODE_Str[mode]<<" "<< PWR_MODE_Str[pwrMode]<<" Swing="<< POINT_DblSS[point];
  else
  logMsg << DRV_MODE_Str[mode]<<" "<< PWR_MODE_Str[pwrMode]<<" Swing="<< POINT_Dbl[point];

  TestID = (mode *10000) + (pwrMode *1000) + (point*100);
  using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.
 
  switch (thePwrMode) {
  case(SS): 
    // Load levels Cal to Super speed
    //lvlMode    = 0 : default
		//	        = 1 : High speed
		//	        = 2 : Super speed
    gx1SuppRef.updateCal(iPins, 2);
    DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");
    gx1SuppRef.setSuperSpeedMode(iPins);
    break;
  case(HS): 
    // Load levels Cal to hispeed speed
    gx1SuppRef.updateCal(iPins,  1);
    DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HIVOLTAGE");
    DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");
    break;
  case(HV): 
    DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");
    DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HIVOLTAGE");
    break;
  }
  
  double dVih = 3.0, dVil = 0.0; 
  double dVoh = 0.75, dVol = 5.1;
  double dvtt=1.5;

  if (thePwrMode == SS) {
    dVih= dvtt + (POINT_DblSS[point]/2.0);
    dVil= dvtt - (POINT_DblSS[point]/2.0);
  }
  else{
  dVih= dvtt + (POINT_Dbl[point]/2.0);
  dVil= dvtt - (POINT_Dbl[point]/2.0);
  }

  dVoh= ((dvtt - dVil)/2.0 + dVil);

  using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat registers  
  switch (theDrvMode) {
  case(DH): 
    thePattern = "Norm";
    theEdgePolarity= RISE;
    searchSecondPeriod = false;
    dVoh= dVil + ((dVih-dVil)*0.25) ; // 25% of the swing starting from DL on the rising
    DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
    break;
  case(DL): 
    thePattern = "Norm";
    theEdgePolarity= FALL;
    searchSecondPeriod = true;
    dVoh=  dVil + ((dVih-dVil)*0.75);// 75% of the swing starting from DL on the rising
    DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
    break;
  case(DH2):  
    thePattern = "Clock";
    theEdgePolarity= RISE;
    searchSecondPeriod = false;
    dVoh= dVil + ((dVih-dVil)*0.25) ; // 25% of the swing starting from DL on the rising
		DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (1 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
    break;
  case(DL2):  
    thePattern = "Clock";
    theEdgePolarity= FALL;
    searchSecondPeriod = true;
    dVoh=  dVil + ((dVih-dVil)*0.75);// 75% of the swing starting from DL on the rising
		DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (1 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
    break;
  case(DL_VTT):  
    thePattern = "VTT_DL";
    theEdgePolarity= RISE;
    searchSecondPeriod = false;
    dVoh= dVil + ((dVih-dVil)*0.25) ; // 25% of the swing starting from DL on the rising
    dvtt = dVih;
    DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
    break;
  case(VTT_DL):  
    thePattern = "VTT_DL";
    theEdgePolarity= FALL;
    searchSecondPeriod = true;
    dVoh=  dVil + ((dVih-dVil)*0.75);// 75% of the swing starting from DL on the rising
    dvtt = dVih;
    DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
    break;
  case(DH_VTT):  
    thePattern = "VTT_DH";
    theEdgePolarity= FALL;
    searchSecondPeriod = false;
    dVoh=  dVil + ((dVih-dVil)*0.75);// 75% of the swing starting from DL on the rising
    dvtt = dVil;
    DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
    break;
  case(VTT_DH):  
    thePattern = "VTT_DH";
    theEdgePolarity= RISE;
    searchSecondPeriod = true;
    dVoh= dVil + ((dVih-dVil)*0.25) ; // 25% of the swing starting from DL on the rising
    dvtt = dVil;
    DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
    break;
  }
  
  logMsg <<" voh="<<dVoh;

  DIGITAL.SetVih(allTCalPins, dVih);
  DIGITAL.SetVil(allTCalPins, dVil);
  DIGITAL.SetVref(allTCalPins, dvtt);

  // skip the variable voh for now.
  DIGITAL.SetVoh(allTCalPins, dVoh); // set the 25% comparator


  DIGITAL.SetVol(allTCalPins, dVol);

}

bool GX1_IncidentEdge_DriveAlign::doRawMeas(const utl_IPinML& iPins, std::ostringstream &logMsg, Core::HWContext &hwc, rawMeasLimitsStruct& lim){
 
  bool dLogPassed(true), anyFail(false);
  //////////////////////////////////////////////////////////////////////////////////
  // Do TDR measurements one pin at a time.
  //////////////////////////////////////////////////////////////////////////////////
  Core::Register &reg(hwc.getRegister());   

  int vec_index=0;
  for (Core::SlotRsrcIter slotItr(hwc.getResource()); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    int slot    = slotItr.getSlotId();
    // Get the cal data ready for the current slot
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    GX1BoardCalData &calData(GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
    for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr, ++vec_index){

      int chNum   = rItr.getInstrRelativeId();
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      double measVal=0.0;

      utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
      int resTable=pinRec.GetResource();
      UTL::PinML const &pinML=UTL_GetPinMLFromResources(&resTable, 1);  

      //Trun on this pin 
      DIGITAL.SetDriveMode(pinML, DIGITAL_DRV_MODE_PATTERN); 

      locateEdge(hwc, reg, measVal, slot, chNum, logMsg);
      if (LTXC::Core::TesterBusIf().isSimMode()) 
        measVal= lim.exp+(0.121e-12 * (chNum%32));
      
      dLogPassed = GenericDlog::DLog(
                                     TestID, slot, chNum, measVal,
                                     lim.exp, lim.lo, lim.hi, 
                                     DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                     logMsg.str().c_str());
      //}


      DIGITAL.SetDriveMode(pinML, DIGITAL_DRV_MODE_LOW); //turnoff the pins. Keeps the Dut from noise	
      
      //Save to cal struct if the meas passed. The cal file will have the format as: {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
      if(dLogPassed ){
        if (thePwrMode == SS){

          int element= thePoint;
          switch (theDrvMode) {
          case DH:  
	    calData.timing.incidentRawSkewSS.dh.accessElement()[chNum].setD(measVal,     element); 
	    if (thePoint ==0){
          calData.timing.incidentRawSkew.ss.accessElement()[chNum].setD(measVal,      0); 
	      calData.timing.incidentRawSkewSS.ss.accessElement()[chNum].setD(measVal,      0); 
	    }
            break;
          case DL:     calData.timing.incidentRawSkewSS.dl.accessElement()[chNum].setD(measVal,     element); 
            break;
          case DH2:    calData.timing.incidentRawSkewSS.dh2.accessElement()[chNum].setD(measVal,    element); 
            break;
          case DL2:    calData.timing.incidentRawSkewSS.dl2.accessElement()[chNum].setD(measVal,    element); 
            break;
          case DL_VTT: calData.timing.incidentRawSkewSS.dl_vtt.accessElement()[chNum].setD(measVal, element); 
            break;
          case VTT_DL: calData.timing.incidentRawSkewSS.vtt_dl.accessElement()[chNum].setD(measVal, element); 
            break;
          case DH_VTT: calData.timing.incidentRawSkewSS.dh_vtt.accessElement()[chNum].setD(measVal, element); 
            break;
          case VTT_DH: calData.timing.incidentRawSkewSS.vtt_dh.accessElement()[chNum].setD(measVal, element); 
            break;
          }
	}//if (thePwrMode == SS){
        else{
          int pwrIdx = thePwrMode-1;
          int element= 2*pwrIdx + thePoint;
          switch (theDrvMode) {
          case DH:     calData.timing.incidentRawSkew.dh.accessElement()[chNum].setD(measVal,     element); 
            break;
          case DL:     calData.timing.incidentRawSkew.dl.accessElement()[chNum].setD(measVal,     element); 
            break;
          case DH2:    calData.timing.incidentRawSkew.dh2.accessElement()[chNum].setD(measVal,    element); 
            break;
          case DL2:    calData.timing.incidentRawSkew.dl2.accessElement()[chNum].setD(measVal,    element); 
            break;
          case DL_VTT: calData.timing.incidentRawSkew.dl_vtt.accessElement()[chNum].setD(measVal, element); 
            break;
          case VTT_DL: calData.timing.incidentRawSkew.vtt_dl.accessElement()[chNum].setD(measVal, element); 
            break;
          case DH_VTT: calData.timing.incidentRawSkew.dh_vtt.accessElement()[chNum].setD(measVal, element); 
            break;
          case VTT_DH: calData.timing.incidentRawSkew.vtt_dh.accessElement()[chNum].setD(measVal, element); 
            break;
          }
        }
      }
      else 
        anyFail=true;
    }
  }
  
  return anyFail;
}

LTXC::DCVAPI::DiagStatus GX1_IncidentEdge_DriveAlign::Execute(const utl_IPinML& iPins)
{
  DiagSupportLib::GetCharParameter("Verbose", IncEdge_VERBOSE);
  DiagSupportLib::GetCharParameter("Debug",IncEdge_DEBUG);
  
  if (IncEdge_DEBUG == false) { IncEdge_VERBOSE = 0; }  // Shut off any verbosity if DEBUG is disabled.
  
  bool dLogPassed(true), anyFail(false);
  // true == PASS;  false == FAIL; accumulate this with &=
  // results of limit checking when logging.
  
  UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(false); // to be able to call the driver with higher levels in HS mode.

  UnisonDlog::useRegistry(GX1_TCal_Registry);
  UnisonDlog::DLogTestTitle("TCal: Incident Edge DriveAlign Cal"); 
  // Must be the same as the Description in the registry. 
   
  PinML allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());  

 //////////////////////////////////////////////////////////////////////////////////
  //LOAD the pattern(s) on all the GX1 boards.
  //////////////////////////////////////////////////////////////////////////////////
  std::string fileName = GetPatternFilePath("gx1","GX1_IncidentEdge_DriveAlign.xml");
  GX1DiagPatternLoader *loader(GX1DiagPatternLoader::instance());

  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  // Get the resources for the PinML.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
  Core::HWContext::ResourcePusher myPush(hwc, rsrc);
 
  //Making sure that any pattern is stopped *and* unloaded..." << std::endl;
  loader->stop(hwc);
  loader->unloadPatterns(hwc);
  
  loader->load(fileName.c_str(), hwc); // load per instrument

  GXModesCache *calCache(GXModesCache::instance());
  // Load default Drive and Compare Cal to HW. 
  calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_DRV, true);
  calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_STB, true);

  // Set the pin drivers so that the I/O is under pattern control.
  DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_LOW); 
  DIGITAL.SetDriveState(allTCalPins, DIGITAL_DRV_STATE_LOW); 
  
  DIGITAL.Connect(allTCalPins, DIGITAL_DCL_TO_DUT); 
  DIGITAL.SetLoadMode(allTCalPins, DIGITAL_LD_MODE_VTT);

  // Get the test limits from the .xml file.
  rawMeasLimitsStruct rawMeasLimits; 
  DiagSupportLib::GetTaskLimits("IncidentEdgeDriveAlignLimit",
                                             rawMeasLimits.exp, rawMeasLimits.lo, rawMeasLimits.hi, 0.0, 0.0, 0.0);
        
  // MAIN ROUTINE
  std::ostringstream logMsg;
  logMsg << " Cal meas. ";

  for( int drvMode=0; drvMode < nDrvModes ; drvMode++){
    for( int pwrMode=0; pwrMode < nPwrModes; pwrMode++){
      for( int point=0; point < nPoints ; point++){

        if (skipDriveMode[drvMode]) // skip unwanted test types
          continue;
         if (skipPwrMode[pwrMode]) // skip unwanted test types
          continue;
        if (skipPoint[point]) // skip unwanted test types
          continue;
#if 0
        if (pwrMode==SS){
          if ((drvMode!=DH)||(point!=loV)) // if in SuperSpeed skip everything exept normal and lo point
            continue;
        }
#endif

        if (DCV::DcvDlogControl::GetDlogLevel() != DCV::DLOG_ON) // if datalog is not "all" show some progress status in the Dataviewer
          cout<<".";
       
        std::ostringstream logMsg;
        logMsg << " Cal meas. ";
        setupMode(iPins, drvMode, pwrMode, point, logMsg);  // sets the right mode than returns the right log msg
        doRawMeas(iPins, logMsg, hwc, rawMeasLimits);
      }
    }
  }
  if (DCV::DcvDlogControl::GetDlogLevel() != DCV::DLOG_ON) // if datalog is not "all" show some progress status in the Dataviewer
    cout<<endl;
   
  if (anyFail==false){
    return DIAGSTATUS_PASS;
  } else {
    return DIAGSTATUS_FAIL;
  }
}

void GX1_IncidentEdge_DriveAlign::TaskCleanup(const utl_IPinML& iPins){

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

  UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true); // Restore Property Validation
}
