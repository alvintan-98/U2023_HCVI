// Copyright (C) Cohu Inc. 2019
//               All Rights Reserved
// Author: Anthony Thongkham
// Date: Sep 24, 2019
// File: THORUtility.cpp
// Description: THOR DCV utility description file
//

#include <iostream>
#include "thor_driver/ThorDCV/thordcv.h"
#include "thor_driver/ThorDCVAuto/thordcvauto.h"
#include "THORUtility.h"
#include "THORCommonTestIDRegistry.h"      // for localRegistry[]
#include "dev/DcvApiDiagSupport.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "thor_driver/Support/HPRF_HWSupport.h"
#include "thor_driver/Support/HPRF_AppSupport.h" 

using namespace DCV;
using namespace LTXC;
using namespace LTXC::HPRF_HWSUPPORT;
using namespace LTXC::HPRF_APPSUPPORT;

const int MAX_SWITCHES(3);

// NOTE: Moved the following table to /vobs/source/plugins/rf_options/thor/adriver/thor_driver/ThorDCVAuto/thordcvauto.cpp as static method on class ThorDCVAuto
// 
// struct TestPins {
//   std::string thorEnable;
//   std::string srcHp;
//   std::string srcLp;
//   std::string measA;
//   std::string measB;
// };

// /*
//   ThorEnable = ("Slot2_CBIT_1 +Slot2_CBIT_2 +Slot2_CBIT_3 +Slot2_CBIT_4"),
//   Src_HP    =  ("Slot228_RF_1 +Slot228_RF_5 +Slot228_RF_11+Slot228_RF_15"),
//   Src_LP    =  ("Slot228_RF_17+Slot228_RF_21+Slot228_RF_27+Slot228_RF_31"),
//   Meas_A    =  ("Slot228_RF_3 +Slot228_RF_7 +Slot228_RF_9 +Slot228_RF_13"),
//   Meas_B    =  ("Slot228_RF_19+Slot228_RF_23+Slot228_RF_25+Slot228_RF_29")
// */

// // 4 enclosures of pins in Smc+ which is equivalent to 4 sites in application program
// TestPins enclosureTestPins[MAX_RACKS * MAX_ENCLOSURES] = {
//   // Rack 1
//   {"THOR_ENABLE_NA", "Slot228_RF_1",  "Slot228_RF_17", "Slot228_RF_3",  "Slot228_RF_19"},
//   {"THOR_ENABLE_NA", "Slot228_RF_5",  "Slot228_RF_21", "Slot228_RF_7",  "Slot228_RF_23"},
//   {"THOR_ENABLE_NA", "Slot228_RF_11", "Slot228_RF_27", "Slot228_RF_9",  "Slot228_RF_25"},
//   {"THOR_ENABLE_NA", "Slot228_RF_15", "Slot228_RF_31", "Slot228_RF_13", "Slot228_RF_29"},
//   // Rack 2 
//   {"THOR_ENABLE_NA", "Slot229_RF_26", "Slot229_RF_18", "Slot229_RF_28", "Slot229_RF_20"},
//   {"THOR_ENABLE_NA", "Slot229_RF_30", "Slot229_RF_22", "Slot229_RF_32", "Slot229_RF_24"},
//   {"THOR_ENABLE_NA", "Slot229_RF_12", "Slot229_RF_4",  "Slot229_RF_10", "Slot229_RF_2" },
//   {"THOR_ENABLE_NA", "Slot229_RF_16", "Slot229_RF_8",  "Slot229_RF_14", "Slot229_RF_6" }
// };

// void setDcvTestPins(ThorRF & THORRF, int enclosureNum)
// {
//   const TestPins & testPins(enclosureTestPins[enclosureNum - 1]);
//   THORRF.setOperationMode(SmcMode, enclosureNum);
//   THORRF.setThorEnablePins(testPins.thorEnable);
//   THORRF.setSrcHpPins(testPins.srcHp);
//   THORRF.setSrcLpPins(testPins.srcLp);
//   THORRF.setMeasAPins(testPins.measA);
//   THORRF.setMeasBPins(testPins.measB);
// }

// Start of THORSetup

void THORSetup::InitParams() // Used to initialize Task data
{
  // characterization parameters added here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

  // allow user to force a copy of the THOR_CALCFG.csv file. By default it is set to false.
  AddCharParameter("CopyThorCalCfgFile", "TRUE = Enable CopyThorCalCfgFile.", BoolS(false));
  copyThorCalCfgFile = false;
}

void THORSetup::TaskSetup() // Hardware setup
{
  // Hardware setup should be done here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
 
  bool foundDiff(false);
  StringS refPartNumber;
  StringS partNumber;
  StringS encString;
  for (int rackIndex = 1; rackIndex <= HPRF_HWSupport::MAX_RACKS; ++rackIndex)
  {
      for (int encIndex = 1; encIndex <= HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK; ++encIndex)
      {
          if (!HPRF_HWSupport::IsEnclosureAlive(rackIndex, encIndex))
              continue;

          int enclosure_index = (encIndex - SITE_1);
          HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
          TIME.Wait(0.01);

          // Read EEPROM
          BoardInfoStruct  boardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1); // DUT_BOARD_I2CBUS_EEP0
          StringS partNumber = boardInfo.Prefix + "-" + boardInfo.PartNumber;
          UnsignedS variation = boardInfo.Variation;    ///< the board variation
          StringS revision =  boardInfo.Revision;       ///< the board revision
          StringS serialNumber = boardInfo.SerialNumber;
          partNumber = partNumber +"-"+ variation;
          if ((rackIndex==1) && (encIndex ==1))
              refPartNumber = partNumber;

          if (refPartNumber != partNumber)
               foundDiff = true;

          encString =  encString + "Thor Rack " + CONV.IntToString(rackIndex) +". Enc " + CONV.IntToString(encIndex) + ". PN " + partNumber + ". SN " + serialNumber +".\n";

      }//encIndex
  }//rackIndex
  if (foundDiff)
  {
      StringS errorString = "Thor Enclosure Part Numbers do not match. Performance will vary. \n" + encString;
      std::cout<< errorString << std::endl;
  }

} 

