//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 10/12/05 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: UT_VernierCalLoadUnload.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          Oct, 12, 2005
//
//   Author:        Hanna Cai
//
//   Description:   UT_VernierCalLoadUnload.cpp loads a vernier cal file 
//                  and writes the content into the EEPROM
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   10/12/05 1.0	   hcai	   Created
//
//=============================================================================

#include <memory>       //for unique_ptr
#include <iostream>
#include <string>
#include "Dpin96VernierCalibrationEEPROMIO.h"
#include "Dpin96VernierCalibrationFileIO.h"

const int pass = 0;
const int fail = 1;

const std::string _VernierCalFilePath = "/tools/unitTestSupportFiles";

using namespace std;

int main(int argc, char** argv){
  int status = pass;
  //assuming we are dealing with the first slot.
  unsigned long module = 0;
  unsigned long slot = 0;
  string Diamond_ENV = getenv("DMD");
  string VernierCalFilePath = Diamond_ENV + _VernierCalFilePath;
  unique_ptr<Dpin96VernierCalibrationFileIO> pFileIO(new Dpin96VernierCalibrationFileIO());
  unique_ptr<Dpin96VernierCalibrationEEPROMIO> pEEPROM(new Dpin96VernierCalibrationEEPROMIO());
  pFileIO->setCalFilePath(VernierCalFilePath);
  Dpin96VernierCalData calData_from_file;
  Dpin96VernierCalData calData_from_EEPROM;
  cout << "Welcome to Vernier calibration data loading and unloading!" << endl;
  //using the FILEIO object to load the data from file to the data 
  //structure
  cout << "Loadding data from file..." << endl;
  pFileIO->load(module, slot, calData_from_file);
  //print out the content of this data object
  cout << "Data read from cal file:" << endl;
  //calData_from_file.display();
  //write the calibration data into the EEPROM
  cout << "writing data to the EEPROM..." << endl;
  pEEPROM->unload(module, slot, calData_from_file);
  //read it back from the EEPROM
  cout << "Reading data back from the EEPROM..." << endl;
  pEEPROM->load(module, slot, calData_from_EEPROM);
  cout << "Data read from EEPROM" << endl;
  //calData_from_EEPROM.display();
  //check to see if the data structure contains the same data
  if(calData_from_EEPROM == calData_from_file){
    status = pass;
    cout << "UT_VernierCalibration PASSED!" << endl;
  }else{
    status = fail;
    cout << "UT_VernierCalibration FAILED!" << endl;
  }

  return status;
}
