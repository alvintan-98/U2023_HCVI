//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2012 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//* Module:  
//*
//* Purpose:
//*
//* History:
//*          12/21/2012  -Adel-  Created.
//*
//* NOTES:
//*
//*************************************************************************************

#include "utl_PinML.h"
#include "dev/PinGroupFilter.h"
#include "phx_digitalS2SCal.h"                              // Must be the first #include

#include "genericDlog.h"                                    // for GenericDlog::
#include "phx_digital_TestID_Registry.h"                    // for phx_digital_Registry
#include "UTLDigitalSupport.h"                              // for DiagS2SInfoStruct 
#include "digital/diag/DIGITAL.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"
#include "SYSTEMDiag.h"                                     // for UTL_SYSTEMDIAG access
#include "core/testerbus/eventbus/EventFolder.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "UDSDiagSupport.h"                                 // DiagSupportLib::GetTaskParameter
#include "utl_support/UTLDMDGlobals.h"
#include "phx_mp1/MP1Globals.h"
#include "phx_gx1/GX1Globals.h"
#include "digital/global_phx_digital/phx_digital_utilities.h"
#include <iostream>
// The following 3 header files are for use in setPatStartDelay().  That is,
// they support debug code.
#include "core/testerbus/resource/SlotRsrcIter.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace std;

namespace {

	// default values for use in SetPeriod().
	int const defaultNumUI = 160;
	double const defaultBaseUI = 1.25e-9;

  // The comparator level on the mainstreet is set depending on the instrument type.
  // the Levels was obtained from Howard.
  const double CompareLvlGX1 = 1.386;
  const double CompareLvlMP1 = 1.360;
  const double CompareLvlDP96 = 1.332;
  double getCompareLvl( utl_IPinML thisSlotIPinMl){
    UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
    int hwTypeD96_32 = PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32);
    int hwTypeD96_64 = PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64);
    int hwTypeMP1 = PM->GetHardwareType(UTL_PHX_HWTYPE_MP1);
    int hwTypeGX1 = PM->GetHardwareType(UTL_PHX_HWTYPE_GX1);
    int hwTypeGX1_256 = PM->GetHardwareType(UTL_PHX_HWTYPE_GX1_256);

    utl_IPinMLIter firstPin(thisSlotIPinMl.Begin());// get the first pin
    int  hwTypeForThisSlot = (*firstPin).GetHardwareType(); // get HW type

    if ((hwTypeForThisSlot == hwTypeGX1) || (hwTypeForThisSlot == hwTypeGX1_256))
      return CompareLvlGX1;
    if (hwTypeForThisSlot == hwTypeMP1)
      return CompareLvlMP1;
    if ((hwTypeForThisSlot == hwTypeD96_32) || (hwTypeForThisSlot == hwTypeD96_64))
      return CompareLvlDP96;

    return 0.0; // should not get here
  }//double getCompareLvl
}

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
unsigned int phx_digitalS2SCal::debugPrint()
{
   if (m_debugEnable)
   {
      return(m_debugBits);
   }
   return(0);
}

// Return the the limits based on the HWtype of ref slot and the current slot.
void phx_digitalS2SCal::getLimitsBasedOnHWType(const utl_IPinML refSlotIPinMl, const utl_IPinML curSlotIPinMl ,  double &loLimit, double &hiLimit, double &FbLength, int &testId)
{

  UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
  int hwTypeD96_32 = PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32);
  int hwTypeD96_64 = PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64);
  int hwTypeMP1 = PM->GetHardwareType(UTL_PHX_HWTYPE_MP1);
  int hwTypeGX1 = PM->GetHardwareType(UTL_PHX_HWTYPE_GX1);
  int hwTypeGX1_256 = PM->GetHardwareType(UTL_PHX_HWTYPE_GX1_256);

  //Get the low and High for the ref slot.
	utl_IPinMLIter refPin(refSlotIPinMl.Begin());// get the first pin
  int  hwTypeRef = (*refPin).GetHardwareType(); // get HW type

 //Get the low and High for the cur slot.
	utl_IPinMLIter curPin(curSlotIPinMl.Begin());// get the first pin
  int  hwTypeCur = (*curPin).GetHardwareType(); // get HW type

  if ((hwTypeRef==hwTypeD96_32)||(hwTypeRef==hwTypeD96_64)){ // if ref is D96
    if ((hwTypeCur==hwTypeD96_32)||(hwTypeCur==hwTypeD96_64)){ // if cur is also D96
      loLimit = m_slotLoLimitD96;
      hiLimit = m_slotHiLimitD96;
      testId+=1000;
    }
    else if (hwTypeCur==hwTypeMP1){
      loLimit = m_slotLoLimitMP1D96;
      hiLimit = m_slotHiLimitMP1D96;
      testId+=2000;
    }
    else{ // default
      loLimit = m_slotLoLimitD96;
      hiLimit = m_slotHiLimitD96;
      testId+=3000;
    }
  }
  else if  (hwTypeRef==hwTypeMP1){ // if ref is MP1
    if ((hwTypeCur==hwTypeD96_32)||(hwTypeCur==hwTypeD96_64)){ // and if cur is  D96
      loLimit = m_slotLoLimitMP1D96;
      hiLimit = m_slotHiLimitMP1D96;
      testId+=4000;
     }
    else if (hwTypeCur==hwTypeMP1){ // if cur is MP1
      loLimit = m_slotLoLimitMP1;
      hiLimit = m_slotHiLimitMP1;
      testId+=5000;
    }
    else if ((hwTypeCur==hwTypeGX1) || (hwTypeCur==hwTypeGX1_256)){
      loLimit = m_slotLoLimitMP1GX1;
      hiLimit = m_slotHiLimitMP1GX1;
      testId+=6000;
    }
    else{ // default
      loLimit = m_slotLoLimitD96;
      hiLimit = m_slotHiLimitD96;
      testId+=7000;
    }
  }
  else if  ((hwTypeRef==hwTypeGX1) || (hwTypeRef==hwTypeGX1_256)){ // if ref is GX1
    if ((hwTypeCur==hwTypeD96_32)||(hwTypeCur==hwTypeD96_64)){ // and if cur is  D96
      loLimit = m_slotLoLimitGX1D96;
      hiLimit = m_slotHiLimitGX1D96;
      testId+=8000;
     }
    else if (hwTypeCur==hwTypeMP1){ // if cur is MP1
      loLimit = m_slotLoLimitMP1GX1;
      hiLimit = m_slotHiLimitMP1GX1;
      testId+=9000;
    }
    else if ((hwTypeCur==hwTypeGX1) || (hwTypeCur==hwTypeGX1_256)){
      loLimit = m_slotLoLimitGX1;
      hiLimit = m_slotHiLimitGX1;
      testId+=10000;
    }
    else{ // default
      loLimit = m_slotLoLimitD96;
      hiLimit = m_slotHiLimitD96;
      testId+=11000;
    }
  }
  else{ // default
    loLimit = m_slotLoLimitD96;
    hiLimit = m_slotHiLimitD96;
    testId+=12000;
  }

  // save the widest deltas to be used as the limits to dlog the worst slots.
  if ( m_slotLoLimitDeltaMin > loLimit)
    m_slotLoLimitDeltaMin=loLimit;

  if ( m_slotHiLimitDeltaMax < hiLimit)
    m_slotHiLimitDeltaMax=hiLimit;


  if (hwTypeCur==hwTypeMP1){
    FbLength = m_fbLength_MP1;
  }
  else if ((hwTypeCur==hwTypeGX1) || (hwTypeCur==hwTypeGX1_256)){
    FbLength = m_fbLength_GX1;
  }
  else if ((hwTypeCur==hwTypeD96_32)||(hwTypeCur==hwTypeD96_64)){
    FbLength = m_fbLength_D96;
  }
  
