/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "Silo.h" // Assure can compile standalone.
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/thread_support/ThreadTagger.h"

#include <dlfcn.h>
#include <errno.h>
#define LIB_EXT ".so"

using namespace LTXC;
using Cosmos::Silo;
using Cosmos::SiloFactoryInterface;

//-----------------------------------------------------------------------------
namespace {
    typedef std::map<Cosmos::PooledString, Silo*> SiloMap;
	class SiloRoot {
        Cosmos::Mutex        _mutex;
        SiloMap              _map;
        Cosmos::PooledString _loadingPlugin;

        SiloRoot() {}
        ~SiloRoot() {}
    public:
        static SiloRoot &getRoot() {
            static SiloRoot *self(new SiloRoot); // Compiler assures thread safe one-time startup.
            return *self;
        }

        void setLoadPath(const Cosmos::PooledString &ps) {
			Cosmos::Mutex::Lock lock(_mutex);
			_loadingPlugin = ps;
		}
        void clearLoadPath() {
			Cosmos::Mutex::Lock lock(_mutex);
			_loadingPlugin.clear();
        }
        Cosmos::PooledString getLoadPath() {
			Cosmos::Mutex::Lock lock(_mutex);
			return _loadingPlugin;
		}

        Cosmos::Mutex &mutex() { return _mutex; }
        SiloMap     &siloMap() { return _map; } 

    private:
        SiloRoot (const SiloRoot&);
        SiloRoot operator=(const SiloRoot&);
    };

	class PluginPathPusher {
	public:
		PluginPathPusher(const std::string &path) {
            SiloRoot::getRoot().setLoadPath(Cosmos::PooledString(path.c_str()));
        }
		~PluginPathPusher() {
            SiloRoot::getRoot().clearLoadPath();
		}
	};


    std::map<std::string, std::vector<std::string>> pluginPaths;
}

//-----------------------------------------------------------------------------
Silo &Silo::Manager::getSilo(const Cosmos::PooledString &area)
{
    SiloRoot &root(SiloRoot::getRoot());
    Cosmos::Mutex::Lock lock(root.mutex());
    SiloMap::iterator itr(root.siloMap().find(area));
    if (itr == root.siloMap().end()) // Create new silo when needed.
        itr = root.siloMap().insert(std::make_pair(area, new Silo(area))).first;
    return *itr->second; // A Silo is always returned.
}

std::string Silo::Manager::getPluginsRootPath() 
{
	std::string path(Cosmos::FileUtil::getArchPath());
    if (path.empty()) path = "./plugins/"; // Default to current dir.  It's better than "/plugins/"
    else path += "/plugins/";
	return path;
}

// Get the plugin libraries directory tree from the specified plugin directory
Cosmos::DirectoryTree Silo::Manager::getPluginsDir(std::string const &directory, bool fullPath, bool goDeep)
{
	DirectoryTree dir(fullPath?directory:(getPluginsRootPath()+directory));
	dir.searchAndFillTree(LIB_EXT, "", goDeep);
	return dir;
}

//-----------------------------------------------------------------------------
// Loads all the dynamic libraries from the given plugin directory.
std::vector<Silo::Plugin> Silo::Manager::loadAllPlugins(const std::string &directory, bool fullPath, bool goDeep)
{
	std::vector<std::string> libList;

        auto itr = pluginPaths.find(directory);
        if (goDeep && itr != pluginPaths.end()) { // load from pluginPaths if found
                const std::vector<std::string> &paths = itr->second;
                for (auto pItr = paths.begin(); pItr != paths.end(); ++pItr) {
	                std::vector<std::string> files;
	                getPluginsDir(*pItr, true, false).getFiles(files);
                        libList.insert(libList.end(), files.begin(), files.end());
                }
        }
        else {
	        getPluginsDir(directory, fullPath, goDeep).getFiles(libList);
                if (goDeep)
                        DirectoryTree::trimToLatest(libList);
        }

	std::vector<Silo::Plugin> plugins;
	for(unsigned int i(0); i < libList.size(); ++i)
 		plugins.push_back(Silo::Plugin(libList[i], true));

	return plugins;
}

//-----------------------------------------------------------------------------
Silo::Plugin Silo::Manager::loadOnePlugin(const std::string &file, bool fullPath, bool gblSyms)
{
	return Silo::Plugin(fullPath?file:(getPluginsRootPath()+file), gblSyms);
}

Silo::Plugin Silo::Manager::loadOnePlugin(const std::string &file, bool fullPath)
{
	return loadOnePlugin(file, fullPath, true); // Default is with globalSymbols.
}

bool Silo::Manager::pluginExists(const std::string &file, bool fullPath)
{
	return FileUtil::fileExists(fullPath?file:(getPluginsRootPath()+file));
}

