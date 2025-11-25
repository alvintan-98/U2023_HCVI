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
   @brief PluginManager class
   @ingroup Plugins */


#include <vector>
#include <string>
#include "dev/Plugin.h"

namespace LTXC { namespace RunTime {


/// Run-time system plug-in manager
class PluginManager
{
public:
      
  /// Obtain singleton instance of the PluginManager.
  static PluginManager* GetInstance();
	
  /// Load release and 3rd party plugin libraries. If the plugin is a subclass 
  /// of the Plugin base call then it will register with the manager. 
  /// Otherwise it does not.
  void LoadPlugins();

  // @cond INTERNAL
  /// The Plugin base class constructor will register using this API. 
  /// The value returned is the full path to the plugin library.
  std::string RegisterPlugin (Plugin& plugin); 
  // @endcond 

  /// Send a system event to the registered plugins.
  void ProcessEvent (PluginEvent event);

  /// Obtain the names and revisions of the loaded plugins for 
  /// program association purposes (e.g. "myplugin1/rev1", or 
  /// "myplugin2" if it comes from the release).
  const std::vector<std::string> GetLoadedPlugins ();

  /// Return Plugin with the given name
  Plugin* GetPlugin(const std::string &pluginName);

  // @cond INTERNAL
  static void ReadConfigFile(const std::string &path,  std::vector<std::string> &pluginsToIgnore);
  void InternalLoadPlugins(std::string const&, std::vector<std::string> const&);
  // @endcond 

private:
  // @cond INTERNAL
  PluginManager();
  // @endcond 

  std::string currentPluginPath;
};



} }  // namespaces