return;
}

bool phx_digitalS2SCal::isSlotCalLoadboard(SlotIPinMLMap& slotPinGrpBy1Map, int module, unsigned int & MS_SDU_Slot)
{
  using namespace Cosmos;

  UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
  int hwTypeD96_32 = PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32);
  int hwTypeD96_64 = PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64);
  int hwTypeMP1 = PM->GetHardwareType(UTL_PHX_HWTYPE_MP1);
  int hwTypeGX1 = PM->GetHardwareType(UTL_PHX_HWTYPE_GX1);
  int hwTypeGX1_256 = PM->GetHardwareType(UTL_PHX_HWTYPE_GX1_256);
  
  bool correctFbsFound = true;
  //Find MainStreet board and finger boards

  if (m_simulationMode)
    return true;
  
  // Get loadboard instrument
  Core::Instrument *lbInstr = Phx_digitalUtils::getMainStreet(module);
  if (!lbInstr)
    return false;
  MS_SDU_Slot =Phx_digitalUtils::getMSSduSlot(*lbInstr); // will also initialize the SDU used in this cage
  Phx_digitalUtils::msLoadboardPower(module, true);
      
  // Get list of modules for this instrument. Omit the bus module
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  
  //Loop through all selected cards and see if they have
  //the appropriate fingerboard installed.
  SlotIPinMLMap::iterator slotItr;
  for (slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){
    int slot = (*slotItr).first;
    utl_IPinMLIter curPin((*slotItr).second.Begin());// get the first pin
    int hwTypeCur = (*curPin).GetHardwareType(); // get HW type
        
    if (!lbInstr)
    {
        ::DCV::GenericDlog::DLogFailMessage(slot, 0, 0, "MainStreet loadBoard resource not found. Is the Mainstreet loadboard installed?", ""); 
        continue;
    }

    if ((hwTypeCur==hwTypeD96_32)||(hwTypeCur==hwTypeD96_64)){ // if cur is D96 
      // TODO:  Check for part number OR part name.
      std::vector<std::string> fbNameList = {"LTXC_PHX_FINGER_DPIN96", "LTXC_FB_DPIN96"};
      bool finger_ok = DiagSupportAPI::rightFingerBoard(lbInstr, slot, fbNameList);
      if (! finger_ok){
        correctFbsFound = false;
      }
    }
    else if (hwTypeCur==hwTypeMP1){
      std::vector<std::string> fbNameList = {"LTXC_PHX_FINGER_MP1", "LTXC_FB_MP1"};
      bool finger_ok = DiagSupportAPI::rightFingerBoard(lbInstr, slot, fbNameList);
      if (! finger_ok){
        correctFbsFound = false;
      }
    }
    else if ((hwTypeCur==hwTypeGX1) || (hwTypeCur==hwTypeGX1_256)){
      std::vector<std::string> fbNameList = {"LTXC_PHX_FINGER_GX1", "LTXC_FB_GX1"};
      bool finger_ok = DiagSupportAPI::rightFingerBoard(lbInstr, slot, fbNameList);
      if (! finger_ok){
        correctFbsFound = false;
      }  
    }

  }
  
  if (!correctFbsFound)
    return(false);
  
  //if we've made it this far, then we're OK.
  return(true);
}

namespace {
  const char* folderNameS2S = "DigitalS2SCal";
	const LTXC::Cosmos::PooledString _psTestStart("TestStart");
	const LTXC::Cosmos::PooledString _psTestKill("TestKill");
  const LTXC::Cosmos::PooledString _psPat ("Pattern");
  PhxEventFolderMgr *eventFolderMgr = PhxEventFolderMgr::Instance();

}

void phx_digitalS2SCal::setupEventRouting( const utl_IPinML& iPins)
{
  eventFolderMgr->CreateSysEvtFolder(-1);

}

void  phx_digitalS2SCal::trigger (unsigned int uiTrigNo)
{
    Core::TesterBus::ThreadInfo &tInfo(Core::TesterBusIf().getThreadInfo());
    Core::HWContext &hwc(tInfo.getHWContext());
    hwc.usDelay().wait(); // Wait for prior writes. 
    if      (uiTrigNo == 0) {
      // SPR 155376:  As of firmware ver MPAT 1.4.18, Msync is no longer
      // required before pattern start.
      eventFolder->getMessage(_psTestStart).generateEvent(hwc);
    }
    else {
      eventFolder->getMessage(_psTestKill).generateEvent(hwc);
    }
    hwc.usDelay().wait(); // Wait for bus write. 
}

void  phx_digitalS2SCal::startPat (const PinML & Pins)
{
  UTL_DIGITALDIAG::instance()->S2SSetupPatternStart(Pins, 0); // connect to the trigger line0. Priming
  trigger(0);
  UTL_DIGITALDIAG::instance()->S2SPostSetupPatternStart(Pins, 0); 
}

void  phx_digitalS2SCal::stopPat (const PinML  & Pins)
{

  UTL_DIGITALDIAG::instance()->S2SSetupPatternStop(Pins);  // connect to the trigger line2
  trigger(2);
  UTL_DIGITALDIAG::instance()->S2SPostSetupPatternStop(Pins); 

}

namespace {





}

