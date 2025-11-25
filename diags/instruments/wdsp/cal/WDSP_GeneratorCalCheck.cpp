/****************************************************************************\
* (c) Copyright 2020, Cohu, Inc.                                             *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_GeneratorCalCheck.cpp
//
// Purpose: Check the channel consistency by checking the deviation from the
// median value across channels for each frequency and filter and comparing
// that agianst a limit. 
//
// History:
//          12/15/2020 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_GeneratorCal.h"
#include "../common/WDSP_FactoryCalData.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "genericDlog.h"
#include "WDSP_Cal_TestID_Registry.h"
#include "UDSDiagSupport.h" 
#include "rssgs.h"
#include "testerbus/hwaccess/HWContext.h"
#include <cmath>
#include "UnisonPlugin.h"
#include <algorithm>    // std::sort


using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::WDSP_DIG;

LTXC::DCVAPI::DiagStatus WDSP_GeneratorCalCheck::Execute(const utl_IPinML& iPins)
{
  bool testPassed = true;  
  int genSerialNumber(0);
  int genSlot(192);
  std::string genSerialNum;  
  int verbose(0);
  bool runAPins(true);
  bool runBPins(true);

  const WDSPSupport &suppRef(WDSPSupport::reference());
  bool isDmdx = suppRef.IsDmdx();

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("GeneratorSlot", genSlot);
  DiagSupportLib::GetCharParameter("GeneratorSerialNumber", genSerialNumber);
  if (isDmdx) {  
    DiagSupportLib::GetCharParameter("RunAPins", runAPins);
    DiagSupportLib::GetCharParameter("RunBPins", runBPins);
  }
  
  if (!runAPins && !runBPins) {
    throw std::runtime_error("Error: One of the runAPins or runBPins char param must be selected."); 
  }


  const Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());
  int WdspSlot = gRsrc.getFirstResourceItem().getSlotId(); // Wdsp slot is irrelevant, just used for dlog  
  const int MaxFilters(8);

  if (genSerialNumber == 0) {
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(genSlot));
    if (instr)
      std::cout << "Generator Info: " << (*instr) << std::endl;
    else {
      std::cout << "Error: SGS Generator Not Found on slot " << genSlot 
        << ". The Generator must be defined in the unison_config with the correct serial number" << std::endl;
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    Core::InstrumentInfo const &digInfo(instr->getInstrInfo());
    Core::InstrumentId const &digId(digInfo.getId());
    genSerialNum = digId.serialNum();
  }
  else {
    std::stringstream ss;
    ss << genSerialNumber;
    genSerialNum = ss.str();
  }

  DCV::GenericDlog::useRegistry(WDSP_cal_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  // Open calData structure and load cal
  WDSPFactoryCal &calDataRef(WDSPFactoryCal::reference());
  if (calDataRef.LoadCalFactors(genSerialNum)) 
    std::cout << "Successfully loaded cal from file\n";      
  else
    std::cout << "Error: Unable to load cal from file\n";
  //calDataRef.DumpCalData(); 

  for (int filter(1); filter <= MaxFilters; ++filter){

    WDSPFactoryCal::freqMap calData1 = calDataRef.GetFreqCalFactors(1, filter);      
    WDSPFactoryCal::freqMap calData2 = calDataRef.GetFreqCalFactors(2, filter);      
    WDSPFactoryCal::freqMap calData3 = calDataRef.GetFreqCalFactors(3, filter);      
    WDSPFactoryCal::freqMap calData4 = calDataRef.GetFreqCalFactors(4, filter);      
    WDSPFactoryCal::freqMap calData5 = calDataRef.GetFreqCalFactors(5, filter);      
    WDSPFactoryCal::freqMap calData6 = calDataRef.GetFreqCalFactors(6, filter);      
    WDSPFactoryCal::freqMap calData7 = calDataRef.GetFreqCalFactors(7, filter);      
    WDSPFactoryCal::freqMap calData8 = calDataRef.GetFreqCalFactors(8, filter);      
    // Iterate over one of the maps (they should all be the same across
    // channels in terms of freqs and size)
    for(WDSPFactoryCal::freqMap::iterator it = calData1.begin(); it != calData1.end(); ++it) {
      std::vector<double> data;        
      double freq(it->first);
      // Channel order is important for this data. If testing both A and B
      // Pins, they should alternate.
      if (runAPins) {
        data.push_back(calData1[freq]);
        data.push_back(calData3[freq]);
        data.push_back(calData5[freq]);
        data.push_back(calData7[freq]);
      }
      if (runBPins) {
        data.push_back(calData2[freq]);
        data.push_back(calData4[freq]);
        data.push_back(calData6[freq]);
        data.push_back(calData8[freq]);
      }
      // Sort the data and find the median
      std::vector<double> sortedData = data;
      std::sort(sortedData.begin(), sortedData.end());
      double median(0);
      int size(sortedData.size());
      if((size % 2) == 0) {
        median = (sortedData[size/2 - 1] + sortedData[size/2]) / 2;
      }
      else {
        median = sortedData[size/2];
      }
      if (verbose > 1) {
        std::cout << "Calfactors: ";
        for (auto test : data) {
          std:: cout << test << "\t";
        }
      }
      std::cout << std::endl;

      int totalChans(8);
      // Skip APins on dmdx if char param is false
      if (!runAPins)
        totalChans -= 4;
      // Skip BPins on dmdx if char param is false
      if (!runBPins)
        totalChans -= 4;

      for(int chan(0); chan < totalChans; ++chan){
        double val = std::abs(data[chan] - median);
        if (verbose == 1) std::cout << "data[chan]: " << data[chan] << "\tmedian: " << median << "\tval: " << val << std::endl;
        int testId = (filter*10e5) + (freq/1e4) + 1; 
        std::stringstream comment;
        comment << "Filter: " << filter << " Frequency: " << (freq/1e6) << "MHz Delta From Median";
        double upperLim(0.5);
        double expected(0), loLim(0);
        double lessThan30dB(0), between30and40dB(0), between40and50dB(0), moreThan60dB(0);
        if (isDmdx)
        {
          DiagSupportLib::GetTaskLimits("TargetAtten30dB_Dmdx", expected, loLim, lessThan30dB, 0.0, 0.0, 0.0);
          DiagSupportLib::GetTaskLimits("TargetAtten40dB_Dmdx", expected, loLim, between30and40dB, 0.0, 0.0, 0.0);
          DiagSupportLib::GetTaskLimits("TargetAtten50dB_Dmdx", expected, loLim, between40and50dB, 0.0, 0.0, 0.0);
          DiagSupportLib::GetTaskLimits("TargetAtten60dB_Dmdx", expected, loLim, moreThan60dB, 0.0, 0.0, 0.0);
        }
        else
        {
          DiagSupportLib::GetTaskLimits("TargetAtten30dB_Pax", expected, loLim, lessThan30dB, 0.0, 0.0, 0.0);
          DiagSupportLib::GetTaskLimits("TargetAtten40dB_Pax", expected, loLim, between30and40dB, 0.0, 0.0, 0.0);
          DiagSupportLib::GetTaskLimits("TargetAtten50dB_Pax", expected, loLim, between40and50dB, 0.0, 0.0, 0.0);
          DiagSupportLib::GetTaskLimits("TargetAtten60dB_Pax", expected, loLim, moreThan60dB, 0.0, 0.0, 0.0);
        }

        if (median <= 30)
          upperLim = lessThan30dB;
        else if (median >= 60)
          upperLim = moreThan60dB;
        else 
        {
          // Offset_desired = Offset1+  ((Freq_desired-Freq1)/(Freq2-Freq1)) * (Offset2-Offset1)                        
          if (median <= 40) {
            upperLim = lessThan30dB + ((median-30)/(40-30)) * (between30and40dB-lessThan30dB);
          }
          else if (median <= 50) {
            upperLim = between30and40dB + ((median-40)/(50-40)) * (between40and50dB-between30and40dB);
          }
          else if (median < 60) {
            upperLim = between40and50dB + ((median-50)/(60-50)) * (moreThan60dB-between40and50dB);
          }
        }
        
        int dlogChan(0);
        if (runAPins && runBPins) {
          dlogChan = (chan%4) + 1; 
          if (chan <= 3)
            comment << " Chan " << dlogChan << "A";
          else
            comment << " Chan " << dlogChan << "B";
        }
        else {
          dlogChan = chan + 1;
          if (runAPins)
            comment << " Chan " << dlogChan << "A";
          else 
            comment << " Chan " << dlogChan << "B";
        }
        
        testPassed &= DCV::GenericDlog::DLog(
            testId, 
            WdspSlot,
            dlogChan,
            val,
            0.0,
            TR_NO_FLOAT,
            upperLim,
            DCV::DLOG_SCALE_AUTO,
            DCV::DLOG_UNIT_DB,
            comment.str().c_str(),
            DCV::DlogDefaultPrecision,
            DCV::STDF_RATIO_LINEAR );
      } // for chan loop
    } // for freqMap iter
  } // for filter loop

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_GeneratorCalCheck::TaskCleanup(const utl_IPinML& iPins)
{
}
