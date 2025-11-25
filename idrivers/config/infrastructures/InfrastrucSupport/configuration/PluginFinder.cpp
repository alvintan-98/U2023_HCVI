/*************************************************************************\
* (c) Copyright 2012-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "PluginFinder.h" // 1st include to assure can compile standalone
#include "cosmlib/silo/Silo.h"
#include "cosmlib/thread_support/Mutex.h"
#include "UnisonPlugin.h"
#include <iostream>
#include <map>
#include <vector>

using namespace LTXC;
using CommonSys::PluginFinder;

namespace {
    class SearchInfo {
    public:
        typedef std::pair<Cosmos::PooledString, Cosmos::PooledString> DriverInfo;

        SearchInfo(Cosmos::PooledString n):
            _name(n), _firstCheck(true) { }
            ~SearchInfo() {}

        void addPath(Cosmos::PooledString p) 
        {
        if (!_firstCheck)
            _paths.push_back(p);
        }

        DriverInfo findPlugin(Cosmos::PooledString driverName, bool eraseIt);
        DriverInfo extractNext();
        void doInit();

    bool detectNextPath() 
    {
        if (_paths.empty()) return false; // No paths to search, done.

        std::string configPath(_paths.back().cString());
        _paths.pop_back(); // Done with this path remove from tree.
        //Only add if ".so" is of type "_name" (PHX, RACK,...)
        if(configPath.find("/"+std::string(_name.cString())+"/")==std::string::npos) return true;

        std::vector<std::string> configLibs = UTL::Plugin::GetPathFiles(configPath,".so");
        for(unsigned int i = 0;i < configLibs.size(); ++i) 
        {
            const std::string &fullPath(configLibs[i]);
            std::string::size_type x(fullPath.find_last_of('/'));
            x = fullPath.find("lib", x);
            if (x != std::string::npos) 
            {
                std::string::size_type len(fullPath.size() - 6 -x);
                if (len > 0) 
                {
                    Cosmos::PooledString driverName(fullPath.substr(x+3, len).c_str());
                    Cosmos::PooledString pluginPath(fullPath.c_str());
                    _detected[driverName] = DriverInfo(pluginPath, Cosmos::PooledString(configPath.c_str()));
                }
            }
        }
        return true;
    }

	private:
		Cosmos::PooledString _name;
		std::vector<Cosmos::PooledString> _paths; // Paths not searched yet.
		bool _firstCheck;

		// Drivers detected but not loaded.
		typedef std::map<Cosmos::PooledString, DriverInfo> DriverMap;
		DriverMap _detected; // [driverName] = <pluginPath, installDir>

		// Disallow copies of any kind.
		SearchInfo(const SearchInfo&);
		SearchInfo &operator=(const SearchInfo&);
	};

	// Config searched info, supporting 3rd party instrument search and identifyDrivers.
	//  Singleton access to assure info is only ever searched / loaded once.
	Cosmos::Mutex _mutex;
	bool _knownInit(false);
	std::vector<Cosmos::PooledString> _knownPaths; // Known paths to search.
	typedef std::map<Cosmos::PooledString, SearchInfo*> ConfigMap;
	typedef std::map<Cosmos::PooledString, Cosmos::PooledString> LoadedMap; 
	LoadedMap _loadedMap;   // Plugins loaded,[pluginPath]=InstallDir.

	// ConfigInfo, [configArea]=SearchInfo.

	static ConfigMap &getConfigMap()
	{
		static ConfigMap *configMap = 0;

		if (configMap == 0)
			configMap = new ConfigMap;

		return *configMap;
	}


	SearchInfo::DriverInfo SearchInfo::findPlugin(Cosmos::PooledString dName, bool eraseIt) 
    {
		doInit();

		DriverInfo dInfo;
		DriverMap::iterator itr;
		while((itr = _detected.find(dName)) == _detected.end())
			if (!detectNextPath()) // Fill next 3rd party entry.
				return dInfo; // Not found, return empty.

		dInfo = itr->second; // Driver match found.
		if (eraseIt) 
        { 
			// Put in loadedMap before info is lost.
			_loadedMap.insert(dInfo);
			_detected.erase(itr); // Erase since we are loading it.
		}
		return dInfo;
	}

	SearchInfo::DriverInfo SearchInfo::extractNext() 
    {
		doInit();
		DriverInfo dInfo;
		if (!_detected.empty()) 
        {
			DriverMap::iterator itr(_detected.begin());
			DriverInfo dInfo = itr->second; // Driver match found.
			// Put in loadedMap before info is lost.
			_loadedMap.insert(dInfo);
			_detected.erase(itr); // Erase since we are loading it.
		}
		return dInfo;
	}

	void SearchInfo::doInit() 
    {
		if (!_firstCheck) return;
		_firstCheck = false;

		if (!_knownInit) 
        { // Get the known 3rd party directories.
			_knownInit = true;
			std::vector<std::string> pluginPaths = UTL::Plugin::GetInstrumentConfiguratorPaths();
			for(unsigned int i(0); i < pluginPaths.size(); ++i)
				_knownPaths.push_back(Cosmos::PooledString(pluginPaths[i].c_str()));
		}
		_paths = _knownPaths;

		// First check, look for the installation directory.
		//  All other paths are 3rd party paths with a different subPath
		//_paths.push_back(Cosmos::PooledString(Cosmos::FileUtil::getInstallationDirectory().c_str())); // unison_addon has moved to the same place as hw/config
		//detectNextPath(UnisonBuildConfigPath);
        while (detectNextPath());       // Assure 3rd party over-rides system driver info.
	}
}

//-----------------------------------------------------------------------------
void PluginFinder::add3rdPartyPath(Cosmos::PooledString p)
{
	if (!p.empty()) {
		Cosmos::Mutex::Lock lock(_mutex);
		_knownPaths.push_back(p);
	
		for(ConfigMap::iterator itr(getConfigMap().begin()), etr(getConfigMap().end()); itr != etr; ++itr)
			itr->second->addPath(p);
	}
}

Cosmos::PooledString PluginFinder::getInstallDir(Cosmos::PooledString pluginPath)
{
	Cosmos::Mutex::Lock lock(_mutex);
	LoadedMap::iterator itr;
	if ((itr = _loadedMap.find(pluginPath)) != _loadedMap.end())
		return itr->second; 

	return Cosmos::PooledString::nullStr();
}

void PluginFinder::loadIDriver(std::string const &tname, std::string const &dname, std::string const &dpath)
{
    std::string idriver = "lib"+dname+".so";
    std::vector<std::string> files = UTL::Plugin::GetPathFiles(UTL::Plugin::GetOptionalInstrumentDriverPaths(),".so");
    for(unsigned int index(0); index < files.size(); index++) {
        if(files[index].find(idriver) != std::string::npos) {
            Cosmos::Silo::Manager::loadOnePlugin(files[index], true, false);
            break;
        }
    }
}

//-----------------------------------------------------------------------------
PluginFinder::PluginFinder(Cosmos::PooledString n): 
	_name(n)
{
	Cosmos::Mutex::Lock lock(_mutex);
	if (getConfigMap().find(_name) == getConfigMap().end())
		getConfigMap()[_name] = new SearchInfo(_name);
}

PluginFinder::~PluginFinder()
{
}

bool PluginFinder::find(Cosmos::PooledString dName, bool loadit)
{
	SearchInfo::DriverInfo dInfo;
	{
		Cosmos::Mutex::Lock lock(_mutex); // Only lock table access.
		dInfo = getConfigMap()[_name]->findPlugin(dName, loadit);
	}
	if (dInfo.first.empty()) return false;
	if (loadit) 
		Cosmos::Silo::Manager::loadOnePlugin(dInfo.first.cString(), true);

	return true;
}

void PluginFinder::loadAll()
{
	Cosmos::Mutex::Lock lock(_mutex);
	SearchInfo *sInfo(getConfigMap()[_name]);
	while(sInfo->detectNextPath()); // Load all remaining 3rd party directories.
	while(true) {
		SearchInfo::DriverInfo dInfo(sInfo->extractNext());
		if (dInfo.first.empty()) return;  // Done.
		lock.unlock();  // Assure not locked during load, which could register new Plugin finder.
		Cosmos::Silo::Manager::loadOnePlugin(dInfo.first.cString(), true);
		lock.lock();
	}
}

//----------------------------------------------------------------------------------- 
