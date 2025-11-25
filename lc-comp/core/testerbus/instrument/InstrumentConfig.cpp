/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrConfigurator.h"
#include "cosmlib/silo/Silo.h"

using namespace LTXC;
using Core::InstrumentConfig;

namespace {
	// default translator: one to one
	class One2OneTranslator : public Core::TesterBus::UserSystemTranslator {
	public:
                One2OneTranslator() : Core::TesterBus::UserSystemTranslator() {}
		int user2systemSlot(int slotu) const { return slotu; }
		int system2userSlot(int slots, bool) const { return slots; }
		int systemSlot2physicalCageSlot(int slots, int &cage) const {
			cage = 0;
			return slots;
		}
		int physicalCageSlot2systemSlot(int, int slotp) const {
			return slotp;
		}
		int getMaxPhysicalCages() const { return 0; }
		int getMaxPhysicalSlots() const { return 0; }
		int getMaxPhysicalSlotsPerCage() const { return 0; }
		int getMaxLogicalSlotsPerCage() const { return 0; }
	};

	const One2OneTranslator _defaultTranslator;
	const Core::TesterBus::InstrConfigurator::ModuleMap _emptyModuleMap;
	const std::string _eStr;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Core::TesterBus::InstrConfigurator::InstrConfigurator(const Cosmos::PooledString &tName, const Cosmos::PooledString &cName):
	SiloFactoryInterface(cName, getSilo()), _strName(tName.cString())
{
}

Core::TesterBus::InstrConfigurator::~InstrConfigurator()
{
}

Cosmos::Silo &Core::TesterBus::InstrConfigurator::getSilo()
{
	return Cosmos::Silo::Manager::getSilo(Cosmos::PooledString("InstrConfigurator"));
}

const Core::TesterBus::InstrConfigurator::ModuleMap &Core::TesterBus::InstrConfigurator::getUnconfiguredModules() const
{
	return _emptyModuleMap;
}

const Core::TesterBus::UserSystemTranslator &Core::TesterBus::InstrConfigurator::getDefaultUserSystemTranslator() 
{
	return _defaultTranslator;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
InstrumentConfig::InstrumentConfig()
{
	_state    = Instanciated;
	_errState = NoErr;
	_maxState = IsAlive;
}

InstrumentConfig::~InstrumentConfig()
{
}

//-----------------------------------------------------------------------------
std::string InstrumentConfig::getStateString(bool hwAccessOk) const
{
	if (hwAccessOk) {
		switch (_state) {
		case Instanciated:return "HwAccessOk";
		case NeedsFpga:   return "HwAccessOk-but-NeedsFpga****";
		case Configured:
		case IsAlive:     return (_errState == NoErr) ? "++IsAlive++" : "HwAccessOk-but-NeedsFpga****";
		case NonExistent:
		case ConfigError: 
		default:          break;
		}
	}
	switch (_state) {
	case NonExistent: return "NonExistent";
	case Instanciated:return "Instantiated";
	case NeedsFpga:   return "NeedsFpga****";
	case Configured:  return "Configured";
	case IsAlive:     return (Core::TesterBusIf().isSimMode() ? "++IsAlive++"
							  : "WasAlive-but-NoHwAccess-ConfigError****");
	case ConfigError: 
	default:          return "ConfigError****";
	}
}

//-----------------------------------------------------------------------------
void InstrumentConfig::configInitialize(Core::HWContext&, ConfigMode cmode)
{
	_state = NeedsFpga;
}

//-----------------------------------------------------------------------------
void InstrumentConfig::configFinalize(Core::HWContext&, ConfigMode cmode)
{
	if (_state != NonExistent) _state = Configured;
}

//-----------------------------------------------------------------------------
void InstrumentConfig::linkFinalize(Core::HWContext&, ConfigMode cmode)
{
}

//-----------------------------------------------------------------------------
const std::string &InstrumentConfig::getAttributeValue(const std::string &token) const 
{
	Attributes::const_iterator itr(_attributes.find(token));
	if (itr == _attributes.end()) return _eStr;
	return itr->second;
}

void InstrumentConfig::setAttribute(const std::string &tok, const std::string &val)
{
	_attributes[tok] = val;
}

//-----------------------------------------------------------------------------
// Helper function for printing.
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &out, const InstrumentConfig &rhs) {
		rhs.print(out);
		return out;
	}
}}
