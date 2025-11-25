/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrConfigorCap.h" // 1st include to assure can compile standalone.
#include "InstrGenericCap.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cosmlib/silo/Silo.h"
#include "testerbus/capconnect/TesterBusCap.h"

using namespace LTXC;
using Core::InstrGeneric::Cap::IConfigorCap;

namespace {
	const Cosmos::Token _iCfgrCapPath ("InstrGeneric.Configurator");

	Cosmos::CapImpl::DriverDesc _iCfgrDescription("\
InstrGeneric.Configurator:  Provides access to the InstrConfigurator unconfigured module list \
which is created as part of the configuration process.");

	Cosmos::CapImpl::CallbackToken tName("Name",  "Select Configurator, getSarray return all known.");	
	Cosmos::CapImpl::CallbackToken tVald("Valid", "Selected Configurator data is valid");
	Cosmos::CapImpl::CallbackToken tSlts("Slots", "TesterBus:Slots managed by selected Configurator.");
	Cosmos::CapImpl::CallbackToken tErrs("Errors", "Returns printable unconfiged list for selected configurator. <*> selection = all configurators.");
	Cosmos::CapImpl::CallbackToken tUcfg("Unconfiged", "Set index for get'Module', return num of unconfigured modules");
	Cosmos::CapImpl::CallbackToken tMod ("Module","access selected 'Unconfided' module in list");

	IConfigorCap::Factory _iCfgrFactory;
}

IConfigorCap::Factory::Factory():
	CapFactory(_iCfgrCapPath.str())
{
	if (this != &_iCfgrFactory) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_iCfgrCapPath.str()+" factory, duplicate existence not allowed"), "");

	// Factories main responsibilty is to register the tokens at instantiation time.
	add(new Cosmos::CapDriverSCallback<IConfigorCap,IConfigorCap::Factory>(tName,this, &IConfigorCap::selCfgr,&IConfigorCap::getCName, 0,&IConfigorCap::getCfgrs));
	add(new Cosmos::CapDriverBCallback<IConfigorCap,IConfigorCap::Factory>(tVald,this, 0, &IConfigorCap::isValid));
	add(new Cosmos::CapDriverICallback<IConfigorCap,IConfigorCap::Factory>(tSlts,this, 0,&IConfigorCap::numSlots,0,&IConfigorCap::mngSlots));
	add(new Cosmos::CapDriverSCallback<IConfigorCap,IConfigorCap::Factory>(tErrs,this, 0,0,0,&IConfigorCap::getCErrs));
	add(new Cosmos::CapDriverICallback<IConfigorCap,IConfigorCap::Factory>(tUcfg,this, &IConfigorCap::setIdx,&IConfigorCap::numMods));
	add(new Cosmos::CapDriverAreaCallback<IConfigorCap,IConfigorCap::Factory>(tMod,this, 0,&IConfigorCap::getMod));
}

IConfigorCap::Factory::~Factory()
{
}

const Cosmos::CapImpl::DriverDesc &IConfigorCap::Factory::getDescription() const
{
	return _iCfgrDescription;
}

void IConfigorCap::Factory::doInit(Cosmos::CapContext&)
{
}
void IConfigorCap::Factory::doReset(Cosmos::CapContext&)
{
}

IConfigorCap *IConfigorCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	IConfigorCap *dvr = static_cast<IConfigorCap*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new IConfigorCap());
	return dvr;
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
IConfigorCap::IConfigorCap():
	CapDriver(_iCfgrFactory), 
	_cfgr(0),
	_idx(0)
{
	// Default cfgr to system configurator, assuming there is one.
	const std::string &sysName(TesterBusIf().getSystemConfiguratorName());
	if (sysName.empty()) return;
	_cfgr = static_cast<TesterBus::InstrConfigurator*>
		(TesterBus::InstrConfigurator::getSilo().find(Cosmos::PooledString(sysName.c_str())));
}

IConfigorCap::~IConfigorCap()
{
}

//--------------------------------------------------------------------------------------------
void IConfigorCap::selCfgr (const Cosmos::Token &tok, const std::string &val, Cosmos::CapContext&, bool)
{
	_cfgr = static_cast<TesterBus::InstrConfigurator*>
		(TesterBus::InstrConfigurator::getSilo().find(Cosmos::PooledString(val.c_str())));
	if (!_cfgr && (val != "*"))
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (_iCfgrCapPath.str()+"."+tok.str()+" InstrConfigurator not available"), ("Name="+val));
}

