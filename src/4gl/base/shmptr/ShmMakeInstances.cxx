//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmMakeInstances.cxx
// Created: Aug 5, 2004
//  
// Description:
//    This file contains the instance creators for all the shared memory
// management classes that make different subclasses under different conditions.
//

#include "VMemory/VirtualManagers.hxx"
#include "ShmDebug/DbgManagers.hxx"

#include "VMemory/VMemory.hxx"

#include <envdebug/ENVDebugOption.hxx>


void BaseSegmentManager::MakeInstance()
{
  if (instance != NULL) return;

  if (using_VMemory())
    instance = new VirtSegmentManager();
  else if (ENVDebugOptionCallback::OptionsAreInitialized())
    // if we have initialized any of our debug options then make debug managers
    instance = new DbgSegmentManager();
  else
    instance = new ShmSegmentManager();
}


void BaseFreeManager::MakeInstance()
{
  if (instance != NULL) return;

  if (using_VMemory())
    instance = new VirtFreeManager();
  else if (ENVDebugOptionCallback::OptionsAreInitialized())
    // if we have initialized any of our debug options then make debug managers
    instance = new DbgFreeManager();
  else
    instance = new ShmFreeManager();
}


