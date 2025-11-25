//
// Copyright (C) LTX Corporation 2014
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: PluginManager.cpp
// Created: Jan 29, 2014
// Description:
//

#include "dev/PluginManager.h"
#include "UnisonPlugin.h"
#include "UTL_MidData.h"
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <vector>
#include <string>
#include <dlfcn.h>
#include <boost/chrono.hpp>
#include <boost/date_time.hpp>
#include <ctime>
#include "comm_utils/TraceLog.h"
#include "unistd.h"
#include <algorithm>
#include <atomic>

using namespace std;
using namespace LTXC;
using namespace LTXC::RunTime;

namespace
{

  vector<Plugin*> & Plugins()
  {
    static vector<Plugin*> * instance = new vector<Plugin*>;
    return *instance;
  }

  vector<string> & PluginPaths()
  {
    static vector<string> * instance = new vector<string>;
    return *instance;
  }

  std::atomic<size_t> runningLevel { 0 };

}

PluginManager::PluginManager()
{
}


PluginManager* PluginManager::GetInstance()
{
  static PluginManager *ManagerInstance = new PluginManager;
  return ManagerInstance;
}


void PluginManager::ReadConfigFile(const string &path,  vector<string> &pluginsToIgnore)
{
  string testerPath(path);
  if (testerPath.empty())
    return;

  if (access(testerPath.c_str(), R_OK) != 0) 
    return;

  ifstream configFile(testerPath.c_str(), std::ios_base::in);
  if (!configFile)
    return;

  string line;
  while(!configFile.eof()) {
    getline(configFile, line);
    if (!configFile.eof() && line.compare("[plugin]") == 0) {
      bool done = false;
      while (!done) {
        getline(configFile, line);
        if (configFile.eof())
          done = true;
        else if (!line.empty() && line[0] == '[')
          done = true;
        else if (!line.empty()) {
          const char *linePtr = line.c_str();
          if (strncmp(linePtr, "ignore = ", 9) == 0)  {
            char *equalPos = strchr((char*)linePtr, '=');

            char *strtokBuf;
            char *pluginName = strtok_r(equalPos+1, ", ", &strtokBuf);
            while (pluginName != NULL) {
              string plugin(pluginName);
              pluginsToIgnore.push_back(plugin);
              plugin.clear();
              pluginName = strtok_r(NULL, ", ", &strtokBuf);
            }
          }
        }
      }
    }
  }
}

using namespace UTL;
void PluginManager::LoadPlugins()
{
    // Read in Unison_config and get the list of plugins to ignore
    vector<string> pluginsToIgnore;
    string dir(UTL::Plugin::GetTesterDirectory());
    dir.append("/unison_pwrup/unison_config");
    ReadConfigFile(dir, pluginsToIgnore);

    InternalLoadPlugins(dir, pluginsToIgnore);
}

void PluginManager::InternalLoadPlugins(std::string const& dir, std::vector<std::string> const& pluginsToIgnore)
{
    // this will read in the paths under $CUSTOMER_DIR or from UNISON_ADD_DEV if set
    // complete format is:
    // $CUSTOMER_DIR/plugins/generic/required/<family>/<version>/lib<plugin-name>.so or
    // $UNISON_ADD_DEV/generic/required/<family>/<version>/lib<plugin-name>.so
    std::vector<std::string> genericPaths = UTL::Plugin::GetRequiredGenericPluginPaths();

    // build up full path for pluginPaths:
    vector<string> pluginFullPaths;
    auto begin = genericPaths.begin(), end1 = genericPaths.end();
    for (; begin != end1; ++begin)
    {
        std::string &info = *begin;
        std::vector<std::string> libs = UTL::Plugin::GetPathFiles(info,".so");
        // See if there is a library with the correct name, then add it to the list
        for(unsigned int ii = 0 ; ii < libs.size(); ii++)
        {
            if (access(libs[ii].c_str(), R_OK) == 0)
                pluginFullPaths.push_back(libs[ii]);
        }
    }

    // make the logfile
    stgcore::CommUtils::TraceLog::info("plugin-manager") << "Start of plugin library loading" << endl;

    // See how many mids we have before loading because if we load in an
    // ApplicationLibrary we need to load its mid data into shared memory
    int numMidsBefore = UTL_MidData::total_mids();

    // load in the libraries
    for (int i = 0; i < pluginFullPaths.size(); i++)
    {
        string fullPath = pluginFullPaths[i];

        bool foundIgnoredPlugin = false;

        // See if this is in the ignore list
        for (int ignoreIndex = 0; ignoreIndex < pluginsToIgnore.size(); ignoreIndex++)
        {
            if (fullPath.find(pluginsToIgnore[ignoreIndex]) != std::string::npos)
            { // found a match so don't load this one
                string msg("Third Party Addon ");
                msg.append(pluginsToIgnore[ignoreIndex]);
                msg.append(" because it is in the ignore list in this file ");
                msg.append(dir);
                foundIgnoredPlugin = true;
                UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, msg.c_str());
                continue;
            }
        }

        if (foundIgnoredPlugin)
          continue;

        currentPluginPath = fullPath;

        void *handle = dlopen(fullPath.c_str(), RTLD_GLOBAL | RTLD_NOW);
        if (handle == NULL)
        {
            char *error = dlerror();
            string msg = "Error trying to open plugin library ";
            msg.append(fullPath.c_str());
            if (error != NULL)
            {
                msg.append(". Error message from dlopen is ");
                msg.append(error);
            }
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, msg.c_str());
        }
        else
            stgcore::CommUtils::TraceLog::info("plugin-manager") << fullPath << endl;
    }

    // if we have more mids then load them into shared memory
    int numMidsAfter = UTL_MidData::total_mids();
    if (numMidsAfter > numMidsBefore)
        UTL_MidData::InstallTableIntoSharedMemory(numMidsBefore);
}


