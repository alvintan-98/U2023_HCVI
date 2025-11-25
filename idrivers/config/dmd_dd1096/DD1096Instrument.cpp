/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DD1096Instrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/DmdInfrastruc/globals/DmdResourceHelper.h"

#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "registers/DPIN96.h"

using namespace LTXC;
using Diamond::DmdDigInstrument;
using Diamond::DD1096m64Instrument;
using Diamond::DD1096m32Instrument;

namespace {
	// Rem DD1096_32 is the default factory name.
	Diamond::InstrumentFactory<DD1096m64Instrument> DD1096m64InstrumentFac("LTXC_DMD_DD1096_64");
	Diamond::InstrumentFactory<DD1096m32Instrument> DD1096m32InstrumentFac("LTXC_DMD_DD1096_32");

#if 0
	void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *baseName, std::string &chnName, Cosmos::BitMask const &mask) {
		if(!baseName)
			COSMOS_THROW(Cosmos::RuntimeError, "DD1096::createNumberedResourceGroup ", "baseName is NULL");

		chnName = baseName;
		if (std::isdigit(chnName[chnName.length() - 1]))
			chnName += '_';

		chnName += boost::lexical_cast<std::string>(Diamond::DMDResourceHelper::system2userChannel(idx, slot, maxChns, 0));
		Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
	}
#endif

	void createSlotChanResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask) {
		if(!chDesig)
			COSMOS_THROW(Cosmos::RuntimeError, "DD1096::createSlotChanResourceGroup ", "chDesig is NULL");

		chnName = Diamond::DMDResourceHelper::getSlotChannelSyntax(idx, slot, chDesig);

		Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
	}
}


static XDB::RegisterTable &DPIN96Dmd()
{
	// DPin registers have overlapping definitions.
	static XDB::RegisterTable *instance = new XDB::RegisterTable("DPIN96_Dmd", DMD_DPIN96::DMD::installRegTable, true);

	return *instance;
}


const Cosmos::KeyToken &_kPatCtrl(Cosmos::KeyToken::get("Pattern", false));
//
// We don't really need this, but it is a requirement of the Capability class
class PatControlEvAcc : public Core::EventLink::ActionCreator {
public: 
    PatControlEvAcc(): ActionCreator("DPin:PatControlEvAcc") {}
    ~PatControlEvAcc() {}
    void createAction(Core::EventMessage&, Core::EventLink&, 
                      const Core::EventLink::Capability&, bool actNGen,
                      const Core::EventMessage::Intent&) const {}
    void applicableResources(Core::Resource&, const Core::InstrumentInfo&,
                             const Core::EventLink::Capability&) const {}
};
PatControlEvAcc _patCtlEvAcc;

//-----------------------------------------------------------------------------------------
DD1096m64Instrument::DD1096m64Instrument(const Core::InstrumentId &id, Core::PciDevice &pci) :
	DmdDigInstrument(id,pci)
{
    // Establish the DPin Event capabilities.
    Core::EventLink::CapabilitySet caps;
    Core::EventLink::Capability::AttributeTable atTbl;
    atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Event;PatternTriggersPerSegment=Trig1;")));       
    caps.insert(Core::EventLink::Capability(_kPatCtrl, atTbl, _patCtlEvAcc));
    getBus().getEventLink().addCapabilities(caps);
}

DD1096m64Instrument::~DD1096m64Instrument()
{
}

std::string const &DD1096m64Instrument::getFactoryName() const
{
	return DD1096m64InstrumentFac.name();
}

//-----------------------------------------------------------------------------------------
DD1096m32Instrument::DD1096m32Instrument(const Core::InstrumentId &id, Core::PciDevice &pci) :
	DmdDigInstrument(id,pci)
{
    // Establish the DPin Event capabilities.
    Core::EventLink::CapabilitySet caps;
    Core::EventLink::Capability::AttributeTable atTbl;
    atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Event;PatternTriggersPerSegment=Trig1;")));       
    caps.insert(Core::EventLink::Capability(_kPatCtrl, atTbl, _patCtlEvAcc));
    getBus().getEventLink().addCapabilities(caps);
}

