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
// Module: WDSP_GeneratorCal.cpp
//
// Purpose: Calibrate the SGMA Generator to be used with the factory only,
// test bench setup verifies. Requires a SGMA Generator and NRP power sensor
// (NRP6A is used at the factory).
//
// History:
//          05/11/2020 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_GeneratorCal.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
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


using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::WDSP_DIG;

namespace {
  bool fileExists(const std::string& filename)
  {
    struct stat buf;
    if (stat(filename.c_str(), &buf) != -1)
      return true;
    return false;
  }
}

LTXC::DCVAPI::DiagStatus WDSP_GeneratorCal::Execute(const utl_IPinML& iPins)
{
  bool testPassed = true;
  bool isSim = Core::TesterBusIf::isSimMode(); 
  int genSlot(194); 
  double freqStart(10.0e6);
  double freqStop(6.0e9);
  double freqStep(1.0e6);
  double level(4.0); // 4 dBm
  std::map<double,double> calFactors; // stores the setting - measured delta  
  const Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());
  int WdspSlot = gRsrc.getFirstResourceItem().getSlotId(); // Wdsp slot is irrelevant, just used for dlog

  double expect = 0.0;
  double loLim  = 0.0;
  double hiLim  = 0.0;
  int verbose(0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("GeneratorSlot", genSlot);
  DiagSupportLib::GetCharParameter("FreqStart", freqStart);
  DiagSupportLib::GetCharParameter("FreqStop", freqStop);
  DiagSupportLib::GetCharParameter("FreqStep", freqStep);
  DiagSupportLib::GetCharParameter("Level", level);
  DiagSupportLib::GetTaskLimits("Generator_dBm", expect, loLim, hiLim, 0.0, 0.0, 0.0);

  DCV::GenericDlog::useRegistry(WDSP_cal_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  ViSession handle = 0;
  std::string genSerialNum;
  ViStatus status = WDSPDcvUtil::rssgsInit(genSlot, handle, genSerialNum);
  if ((status != VI_SUCCESS) && (!isSim)) { 
    GenericDlog::DLogFailMessage(WdspSlot, 0, 99999, "", "Failed to initialize the SGMA Generator");
    return DCVAPI::DIAGSTATUS_FAIL;
  }
   
  rssgs_ConfigureIQ(handle, VI_FALSE, VI_FALSE); // Modulation Off
  rssgs_SetROSCSource(handle, RSSGS_SOURCE_EXT); // External Ref On  
  rssgs_SetRFState(handle, VI_TRUE); // Turn Output On

  std::ofstream calFile;  
  std::stringstream filePath;  
  filePath  << "/opt/ltx/testers/" << SYS.GetTesterName() << "/calfiles/SGMA_Cal_SN" << genSerialNum;
    
  // Initialize Power Meter
  PowerMeter powerMeter;
  powerMeter.Open();

  for(double freq(freqStart); freq <= freqStop; freq += freqStep)
  {
    // Program the Src
    rssgs_SetFrequencyAndLevel(handle, freq, level);
    usleep(5000); //  5ms settling delay
    powerMeter.Measure(level, freq);
    double result;
    powerMeter.Read(result);
    calFactors[freq] = level - result; // Store Programmed - Measured Value
    if (verbose) std::cout << "Freq: " << freq << " Uncalibrated result: " << result << std::endl;
    int testId = (level*10e3) + (freq/1e6); 
    std::stringstream comment;
    comment << "Frequency: " << (freq/1e6) << "MHz Level: " << level << "dBm";
    testPassed &= DCV::GenericDlog::DLog(
        testId, 
        WdspSlot,
        0,
        result,
        expect,
        loLim,
        hiLim,
        DCV::DLOG_SCALE_AUTO,
        DCV::DLOG_UNIT_DBM,
        comment.str().c_str(),
        DCV::DlogDefaultPrecision,
        DCV::STDF_RATIO_LINEAR );
  }

  // Turn down source and close connections
  rssgs_SetFrequencyAndLevel(handle, 1000000, -120);
  // Turn Output Off
  rssgs_SetRFState(handle, VI_FALSE);
  rssgs_close(handle);
  powerMeter.Close();

  // If cal passed, save calfile
  if (testPassed){
    // If calfile already exists, create a backup 
    if(fileExists(filePath.str())){
        std::stringstream backupPath;
        backupPath << filePath.str() << "_Backup";
        rename(filePath.str().c_str(), backupPath.str().c_str());
    }
    calFile.open(filePath.str());
    for (auto x: calFactors)
      calFile << x.first << "   " << x.second << std::endl;
    calFile.close();
 }
 // If cal failed, save as "failed" file
  else {
    filePath << "_Failed";
    calFile.open(filePath.str());
    for (auto x: calFactors)
      calFile << x.first << "   " << x.second << std::endl;
    calFile.close();
  }

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_GeneratorCal::TaskCleanup(const utl_IPinML& iPins)
{
}

