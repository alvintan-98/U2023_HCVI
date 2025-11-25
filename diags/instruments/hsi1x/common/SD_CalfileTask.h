#pragma once
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2018 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Hossein Moghadam
// Module : SD_CalfileTask.h
// Created: 9/13/2018
// Description:
//             Class definition for Calfile Utilities. These will be run as 
//             mandatory tasks.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

// Load default calibration. This is called at the beginning of the Checker flow
class SD_LoadDefaultCal : public LTXC::DCVAPI::DcvTaskBase
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

// Load real calibration. This is called at the beginning of the Calibration flow and the beginning of the verify flow
class SD_LoadCal : public LTXC::DCVAPI::DcvTaskBase
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

// Save Calibration. This is called at the end of the Calibration flow
class SD_SaveCal : public LTXC::DCVAPI::DcvTaskBase
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

// Default CalData in the mainboard EEPROM
class SD_DefaultCalInEeprom : public LTXC::DCVAPI::DcvTaskBase
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

// Load CalData from file to EEPROM
class SD_LoadCalFromFileToEeprom : public LTXC::DCVAPI::DcvTaskBase
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

// Save CalData from file to EEPROM
class SD_SaveCalFromEepromToFile : public LTXC::DCVAPI::DcvTaskBase
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

