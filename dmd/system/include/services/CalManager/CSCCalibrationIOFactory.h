#pragma once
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
//   $Workfile: CSCCalibrationIOFactory.h $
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
//   Description:   CSCCalibrationIOFactory manages calibration IO objects
//                  so that the client does not need to know what kind of
//                  persistency that the calibration data is being stored
//                  on or retrieved from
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

#ifndef __CSCCALIBRATIONIOFACTORY_H__
#define __CSCCALIBRATIONIOFACTORY_H__

#include "Dpin96VernierCalibrationIO.h"
#include "InterModuleCalReader.h"
#include "InterSlotCalReader.h"
#include "InterconnectCalReader.h"
#include "Dpin96AcCalReader.h"

class CSCCalibrationIOFactory{
public:
  enum PersistencyType{
    EEPROM,
    FILE
  };

    // Calibration mode enum
    enum CalMode{
        NoCal,
        InterconnectCal
    };

    static void setCalMode(CalMode calibrationMode){
        m_calMode = calibrationMode;
    }

  // get the instance of the factory object
  static CSCCalibrationIOFactory* getInterface();

  //function to return a vernier calibration IO
  //object.  This object can be used to read in
  //vernier calibration data from persistency or
  //write the data into persistency
  Dpin96VernierCalibrationIO *getVernierCalIO(unsigned int slot);

  // function to get the file reader for the interconnect cal.
  // The Interconnect cal reader is used to read the interconnect
  // calibration cal value for each i/o pin in the system.
  // there is only one interconnect cal file for the system.
  CSC::DMD::CalManager::InterconnectCalReader* getInterconnectCalReader ( );


  // function to get the file reader for the module cal.
  // The Module cal reader is used to read the Module
  // calibrations
  // There is only one module cal file for the system.
  CSC::DMD::CalManager::InterModuleCalReader*
      getModuleCalReader ( );

  // function to get the file reader for the inter slot cal.
  // The slot cal reader is used to read the slot
  // calibrations
  // There is only one slot cal file for the system.
  CSC::DMD::CalManager::InterSlotCalReader*
      getSlotCalReader ( );

  CSC::DMD::CalManager::Dpin96AcCalReader *getDpin96AcCalReader(int slot,
			     Dpin96AcCalNvmContainer& dpin96AcCALNvmContainer,
			     CSC::DMD::teVenusType venusType = CSC::DMD::keVenus2R3 );

  const std::string& getCalFilePath();

  void clear();

  virtual ~CSCCalibrationIOFactory();

private:
  typedef std::vector <  Dpin96VernierCalibrationIO* > LISTOFVERNIERCALIO;

  static CSCCalibrationIOFactory* m_pFactory;

    static CalMode m_calMode;

  std::string m_CalFilePath;

  CSCCalibrationIOFactory();

  //helper function used to find the cal file path
  void establishCalFilePath ( );

  // create the cal directory that is host dependent
  void formDmdCalFilePath ( std::string& calDir,
			    bool checkIfReadable = true);

  //tell the factory which types of persistency
  //was decided upon
  LISTOFVERNIERCALIO m_ListOfVernierCalIO;
};

#endif
