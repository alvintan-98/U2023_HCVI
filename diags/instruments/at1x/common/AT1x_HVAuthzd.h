// Copyright (C) LTX-Credence Corporation 2017
//               All Rights Reserved
// Author: Hossein Moghadam
// Date: September 21, 2017
// File: AT1x_HVAuthzd.h
// Description: AT1x_HVAuthzd DCV header file
//

#pragma once

#include "dev/DcvTaskBase.h"

class utl_IPinML;

class AT1x_HVAuthzdEnable : public LTXC::DCVAPI::DcvTaskBase 
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

class AT1x_HVAuthzdDisable : public LTXC::DCVAPI::DcvTaskBase 
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
}; 