//-----------------------------------------------------------------------------
std::vector<Cosmos::PooledString> Silo::Manager::knownSilos() {
    std::vector<PooledString> list;
    SiloRoot &root(SiloRoot::getRoot());
    Cosmos::Mutex::Lock lock(root.mutex());
    for(SiloMap::const_iterator sitr(root.siloMap().begin()),
            etr(root.siloMap().end()); sitr != etr; ++sitr) 
        list.push_back(sitr->first);
    return list;
}

void Silo::Manager::display(std::ostream &ostr)
{
	ostr<<"Silo::Manager known silos:"<<std::endl;
    SiloRoot &root(SiloRoot::getRoot());
    Cosmos::Mutex::Lock lock(root.mutex());
    for(SiloMap::const_iterator sitr(root.siloMap().begin()),
            etr(root.siloMap().end()); sitr != etr; ++sitr) {
        Silo *silo(sitr->second);
        ostr<<"  Silo "<<sitr->first<<" size="<<silo->size()<<std::endl;
        for(Silo::Map::const_iterator fitr(silo->begin()); fitr != silo->end(); ++fitr)
            ostr<<"    Factory "<<fitr->first<<std::endl;
    }
}

void Silo::Manager::setPluginPaths(const std::string &directory, const std::vector<std::string> &paths)
{
    pluginPaths[directory] = paths;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Silo::Plugin::~Plugin()
{
}

Silo::Plugin::Plugin(const Silo::Plugin &rhs):
	_handle(rhs._handle)
{
}

Silo::Plugin::Plugin(const std::string &file, bool gblSyms)
{
	PluginPathPusher push(file);
    
	if (gblSyms) _handle = dlopen(file.c_str(), RTLD_LAZY | RTLD_GLOBAL);
	else         _handle = dlopen(file.c_str(), RTLD_LAZY | RTLD_LOCAL );
	if (!_handle)
		COSMOS_THROW(Cosmos::RuntimeError, "Silo::Plugin: cannot load plugin", 
					 ("file="+file+", reason: "+dlerror()));

	ThreadTagger (ThreadTagger::getProcessTagFile())
		<<1<<"Silo::Plugin: dll loaded, path="<<file.c_str()<<std::endl;
}

Silo::Plugin &Silo::Plugin::operator=(const Silo::Plugin &rhs)
{
	if (this != &rhs) _handle = rhs._handle;
	return (*this);
}

//-----------------------------------------------------------------------------
void *Silo::Plugin::getProcedureAddr(const std::string &name)
{
	void *address = dlsym(_handle, name.c_str());
	if (!address)
		COSMOS_THROW(Cosmos::RuntimeError, "Silo::Plugin: cannot get procedure address", 
					 ("procedure="+name+", reason: "+ErrorData::getSysErrNumString(errno)));
	return address;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Silo::Silo(const Cosmos::PooledString &n):
	_name(n)
{
	ThreadTagger (ThreadTagger::getProcessTagFile())
		<<1<<"Silo: "<<_name<<" created."<<std::endl;
}

Silo::~Silo() 
{
}

SiloFactoryInterface *Silo::find(const Cosmos::PooledString &key)
{
	Map::iterator it = _dir.find(key);
	return it == _dir.end() ? 0 : it->second;
}

void Silo::insert(const Cosmos::PooledString &key, SiloFactoryInterface *object)
{
	_dir.insert(Map::value_type (key, object));
}

void Silo::remove(const Cosmos::PooledString &key)
{
	_dir.erase (key);
}

//-----------------------------------------------------------------------------
//---------------------------------------------------------------------------------
//! There is nothing for the constructor/destructor to do, because derived classes will take care of everything.
SiloFactoryInterface::SiloFactoryInterface(const Cosmos::PooledString &n, Silo &p):
	_name(n), _parent(p)
{
	_pluginPath = SiloRoot::getRoot().getLoadPath();
	{
		ThreadTagger tagger(ThreadTagger::getProcessTagFile());
		tagger<<"SiloFactoryInterface: "<<_name<<" created, silo="<<_parent.name();
		if (_pluginPath.empty())
			tagger<<" Local library."<<std::endl;
		else
			tagger<<" DllLibrary="<<_pluginPath<<std::endl;
	}

	// Add into our parent Silo
	_parent.insert(_name, this);
}

SiloFactoryInterface::~SiloFactoryInterface()
{
	ThreadTagger tagger(ThreadTagger::getProcessTagFile());
	tagger<<"SiloFactoryInterface: Disposed "<<_name<<", silo="<<_parent.name();
	if (_pluginPath.empty())
		tagger<<" Local library."<<std::endl;
	else
		tagger<<" DllLibrary="<<_pluginPath<<std::endl;

	// Remove from our parent Silo
	_parent.remove(_name);
}

//---------------------------------------------------------------------------------
