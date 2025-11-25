/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "I2cCap.h" // Assure can compile standalone.
#include "testerbus/capconnect/TesterBusCap.h"
#include "instrument_generic/i2c/I2cGpio.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "instrument_generic/i2c/I2cEepromT1.h"
#include "instrument_generic/i2c/I2cDeviceScanner.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>

using namespace LTXC;
using Core::InstrGeneric::Cap::I2cBusCap;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _i2cCapPath   ("InstrGeneric.I2C");

	Cosmos::CapImpl::DriverDesc _i2cDescription("\
InstrGeneric::I2C:  Provides access to an Instrument I2C Bus. With built in support of 1byte/2byte eeprom device types.\n\
**** Only 1 device selection allowed per Area. Create multiple Areas for accessing multiple devices.\n\
NOTE:: Raw device access is not thread-locked (eepromAccess is).");

	enum DevCodes { eRawDev, e0EEprom, e1EEprom, eGpio };
	Cosmos::TokenCodeSet cDevTypes; // CodeSet for Device type
	const Cosmos::TokenCode _cRaw     ("Raw",         eRawDev,  cDevTypes);
	const Cosmos::TokenCode _c1ByteEep("1ByteEeprom", e0EEprom, cDevTypes);
	const Cosmos::TokenCode _c2ByteEep("2ByteEeprom", e1EEprom, cDevTypes);
	const Cosmos::TokenCode _c3Gpio   ("GpioPort",    eGpio,    cDevTypes);

	enum RawCodes { eISB, eISA, eDis };
	Cosmos::TokenCodeSet cRawFlgs;	// CodeSet for RawDevice accessFlags
	const Cosmos::TokenCode _cISB("ISB", eISB, cRawFlgs, "=Issue start before");
	const Cosmos::TokenCode _cISA("ISA", eISA, cRawFlgs, "=Issue stop after");
	const Cosmos::TokenCode _cDis("Disable", eDis, cRawFlgs, "=Disable port");

	Cosmos::CapImpl::CallbackToken tName ("Name",    "I2c port name");
	Cosmos::CapImpl::CallbackToken tPath ("Path",    "Parent instrument/module (resource) name");
	Cosmos::CapImpl::CallbackToken tType ("Type",    cDevTypes.list("Device type: ",true).c_str());
	Cosmos::CapImpl::CallbackToken tSpeed("Speed",   "I2C port speed (100,400,1000) KHz");
	Cosmos::CapImpl::CallbackToken tDevic("Device",  "Selected Device Id, getLarray returns all available for selected device type.");
	Cosmos::CapImpl::CallbackToken tData ("Data",    "Data access: Read/Write");
	Cosmos::CapImpl::CallbackToken tExist("Exists",  "Existence test (Port & Device)");
	Cosmos::CapImpl::CallbackToken tColl ("Collision","Devices which have detected a collision.");
	Cosmos::CapImpl::CallbackToken tAcqOK("AckOK",   "Return AckOK status of last transaction");
	Cosmos::CapImpl::CallbackToken tRawF ("RawFlags",cRawFlgs.list("I2c next transaction RawAccess flags, reset after transaction: ",true).c_str());

	// Instanciate (register) our factory.
	I2cBusCap::Factory       _i2cFactory;
}