void THORSetup::DCVTaskExecute() // Used to execute a Task
{
  // Basic task attributes
  if(DCVTrace) {
    cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
    cout << "\tInternalName: " << GetInternalName() << endl;
    cout << "\tExternalName: " << GetExternalName() << endl;
    cout << "\tDescription: " << GetDescription() << endl;
    cout << "\tStdfName: " << GetSTDFName() << endl;
  }

  // Use generic datalogger
  pDatalogger->useRegistry(localRegistry);
  pDatalogger->DLogTestTitle(GetExternalName());
 
  ThorRF &THORRF(*ThorRF::getInstance());
  THORRF.setDcvCbitPins();

  ThorDCV &THORDCV(*ThorDCV::getInstance());
  THORDCV.setFirstResetSwCounterSmc(true);
  THORDCV.setEnableResetSwCounterSmc(false);

  // Copy the THOR_CALCFG.csv from the install package to the calfiles directory
  using namespace boost::filesystem;
  try {
    const path thorPath(THORDCV.getInstallThorCfgPath());
    for (auto pathItr = directory_iterator(thorPath);
      pathItr != directory_iterator();
       ++pathItr)
    {
      if (is_directory(pathItr->path())) {
        // only one version directory
        path installThorCalCfgFile = pathItr->path();
        installThorCalCfgFile += "/THOR_CALCFG.csv";
        path destThorCalCfgFile = std::string(THORRF.getCalFileBasePath());
        destThorCalCfgFile += "THOR_CALCFG.csv";
        // Only copy the THOR_CALCFG.csv file if it doesn't exist in destination directory
        // or the copyThorCalCfgFile parameter is set to true. By default, it is false.
        if (! exists(destThorCalCfgFile) || copyThorCalCfgFile) {
          copy_file(installThorCalCfgFile, destThorCalCfgFile, copy_options::overwrite_existing);
          permissions(destThorCalCfgFile, owner_read|owner_write|group_read|group_write|others_read|others_write);
        }
        break;
      }
    }
  }
  catch (filesystem_error & e)
  {
    std::cerr << e.what() << std::endl;
  }

  // Get slot from the XSeries loadboard (slot 240) to get DCV datalog summary
  LTXC::Core::Resource thorRsrcs("THOR_RF");
  LTXC::Core::SlotRsrcIter slotItr(thorRsrcs);
  int const slot(slotItr.getSlotId());
  pDatalogger->DLogPassMessage(slot, 0, 0, "", "");
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void THORSetup::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
  // Undo your hardware cleanup here. This function will be called in case of a user reset.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void THORSetup::UpdateCharParams() // Used to update Char parameters
{
  // This function is called when the characterization parameters are modified and
  // should be used to validate the input values for the characterization parameters.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

  // CopyThorCalCfgFile parameter
  if( !GetCharParameter ("CopyThorCalCfgFile", copyThorCalCfgFile) ) {
    cout<<"Internal Error: Characaterization Parameter CopyThorCalCfgFile not found" << endl;
  }
}

UDSTASK_CLASS(THORSetup)

// End of THORSetup


// Start of THORChecker

void THORChecker::InitParams() // Used to initialize Task data
{
  // characterization parameters added here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

  AddCharParameter("UseAutoCal", "TRUE (Default) = Enable Auto Calibration.", BoolS(true));
  useAutoCal = true;
}

void THORChecker::TaskSetup() // Hardware setup
{
  // Hardware setup should be done here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
} 

void THORChecker::DCVTaskExecute() // Used to execute a Task
{
  // Basic task attributes
  if(DCVTrace) {
    cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
    cout << "\tInternalName: " << GetInternalName() << endl;
    cout << "\tExternalName: " << GetExternalName() << endl;
    cout << "\tDescription: " << GetDescription() << endl;
    cout << "\tStdfName: " << GetSTDFName() << endl;
  }

  int rackNum(0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Rack", rackNum, 0);
  int enclosureNum(0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Enclosure", enclosureNum, 0);

  ThorRF &THORRF(*ThorRF::getInstance());
  ThorDCVAuto &THORDCVAUTO(*ThorDCVAuto::getInstance());

  // Use generic datalogger
  pDatalogger->useRegistry(localRegistry);
  std::stringstream testTitle;

  // Get slot from the XSeries loadboard (slot 240) to get DCV datalog summary
  LTXC::Core::Resource thorRsrcs("THOR_RF");
  LTXC::Core::SlotRsrcIter slotItr(thorRsrcs);
  int const slot(slotItr.getSlotId());

  if (rackNum < 1 || rackNum > HPRF_HWSupport::MAX_RACKS) {
    std::stringstream errorMsg;
    errorMsg << "Invalid rack number (" << rackNum << "), valid range is 1.." << HPRF_HWSupport::MAX_RACKS;
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }
  if (enclosureNum < 1 || enclosureNum > HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK) {
    std::stringstream errorMsg;
    errorMsg << "Invalid enclosure number (" << enclosureNum << "), valid range is 1.." << HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK;
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }

  testTitle << GetExternalName() << " for Rack " << rackNum << " Enclosure " << enclosureNum;
  pDatalogger->DLogTestTitle(testTitle.str().c_str());

  if (!HPRF_HWSupport::IsEnclosureAlive(rackNum, enclosureNum))
  {
      StringS errorString;
      errorString = "Missing Rack: " + CONV.IntToString(rackNum)+ " Enclosure: " + CONV.IntToString(enclosureNum) +  ". Skipping." ;
      pDatalogger->DLogPassMessage(slot, 0/*chan*/, 0/*testId*/,errorString,"");
      return;
  }

  ThorDCVAuto::SetDcvTestPins(THORRF, rackNum, enclosureNum);
  if (useAutoCal) {
    THORDCVAUTO.Initialize(false);
    if (DCVTrace) std::cout << "Entering DCV Auto Checker " << std::endl;
    THORDCVAUTO.Checker(SITE_1); // only one site is active in SMC+
  } else {
    std::stringstream errorMsg;
    errorMsg << "Manual Cal is not currently supported, Please re-enable AutoCal.";
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }
  THORRF.ShutDown();
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void THORChecker::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
  // Undo your hardware cleanup here. This function will be called in case of a user reset.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void THORChecker::UpdateCharParams() // Used to update Char parameters
{
  // This function is called when the characterization parameters are modified and
  // should be used to validate the input values for the characterization parameters.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

  // UseAutoCal
  if( !GetCharParameter ("UseAutoCal", useAutoCal) ) {
    cout<<"Internal Error: Characaterization Parameter UseAutoCal not found" << endl;
  }
}

UDSTASK_CLASS(THORChecker)

// End of THORChecker

// Start of THORCalibrate

void THORCalibrate::InitParams() // Used to initialize Task data
{
  // characterization parameters added here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

  AddCharParameter("UseAutoCal", "TRUE (Default) = Enable Auto Calibration.", BoolS(true));
  useAutoCal = true;

  AddCharParameter("PlotEnable", "TRUE = Enable Calibration Plots.", BoolS(false));
}

void THORCalibrate::TaskSetup() // Hardware setup
{
  // Hardware setup should be done here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
} 

void THORCalibrate::DCVTaskExecute() // Used to execute a Task
{
  // Basic task attributes
  if(DCVTrace) {
    cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
    cout << "\tInternalName: " << GetInternalName() << endl;
    cout << "\tExternalName: " << GetExternalName() << endl;
    cout << "\tDescription: " << GetDescription() << endl;
    cout << "\tStdfName: " << GetSTDFName() << endl;
  }

  int rackNum(0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Rack", rackNum, 0);
  int enclosureNum(0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Enclosure", enclosureNum, 0);

  ThorRF &THORRF(*ThorRF::getInstance());
  ThorDCVAuto &THORDCVAUTO(*ThorDCVAuto::getInstance());

  // Use generic datalogger
  pDatalogger->useRegistry(localRegistry);
  std::stringstream testTitle;

  // Get slot from the XSeries loadboard (slot 240) to get DCV datalog summary
  LTXC::Core::Resource thorRsrcs("THOR_RF");
  LTXC::Core::SlotRsrcIter slotItr(thorRsrcs);
  int const slot(slotItr.getSlotId());

  if (rackNum < 1 || rackNum > HPRF_HWSupport::MAX_RACKS) {
    std::stringstream errorMsg;
    errorMsg << "Invalid rack number (" << rackNum << "), valid range is 1.." << HPRF_HWSupport::MAX_RACKS;
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }
  if (enclosureNum < 1 || enclosureNum > HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK) {
    std::stringstream errorMsg;
    errorMsg << "Invalid enclosure number (" << enclosureNum << "), valid range is 1.." << HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK;
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }

  testTitle << GetExternalName() << " for Rack " << rackNum << " Enclosure " << enclosureNum;
  pDatalogger->DLogTestTitle(testTitle.str().c_str());

  if (!HPRF_HWSupport::IsEnclosureAlive(rackNum, enclosureNum))
  {
      StringS errorString;
      errorString = "Missing Rack: " + CONV.IntToString(rackNum)+ " Enclosure: " + CONV.IntToString(enclosureNum) +  ". Skipping." ;
      pDatalogger->DLogPassMessage(slot, 0/*chan*/, 0/*testId*/,errorString,"");
      return;
  }

  ThorDCVAuto::SetDcvTestPins(THORRF, rackNum, enclosureNum);
  if (useAutoCal) {
    THORDCVAUTO.Initialize(false);
    if (DCVTrace) std::cout << "Entering DCV Auto Calibration " << std::endl;
    THORDCVAUTO.Calibrate(SITE_1); // only one site is active in SMC+
  } else {
    std::stringstream errorMsg;
    errorMsg << "Manual Cal is not currently supported, Please re-enable AutoCal.";
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }
  THORRF.ShutDown();
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void THORCalibrate::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
  // Undo your hardware cleanup here. This function will be called in case of a user reset.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
  unsetenv("THORPLOT");
}

void THORCalibrate::UpdateCharParams() // Used to update Char parameters
{
  // This function is called when the characterization parameters are modified and
  // should be used to validate the input values for the characterization parameters.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

  // UseAutoCal
  if( !GetCharParameter ("UseAutoCal", useAutoCal) ) {
    cout<<"Internal Error: Characaterization Parameter UseAutoCal not found" << endl;
  // UseAutoCal
  }
}

UDSTASK_CLASS(THORCalibrate)

// End of THORCalibrate

// Start of THORVerify

void THORVerify::InitParams() // Used to initialize Task data
{
  // characterization parameters added here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

  AddCharParameter("UseAutoCal", "TRUE (Default) = Enable Auto Calibration.", BoolS(true));
  useAutoCal = true;

  AddCharParameter("PlotEnable", "TRUE = Enable Verify Plots.", BoolS(false));
}

void THORVerify::TaskSetup() // Hardware setup
{
  // Hardware setup should be done here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
} 

void THORVerify::DCVTaskExecute() // Used to execute a Task
{
  // Basic task attributes
  if(DCVTrace) {
    cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
    cout << "\tInternalName: " << GetInternalName() << endl;
    cout << "\tExternalName: " << GetExternalName() << endl;
    cout << "\tDescription: " << GetDescription() << endl;
    cout << "\tStdfName: " << GetSTDFName() << endl;
  }

  int rackNum(0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Rack", rackNum, 0);
  int enclosureNum(0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Enclosure", enclosureNum, 0);

  ThorRF &THORRF(*ThorRF::getInstance());
  ThorDCVAuto &THORDCVAUTO(*ThorDCVAuto::getInstance());

  // Use generic datalogger
  pDatalogger->useRegistry(localRegistry);
  std::stringstream testTitle;

  // Get slot from the XSeries loadboard (slot 240) to get DCV datalog summary
  LTXC::Core::Resource thorRsrcs("THOR_RF");
  LTXC::Core::SlotRsrcIter slotItr(thorRsrcs);
  int const slot(slotItr.getSlotId());

  if (rackNum < 1 || rackNum > HPRF_HWSupport::MAX_RACKS) {
    std::stringstream errorMsg;
    errorMsg << "Invalid rack number (" << rackNum << "), valid range is 1.." << HPRF_HWSupport::MAX_RACKS;
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }
  if (enclosureNum < 1 || enclosureNum > HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK) {
    std::stringstream errorMsg;
    errorMsg << "Invalid enclosure number (" << enclosureNum << "), valid range is 1.." << HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK;
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }

  testTitle << GetExternalName() << " for Rack " << rackNum << " Enclosure " << enclosureNum;
  pDatalogger->DLogTestTitle(testTitle.str().c_str());

  if (!HPRF_HWSupport::IsEnclosureAlive(rackNum, enclosureNum))
  {
      StringS errorString;
      errorString = "Missing Rack: " + CONV.IntToString(rackNum)+ " Enclosure: " + CONV.IntToString(enclosureNum) +  ". Skipping." ;
      pDatalogger->DLogPassMessage(slot, 0/*chan*/, 0/*testId*/,errorString,"");
      return;
  }

  ThorDCVAuto::SetDcvTestPins(THORRF, rackNum, enclosureNum);
  if (useAutoCal) {
    THORDCVAUTO.Initialize(true);
    if (DCVTrace) std::cout << "Entering DCV Auto Verify " << std::endl;
    THORDCVAUTO.Verify(SITE_1);
  } else {
    std::stringstream errorMsg;
    errorMsg << "Manual Cal is not currently supported, Please re-enable AutoCal.";
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }
  THORRF.ShutDown();
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void THORVerify::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
  // Undo your hardware cleanup here. This function will be called in case of a user reset.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void THORVerify::UpdateCharParams() // Used to update Char parameters
{
  // This function is called when the characterization parameters are modified and
  // should be used to validate the input values for the characterization parameters.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

  // UseAutoCal
  if( !GetCharParameter ("UseAutoCal", useAutoCal) ) {
    cout<<"Internal Error: Characaterization Parameter UseAutoCal not found" << endl;
  }
}

UDSTASK_CLASS(THORVerify)

// End of THORVerify

// Start of THORPCBChecker

void THORPCBChecker::InitParams() // Used to initialize Task data
{
  // characterization parameters added here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void THORPCBChecker::TaskSetup() // Hardware setup
{
  // Hardware setup should be done here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
} 

void THORPCBChecker::DCVTaskExecute() // Used to execute a Task
{
  // Basic task attributes
  if(DCVTrace) {
    cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
    cout << "\tInternalName: " << GetInternalName() << endl;
    cout << "\tExternalName: " << GetExternalName() << endl;
    cout << "\tDescription: " << GetDescription() << endl;
    cout << "\tStdfName: " << GetSTDFName() << endl;
  }

  // Use generic datalogger
  pDatalogger->useRegistry(localRegistry);
  pDatalogger->DLogTestTitle(GetExternalName());

  ThorRF &THORRF(*ThorRF::getInstance());
  ThorDCV &THORDCV(*ThorDCV::getInstance());

  //TODO What Happens if  enclosure 1 is missing
  if (!HPRF_HWSupport::IsEnclosureAlive(/* rackNum */ 1, /* enclosureNum */ 1))
  {
      StringS errorString;
      errorString = "Missing Rack: " + CONV.IntToString(1)+ " Enclosure: " + CONV.IntToString(1) +  ". Skipping." ;
      pDatalogger->DLogPassMessage(1, 0/*chan*/, 0/*testId*/,errorString,"");
      return;
  }
  ThorDCVAuto::SetDcvTestPins(THORRF, /* rackNum */ 1, /* enclosureNum */ 1); // PCB check is only on the first enclosure (or first site)

  THORDCV.Initialize(false);
  THORDCV.PCBChecker();
  THORRF.ShutDown();
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void THORPCBChecker::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
  // Undo your hardware cleanup here. This function will be called in case of a user reset.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void THORPCBChecker::UpdateCharParams() // Used to update Char parameters
{
  // This function is called when the characterization parameters are modified and
  // should be used to validate the input values for the characterization parameters.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

UDSTASK_CLASS(THORPCBChecker)

// End of THORPCBChecker

// Start of THORHarmonic
//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
FloatS HPFreq = 900.1e6;
void THORHarmonic::InitParams()
{
  AddCharParameter("Rack", "Rack Number: 1-2, default 0(All).", IntS(0));
  AddCharParameter("Enclosure", "Enclousure Numbe: 1-4, default 0(All).", IntS(0));
  AddCharParameter("PlotFFT", "FFT plot enable, default false.", BoolS(false));
  AddCharParameter("PlotResults", "Results plot enable, default false.", BoolS(false));
  AddCharParameter("SrcLevelStart", "Source start level.", FloatS(30.0));
  AddCharParameter("SrcLevelStop", "Source step level.", FloatS(45.0));
  AddCharParameter("SrcLevelStep", "Source level step size.", FloatS(1.0));
  AddCharParameter("SaftyPromptOn", "SaftyPrompt option, default true.", BoolS(true));
  AddCharParameter("EnableVNAMeasure", "VNA measure enable, default false.", BoolS(false));
  AddCharParameter("SrcPulseWidth", "Pulse width value.", FloatS(0.05));
  AddCharParameter("SrcHPRFPort", "Select HPRF port.", IntS(1));
  AddCharParameter("HPFreq", " Test Frequency", FloatS(900.1e6));
  AddCharParameter("useEncLimits", "Use the enclosure variation limits. Default is lowest variation.", BoolS(false));
  AddCharParameter("dLogLinear", "Datalog the linear values.", BoolS(false));
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void THORHarmonic::TaskSetup()
{
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also callGNUplotSVed when user presses reset).
void THORHarmonic::TaskCleanup(bool is_reset)
{
    ThorRF& THORRF(*ThorRF::getInstance());
    THORRF.ShutDown();
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void THORHarmonic::UpdateCharParams()
{
    if (!GetCharParameter("Rack", rackNum) || (rackNum < 0) || (rackNum > HPRF_HWSupport::MAX_RACKS))
    {
        cout << "ERROR: Getting Rack Number. Value: " << rackNum << ". Valid values are 0 (All), 1.." << HPRF_HWSupport::MAX_RACKS << "." << endl;
        rackNum = 1;

    }
    if (!GetCharParameter("Enclosure", enclosureNum) || (enclosureNum < 0) || (enclosureNum > HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK))
    {
        cout << "ERROR: Getting Enclosure Number. Value: " << enclosureNum << ". Valid values are 0 (All), 1.." << HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK << "." <<  endl;
        enclosureNum = 1;
    }

    if (!GetCharParameter("PlotFFT", plotFFT))
    {
        cout << "ERROR: Getting PlotFFT Parameter: "    <<  plotFFT  << endl;
        plotFFT = false;
    }

    if (!GetCharParameter("PlotResults", plotResults))
    {
        cout << "ERROR: Getting PlotResults Parameter: "    <<  plotResults  << endl;
        plotResults = false;

    }

    if (!GetCharParameter("SrcLevelStart", srcLevelStart) || (srcLevelStart < 10.0) || (srcLevelStart > 45.0))
    {
        cout << "ERROR: Getting SrcLevelStart Parameter: "    <<  srcLevelStart  << ". Setting to 30.0." << endl;
        srcLevelStart = 30.0;
    }

    if (!GetCharParameter("SrcLevelStop", srcLevelStop) || (srcLevelStop < srcLevelStart) || (srcLevelStop > 45.0))
    {
        cout << "ERROR: Getting SrcLevelStop Parameter: "    <<  srcLevelStop  << ". Setting to 45.0." << endl;
        srcLevelStop = 45.0;
    }

    if (!GetCharParameter("SrcLevelStep", srcLevelStep))
    {
        cout << "ERROR: Getting SrcLevelStep Parameter: "    <<  srcLevelStep  << ". Setting to 1.0." << endl;
        srcLevelStep = 1.0;
    }

    if (!GetCharParameter("SaftyPromptOn", saftyPrompt))
    {
        cout << "ERROR: Getting SaftyPromptOn Parameter: "    <<  saftyPrompt  << ". Setting to true." << endl;
        saftyPrompt = true; 
    }

    if (!GetCharParameter("EnableVNAMeasure", enableVNAMeasure))
    {
        cout << "ERROR: Getting EnableVNAMeasure Parameter: "    <<  enableVNAMeasure  << ". Setting to true." << endl;
        enableVNAMeasure = true; 
    }

    if (!GetCharParameter("SrcPulseWidth", srcPulseWidth))
    {
        cout << "ERROR: Getting SrcPulseWidth Parameter: "    <<  srcPulseWidth  << ". Setting to true." << endl;
        srcPulseWidth = 0.015; 
    }

    if (!GetCharParameter("SrcHPRFPort", HPRFPort) || (HPRFPort < 1) || (HPRFPort > HPRF_HWSupport::MAX_SOURCES_PER_ENCLOSURE))
    {
        cout << "ERROR: Getting Selected HPRT Port Number. Value: " << HPRFPort << ". Valid values are 1.." << HPRF_HWSupport::MAX_SOURCES_PER_ENCLOSURE << "." << endl;
        HPRFPort = 1;
    }

    if (!GetCharParameter(StringS("HPFreq"), (HPFreq)) || (HPFreq < 897.5e6) || (HPFreq > 902.5e6))
    {
        cout << "ERROR: Getting Selected HP Freq. Range 897.5Mhz to 902.5Mhz. Setting to 900.1Mhz"<< endl;
        HPFreq = 900.1e6;

    } 


    if (!GetCharParameter("useEncLimits", useEncLimits))
    {
        cout << "ERROR: Getting Use Enc Limits Parameter: "    <<  useEncLimits  << ". Setting to false." << endl;
        useEncLimits = false; 
    }

    if (!GetCharParameter("dLogLinear", dLogLinear))
    {
        cout << "ERROR: Getting Dlog linear Parameter: "    <<  dLogLinear  << ". Setting to false." << endl;
        dLogLinear = false; 
    }
}


//-----------------------------------------------------------------------------
// This method is where the task is performed.
void THORHarmonic::DCVTaskExecute()
{

    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle(GetExternalName());
    UpdateCharParams();

    LTXC::Core::Resource thorRsrcs("THOR_RF");
    LTXC::Core::SlotRsrcIter slotItr(thorRsrcs);
    int const slot(slotItr.getSlotId());

    if (rackNum < 0 || rackNum > HPRF_HWSupport::MAX_RACKS)
    {
        std::stringstream errorMsg;
        errorMsg << "Invalid rack number (" << rackNum << "), valid range is 1.." << HPRF_HWSupport::MAX_RACKS;
        pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
    }

    if (enclosureNum < 0 || enclosureNum > HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK)
    {
        std::stringstream errorMsg;
        errorMsg << "Invalid enclosure number (" << enclosureNum << "), valid range is 1.." << HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK;
    }
    
    if (HPRFPort < 1 || HPRFPort > HPRF_HWSupport::MAX_SOURCES_PER_ENCLOSURE)
    {
        std::stringstream errorMsg;
        errorMsg << "Invalid HPRF port number (" << HPRFPort << "), valid range is 1.." << HPRF_HWSupport::MAX_SOURCES_PER_ENCLOSURE;
    }

    ThorRF& THORRF(*ThorRF::getInstance());
    THORRF.setDcvCbitPins(); 

    for (rackIndex = 1; rackIndex <= HPRF_HWSupport::MAX_RACKS; ++rackIndex)
    {
        for (encIndex = 1; encIndex <= HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK; ++encIndex)
        {
            //Key of of part number and Variation for limits -10 for old -20 for new (-85dBm at +35) = -120dBc
            BoardInfoStruct boardInfo = ReadThorModuleBoardInfo(encIndex);
            StringS partNumber = boardInfo.Prefix + "-" + boardInfo.PartNumber;
            UnsignedS variation = boardInfo.Variation;    ///< the board variation
            StringS revision =  boardInfo.Revision;       ///< the board revision
            serialNumber = boardInfo.SerialNumber;
            partNumber = partNumber + "-" + CONV.UnsignedToString(variation);
            cout<<"PN: "<< partNumber <<"\tVar: " << variation << "\tRev: " <<  revision <<"\tSN: " << serialNumber <<endl;
            if (HPRF_HWSupport::IsEnclosureAlive(rackIndex, encIndex))
            {
                if (partNumber == "979-1787-10")
                    ver10BoolS = true;
            }
        }// for enc
    }// For rack


    for (rackIndex = 1; rackIndex <= HPRF_HWSupport::MAX_RACKS; ++rackIndex)
    {
        for (encIndex = 1; encIndex <= HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK; ++encIndex)
        {
            if (((rackNum == 0) && (enclosureNum == 0)) || ((rackNum == 0) && (enclosureNum == encIndex)) || ((enclosureNum == 0) && (rackNum == rackIndex)) || ((rackNum == rackIndex) && (enclosureNum == encIndex)))
            {
                if (!HPRF_HWSupport::IsEnclosureAlive(rackIndex, encIndex))
                {
                    StringS errorString;
                    errorString = "Rack: " + CONV.IntToString(rackIndex) + " Enclosure: " + CONV.IntToString(encIndex) +  ". Missing. Skipping.";
                    pDatalogger->DLogPassMessage(slot, 0/*chan*/, 0/*testId*/, errorString, "");
                    continue;
                }

                if (saftyPrompt)
                {
                    StringS prompt = "Is the Harmonics Jig installed on Rack: " + CONV.IntToString(rackIndex) +", Enclosure: " + CONV.IntToString(encIndex); 
                    BoolS userResponse = ThorDCVAuto::PromptYesNo(prompt);
                    if (!userResponse) continue;
                }

                BoardInfoStruct boardInfo = ReadThorModuleBoardInfo(encIndex);
                partNumber = boardInfo.Prefix + "-" + boardInfo.PartNumber;
                UnsignedS variation = boardInfo.Variation;    ///< the board variation
                partNumber = partNumber + "-" + CONV.UnsignedToString(variation);
                serialNumber = boardInfo.SerialNumber;

                //If any enclosures are -10 use -10 limits for all
                //If useEncLimits use current enclosure variation limits
                if (((ver10BoolS) && (!useEncLimits))|| ((useEncLimits) && (partNumber == "979-1787-10")))
                {
                   limitStringInternal = "HPRF_DI_ChkHarmonics_Internal10";
                   limitString = "HPRF_DI_ChkHarmonics10";
                   cout<<"Using -10 Limits." << endl;   //TODO MC Remove
                }
                else
                {
                   limitStringInternal = "HPRF_DI_ChkHarmonics_Internal20";
                   limitString = "HPRF_DI_ChkHarmonics20";
                   cout<<"Using -20 Limits." << endl;
                }

                ThorDCVAuto::SetDcvTestPins(THORRF, rackIndex, encIndex);
                THORRF.Initialize();
                TIME.Wait(3);
                CheckHarmonic(THORRF);
                THORRF.ShutDown();
            } //if enclosure num
            else
            {
                StringS errorString;
                errorString = "Rack: " + CONV.IntToString(rackIndex) + " Enclosure: " + CONV.IntToString(encIndex) +  ". Skipping.";
                pDatalogger->DLogPassMessage(slot, 0, 0, errorString, "");
            }
        } //for encIndex
    } //for rack
} //THORHarmonic::Execute


void THORHarmonic::CheckHarmonic(ThorRF& THORRF)
{


  LTXC::Core::Resource thorRsrcs("THOR_RF");
  LTXC::Core::SlotRsrcIter slotItr(thorRsrcs);
  int const slot(slotItr.getSlotId());

    //Source   Setup the 
    FloatS srcFreq = HPFreq;
    FloatM srcLevel = 6.0;

    //Measure Setup
    FloatM msrLevel = -40.0;
    UnsignedS averages = 512;
    FloatS resBW =1e3;
    FloatM1D timeDomain;

    THOR_PORT msrPin1 = RX1;
    THOR_PORT msrPin2 = TRX1;    //Used for both 2nd and 3rd harmonics on Rev 2 of gig
    //THOR_PORT msrPin3 = TRX2;   //Rev 1 Test Gig for 3rd harmonic
    THOR_PORT srcPin = ThorPortS(HPRFPort-1);

    UnsignedS testID = 0; 
    FloatS  limitTarget, limitLow, limitHigh;
    StringS dLogComment; 



    // Warm Source up
    for (int n = 0; n < 500; ++n)
    {
        THORRF.Source(srcPin, FloatM(40), srcFreq, srcPulseWidth);
        TIME.Wait(0.1);
    }
    // ------------ Safety Check TEST ------------
    msrLevel = 0.0;
    THORRF.Source(srcPin, srcLevel, srcFreq, srcPulseWidth);

    FloatM fundPower = THORRF.Measure(msrPin1, SCALAR, msrLevel, srcFreq, resBW,  averages, RF_DATA_CALIBRATED, timeDomain);
    dLogComment = "Fund. SaftyCheck: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(encIndex)  + ". HPRF" + CONV.IntToString(HPRFPort) + " to TRX1. Level: " + CONV.FloatToString(srcLevel) + " dBm. " + CONV.FloatToString(srcFreq);
    GetTaskLimits("HPRF_DI_ChkFund", limitTarget, limitLow, limitHigh,  0.0, -INFINITY, -100.0);
    bool dLogBool = pDatalogger1->DLog(100, slot, 1, fundPower[SITE_1], limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, dLogComment, 3);     

    StringS plotString = "Fund FFT. Level: " + CONV.FloatToString(srcLevel);
    if (plotFFT)
        PlotFFT(timeDomain[SITE_1], plotString);   

    //Safty. Check fundamental is not on TRX port 
    THORRF.Source(srcPin, srcLevel, srcFreq, srcPulseWidth);
    FloatM testPower = THORRF.Measure(msrPin2, SCALAR, msrLevel, srcFreq, resBW,  averages, RF_DATA_CALIBRATED, timeDomain);
    dLogComment = "TRX. SaftyCheck: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(encIndex)  + ". HPRF" + CONV.IntToString(HPRFPort) + " to TRX1. Level: " + CONV.FloatToString(srcLevel) + " dBm. " + CONV.FloatToString(srcFreq);
    dLogBool = pDatalogger1->DLog(150, slot, 1, testPower[SITE_1], -40, -INFINITY, -30, DLOG_SCALE_NONE, DLOG_UNIT_DBM, dLogComment, 3);   

    //2nd Harmonic Reference measurement
    FloatS refSrcLevel =0.0;
    THORRF.Source(srcPin, refSrcLevel, srcFreq * 2,  srcPulseWidth);
    FloatM ref2Harmonic = THORRF.Measure(msrPin2, SCALAR, msrLevel, srcFreq * 2, resBW, averages, RF_DATA_CALIBRATED, timeDomain);
    dLogComment = "2nd Harm Ref: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(encIndex)  + ". HPRF" + CONV.IntToString(HPRFPort) + " to TRX1. " + CONV.FloatToString(srcFreq);
    GetTaskLimits("HPRF_DI_ChkRef", limitTarget, limitLow, limitHigh,  0.0, -INFINITY, -100.0);
    dLogBool &= pDatalogger1->DLog(200, slot, 1, ref2Harmonic[SITE_1], limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, dLogComment, 3);

    //3rd Harmonic Reference measurement
    THORRF.Source(srcPin, refSrcLevel, srcFreq * 3,  srcPulseWidth);
    FloatM ref3Harmonic = THORRF.Measure(msrPin2, SCALAR, msrLevel, srcFreq * 3, resBW, averages, RF_DATA_CALIBRATED, timeDomain);
    dLogComment = "3rd Harm Ref: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(encIndex)  + ". HPRF" + CONV.IntToString(HPRFPort) + " to TRX1. " + CONV.FloatToString(srcFreq);
    dLogBool &= pDatalogger1->DLog(300, slot, 1, ref3Harmonic[SITE_1], limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, dLogComment, 3);

    if ((dLogBool) || (enableVNAMeasure ))//Safty Check
    {
        msrLevel = -80.0;
        UnsignedS numLevels = (srcLevelStop - srcLevelStart) / srcLevelStep + 1;
        harmArray.Resize(7, numLevels);  //index 0 = level(x-axis), index 1 = 2ndHarm, 2 = 3rdHarm, index 4 = 2ndHarm internal, index 5 = 3rdHarm internal, index 6 = low Limit, index =7 = high limit

        int levelIndex = 0;
        for (FloatS srcLevel = srcLevelStart; srcLevel <= srcLevelStop; srcLevel += srcLevelStep)
        {
            harmArray[0][levelIndex] = srcLevel;

            // ------------ SECOND HARMONIC -----------
            THORRF.Source(srcPin, FloatM(srcLevel), srcFreq, srcPulseWidth);
            FloatM h2 = THORRF.Measure(msrPin2, SCALAR, msrLevel, srcFreq * 2, resBW,  averages, RF_DATA_CALIBRATED, timeDomain);
            harmArray[1][levelIndex] = h2[SITE_1] - (srcLevel + ref2Harmonic[SITE_1]);
            testID = 1000 + levelIndex; 
            dLogComment = "2nd Harmonic. Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(encIndex)  + ". HPRF" + CONV.IntToString(HPRFPort) + " to TRX1. Level: " + CONV.FloatToString(srcLevel) + " dBm. " + CONV.FloatToString(srcFreq);
            GetPWLTaskLimits(limitString, srcLevel, limitTarget, limitLow, limitHigh, -130, -200, -100);

            pDatalogger1->DLog(int(testID), slot, 1, harmArray[1][levelIndex], limitTarget, -INFINITY, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBC, dLogComment, 3);
            if (plotFFT)
            {
                plotString = "2nd Harmonic FFT. Level: " + CONV.FloatToString(srcLevel);
                PlotFFT(timeDomain[SITE_1], plotString);
            }
            if (dLogLinear)
            {
                testID = 1100 + levelIndex; 
                dLogComment = "2nd Harmonic Linear. Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(encIndex)  + ". HPRF" + CONV.IntToString(HPRFPort) + " to TRX1. Level: " + CONV.FloatToString(srcLevel) + " dBm. " + CONV.FloatToString(srcFreq);
                pDatalogger1->DLog(int(testID), slot, 1, MATH.Pow(10, FloatS(harmArray[1][levelIndex]/10)), MATH.Pow(10, FloatS(limitTarget/10)), MATH.Pow(10,FloatS(-200/10)), MATH.Pow(10,FloatS(limitHigh/10)), DLOG_SCALE_PICO, DLOG_UNIT_WATT, dLogComment, 6);
            }

            // ------------ THIRD HARMONIC ------------
            THORRF.Source(srcPin, FloatM(srcLevel), srcFreq, srcPulseWidth);
            FloatM h3 = THORRF.Measure(msrPin2, SCALAR, msrLevel, srcFreq * 3, resBW,  averages, RF_DATA_CALIBRATED, timeDomain);
            harmArray[2][levelIndex] = h3[SITE_1] - (srcLevel + ref3Harmonic[SITE_1]) ;
            testID = 2000 + levelIndex; 
            dLogComment = "3rd Harmonic. Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(encIndex)  + ". HPRF" + CONV.IntToString(HPRFPort) + " to TRX1. Level: " + CONV.FloatToString(srcLevel) + " dBm. " + CONV.FloatToString(srcFreq);
            GetPWLTaskLimits(limitString, srcLevel, limitTarget, limitLow, limitHigh, -130, -200, -100);

            pDatalogger1->DLog(int(testID), slot, 1, harmArray[2][levelIndex], limitTarget, -INFINITY, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBC, dLogComment, 3);
            if (plotFFT)
            {
                plotString = "3rd Harmonic FFT. Level: " + CONV.FloatToString(srcLevel);
                PlotFFT(timeDomain[SITE_1], plotString);
            }

            if (dLogLinear)
            {
                testID = 2100 + levelIndex; 
                dLogComment = "3rd Harmonic Linear. Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(encIndex)  + ". HPRF" + CONV.IntToString(HPRFPort) + " to TRX1. Level: " + CONV.FloatToString(srcLevel) + " dBm. " + CONV.FloatToString(srcFreq);
                pDatalogger1->DLog(int(testID), slot, 1, MATH.Pow(10,FloatS(harmArray[2][levelIndex]/10)), MATH.Pow(10,FloatS(limitTarget/10)), MATH.Pow(10,FloatS(-200/10)), MATH.Pow(10, FloatS(limitHigh/10)), DLOG_SCALE_PICO, DLOG_UNIT_WATT, dLogComment, 6);
            }

            // ------------ INTERNAL SECOND HARMONIC -----------
            THORRF.Source(srcPin, FloatM(srcLevel), srcFreq, srcPulseWidth);
            FloatM hI2 = THORRF.Measure(srcPin, H2, -40, srcFreq, resBW,  averages, RF_DATA_CALIBRATED, timeDomain);
            harmArray[3][levelIndex] = hI2[SITE_1] - srcLevel;
            testID = 3000 + levelIndex; 
            dLogComment = "Internal 2nd Harmonic. Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(encIndex)  + ". HPRF" + CONV.IntToString(HPRFPort) + " to TRX1. Level: " + CONV.FloatToString(srcLevel) + " dBm. " + CONV.FloatToString(srcFreq);
            GetPWLTaskLimits(limitStringInternal, srcLevel, limitTarget, limitLow, limitHigh, -130, -200, -100);

            pDatalogger1->DLog(int(testID), slot, 1, harmArray[3][levelIndex], limitTarget, -INFINITY, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBC, dLogComment, 3);
            if (plotFFT)
            {
                plotString = "2nd Harmonic FFT. Level: " + CONV.FloatToString(srcLevel);
                PlotFFT(timeDomain[SITE_1], plotString);
            }

            if (dLogLinear)
            {
                testID = 3100 + levelIndex; 
                dLogComment = "Internal 2nd Harmonic Linear. Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(encIndex)  + ". HPRF" + CONV.IntToString(HPRFPort) + " to TRX1. Level: " + CONV.FloatToString(srcLevel) + " dBm. " + CONV.FloatToString(srcFreq);
                pDatalogger1->DLog(int(testID), slot, 1, MATH.Pow(10,FloatS(harmArray[3][levelIndex]/10)), MATH.Pow(10,FloatS(limitTarget/10)), MATH.Pow(10,FloatS(-200/10)), MATH.Pow(10, FloatS(limitHigh/10)), DLOG_SCALE_PICO, DLOG_UNIT_WATT, dLogComment, 6);
            }

            // ------------ INTERNAL THIRD HARMONIC ------------
            THORRF.Source(srcPin, FloatM(srcLevel), srcFreq, srcPulseWidth);
            FloatM hI3 = THORRF.Measure(srcPin,H3, msrLevel, srcFreq, resBW,  averages, RF_DATA_CALIBRATED, timeDomain);
            harmArray[4][levelIndex] = hI3[SITE_1] - srcLevel;
            testID = 4000 + levelIndex; 
            dLogComment = "Internal 3rd Harmonic. Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(encIndex)  + ". HPRF" + CONV.IntToString(HPRFPort) + " to TRX1. Level: " + CONV.FloatToString(srcLevel) + " dBm. " + CONV.FloatToString(srcFreq);
            GetPWLTaskLimits(limitStringInternal, srcLevel, limitTarget, limitLow, limitHigh, -130, -200, -100);
            pDatalogger1->DLog(int(testID), slot, 1, harmArray[4][levelIndex], limitTarget, -INFINITY, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBC, dLogComment, 3);

            harmArray[5][levelIndex] = -150;
            harmArray[6][levelIndex] = limitHigh;

            if (plotFFT)
            {
                plotString = "3rd Harmonic FFT. Level: " + CONV.FloatToString(srcLevel);
                PlotFFT(timeDomain[SITE_1], plotString);
            }

            if (dLogLinear)
            {
                testID = 4100 + levelIndex; 
                dLogComment = "Internal 3rd Harmonic Linear. Rack: " + CONV.IntToString(rackIndex) + ". Enclosure: " + CONV.IntToString(encIndex)  + ". HPRF" + CONV.IntToString(HPRFPort) + " to TRX1. Level: " + CONV.FloatToString(srcLevel) + " dBm. " + CONV.FloatToString(srcFreq);
                pDatalogger1->DLog(int(testID), slot, 1, MATH.Pow(10, FloatS(harmArray[4][levelIndex]/10)), MATH.Pow(10, FloatS(limitTarget/10)), MATH.Pow(10,FloatS(-200/10)), MATH.Pow(10, FloatS(limitHigh/10)), DLOG_SCALE_PICO, DLOG_UNIT_WATT, dLogComment, 6);
            }

            if (enableVNAMeasure)
            {
                StringS prompt = "Make VNA Measurement now. Hit 'Y' to continue"; 
                BoolS userResponse = ThorDCVAuto::PromptYesNo(prompt);
            }
            ++levelIndex;
        } //for levelIndex
        THORRF.Source(srcPin,  -100.0,  srcFreq, srcPulseWidth);
        if (plotResults)
            PlotResults(harmArray, ". Harmonics Check. Rack: "+ CONV.IntToString(rackIndex) + ". Enc: " + CONV.IntToString(encIndex) + ". SN: "+ serialNumber +". PN: "+  partNumber +". HPRF"  + CONV.IntToString(HPRFPort) + ". " +  CONV.FloatToString(srcFreq) );
    } //if pass safty
    else
    {
        //Failed Safty test
        std::cout << std::endl << "WARNING: Measured Input Level Too Low. Aborting H2 and H3 Tests." << std::endl;
        std::cout << "Check Test Fixture Connections and Functionality!" << std::endl << std::endl;
    }
}//THORHarmonic::CheckHarmonic


void THORHarmonic::PlotResults(FloatS2D results, StringS plotString)
{
    StringS plotTitle  = getenv("LTX_TESTER") + plotString;
    GNUPlotSV PlotSV("plotResults");
    PlotSV.SetTitle(plotTitle);
    PlotSV.SetXLabel("Level");
    PlotSV.SetYLabel("dBc");
    PlotSV.SetGrid(true);
    PlotSV.SetBinaryDataFileMode(false);
    PlotSV.SetPersist(true);
    StringS1D plotLables(7);
    plotLables[1] = "2ndHarmonic";
    plotLables[2] = "3rdHarmonic";
    plotLables[3] = "Internal2ndHarmonic";
    plotLables[4] = "Internal3rdHarmonic";
    plotLables[5] = "Low Limit";
    plotLables[6] = "High Limit";
    PlotSV.PlotXY(results, plotLables);
    PlotSV.Close();
}

void THORHarmonic::PlotFFT(FloatS1D timeDomain, StringS plotString)
{
    FloatS1D fftArray;
    fftArray = MATH.PowerFFT(timeDomain);
    fftArray = 10.0 * MATH.Log(10.0 * fftArray);
    GNUPlotSV PlotSV("plotfft");
    PlotSV.SetTitle(plotString);
    PlotSV.SetXLabel("Freq");
    PlotSV.SetYLabel("dBm");
    PlotSV.SetBinaryDataFileMode(false);
    PlotSV.SetPersist(true);
    PlotSV.PlotYSeries(0, fftArray);
    PlotSV.Close();
}

BoardInfoStruct THORHarmonic::ReadThorModuleBoardInfo(int encSite)
{
        int enclosure_index = (encSite - SITE_1);
        HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
        TIME.Wait(0.01);
        // Read EEPROM
        BoardInfoStruct  boardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1); // DUT_BOARD_I2CBUS_EEP0
        return boardInfo;
}

UDSTASK_CLASS(THORHarmonic)
// End of THORHarmonic






// Start of THORResetSwitchCounter
void THORResetSwitchCounter::InitParams() // Used to initialize Task data
{
  // characterization parameters added here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void THORResetSwitchCounter::TaskSetup() // Hardware setup
{
  // Hardware setup should be done here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
} 

void THORResetSwitchCounter::DCVTaskExecute() // Used to execute a Task
{
  // Basic task attributes
  if(DCVTrace) {
    cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
    cout << "\tInternalName: " << GetInternalName() << endl;
    cout << "\tExternalName: " << GetExternalName() << endl;
    cout << "\tDescription: " << GetDescription() << endl;
    cout << "\tStdfName: " << GetSTDFName() << endl;
  }

  int rackNum(0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Rack", rackNum, 0);
  int enclosureNum(0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Enclosure", enclosureNum, 0);
  int switchNum(0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Switch", switchNum, 0);
  int resetValue(0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Reset Value", resetValue, 0);

  ThorRF &THORRF(*ThorRF::getInstance());
  ThorDCV &THORDCV(*ThorDCV::getInstance()); 

  // Use generic datalogger
  pDatalogger->useRegistry(localRegistry);
  std::stringstream testTitle;

  // Disclaimer
  UnsignedS attempt = 0;
  if (THORDCV.getFirstResetSwCounterSmc()) {
    // do this once either called from application program or the first site from SMC+
    IO.Print(IO.Stdout, "\nWarning! Resetting Switch Counter can only be done by authorized personnel! \n");
    IO.Print(IO.Stdout, "When unsure, enter 'n' at the next prompt to cancel this operation.\n");
    IO.Print(IO.Stdout, "Answering 'y' means that you are fully responsible to enter accurate information.\n");
    IO.Print(IO.Stdout, "Failing to do so will result in undesired behavior.\n");
    
    StringS userInput("");
    do {
      if (attempt > 0) {
        if (userInput != "y" && userInput != "n") {
          IO.Print(IO.Stdout, "Invalid entry. Please try again.\n");
        }
      }
      IO.Print(IO.Stdout, "Enter 'y' to continue, 'n' to cancel\n");
      TIME.Wait(10e-3);
      IO.Scan(IO.Stdin, "%s", userInput);
      ++attempt;
    } while (userInput != "y" && userInput != "n");
    if (userInput == "y")
      THORDCV.setEnableResetSwCounterSmc(true);
    else 
      THORDCV.setEnableResetSwCounterSmc(false);
    THORDCV.setFirstResetSwCounterSmc(false);
  }

  // Get slot from the XSeries loadboard (slot 240) to get DCV datalog summary
  LTXC::Core::Resource thorRsrcs("THOR_RF");
  LTXC::Core::SlotRsrcIter slotItr(thorRsrcs);
  int const slot(slotItr.getSlotId());

  if (rackNum < 1 || rackNum > HPRF_HWSupport::MAX_RACKS) {
    std::stringstream errorMsg;
    errorMsg << "Invalid rack number (" << rackNum << "), valid range is 1.." << HPRF_HWSupport::MAX_RACKS;
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }
  if (enclosureNum < 1 || enclosureNum > HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK) {
    std::stringstream errorMsg;
    errorMsg << "Invalid enclosure number (" << enclosureNum << "), valid range is 1.." << HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK;
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }
  if (switchNum < 1 || switchNum > MAX_SWITCHES) {
    std::stringstream errorMsg;
    errorMsg << "Invalid switch number (" << switchNum << "), valid range is 1.." << MAX_SWITCHES;
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }

  testTitle << "Reset Switch Counters for Rack " << rackNum << " Enclosure " << enclosureNum << " Switch " << switchNum;
  pDatalogger->DLogTestTitle(testTitle.str().c_str());

  // skip if the enable flag is not set
  if (!THORDCV.getEnableResetSwCounterSmc())
    return;

  if (!HPRF_HWSupport::IsEnclosureAlive(rackNum, enclosureNum))
  {
      StringS errorString;
      errorString = "Missing Rack: " + CONV.IntToString(rackNum)+ " Enclosure: " + CONV.IntToString(enclosureNum) +  ". Skipping." ;
      pDatalogger->DLogPassMessage(slot, 0/*chan*/, 0/*testId*/,errorString,"");
      return;
  }

  ThorDCVAuto::SetDcvTestPins(THORRF, rackNum, enclosureNum);

  const bool prevVerbose(THORRF.getVerboseOutput());
  THORRF.setVerboseOutput(false);
  const BoolM initStatus(THORDCV.Initialize(false)); // don't need to check for cal loading
  THORRF.setVerboseOutput(prevVerbose);

  if (initStatus[SITE_1]) {
    TMResultM result = THORDCV.ResetSwitchCounter(rackNum, enclosureNum, switchNum, resetValue);
    if (result[SITE_1] == TM_PASS)
      pDatalogger->DLogPassMessage(slot, 0, 0, "", "");
    else if (result[SITE_1] == TM_FAIL)
      pDatalogger->DLogFailMessage(slot, 0, 0, "", ""); 
  }

  THORRF.setVerboseOutput(false);
  THORRF.ShutDown();
  THORRF.setVerboseOutput(prevVerbose);
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void THORResetSwitchCounter::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
  // Undo your hardware cleanup here. This function will be called in case of a user reset.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void THORResetSwitchCounter::UpdateCharParams() // Used to update Char parameters
{
  // This function is called when the characterization parameters are modified and
  // should be used to validate the input values for the characterization parameters.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

UDSTASK_CLASS(THORResetSwitchCounter)

// End of THORResetSwitchCounter

// Start of THORDisplaySwitchCounter

void THORDisplaySwitchCounter::InitParams() // Used to initialize Task data
{
  // characterization parameters added here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void THORDisplaySwitchCounter::TaskSetup() // Hardware setup
{
  // Hardware setup should be done here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
} 

void THORDisplaySwitchCounter::DCVTaskExecute() // Used to execute a Task
{
  // Basic task attributes
  if(DCVTrace) {
    cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
    cout << "\tInternalName: " << GetInternalName() << endl;
    cout << "\tExternalName: " << GetExternalName() << endl;
    cout << "\tDescription: " << GetDescription() << endl;
    cout << "\tStdfName: " << GetSTDFName() << endl;
  }

  int rackNum(0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Rack", rackNum, 0);
  int enclosureNum(0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Enclosure", enclosureNum, 0);

  ThorRF &THORRF(*ThorRF::getInstance());
  ThorDCV &THORDCV(*ThorDCV::getInstance()); 

  // Use generic datalogger
  pDatalogger->useRegistry(localRegistry);
  std::stringstream testTitle;

  // Get slot from the XSeries loadboard (slot 240) to get DCV datalog summary
  LTXC::Core::Resource thorRsrcs("THOR_RF");
  LTXC::Core::SlotRsrcIter slotItr(thorRsrcs);
  int const slot(slotItr.getSlotId());

  if (rackNum < 1 || rackNum > HPRF_HWSupport::MAX_RACKS) {
    std::stringstream errorMsg;
    errorMsg << "Invalid rack number (" << rackNum << "), valid range is 1.." << HPRF_HWSupport::MAX_RACKS;
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }
  if (enclosureNum < 1 || enclosureNum > HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK) {
    std::stringstream errorMsg;
    errorMsg << "Invalid enclosure number (" << enclosureNum << "), valid range is 1.." << HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK;
    pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
  }

  testTitle << "Display Switch Counters for Rack " << rackNum << " Enclosure " << enclosureNum;
  pDatalogger->DLogTestTitle(testTitle.str().c_str());

  if (!HPRF_HWSupport::IsEnclosureAlive(rackNum, enclosureNum))
  {
      StringS errorString;
      errorString = "Missing Rack: " + CONV.IntToString(rackNum)+ " Enclosure: " + CONV.IntToString(enclosureNum) +  ". Skipping." ;
      pDatalogger->DLogPassMessage(slot, 0/*chan*/, 0/*testId*/,errorString,"");
      return;
  }
  
  ThorDCVAuto::SetDcvTestPins(THORRF, rackNum, enclosureNum);

  const bool prevVerbose(THORRF.getVerboseOutput());
  THORRF.setVerboseOutput(false);
  const BoolM initStatus(THORDCV.Initialize(false)); // don't need to check for cal loading
  THORRF.setVerboseOutput(prevVerbose);

  if (initStatus[SITE_1]) {
    bool status(true);
    for (int switchNum(1); switchNum <= MAX_SWITCHES; ++switchNum) {
      TMResultM result = THORDCV.DisplaySwitchCounter(rackNum, enclosureNum, switchNum);
      if (result[SITE_1] == TM_FAIL)
        status = false;
    }
    if (status)
      pDatalogger->DLogPassMessage(slot, 0, 0, "", "");
    else
      pDatalogger->DLogFailMessage(slot, 0, 0, "", ""); 
  }

  THORRF.setVerboseOutput(false);
  THORRF.ShutDown();
  THORRF.setVerboseOutput(prevVerbose);
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void THORDisplaySwitchCounter::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
  // Undo your hardware cleanup here. This function will be called in case of a user reset.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void THORDisplaySwitchCounter::UpdateCharParams() // Used to update Char parameters
{
  // This function is called when the characterization parameters are modified and
  // should be used to validate the input values for the characterization parameters.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

UDSTASK_CLASS(THORDisplaySwitchCounter)

// End of THORDisplaySwitchCounter

// Start of THORCleanup

void THORCleanup::InitParams() // Used to initialize Task data
{
  // characterization parameters added here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void THORCleanup::TaskSetup() // Hardware setup
{
  // Hardware setup should be done here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
} 

void THORCleanup::DCVTaskExecute() // Used to execute a Task
{
  // Basic task attributes
  if(DCVTrace) {
    cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
    cout << "\tInternalName: " << GetInternalName() << endl;
    cout << "\tExternalName: " << GetExternalName() << endl;
    cout << "\tDescription: " << GetDescription() << endl;
    cout << "\tStdfName: " << GetSTDFName() << endl;
  }

  // Use generic datalogger
  pDatalogger->useRegistry(localRegistry);
  pDatalogger->DLogTestTitle(GetExternalName());

  // set the default application mode
  ThorRF::getInstance()->setOperationMode(AppMode);
  // set back the default pins for the application program
  ThorRF::getInstance()->setDefaultPins();

  ThorDCV &THORDCV(*ThorDCV::getInstance());
  THORDCV.setFirstResetSwCounterSmc(false);
  THORDCV.setEnableResetSwCounterSmc(false);

  // Get slot from the XSeries loadboard (slot 240) to get DCV datalog summary
  LTXC::Core::Resource thorRsrcs("THOR_RF");
  LTXC::Core::SlotRsrcIter slotItr(thorRsrcs);
  int const slot(slotItr.getSlotId());
  pDatalogger->DLogPassMessage(slot, 0, 0, "", "");
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void THORCleanup::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
  // Undo your hardware cleanup here. This function will be called in case of a user reset.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void THORCleanup::UpdateCharParams() // Used to update Char parameters
{
  // This function is called when the characterization parameters are modified and
  // should be used to validate the input values for the characterization parameters.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

UDSTASK_CLASS(THORCleanup)

// End of THORCleanup

// Start of THORCalPermission

void THORCalPermission::InitParams() // Used to initialize Task data
{
  // characterization parameters added here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void THORCalPermission::TaskSetup() // Hardware setup
{
  // Hardware setup should be done here.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
} 

void THORCalPermission::DCVTaskExecute() // Used to execute a Task
{
    using namespace boost::filesystem;
    // Basic task attributes
    if(DCVTrace) {
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    // Get slot from the XSeries loadboard (slot 240) to get DCV datalog summary
    LTXC::Core::Resource thorRsrcs("THOR_RF");
    LTXC::Core::SlotRsrcIter slotItr(thorRsrcs);
    int const slot(slotItr.getSlotId());

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle(GetExternalName());   // "Cal Setup"

    int rackNum(0);
    DCVAPI::DiagSupportAPI::GetTaskParameter("Rack", rackNum, 0);
    int enclosureNum(0);
    DCVAPI::DiagSupportAPI::GetTaskParameter("Enclosure", enclosureNum, 0);
    if (rackNum < 1 || rackNum > HPRF_HWSupport::MAX_RACKS) {
        std::stringstream errorMsg;
        errorMsg << "Invalid rack number (" << rackNum << "), valid range is 1.." << HPRF_HWSupport::MAX_RACKS;
        pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
    }
    if (enclosureNum < 1 || enclosureNum > HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK) {
        std::stringstream errorMsg;
        errorMsg << "Invalid enclosure number (" << enclosureNum << "), valid range is 1.." << HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK;
        pDatalogger->DLogFailMessage(slot, 0, 0, errorMsg.str().c_str(), "");
    }

    ThorRF &THORRF(*ThorRF::getInstance());
    ThorDCV &THORDCV(*ThorDCV::getInstance()); 

    string calPath = THORRF.getCalFilePath();

    // First test for directory existence.
    if (! exists(calPath) || ! is_directory(calPath)) {
        pDatalogger->DLogFailMessage(slot, 0, 0, "Error:  directory not found", calPath.c_str());
        return;
    }
    // Then, for directory write permission.  Execute permission is needed to
    // create new files.
    bool write_ok = !(access(calPath.c_str(), (X_OK | W_OK)));
    if (! write_ok) {
        pDatalogger->DLogFailMessage(slot, 0, 0, "Error:  directory does not have write permission", calPath.c_str());
        return;
    }

    if (!HPRF_HWSupport::IsEnclosureAlive(rackNum, enclosureNum))
    {
      StringS errorString;
      errorString = "Missing Rack: " + CONV.IntToString(rackNum)+ " Enclosure: " + CONV.IntToString(enclosureNum) +  ". Skipping." ;
      pDatalogger->DLogPassMessage(slot, 0/*chan*/, 0/*testId*/,errorString,"");
      return;
    }

    ThorDCVAuto::SetDcvTestPins(THORRF, rackNum, enclosureNum);
    const bool prevVerbose(THORRF.getVerboseOutput());
    THORRF.setVerboseOutput(false);
    THORDCV.Initialize(false);
    SITE site = THORRF.getEnclosureSite();
    string siteString = static_cast<const char *>(THORRF.getSiteStr());
    string fileName = calPath + THORRF.getThorTIBSerialNumber() + "_"
                      + THORRF.getThorSerialNumber(site)
                      + "_" + siteString;
 
    // Test for existence first.  Non-existent file means write_ok = true;.
    if (exists(fileName) ) {
        bool write_ok = !(access(fileName.c_str(), W_OK));
        if (! write_ok) {
            pDatalogger->DLogFailMessage(slot, 0, 0, "Error:  file does not have write permission", fileName.c_str());
        }
    }
    THORRF.ShutDown();
    THORRF.setVerboseOutput(prevVerbose);

    pDatalogger->DLogPassMessage(slot, 0, 0, "", "");
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void THORCalPermission::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
  // Undo your hardware cleanup here. This function will be called in case of
  // a user reset (and also after normal termination).
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void THORCalPermission::UpdateCharParams() // Used to update Char parameters
{
  // This function is called when the characterization parameters are modified and
  // should be used to validate the input values for the characterization parameters.
  if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

UDSTASK_CLASS(THORCalPermission)

// End of THORCalPermission