double  phx_digitalS2SCal::locateEdge
(const  PinML& pinsPerCage_Ml, const PinML& pinsPerSlot_Ml, int thisSlot, unsigned int MS_SDU_Slot, float low_end, float high_end, unsigned int width, float vernierLsb, int testId, bool &status)
{
  bool loop = false;
  int i = 0;
  int detectorState = 0;
  int increment = 0;
  int approximation = (int)(low_end * 1e12);
  // start is the midpoint of search window, expressed in psec
  int start = rint((high_end - low_end) * 500e9);
  int center = approximation + start;
  int samples = 0;
  int startSearch = 0;
  int stopSearch = 0;
  int position = 0;
  int searchStep = 0;
  int history[100];
  int latestOne = 0;
  int earliestZero = 0;
  int linearMidpoint = 0;
  float midpoint = 0.0;
  static int MS_SDU_Seg = 1;
  char dlogMsg[256]; 
  
  unsigned int seed = 0;
  if(m_simulationMode) {
    // Simulated results collected on the same day will be identical from run to run.
    time_t currTime;
    time(&currTime);
    struct tm gmtimeBuf;
    struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
    seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;
  }
  
  do {
    // Generate a simulated result between +/- 10ns
    if(m_simulationMode) {
      if (m_isCalMode)
        linearMidpoint = (unsigned int)(start +16000 +((rand_r(&seed) % 1000)  * 10)); 
      else
        linearMidpoint = (unsigned int)(start +16000+(rand_r(&seed) % 100)); 
       
    }
    else {
      
      // Binary search:  Perform successive approximation to find rising edge position 
      for(increment = start; increment > vernierLsb; increment /= 2) {
        
        // Set start edge time
        // For MP1, this varies STARTUP_DLY.  For DPIN96, it changes the
        // markers for timeset 0.
        UTL_DIGITALDIAG::instance()->S2SSetEdgeStart(pinsPerSlot_Ml,
        approximation + increment /*offset*/, width /*pulse width*/);
        
        eventFolder = PhxEventFolderMgr::Instance()->registerDiagEventFolder();
        startPat(pinsPerSlot_Ml);
        TIME.QueueDelay("Pattern Start DELAY", 1e-3); // 1mS for now
        TIME.Wait("Pattern Start DELAY");
        
        // Test if edge is early or late relative to utility pin reference
        // when we get close make multiple readings to minimize noise
        samples = (increment < 500) ? 10 : 1;
        
        //The phase detector is read back on
        //the SDU from CBIT 32
        for(detectorState = 0, i = 1; i <= samples; i++) {
          if(Phx_digitalUtils::isPhaseDetectHi(MS_SDU_Slot))
            detectorState++;
        }
        
        if(debugPrint()){
          cout<<"detectorState = "<<detectorState<<" approximation = "<<approximation
              <<" increment = "<<increment<<" start = "<<start<<" width= "<<width
              <<" high_end = "<<high_end<<" low_end = "<<low_end<<" vernierLsb = "<<vernierLsb
              <<" offset = "<<approximation + increment<<endl;
          
        }
        ostringstream buff;
        buff << "at edge time " << (approximation + increment) ;
        ::DCV::GenericDlog::DLog(10010, "BinarySearch: detectorState ", detectorState, 
                               0, samples, U_INT, buff.str().c_str(), thisSlot, 0);
        // If > 50% of samples were high include increment in approximation       
        if(detectorState > (samples / 2)) { 
          approximation += increment;
        }
        stopPat(pinsPerSlot_Ml);    
        PhxEventFolderMgr::Instance()->unregisterDiagEventFolder();
        eventFolder = 0;
      }     
        
      // Datalog the final binary search edge time.
      status = ::DCV::GenericDlog::DLog(testId, "Binary search result, centered", (approximation - center) * 1e-12, 
                             -high_end, high_end, U_s, "", thisSlot, 0);
      testId++;
      // And dlog again as integer, with limits = to search window, and with
      // raw (not center-adjusted) edge time.
      int limit=int(high_end * 1e12);

      status = ::DCV::GenericDlog::DLog(testId, "Binary search result, psec",
                                      (approximation+increment),  
                                      -limit, limit,
        U_INT, "", thisSlot, 0);
      testId++;
      
      // Perform linear search to find rising edge position 
      samples = 10;
      startSearch = approximation - (int)(13 * vernierLsb);
      stopSearch = approximation + (int)(14 * vernierLsb);
      searchStep = 0;
      //  snprintf(dlogMsg, sizeof(dlogMsg), "searchStep = %02d", i);
 

      // Begin linear search
      for(double position = startSearch; position < stopSearch; position += vernierLsb) {
        history[searchStep] = 0;
        
        // Set start edge time
        UTL_DIGITALDIAG::instance()->S2SSetEdgeStart(pinsPerSlot_Ml, rint(position) /*offset*/, width /*width*/);
        eventFolder = PhxEventFolderMgr::Instance()->registerDiagEventFolder();
        startPat(pinsPerSlot_Ml);
        
        TIME.QueueDelay("Pattern Stop DELAY", 1e-3); // 1mS for now
        TIME.Wait("Pattern Stop DELAY");    
        
        // Record detector output state for multiple samples
        
        for(i = 1; i <= samples; i++) {
          //The phase detector is read back on
          //the SDU from CBIT 32
          if(Phx_digitalUtils::isPhaseDetectHi(MS_SDU_Slot))
            history[searchStep]++;
        }
        
        if(debugPrint())
          cout<<"detectorState = "<<history[searchStep]<<" startSearch = "<<startSearch<<" stopSearch = "
              <<stopSearch<<" searchStep = "<<searchStep<<" width = "<<width<<" offset = "<<position<<endl;

        snprintf(dlogMsg, sizeof(dlogMsg), " searchStep = %02d edge time %6.0f psec", searchStep, position);
        status &= ::DCV::GenericDlog::DLog(10020, dlogMsg, history[searchStep], 
                               0, samples, U_INT, "", thisSlot, 0);
      
        stopPat(pinsPerSlot_Ml);
        PhxEventFolderMgr::Instance()->unregisterDiagEventFolder();
        eventFolder = 0;
        searchStep++;
      }
      
      // Find latest position where every sample was one
      for(latestOne = 0; latestOne < searchStep; latestOne++) {
        if(history[latestOne] != samples) {
          break;
        }
      }
      latestOne -= 1;
      
      status &= ::DCV::GenericDlog::DLog(testId,
				       thisSlot, 0,
				       latestOne,
				       10,
				       -0.5,
				       searchStep-1.5,
				       ::DCV::DLOG_SCALE_NONE, ::DCV::DLOG_UNIT_INT,
				       "Latest All One", 0);

      testId++;
      // Find earliest position where every sample was zero
      for(earliestZero = searchStep - 1; earliestZero >= 0; earliestZero--) {
        if(history[earliestZero] != 0) {
          break;
        }
      }
      earliestZero += 1;

      status &= ::DCV::GenericDlog::DLog(testId,
				       thisSlot, 0,
				       earliestZero,
				       10,
				       0.5,
				       searchStep-0.5,
				       ::DCV::DLOG_SCALE_NONE, ::DCV::DLOG_UNIT_INT,
				       "Earliest All Zero", 0);

      testId++;
      
      midpoint = (latestOne + earliestZero) / 2.0;
      linearMidpoint = rint(midpoint * vernierLsb) + startSearch;
      if(debugPrint())
        cout<<" linearMidpoint (midpoint * vernierLsb) + startSearch =" << linearMidpoint 
            <<" center=" <<center<<" midpoint=" <<midpoint<<" vernierLsb=" <<vernierLsb<<" startSearch=" <<startSearch<<endl;

      // Datalog final edge search value.
      status &= ::DCV::GenericDlog::DLog(testId, "Linear search result, centered", (linearMidpoint -center) * 1e-12, 
                             -high_end, high_end, U_s, "", thisSlot, 0); 
      testId++; 
      // And dlog again as integer, with limits = to search window, and with
      // raw (not center-adjusted) edge time.
      status &= ::DCV::GenericDlog::DLog(testId, "Linear search result, psec",
        linearMidpoint, -limit, limit,
        U_INT, "", thisSlot, 0); 
      testId++; 
    }
  } while(loop);
  // return search result expressed as picosec
  double offset = (linearMidpoint * 1e-12);
  return(offset);
}

