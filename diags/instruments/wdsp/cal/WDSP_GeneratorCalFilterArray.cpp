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
// Purpose:  Calibrate the SGMA Generator to be used with the factory only,
// test bench setup verifies. Requires a SGMA Generator, NRP power
// sensor (NRP6A is used at the factory), and the Filter Array setup.
//
// History:
//          09/21/2020 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "system/diag/SYSTEMDiag.h"                   // for SYSTEMDIAG
#include "DiagCommonSupport.h"            // for mathConstants
#include "DcvDlogControl.h"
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

  //----------------------------------------------------------------------------
  struct FilterFreqLimitsStruct
  {
    int filter;
    double freq;
    double target;
    double loLim;
    double hiLim;

    FilterFreqLimitsStruct(int filter, double freq, double target, double loLim, double hiLim) :
      filter(filter), freq(freq), target(target), loLim(loLim), hiLim(hiLim) {}
  };
}

LTXC::DCVAPI::DiagStatus WDSP_GeneratorCalFilterArray::Execute(const utl_IPinML& iPins)
{
  bool testPassed = true;
  bool isSim = Core::TesterBusIf::isSimMode(); 
  int genSlot(192); 
  double level(4.0); // 4 dBm
  int cbitSlot(0); 
  bool isCal(true);
  bool isCalCheck(false);
  int port(0); // 0 means cal all chans
  int forceChan(0); // 0 means cal all chans
  const char *channelToCal = "All";
  double maxOutputPower(15.0);
  int settlingDelayuS(5000);
  const char *forceChanSel = "All";
  int forceFilterSel(0);
  bool enableChanCheckPrompt(false);  
  bool enableFilterCheckPrompt(false);  
  bool calCompenForAtten(true);  

  const WDSPSupport &suppRef(WDSPSupport::reference());
  bool isDmdx = suppRef.IsDmdx();
  
  const Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());
  int WdspSlot = gRsrc.getFirstResourceItem().getSlotId(); // Wdsp slot is irrelevant, just used for dlog
  typedef std::tuple<int,double,double> calFactorTuple;

  double expect = 0.0;
  double loLim  = 0.0;
  double hiLim  = 0.0;
  int verbose(0);
  bool runAPins(true);
  bool runBPins(true);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  if (isDmdx) {  
    DiagSupportLib::GetCharParameter("RunAPins", runAPins);
    DiagSupportLib::GetCharParameter("RunBPins", runBPins);
  }
  DiagSupportLib::GetCharParameter("Port", port);
  DiagSupportLib::GetCharParameter("Chan", channelToCal);
  // Bug in GetCharParam with String variables. Need to immediately copy the 
  // value after calling GetCharParam
  StringS chanToCal(channelToCal);
  DiagSupportLib::GetCharParameter("GeneratorSlot", genSlot);
  DiagSupportLib::GetCharParameter("Level(dBm)", level);
  if (isDmdx)
    DiagSupportLib::GetCharParameter("CbitSlot_DMDx", cbitSlot);
  else
    DiagSupportLib::GetCharParameter("CbitSlot_PAx", cbitSlot);
  // Allow to override OVI slot with env variable
  if (getenv("WDSP_CBIT_SLOT")) {
    int cbitSlotOverride = std::stoi(getenv("WDSP_CBIT_SLOT"));
    if (cbitSlotOverride != cbitSlot)
      cbitSlot = cbitSlotOverride;
  }
  
  DiagSupportLib::GetCharParameter("isCal", isCal);
  DiagSupportLib::GetCharParameter("isCalCheck", isCalCheck);
  DiagSupportLib::GetCharParameter("MaxOutputPower", maxOutputPower);
  DiagSupportLib::GetCharParameter("SettlingDelayuS", settlingDelayuS);
  DiagSupportLib::GetCharParameter("ForceChanSel", forceChanSel); 
  // Bug in GetCharParam with String variables. Need to immediately copy the 
  // value after calling GetCharParam
  StringS chanToForce(forceChanSel);
  DiagSupportLib::GetCharParameter("ForceFilterSel", forceFilterSel);  
  DiagSupportLib::GetCharParameter("EnableChanCheckPrompt", enableChanCheckPrompt);  
  DiagSupportLib::GetCharParameter("EnableFilterCheckPrompt", enableFilterCheckPrompt);  
  DiagSupportLib::GetCharParameter("CalCompenForAtten", calCompenForAtten);
  DiagSupportLib::GetTaskLimits("Generator_dBm", expect, loLim, hiLim, 0.0, 0.0, 0.0);

  DCV::GenericDlog::useRegistry(WDSP_cal_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  // Get OVI Cbits to control Muxes
  // cbits 1(lsb) to 4(msb) will control chan selections
  // cbits 5(lsb) to 8(msb) will control filter selections
  PinML chanCtrlPins;
  PinML filterCtrlPins;
  for (int i(4); i > 0; --i) {
    std::stringstream chanRsrc, filtRsrc;
    chanRsrc << "Slot" << cbitSlot << "_CBIT_" << (i);
    filtRsrc << "Slot" << cbitSlot << "_CBIT_" << (i+4);
    PinML chanPin(chanRsrc.str().c_str());
    PinML filterPin(filtRsrc.str().c_str());
    chanCtrlPins += chanPin;
    filterCtrlPins += filterPin;
  }

  //std::cout << "filterCtrlPins: " << filterCtrlPins << std::endl;
  //std::cout << "chanCtrlPins: " << chanCtrlPins << std::endl;

  ViSession handle = 0;
  std::string genSerialNum;
  ViStatus status = WDSPDcvUtil::rssgsInit(genSlot, handle, genSerialNum);
  if ((status != VI_SUCCESS) && (!isSim)) { 
    GenericDlog::DLogFailMessage(WdspSlot, 0, 99999, "", "Failed to initialize the SGMA Generator");
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  rssgs_ConfigureIQ(handle, VI_FALSE, VI_FALSE); // Modulation Off
  rssgs_SetROSCSource(handle, RSSGS_SOURCE_EXT); // External Ref On  
  rssgs_SetRFState(handle, VI_FALSE); // Turn Output Off    

  // Open calData structure and load cal if in Vrf
  WDSPFactoryCal &calDataRef(WDSPFactoryCal::reference());
  if(!isCal) {
    if (calDataRef.LoadCalFactors(genSerialNum)) 
      std::cout << "Successfully loaded cal from file\n";
    else
      std::cout << "Error: Unable to load cal from file\n";
    //calDataRef.DumpCalData(); 
  }

  // Enable DUT Power supplies. PAx has a physical switch. DMDx needs to enable by software.
  PinML dutSupplyPin;
  if (isDmdx)
  {
    std::stringstream supplyr5vRsrc, supplyp15vRsrc;
    supplyr5vRsrc << "Slot" << cbitSlot << "_R5V_1";
    supplyp15vRsrc << "Slot" << cbitSlot << "_P15V_1";
    PinML supplyr5v(supplyr5vRsrc.str().c_str());
    PinML supplyp15v(supplyp15vRsrc.str().c_str());
    dutSupplyPin = supplyr5v+supplyp15v;
    SYS.EnableDUTPower(dutSupplyPin);
    usleep(100000); // Settling time for DUTPower (100ms)
  }

  // Initialize Power Meter
  PowerMeter powerMeter;
  //std::cout << "Before powerMeter.Open();\n";
  powerMeter.Open();

  if (chanToCal == "All" || chanToCal == "all" || chanToCal == "ALL")
    port = 0;
  else if (chanToCal == "1A" || chanToCal == "1a")
    port = 1;
  else if (chanToCal == "1B" || chanToCal == "1b")
    port = 2;
  else if (chanToCal == "2A" || chanToCal == "2a")
    port = 3;
  else if (chanToCal == "2B" || chanToCal == "2b")
    port = 4;
  else if (chanToCal == "3A" || chanToCal == "3a")
    port = 5;
  else if (chanToCal == "3B" || chanToCal == "3b")
    port = 6;
  else if (chanToCal == "4A" || chanToCal == "4a")
    port = 7;
  else if (chanToCal == "4B" || chanToCal == "4b")
    port = 8;

  if (chanToForce == "All" || chanToForce == "all" || chanToForce == "ALL")
    forceChan = 0;
  else if (chanToForce == "1A" || chanToForce == "1a")
    forceChan = 1;
  else if (chanToForce == "1B" || chanToForce == "1b")
    forceChan = 2;
  else if (chanToForce == "2A" || chanToForce == "2a")
    forceChan = 3;
  else if (chanToForce == "2B" || chanToForce == "2b")
    forceChan = 4;
  else if (chanToForce == "3A" || chanToForce == "3a")
    forceChan = 5;
  else if (chanToForce == "3B" || chanToForce == "3b")
    forceChan = 6;
  else if (chanToForce == "4A" || chanToForce == "4a")
    forceChan = 7;
  else if (chanToForce == "4B" || chanToForce == "4b")
    forceChan = 8;

  for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {   
    //int slot = (*pItr).GetBoardSlot();
    std::vector<calFactorTuple> calFactorVec;    
    int chan = (*pItr).GetBoardChannel();
    int pgid = (*pItr).GetPgid();
    UTL::PinML pinml = UTL_GetPinMLFromPgid(pgid);
    utl_IPinML iPin = UTL_GetInternalPinML(pinml);
    Core::ResourceItem const &rsrcItem(pItr->GetTesterBusResourceItem());
    int relId(rsrcItem.getInstrRelativeId());
    int portNum(relId+1);
    std::stringstream chanUnderTest;
    chanUnderTest << chan;
    if ((relId % 2) == 0) 
      chanUnderTest << "A";
    else
      chanUnderTest << "B";
    
    // Skip APins on dmdx if char param is false
    if (((relId%2) == 0) && (!runAPins))
      continue;

    // Skip BPins on dmdx if char param is false
    if (((relId%2) == 1) && (!runBPins))
      continue;

    bool testPassedCal = true;

    //std::cout << "Port to Cal: " << port << "\tportNum: " << portNum << std::endl;
    if (port != 0) {
      if (port != portNum)
        continue;
    }

    if (enableChanCheckPrompt || (port == 0)) { // May want to disable when looping
      StringS userInput("");
      std::stringstream chanToConnect;
      chanToConnect << "\nConnect the Power Sensor to Chan " << chanUnderTest.str();
      std::cout << chanToConnect.str() << std::endl;

      IO.Print(IO.Stdout, "Press 'Enter' to continue, 'c' to cancel\n");
      IO.Scan(IO.Stdin, "%s", userInput);
      if(userInput == "c" || userInput == "C") {
        std::cout << "Task aborted by user\n";
        return DCVAPI::DIAGSTATUS_FAIL;
      }
    }
    
    std::ofstream calFile;  
    std::stringstream filePath;
    filePath  << "/opt/ltx/testers/" << SYS.GetTesterName() << "/calfiles/SGMA_Cal_SN" << genSerialNum << "_Chan" << chanUnderTest.str();

    for (int test(0); test < 2; ++test) {
      if((test > 0) && (isCal)) {
        continue;
      }

      if((test == 1)){
        isCalCheck = true;
        calCompenForAtten = true;
      }

      // Vector will contain filter, freq, and limits parsed from csv file
      std::vector<FilterFreqLimitsStruct> filterFreqLimits;
      // Open Frequency File    
      std::stringstream freqFilePath;
      std::stringstream freqFileName;
      if (isCal)
        freqFileName << "WDSP_Cal_FocusedFrequencyFile.csv";
      else if (isCalCheck)
        freqFileName << "WDSP_CalChk_FocusedFrequencyFile.csv";
      else
        freqFileName << "WDSP_Ver_FocusedFrequencyFile.csv";

      freqFilePath  << "/opt/ltx/testers/" << SYS.GetTesterName() << "/calfiles/" << freqFileName.str().c_str();

      std::ifstream freqFile(freqFilePath.str());
      // Opening may fail, always check.
      if (!freqFile) { 
        std::cout << "Could not find/open " << freqFilePath.str() << ". Loading default file " << std::endl; 
        std::string file;
        const char *cdEnv = getenv("CUSTOMER_DIR");
        if ( cdEnv ) {
          if (isDmdx)
          {
            // if tester type is DMDx, insert _Dmdx into filename
            freqFileName.seekp(-4, std::ios_base::end); // remove ".csv"
            freqFileName << "_Dmdx.csv"; // add _Dmdx.csv to stringstream
          }
          file = UTL::Plugin::FindPathFile(UTL::Plugin::GetPathFiles(UTL::Plugin::GetDiagnosticTaskPaths("wdsp")), freqFileName.str().c_str());
          //std::cout << "Path: " << file << std::endl;
        }
        // Copy default file from build
        std::ifstream src(file);
        std::ofstream dst(freqFilePath.str());
        dst << src.rdbuf();

        // Try to open again
        freqFile.open(freqFilePath.str());
        if (!freqFile) {
          std::cout << "Error, Could not find/open default file " << freqFilePath.str() << std::endl;   
          return DCVAPI::DIAGSTATUS_FAIL;
        }
      }

      // Read the file and load the data:
      int filter(0);
      double frequency(0);
      std::string ignoreData; // Ignore comments after hiLim      
      getline(freqFile, ignoreData);
      getline(freqFile, ignoreData);
      getline(freqFile, ignoreData);

#if 0 // Will only work if delimited by whitespace
      while (freqFile >> filter >> frequency >> expect >> loLim >> hiLim, getline(freqFile, ignoreData)) {
        filterFreqLimits.push_back(FilterFreqLimitsStruct(filter, frequency, expect, loLim, hiLim));
      }
#else // Will work if delimited by commas
      std::string line;
      std::string temp;
      while(getline(freqFile, line)) {
        std::stringstream tempStream(line);
        getline(tempStream, temp, ',');
        filter = stoi(temp);
        getline(tempStream, temp, ',');
        frequency = stof(temp) * 1e6;
        getline(tempStream, temp, ',');
        expect = stof(temp);
        getline(tempStream, temp, ',');
        loLim = stof(temp);
        getline(tempStream, temp, ',');
        hiLim = stof(temp);
        filterFreqLimits.push_back(FilterFreqLimitsStruct(filter, frequency, expect, loLim, hiLim));
      }
#endif

      // Connect to power meter
      // Connect SMA for channel to test
      WDSPDcvUtil::ConnectSMA(iPin, true/*connect*/);
      int chanMuxSel(portNum);
      if (forceChan != 0) 
        chanMuxSel = forceChan;
      int invertedChanBits = ~(chanMuxSel) & 0xf; 
      if (verbose & 0x2) std::cout << "invertedChanBits = 0x" << std::hex << invertedChanBits << std::dec << std::endl;
      CBIT.Set(chanCtrlPins, invertedChanBits);
      usleep(25000); //  25ms settling delay for the muxes
      rssgs_SetRFState(handle, VI_TRUE); // Turn Output On  

      WDSPFactoryCal::freqMap calData;  
      int prevFilterIdx(-1);  
      for (auto test : filterFreqLimits)
      {
        //if (verbose & 0x4) {
        //  std::cout << test.filter << "\t" 
        //    << test.freq << "\t" 
        //    << test.target << "\t" 
        //    << test.loLim << "\t" 
        //    << test.hiLim << std::endl;
        //}

        if (test.filter != prevFilterIdx) {
          int filterMuxSel(test.filter);
          if (forceFilterSel != 0) 
            filterMuxSel = forceFilterSel;

          // Turn Output Off to avoid hot-switching
          rssgs_SetRFState(handle, VI_FALSE);
          usleep(settlingDelayuS);     
          int invertedFilterBits = ~(filterMuxSel) & 0xf;
          if (verbose & 0x2) std::cout << "invertedFilterBits = 0x" << std::hex << invertedFilterBits << std::dec << std::endl;
          CBIT.Set(filterCtrlPins, invertedFilterBits);
          usleep(25000); //  25ms settling delay for the muxes        
          // Turn Output On
          rssgs_SetRFState(handle, VI_TRUE);

          if (enableFilterCheckPrompt) { // May want to disable when looping
            StringS userInput("");
            std::stringstream chanToConnect;
            chanToConnect << "\nConnect Filter " << filterMuxSel << " to Chan " << chanUnderTest.str();
            std::cout << chanToConnect.str() << std::endl;

            IO.Print(IO.Stdout, "Press 'Enter' to continue, 'c' to cancel\n");
            IO.Scan(IO.Stdin, "%s", userInput);
            if(userInput == "c" || userInput == "C") {
              std::cout << "Task aborted by user\n";
              return DCVAPI::DIAGSTATUS_FAIL;
            }
          }
          // Get calFactors for current filter
          if (!isCal)
            calData = calDataRef.GetFreqCalFactors(portNum, test.filter);
          prevFilterIdx = test.filter;
        }

        // Program the Src
        double levelToProgram(level);
        if (calCompenForAtten && (isCal || isCalCheck))
          levelToProgram += test.target;
        double calFactor(0);
        if (!isCal && !isCalCheck) {
          calDataRef.GetSourceCalFactor(calData, test.freq, calFactor, 0);
          levelToProgram += calFactor;
        }
        // Limit max output to 15 dBm
        if (levelToProgram > maxOutputPower) {
          levelToProgram = maxOutputPower;
          if (!isCal && !isCalCheck)
            std::cout << "Warning: Generator level exceeds MaxOutputPower " << maxOutputPower <<  " dBm. Level is set to " << levelToProgram << " dBm" << std::endl;
        }
        rssgs_SetFrequencyAndLevel(handle, test.freq, levelToProgram);
        usleep(settlingDelayuS); //  5ms settling delay
        powerMeter.Measure(levelToProgram, test.freq);
        double result;
        powerMeter.Read(result);
        double dlogVal(result);
        if (isCal || isCalCheck){
          dlogVal = levelToProgram - result;        
          if (isCal)
            calFactorVec.push_back(calFactorTuple(test.filter, test.freq, (levelToProgram - result))); 
//          if ((verbose & 0x1) == 0x1) std::cout << "Freq: " << test.freq << " Uncalibrated result: " << result << std::endl;
        }
        if (verbose & 0x1) std::cout << "Programmed Level: " << levelToProgram << "\tMeasured Level: " << result << std::endl;
        int testId = (test.filter*10e5) + (test.freq/1e4); 
        if (isCalCheck)
          ++testId;
        std::stringstream comment;
        comment << "Filter: " << test.filter << " Frequency: " << (test.freq/1e6) << "MHz Level: " << level << "dBm";
        if(isSim)
          dlogVal = test.target;
        testPassedCal &= DCV::GenericDlog::DLog(
            testId, 
            WdspSlot,
            chan,
            dlogVal,
            test.target,
            test.loLim,
            test.hiLim,
            DCV::DLOG_SCALE_AUTO,
            DCV::DLOG_UNIT_DB,
            comment.str().c_str(),
            DCV::DlogDefaultPrecision,
            DCV::STDF_RATIO_LINEAR );

        // Compare measured data with saved calData
        if (isCalCheck) {
          double savedCalfactor(0);
          calDataRef.GetSourceCalFactor(calData, test.freq, savedCalfactor, false);
          comment << " Drift";
          double diff(std::abs(dlogVal-savedCalfactor));
          double target(test.target);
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

          if (target <= 30)
            upperLim = lessThan30dB;
          else if (target >= 60)
            upperLim = moreThan60dB;
          else 
          {
            // Offset_desired = Offset1+  ((Freq_desired-Freq1)/(Freq2-Freq1)) * (Offset2-Offset1)                        
            if (target <= 40) {
              upperLim = lessThan30dB + ((target-30)/(40-30)) * (between30and40dB-lessThan30dB);
            }
            else if (target <= 50) {
              upperLim = between30and40dB + ((target-40)/(50-40)) * (between40and50dB-between30and40dB);
            }
            else if (target < 60) {
              upperLim = between40and50dB + ((target-50)/(60-50)) * (moreThan60dB-between40and50dB);
            }
          }

          if (isSim)
            diff = expected;
          testPassedCal &= DCV::GenericDlog::DLog(
              testId+1, 
              WdspSlot,
              chan,
              diff,
              expected,
              TR_NO_FLOAT,
              upperLim,
              DCV::DLOG_SCALE_AUTO,
              DCV::DLOG_UNIT_DB,
              comment.str().c_str(),
              DCV::DlogDefaultPrecision,
              DCV::STDF_RATIO_LINEAR );

        }
        testPassed &= testPassedCal;
      }

      // Turn down source
      rssgs_SetFrequencyAndLevel(handle, 1000000, -120);
      // Turn Output Off
      rssgs_SetRFState(handle, VI_FALSE);

      if (isCal) {
        // If cal passed, save calfile
        if (testPassedCal){
          // If calfile already exists, create a backup 
          if(fileExists(filePath.str())){
            std::stringstream backupPath;
            backupPath << filePath.str() << "_Backup";
            rename(filePath.str().c_str(), backupPath.str().c_str());
          }
        }
        // If cal failed, save as "failed" file
        else {
          filePath << "_Failed";
        }

        calFile.open(filePath.str());
        std::cout << "Saving CalFactors to file " << filePath.str() << std::endl;;
        calFile << "Filter\tFrequency\tCalFactor" << std::endl;
        for (auto t: calFactorVec) {
          calFile << std::get<0>(t) << "\t" 
            << std::get<1>(t) << "\t" 
            << std::get<2>(t) << std::endl;
        }
        calFile.close();
      }
      testPassedCal = true; // Reset status
      // Revert back to cal
      if((test == 1)){
        isCalCheck = false;
      }
    } // for test loop
  } // Pin Loop

  // Disable DUT power supplies
  if (isDmdx)
  {
    SYS.DisableDUTPower(dutSupplyPin);
    usleep(100000); // Settling time for DUTPower (100ms)
  }
  // Close Connections
  rssgs_close(handle);
  powerMeter.Close();

  CBIT.Close(chanCtrlPins);    
  CBIT.Close(filterCtrlPins);

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_GeneratorCalFilterArray::TaskCleanup(const utl_IPinML& iPins)
{
}

