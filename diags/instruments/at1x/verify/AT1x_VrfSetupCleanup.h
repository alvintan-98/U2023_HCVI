// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Anthony Thongkham
// Date: November 17, 2016
// File: AT1x_VrfSetupCleanup.h
// Description: AT1x_VrfSetupCleanup DCV header file
//

#pragma once

#include "dev/DcvTaskBase.h"

class utl_IPinML;

class AT1x_VrfSetup : public LTXC::DCVAPI::DcvTaskBase 
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

class AT1x_VrfCleanup : public LTXC::DCVAPI::DcvTaskBase 
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

