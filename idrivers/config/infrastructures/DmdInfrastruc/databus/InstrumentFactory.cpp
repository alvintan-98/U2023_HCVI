/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrumentFactory.h" // Assure can compile standalone
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "cosmlib/silo/Silo.h"

using namespace LTXC;
using Diamond::InstrFactoryItf;

namespace {
	Cosmos::PooledString _configArea("DMD");
	Cosmos::PooledString _siloName("DiamondInstrFactory");
}

//-----------------------------------------------------------------------------
InstrFactoryItf::InstrFactoryItf(const Cosmos::PooledString &n):
	SiloFactoryInterface(n, getSilo()), _strName(n.cString())
{
}

InstrFactoryItf::~InstrFactoryItf()
{
}

Cosmos::Silo &InstrFactoryItf::getSilo()
{
	return Cosmos::Silo::Manager::getSilo(_siloName);
}

const std::string &InstrFactoryItf::findInstallDir()
{
	if (_installDir.empty() && !pluginPath().empty()) {
		Cosmos::PooledString idir(CommonSys::PluginFinder::getInstallDir(pluginPath()));
		if (!idir.empty())
			_installDir = idir;
		else {
			const std::string path(pluginPath());
			std::string::size_type x(path.find_last_of('/'));
			std::string::size_type y(path.find("lib",x));
			std::string::size_type z(path.find(".so",y));
			if ((x > 0) && (z != std::string::npos))
				_installDir = path.substr(0, x);
		}
	}
	return _installDir;
}

//--------------------------------------------------------------------------
Cosmos::PooledString InstrFactoryItf::configAreaName()
{
	return _configArea;
}

InstrFactoryItf *InstrFactoryItf::findFactory(const Core::InstrumentId &id, bool mustExist)
{
	Cosmos::PooledString dName(id.getSystemDriverName().c_str());
	InstrFactoryItf
		*factory(dynamic_cast<InstrFactoryItf*>(InstrFactoryItf::getSilo().find(dName)));

	if (factory && !factory->pluginPath().empty()) return factory;

	// Try loading plugin if factory not already available.
	//  If plugin path not set, dll-reload to assure does not get unloaded.
	CommonSys::PluginFinder plugins(configAreaName());
	std::string errStr;
	try {
		// Loaded instrument plugin, try finding instrument instance again
		if (plugins.find(dName, true))
			factory = dynamic_cast<InstrFactoryItf*>(InstrFactoryItf::getSilo().find(dName));
		if (factory) return factory;
	}
	catch (Cosmos::BaseException &e) { 
		if (mustExist)
			errStr = e.what();
	}
	Cosmos::BaseException::clearException();
	if (!mustExist) return 0;
	std::stringstream detail;
	detail <<"Id= "<<id.getFullName();	
	if (id.getFullName() != id.getSystemDriverName())
		detail <<", SystemDriver= "<<id.getSystemDriverName();
	if (!errStr.empty()) 
		detail<<", loading exception: "<<errStr;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "Diamond::InstrFactoryItf::getFactory Factory not found.", detail.str());
}
#if 0
void InstrFactoryItf::loadIDriver(const std::string &dname)
{
    std::string idriverPath;
    std::string pPath = findInstallDir();
    if (pPath.empty() || (pPath == Cosmos::FileUtil::getInstallationDirectory())) {
        idriverPath  = Cosmos::FileUtil::getInstallationDirectory();
        idriverPath += "/plugins/hw";
    }
    else {
        std::string::size_type x(pPath.find_last_of('/'));
        std::string::size_type y(pPath.find("DMD",x));
        idriverPath = ((y != std::string::npos) ? pPath.substr(0, x) : pPath);
    }
    idriverPath += "/idriver/lib";
    idriverPath += dname;
    idriverPath += ".so";
	Cosmos::Silo::Manager::loadOnePlugin(idriverPath, true, false);
}
#endif
//-----------------------------------------------------------------------
