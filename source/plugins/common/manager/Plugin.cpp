//
// Copyright (C) LTX Corporation 2014
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: Plugin.cpp
// Created: Feb 03, 2014
// Description:
//

#include "dev/PluginManager.h"
#include <stdlib.h>

using namespace LTXC::RunTime;



Plugin::Plugin(const std::string& nm) : name(nm), lastEvent((PluginEvent)-1)
{
  path = PluginManager::GetInstance()->RegisterPlugin(*this);
}


Plugin::~Plugin()
{
}


const std::string& Plugin::GetName() const
{
  return name;
}

LTXC::Cosmos::Mutex& Plugin::GetRunTimeMutex()
{
    return GetRunTimeMutex();
}
const std::string& Plugin::GetTesterName()
{
  static std::string tname;
  bool isInitialized = false;
  if (!isInitialized) {
    const char *tester = getenv("LTX_TESTER");
    if (tester != NULL)
      tname = tester;
    isInitialized = true;
  }

  return tname;
}


const std::string& Plugin::GetPath()
{
  return path;
}
	
PluginEvent Plugin::GetLastEvent() const
{
  return lastEvent;
}

void Plugin::SetLastEvent(PluginEvent event)
{
  lastEvent = event;
}

