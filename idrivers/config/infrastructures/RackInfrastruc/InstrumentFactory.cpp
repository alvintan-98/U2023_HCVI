/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrumentFactory.h" // Assure can compile standalone
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "cosmlib/silo/Silo.h"
#include "externalbus/ExternalBusInterface.h"

using namespace LTXC;
using ExtRack::InstrFactoryItf;

namespace {
	Cosmos::PooledString _siloName("ExternalRackInstrFactory");
	ExtItf::ExternalBusInterface &ebi(ExtItf::ExternalBusInterface::getInstance());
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

//-----------------------------------------------------------------------
