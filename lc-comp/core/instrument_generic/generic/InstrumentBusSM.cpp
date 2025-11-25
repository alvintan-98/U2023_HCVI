/*************************************************************************\
* (c) Copyright 2002-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "InstrumentBusSM.h" // Assure can compile standalone
#include "instrument_generic/i2c/I2cBus.h"
#include "instrument_generic/i2c/I2cTempLM75.h"
#include "instrument_generic/usb/USB_Port.h"
#include <map>
#include "cosmlib/string_util/OStreamFlags.h"
#include <iomanip>

using namespace LTXC;
using Core::InstrumentBusSM;

namespace {
	class DefaultCpiSensorMgr : public Core::SensorMgr
	{
	public:
		//! ctor with unique swId, name; number of types and maximum conversion Time for a reading of all values
		DefaultCpiSensorMgr() : Core::SensorMgr() {}
		~DefaultCpiSensorMgr() {}

		// registration: default swId sensors
		// [0] = hot air exit temp: must always exist
		// [1] = cold input air temp (may not exist)
		// [2] = I2C port 1 temp sensor 0 (may not exist)
		// [3] = I2C port 1 temp sensor 1 (may not exist)
		void registerSensors(Core::HWContext &hwc, Core::InstrumentBusSM const &bus);

	private: // disallow copies of any kind.
		DefaultCpiSensorMgr(DefaultCpiSensorMgr const &) = delete;
		DefaultCpiSensorMgr &operator=(DefaultCpiSensorMgr const &) = delete;
	};
}

//-----------------------------------------------------------------------------
InstrumentBusSM::InstrumentBusSM(const Core::InstrumentInfo &iInfo, const std::string &busName) :
	InstrumentModule(iInfo, busName),
	_sensorMgr(new DefaultCpiSensorMgr()) // call setSensorMgr() to overwrite
{
}

InstrumentBusSM::~InstrumentBusSM()
{
}

//-----------------------------------------------------------------------------
Core::I2C_Bus *InstrumentBusSM::findI2cBus(const std::string &name) const
{
	if (name.empty()) return 0; // Un-named port is no selection.

	const I2cBusTable &iTbl(getI2cBuses());
	if (iTbl.empty()) return 0; // NO ports available.

	Cosmos::Token tname(name.c_str());
	for(int i(0); i<(int)iTbl.size(); ++i)
		if (tname == iTbl[i]->name().c_str()) return iTbl[i];
	return 0; // No match return 0.
}

Core::JTagPort *InstrumentBusSM::findJTagPort(const std::string &name) const
{
	if (name.empty()) return 0; 

	const JTagPortTable &jTbl(getJTagPorts());
	if (jTbl.empty()) return 0; // NO ports available.

	Cosmos::Token tname(name.c_str());
	for(int i(0); i<(int)jTbl.size(); ++i)
		if (tname == jTbl[i]->name().c_str()) return jTbl[i];
	return 0; // No match return 0.
}

Core::USB_Port *InstrumentBusSM::findUsbPort(const std::string &name) const
{
	if (name.empty()) return 0; 

	const UsbPortTable &tbl(getUsbPorts());
	if (tbl.empty()) return 0; // NO ports available.

	Cosmos::Token tname(name.c_str());
	for(int i(0); i<(int)tbl.size(); ++i)
		if (tname == tbl[i]->getName().c_str()) return tbl[i];
	return 0; // No match return 0.
}

Core::RegisterBus *InstrumentBusSM::findRegisterBus(const std::string &name) const
{
	if (name.empty()) return 0;

	const RegBusTable &rTbl(getRegBuses());
	if (rTbl.empty()) return 0; // NO Buses available.

	Cosmos::Token tname(name.c_str());
	for(int i(0); i<(int)rTbl.size(); ++i)
		if (tname == rTbl[i]->getName(false).c_str()) return rTbl[i];
	return 0; // No match return 0.
}

//-----------------------------------------------------------------------------
Core::I2C_Bus &InstrumentBusSM::getI2cBus(const std::string &name) const
{
	Core::I2C_Bus *ibus(findI2cBus(name));
	if (ibus != 0) return *ibus;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrName()+":getI2cBus Bus not found"), ("BusName: "+name));
}

Core::JTagPort &InstrumentBusSM::getJTagPort(const std::string &name) const
{
	Core::JTagPort *jport(findJTagPort(name));
	if (jport != 0) return *jport;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrName()+":getJTagPort Port not found"), ("PortName: "+name));
}

Core::RegisterBus &InstrumentBusSM::getRegisterBus(const std::string &name) const
{
	Core::RegisterBus *rbus(findRegisterBus(name));
	if (rbus != 0) return *rbus;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrName()+":getRegisterBus Bus not found"), ("BusName: "+name));
}

Core::USB_Port &InstrumentBusSM::getUsbPort(const std::string &name) const
{
	Core::USB_Port *port(findUsbPort(name));
	if (port != 0) return *port;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrName()+":getUsbPort Port not found"), ("PortName: "+name));
}

void InstrumentBusSM::registerRegBus(Core::RegisterBus &rbus)
{
	_regBuses.push_back(&rbus);
}

void InstrumentBusSM::registerJTagPort(Core::JTagPort &jport)
{
	_jtagPorts.push_back(&jport);
}

void InstrumentBusSM::registerI2cBus(Core::I2C_Bus &i2c)
{
	_i2cBuses.push_back(&i2c);
}

void InstrumentBusSM::registerUsbPort(Core::USB_Port &port)
{
	_usbPorts.push_back(&port);
}

void InstrumentBusSM::setSensorMgr(Core::SensorMgr *sensorMgr)
{
	_sensorMgr = Core::SensorMgrUptr(sensorMgr);
}

void InstrumentBusSM::registerSpiBusForDebugAccess(Core::SPI_Bus &spi)
{
	for(int i(0); i<_spiDebugTbl.size(); ++i)
		if (&spi == _spiDebugTbl[i]) return; // Do not allow same bus in table more than once.
	_spiDebugTbl.push_back(&spi);
}

//-----------------------------------------------------------------------------
void InstrumentBusSM::displayConfig(Core::HWContext &hwc, std::ostream &str, 
									Core::ConfigDisplay::Flags flgs,
									const std::string &offsIn) const
{
	int mFlgs = flgs;
	mFlgs &= ~ConfigDisplay::Id;

	if (Cosmos::OStreamFlags::isXml(str)) {
		str <<offsIn<<"<BusSM>";
		if (mFlgs & ConfigDisplay::BusSM) {
			str << *this << "<IsAlive>";
			isAlive(hwc, &str);
			str<<"</IsAlive>"<<std::endl<<offsIn;
			std::string pstat(getPowerStatus(hwc));
			if (!pstat.empty()) str<<"<Power>"<<pstat<<"</Power>";
			if (hasTemp()) {
				str<<"<Temp>"<<getTemp(hwc); // Include cold if present.
				if (hasTemp(false)) str<<" "<<getTemp(hwc,false);
				str<<"</Temp>";
			}
		}
		InstrumentModule::displayConfig(hwc, str, (ConfigDisplay::Flags) mFlgs, "");
		str <<"</BusSM>"<<std::endl;
		return;
	}

	std::string offs(offsIn);
	if (mFlgs & ConfigDisplay::BusSM) {
		str << offs << *this << " ";
		isAlive(hwc, &str);
		std::string pstat(getPowerStatus(hwc));
		if (!pstat.empty()) str<<" Power="<<pstat;
		if (hasTemp()) {
			str<<" Temp="<<getTemp(hwc);
			if (hasTemp(false)) 
				str<<" / "<<getTemp(hwc, false);
		}
		str << std::endl;
		offs += "  ";
	}
	InstrumentModule::displayConfig(hwc, str, (ConfigDisplay::Flags) mFlgs, offs);
}

//-----------------------------------------------------------------------------
bool InstrumentBusSM::isPowerOn(Core::HWContext &hwc) const
{
	return isAlive(hwc);
	/*
	  TesterBus::Register &p0reg = context->getPage0Register();
	  p0reg.SetResource(0);			// Point to Thif.
	  int stat;
	  int slot = getSlotId() << 8;
	  do {
	  p0reg.Write((THIF_InstFpgaStat), slot);
	  } while (((stat = p0reg.Read(THIF_InstFpgaStat)) & 0x7F00) != slot && !p0reg.IsSimMode());
	  return (stat & 0x4) ? false : true;
	*/
}

