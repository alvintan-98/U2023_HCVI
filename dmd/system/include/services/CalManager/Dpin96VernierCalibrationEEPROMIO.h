#pragma once
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 10/06/05 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: Dpin96VernierCalibrationEEPROMIO.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          Oct, 6, 2005
//
//   Author:        Hanna Cai
//
//   Description:   Dpin96VernierCalibrationEEPROMIO manages the calibration 
//                  data persistency via onboard EEPROM memory
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   10/06/05 1.0	   hcai	   Created
//
//=============================================================================

#ifndef __DPIN96VERNIERCALIBRATIONEEPROMIO_H__
#define __DPIN96VERNIERCALIBRATIONEEPROMIO_H__


#include "Dpin96VernierCalibrationIO.h"

class Dpin96VernierCalibrationEEPROMIO : public Dpin96VernierCalibrationIO {
public:

  Dpin96VernierCalibrationEEPROMIO(){}
  virtual ~Dpin96VernierCalibrationEEPROMIO(){}
  // loading the Vernier Cal data from EEPROM persistency to 
  // the vernier cal data structure
  virtual void load(unsigned int slot, Dpin96VernierCalData& calData);
  // save whatever data in the vernier calibration data 
  // structure into EEPROM persistency
  virtual void unload(unsigned int slot, const Dpin96VernierCalData& calData);

  // This function returns true if the calibration data
  // stored at the EEPROM in the specified slot
  // is valid, false if otherwise
  bool isCalValid(unsigned int slot);

  void clear(){}

private:
  //CDPIN96EEPROM* m_pEEPROM;
  static csc::UINT32 m_uiStartAddress;
  static csc::UINT32 m_uiTotalData;
};
#endif