bool phx_digitalS2SCal::doS2SPerCage(const utl_IPinML& iPinsPerCage, int thisCage, int refSlotToUse)
{
  PinGroupFilter filtGrpBy1(iPinsPerCage, 1);
  SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
  PinML  pinsPerCage_Ml = UTL_GetPinMLFromPgid(iPinsPerCage.GetPgid());
  int refSlot=-1;
  double slotOffset=0.0, firstBoardOffset=0.0;
  std::string SlotsUsedToCal="";
  bool status=true, statusPerSlot=true;
  bool interActive=false; // will cause to prompt the user to install the loadBoard is not installed.
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  unsigned int MS_SDU_Slot = translator.physicalCageSlot2systemSlot(thisCage, 0);
  double slotHiLimit=0.0, slotLoLimit=0.0;
  double minSlotOffsetVrf=9999, maxSlotOffset=-9999;
  double minSlotOffset=9999;

  int minSlot=0, maxSlot=0;
  char dlogMsg[256];
  int testId=0;

  // Check for correct AC Cal Load board, prompt operator if not installed
  while  (!isSlotCalLoadboard(slotPinGrpBy1Map, thisCage, MS_SDU_Slot)) {
    {
      // datalog a fail on all selected slots.
      SlotIPinMLMap::iterator slotItr;
      for (slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){ 
        int slot = (*slotItr).first;
        ::DCV::GenericDlog::DLog(testId, "One or more Timing Cal Finger board is not detected for the slots selected",false, 
                               true, true, U_INT, "", slot, 0);
      }
      return false;
      
    }
  }

  UTL_DIGITALDIAG::instance()->S2SInit(pinsPerCage_Ml); //initialize per cage
  
  // setup the instruments and load their calibration. if m_isCalMode is true,
  // do not load the s2scal values.  Set up composite drive wvfm, set levels,
  // pin modes, setup fingerboard, set Tref period, write cal data to HW.
  UTL_DIGITALDIAG::instance()->S2SSetupForTest(pinsPerCage_Ml, m_isCalMode); // setup per cage.

  // Choose a tester period that is valid and in range for all
  // digital instruments.  Set tester period AFTER S2SSetupForTest, because
  // loading cal data will clobber values that were loaded by SetPeriod.
	if ((m_numUI != defaultNumUI) || (m_baseUI != defaultBaseUI)) {
		cout << "Setting alternate period (num UI, base UI) = ("
			<< dec << m_numUI << ", " << m_baseUI << ")" << endl;
	}
  UTL_DIGITALDIAG::instance()->SetPeriod(pinsPerCage_Ml, m_numUI, m_baseUI);

  // Load slot-to-slot pattern after SetPeriod, because SetPeriod needs to run
  // its own pattern as part of pipe alignment.  Also programs Tref period (again).
  UTL_DIGITALDIAG::instance()->S2SLoadPattern(pinsPerCage_Ml); // setup per cage.
 
  // The first vector in the slot cal pattern is high (1).  Precondition the
  // pins to low, so pattern start is visible on the scope.
  //DIGITAL.SetDriveMode(pinsPerCage_Ml, DIGITAL_DRV_MODE_PATTERN);
  //DIGITAL.SetDriveState(pinsPerCage_Ml, DIGITAL_DRV_STATE_LOW);

  // Stores slots and corresponding cal info 
  typedef std::map<int, double > SlotsCalOffset; // slot, Cal offset
  SlotsCalOffset slotsCalOffset;
  utl_IPinML refSlotIPinMl;

  // looping per slot
  SlotIPinMLMap::iterator slotItr;
  slotItr = slotPinGrpBy1Map.find(refSlotToUse);
  bool firstTime=true;  // first loop iteration cal's the ref slot
  do{
    testId=1;
    statusPerSlot=true;
    int thisSlot = (*slotItr).first;
    utl_IPinML thisSlotIPinMl =((*slotItr).second);   
    PinML  pinsPerSlot_Ml = UTL_GetPinMLFromPgid(thisSlotIPinMl.GetPgid());

    if (refSlot==-1){ //Save the first slot in this cage to be used as the reference slot.
      refSlot = thisSlot;
      refSlotIPinMl=thisSlotIPinMl;
    }

    const UTL::BoolM1D SimVal(pinsPerSlot_Ml.GetNumPins(),true);

    BoolM1D calOK = UTL_DIGITALDIAG::instance()->S2SCheckCal(pinsPerSlot_Ml, SimVal); // check the cal prerequisites
    statusPerSlot=calOK.GetScalarValue();
    ::DCV::GenericDlog::DLog(testId, "Check Cal",statusPerSlot, 
                            true, true, U_INT, "", thisSlot, 0);
    testId++;

    // Connect this board's Ch 0 to slotcal phase detector data input
    double compareLevel = getCompareLvl(thisSlotIPinMl);
    if (!m_simulationMode)  Phx_digitalUtils::connectMSRelayTree(thisSlot, compareLevel);
    
    // Set up the contents of Omni URAM in DPIN96.  This also programs the
    // Omni timesets.  This is a No-op for MP1.
    UTL_DIGITALDIAG::instance()->S2SSetupFinal_Ref(pinsPerSlot_Ml); 

    if(thisSlot == refSlot){
      TIME.QueueDelay("Pattern Start DELAY", 100e-3); // wait 100ms for everything to settle
      TIME.Wait("Pattern Start DELAY");
      
      if (!m_simulationMode)  Phx_digitalUtils::connectMSReference(thisSlot, false);
      TIME.QueueDelay("Pattern Start DELAY", 100e-3); // wait 100ms for everything to settle
      TIME.Wait("Pattern Start DELAY");
    }
    testId+=100;
    //                          startPt, stopPt, pulse width, bestFind, vernierLsb
    DiagS2SInfoStruct diagInfoSim(0, 1.8e-07, 100000, 2.3e-08, 1.220703125 );
    DiagS2SInfoStruct diagInfo =UTL_DIGITALDIAG::instance()->S2SSetupAndGetStartStopPt(pinsPerSlot_Ml, diagInfoSim);
    TIME.QueueDelay("Pattern Start DELAY", 100e-3); // wait 100ms for everything to settle
    TIME.Wait("Pattern Start DELAY");

    if((debugPrint()& 0x4)==0x4) 
      {
        cout<<"\n  UTL_DIGITALDIAG::instance()->setupAndGetStartStopPt diagInfo.startPt= "<<diagInfo.startPt
            <<" diagInfo.stopPt= "<<diagInfo.stopPt<<" diagInfo.width= "<<diagInfo.width
            <<" diagInfo.bestFind= "<<diagInfo.bestFind<<" diagInfoRef.vernierLsb= "<<diagInfo.vernierLsb<<endl;
        ::DCV::GenericDlog::DLog(10030, "After S2SSetupAndGetStartStopPt " , 0, 
                               0, 1, U_INT, "", thisSlot, 0);
      }
    //Finger board length is the time delay of the TCAL edge between the via on the top of the pogo pins/microspring
    // contactor to the via by the J1 connector to the mainstreet. pin 57.
    double FbLength = 0.0; // Each type has a different length.

    getLimitsBasedOnHWType(refSlotIPinMl, thisSlotIPinMl, slotLoLimit, slotHiLimit, FbLength, testId);// Based on the slot type determine the right limits.
    bool status=true;
    slotOffset = locateEdge(pinsPerCage_Ml, pinsPerSlot_Ml, thisSlot, MS_SDU_Slot, diagInfo.startPt, diagInfo.stopPt, diagInfo.width,diagInfo.vernierLsb, testId, status); 
    slotOffset-=FbLength; // Compensate the length of the Finger Board.
    testId+=100;
    // Make offset relative to first board
    if(thisSlot == refSlot) {
      firstBoardOffset = slotOffset;
      slotOffset = 0.0; 
    }
    else // remaining slots
      slotOffset -= firstBoardOffset;

    statusPerSlot&=status;
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot Offset");
    statusPerSlot&= ::DCV::GenericDlog::DLog(testId, dlogMsg, slotOffset, 
                            slotLoLimit, slotHiLimit, U_s, "", thisSlot, 0);

    if (!m_isCalMode){// if it is in Verify mode 
      testId+=5;
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot Offset delta from Reference Slot %02d", refSlot);
      if(m_simulationMode) //and in sim.
        slotOffset=0;

      if(thisSlot == refSlot) {
        minSlotOffsetVrf = maxSlotOffset = slotOffset;
        minSlot=maxSlot=thisSlot;
      }
    
      if (minSlotOffsetVrf > slotOffset){
        minSlotOffsetVrf=slotOffset; minSlot = thisSlot;
      }
      if(maxSlotOffset <slotOffset){
        maxSlotOffset=slotOffset; maxSlot = thisSlot;
      }
      // dlog the delta between the measured refslot and measured this slot.
      statusPerSlot&= ::DCV::GenericDlog::DLog(testId, dlogMsg, slotOffset, 
                            slotLoLimit, slotHiLimit, U_s, "", thisSlot, 0);
    }
 
    std::stringstream thisSlotStream;
    thisSlotStream << thisSlot;
    // save the cal to the map only if it passes
    if (statusPerSlot){
      if(SlotsUsedToCal=="")
        SlotsUsedToCal=thisSlotStream.str();
      else
      SlotsUsedToCal=SlotsUsedToCal+ ","+thisSlotStream.str();

      slotsCalOffset[thisSlot]=slotOffset;
      if (minSlotOffset > slotOffset){
        minSlotOffset=slotOffset;
      }
      
    }

    status&=statusPerSlot;
    if (firstTime){
      firstTime=false;
      slotItr = slotPinGrpBy1Map.begin();
    }
    else{
      slotItr++;
    }
    if (slotItr!= slotPinGrpBy1Map.end()){
      if ( (*slotItr).first == refSlotToUse) // if the slot is the refSlot then skip this slot and go to the next one.
        slotItr++;
    }
  } while (slotItr!= slotPinGrpBy1Map.end()); // continue looping on all slots in the map

  // only save the cal in Calibration mode
  if (m_isCalMode){
    testId+=7;
    //loop on all the passing slots and save their cal.
    for (slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){
      int thisSlot = (*slotItr).first;
      utl_IPinML thisSlotIPinMl =((*slotItr).second);
      PinML  pinsPerSlot_Ml = UTL_GetPinMLFromPgid(thisSlotIPinMl.GetPgid());
      if (slotsCalOffset.find(thisSlot)!=slotsCalOffset.end()){ // check if the slot is in the map. At this point it should have passed.
        double offs=slotsCalOffset[thisSlot]- minSlotOffset;
        ::DCV::GenericDlog::DLog(testId, "Normalized slots offset to save", offs, 
                              TR_NO_FLOAT, 20e-9, U_s, "", thisSlot, 0);
        
        DiagS2SSaveCalInfoStruct SaveCalInfo(thisSlot, refSlot , offs, SlotsUsedToCal);
        UTL_DIGITALDIAG::instance()->S2SSaveCal(pinsPerSlot_Ml, SaveCalInfo);
      }
    }
  }
  else{ 
    testId+=10;
    snprintf(dlogMsg, sizeof(dlogMsg), " delta MaxS_%02d - MinS_%02d ", maxSlot, minSlot);
    statusPerSlot&= ::DCV::GenericDlog::DLog(testId, dlogMsg, maxSlotOffset-minSlotOffsetVrf,
                            TR_NO_FLOAT, m_slotHiLimitDeltaMax, U_s, "", maxSlot, 0);
  }

  // Set slot cal flag in PDB (diag results database) for all affected slots.
  // This is used for cal expiration checking, and specifically to check if
  // the system slot cal is valid.
  if (m_isCalMode) {
    Core::Resource rsrc(iPinsPerCage.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
      int slot = sItr.getSlotId();
      ::DCV::GenericDlog::setSlotCalAttr(DiagSupportAPI::GetInternalName(), slot);
    }
  } // if m_isCalMode

  UTL_DIGITALDIAG::instance()->S2SCleanUp(pinsPerCage_Ml);
  Phx_digitalUtils::resetCbits(refSlot); // open the Cbits on this cage.
  return status;
}