std::string InstrumentBusSM::getPowerStatus(Core::HWContext &hwc) const
{
	return "";
}

//-----------------------------------------------------------------------------
void InstrumentBusSM::hwProbe(Core::HWContext &hwc)
{
	_state = Instanciated;
}

void InstrumentBusSM::configInitialize(Core::HWContext &hwc, ConfigMode cmode)
{
	hwProbe(hwc);
	InstrumentModule::configInitialize(hwc, cmode);
	_state = Configured;
	configFinalize(hwc, cmode);
}

void InstrumentBusSM::configFinalize(Core::HWContext &hwc, ConfigMode cmode)
{
	if (_state == Configured)
		_state = (isAlive(hwc) ? IsAlive : ConfigError);
}

//-----------------------------------------------------------------------------
void InstrumentBusSM::proValidateState(Core::HWContext &hwc, 
									   Core::InstrumentConfig::SystemState req)
{
	if (req == WarmOn) validateWarmOnState(hwc);
}

void InstrumentBusSM::validateWarmOnState(Core::HWContext &hwc)
{
	if (hwc.isSimMode()) return;
	return;
	/*
	  if (!_myFpgas.empty()) {//GEM00024096
	  //use FpgaLoader to scan <Rev> </Rev> 
	  std::unique_ptr<FpgaLoader> refLoader((_myFpgas[0])->getFpgaLoader());
	  HWContext hwc;
	  refLoader->getLoadImage(&hwc, _myFpgas, true);
	  //compare (_myFpgas[0]).getImageRev() and (_myFpgas[0]).getDesignRev() for sm minimum revision check. 
	  }

	  if (!_myFpgas.empty()) {
	  //testing minimum SM revision.
	  if (!((_myFpgas[0])->getDesignRev()>=(_myFpgas[0])->getImageRev())){
	  _mStat |= msWarning;
	  if (_statMsg.size() != 0)
	  _statMsg += " : ";
	  _statMsg += "Failed SM rev check";
	  hwc.getCOut()
	      << "InstrSmPower::validateWarmOnState - " << "SM minimum revision check failed on slot " << getSlotId() << "."
		  << "Minimum expected :" <<std::hex << (_myFpgas[0])->getImageRev() << " Actual :" << (_myFpgas[0])->getDesignRev() << std::dec;
		  << " - it is recommended to contact maintenance personnel to update SM FPGA code." << std::endl;
	  }
	  //SAPPHIRE_DEBUG_ASSERT((_myFpgas[0])->getImageRev()<= (_myFpgas[0])->getDesignRev(), Sapphire::SapLib::AssertionFailure);
	  }
	*/
}

