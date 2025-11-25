//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Sam Kirk
// Module: GX1_Quick_CompareAlign_Vfy.cpp
// Created: June 17, 2014
//
// Description:
//  Class definition for automatic verification of Compare Alignment using either 
//  the Even/Odd finger board or the TCal finger board
//  It is in engineering mode.
//
// History:
//  2014/06/17  Created
//
// References:
// [REF3] "Stinger Gross Hardware Skew Estimates and Trace-Length Measurements", v0.3 
//
//////////////////////////////////////////////////////////////////////////////////////

//#include "GX1_Quick_CompareAlign_Vfy.h"  //class definition.
#include "GX1_TCal_DriveAlignment.h" //class definition.

#include <iostream>
#include <string>

#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"

#include "core/testerbus/manager/TesterBusIf.h"   // for TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"  // for InstrumentTable
#include "GX1_TCal_TestID_Registry.h"     // for GX1_TCal_Registry  

#include "DCVDatalog/genericDlog.h"      // for GenericDlog::
#include "UDSDiagSupport.h"        // for DiagSupportLib::GetTaskParameter
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
#include "libdiags/DcvUtils/DcvUtils.h"     // RegWrite(), RegRead(), RegWriteVector()
#include "GX1_TCal_CompareBurstTimingSearch.h"   // for GX1_CompareSearch, a real generic search app just for Compare Alignment Cal
#include "GX1_TCal_Support.h"       // GX1 TCal support library
#include "digital/diag/DIGITAL.h"  // for  UTL_DIGITALDIAG::instance()->SetMoonPeriod
#include "../common/GX1_DiagUtil.h"  //for GX1DcvUtil
#include "dcvFindLib.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

using namespace std;

using namespace LTXC;
using namespace DCV;  // for DLOG
using namespace DCV::GX1; // for private support functions such as the generic search app
using namespace DCVAPI;  // for PinGroupFilter

using namespace UTL;
using namespace Core;  // for WaitForTaggedDelay and CheckForTaggedTO in GX1_TCal_Support.h 
using namespace PHX_GX1; // general Phoenix registers
using LTXC::Cosmos::MicroSecDelay;

#define CMP_VERIFY_DEBUG_PART_0  0 // ==1 ==> additional debugging messages are produced.

//------------------------------------------------------------------------
// private namespace support functions/variables
//------------------------------------------------------------------------
namespace {  // START of namespace for private variables 
  
  bool CMP_VERIFY_DEBUG(false); // Enables verbose mode
  int  CMP_VERIFY_VERBOSE(0);  // Which cases to skip (as in Drive Alignment)? TODO
  
  std::string errMsg;
  char dlogMsg[256];
  
  Core::HWContext HWC;
  
  // Calibration conditions and cases
  
  enum CMP_MODE { NL=0, nCmpModes };  // NL = "Normal" is the only mode (unlike Drive Alignment)
  
  UTL::FloatM VIH[nCmpModes]; // Hi Voltage; Low Voltage (VIL) is *always* 0.0.
  UTL::FloatM VTT[nCmpModes]; // Vtt on the channel
  UTL::FloatM CPL[nCmpModes]; // Channel compare voltage low
  UTL::FloatM CPH[nCmpModes]; // Channel compare voltage hi
  // 1st dim - edge mode
  
  enum CAL_EDGE_TYPE { EH=0,EL,  EH2,EL2,  nEdgeTypes };
  // Note:  There are many cal cases than there are actual cal registers for compare  de-skew.
  
  enum POLARITY {RISE = 0, FALL, nPolarities};
  // The polarities of the edge: rising and fallling
  
  // CalPattern -  associates the correct pattern for given edge type and slice
  std::string CalPattern[nEdgeTypes];
  // The prefix of the names for the pattern in the .xml file
  // The slice number is added to this to get the full name of the pattern sequence that's
  // burst during searching.
  
  const int nCalCases( 4 );
  //  CalCase - enumerates the order in which all calibration cases are to be done. 
  //  Allows direct association with the pattern that needs to be run: CalPattern.
  //  all calibration points for the same case are listed consecutively
  int CalCase[nCalCases] [4] = {
    // Edge Type, (Drive Mode)
    { EH,     NL, RISE },
    { EL,     NL, FALL },
    
    { EH2,    NL, RISE},
    { EL2,    NL, FALL }
  };
  
  // *The* Properties of Current Cal Case
  CAL_EDGE_TYPE theEdgeType;
  POLARITY      theEdgePolarity;
  CMP_MODE      theCmpMode(NL);
  
  std::string  thePattern;
  // the current pattern in use by the search algorithm for the FB slice across all channels
  
