//
// Copyright (C) LTX Corporation 2014
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ManagerTest.cpp
// Created: Jan 29, 2014
// Description:
//
#include <unit_test/LtxSutMacros.h>
#include "dev/PluginManager.h"
#include <stdio.h>
#include <symtab.hxx>
#include <algorithm>

#undef TC
#include <boost/filesystem.hpp>
#include <boost/scope_exit.hpp>

namespace fs = boost::filesystem;
using namespace LTXC::RunTime;

const fs::path ADDONS_DIR = "/vobs/source/plugins/common/manager/unit_test/plugins";

// This uses the UTL_UNISON_RELEASE variable to generate a plugin path
// that will work for any branch.
fs::path GetAddonPath(std::string const & name, std::string const & version)
{
    return  fs::path("generic") / "required" / name / version;
}

const fs::path MYPLUGIN_DIR = ADDONS_DIR/GetAddonPath("MyPlugin", "3.4");
const fs::path MAKEREADY_DIR = ADDONS_DIR/GetAddonPath("MakeReadyParamCheck", "2.3");

TEST(Plugins)
{
  //Make sure the library actually got load by looking up the mid data

  BaseSymbol *mid = TR_FindSymbol("MakeReadyParamCheck");
  CHECK(mid != NULL);
  mid = TR_FindSymbol("MyTestMethod");
  CHECK(mid != NULL);
}

TEST(ReadUnisonConfig)
{
  std::string dir("/vobs/source/plugins/common/manager/unit_test/config/unison_config");
  std::vector<std::string> pluginsToIgnore;
  PluginManager::ReadConfigFile(dir, pluginsToIgnore);

  CHECK_EQUAL(4, pluginsToIgnore.size());
  CHECK_EQUAL("plugin1", pluginsToIgnore[0]);
  CHECK_EQUAL("plugin2", pluginsToIgnore[1]);
  CHECK_EQUAL("plugin3", pluginsToIgnore[2]);
  CHECK_EQUAL("plugin4", pluginsToIgnore[3]);
}

TEST(PluginClass)
{
  PluginManager *manager = PluginManager::GetInstance();

  // Is my plugin class there?
  const std::vector<std::string> pluginNames =  manager->GetLoadedPlugins();

  printf("\nI have %zd plugins\n", pluginNames.size());
  for (int i = 0; i < pluginNames.size(); i++) 
    printf( "Have plugin named %s\n\n", pluginNames[i].c_str());

  // I should have one plugin named MyPlugin
  CHECK(pluginNames.size() >= 1);
  CHECK(std::find(pluginNames.begin(), pluginNames.end(), "MyPlugin/3.4") != pluginNames.end());

  Plugin *plugin = manager->GetPlugin("MyPlugin");

  manager->ProcessEvent(PLUGIN_EVENT_PROGRAM_PRE_LOAD);
  CHECK_EQUAL(PLUGIN_EVENT_PROGRAM_PRE_LOAD, plugin->GetLastEvent());
  manager->ProcessEvent(PLUGIN_EVENT_PROGRAM_PINMAP_UPDATED);
  CHECK_EQUAL(PLUGIN_EVENT_PROGRAM_PINMAP_UPDATED, plugin->GetLastEvent());
  manager->ProcessEvent(PLUGIN_EVENT_PROGRAM_POST_LOAD);
  CHECK_EQUAL(PLUGIN_EVENT_PROGRAM_POST_LOAD, plugin->GetLastEvent());
  // Program start also causes a enter_running event first
  // then the program start will be the last event
  manager->ProcessEvent(PLUGIN_EVENT_PROGRAM_START);
  CHECK_EQUAL(PLUGIN_EVENT_PROGRAM_START, plugin->GetLastEvent());
  // End of test also sends a leave_running, which is send after
  // Thus leave_running will be the last event
  manager->ProcessEvent(PLUGIN_EVENT_PROGRAM_END_OF_TEST);
  CHECK_EQUAL(PLUGIN_EVENT_PROGRAM_LEAVE_RUNNING, plugin->GetLastEvent());
  manager->ProcessEvent(PLUGIN_EVENT_PROGRAM_PRE_UNLOAD);
  CHECK_EQUAL(PLUGIN_EVENT_PROGRAM_PRE_UNLOAD, plugin->GetLastEvent());
  manager->ProcessEvent(PLUGIN_EVENT_PROGRAM_POST_UNLOAD);
  CHECK_EQUAL(PLUGIN_EVENT_PROGRAM_POST_UNLOAD, plugin->GetLastEvent());
  manager->ProcessEvent(PLUGIN_EVENT_PROGRAM_ENTER_RUNNING);
  CHECK_EQUAL(PLUGIN_EVENT_PROGRAM_ENTER_RUNNING, plugin->GetLastEvent());
  manager->ProcessEvent(PLUGIN_EVENT_PROGRAM_LEAVE_RUNNING);
  CHECK_EQUAL(PLUGIN_EVENT_PROGRAM_LEAVE_RUNNING, plugin->GetLastEvent());
  // Like start/end of test above, breakpoints work in reverse
  // Enter breakpoint causes leave running
  // which happens after the enter breakpoint
  manager->ProcessEvent(PLUGIN_EVENT_PROGRAM_ENTER_RUNNING);
  manager->ProcessEvent(PLUGIN_EVENT_PROGRAM_ENTER_BREAKPOINT);
  CHECK_EQUAL(PLUGIN_EVENT_PROGRAM_LEAVE_RUNNING, plugin->GetLastEvent());
  // Leave breakpoint causes enter running
  // which happens before the leave breakpoint
  manager->ProcessEvent(PLUGIN_EVENT_PROGRAM_LEAVE_BREAKPOINT);
  CHECK_EQUAL(PLUGIN_EVENT_PROGRAM_LEAVE_BREAKPOINT, plugin->GetLastEvent());
  

  // in and SUT this should be empty
  std::string tName = plugin->GetTesterName();
  CHECK(tName.empty());

  std::string path = plugin->GetPath();
  fs::path expected = MYPLUGIN_DIR/"libMyPlugin.so";
  CHECK_EQUAL(expected,path);
}

