/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "D2P_Converter.h" // Assure can compile standalone.
#include "testerbus/manager/InstrumentTable.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "config/infrastructures/DmdInfrastruc/loadboard/GenericDmdLbrd.h"

using namespace LTXC;
using Phoenix::D2P_LbrdConverter;

using Phoenix::LoadBoard;               // The base class for the D2P converter
using Diamond::GenericDmdLbrd;          // The LoadBoard sitting on top of the D2P
using CommonSys::LoadBoardFactoryItf;
using CommonSys::LBEepSec;
using CommonSys::LBEepIdSec;

const unsigned int lbrdStackPos = 0; // Loadboards are always at address 0
const unsigned int d2pStackPos = 1;  // D2P is hardwired at address 1

//-----------------------------------------------------------------------------
namespace {
    CommonSys::LoadBoardFactory<D2P_LbrdConverter> OurFactory("LTXC_D2P_CONVERTER");
	const std::string _lbrdRsrcName("LoadBoard");

	static int debug_enable(0);
	void enable_debug() {
		static char *env = getenv("LTXC_DEBUG_D2P_CONVERTER");
		if (env) {
			debug_enable = atoi(env);
		}
	}
}

//-----------------------------------------------------------------------------
D2P_LbrdConverter::D2P_LbrdConverter(const Core::InstrumentId &id, CommonSys::LoadBoard::HwInterface &hwIf):
    Phoenix::LoadBoard(id, hwIf, d2pStackPos, 8192),
	_d2pId(id),
	_lbrdEep(_instrInfo, "DmdID", hwIf.idI2c(), lbrdStackPos, 65536, 16, Core::I2C_Bus::S100k),
	_lbrdIep(new LBEepIdSec(_lbrdEep, lbrdStackPos)),
	_lbrdHwIf(_instrInfo, /*idi2c*/hwIf.idI2c(), /*userI2c*/hwIf.i2cBus(), hwIf),
    _userLbrd(0)
{
    registerCore(_myBus, getIdEeprom(), getInstrHistory(), getCalStorage());
    _lbrdIep.registerId(_lbrdId); // Point Lbrd::IdEep to the lbrdId.
	_myBus.finalizeConstruction(_lbrdHwIf);
	enable_debug();
}

D2P_LbrdConverter::~D2P_LbrdConverter() 
{
    if (_userLbrd) delete _userLbrd;
}

const std::string &D2P_LbrdConverter::getInstallDir() const
{
	return OurFactory.findInstallDir();
}

//-----------------------------------------------------------------------------
void D2P_LbrdConverter::instantiateDrivers() 
{
}

void D2P_LbrdConverter::identifyUnisonIDrivers()
{
}

