/*************************************************************************\
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
// Copied from /vobs/idrivers/config/dmd_system/databus/BusSM.cpp
//   gvimdiff ../../dmd_system/databus/BusSM.cpp BusSM.cpp

#include "BusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace LTXC;
using namespace LTXC::Xseries;

//----------------------------------------------------------------------
// hugeBus is a ptr, not a reference, because it can be null.
BusSM::BusSM(const Core::InstrumentInfo &iInfo, Core::RegisterBus &bigBus, Core::RegisterBus *hugeBus)
	: InstrumentBusSM(iInfo, "BusSM")
	, _bigBus(bigBus)
	, _hugeBus(hugeBus)
	, _IdEepromMutex()
	, _i2c_bus1(_IdEepromMutex, /*register*/ EEPROM_REG, "XsId", bigBus)
	, _idI2C_Eeprom(iInfo, (iInfo.getName()+"_IdEeprom"), _i2c_bus1, /*chipId*/0, 2048, LTXC::Core::I2C_Bus::S100k)
	, _idSection(new Core::EepromSection(_idI2C_Eeprom, "XseriesId", 0, 256))
	, _idTranslator(_idSection, /*simParentId*/ iInfo.getId())
	, _eventLink(iInfo)
{
	_regBuses.push_back(&_bigBus);
    if (_hugeBus) {
        // Do not push a non-existent bus:  every pointer pushed into regBuses
        // counts as an active bus in tester bus.
        _regBuses.push_back(_hugeBus);
    }
	_i2cBuses.push_back(&_i2c_bus1);
}

BusSM::~BusSM()
{
}

//----------------------------------------------------------------------
Core::IdEeprom &BusSM::idEeprom() 
{
	return _idTranslator; 
}

Core::InstrumentHistory &BusSM::instrHistory() 
{
	return Core::InstrumentHistory::getNullHistory();
}

Core::Eeprom &BusSM::calDataStore()
{
	return Core::Eeprom::getNullEeprom();
}

Core::IdEeprom *BusSM::findIdEeprom()
{
	return &_idTranslator;
}

Core::EventLink &BusSM::getEventLink()
{
	return _eventLink;
}

//----------------------------------------------------------------------
bool BusSM::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_bigBus); // Read/Write something common. 
		reg.write(EEPROM_REG, 0); 		// Write pat to Eeprom port.
		unsigned int vId1 = reg.read(BOARD_ID_REG);
		unsigned int dbg1 = reg.read(EEPROM_REG);
		reg.write(EEPROM_REG, 1);
		unsigned int vId2 = reg.read(BOARD_ID_REG);
		unsigned int dbg2 = reg.read(EEPROM_REG);
		//std::cout<<" RegRead:"<<std::hex<<" "<<vId1<<"=="<<vId2
		//  <<" "<<dbg1<<" / "<<dbg2<<std::dec<<std::endl;
		alive = ((vId1 == vId2) && (dbg1 != dbg2));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

Core::Eeprom *BusSM::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id")   return &_idI2C_Eeprom;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

double BusSM::getTemp(Core::HWContext &hwc, bool) const
{
    Core::I2C_Bus *ibus(findI2cBus("XsId"));
    if (!ibus) return -1;
    try {
        Core::I2C_DS1621TempSensor tIc(*ibus, 1);  // FIXME.  At next LTS should become part of instantiation .h definition.
        if (tIc.isAvailable(hwc)) {
            tIc.init(hwc);
            return tIc.readTemp(hwc);
        }
    }
    catch(...) {
    }
    Cosmos::BaseException::clearException();
    return -1;
}

bool BusSM::hasTemp(bool) const
{
    return true;
}

//----------------------------------------------------------------------
void BusSM::displayExtra(Core::HWContext &hwc, std::ostream &str, 
							  Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
}

//----------------------------------------------------------------------
Core::RegisterBus &BusSM::getAssignedRegBus(int rsrcNum)
{	// Return the system provided version which could be shadowed.
	if (rsrcNum == getSlotId()) 
        return _bigBus;

	if (_rsrcMsk[rsrcNum]) 
		return _hugeBus ? *_hugeBus : _bigBus;

	return Core::RegisterBus::getNullBus();
}

Core::RegisterBus &BusSM::getBigBus()
{	// Return the system provided version which could be shadowed. 
	return _bigBus;
}

Core::RegisterBus &BusSM::getHugeBus()
{	// Return the system provided version which could be shadowed. 
    if (_hugeBus) {
        return *_hugeBus;
    }
    else {
        return Core::RegisterBus::getNullBus();
    }
}

void BusSM::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    tTbl.push_back(_rsrcMsk);
}

//----------------------------------------------------------------------
bool BusSM::validId(Core::HWContext &hwc)
{ 
	if (hwc.isSimMode()) return true;
	if (_state == NonExistent) return false; // Nonexistent cannot be brought back to life.
	if (!isAlive(hwc)) { // 9656 not responsive, 
		bool regOk(false);
		if (_state != Instanciated) {
			// If we are not a fresh instanciation, refresh driver (which re-probes/sets-up Pci devices).
			//XXXXX  PciConfigurator::Reference().refreshDriver();
			regOk = isAlive(hwc);
		}
		if (!regOk) {
			_state = ConfigError;	// Cannot talk to 9656, we have a config error.
			return false;
		}
	}
	_state = IsAlive; // 9656 is alive.
	// Reg access ok, check for Eeprom existence.
	return _idI2C_Eeprom.isAvailable(hwc);
}

void BusSM::initBus(const Cosmos::BitMask &msk)
{
	_rsrcMsk = msk;
	_rsrcMsk += getSlotId();
}

void BusSM::updateRegTbl(const XDB::RegisterTable &regs, bool huge)
{
	//XXXXXX

    if (huge) {
        if (_hugeBus) {
            _hugeBus->wrappedBus().updateRegTable(regs);
        }
        else {
            std::stringstream detail;
            detail << "_hugeBus == 0" ;
            COSMOS_THROW(Cosmos::RuntimeError, 
                     "Xseries::BusSM::updateRegTbl:  ", detail.str());
        }
    }
    else {
        _bigBus.wrappedBus().updateRegTable(regs);
    }
}

void BusSM::finalizeConstruction()
{
}

void BusSM::busInit()
{
	Cosmos::BitMask msk;
	msk += getBaseRsrc();
	initBus(msk);				// Default setup for boot process;

  // fill in label
  Cosmos::BitMask slot;
  slot += getInstrInfo().getSlotId();
  Core::TesterBus::InstrumentTable::getInstrumentTable().setLabel("Xseries", slot);
}

//-----------------------------------------------------------------------
void BusSM::powerOnReset(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_bigBus);
	//using namespace XXXXXXXXX;
	//reg.write(XXXX, XXXX_YYY); // Hard reset board.
	reg.read(BOARD_ID_REG); // Read ID to assure reset write is processed.
	hwc.usDelay() |= 100000;	// Wait 100ms for reset to settle out.
}

// Finalize the config (occurs 1 time object instance & after powerOnReset).
void BusSM::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	//XXXX
}

//-----------------------------------------------------------------------
// Initalize the CPIn (may occur multiple times after power-on).
void BusSM::selfInit(Core::HWContext &hwc)
{
	//XXXX
}

// Reset from any condition.
void BusSM::selfReset(Core::HWContext &hwc)
{
	//XXXX
}

bool BusSM::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	//XXXX
	return false;
}

//--------------------------------------------------------------------------------------
void BusSM::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	//XXXX
}

void BusSM::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	//XXXX
}

void BusSM::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

void BusSM::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