// Because the unison version is different for every branch,
// we need to dynamically create the plugin directories.
void CreatePlugins()
{
  // Clean up existing directories
  if (fs::is_directory(ADDONS_DIR/"generic"))
  {
    fs::remove_all(ADDONS_DIR/"generic");
  }

  // Create the new paths, calculated from GetAddonPath
  fs::create_directories(MYPLUGIN_DIR);
  fs::create_directories(MAKEREADY_DIR);
  
  // Create symlinks from the .so's (copied from the Makefile into ADDONS_DIR/)
  // to the plugin dirs
  std::cout << "Create symlink:" << std::endl
            << "    " << ADDONS_DIR/"libMyPlugin.so" << " -> " << std::endl
            << "    " << MYPLUGIN_DIR/"libMyPlugin.so" << std::endl;
  fs::create_symlink(ADDONS_DIR/"libMyPlugin.so",MYPLUGIN_DIR/"libMyPlugin.so");
  
  std::cout << "Create symlink:" << std::endl
            << "    " << ADDONS_DIR/"libMakeReadyParamCheck.so" << " -> " << std::endl
            << "    " << MAKEREADY_DIR/"libMakeReadyParamCheck.so" << std::endl;

  fs::create_symlink(ADDONS_DIR/"libMakeReadyParamCheck.so",MAKEREADY_DIR/"libMakeReadyParamCheck.so");
}

bool PreSetup()
{
  setenv("UNISON_ADDON_DEV", "/vobs/source/plugins/common/manager/unit_test/plugins", 1);
  const char *addonDir = getenv("UNISON_ADDON_DEV");
  printf("\nPlugins unit test has set UNISON_ADDON_DEV to %s\n\n", addonDir);

  CreatePlugins();
  return true;
}

bool SetupEnvVar()
{
  std::vector<std::string> pluginsToIgnore {
    "unison_mod_demod"
  };
  LTXC::RunTime::PluginManager::GetInstance()->InternalLoadPlugins("", pluginsToIgnore);
  return true;
}

SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(PreSetup, SetupEnvVar)

