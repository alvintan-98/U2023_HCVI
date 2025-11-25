/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "StandaloneDAdapter.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/configurator/ClaimableDevice.h"
#include "config/infrastructures/DmdInfrastruc/databus/DmdCfgEep.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"

//#define SELFLOAD_CPI_TESTHARNESS 1

using namespace LTXC;
using Phoenix::DAdapterInstrument;

//-----------------------------------------------------------------------------
namespace {
	enum relativeResourceAssignments {
		RelRsrcDmd    =  0,
		RelRsrcSeg1   = 15,
		MaxNumRelRsrc = 16		// Keep minimum resource assignment at 16.
	};

    Phoenix::InstrumentFactory<DAdapterInstrument> myFac("LTXC_PHX_DAdapter", Phoenix::InstrumentPciFabric::DAdapter);

#ifdef SELFLOAD_CPI_TESTHARNESS
	// Used to test the CPI self load capability in a DMDx system setting.
	class LoaderShadow : public Phoenix::CpiFpga::LoadPort {
		Phoenix::CpiShadowSpi       _spiShadower;
		Phoenix::CpiFpga::LoadPort &_shadowPort;
	public: 
		LoaderShadow(const Core::InstrumentInfo &i, Phoenix::CpiFpga::LoadPort &p):
			_spiShadower(i), _shadowPort(p) { }
		~LoaderShadow() { }
		void triggerLoad(Core::HWContext &hwc) { _shadowPort.triggerLoad(hwc); }
		Core::SPI_Bus             &getSpiBus() { return _spiShadower; }
		void        setSpi(Core::SPI_Bus &spi) { _spiShadower.setShadow(spi); }
	private: // Disallow copies of any kind.
		LoaderShadow(const LoaderShadow&);
		LoaderShadow &operator=(const LoaderShadow&);
	};

	Phoenix::InstrumentPciFabric &shadowLoader(const Core::InstrumentInfo &iInfo,
											   Phoenix::InstrumentPciFabric &pci) {
		pci.setLoadPort(*new LoaderShadow(iInfo, pci.getCpiLoadPort()));
		return pci;
	}

	void createSelfLoadSpi(Phoenix::InstrumentPciFabric &pci,
						   Core::InstrumentBusSM &busSM) {
		static_cast<LoaderShadow&>(pci.getCpiLoadPort())
			.setSpi(*new Phoenix::ICpi::SupportFabric::ICpi_CodeSpi
					(busSM.getI2cBus("CpiB1").getMutex(), *busSM.getRegBuses()[1]));
	}
#else // Normal usage do nothing, pass PciFabric straight thru.
#define shadowLoader(a,b) b
#define createSelfLoadSpi(a,b) 
#endif
}

//-----------------------------------------------------------------------------
DAdapterInstrument::DAdapterInstrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci):
    Instrument(id),
	_dmdAccess((pci.hasDmdInstr()?pci.getDmdDevice():Core::PciDevice::getNullDevice()),
			   Diamond::DmdSimRegMapper::getNullMapper()),
	_myBus(_instrInfo, shadowLoader(_instrInfo, pci), _dmdAccess.getBus()),
	_dmdBus(_instrInfo, pci, _myBus.getDmdBus()),
	_board(_instrInfo, _dmdBus)
{
	_myBus.establishDBusSM(_dmdBus);

    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	if (_dmdBus.getFrontEnd().hasDevice())
		registerModule(_board);	// Only register Dmd interface if board Plx9656 is accessable.

	createSelfLoadSpi(pci, _myBus);

    // After all completion of all sections/segments finalize the Construction.
    _myBus.finalizeConstruction();
}

//-----------------------------------------------------------------------------
DAdapterInstrument::~DAdapterInstrument() 
{
}

//-----------------------------------------------------------------------------
const std::string &DAdapterInstrument::getInstallDir() const
{
    return myFac.findInstallDir();
}

const std::string &DAdapterInstrument::getFactoryName() const
{
    return myFac.name();
}

//-----------------------------------------------------------------------------
void DAdapterInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