  int nSlices( GX1_N_CHANS_PER_FBNODE );
  // constant number of slices for the GX1 FB board
  
  utl_IPinML theSlice; // aka "thePins"
  // This is an FB slice of iPins.
  // 1/16-ths of iPinML; represents the comparator on each FB which is currently calibrated
  
  int theSliceIdx;
  // picks out the current slice; range: 0..15 
  
  FloatS1D offsetResults;
  // raw skew search results from the generic search app expressed as a timing marker offsets

  // Some useful global variables
  int theChan(0);  // "the" channel of interest
  int theSlot(0);  // "the" slot of interest
  int nBrds(0);  // number of boards
  int nPins(0);  // the number of channels
  
  // These are the default values in case there's no XML file (as when running under OpTool
  // rather than SMC+). They are much looser than the XML which reflects the estimates given
  // by hardware engineering.  See REF3.
  // Normally, we run under SMC+ and there is an XML file, so these values are over-written (below).
  // Time unit is nsecs and is properly scaled by the logger which uses these values.
  double EXPECTED_rawSkew, LO_rawSkew, HI_rawSkew;
  
  std::string baseMsg("CMP ALIGN VFY: ");
  
  //                                                                     1  1  1  1  1  1
  //                                       0  1  2  3  4  5  6  7  8  9  0  1  2  3  4  5
  const double cmpFudgeFactorPerPin[] ={46,47,54,65,53,45,42,44,51,63,65,67,55,47,45,47,     //0..15
                                        55,64,57,49,45,45,50,60,69,70,58,50,46,46,52,62,     //16..31
                                        53,46,45,48,56,68,50,44,43,47,55,67,61,64,54,48,     //32..47 
                                        46,47,54,65,53,45,42,44,51,63,65,67,55,47,45,47,     //48..63
                                        53,46,45,48,56,68,50,44,43,47,55,67,61,64,54,48,     //64..79
                                        46,47,54,65,53,45,42,44,51,63,65,67,55,47,45,47,     //80..95
                                        55,64,57,49,45,45,50,60,69,70,58,50,46,46,52,62,     //96..111
                                        53,46,43,46,54,66,64,63,51,44,42,45,53,65,49,47,     //112..127
                                        55,64,57,49,45,45,50,60,69,70,58,50,46,46,52,62,     //128..143
                                        53,46,45,48,56,68,50,44,43,47,55,67,61,64,54,48,     //144..159
                                        46,47,54,65,53,45,42,44,51,63,65,67,55,47,45,47,     //160..175
                                        55,64,57,49,45,45,50,60,69,70,58,50,46,46,52,62};    //176..191  
 
  const double drvToCmpFudgeFactor=50.0; 

  void _myitoa(char *buf, unsigned int val) { // Need fastest possible conversion
    unsigned int i(val), cnt;
    for (cnt = 1;i / 10;cnt++,i /= 10);
    buf[cnt--] = '\0';
    for (;val / 10;cnt--,val /= 10) {
      buf[cnt] = (val % 10) + '0';
    }
    buf[cnt] = val + '0';
  }

