/*************************************************************************\
* (c) Copyright 2009-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "cosmlib/autolog/AutoLog.h"
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/testerbus/resource/ResourceManager.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "Thc8112LoadPort.h"
#include "PhxConfigurator.h"

using namespace LTXC;
using namespace Phoenix;

using Phoenix::PhxConfigurator;

namespace {
        BaseConfigurator::PhoenixTranslator _phxTranslator(20);
        Cosmos::PooledString phxName("PHX"); // Must be before the singleton constructor
	PhxConfigurator _singletonSelf;
}

//-----------------------------------------------------------------------------
PhxConfigurator::PhxConfigurator() :
    BaseConfigurator(phxName, phxName, "Diamondx")
{
	if (this != &_singletonSelf)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::PhxConfigurator multiple copies not allowed", "");
}

PhxConfigurator::~PhxConfigurator()
{
}

PciFabric *PhxConfigurator::newFabric()
{
  return new PciFabricDmdx;
};

const Core::TesterBus::UserSystemTranslator &PhxConfigurator::getUserSystemTranslator() const
{
	return _phxTranslator;
}

//----------------------------------------------------------------------------------- 
bool PhxConfigurator::hasSimFabric(const CpiDevTree::SimIDTable &simTbl, const Cosmos::BitMask& imaMap)
{
    for(auto iItr(imaMap.begin()); !iItr.atEnd(); ++iItr) {
        auto thInstr(simTbl.find(PciFabricDmdx::getThctlInstrSlot()+(*iItr*MaxLogicalSlotsPerCage)));
        if (thInstr == simTbl.end()) continue;
        if (thInstr->second->partName() == ("PHX_"+PciFabricDmdx::getThctlInstrName()))
            return true;
    }
    return false;
}

bool PhxConfigurator::hasFabricDevice(const ClaimablePciDevice::PciMap &devMap)
{
    for(auto const &mapItm : devMap)
	    if ((mapItm.second->getType() == ClaimablePciDevice::ImaSwitch) && (mapItm.second->getNumBars() > 0))
            return true; // Found fabric switch.
    return false; // No switch device.
}

void PhxConfigurator::stuffSimSystemInfo(const CpiDevTree::SimIDTable &simTbl, const Cosmos::BitMask& imaMap)
{
    PciFabricDmdx::stuffSimSystemInfo(simTbl, imaMap);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
namespace {
	const Core::InstrumentInfo &_nullIInfo(Core::InstrumentInfo::getNullInfo());

	class Plx8112BusConfig : public Core::InstrumentModule {
		Core::Plx8112 _busDevice;
		Core::SPI_Eeprom _eep;
		Core::IdEeprom   _idEp;
		Core::InstrumentId _modId;
		Phoenix::Thc8112LoadPort _loadPort; // CPIn programming
	public:
		Plx8112BusConfig(Core::PciDevice &pci):
			InstrumentModule(_nullIInfo, "PlxBridge"),
			_busDevice(&pci),
			_eep(_nullIInfo, (_busDevice.getName()+":Eep"), _busDevice.getSpiBus(), 16384),
			_idEp(new Core::EepromSection(_eep, (_eep.getName()+":Id"), 
										  _eep.getSize()-2048, 2048)),
			_loadPort(_busDevice)
		{
			_idEp.registerId(_modId);
		}
		~Plx8112BusConfig() { }

		// Provide dummy data to allow operation as a InstrumentModule in the Cap interface.
		const Core::ResourceId  &getRsrcId() const { return Core::ResourceManager::Reference().getNullResourceItem(); }
		const Cosmos::BitMask &getRsrcList() const { return Cosmos::BitMask::emptyMask(); }
		int                    getBaseRsrc() const { return -1; }

		Phoenix::CpiFpga::LoadPort &cpiLoadPort() { return _loadPort; }

		const Core::InstrumentId &getId() const { return _modId; }
		Core::IdEeprom   *findIdEeprom() { return &_idEp; }
		bool validId(Core::HWContext &hwc) { return true; } // return !_eep.hasError(hwc);
		Core::Eeprom *findEeprom(const std::string &name, std::string *nameList) {
			Cosmos::Token tok(name.c_str());
			if (tok == "Config") return &_eep;
			if (nameList && name.empty()) *nameList = "Config";
			return 0; 
		}
		void print(std::ostream &str) const {
			if(Cosmos::OStreamFlags::isXml(str))
				str << "<PciModule>" << getName() << "</PciModule>";
			else {
				str << getName()
					<<" PciID:"<<std::hex<<_busDevice.getPci().getPciId()
					<<", VenID:"<<_busDevice.getPci().getVendorID()
					<<_busDevice.getPci().getDeviceID()<<std::dec;
			}
		}
	private: // Disallow copies of any kind.
		Plx8112BusConfig(const Plx8112BusConfig&);
		Plx8112BusConfig &operator=(const Plx8112BusConfig&);
	};
}

bool PhxConfigurator::registerUnclaimedPciDevice(Phoenix::ClaimablePciDevice &pci, Core::InstrumentModule *module)
{
    if (!module && pci.isBridge()) module = new Plx8112BusConfig(pci);
    return BaseConfigurator::registerUnclaimedPciDevice(pci, module);
}

//----------------------------------------------------------------------------------- 