//-----------------------------------------------------------------------------
// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
//
bool DAdapterInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat) 
{ 
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

//-----------------------------------------------------------------------------
void DAdapterInstrument::initialize(Core::HWContext& hwc) 
{
    if (!isConfigured()) return;

    // Must do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);
}

//-----------------------------------------------------------------------------
// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DAdapterInstrument::fullReset (Core::HWContext& hwc) 
{
    if (!isConfigured()) return;

    // Must do serial reset for each module / segBus section.
    Instrument::resetSerial(hwc);
}

//-----------------------------------------------------------------------------
// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void DAdapterInstrument::fastReset (Core::HWContext& hwc) 
{
    if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//-----------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void DAdapterInstrument::instantiateDrivers() 
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void DAdapterInstrument::identifyUnisonIDrivers()
{
}

//-----------------------------------------------------------------------------
int DAdapterInstrument::getResourceSpaceSize() const 
{ 
	return MaxNumRelRsrc;
}

//-----------------------------------------------------------------------------
void DAdapterInstrument::hwProbe (Core::HWContext & hwc) 
{
    _myBus.validateJTag( hwc); // First validate JTag, this may determine Hw module existence.
    Cosmos::BitMask seg1Msk;
	Cosmos::BitMask dmdMsk;

    dmdMsk  += getBaseRsrc() + RelRsrcDmd;

    seg1Msk += getBaseRsrc() + RelRsrcSeg1;
    _myBus.initBus(seg1Msk, dmdMsk); 
    registerRsrcList(seg1Msk + dmdMsk);

    _state = Instanciated;
}

//-----------------------------------------------------------------------------
void DAdapterInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
    else Instrument::configFinalize(hwc, cmode);
    if (!isConfigured()) return;

	_myBus.initializeMirror(hwc, true); // All our FPGA's are setup, start the statusMirror/Poller.
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
DAdapterInstrument::DmyDmdBus::DmyDmdBus(const Core::InstrumentInfo &iInfo, InstrumentPciFabric &pci,
										 Core::RegisterBus &dmdBus):
	InstrumentBusSM(iInfo, "DMDbus"), _dmdCfgBus(0), _eventLink(iInfo)
{
	_state = NonExistent;		// Default to non-existent.

	_regBuses.push_back(&dmdBus); // Dmd is index 0 and is always provided by the AdapterCPId.

	if (!pci.hasDmdInstr()) 
		return; // No need to do anything if no Dmd device.

	_plxFrontEnd.updateDevice(pci.getDmdDevice());
	_dmdCfgBus = new Core::PciConfigBus(_plxFrontEnd.getPci(), "DmdCfgBus");
	_regBuses.push_back(&_plxFrontEnd.getRegisterBus(false)); // Plx is index 1.
	_regBuses.push_back(&_dmdCfgBus->registerToBusManager());
	_state = Configured;
}

DAdapterInstrument::DmyDmdBus::~DmyDmdBus()
{
	delete _dmdCfgBus;
}

bool DAdapterInstrument::DmyDmdBus::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_regBuses.size() < 2)
	  return true; // Prevent crash if no DMD instr
	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(*_regBuses[1]); // Read/Write 9656
		reg.write(0x58, 0x5ab4cd92);
		unsigned int vId1 = reg.read(0x70);
		unsigned int dbg1 = reg.read(0x58);
		reg.write(0x58, 0x12394581);
		unsigned int vId2 = reg.read(0x70);
		unsigned int dbg2 = reg.read(0x58);
		//std::cout<<" RegRead:"<<std::hex<<" "<<vId1<<"=="<<vId2
		//         <<" "<<dbg1<<" / "<<dbg2<<std::dec<<std::endl;
		alive = ((vId1 == vId2) && 
				 (dbg1 == 0x5ab4cd92) &&
				 (dbg2 == 0x12394581));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

Core::RegisterBus &DAdapterInstrument::DmyDmdBus::getAssignedRegBus(int)
{
	return *_regBuses[0];
}

bool DAdapterInstrument::DmyDmdBus::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{	// PCI fabric handles the Pci errors.
	return false;
}

void DAdapterInstrument::DmyDmdBus::hwProbe(Core::HWContext &hwc)
{
	if (_plxFrontEnd.hasDevice()) _state = Configured;
	else _state = NonExistent;
}

void DAdapterInstrument::DmyDmdBus::configInitialize(Core::HWContext &hwc, ConfigMode cmode)
{
	configFinalize(hwc, cmode);
}

void DAdapterInstrument::DmyDmdBus::busInit()
{
}

//-----------------------------------------------------------------------------
DAdapterInstrument::DmdIdMod::DmdIdMod(const Core::InstrumentInfo &iInfo, DAdapterInstrument::DmyDmdBus &bus):
	InstrumentModule(iInfo, "DmdId"), _bus(bus),
	_cfgEep(iInfo, Diamond::DmdCfgEep::rawSize(), bus.getFrontEnd()),
	_idTrans(bus.getFrontEnd().getPci(), new Diamond::DmdCfgEep(Diamond::DmdCfgEep::Config, _cfgEep))
{
	_idTrans.registerId(_adpId);

	_state = NonExistent;		// Default to non-existent.
	if (!bus.getFrontEnd().hasDevice()) 
		return; // No need to do anything if no Dmd device.

	iInfo.getInstr().registerEeprom(*new Diamond::DmdCfgEep(Diamond::DmdCfgEep::Spare,   _cfgEep));
	iInfo.getInstr().registerEeprom(*new Diamond::DmdCfgEep(Diamond::DmdCfgEep::Scratch, _cfgEep));
	_state = Instanciated;
}

DAdapterInstrument::DmdIdMod::~DmdIdMod()
{
}

bool DAdapterInstrument::DmdIdMod::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	return _bus.isAlive(hwc,str);
}

void DAdapterInstrument::DmdIdMod::configInitialize(Core::HWContext &hwc, ConfigMode cmode)
{
	if (_state != NonExistent)
		_state = Configured;
	configFinalize(hwc, cmode);
}

void DAdapterInstrument::DmdIdMod::configFinalize(Core::HWContext &hwc, ConfigMode cmode)
{
	if (_state == Configured) {
		if (!isAlive(hwc)) _state = ConfigError;
		else {
			_state = IsAlive;
			_idTrans.updateInstrId(hwc);
		}
	}
}

Core::IdEeprom *DAdapterInstrument::DmdIdMod::findIdEeprom()
{
	return &_idTrans;
}

bool DAdapterInstrument::DmdIdMod::validId(Core::HWContext &hwc)
{
	if (hwc.isSimMode()) return true;
	if (_state == NonExistent) return false; // Nonexistent cannot be brought back to life.
	if (!isAlive(hwc)) { // 9656 not responsive, 
		bool regOk(false);
		if (_state != Instanciated) {
			// If we are not a fresh instanciation, refresh driver (which re-probes/sets-up Pci devices).
			Phoenix::ClaimablePciDevice::refreshDriver();
			regOk = isAlive(hwc);
		}
		if (!regOk) {
			_state = ConfigError;	// Cannot talk to 9656, we have a config error.
			return false;
		}
	}
	if (_state < IsAlive) _state = Configured;
	return true; // Reg access ok, Eeprom should be accessable.
}

//-----------------------------------------------------------------------------