//-----------------------------------------------------------------------------
// Provide capabilitity for un-installation and re-installation of the loadboard
void D2P_LbrdConverter::hwProbe (Core::HWContext &hwc) 
{
	Core::InstrumentId oldId(_lbrdId);
	if (debug_enable) std::cout
		<< ";    Entering D2P_LbrdConverter::hwProbe()\n"
		<< ";     Old LoadboardID:            : " << _lbrdId << std::endl;

    // Check loadboard InstrumentId.
	bool lbEepPresent(_lbrdEep.isAvailable(hwc));
	bool lbSignal = LoadBoard::getHwInterface().isLbrdPresent(hwc);
    bool lbPresent = (lbSignal || lbEepPresent);
	//-------------------------------------------------------------------------

	LoadBoardFactoryItf *factory = 0;
	std::string description("      DMD Loadboard             : ");
	// Check loadboard InstrumentId.
	if (lbEepPresent) {

#if 0
Do not try to read DMD eeprom (1-byte address) due to interference with D2P eeprom (2-byte address)

#if 0 /* debug */
		Core::InstrumentId debugId("LTXC", "BOARD", "123-4567", "01.AA", "12345678");
		_lbrdIep.updateEepromInfo(hwc,debugId);
		_lbrdIep.updateInstrId(hwc); // Updates _lbrdId;
#endif /* debug */

		bool instrIdExists(_lbrdIep.updateInstrId(hwc)); // Updates _lbrdId;
		// Check to see if a specialized user loadboard Instrument driver exists
		if (instrIdExists) {
			factory = 
				(dynamic_cast<LoadBoardFactoryItf*>(LoadBoardFactoryItf::getSilo().find(_lbrdId.getSystemDriverName())));
			if (!factory) { // Try loading plugin if factory not already available.
				std::string libPath("hw/optional/DMD/lib"+_lbrdId.getSystemDriverName()+".so");
				std::string idName(_lbrdId.getSystemDriverName());
				if (_lbrdId.getSystemDriverName() != _lbrdId.getFullName()) 
					idName += ", Id="+_lbrdId.getFullName();
				try {
					if (Cosmos::Silo::Manager::pluginExists(libPath)) {
						Cosmos::Silo::Manager::loadOnePlugin(libPath);
						// Loaded instrument plugin, try finding instrument instance again
						factory = dynamic_cast<LoadBoardFactoryItf*>(LoadBoardFactoryItf::getSilo().find(_lbrdId.getSystemDriverName()));
					}
				}
				catch (Cosmos::BaseException &e) { 
					std::cout<<"***D2P_Converter: Exception detected loading factory "
							 <<idName<<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
				}
				catch (std::exception &e) { 
					std::cout<<"***D2P_Converter: Std::Exception detected loading factory "
							 <<idName<<std::endl<<"   "<<e.what()<<std::endl;
				}
				catch (...) { 
					std::cout<<"***D2P_Converter: Unknown-Exception detected loading factory "
							 <<idName<<std::endl;
				}
				Cosmos::BaseException::clearException();
			}
		}
Do not  try to read DMD eeprom (1-byte address) due to interference with D2P eeprom (2-byte address)
#endif /* 0 */

		_lbrdId = LoadBoard::nonEepromLbrd();
		description = "      DMD Loadboard w/no Id     : ";
	}
	else if (lbSignal) {
		// Loadboard exists but does not have an eeprom
		_lbrdId = LoadBoard::nonEepromLbrd();
		description = "      DMD Loadboard w/no Eeprom : ";
	}
	else {
		_lbrdId = _d2pId;
		description = "      D2P w/no DMD Loadboard    : ";
	}

	// This _lbrdId will become the new _userLbrd
	// Is it the same as the old one?

	if (debug_enable) std::cout
		<< ";     OldId=" << oldId   << '\n'
		<< ";     NewId=" << _lbrdId << std::endl;
	bool changed = false;
	changed = changed || (oldId.serialNum()           != _lbrdId.serialNum());
	changed = changed || (oldId.getFullVRev()         != _lbrdId.getFullVRev());
	changed = changed || (oldId.getFullName()         != _lbrdId.getFullName());
	changed = changed || (oldId.getSystemDriverName() != _lbrdId.getSystemDriverName());

	if (!changed) {
		if (debug_enable) std::cout
			<< ";     DMD Loadboard state has not changed" << std::endl;
		if (_userLbrd) {
			_userLbrd->hwProbe(hwc); // Trigger reprobe of the DMD loadboard also.
			if (debug_enable) std::cout
				<< ";    End D2P_LbrdConverter::hwProbe()" << std::endl;
			return;
		}
	} else {
		std::cout << description << _lbrdId << std::endl;
		if (debug_enable) std::cout
			<< ";    DMD Loadboard state has changed" << std::endl;
	}

	if (_userLbrd) {
		delete _userLbrd; // Delete any existing loadboard.
		_userLbrd = 0;
	}

	// Instantiate a LoadBoard, (if there is one)
	CommonSys::LoadBoard *newLbrd(0);
	if (factory) {
		newLbrd = factory->create(_lbrdId, LoadBoard::getHwInterface());
		if (debug_enable) std::cout
			<< ";     DMD Loadboard w/driver      : " << _lbrdId << std::endl;
	}

	if (!newLbrd && lbPresent) {
		// Not a specialized loadboard.
		if (debug_enable) std::cout
		    << ";     Generic DMD Loadboard       : " << _lbrdId << std::endl;
		newLbrd = new GenericDmdLbrd(_lbrdId, LoadBoard::getHwInterface());
	}

	Core::Resource lbrdRsrc(_lbrdRsrcName); // Get existing loadboard rsrcMask.
	Cosmos::BitMask lbrdMask(lbrdRsrc.constructMask());

	if (newLbrd) { // New loadboard driver, establish it as the userLoadboard.
		Core::TesterBus::InstrumentTable::getInstrumentTable().setShadowInstrInfo(_instrInfo, newLbrd);
		_userLbrd = newLbrd;
		_userLbrd->hwProbe(hwc);
		_userLbrd->hwConfig(hwc, Core::InstrumentConfig::Full);
		_userLbrd->instantiateDrivers();
	} 
	if (lbPresent)
		lbrdMask += getSlotId(); // Add our slotId (rsrc) to the loadboard RsrcMask.
	else lbrdMask -= getSlotId(); // Subtract our slotId (rsrc) from the loadboard RsrcMask.

	Core::ResourceManager::Reference().createResourceGroup(_lbrdRsrcName, lbrdMask);
	if (debug_enable) std::cout
		<< ";    End D2P_LbrdConverter::hwProbe()" << std::endl;
}