  void dlogCmpEPA(const utl_IPinML& thisSlotiPins, int slot, FloatS1D& skewGrpRise) {

    Cosmos::ArrayOfDouble valIncFromStruct;

    double expDepaLimit_ClkNorm = 0, minDepaLimit_ClkNorm=0, maxDepaLimit_ClkNorm=200.0e-12; // limits for the skew within the HS mode and only clock and normal.
    double expDepaLimit_ClkNormPerSpear = 0, minDepaLimit_ClkNormPerSpear=0, maxDepaLimit_ClkNormPerSpear=75.0e-12; // limits for the skew within the HS mode and only clock and normal for Verify mode
		DiagSupportLib::GetTaskLimits("Depa ClkNorm", expDepaLimit_ClkNorm, minDepaLimit_ClkNorm, maxDepaLimit_ClkNorm, 0, 0, 0);
		DiagSupportLib::GetTaskLimits("Depa ClkNorm per Spear", expDepaLimit_ClkNormPerSpear, minDepaLimit_ClkNormPerSpear, maxDepaLimit_ClkNormPerSpear, 0, 0, 0);
    
    map<int, double>  max_by8Chan, min_by8Chan; // first channel of the by 8 channel group. 0,8,16,24...
    map<int, double>  DriveNorm_by16Chan;

    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    GX1BoardCalData &calData(GX1BoardCalData::reference(instr->getInstrInfo(), InstrCal::FIELD_CAL));
 
    //init max and min vectors
    for (utl_IPinMLIter pinIter (thisSlotiPins.Begin()); !pinIter.End(); ++pinIter) {
      int chNum = (*pinIter).GetBoardChannel();
      int mod8Ch=(chNum&0xfff8);
      max_by8Chan[mod8Ch]=-99999;
      min_by8Chan[mod8Ch]=99999;
    }
    
    double max_Inst=-99999, min_Inst=99999; // mid point for all channels in the instrument.
    // double midPt_byInstrument; // mid point for all channels in the instrument.
    int chIndx=0;
    for (utl_IPinMLIter pinIter (thisSlotiPins.Begin()); !pinIter.End(); ++pinIter, ++chIndx) {
      int chNum = (*pinIter).GetBoardChannel();
      int mod8Ch=(chNum&0xfff8);
      int mod16Ch=(chNum&0xfff0);
      char buf[8];
      _myitoa(buf,chNum);
      Cosmos::Token chanToken(buf); 
      valIncFromStruct = calData.timing.by8PinGrpSkewVrf.cmpVrf.getElement()[chanToken].getDArray();
      
      // when chNum==0,16,32
      if((chNum & 0xF)==0){
        int idx(chIndx & 0xfff8); //0,16,32...
        DriveNorm_by16Chan[mod16Ch]= ((skewGrpRise[idx]+skewGrpRise[idx+8])/2.0) - skewGrpRise[0];
      }

      //cout <<" slot"<<slot<<" chan"<<chNum<< " DriveNorm_by16Chan[mod16Ch]= "<<DriveNorm_by16Chan[mod16Ch];

      // Loop thru the cal cases as numerated in CalCases.
      //find the max and the min per 8channel group to determine the midpoint by-8 channels.
      // Also find the min 
      for (int iCase=0; iCase < nCalCases; ++iCase) {
        double val= valIncFromStruct[iCase]; // [0]=EH, [1]=EL,  [2]=EH2,  [3]=EL2     
 
        if (max_by8Chan[mod8Ch] < val)
          max_by8Chan[mod8Ch]=val;
        if (min_by8Chan[mod8Ch] > val)
          min_by8Chan[mod8Ch]=val;

      }
            
    }// for (utl_IPinMLIter pinIter

    cout<<endl;

    // find the comparator mid_point for the whole instrument. This one we add the drive offset to the value to it.
    for (utl_IPinMLIter pinIter (thisSlotiPins.Begin()); !pinIter.End(); ++pinIter) {
      int chNum = (*pinIter).GetBoardChannel();
      // int mod8Ch=(chNum&0xfff8);
      int mod16Ch=(chNum&0xfff0);
      char buf[8];
      _myitoa(buf,chNum);
      Cosmos::Token chanToken(buf); 
      valIncFromStruct = calData.timing.by8PinGrpSkewVrf.cmpVrf.getElement()[chanToken].getDArray();

    // Loop thru the cal cases as numerated in CalCases.
      //find the max and the min.
      // Also find the min 
      for (int iCase=0; iCase < nCalCases; ++iCase) {
        double val= valIncFromStruct[iCase]; // [0]=EH, [1]=EL,  [2]=EH2,  [3]=EL2     

        if (max_Inst < (val - DriveNorm_by16Chan[mod16Ch]))
          max_Inst=  val - DriveNorm_by16Chan[mod16Ch];
        
        if (min_Inst > (val - DriveNorm_by16Chan[mod16Ch]))
          min_Inst= val - DriveNorm_by16Chan[mod16Ch];
      }

    }
    // now iterate per channel subtract the midPoint from the min and max per channel and datalog.
    //

    for (utl_IPinMLIter pinIter (thisSlotiPins.Begin()); !pinIter.End(); ++pinIter) {
      int chNum= (*pinIter).GetBoardChannel();
      int mod8Ch=(chNum&0xfff8);
      int mod16Ch=(chNum&0xfff0);
      char buf[8];
      _myitoa(buf,chNum);
      Cosmos::Token chanToken(buf); 
      valIncFromStruct = calData.timing.by8PinGrpSkewVrf.cmpVrf.getElement()[chanToken].getDArray();
      
      // Loop thru the cal cases as numerated in CalCases.
      //find the max and the min per 8channel group to determine the midpoint by-8 channels.
      // Also find the min 
      double max_perChan=-99999, min_perChan=99999; // mid point for all channels in the instrument.
      for (int iCase=0; iCase < nCalCases; ++iCase) {
        double val= valIncFromStruct[iCase]; // [0]=EH, [1]=EL,  [2]=EH2,  [3]=EL2     
       if (max_perChan < val)
          max_perChan=val; 
        if (min_perChan > val)
          min_perChan=val;
      }

      double midpoint_by8Chan= (max_by8Chan[mod8Ch] + min_by8Chan[mod8Ch])/2.0;
      // cout <<"slot"<<slot<<" chan"<<chNum<< " midpoint_by8Chan= "<<midpoint_by8Chan<<endl;
      double valEpaMin_by8Chan=min_perChan - midpoint_by8Chan;
      double valEpaMax_by8Chan=max_perChan - midpoint_by8Chan;
      std::ostringstream logMsgVrf;
      logMsgVrf <<" Min Compare EPA, 8 channel group";
      GenericDlog::DLog(
                        3100, theSlot, chNum, valEpaMin_by8Chan,
                        expDepaLimit_ClkNormPerSpear, minDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, 
                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                        logMsgVrf.str().c_str()); 

      std::ostringstream logMsgVrf1;
      logMsgVrf1 <<" Max Compare EPA, 8 channel group";
      GenericDlog::DLog(
                        3200, theSlot, chNum, valEpaMax_by8Chan,
                        expDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_ClkNormPerSpear, 
                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                        logMsgVrf1.str().c_str()); 

      

      double midpoint_by192Chan= (max_Inst + min_Inst)/2.0;
      // cout <<"slot"<<slot<<" chan"<<chNum<< " midpoint_by192Chan= "<<midpoint_by192Chan<<endl;
      double valEpaMin_by192Chan=min_perChan - DriveNorm_by16Chan[mod16Ch] - midpoint_by192Chan;
      double valEpaMax_by192Chan=max_perChan - DriveNorm_by16Chan[mod16Ch] - midpoint_by192Chan;
      std::ostringstream logMsgVrf2;
      logMsgVrf2 <<" Min Compare EPA, 192 channel group";
      GenericDlog::DLog(
                        3300, theSlot, chNum, valEpaMin_by192Chan,
                        expDepaLimit_ClkNorm, minDepaLimit_ClkNorm, TR_NO_FLOAT, 
                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                        logMsgVrf2.str().c_str()); 

      std::ostringstream logMsgVrf3;
      logMsgVrf3 <<" Max Compare EPA, 192 channel group";
      GenericDlog::DLog(
                        3400, theSlot, chNum, valEpaMax_by192Chan,
                        expDepaLimit_ClkNorm, TR_NO_FLOAT, maxDepaLimit_ClkNorm, 
                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                        logMsgVrf3.str().c_str()); 

    }// for (utl_IPinMLIter pinIter
  }
  
} // END of namespace for private variables and support functions