void phx_digitalS2SCal::setChar()
{

  ::DCV::GenericDlog::useRegistry(phx_digital_Registry);
  
  m_simulationMode = UTL_SYSTEMDIAG::IsSimulationMode();
  
  bool n;
  if (DiagSupportLib::GetCharParameter("S2SDebugEn", n ))
    m_debugEnable = (n == true);
  else
    m_debugEnable = false;
  
  int debugBits;
  if (DiagSupportLib::GetCharParameter("S2SDebugBits", debugBits))
    m_debugBits = debugBits;
  else
    m_debugBits = 0;

  if (debugPrint()) 
    cout <<" S2SDebugEn ="<<m_debugEnable << " S2SDebugBits ="<<m_debugBits<<endl;

  m_isCalMode = true;
  // Get task parameters
  DiagSupportLib::GetCharParameter("isCalMode", m_isCalMode);

  m_baseUI = defaultBaseUI;
  DiagSupportLib::GetCharParameter("baseUI", m_baseUI);
  m_numUI = defaultNumUI;
  DiagSupportLib::GetCharParameter("numUI", m_numUI);

  m_fbLength_MP1=  m_fbLength_GX1= m_fbLength_D96= 1.0e-9;
  DiagSupportLib::GetCharParameter("FbLength_MP1", m_fbLength_MP1);
  DiagSupportLib::GetCharParameter("FbLength_GX1", m_fbLength_GX1);
  DiagSupportLib::GetCharParameter("FbLength_D96", m_fbLength_D96);

  double exp=0.0;
  DiagSupportLib::GetTaskLimits("SLOT_LIMIT_D96", exp, m_slotLoLimitD96, m_slotHiLimitD96, 0, 0, 0);
  if (debugPrint())  std::cout<<"expD96 = "<<exp<<" m_slotLoLimitD96  = "<<m_slotLoLimitD96<<" m_slotHiLimitD96  = "<<m_slotHiLimitD96<<std::endl; 
  DiagSupportLib::GetTaskLimits("SLOT_LIMIT_MP1", exp, m_slotLoLimitMP1, m_slotHiLimitMP1, 0, 0, 0);
  if (debugPrint())  std::cout<<"expMP1 = "<<exp<<" m_slotLoLimitMP1  = "<<m_slotLoLimitMP1<<" m_slotHiLimitMP1  = "<<m_slotHiLimitMP1<<std::endl; 
  DiagSupportLib::GetTaskLimits("SLOT_LIMIT_MP1D96", exp, m_slotLoLimitMP1D96, m_slotHiLimitMP1D96, 0, 0, 0);
  if (debugPrint())  std::cout<<"expMP1D96 = "<<exp<<" m_slotLoLimitMP1D96  = "<<m_slotLoLimitMP1D96<<" m_slotHiLimitMP1D96  = "<<m_slotHiLimitMP1D96<<std::endl;
  DiagSupportLib::GetTaskLimits("SLOT_LIMIT_GX1", exp, m_slotLoLimitGX1, m_slotHiLimitGX1, 0, 0, 0);
  if (debugPrint())  std::cout<<"expGX1 = "<<exp<<" m_slotLoLimitGX1  = "<<m_slotLoLimitGX1<<" m_slotHiLimitGX1  = "<<m_slotHiLimitGX1<<std::endl; 
  DiagSupportLib::GetTaskLimits("SLOT_LIMIT_MP1GX1", exp, m_slotLoLimitMP1GX1, m_slotHiLimitMP1GX1, 0, 0, 0);
  if (debugPrint())  std::cout<<"expMP1GX1 = "<<exp<<" m_slotLoLimitMP1GX1  = "<<m_slotLoLimitMP1GX1<<" m_slotHiLimitMP1GX1  = "<<m_slotHiLimitMP1GX1<<std::endl;
  DiagSupportLib::GetTaskLimits("SLOT_LIMIT_GX1D96", exp, m_slotLoLimitGX1D96, m_slotHiLimitGX1D96, 0, 0, 0);
  if (debugPrint())  std::cout<<"expGX1D96 = "<<exp<<" m_slotLoLimitGX1D96  = "<<m_slotLoLimitGX1D96<<" m_slotHiLimitGX1D96  = "<<m_slotHiLimitGX1D96<<std::endl;
 

  m_slotLoLimitDeltaMin = 9999;
  m_slotHiLimitDeltaMax = -9999;

}
// return true if the Hwtype is found.
// Also return the first slot number that matches the hwType.
bool   phx_digitalS2SCal::getSlotForHwType(const utl_IPinML& ThisCagePinMl,int& slotRef, int hwType)
{

  bool isFound=false;

  PinGroupFilter filtGrpBy1(ThisCagePinMl, 1);
  SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
  for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){
    int slot = (*slotItr).first;
    utl_IPinML thisSlotIPinMl =((*slotItr).second);   
    utl_IPinMLIter firstPin(thisSlotIPinMl.Begin());// get the first pin
    int  hwTypeForThisSlot = (*firstPin).GetHardwareType(); // get HW type
    if (hwTypeForThisSlot==hwType){ // if ref is D96
      slotRef=slot;
      isFound=true;
      return isFound;
    }

  }
  return isFound;
}

