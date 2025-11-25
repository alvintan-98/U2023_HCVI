/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SpiCap.h" // Assure can compile standalone.
#include "testerbus/capconnect/TesterBusCap.h"
#include "instrument_generic/spi/SpiEeprom.h"
#include "instrument_generic/spi/SpiFlashX25.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>

using namespace LTXC;
using Core::InstrGeneric::Cap::SpiBusCap;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _spiCapPath   ("InstrGeneric.SPI");

	Cosmos::CapImpl::DriverDesc _spiDescription("\
InstrGeneric::SPI:  Provides access to an Instrument SPI Bus. With built in support of eeprom / flash device types.\n\
NOTE:: Raw device access is not thread-locked (eeprom/flash Access is).");

	enum DevCodes { eRawDev, eEeprom, eFlash };
	Cosmos::TokenCodeSet cDevTypes; // CodeSet for Device type
	const Cosmos::TokenCode _cRaw  ("Raw",    eRawDev, cDevTypes);
	const Cosmos::TokenCode _cEeprm("Eeprom", eEeprom, cDevTypes);
	const Cosmos::TokenCode _cFlash("Flash",   eFlash, cDevTypes);

	enum RawCodes { eMainCs, eEndCs, eDisabl };
	Cosmos::TokenCodeSet cRawFlgs;	// CodeSet for RawDevice accessFlags
	const Cosmos::TokenCode _cMainCs("MaintainCs", eMainCs, cRawFlgs, "=MaintainCs between transactions");
	const Cosmos::TokenCode _cClrCs ("EndCs",      eEndCs,  cRawFlgs, "=EndCs after next transaction");
	const Cosmos::TokenCode _cDisabl("Disable",    eDisabl, cRawFlgs, "=Disable port");

	Cosmos::CapImpl::CallbackToken tName ("Name",    "Spi port name");
	Cosmos::CapImpl::CallbackToken tPath ("Path",    "Parent instrument/module (resource) name");
	Cosmos::CapImpl::CallbackToken tType ("Type",    cDevTypes.list("Device type: ",true).c_str());
	Cosmos::CapImpl::CallbackToken tSpeed("Speed",   "Speed in MHz");
	Cosmos::CapImpl::CallbackToken tMode ("Mode",    "SpiMode 0-3");
	Cosmos::CapImpl::CallbackToken tData ("Data",    "Data access: Read/Write");
	Cosmos::CapImpl::CallbackToken tExist("Exists",  "Device existence test");
	Cosmos::CapImpl::CallbackToken tHasEr("HasErr",  "Return error status of last transaction");
	Cosmos::CapImpl::CallbackToken tRawF ("RawFlags",cRawFlgs.list("Spi next transaction RawAccess flags: ",true).c_str());

	// Instanciate (register) our factory.
	SpiBusCap::Factory       _spiFactory;
}

//--------------------------------------------------------------------------------------
SpiBusCap::Factory::Factory(): CapFactory(_spiCapPath.str())
{
	if (this != &_spiFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrGeneric::CapFactory(SpiBus) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverSCallback<SpiBusCap,SpiBusCap::Factory>(tName ,this, 0, &SpiBusCap::getName));
	add(new Cosmos::CapDriverSCallback<SpiBusCap,SpiBusCap::Factory>(tPath ,this, 0, &SpiBusCap::getPath));
	add(new Cosmos::CapDriverSCallback<SpiBusCap,SpiBusCap::Factory>(tType ,this, &SpiBusCap::setType,&SpiBusCap::getType));
	add(new Cosmos::CapDriverICallback<SpiBusCap,SpiBusCap::Factory>(tMode ,this, &SpiBusCap::setMode,&SpiBusCap::getMode));
	add(new Cosmos::CapDriverICallback<SpiBusCap,SpiBusCap::Factory>(tSpeed,this, &SpiBusCap::setSpeed,&SpiBusCap::getSpeed));
	add(new Cosmos::CapDriverOCallback<SpiBusCap,SpiBusCap::Factory>(tData ,this, 0,0,&SpiBusCap::doWrite,&SpiBusCap::doRead));
	add(new Cosmos::CapDriverBCallback<SpiBusCap,SpiBusCap::Factory>(tExist,this, 0, &SpiBusCap::doesExist));
	add(new Cosmos::CapDriverBCallback<SpiBusCap,SpiBusCap::Factory>(tHasEr,this, 0, &SpiBusCap::hasErr));
	add(new Cosmos::CapDriverSCallback<SpiBusCap,SpiBusCap::Factory>(tRawF ,this, &SpiBusCap::rawFlgs,0));
}

SpiBusCap::Factory::~Factory()
{
}

void SpiBusCap::Factory::doInit(Cosmos::CapContext&)
{
}

void SpiBusCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &SpiBusCap::Factory::getDescription() const 
{
	return _spiDescription;
}

SpiBusCap *SpiBusCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	SpiBusCap *dvr(static_cast<SpiBusCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" SpiBus not available"), 
					  "Area must be obtained from an Instrument object");
}