//-----------------------------------------------------------------------------
// registration: fill sensors and sensorsByType with default swId sensors
// [0] = hot air exit temp: must always exist
// [1] = cold input air temp (may not exist)
// [2] = I2C port 1 temp sensor 0 (may not exist)
// [3] = I2C port 1 temp sensor 1 (may not exist)
void DefaultCpiSensorMgr::registerSensors(Core::HWContext &hwc, Core::InstrumentBusSM const &bus)
{
	if (isRegistered) // caller configFinalize() may be called many times as part of bootTP configuration
		return;

	Core::I2C_Bus &i2cPort0(bus.getI2cBus("CpiId"));
	Core::I2C_Bus &i2cPort1(bus.getI2cBus("CpiB1"));
	Core::SensorUptr lsensors[] = {
		Core::SensorUptr(new Core::I2C_LM75TempSensor(0, "Hot Outlet", i2cPort0, 0)), // hot output temp sensor (always exists)
		Core::SensorUptr(new Core::I2C_LM75TempSensor(1, "Cold Inlet", i2cPort0, 1)), // cold input temp sensor if it exists
		Core::SensorUptr(new Core::I2C_LM75TempSensor(2, "I2C Port1 sensor0", i2cPort1, 0)), // I2C Port1 temp sensor 0 if it exists
		Core::SensorUptr(new Core::I2C_LM75TempSensor(3, "I2C Port1 sensor1", i2cPort1, 1)), // I2C Port1 temp sensor 1 if it exists
	};
	for (Core::SensorUptr &sensor : lsensors) {
		if (sensor->isAvailable(hwc)) {
			sensor->init(hwc);
			emplace(sensor); // takes ownership of Uptr
		}
	}
	finalize();
}

//-----------------------------------------------------------------------------
void InstrumentBusSM::print(std::ostream &str) const
{
	if(Cosmos::OStreamFlags::isXml(str))
		str <<"<BusSM name='"<<getName()<<"'>" 
			<<"<Rsrc>0x"<<std::hex<<getBaseRsrc()<<std::dec<<"</Rsrc>"
			<<"</BusSM>";
	else
		str <<std::hex<<std::setfill('0') 
			<<"BusSM:"<<getName()<<":: Rsrc 0x"<<std::setw(4)<<getBaseRsrc()
			<<std::dec<<std::setfill(' ') 
			;
}

//-----------------------------------------------------------------------------
