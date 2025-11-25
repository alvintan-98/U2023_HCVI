/*************************************************************************\
*   (c) Copyright 2014, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.


#pragma once

/** @file
   @brief Plugin base class
   @ingroup Plugins */



#include <string>
#include "cosmlib/thread_support/Mutex.h"


namespace LTXC { namespace RunTime {


/// System events sent to Plugins
enum PluginEvent
{
  PLUGIN_EVENT_PROGRAM_PRE_LOAD,
  PLUGIN_EVENT_PROGRAM_PINMAP_UPDATED,
  PLUGIN_EVENT_PROGRAM_POST_LOAD,
  PLUGIN_EVENT_PROGRAM_START,
  PLUGIN_EVENT_PROGRAM_END_OF_TEST,
  PLUGIN_EVENT_PROGRAM_PRE_UNLOAD,
  PLUGIN_EVENT_PROGRAM_POST_UNLOAD,
  PLUGIN_EVENT_PROGRAM_ENTER_RUNNING,
  PLUGIN_EVENT_PROGRAM_LEAVE_RUNNING,
  PLUGIN_EVENT_PROGRAM_ENTER_BREAKPOINT,
  PLUGIN_EVENT_PROGRAM_LEAVE_BREAKPOINT,
  PLUGIN_EVENT_FOCUS_CAL_START,   // SPR161095
  PLUGIN_EVENT_FOCUS_CAL_STOP,
  PLUGIN_EVENT_START_LOT
};

/// Plugin base class
class Plugin
{
public:
  /// Constructs a Plugin with the given name and registers itself with the PluginManager.
  /** If the Plugin library contains a class that derives from this, then the Plugin
      is created by the PluginManager when it opens the Plugin library. So this does
      not need to be used directly.
  */
  Plugin(const std::string& name);

  /// Destructs a Plugin.
  /** This does not need to be used directly. */
  ~Plugin();

  /// Returns the name of the Plugin.
  const std::string& GetName() const;


  LTXC::Cosmos::Mutex& GetRunTimeMutex();

  /// Derived Plugin classes need to implement this API in order to receive events.
  virtual void ProcessEvent(PluginEvent event) = 0;

  /// Returns the last event received by ProcessEvent
  PluginEvent GetLastEvent() const;

  /// Sets the last event. This must be called from Process event in order 
  /// for GetLastEvent	to have a valid value.
  void SetLastEvent(PluginEvent event);

  /// Use this API to obtain the tester/sim name in order to
  /// instantiate a unique IPC server instance.
  const std::string& GetTesterName();	

  /// Use this API to obtain the path to the Plugin library 
  /// and support files.
  const std::string& GetPath();

private:
  std::string name;
  std::string path;
  PluginEvent lastEvent;
};


} }  // namespaces