void IConfigorCap::getCName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (_cfgr) val = _cfgr->name();
	else val.clear();
}

void IConfigorCap::getCfgrs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	arr.resize(TesterBus::InstrConfigurator::getSilo().size());
	int i(0);
	for(Cosmos::Silo::Map::const_iterator itr(TesterBus::InstrConfigurator::getSilo().begin()),
			etr(TesterBus::InstrConfigurator::getSilo().end()); itr != etr; ++itr, ++i)
		arr[i] = itr->first;
}

void IConfigorCap::isValid(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	if (_cfgr) val = _cfgr->isValid();
	else val = false;
}

void IConfigorCap::numSlots(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (_cfgr) val = _cfgr->getManagedSlots().numBits();
	else val = 0;
}

void IConfigorCap::mngSlots(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
	if (_cfgr) {
		arr.resize(_cfgr->getManagedSlots().numBits());
		int i(0);
		for(Cosmos::BitMask::iterator itr(_cfgr->getManagedSlots().begin()); !itr.atEnd(); ++itr, ++i)
			arr[i] = *itr;
	}
	else arr.clear();
}

void IConfigorCap::setIdx(const Cosmos::Token &tok, int val, Cosmos::CapContext&, bool)
{
	_idx = val;
}

void IConfigorCap::numMods(const Cosmos::Token &tok, int &val, Cosmos::CapContext&)
{
	if (_cfgr) val = _cfgr->getUnconfiguredModules().size();
	else val = 0;
}

const Cosmos::CapRoute::Node *IConfigorCap::getMod(const Cosmos::Token &tok, Cosmos::CapContext &val, Cosmos::CapContext &cxt) 
{
	if (!_cfgr)
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (_iCfgrCapPath.str()+"."+tok.str()+" InstrConfigurator not selected"), "");

	const Core::TesterBus::InstrConfigurator::ModuleMap &mods(_cfgr->getUnconfiguredModules());
	int i(0);
	for(Core::TesterBus::InstrConfigurator::ModuleMap::const_iterator itr(mods.begin()); itr != mods.end(); ++itr, ++i)
		if (i == _idx) {
			if (itr->second) return Core::InstrGeneric::Cap::InstrModuleCap::Factory::stuff(val, *itr->second);
			break;		// Null module error.
		}
	std::stringstream detail;
	detail << "Configurator:"<<_cfgr->name();
	if (mods.empty()) detail << " has empty list";
	else detail <<", index="<<_idx<<", valid: 0:"<<mods.size()-1;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (_iCfgrCapPath.str()+"."+tok.str()+" Unconfigured module not available"), detail.str());
}

//----------------------------------------------------------------------------------
namespace {
	typedef std::vector<std::string> ErrList;
	void accumErrs(Core::TesterBus::InstrConfigurator *cfgr, Core::HWContext &hwc, ErrList &errs) {
		if (!cfgr) return;
		const Core::TesterBus::InstrConfigurator::ModuleMap &mods(cfgr->getUnconfiguredModules());
		int i(0);
		std::stringstream istr;
		cfgr->displayConfig(istr, Core::ConfigDisplay::Errors,"");
		if (not istr.str().empty())
		    errs.push_back(istr.str());

		for(Core::TesterBus::InstrConfigurator::ModuleMap::const_iterator itr(mods.begin()), 
				etr(mods.end()); itr != etr; ++itr, ++i) {
			Core::InstrumentModule *mod(itr->second);
			if (mod) {
				std::stringstream sstr;
				sstr<<cfgr->name()<<"["<<i<<"]:"<<*mod<<" == ";
				mod->isAlive(hwc, &sstr);
				errs.push_back(sstr.str());
			}
		}
	}
}

void IConfigorCap::getCErrs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	Core::HWContext &hwc(TesterBusCap::getHWC(cxt));
	ErrList errList;
	if (_cfgr) accumErrs(_cfgr, hwc, errList);
	else
		for(Cosmos::Silo::Map::const_iterator itr(TesterBus::InstrConfigurator::getSilo().begin()),
				etr(TesterBus::InstrConfigurator::getSilo().end()); itr != etr; ++itr)
			accumErrs(static_cast<TesterBus::InstrConfigurator*>(itr->second), hwc, errList);
	
	arr.resize(errList.size()); // Move errors to return array.
	for(int i(0); i < errList.size(); ++i)
		arr[i] = errList[i];
}

//----------------------------------------------------------------------------------