const Cosmos::CapRoute::Node *SpiBusCap::Factory::stuff(Cosmos::CapContext &cxt, Core::SPI_Bus &spi)
{
	cxt.setDriver(&_spiFactory, new SpiBusCap(spi));
	return _spiFactory.getRouteNode(_spiCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
SpiBusCap::SpiBusCap(Core::SPI_Bus &spi):
	CapDriver(_spiFactory), _spi(spi), _devType(0), _mhzSpeed(5), 
	_spiMode(SPI_Bus::SPIMode0), _locked(false), _maintainCs(false)
{
}

SpiBusCap::~SpiBusCap()
{
}

//-----------------------------------------------------------------------------
void SpiBusCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _spi.name();
}

void SpiBusCap::getPath(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{ // The resource is the pathName of our parent.
	val = TesterBusCap::getHWC(cxt).getResource().getName();
}

//-------------------------------------------------------------------------
void SpiBusCap::getSpeed(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _mhzSpeed;
}

void SpiBusCap::setSpeed(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	if      (val <  1) _mhzSpeed =  1;
	else if (val > 75) _mhzSpeed = 75;
	else               _mhzSpeed = val;
}

//-------------------------------------------------------------------------
void SpiBusCap::getMode(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _spiMode;
}

void SpiBusCap::setMode(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	if      (val < 0) _spiMode = SPI_Bus::SPIMode0;
	else if (val > 3) _spiMode = SPI_Bus::SPIMode0;
	else              _spiMode = (SPI_Bus::SpiMode) val;
}

//-------------------------------------------------------------------------
void SpiBusCap::getType(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = cDevTypes.name(_devType);
}

void SpiBusCap::setType(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool vflg)
{
	const Cosmos::TokenCode *tcode(cDevTypes.find(val.c_str()));
	if (!tcode)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (cxt.getAreaName()+" invalid selection"),
					 (val+", valid choices: "+cDevTypes.list()));

	if (vflg || (_devType == tcode->code())) return;

	if (_locked)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (cxt.getAreaName()+" Device locked"), "use new area for a different type.");

	_devType = tcode->code();
}

//-------------------------------------------------------------------------
void SpiBusCap::doesExist(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	if (_devType == eFlash) {
		HWContext &hwc(TesterBusCap::getHWC(cxt));
		SPI_FlashX25 flash(hwc.getResource().getInstrInfo(), "SpiCap", _spi, 0x200000, 256, _mhzSpeed);
		val = flash.isAvailable(hwc);
	}
	else val = false;		
}

void SpiBusCap::hasErr(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	HWContext &hwc(TesterBusCap::getHWC(cxt));
	val = _spi.hasError(hwc);
}

//-------------------------------------------------------------------------
void SpiBusCap::rawFlgs(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool vflg)
{
	if (_devType != eRawDev) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (cxt.getAreaName()+" invalid usage"), "Raw flags only allowed on raw device.");

	for (size_t idx(0), sep, len(val.size()); idx < len; idx = sep+1) {
		sep = val.find_first_of(',',idx);
		if (sep == (int) val.npos) sep = len;

		std::string sub(val.substr(idx,(sep-idx)));
		const Cosmos::TokenCode *tcode(cRawFlgs.find(sub.c_str()));
		if (!tcode)
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (cxt.getAreaName()+" invalid selection"), 
						 (val+", valid choices: "+cRawFlgs.list()));
		if (vflg) continue;

		if (tcode->code() == eMainCs) _maintainCs = true;
		if (tcode->code() == eEndCs)  _maintainCs = false;
		if (tcode->code() == eDisabl) {
			HWContext &hwc(TesterBusCap::getHWC(cxt));
			Cosmos::Mutex::Lock csLock(_spi.getMutex()); // Get access to port.
			if (_locked) _spi.disable(hwc);
			_locked = false;
		}
	}
}

//-------------------------------------------------------------------------
void SpiBusCap::doWrite(const Cosmos::Token&, const Cosmos::ConstArrayOfOctet &data, 
						int idx, int len, Cosmos::CapContext &cxt, bool vflg)
{
	if (len > data.size()) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (cxt.getAreaName()+" invalid length"), 
					 "Write length gt than given data size");

	HWContext &hwc(TesterBusCap::getHWC(cxt));

	if (_devType == eRawDev) { // Raw mode uses the Spi directly.
		Cosmos::Mutex::Lock csLock(_spi.getMutex()); // Get access to port.
		if (!_locked) _spi.init(hwc,_mhzSpeed,_spiMode);
		_spi.write(hwc, data.getBuffer(), len, _maintainCs);
	}
	else if (_devType == eEeprom) {
		SPI_Eeprom eep(hwc.getResource().getInstrInfo(), "SpiCap", _spi, 0x10000, 64, _mhzSpeed);
		eep.write(hwc, idx, data.getBuffer(), len);
	}
	else {
		SPI_FlashX25 flash(hwc.getResource().getInstrInfo(), "SpiCap", _spi, 0x200000, 256, _mhzSpeed);
		flash.write(hwc, idx, data.getBuffer(), len);
	}
	_locked = true; // Transaction triggers lock
}

//-------------------------------------------------------------------------
void SpiBusCap::doRead(const Cosmos::Token&, Cosmos::ArrayOfOctet &data, int idx, int len, Cosmos::CapContext &cxt)
{
	HWContext &hwc(TesterBusCap::getHWC(cxt));

	data.alloc(len);
	if (_devType == eRawDev) { // Raw mode uses the Spi directly.
		if (len <= 0)
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (cxt.getAreaName()+" out-of-range"), "Invalid read length");

		Cosmos::Mutex::Lock csLock(_spi.getMutex()); // Get access to port.
		if (!_locked) _spi.init(hwc,_mhzSpeed,_spiMode);
		_spi.read(hwc, data.getBuffer(), len, _maintainCs);
	}
	else if (_devType == eEeprom) {
		SPI_Eeprom eep(hwc.getResource().getInstrInfo(), "SpiCap", _spi, 0x10000, 64, _mhzSpeed);
		eep.read(hwc, idx, data.getBuffer(), len);
	}
	else {
		SPI_FlashX25 flash(hwc.getResource().getInstrInfo(), "SpiCap", _spi, 0x200000, 256, _mhzSpeed);
		flash.read(hwc, idx, data.getBuffer(), len);
	}
	_locked = true; // Transaction triggers lock
}

//--------------------------------------------------------------------------------------