//-----------------------------------------------------------------------------
void D2P_LbrdConverter::configFinalize(Core::HWContext& hwc, ConfigMode cmode)
{
	LoadBoard::configFinalize(hwc, cmode);
}

CommonSys::LoadBoard::HwInterface &D2P_LbrdConverter::getHwInterface() 
{
	if (_userLbrd) return _userLbrd->getHwInterface();
	return LoadBoard::getHwInterface();
}
			
//-----------------------------------------------------------------------------
// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool D2P_LbrdConverter::checkAndClearStatus(Core::TesterBus::ErrorStatus& err) 
{ 
	bool hasErr(false);
	// FIX ME  do iterface level support prior to handover.
    if (_userLbrd) hasErr |= _userLbrd->checkAndClearStatus(err);
    return hasErr;
}

//-----------------------------------------------------------------------------
void D2P_LbrdConverter::displayConfig(Core::HWContext& hwc, std::ostream &str, 
									 Core::ConfigDisplay::Flags flags, const std::string &offs) const
{
    if (_userLbrd) _userLbrd->displayConfig(hwc, str, flags, offs);
	else LoadBoard::displayConfig(hwc, str, flags, offs);
}

void D2P_LbrdConverter::print(std::ostream &str) const
{
    if (_userLbrd) str << *_userLbrd;
	else 
		if (Cosmos::OStreamFlags::isXml(str))
			str << "<InstrumentId><D2P_LbrdConverter/>"<< _lbrdId << "</InstrumentId>";
		else {
			str <<getInstrInfo().getIndexName()<<" "
				<< "D2P_LbrdConverter: " << _lbrdId.getFullName()
				<< ", PN# " << _lbrdId.partNum()
				<< ", SN# " << _lbrdId.serialNum()
				<< ", VRev " << _lbrdId.getFullVRev();
		}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
const Core::InstrumentInfo &D2P_LbrdConverter::getInstrInfo() const
{
    return (_userLbrd) ? _userLbrd->getInstrInfo() : _instrInfo;
}

const Core::InstrumentId &D2P_LbrdConverter::getId() const
{
    if (_userLbrd) {
		const Core::InstrumentId &userId(_userLbrd->getId());
		if (userId.getName() != LoadBoard::notPresentLbrd().getName()) {
			return userId;
		}
	}
	return _d2pId;
}

//-----------------------------------------------------------------------------
// The following methods directly shadow _userLbrd
Core::Instrument &D2P_LbrdConverter::getInstrument()
{
    if (_userLbrd) return *_userLbrd;
    return *this;
}

const std::string &D2P_LbrdConverter::getFactoryName() const
{
    if (_userLbrd) return _userLbrd->getFactoryName();
    return OurFactory.name();
}

//-----------------------------------------------------------------------------
Core::Eeprom &D2P_LbrdConverter::getCalStorage() const
{
    if (_userLbrd) return _userLbrd->getCalStorage();
    return Instrument::getCalStorage();
}

Core::Eeprom &D2P_LbrdConverter::getUserData() 
{
    if (_userLbrd) return _userLbrd->getUserData();
    return LoadBoard::getUserData();
}

Core::IdEeprom &D2P_LbrdConverter::getIdEeprom() const
{
    if (_userLbrd) return _userLbrd->getIdEeprom();
    return LoadBoard::getIdEeprom();
}

Core::InstrumentHistory &D2P_LbrdConverter::getInstrHistory() const
{
    if (_userLbrd) return _userLbrd->getInstrHistory();
    return Instrument::getInstrHistory();
}

Core::InstrumentBusSM &D2P_LbrdConverter::getBus() const
{
    if (_userLbrd) return _userLbrd->getBus();
    return Instrument::getBus();
}

const Core::Instrument::InstrModList &D2P_LbrdConverter::getModules() const
{
    if (_userLbrd) return _userLbrd->getModules();
    return Instrument::getModules();
}

const Core::Instrument::EepromList &D2P_LbrdConverter::getEeproms() const
{
    if (_userLbrd) return _userLbrd->getEeproms();
    return Instrument::getEeproms();
}

//-----------------------------------------------------------------------------
void D2P_LbrdConverter::gatherFpgas(Core::HWContext& hwc, Core::FpgaList &fpgaList, std::string const &name)
{
    if (_userLbrd) _userLbrd->gatherFpgas(hwc, fpgaList, name);
	else Instrument::gatherFpgas(hwc, fpgaList, name);
}

void D2P_LbrdConverter::gatherModuleFpgas(Core::HWContext& hwc, Core::FpgaList &fpgaList, std::string const &name)
{
    if (_userLbrd) _userLbrd->gatherModuleFpgas(hwc, fpgaList, name);
    else Instrument::gatherModuleFpgas(hwc, fpgaList, name);
}

void D2P_LbrdConverter::loadFpga(Core::HWContext& hwc, std::string const &fpgaName, bool force, std::string const &fpgaFile)
{
    if (_userLbrd) _userLbrd->loadFpga(hwc, fpgaName, force, fpgaFile);
    else Instrument::loadFpga(hwc, fpgaName, force, fpgaFile);
}

//-----------------------------------------------------------------------------
void D2P_LbrdConverter::initialize(Core::HWContext& hwc) 
{
    if (!isConfigured()) return;

	hwProbe(hwc);				// Reprobe the loadboard.

    // Do parallel initialization across all boards / modules.
    if (_userLbrd) {
		_userLbrd->initialize(hwc);
	}
	else {
		if (_lbrdId.serialNum()   == LoadBoard::nonEepromLbrd().serialNum() && 
			_lbrdId.getFullVRev() == LoadBoard::nonEepromLbrd().getFullVRev() && 
			_lbrdId.getFullName() == LoadBoard::nonEepromLbrd().getFullName())
		{
			std::cout<<"**** DMD LoadBoard Eeprom not detected. " << std::endl;
		}
	}

	// Must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

void D2P_LbrdConverter::fullReset (Core::HWContext& hwc) 
{
    if (!isConfigured()) return;

	hwProbe(hwc);				// Reprobe the loadboard.

    // Do parallel full reset across all boards / modules.
    if (_userLbrd) _userLbrd->fullReset(hwc);

	// Must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

void D2P_LbrdConverter::fastReset (Core::HWContext& hwc) 
{
    if (!isConfigured()) return;

    // Do parallel fast reset across all boards / modules.
    if (_userLbrd) _userLbrd->fastReset(hwc);

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//-----------------------------------------------------------------------------