// Given list of pins for this cage return the pins of the slot ref.
// It will be based on the HWtype priority that is set in the xml file.
// return true if ref slot is found.
bool   phx_digitalS2SCal::getRefSlot(const utl_IPinML& ThisCagePinMl,int & slotRef)
{
  UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
  int hwTypeD96_32 = PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32);
  int hwTypeD96_64 = PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64);
  int hwTypeMP1 = PM->GetHardwareType(UTL_PHX_HWTYPE_MP1);
  int hwTypeGX1 = PM->GetHardwareType(UTL_PHX_HWTYPE_GX1);
  int hwTypeGX1_256 = PM->GetHardwareType(UTL_PHX_HWTYPE_GX1_256);

  int refSlotOverride=-1;
  const char* refSlotPref1="UKNOWN_HWTYPE";

  const char* refSlotPref2="UKNOWN_HWTYPE";
  const char* refSlotPref3="UKNOWN_HWTYPE";
  DiagSupportLib::GetCharParameter("refSlotOverride", refSlotOverride);
  DiagSupportLib::GetCharParameter("refSlotPref1",refSlotPref1 );
	// Copy char const * string to a local buffer, before calling
	// GetCharParameter again.  SPR 152318
	char refSlotPref1_Save[1024];
	strncpy(refSlotPref1_Save, refSlotPref1, sizeof(refSlotPref1_Save));

  DiagSupportLib::GetCharParameter("refSlotPref2",refSlotPref2 );
	char refSlotPref2_Save[1024];
	strncpy(refSlotPref2_Save, refSlotPref2, sizeof(refSlotPref2_Save));

  DiagSupportLib::GetCharParameter("refSlotPref3",refSlotPref3 );
  if (debugPrint())  std::cout<<"refSlotOverride = "<<refSlotOverride<<" refSlotPref1 = "<<refSlotPref1_Save<<" refSlotPref2 = "<<refSlotPref2_Save
                              <<"refSlotPref3 = " << refSlotPref3<<std::endl; 

  if (refSlotOverride >=0 ){
    slotRef = refSlotOverride;
    return true;
  }   

  if  (strcmp (refSlotPref1_Save, "MP1" )==0){
    if  (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeMP1 ))
      return true;  
  }
  else if  (strcmp (refSlotPref1_Save, "GX1" )==0){
    if  (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeGX1 ))
      return true;  
    if  (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeGX1_256 ))
      return true;  
  }
  else if  (strcmp ( refSlotPref1_Save, "Dpin96" )==0){
    if  (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeD96_64 ))
      return true;
    else  if (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeD96_32 ))
        return true;
  }

  //If we get here it means that there was no HW for pref1. Try to find Hwtype of Pref2
  if  (strcmp ( refSlotPref2_Save, "GX1" )==0){
    if  (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeGX1 ))
      return true;  
    if  (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeGX1_256 ))
      return true;  
  }
   else if  (strcmp ( refSlotPref2_Save, "Dpin96" )==0){
    if  (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeD96_64 ))
      return true;
    else  if (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeD96_32 ))
        return true;
  }
  else if  (strcmp ( refSlotPref2_Save, "MP1" )==0){
    if  (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeMP1 ))
      return true;  
  }

  //If we get here it means that there was no HW for pref1 and pref2. Try to find Hwtype of Pref3
   if  (strcmp ( refSlotPref3, "Dpin96" )==0){
    if  (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeD96_64 ))
      return true;
    else  if (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeD96_32 ))
        return true;
  }
  else if  (strcmp ( refSlotPref3, "GX1" )==0){
    if  (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeGX1 ))
      return true;  
    if  (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeGX1_256 ))
      return true;  
  }
  else if  (strcmp ( refSlotPref3, "MP1" )==0){
    if  (getSlotForHwType( ThisCagePinMl,slotRef,hwTypeMP1 ))
      return true;  
  }

   return false;
}

LTXC::DCVAPI::DiagStatus  phx_digitalS2SCal::Execute(const utl_IPinML& iPins)
{
  bool status =true;
  eventFolder=0;

  setChar(); // Sets up  the characterizations variables and private vars.
  if (m_isCalMode)
    ::DCV::GenericDlog::DLogTestTitle("Digital Slot2Slot Cal"); 
  else
    ::DCV::GenericDlog::DLogTestTitle("Digital Slot2Slot Vrf"); // running as Vrf.  
  setupEventRouting(iPins);

  if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
      int  slotRef=-1; //slot number to use as ref
      getRefSlot(iPins, slotRef);
      if (debugPrint())  std::cout<<"refSlot that will be used is = "<<slotRef<<std::endl; 

      int thisCage =  slotRef/32;
      doS2SPerCage(iPins, thisCage, slotRef);
    }
  else
    {
      // iterate per cage. S2S aligns the slots within a cage to each others.
      PinGroupFilter filtGrpBy1(iPins, 1 );
      CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
      
      CageIPinMLMap::iterator cageItr;
      for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ )
        {
          int thisCage = (*cageItr).first;
          const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage
          int  slotRef=-1; //slot number to use as ref
          
          PinML pins = UTL_GetPinMLFromPgid(ThisCagePinML.GetPgid());
          getRefSlot(ThisCagePinML, slotRef);
          if (debugPrint())  std::cout<<"refSlot that will be used is = "<<slotRef<<std::endl; 
          
          doS2SPerCage(ThisCagePinML, thisCage, slotRef);
        }
    }
  return LTXC::DCVAPI::DIAGSTATUS_PASS;
}


