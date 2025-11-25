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
//   $Workfile: Dpin96VernierCalibrationIO.h $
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
//   Description:   Dpin96VernierCalibrationIO class is the user interface for
//                  any code wanting extract the vernier calibration data. This
//                  is a pure interface class and contains no implementation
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

#ifndef __DPIN96VERNIECALIBRATIONIO_H__
#define __DPIN96VERNIECALIBRATIONIO_H__

#include "Dpin96VernierCalData.h"

class Dpin96VernierCalibrationIO {
public:
    virtual ~Dpin96VernierCalibrationIO() {}

  // loading the Vernier Cal data from persistency to 
  // the calibration data structure
  virtual void load(unsigned int slot, Dpin96VernierCalData& calData) = 0;

  // save whatever data in the vernier calibration data 
  // structure into persistency
  virtual void unload(unsigned int slot, const Dpin96VernierCalData& calData) = 0;

  //To release all memory
  virtual void clear() = 0;
};

#endif