// TODO - See usage of this macro below. Should I be using this more often?
//------------------------------------------------------------------------
// Print debug info
//------------------------------------------------------------------------
#define DIAG_INFO(x)                                            \
  do {                                                                  \
    if (CMP_VERIFY_DEBUG) {                                             \
      std::cout << (x) << std::endl;                                    \
    }                                                                   \
  } while(false)


LTXC::DCVAPI::DiagStatus GX1_TCal_DriveAlignment::RunCompare(const utl_IPinML& iPins, int slotNum, FloatS1D& skewGrpRise )
{
  GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
  DiagSupportLib::GetCharParameter("Debug", CMP_VERIFY_DEBUG);
  
  bool Error(false);
  // true == ERROR; false == no ERROR; accumulate this with |=
  // General utility and I/O support routine errors
  
  bool dLogPassed(true);
  // true == PASS;  false == FAIL; accumulate this with &=
  // results of limit checking when logging.
  
  DIAG_INFO("Compare Verify in verbose mode...");
  
  // For NL, ... in one FB group, 15 channels drive and the remaining channel compares and terminates  
  
  CalPattern[EH] = "EH";
  CalPattern[EL] = "EL";
  CalPattern[EH2] = "EH2";
  CalPattern[EL2] = "EL2";
  
  double MasterClockFrequency(50.0);
  bool ScalePeriod(true);
  double Vil(0.0);
  double Vih(3.0);
  double Voh(1.5);
  double Vtt(1.5);
  
  GenericDlog::useRegistry(GX1_TCal_Registry);
  GenericDlog::DLogSubtitle("Compare Align Verify");
  
  // DiagSupportLib::GetCharParameter("Master_Clock_Freq", MasterClockFrequency);
  // DiagSupportLib::GetCharParameter("Scale_Period", ScalePeriod);
  DiagSupportLib::GetCharParameter("Vil", Vil);
  DiagSupportLib::GetCharParameter("Vih", Vih);
  DiagSupportLib::GetCharParameter("Voh_and_Vol", Voh);
  DiagSupportLib::GetCharParameter("Vtt", Vtt);  
  
  MasterClockFrequency *= 1.0e6;  // convert to MHz
  // TODO - For Scale_Period to be false requires a different pattern.

  std::ostringstream logMsg;
 logMsg << "Master Clock Frequency= " << MasterClockFrequency << " MHz" 
 << ", Scale Period= " << ScalePeriod
 << ", Vih= " << Vih << ", Vil= " << Vil 
 << ", Voh=Vol= "  << Voh 
 << ", Vtt= " << Vtt; 


 DIAG_INFO(logMsg.str());

 // Now put those parameters into effect.

 Core::TesterBusIf().setMasterClockFreq(MasterClockFrequency, static_cast<int64_t>(0));

 PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

 // NOTE: Set the Power Mode first, and *then* levels.

 gx1SuppRef.updateCal(iPins, 1); // make sure all the pins are in High speed first
 DIGITAL.SetInstrumentMode(pins, "GX1:PWRMODE:HIVOLTAGE");
 DIGITAL.SetInstrumentMode(pins, "GX1:PWRMODE:HISPEED");
 
  DIGITAL.SetVih (pins, Vih);  //Drive high
  DIGITAL.SetVil (pins, Vil);  //Drive low
  DIGITAL.SetVoh (pins, Voh);  //Compare high
  DIGITAL.SetVol (pins, Voh);  //Compare Low for now use the same value as voh
  DIGITAL.SetVref (pins, Vtt);  //Vtt / Vref
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);
  
  // By-pass the DDSCLK on this slot using master clock from the main street test head controller.
  using namespace LTXC::PHX_GX1::SEG1::STG;  // StgPat registers on the first segment
  DcvUtils::RegWrite(iPins, DDSCSR, DDSCSR_EN_WE | ( 0 << DDSCSR_EN_OFFSET ), 0);
  
  // Now apply the proper calibration.
  GX1_LoadTimingCal(iPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false, false); // Load real Cal except for S2S
  
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
  DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
  LTXC::Cosmos::MicroSecDelay::wait(25000); // wait 25 msec
  
  PinGroupFilter filtGrpBy1(iPins, 1);
  SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());

  // Get the cal data ready for the current slot
  Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
  GX1BoardCalData &calData(GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
  
  // Get the test limits from the .xml file.
  // There are four cases for this verification, but they presently all have the same limits.
  // There is one limit for raw skew and another normalized skew.
  // They are checked by the data logger (below).
  
  bool foundLimit(false);
  std::string rawSkewLimitName("StrobeSkewVerify");
  foundLimit = DiagSupportLib::GetTaskLimits(rawSkewLimitName.c_str(),
                                             EXPECTED_rawSkew, LO_rawSkew, HI_rawSkew, 0.0, 0.0, 0.0);
  // Parameters 4~6 is the default.  GetTaskLimits will use those to overwrite
  // parameters 1~3 if doesn't find those in the file. But we will kill the task!
  if (!foundLimit) {
    errMsg = "Could not find limit " + rawSkewLimitName + " in XML file.";
    GenericDlog::DLogFailMessage(slotNum, 0, TEST_ID_ERROR, "ERROR", errMsg.c_str());
    return DIAGSTATUS_FAIL;
  }
  
  /***************************************************************************/
  // Load the pattern file and just parse it.
  
  const Core::Resource RSRC(iPins.GetFilteredTesterBusResource());
  // Get the resources for the PinML.
  Core::HWContext HWC;
  Core::HWContext::ResourcePusher myPush(HWC, RSRC);
  // And set them into the HWC. Note:  This is not a stack.
  
  // First, stop any pattern that may be running (from a previous task).
  GX1DiagPatternLoader::instance()->stop(HWC);
  GX1DiagPatternLoader::instance()->unloadPatterns(HWC);
  // MicroSecDelay::wait(10000);
  std::string tempFileName = GetPatternFilePath("gx1","GX1_TCal_CompareAlignment_Patterns.xml");
  GX1DiagPatternLoader::instance()->load(tempFileName.c_str(), HWC);
  // TODO this path should be a function of $CUSTOMER_DIR. See Lew's email of 10/21.  There are methods for this.
  // A discussion a with Lew and Ben W using the 3pdi as a model.  Should the patterns
  // be in a sibling dir of the DCV tasks?
  // When putting together the correct path, this should be done as an std::string !
  MicroSecDelay::wait(10000);
  
  PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());
  UTL_DIGITALDIAG::instance()->SetMoonPeriod(pins_Ml, 1.0e-6); // set moon period to 1 uSec and issue an Msync.
  MicroSecDelay::wait(10000);
  bool allPassed(true); // Set all channels to Pass
  
  SkewMap minEarliestPerSlot, maxLatestPerSlot; // keep track of per slot min/max transition skew .
  SkewMap meanSkewPerSlot; // keep track of per slot min/max skew for Verify mode.
  SkewMap minMeanPerSlot, maxMeanPerSlot; // keep track of per slot min/max skew.
  SkewMap minEarliestSkewPerSlot, maxLatestSkewPerSlot; // keep track of per slot min/max Earliest and latest in the transition for Verify mode.
  SkewMap minEarliestSkewPerSlotPerSpear, maxLatestSkewPerSlotPerSpear; // keep track of per slot and per Spear min/max Earliest and latest in the transition for Verify mode.
  
  //initialize the min/max map for all slots
  for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){
    int slot = (*slotItr).first;
    minEarliestPerSlot[slot].meas = 999999.0;
    maxLatestPerSlot[slot].meas = -999999.0;
    minMeanPerSlot[slot].meas = 999999.0;
    maxMeanPerSlot[slot].meas = -999999.0;
    meanSkewPerSlot[slot].meas = 0;
    meanSkewPerSlot[slot].num = 0;
    minEarliestSkewPerSlot[slot].meas = 999999.0;
    maxLatestSkewPerSlot[slot].meas = -999999.0;
    
    // Init per spear data
    for (utl_IPinMLIter pinIter ((*slotItr).second.Begin()); !pinIter.End(); ++pinIter) {
      int chan = (*pinIter).GetBoardChannel();
      if ((chan%8)!=0) // we only want one per spear. 0,8,16,...
        continue;
      
      int slotAndChan = (slot <<16) + chan;
      minEarliestSkewPerSlotPerSpear[slotAndChan].meas = 999999.0;
      maxLatestSkewPerSlotPerSpear[slotAndChan].meas = -999999.0;
    }
    
  }
  
  
  // MAIN ROUTINE
  SkewMap meanSkewPerMode; // keep track of per slot min/max skew for Verify mode.
  for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){
    int slot = (*slotItr).first;
    meanSkewPerMode[slot].meas = 0; // get the mean for the DCO
    meanSkewPerMode[slot].num = 0;
  }
  // Loop thru the cal cases as numerated in CalCases
  for (int iCase=0; iCase < nCalCases; ++iCase) {
    // Set the properties of the current calibration case based on the built-in tables.
    // NOTE: The levels do not vary from case to case in Compare Alignment
    
    theEdgeType     = (CAL_EDGE_TYPE)CalCase[iCase][0]; 
    theEdgePolarity =      (POLARITY)CalCase[iCase][2]; 
    
    thePattern = CalPattern[theEdgeType];
    // Suffix the slice number (below) to get the final sequencer name.
#if CMP_ALIGN_DEBUG_PART_0
    std::cout << "CASE: " << iCase << ", edge type: " << theEdgeType
              << ", polarity: " << theEdgePolarity << ", pattern: " << thePattern << std::endl; 
#endif
    std::string edgeType;
    // There's no difference in these limits between rising and falling.
    // So edgeTypeLimit uses the "H" case as the designated name 
    // for the limit shared by "L" and "H"
    switch (theEdgeType) {
    case(EH):     edgeType = "EH"  ; break;
    case(EL):     edgeType = "EL"  ; break;
      
    case(EH2):    edgeType = "EH2" ; break;
    case(EL2):    edgeType = "EL2" ; break;
    }
    
    std::string rawSkewLogMsg = baseMsg + edgeType + ": raw skew";
#if CMP_ALIGN_DEBUG_PART_0
    snprintf(dlogMsg, sizeof(dlogMsg), ", Edge Polarity: %1d", theEdgePolarity);
    rawSkewLogMsg += ", Pattern: " + thePattern;
    rawSkewLogMsg += dlogMsg;
#endif
    // Loop thru all 16 slices:
#if CMP_ALIGN_DEBUG_PART_0
    // std::cout << std::endl << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
    // std::cout << "Iterating by THE SLICE IDX (16)..." << std::endl;
#endif
    
    transitionData cmpEarliest, cmpLatest;
    double minSkew=999999.0, maxSkew=-999999.0;
    int minSkewCh=0, maxSkewCh=0;
    
    for (theSliceIdx = 0; theSliceIdx < nSlices; ++theSliceIdx) {
      // Initialize the slice and its index
      PinGroupFilter filtGrpBySlice(iPins, GX1_N_CHANS_PER_FBNODE, theSliceIdx);
      utl_IPinML     theSlice(filtGrpBySlice.PinMLGroup());
      // Note:  RESOURCE (but not HWC) is constant because the pattern operates over all pins.
#if CMP_ALIGN_DEBUG_PART_0
      int widthOf1Slice = theSlice.GetNumPins();
      std::cout << "Width of 1 slice is " << widthOf1Slice << std::endl;
      // NOTE: Assumes all pins are uniformly selected. The end user is instructed from
      // selecting arbitrary subsets of channels.  I.e., they must be completre FB node subsets.
#endif
      
#if CMP_ALIGN_DEBUG_PART_0
      std::cout << "Calling Compare Cal generic search app:" << std::endl;
      printPins( theSlice, "Pins in the Slice: ");
      std::cout << "the pattern: "       << thePattern ;
      std::cout << ", the slice index: "   << theSliceIdx ; 
      std::cout << ", the edge polarity: "  << theEdgePolarity << std::endl; 
#endif
      
      
      //set the pins the terminating pins (which the pins that are comparing to SuperSpeed mode)
      int mode=2;
      gx1SuppRef.updateCal(theSlice, mode);
      PinML  theSlicePinML= UTL_GetPinMLFromPgid(theSlice.GetPgid());
      DIGITAL.SetInstrumentMode(theSlicePinML, "GX1:PWRMODE:HIVOLTAGE");
      DIGITAL.SetInstrumentMode(theSlicePinML, "GX1:PWRMODE:HISPEED");
      using namespace LTXC::PHX_GX1::SEG1;  // StgPat FPGA registers.
      gx1SuppRef.setSuperSpeedMode(theSlice);
      //So that the levels gets updated with the SuperSpeed mode
      DIGITAL.SetVih(theSlicePinML, Vih);
      DIGITAL.SetVil(theSlicePinML, 0.0);
      // DIGITAL.SetVoh(theSlicePinML, theCPL);
      // DIGITAL.SetVol(theSlicePinML, theCPH);
      DIGITAL.SetVref(theSlicePinML, Vtt);
      
      // TODO - we need to add a "Cal/Verify" parameter flag to the search app for Compare.
      Error |= GX1_TCal_CompareSearch(theSlice, HWC, thePattern, theSliceIdx, false /* verify */, (bool) theEdgePolarity, offsetResults);
      // Log one slice's worth of results using UnisonDlog,
      // checking the raw compare skew according to the test limits in the .XML SMC+ task file.
      // The test ID is unique to the test setup and/or measurement.
      // For compare deskew, the test ID == the edge type (iCase) under measurement.
      // Note: the channel listing will be by slice.  So not all 192 channels will appear "out of order".
      FloatS1D theAdjustedOffsetResults(offsetResults);
      
      GX1_TCal_GetEarliestAndLatestData(theSlice, cmpEarliest, cmpLatest);
      
      int aSliceIdx=0; // Simultaneously iterate through the search results and pinIter for just one slice
      
      for (utl_IPinMLIter pinIter (theSlice.Begin()); !pinIter.End(); ++pinIter, ++aSliceIdx) {
        // Get slot number and the chan number for calData access.
        theSlot = (*pinIter).GetBoardSlot();
        theChan = (*pinIter).GetBoardChannel();  // Is this a board relative channel number?  TODO
        
        // Get the cal data ready for the current slot
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(theSlot));
        GX1BoardCalData &calData(GX1BoardCalData::reference(instr->getInstrInfo(), InstrCal::FIELD_CAL));
        
        // Get one data value the data corresponding to that channel

        double  cmpFudgeFactorVal=(cmpFudgeFactorPerPin[theChan] *1.0e-12);

        double theAdjustedSkew = theAdjustedOffsetResults[aSliceIdx] - cmpFudgeFactorVal + ( drvToCmpFudgeFactor*1.0e-12);
#if CMP_ALIGN_DEBUG_PART_0
        //snprintf(dlogMsg, sizeof(dlogMsg), "the adjusted raw skew value: %5.4f", theAdjustedSkew );
        snprintf(dlogMsg, sizeof(dlogMsg), "the adjusted raw skew value: %5.4f includes a fudge factor of: %5.4f  ", theAdjustedSkew, cmpFudgeFactorVal + ( drvToCmpFudgeFactor*1.0e-12));
        
        DCV::GenericDlog::DLogTestMessage(1, dlogMsg); 
#endif
        
        int slotAndChan = (theSlot <<16) + theChan;
        
        int firstChanInNode = (theChan&0xfff0);
        int slotAndNode= (theSlot <<16) + firstChanInNode; //0,16,32,...
        
        double transition_LimitLow=-1.0e-9, transition_LimitHigh=1.0e-9;
        
        //cout <<"DriveMean_HS_DH_PerNode = "<<DriveMean_HS_DH_PerNode[slotAndNode]<< " DriveMean_HS_DL_PerNode = "<<DriveMean_HS_DL_PerNode[slotAndNode]<<endl;
        std::ostringstream logMsgVrf;
        logMsgVrf<< "CMP Earliest start of transition. "<<rawSkewLogMsg;
        GenericDlog::DLog( iCase +700000, theSlot, theChan, cmpEarliest[slotAndChan] - cmpFudgeFactorVal + ( drvToCmpFudgeFactor*1.0e-12),
                           EXPECTED_rawSkew, LO_rawSkew, HI_rawSkew, 
                           DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                           logMsgVrf.str().c_str());
        
        std::ostringstream logMsgVrf1;
        logMsgVrf1<< "CMP Latest end of transition.  "<<rawSkewLogMsg;
        GenericDlog::DLog( iCase +700000 +10, theSlot, theChan, cmpLatest[slotAndChan] - cmpFudgeFactorVal + ( drvToCmpFudgeFactor*1.0e-12),
                           EXPECTED_rawSkew, LO_rawSkew, HI_rawSkew, 
                           DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                           logMsgVrf1.str().c_str());
        
        
        dLogPassed = GenericDlog::DLog(
                                       iCase +800000, theSlot, theChan, theAdjustedSkew,
                                       EXPECTED_rawSkew, LO_rawSkew, HI_rawSkew, 
                                       DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                       rawSkewLogMsg.c_str());
        // The data logger knows which file (gx1_TCal.stdf) for Galaxy Examinator to use
        // because it launched this task and has a contract with its subordinates.
        
        calData.timing.by8PinGrpSkewVrf.cmpVrf.accessElement()[theChan].setD(theAdjustedSkew,  iCase); // iCase==0=>EH, EL, EH2, EL2
        
        if (dLogPassed)
          {
            if (minSkew > theAdjustedSkew){
              minSkew = theAdjustedSkew;
              minSkewCh= theChan;
            }
            if (maxSkew < theAdjustedSkew){
              maxSkew=theAdjustedSkew;
              maxSkewCh=theChan;
            }
            // Don't store anything... We're verifying the cal.
          } else {
          allPassed = false;
        }
      } // a slice loop
      
      // restore the slice pins to normal hispeed.
      mode=1;
      gx1SuppRef.updateCal(theSlice, mode);
      DIGITAL.SetInstrumentMode(theSlicePinML, "GX1:PWRMODE:HIVOLTAGE");
      DIGITAL.SetInstrumentMode(theSlicePinML, "GX1:PWRMODE:HISPEED");
      DIGITAL.SetVih(theSlicePinML, Vih);
      DIGITAL.SetVil(theSlicePinML, 0.0);
      DIGITAL.SetVref(theSlicePinML, Vtt);
      
      // Let's see how long it has taken to process one slice (of one case)
    } // the slice loop
    
    double expDeltaSkewLimit = 100.0e-12, minDeltaSkewLimit=0.0, maxDeltaSkewLimit=200.0e-12; // limits for the delta skew within a mode for Verify mode.
    DiagSupportLib::GetTaskLimits("pin2Pin delta skew per Mode", expDeltaSkewLimit, minDeltaSkewLimit, maxDeltaSkewLimit, 0, 0, 0);
    double deltaSkew = maxSkew - minSkew;
    std::ostringstream logMsgVrf3;
    logMsgVrf3 <<" Delta mean skew for All passing Group MinChan="<<minSkewCh<<", MaxChan="<<maxSkewCh<<". ";
    GenericDlog::DLog(
                      2100, theSlot, 0, deltaSkew,
                      expDeltaSkewLimit, TR_NO_FLOAT, maxDeltaSkewLimit, 
                      DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                      logMsgVrf3.str().c_str()); 
  } // case loop

  dlogCmpEPA(iPins, slotNum, skewGrpRise);

  // Return DDSCLK to its normal state.
  DcvUtils::RegWrite(iPins, DDSCSR, DDSCSR_EN_WE | ( 1 << DDSCSR_EN_OFFSET ), 0);
  
  // Stop the pattern.
  GX1DiagPatternLoader::instance()->stop(HWC);
  // Unload the pattern.
  GX1DiagPatternLoader::instance()->unloadPatterns(HWC);
  
  if (allPassed) {
    // only save the cal for this vrf in manufacturing mode.
    if (DiagSupportLib::GetFactoryMode())
      calData.save();//Save the data to file

    return  DCVAPI::DIAGSTATUS_PASS ;
  } else {
    return  DCVAPI::DIAGSTATUS_FAIL ;
  }
}