bool phx_digitalS2SStartupDelay::doS2SPerCage(const utl_IPinML& iPinsPerCage, int thisCage, int refSlotToUse)
{
  PinGroupFilter filtGrpBy1(iPinsPerCage, 1);
  SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
  PinML  pinsPerCage_Ml = UTL_GetPinMLFromPgid(iPinsPerCage.GetPgid());
  int refSlot=-1;
  double slotOffset=0.0, firstBoardOffset=0.0;
  std::string SlotsUsedToCal="";
  bool status=true, statusPerSlot=true;
  bool interActive=false; // will cause to prompt the user to install the loadBoard is not installed.
  unsigned int MS_SDU_Slot = (thisCage * 32);
  double slotHiLimit=0.0, slotLoLimit=0.0;
  double minSlotOffsetVrf=9999, maxSlotOffset=-9999;
  double minSlotOffset=9999;

  int minSlot=0, maxSlot=0;
  char dlogMsg[256];
  int testId=0;

  // Check for correct AC Cal Load board, prompt operator if not installed
  while  (!isSlotCalLoadboard(slotPinGrpBy1Map, thisCage, MS_SDU_Slot)) {
    if (! interActive) {
      // datalog a fail on all selected slots.
      SlotIPinMLMap::iterator slotItr;
      for (slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){ 
        int slot = (*slotItr).first;
        ::DCV::GenericDlog::DLog(testId, "One or more Timing Cal Finger board is not detected for the slots selected",false, 
                               true, true, U_INT, "", slot, 0);
      }
      break; // Warn only for startup delay char -- do not abort.
      
    }
  }

  UTL_DIGITALDIAG::instance()->S2SInit(pinsPerCage_Ml); //initialize per cage
  
  // setup the instruments and load their calibration.
	// The 2nd arg means do not load the s2s cal values.
  UTL_DIGITALDIAG::instance()->S2SSetupForTest(pinsPerCage_Ml, false); // setup per cage.

	{
		double freq = Core::TesterBusIf().getMasterClockFreq();
		cout << "Previous master clock freq = " << freq << endl;
		freq = 50.0e+6;
		//freq = 49.0e+6;
		Core::TesterBusIf().setMasterClockFreq(freq, static_cast<int64_t>(0));

		cout << "New master clock freq = " << freq << endl;
	}

	if ((m_numUI != defaultNumUI) || (m_baseUI != defaultBaseUI)) {
		cout << "Setting alternate period (num UI, base UI) = ("
			<< dec << m_numUI << ", " << m_baseUI << ")" << endl;
	}
  UTL_DIGITALDIAG::instance()->SetPeriod(pinsPerCage_Ml, m_numUI, m_baseUI);
 
  // Load slot-to-slot pattern after SetPeriod, because SetPeriod needs to run
  // its own pattern as part of pipe alignment.
  UTL_DIGITALDIAG::instance()->S2SLoadPattern(pinsPerCage_Ml); // setup per cage.
 
  // The first vector in the slot cal pattern is high (1).  Precondition the
  // pins to low, so pattern start is visible on the scope.
  //DIGITAL.SetDriveMode(pinsPerCage_Ml, DIGITAL_DRV_MODE_PATTERN);
  //DIGITAL.SetDriveState(pinsPerCage_Ml, DIGITAL_DRV_STATE_LOW);

  // Stores slots and corresponding cal info 
  typedef std::map<int, double > SlotsCalOffset; // slot, Cal offset
  SlotsCalOffset slotsCalOffset;
  utl_IPinML refSlotIPinMl;

  // looping per slot
  SlotIPinMLMap::iterator slotItr;
  slotItr = slotPinGrpBy1Map.find(refSlotToUse); // start with ref slot.
  bool firstTime=true;
  do{
    testId=1;
    statusPerSlot=true;
    int thisSlot = (*slotItr).first;
    utl_IPinML thisSlotIPinMl =((*slotItr).second);   
    PinML  pinsPerSlot_Ml = UTL_GetPinMLFromPgid(thisSlotIPinMl.GetPgid());

    if (refSlot==-1){ //Save the first slot in this cage to be used as the reference slot.
      refSlot = thisSlot;
      refSlotIPinMl=thisSlotIPinMl;
    }

    const UTL::BoolM1D SimVal(pinsPerSlot_Ml.GetNumPins(),true);

    BoolM1D calOK = UTL_DIGITALDIAG::instance()->S2SCheckCal(pinsPerSlot_Ml, SimVal); // check the cal prerequisites
    statusPerSlot=calOK.GetScalarValue();
    ::DCV::GenericDlog::DLog(testId, "Check Cal",statusPerSlot, 
                            true, true, U_INT, "", thisSlot, 0);
    testId++;

    // Connect this board's Ch 0 to slotcal phase detector data input
    double compareLevel = getCompareLvl(thisSlotIPinMl);
    if (!m_simulationMode)  Phx_digitalUtils::connectMSRelayTree(thisSlot, compareLevel);
                                
    // Set up the contents of Omni URAM in DPIN96.  This also programs the
    // Omni timesets.  This is a No-op for MP1.
    UTL_DIGITALDIAG::instance()->S2SSetupFinal_Ref(pinsPerSlot_Ml); 

    if(thisSlot == refSlot){
      TIME.QueueDelay("Pattern Start DELAY", 100e-3); // wait 100ms for everything to settle
      TIME.Wait("Pattern Start DELAY");

      if (!m_simulationMode)  Phx_digitalUtils::connectMSReference(thisSlot, false);
      TIME.QueueDelay("Pattern Start DELAY", 100e-3); // wait 100ms for everything to settle
      TIME.Wait("Pattern Start DELAY");
    }
    testId+=100;
    DiagS2SInfoStruct diagInfoSim(0, 1.8e-07, 150000, 2.3e-08, 1.220703125 );
    DiagS2SInfoStruct diagInfo =UTL_DIGITALDIAG::instance()->S2SSetupAndGetStartStopPt(pinsPerCage_Ml, diagInfoSim);
    TIME.QueueDelay("Pattern Start DELAY", 100e-3); // wait 100ms for everything to settle
    TIME.Wait("Pattern Start DELAY");

    if((debugPrint()& 0x4)==0x4) 
      {
        cout<<"\n  UTL_DIGITALDIAG::instance()->setupAndGetStartStopPt diagInfo.startPt= "<<diagInfo.startPt
            <<" diagInfo.stopPt= "<<diagInfo.stopPt<<" diagInfo.width= "<<diagInfo.width
            <<" diagInfo.bestFind= "<<diagInfo.bestFind<<" diagInfoRef.vernierLsb= "<<diagInfo.vernierLsb<<endl;
        ::DCV::GenericDlog::DLog(10000, "After S2SSetupAndGetStartStopPt " , 0, 
                               0, 1, U_INT, "", thisSlot, 0);
      }

    //Finger board length is the time delay of the TCAL edge between the via on the top of the pogo pins/microspring
    // contactor to the via by the J1 connector to the mainstreet. pin 57.
    double FbLength = 0; // Each type has a different length.

    getLimitsBasedOnHWType(refSlotIPinMl, thisSlotIPinMl, slotLoLimit, slotHiLimit, FbLength, testId);// Based on the slot type determine the right limits.
    bool status=true;
    slotOffset = locateEdge(pinsPerCage_Ml, pinsPerSlot_Ml, thisSlot, MS_SDU_Slot, diagInfo.startPt, diagInfo.stopPt, diagInfo.width,diagInfo.vernierLsb, testId, status); 
    slotOffset-=FbLength; // Compensate the length of the Finger Board.
    testId+=100;
    // Make offset relative to first board
    if(thisSlot == refSlot) {
      firstBoardOffset = slotOffset;
      slotOffset = 0.0; 
    }
    else // remaining slots
      slotOffset -= firstBoardOffset;

    statusPerSlot&=status;
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot Offset");
    statusPerSlot&= ::DCV::GenericDlog::DLog(testId, dlogMsg, slotOffset, 
                            slotLoLimit, slotHiLimit, U_s, "", thisSlot, 0);

    if (1){// if it is in Verify mode 
      testId+=5;
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot Offset delta from Reference Slot %02d", refSlot);
      if(m_simulationMode) //and in sim.
        slotOffset=0;

      if(thisSlot == refSlot) {
        minSlotOffsetVrf = maxSlotOffset = slotOffset;
        minSlot=maxSlot=thisSlot;
      }
    
      if (minSlotOffsetVrf > slotOffset){
        minSlotOffsetVrf=slotOffset; minSlot = thisSlot;
      }
      if(maxSlotOffset <slotOffset){
        maxSlotOffset=slotOffset; maxSlot = thisSlot;
      }
      // dlog the delta between the measured refslot and measured this slot.
      statusPerSlot&= ::DCV::GenericDlog::DLog(testId, dlogMsg, slotOffset, 
                            slotLoLimit, slotHiLimit, U_s, "", thisSlot, 0);
    }
 
    std::stringstream thisSlotStream;
    thisSlotStream << thisSlot;
    // save the cal to the map only if it passes
    if (statusPerSlot){
      if(SlotsUsedToCal=="")
        SlotsUsedToCal=thisSlotStream.str();
      else
      SlotsUsedToCal=SlotsUsedToCal+ ","+thisSlotStream.str();

      slotsCalOffset[thisSlot]=slotOffset;
      if (minSlotOffset > slotOffset){
        minSlotOffset=slotOffset;
      }
    }

    status&=statusPerSlot;
    if (firstTime){
      firstTime=false;
      slotItr = slotPinGrpBy1Map.begin();
    }
    else{
      slotItr++;
    }

    if (slotItr!= slotPinGrpBy1Map.end()){
      if ((*slotItr).first == refSlotToUse) // if the slot is the refSlot then skip this slot and go to the next one.
        slotItr++;
    }

    break;  // stop after first slot
  } while (slotItr!= slotPinGrpBy1Map.end());

  { 
    testId+=10;
    snprintf(dlogMsg, sizeof(dlogMsg), " delta MaxS_%02d - MinS_%02d ", maxSlot, minSlot);
    statusPerSlot&= ::DCV::GenericDlog::DLog(testId, dlogMsg, maxSlotOffset-minSlotOffsetVrf,
                            0, m_slotHiLimitDeltaMax, U_s, "", maxSlot, 0);
  }

  UTL_DIGITALDIAG::instance()->S2SCleanUp(pinsPerCage_Ml);
  return status;
}

