#pragma once
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: Dpin96VernierCalibrationFileIO.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          Sep, 13, 2005
//
//   Author:        Hanna Cai
//
//   Description:   Dpin96VernierCalibrationFileIO manages the calibration 
//                  data persistency via calibration file
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   09/13/05 1.0	   hcai	   Created
//
//=============================================================================

#ifndef __DPIN96VERNIERCALIBRATIONFILEIO_H__
#define __DPIN96VERNIERCALIBRATIONFILEIO_H__

#include <vector>
#include <string>
#include "Dpin96VernierCalibrationIO.h"
#include "CSCXmlFileReader.h"

class Dpin96VernierCalibrationFileIO : public Dpin96VernierCalibrationIO {
public:
  Dpin96VernierCalibrationFileIO(const std::string& calFilePath);
  Dpin96VernierCalibrationFileIO();
  virtual ~Dpin96VernierCalibrationFileIO();

  virtual void load(unsigned int slot, Dpin96VernierCalData &calData);
  virtual void unload(unsigned int slot, const Dpin96VernierCalData &calData);

  inline void setCalFilePath(const std::string& calFilePath){
    m_sCalFilePath = calFilePath;
  }

  void clear();
  
private:
  // The error reporter
  CSC::DMD::CalManager::DOMTreeErrorReporter *m_errReporter;

  // the path to the calibration files
  std::string m_sCalFilePath;

  // This function writes a set of 128 vernier code to all the vernier ram
  std::vector<csc::UINT32> m_tvecVernierCode; 
  CSC::DMD::CalManager::CSCXmlFileReader* m_pFileReader;
  
  void stringToVernierCodes(const std::string& stringCode, 
                            Dpin96VernierCalData::VernierCodeArray& VernierCodes) const;
  
};

#endif