DD1096m32Instrument::~DD1096m32Instrument()
{
}

std::string const &DD1096m32Instrument::getFactoryName() const
{
	return DD1096m32InstrumentFac.name();
}

//-----------------------------------------------------------------------------------------
DmdDigInstrument::DmdDigInstrument(const Core::InstrumentId &id, Core::PciDevice &pci) :
	Instrument(id),
	_regAccess(_instrInfo, pci),
	_BIFpga(_instrInfo, "DD1096_BI"),
	_myBus(_instrInfo, pci, _BIFpga, _regAccess.getBus()),
	_myJTag(_instrInfo, _myBus.getInstrBus()),
	_board(_instrInfo, _myBus.getInstrBus(), pci)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(DPIN96Dmd());
	_myBus.constructJtagChain(_myJTag.biPort());
	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
	_myJTag.finalizeConstruction();
}

DmdDigInstrument::~DmdDigInstrument()
{
}

const std::string &DmdDigInstrument::getInstallDir() const
{
	return DD1096m32InstrumentFac.findInstallDir();
}

void DmdDigInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool DmdDigInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void DmdDigInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must reset individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DmdDigInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void DmdDigInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void DmdDigInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void DmdDigInstrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int DmdDigInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_CHANNELS_PER_BOARD_DD1096_32;
}

void DmdDigInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask dmdMsk;	// The DD1096 is on the Dmd register bus.
	for (int idx(MAX_CHANNELS_PER_BOARD_DD1096_32), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		dmdMsk += jdx;
	_myBus.initBus(dmdMsk);
	registerRsrcList(dmdMsk);

	_state = Instanciated;
}

void DmdDigInstrument::displayExtra(Core::HWContext &hwc, std::ostream &str, 
									Core::ConfigDisplay::Flags flgs, 
									const std::string &offs) const
{
	Core::Instrument::displayExtra(hwc, str, flgs, offs);
	if (flgs & Core::ConfigDisplay::Extra) 
		_myJTag.displayConfig(hwc, str, flgs, offs);
}

// Create the special Resource Groups for the instrument.
void DmdDigInstrument::createSpecialGroups()
{
	const char *baseName((_board.is16_32_64Meg() == 64)?UTL_DMD_HWTYPE_DD1096_64:UTL_DMD_HWTYPE_DD1096_32);
	const int maxChans(MAX_CHANNELS_PER_BOARD_DD1096_32);
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < maxChans; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createSlotChanResourceGroup(idx, slot, maxChans, UTL_DMD_CHDESIG_DP, chnName, tMsk);
	}

	tMsk = 0;
	for (int idx(0); idx < maxChans; ++idx)
		tMsk += idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_DP, tMsk);
	DMDResourceHelper::growResourceGroup(baseName, tMsk);

#if 0
	for (int idx(0); idx < maxChans; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, maxChans, baseName, chnName, tMsk);
	}

	tMsk = 0;
	for (int idx(0); idx < maxChans; ++idx)
		tMsk += idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, baseName, tMsk);
#endif

	// SPR 146965: Add this special group to support the mechanism locating any kind of DPIN96.
	DMDResourceHelper::growResourceGroup("DD1096", tMsk);
	// SPR 146965: Since there is no enent line switch system for DMD system, this line may not be necessary.
	//             But it is not harmful to add the line here to make it consistent with DiamondX system config.
	DMDResourceHelper::growResourceGroup("UTL_PATBURST_CAPABLE", tMsk);
	// Create board specific groups.
	_board.createSpecialGroups();
}

void DmdDigInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else {
		if (!_myJTag.master().isValid())
			_myJTag.master().validatePorts(hwc); // Validate and read JTag status, (once)
		Instrument::configFinalize(hwc, cmode);
	}
}