double  phx_digitalS2SStartupDelay::locateEdge
(const  PinML& pinsPerCage_Ml, const PinML& pinsPerSlot_Ml, int thisSlot, unsigned int MS_SDU_Slot, float low_end, float high_end, unsigned int width, float vernierLsb, int testId, bool &status)
{
  bool loop = false;
  int i = 0;
  int detectorState = 0;
  int increment = 0;
  int approximation = (int)(low_end * 1e12);
  int start = (int)((high_end - low_end) * 500e9);
  int center = approximation + start;
  int samples = 0;
  int startSearch = 0;
  int stopSearch = 0;
  int position = 0;
  int searchStep = 0;
  int history[100];
  int latestOne = 0;
  int earliestZero = 0;
  int linearMidpoint = 0;
  float midpoint = 0.0;
  static int MS_SDU_Seg = 1;
  char dlogMsg[256]; 
  
  unsigned int seed = 0;
  if(m_simulationMode) {
    // Simulated results collected on the same day will be identical from run to run.
    time_t currTime;
    time(&currTime);
    struct tm gmtimeBuf;
    struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
    seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;
  }
  
  do {
    // Generate a simulated result between +/- 10ns
    if(m_simulationMode) {
      if (m_isCalMode)
        linearMidpoint = (unsigned int)(start +16000 +((rand_r(&seed) % 1000)  * 10)); 
      else
        linearMidpoint = (unsigned int)(start +16000+(rand_r(&seed) % 100)); 
       
    }
    else {
      // Perform successive approximation to find rising edge position 
      {  // do once
        // Set start edge time
        UTL_DIGITALDIAG::instance()->S2SSetEdgeStart(pinsPerCage_Ml, 0 /*offset*/, 100000 /*width*/);   // 100 nsec pulse width
        //UTL_DIGITALDIAG::instance()->S2SSetEdgeStart(pinsPerCage_Ml, 0 /*offset*/, 15000 /*width*/);  // 15 nsec pulse width
        
        eventFolder = PhxEventFolderMgr::Instance()->registerDiagEventFolder();
        startPat(pinsPerCage_Ml);
        TIME.QueueDelay("Pattern Start DELAY", 1e-3); // 1mS for now
        TIME.Wait("Pattern Start DELAY");
        
        // Test if edge is early or late relative to utility pin reference
        // when we get close make multiple readings to minimize noise
        samples = (increment < 500) ? 10 : 1;
        
        //The phase detector is read back on
        //the SDU from CBIT 32
        for(detectorState = 0, i = 1; i <= samples; i++) {
          if(Phx_digitalUtils::isPhaseDetectHi(MS_SDU_Slot))
            detectorState++;
        }
        
        if(debugPrint()){
          cout<<"detectorState = "<<detectorState<<" approximation = "<<approximation
              <<" increment = "<<increment<<" start = "<<start<<" width= "<<width
              <<" high_end = "<<high_end<<" low_end = "<<low_end<<" vernierLsb = "<<vernierLsb
              <<" offset = "<<approximation + increment<<endl;
          
          if((debugPrint()& 0x2)==0x2) 
            ::DCV::GenericDlog::DLog(10000, "BinarySearch: detectorState ", detectorState, 
                                   0, 10, U_INT, "", thisSlot, 0);
        }
        // If > 50% of samples were high include increment in approximation       
        if(detectorState > (samples / 2)) { 
          approximation += increment;
        }
        stopPat(pinsPerCage_Ml);    
        PhxEventFolderMgr::Instance()->unregisterDiagEventFolder();
        eventFolder = 0;
      }
        
      status = ::DCV::GenericDlog::DLog(testId, thisSlot, 0, start * 1e-12,  (approximation - center) * 1e-12, 
                             start * 10 * (-900e-15), start * 10 * 900e-15, ::DCV::DLOG_SCALE_AUTO, ::DCV::DLOG_UNIT_SEC, "Binary search result");
      testId++;
      return (0);
    }
  } while(loop);
  return(linearMidpoint * 1e-12);
}

LTXC::DCVAPI::DiagStatus  phx_digitalS2SStartupDelay::Execute(const utl_IPinML& iPins)
{
  bool status =true;
  eventFolder=0;

  setChar(); // Sets up  the characterizations variables and private vars.
	::DCV::GenericDlog::DLogTestTitle("Mixed Digital Startup Delay Char"); // running as Vrf.  
  setupEventRouting(iPins);

  if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
      int  slotRef=-1; //slot number to use as ref
      getRefSlot(iPins, slotRef);
      if (debugPrint())  std::cout<<"refSlot that will be used is = "<<slotRef<<std::endl; 

      int thisCage =  slotRef/32;
      doS2SPerCage(iPins, thisCage, slotRef);
    }
  else
    {
      // iterate per cage. S2S aligns the slots within a cage to each others.
      PinGroupFilter filtGrpBy1(iPins, 1 );
      CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
      
      CageIPinMLMap::iterator cageItr;
      for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ )
        {
          int thisCage = (*cageItr).first;
          const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage
          int  slotRef=-1; //slot number to use as ref
          
          PinML pins = UTL_GetPinMLFromPgid(ThisCagePinML.GetPgid());
          getRefSlot(ThisCagePinML, slotRef);
          if (debugPrint())
            std::cout<<"refSlot that will be used is = "<<slotRef<<std::endl; 
          
          doS2SPerCage(ThisCagePinML, thisCage, slotRef);
        }
    }
  return LTXC::DCVAPI::DIAGSTATUS_PASS;
}