string PluginManager::RegisterPlugin(Plugin& plugin)
{
  Plugins().push_back(&plugin);
  PluginPaths().push_back(currentPluginPath);
  return currentPluginPath;
}


void PluginManager::ProcessEvent(PluginEvent event)
{
  // Only send enter and leave running for the first and last enter/leave running
  // events. ie. when the counter starts at 0 or becomes 0.
  if (event == PLUGIN_EVENT_PROGRAM_ENTER_RUNNING)
  { 
    auto level = runningLevel++;
    if (level != 0)
      return;
  }
  else if (event == PLUGIN_EVENT_PROGRAM_LEAVE_RUNNING)
  {
    auto level = --runningLevel;
    if (level != 0)
      return;
  }

  // Reset while executing can cause two end of tests
  // If we've left running, ignore the second end of test
  if (event == PLUGIN_EVENT_PROGRAM_END_OF_TEST && runningLevel == 0)
    return;

  // if we are starting a test or are leaving a breakpoint
  // send that the process is running
  if (event == PLUGIN_EVENT_PROGRAM_LEAVE_BREAKPOINT ||
           event == PLUGIN_EVENT_PROGRAM_START)
    ProcessEvent(PLUGIN_EVENT_PROGRAM_ENTER_RUNNING);

  auto & plugins = Plugins();
  // Send the actual event
  for (int i = 0; i < plugins.size(); i++)
    plugins[i]->ProcessEvent(event);

  // If we enter a breakpoint, or get to end of test
  // send that we are not running
  if (event == PLUGIN_EVENT_PROGRAM_ENTER_BREAKPOINT ||
      event == PLUGIN_EVENT_PROGRAM_END_OF_TEST)
    ProcessEvent(PLUGIN_EVENT_PROGRAM_LEAVE_RUNNING);
}


const vector<string> PluginManager::GetLoadedPlugins()
{
    vector<string> names;
    auto & plugins = Plugins();
    auto & pluginPaths = PluginPaths();
    for (int i = 0; i < plugins.size(); i++) 
    {
        string name = plugins[i]->GetName();

        // if this plugin is in the release it should have the 3pdi dir in its path
        // when it is in the release we return the name as is
        // if it is a user plugin then we need to add the rev to the name
        string path = pluginPaths[i];
        // find the plugin name, the rev is 2 dirs farther in the path
        int pos = path.find("required/");
        pos = path.find("/", pos + 1);
        // this will be the start of the rev
        pos = path.find("/", pos + 1);

        // now find the next slash
        int endingSlash = path.find("/", pos + 1);

        // there can't be anything wrong with the path but do a sanity
        // check on the positions
        if (pos > 0 && endingSlash > pos && endingSlash < path.size()) 
        {
            // note that in this substring I am intentionally picking up the slash
            // before the rev because the format is suppose to be
            // <plugin-name>/<rev>
            string revString = path.substr(pos, endingSlash-pos);
            name.append(revString);
        }
        names.push_back(name);
    }
    return names;
}


namespace
{
  struct if_plugin_name
  {
    bool operator()(LTXC::RunTime::Plugin* ot) const
    {
      return ot->GetName() == name;
    }
    std::string const & name;
  };
}

LTXC::RunTime::Plugin* PluginManager::GetPlugin(const string &pluginName)
{
  auto & plugins = Plugins();
  auto it = std::find_if(plugins.begin(), plugins.end(), if_plugin_name{pluginName});
  if (it == plugins.end())
  return NULL;
  return *it;

}