//--------------------------------------------------------------------------------------
I2cBusCap::Factory::Factory(): CapFactory(_i2cCapPath.str())
{
	if (this != &_i2cFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrGeneric::CapFactory(I2cBus) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverSCallback<I2cBusCap,I2cBusCap::Factory>(tName ,this, 0, &I2cBusCap::getName));
	add(new Cosmos::CapDriverSCallback<I2cBusCap,I2cBusCap::Factory>(tPath ,this, 0, &I2cBusCap::getPath));
	add(new Cosmos::CapDriverSCallback<I2cBusCap,I2cBusCap::Factory>(tType ,this, &I2cBusCap::setType,&I2cBusCap::getType));
	add(new Cosmos::CapDriverICallback<I2cBusCap,I2cBusCap::Factory>(tSpeed,this, &I2cBusCap::setSpeed,&I2cBusCap::getSpeed));
	add(new Cosmos::CapDriverICallback<I2cBusCap,I2cBusCap::Factory>(tDevic,this, &I2cBusCap::setDev, &I2cBusCap::getDev, 
															0, &I2cBusCap::availDevs));
	add(new Cosmos::CapDriverOCallback<I2cBusCap,I2cBusCap::Factory>(tData ,this, &I2cBusCap::wrByte,&I2cBusCap::rdByte,
															&I2cBusCap::doWrite,&I2cBusCap::doRead));
	add(new Cosmos::CapDriverBCallback<I2cBusCap,I2cBusCap::Factory>(tExist,this, 0, &I2cBusCap::doesExist));
	add(new Cosmos::CapDriverBCallback<I2cBusCap,I2cBusCap::Factory>(tAcqOK,this, 0, &I2cBusCap::acqOK));
	add(new Cosmos::CapDriverICallback<I2cBusCap,I2cBusCap::Factory>(tColl, this, 0, &I2cBusCap::hasColl, 0, &I2cBusCap::collDevs));
	add(new Cosmos::CapDriverSCallback<I2cBusCap,I2cBusCap::Factory>(tRawF ,this, &I2cBusCap::rawFlgs,0));
}

I2cBusCap::Factory::~Factory()
{
}

void I2cBusCap::Factory::doInit(Cosmos::CapContext&)
{
}

void I2cBusCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &I2cBusCap::Factory::getDescription() const 
{
	return _i2cDescription;
}

I2cBusCap *I2cBusCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	I2cBusCap *dvr(static_cast<I2cBusCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" I2cBus not available"), 
					  "Area must be obtained from an Instrument object");
}

const Cosmos::CapRoute::Node *I2cBusCap::Factory::stuff(Cosmos::CapContext &cxt, Core::I2C_Bus &i2c)
{
	cxt.setDriver(&_i2cFactory, new I2cBusCap(i2c));
	return _i2cFactory.getRouteNode(_i2cCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
I2cBusCap::I2cBusCap(Core::I2C_Bus &i2c):
	CapDriver(_i2cFactory), _i2c(i2c), _devType(0), _devId(-1), _eepSize(-1), _speed(I2C_Bus::S400k),
	_locked(false), _issueStartBefore(false), _issueStopAfter(false), _acqOK(false)
{
}

I2cBusCap::~I2cBusCap()
{
}

//-----------------------------------------------------------------------------
void I2cBusCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _i2c.name();
}

void I2cBusCap::getPath(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{ // The resource is the pathName of our parent.
	val = TesterBusCap::getHWC(cxt).getResource().getName();
}

void I2cBusCap::getType(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = cDevTypes.name(_devType);
}

void I2cBusCap::getDev(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _devId;
}

void I2cBusCap::getSpeed(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _speed;
}

void I2cBusCap::doesExist(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = (_devId >= 0);
}

void I2cBusCap::acqOK(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = _acqOK;
}

void I2cBusCap::hasColl(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	val = _i2c.hasCollision(TesterBusCap::getHWC(cxt));
}

//-------------------------------------------------------------------------
void I2cBusCap::setType(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool vflg)
{
	const Cosmos::TokenCode *tcode(cDevTypes.find(val.c_str()));
	if (!tcode)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (cxt.getAreaName()+" invalid selection"),
					 (val+", valid choices: "+cDevTypes.list()));

	if (vflg || (_devType == tcode->code())) return;

	if (_locked)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (cxt.getAreaName()+" Port/Device locked"), "use new area for a different type.");

	_devType = tcode->code();
	_availIds = 0; // Clear available / collision devices for rescan.
	_collIds = 0;
	_eepSize = -1;
	_devId   = -1;
}

void I2cBusCap::setSpeed(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	if      (val <  350) _speed = I2C_Bus::S100k;
	else if (val > 3950) _speed = I2C_Bus::S4M;
	else if (val >  950) _speed = I2C_Bus::S1M;
	else                 _speed = I2C_Bus::S400k;
}

//-------------------------------------------------------------------------
void I2cBusCap::_findDevs(Core::HWContext &hwc)
{
	I2C_DeviceScanner(_i2c,_speed).scan(hwc, Cosmos::BitMask("0,2..255"), _availIds, &_collIds);
}

