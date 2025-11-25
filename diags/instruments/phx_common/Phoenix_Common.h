#pragma once
/*************************************************************************\
* (c) Copyright 2010-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: Phoenix_Common.h
// Created: July 7, 2010
// Description:
//             Definition of classes related to common Phoenix native tests.
//
// History:
//            2010/07/07  -mpb- Created.
//            2013/04/24  -Lew- Changed parent class from DCVBase to DcvTaskBase.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;

class Cpi_LoadPort_Test : public DcvTaskBase
{
public:
  virtual DiagStatus Execute(utl_IPinML const &pinsToTest);
  virtual void TaskSetup(utl_IPinML const &) {}
  virtual void TaskCleanup(utl_IPinML const &) {}
};

// Wrapper for Cpi_LoadPort_Test.  Runs the same diagnostic test case, but
// converts the incoming (Tailor/Tophat) pin list to Clipon pins, so hwtype
// filtering will work correctly.
class Tailor_Cpi_LoadPort_Test : public Cpi_LoadPort_Test
{
public:
  virtual void InitParams(const utl_IPinML& iPins);
  virtual void TaskSetup(utl_IPinML const & iPins);
  virtual DiagStatus Execute(utl_IPinML const &iPins);
  virtual void TaskCleanup(utl_IPinML const & iPins);
  virtual void UpdateCharParams(const utl_IPinML& iPins);
};

class Temp_Sensor_Test : public DcvTaskBase
{
public:
   virtual DiagStatus Execute(const utl_IPinML& pinsToTest);
   virtual void TaskSetup(const utl_IPinML&) {};
   virtual void TaskCleanup(const utl_IPinML &) {};
};

class Data_Seq_Mem_Test : public DcvTaskBase
{
public:
   virtual DiagStatus Execute(const utl_IPinML& pinsToTest);
   virtual void TaskSetup(const utl_IPinML&) {};
   virtual void TaskCleanup(const utl_IPinML &) {};
};

// Wrapper for Data_Seq_Mem_Test.  Runs the same diagnostic test case, but
// converts the incoming (Tailor/Tophat) pin list to Clipon pins, so hwtype
// filtering will work correctly.
class Tailor_Data_Seq_Mem_Test : public Data_Seq_Mem_Test
{
public:
  virtual void InitParams(const utl_IPinML& iPins);
  virtual void TaskSetup(utl_IPinML const & iPins);
  virtual DiagStatus Execute(utl_IPinML const &iPins);
  virtual void TaskCleanup(utl_IPinML const & iPins);
  virtual void UpdateCharParams(const utl_IPinML& iPins);
};

class Internal_Event_Bus_Test : public DcvTaskBase
{
public:
   virtual DiagStatus Execute(const utl_IPinML& pinsToTest);
   virtual void TaskSetup(const utl_IPinML&) {};
   virtual void TaskCleanup(const utl_IPinML &) {};
};

class Dma_Burst_Test : public DcvTaskBase
{
public:
   virtual DiagStatus Execute(const utl_IPinML& pinsToTest);
   virtual void TaskSetup(const utl_IPinML&) {};
   virtual void TaskCleanup(const utl_IPinML &) {};
};

class DutSiteOn : public DcvTaskBase
{
public:
   virtual DiagStatus Execute(const utl_IPinML& pinsToTest);
   virtual void TaskSetup(const utl_IPinML&) {};
   virtual void TaskCleanup(const utl_IPinML &) {};
};

class  Pll_Status_Test : public DcvTaskBase
{
public:
   virtual DiagStatus Execute(const utl_IPinML& iPins);
   virtual void TaskSetup(const utl_IPinML&) {};
   virtual void TaskCleanup(const utl_IPinML &) {};
};