void I2cBusCap::availDevs(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext &cxt)
{
	_findDevs(TesterBusCap::getHWC(cxt)); // Always rescan on this token request.

	Cosmos::BitMask adevs(_availIds);
	if ((_devType == e1EEprom) || (_devType == e0EEprom))
		adevs &= Cosmos::BitMask("160,162..174");

	arr.alloc(adevs.numBits());
	int i(0);
	for(Cosmos::BitMask::iterator itr(adevs.begin()); !itr.atEnd(); ++itr, ++i)
		arr[i] = *itr;
}

void I2cBusCap::collDevs(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext &cxt)
{
	if (_availIds.empty()) _findDevs(TesterBusCap::getHWC(cxt));

	arr.alloc(_collIds.numBits());
	int i(0);
	for(Cosmos::BitMask::iterator itr(_collIds.begin()); !itr.atEnd(); ++itr, ++i)
		arr[i] = *itr;
}

void I2cBusCap::setDev(const Cosmos::Token &t, int val, Cosmos::CapContext &cxt, bool vflg) 
{
	if (_locked && (_devId != val))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (cxt.getAreaName()+" Port/Device locked"), "use new area for a different device.");

	if (vflg || (_devId == val)) return;

	if (_availIds.empty()) _findDevs(TesterBusCap::getHWC(cxt));

	if (!_availIds[val]) {
		std::stringstream detail;
		detail<<"Device "<<val<<" not available, available= ";
		if (_availIds.any()) detail<<_availIds;
		else detail<<"*None*";
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (cxt.getAreaName()+" Device not available"), detail.str());
	}

	_devId = val;
	if (_devType == e1EEprom)
		_eepSize = 0xffff; // 2byte addressing. set size to 64K.  App should know true size.
	else if (_devType == e0EEprom) {
		_eepSize = 256;

		// Expand to adjacent pages if standard eeprom device (addr = 0xAX)
		Cosmos::BitMask adevs(_availIds);
		adevs &= Cosmos::BitMask("160,162..174");
		for(int i(_devId); adevs[++i]; _eepSize+=256);

		// Adjust for legal chip sizes
		if      ((_eepSize >  256) && (_devId & 1)) _eepSize =  256;
		else if ((_eepSize >  512) && (_devId & 3)) _eepSize =  512;
		else if ((_eepSize > 1024) && (_devId & 7)) _eepSize = 1024;
	}
}

//-------------------------------------------------------------------------
void I2cBusCap::rawFlgs(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool vflg)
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
		if (tcode->code() == eISB) _issueStartBefore = true;
		if (tcode->code() == eISA) _issueStopAfter   = true;
		if (tcode->code() == eDis) {
			HWContext &hwc(TesterBusCap::getHWC(cxt));
			Cosmos::Mutex::Lock csLock(_i2c.getMutex()); // Get access to port.
			if (_locked) _i2c.disable(hwc);
			_locked = false;
		}
	}
}

//-------------------------------------------------------------------------
void I2cBusCap::doWrite(const Cosmos::Token&, const Cosmos::ConstArrayOfOctet &data, 
						int idx, int len, Cosmos::CapContext &cxt, bool vflg)
{
	if (len > data.size()) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (cxt.getAreaName()+" invalid length"), 
					 "Write length gt than given data size");

	HWContext &hwc(TesterBusCap::getHWC(cxt));

	if (_devType == eRawDev) { // Raw mode uses the I2c directly.
		Cosmos::Mutex::Lock csLock(_i2c.getMutex()); // Get access to port.
		if (!_locked) _i2c.init(hwc,_speed);
		_acqOK = _i2c.write(hwc, data.getBuffer(), len, _issueStartBefore, _issueStopAfter);
		_issueStartBefore = false;
		_issueStopAfter   = false;
	}
	else if (_devType == eGpio) { // Gpio mode simple write sequence.
		if (_devId < 0) 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (cxt.getAreaName()+" no device"), 
						 "Gpio device not selected");

		I2C_Gpio gpio(_i2c, _devId, _speed);
		_acqOK = (gpio.writeGpio(hwc, data) != len);
	}
	else {
		bool err = (idx + len > _eepSize);
		if (_devId < 0) 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (cxt.getAreaName()+" no device"), 
						 "Eeprom device not selected");
		if (err)
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (cxt.getAreaName()+" out-of-range"), 
						 "Write access out of range");
		int chipId = (_devId - 0xA0) / 2;
		if (_devType == e0EEprom) {
			I2C_EepromT0 eep(hwc.getResource().getInstrInfo(), _devId, "I2cCap", _i2c, _eepSize, _speed);
			_acqOK = eep.writeArr(hwc, idx, data) != len;
		}
		else {
			I2C_EepromT1 eep(hwc.getResource().getInstrInfo(), _devId, "I2cCap", _i2c, _eepSize, 32, _speed);
			_acqOK = eep.writeArr(hwc, idx, data) != len;
		}
	}
	_locked = true; // Transaction triggers lock
}

//-------------------------------------------------------------------------
void I2cBusCap::doRead(const Cosmos::Token&, Cosmos::ArrayOfOctet &data, int idx, int len, Cosmos::CapContext &cxt)
{
	HWContext &hwc(TesterBusCap::getHWC(cxt));

	if (_devType == eRawDev) { // Raw mode uses the I2c directly.
		if (len <= 0)
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (cxt.getAreaName()+" out-of-range"), "Invalid read length");

		data.alloc(len);
		Cosmos::Mutex::Lock csLock(_i2c.getMutex()); // Get access to port.
		if (!_locked) _i2c.init(hwc,_speed);
		_i2c.read(hwc, data.getBuffer(), len, _issueStartBefore, _issueStopAfter);
		_issueStartBefore = false;
		_issueStopAfter   = false;
		_acqOK = true;
	}
	else if (_devType == eGpio) { // Gpio mode simple write sequence.
		if (_devId < 0) 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (cxt.getAreaName()+" no device"), 
						 "Gpio device not selected");

		I2C_Gpio gpio(_i2c, _devId, _speed);
		data.alloc(len);
		_acqOK = (gpio.readGpio(hwc, data) != len);
	}
	else {
		bool err = (idx + len > _eepSize);
		if (_devId < 0) 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (cxt.getAreaName()+" no device"), 
						 "Eeprom device not selected");
		if (err)
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (cxt.getAreaName()+" out-of-range"), 
						 "Read access out of range");

		data.alloc(len);
		if (_devType == e0EEprom) {
			I2C_EepromT0 eep(hwc.getResource().getInstrInfo(), _devId, "I2cCap", _i2c, _eepSize, _speed);
			_acqOK = eep.readArr(hwc, idx, data) != len;
		}
		else {
			I2C_EepromT1 eep(hwc.getResource().getInstrInfo(), _devId, "I2cCap", _i2c, _eepSize, 32, _speed);
			_acqOK = eep.readArr(hwc, idx, data) != len;
		}
	}
	_locked = true; // Transaction triggers lock
}

//--------------------------------------------------------------------------------------
void I2cBusCap::wrByte(const Cosmos::Token&, unsigned char data, Cosmos::CapContext &cxt, bool vflg)
{
	HWContext &hwc(TesterBusCap::getHWC(cxt));

	if (_devType == eGpio) { // Gpio mode simple write sequence.
		if (_devId < 0) 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (cxt.getAreaName()+" no device"), 
						 "Gpio device not selected");

		I2C_Gpio gpio(_i2c, _devId, _speed);
		_acqOK = gpio.setGpio(hwc, data);
	}
	else
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (cxt.getAreaName()+" writeByte only valid for GPIO device."), "");

	_locked = true; // Transaction triggers lock
}

//-------------------------------------------------------------------------
void I2cBusCap::rdByte(const Cosmos::Token&, unsigned char &data, Cosmos::CapContext &cxt)
{
	HWContext &hwc(TesterBusCap::getHWC(cxt));

	if (_devType == eGpio) { // Gpio mode simple write sequence.
		if (_devId < 0) 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (cxt.getAreaName()+" no device"), 
						 "Gpio device not selected");

		I2C_Gpio gpio(_i2c, _devId, _speed);
		data = gpio.getGpio(hwc);
	}
	else
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (cxt.getAreaName()+" readByte only valid for GPIO device."), "");

	_locked = true; // Transaction triggers lock
}

//--------------------------------------------------------------------------------------
