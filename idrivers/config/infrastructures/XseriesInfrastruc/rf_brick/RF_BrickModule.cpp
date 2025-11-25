/*************************************************************************\
* (c) Copyright 2011-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "RF_BrickModule.h" // Assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "RF_ModuleSupportBoard.h"

#include "registers/RF32Brick.h" // For generic module registers.

using namespace LTXC;
using Xseries::RF_BrickModule;
using Xseries::RF_BrickModuleV2;
using Xseries::RF_Cpld_UFM;
using Xseries::RF_64K_UFM;

namespace {
    std::string verifyName(const std::string &name, int modId) {
        if (!name.empty()) return name;
        return "Mod"+std::to_string(modId);
    }
}

//--------------------------------------------------------------------------
RF_BrickModule::RF_BrickModule(const Core::InstrumentInfo &iInfo, const RF_BrickModule::NameSimId &nameId, 
                               int modNum, Cosmos::Mutex &i2cMu, Core::RegisterBus &bus):
	InstrumentModule(iInfo, verifyName(nameId.modName, (modNum&0x7))),
    _msbBus(bus),
    _i2c(i2cMu, 0x10+modNum, verifyName(nameId.i2cName, (modNum&0x7)), _msbBus), // I2c bus for Module ID, let modNum adjust offset.
    _cpld(iInfo, getName()+"_CPLD"),
	_eep(iInfo, "Id", _i2c, 0, 2048), // Eeprom is 2k size
	_modId(nameId.simId), // default eeprom Id for simulation
	_idTranslator( new Core::EepromSection(_eep, "Id", 0, 256), _modId),
    _modRegOffs(0x100+(0x20*(modNum&0x7))), _isPortMod(false), _isDistMod(false),
    _isRequired(nameId.modState & NameSimId::Required)
{ 
	_idTranslator.registerId(_modId); // eeprom reader
    if (nameId.modState != NameSimId::NotExpected) {
        registerFpga(_cpld); // Only register CPLD if we are an configured module.
        _state = Instanciated;
		if (Core::HWContext::getCurrentThreadHWContext().isSimMode()) {
			_isPortMod = (nameId.modState & NameSimId::PortMod);
			_isDistMod = (nameId.modState & NameSimId::DistMod);
		}
    }
    else _state = NonExistent; // Module not expected, start out as non-existent.
}

RF_BrickModule::~RF_BrickModule()
{
}

void RF_BrickModule::finalizeConstruction()
{
	getInstrInfo().getInstr().getBus().registerI2cBus(_i2c); // The module I2c always exists.
}

int RF_BrickModule::getModNum() const
{
    return (_modRegOffs & 0xff) / 0x20;
}

void RF_BrickModule::assignJtagDevice(Core::JTagDevice &dev)
{
    if (!_cpld.jTagDevice()) // Only assign if not already defined.
        _cpld.setJTagDevice(dev);
}

void RF_BrickModule::constructJtagChain(Core::JTagPort &chain, int devId)
{
    if (devId <= 0) devId = 1;
    if (!_cpld.jTagDevice()) // Only register if not already defined.
        _cpld.setJTagDevice(*new Core::JTagDevice(chain, getName(), devId, Core::JTagDevice::getControl("EP3C10")));
}

void RF_BrickModule::setState(RF_BrickModule::NameSimId::CfgFlags state)
{
    if (!(state & NameSimId::Required))
        _isRequired = false; // Used for manufacturing module test environment (brick 230/231)

    if (state & NameSimId::Reconfigurable)
        _state = Configured; // Mark as configured so hwProbe registers the module and eeprom.

    if (state & NameSimId::PortMod) _isPortMod = true;
    if (state & NameSimId::DistMod) _isDistMod = true;
}

void RF_BrickModule::hwProbe(Core::HWContext &hwc)
{
    if (!doesExist()) return;
    if (isConfigured() || _isRequired || (hwc.isSimMode() ? doesExist() : _eep.isAvailable(hwc))) {
        if (_state < Configured) _state = Configured; // Set our state to configured, we detected an eeprom or are required.
        getInstrInfo().getInstr().registerModule(*this); // And register ourself.
        getInstrInfo().getInstr().registerEeprom(*new Core::EepromSection(_eep, (getName()+"-Scratch"), 256, _eep.getSize()));
    } else _state = NonExistent; // Let Optional modules become non-existent so they do not show in config.
}

Core::Eeprom *RF_BrickModule::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return &_eep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

bool RF_BrickModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	alive = _eep.isAvailable(hwc);
	alive |= hwc.isSimMode();
	if (str) *str << getStateString(alive);
	return alive;
}

void RF_BrickModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.
	if (isAlive(hwc)) {
        using namespace PHX_RF32_BRICK::MOD_ONLY::RFM;
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_msbBus);
        reg.setOffs(_modRegOffs);

        int revVal(reg.read(REV_RESET)); // Register object handles multi-read as necessary.
        if (hwc.isSimMode()) revVal = _cpld.expectDesignRev();
		else { // Only set modtype from register on real hw.  Constructor takes care of sim setup
			_isPortMod = ((revVal & REV_RESET_MODTYPE) >> REV_RESET_MODTYPE_OFFSET) == 1;
			_isDistMod = !_isPortMod;
		}
        revVal &= REV_RESET_REV;
		setFpgaDesignRev(_cpld, revVal, revVal);
        
		_state = IsAlive;
		if (_idTranslator.updateInstrId(hwc) || hwc.isSimMode()) 
			return; // Id was recongnized.

        _state = ConfigError; // Bad Id is an error for a module
	}
	if (_isRequired)
        _state = ConfigError; // No Module is an error for a required module
}

const Cosmos::TokenCodeSet &RF_BrickModule::getMonitorIds() const
{
    std::cout<<"GotHere base RF_BrickMod:"<<getId()<<std::endl;
    return Cosmos::TokenCodeSet::emptySet();
}

double RF_BrickModule::readMonitor(Core::HWContext &hwc, const Cosmos::Token &tok)
{
    const Cosmos::TokenCode *tcode(getMonitorIds().find(tok));
    if (tcode) 
        return readMonitor(hwc, tcode->code());

    return -1e23;
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
RF_BrickModuleV2::RF_BrickModuleV2(RF_ModuleSupportBoardV2 &par, const RF_BrickModule::NameSimId &nameId, int modNum):
	RF_BrickModule(par.getInstrInfo(), nameId, modNum, par.hwMutex(), par.getRegBus()), 
    _parent(par), _cpldUFM(*this)
{ 
}

RF_BrickModuleV2::~RF_BrickModuleV2()
{
}

Core::Eeprom *RF_BrickModuleV2::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id")  return RF_BrickModule::findEeprom(name, 0);
	if (tok == "UFM") return &getFlashMem();
	if (nameList && name.empty()) *nameList = "Id,UFM";
	return 0; 
}

double RF_BrickModuleV2::readMonitor(Core::HWContext &hwc, int monId) const
{
  return getMsbBoard().getConfigHelper().readMonitor(hwc, getModNum(), monId);// return -1.0;
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
RF_Cpld_UFM::RF_Cpld_UFM(int size, RF_BrickModule &par):
    HwEeprom(par.getInstrInfo(), par.getName()+"_UFM", size), _parent(par)
{
}

RF_Cpld_UFM::RF_Cpld_UFM(RF_BrickModule &par):
    HwEeprom(par.getInstrInfo(), par.getName()+"_UFM", 1024), _parent(par)
{
}

RF_Cpld_UFM::~RF_Cpld_UFM()
{
}

bool RF_Cpld_UFM::_isReady(Core::Register &reg, enum waitState wstat)
{
    Cosmos::MicroSecDelay timeOut(10000); // wait upto 1ms for ready.
    int stepWait(50); // 50us per step wait.
    if (wstat == WaitClear) {
        timeOut = 550000; // 550ms for clear operation.
        stepWait = 10000; // Ping each 10ms.
    }
    bool isBusy(false);
    Cosmos::MicroSecDelay stepDly;
    using namespace PHX_RF32_BRICK::MOD_ONLY::RFM;
    if (!reg.isSimMode()) 
        while((isBusy = ((reg.read(UFM_SETUP) & UFM_SETUP_UFM_BUSY) != 0)) && !timeOut.isDone())
            stepDly.wait(stepWait);
    if (!isBusy) // Check busy one more time after timeout.
        isBusy = ((reg.read(UFM_SETUP) & UFM_SETUP_UFM_BUSY) != 0);

    if (wstat != DataAvail) 
        return !isBusy;

    timeOut = 3000; // wait upto 3ms, for data available.
    bool ready(false);
    while (!(ready = ((reg.read(UFM_SETUP) & UFM_SETUP_UFM_DV) != 0)) && (!timeOut.isDone()));
    if (!ready)
        ready = (reg.read(UFM_SETUP) & UFM_SETUP_UFM_DV) != 0; // One last read after timeout.

    return ready;
}

int RF_Cpld_UFM::eRead(Core::HWContext &hwc, int addr, unsigned char bdata[], int size)
{
    using namespace PHX_RF32_BRICK::MOD_ONLY::RFM;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_parent.getRegisterBus());
    reg.setOffs(_parent.getRegOffset()); // Point to our module.

    unsigned short *wdata((unsigned short*)bdata); // Convert to word address.
    addr /= 2;
    size /= 2; 

    // Lock access to this MSB board whilc accessing Flash device.
    Cosmos::Mutex::Lock lock(_parent.getMutex());

    reg.write(REV_RESET, REV_RESET_UFMCLK_WE | REV_RESET_UFMCLK); // Startup Flash clock.
    if (!reg.isSimMode()) reg.waitForTag(reg.getTag(100));

    int index(0);
    if (_isReady(reg))
        for(; index < size ; ++index, ++addr) {
            // issue command to read (with address)
            reg.write(UFM_SETUP, (UFM_SETUP_UFM_RD_REQ | UFM_SETUP_UFM_ADDR_WE | 
                                  ((addr << UFM_SETUP_UFM_ADDR_OFFSET) & UFM_SETUP_UFM_ADDR)));
            if (!_isReady(reg, DataAvail)) break;

            wdata[index] = reg.read(UFM_RDAT); // Read data.
        }
    if (!reg.isSimMode()) reg.waitForTag(reg.getTag(100));
    reg.write(REV_RESET, REV_RESET_UFMCLK_WE); // Done, Shutdown Flash clock.

    for(int fill(index); fill < size; ++fill) // Fill in unread data.
        wdata[fill] = 0xDEAD;

    return index*2;
}

int RF_Cpld_UFM::eWrite(Core::HWContext &hwc, int addr, const unsigned char bdata[], int size, bool,bool)
{
    using namespace PHX_RF32_BRICK::MOD_ONLY::RFM;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_parent.getRegisterBus());
    reg.setOffs(_parent.getRegOffset()); // Point to our module.

    const unsigned short *wdata((const unsigned short*)bdata); // Convert to word address.
    addr /= 2;
    size /= 2; 

    // Lock access to this MSB board whilc accessing Flash device.
    Cosmos::Mutex::Lock lock(_parent.getMutex());
    reg.write(REV_RESET, REV_RESET_UFMCLK_WE | REV_RESET_UFMCLK); // Startup Flash clock.
    if (!reg.isSimMode()) reg.waitForTag(reg.getTag(100));

    int index(0), chkDat(-1); 
    if (_isReady(reg))
        for(; index < size ; ++index, ++addr) {
            reg.write(UFM_WDAT, wdata[index]);  // Write data to holding register.

            // issue write command and address.
            reg.write(UFM_SETUP, (UFM_SETUP_UFM_WR_REQ | UFM_SETUP_UFM_ADDR_WE | 
                                  ((addr << UFM_SETUP_UFM_ADDR_OFFSET) & UFM_SETUP_UFM_ADDR)));
            if (!_isReady(reg, WaitWrite)) break;

            // issue command to read
            reg.write(UFM_SETUP, UFM_SETUP_UFM_RD_REQ);
            if (!_isReady(reg, DataAvail)) break;

            chkDat = reg.read(UFM_RDAT);
            if (!reg.isSimMode() &&
                (chkDat != wdata[index]))
                break; // Check error, exit loop and throw error.

            chkDat = -1; // Clear chkDat for next write.
        }
    if (!reg.isSimMode()) reg.waitForTag(reg.getTag(100));
    reg.write(REV_RESET, REV_RESET_UFMCLK_WE); // Done, Shutdown Flash clock.

    if (chkDat >= 0) {
        std::stringstream detail;
        detail<<getName()<<" wrote 0x"<<std::hex<<(wdata[index]&0xffff)<<" read 0x"<<chkDat<<std::dec;
        COSMOS_THROW(Cosmos::RuntimeError, "CPLD Flash write error", detail.str());
    }
    return index;
}

int RF_Cpld_UFM::clear(Core::HWContext &hwc, int addr, int size)
{
    using namespace PHX_RF32_BRICK::MOD_ONLY::RFM;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_parent.getRegisterBus());
    reg.setOffs(_parent.getRegOffset()); // Point to our module.

    addr /= 2; // Convert to word (16bit) address

    // Lock access to this MSB board whilc accessing Flash device.
    Cosmos::Mutex::Lock lock(_parent.getMutex());
    reg.write(REV_RESET, REV_RESET_UFMCLK_WE | REV_RESET_UFMCLK); // Startup Flash clock.
    if (!reg.isSimMode()) reg.waitForTag(reg.getTag(100));

    bool ok(false);
    if (_isReady(reg)) {
        // issue erase command and address.
        reg.write(UFM_SETUP, (UFM_SETUP_UFM_ER_REQ | UFM_SETUP_UFM_ADDR_WE | 
                              ((addr << UFM_SETUP_UFM_ADDR_OFFSET) & UFM_SETUP_UFM_ADDR)));
        ok = _isReady(reg, WaitClear);
    }
    if (!reg.isSimMode()) reg.waitForTag(reg.getTag(100));
    reg.write(REV_RESET, REV_RESET_UFMCLK_WE); // Done, Shutdown Flash clock.

    if (!ok) addr = 0;
    else {
        addr &= 0x100; // Clear operates on 256 word segments
        addr *= 2;     // Convert back to byte address for eeprom interface.
        addr += 511;   // Return last location cleared.
    }
    return addr;
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
namespace {
    enum {  // FIXME convert to actual reg defines when available.
        UFM_EXTA = 0x14, 
        UFM_EXTA_ADDR_WE = 0x40,
        UFM_EXTA_ADDR    = 0x3f,
        UFM_64K_SETUP_ADDR_WE = 0x400, 
        UFM_64K_SETUP_ADDR_ER = 0x200,
        UFM_ADDR_EXTA_SHIFT = 9
    };
}

RF_64K_UFM::RF_64K_UFM(Xseries::RF_BrickModule &par):
    RF_Cpld_UFM(0x10000, par)
{
}

RF_64K_UFM::~RF_64K_UFM()
{
}

int RF_64K_UFM::eRead(Core::HWContext &hwc, int addr, unsigned char bdata[], int size)
{
    using namespace PHX_RF32_BRICK::MOD_ONLY::RFM; // FIXME use propert default register space when available
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getParent().getRegisterBus());
    reg.setOffs(getParent().getRegOffset()); // Point to our module.

    unsigned short *wdata((unsigned short*)bdata); // Convert to word address.
    addr /= 2;
    size /= 2; 

    // Lock access to this MSB board whilc accessing Flash device.
    Cosmos::Mutex::Lock lock(getParent().getMutex());

    reg.write(REV_RESET, REV_RESET_UFMCLK_WE | REV_RESET_UFMCLK); // Startup Flash clock.
    if (!reg.isSimMode()) reg.waitForTag(reg.getTag(100));

    int index(0);
    if (_isReady(reg))
        for(; index < size ; ++index, ++addr) {
            // issue address and command to read.
            reg.write(UFM_EXTA, (UFM_EXTA_ADDR_WE | ((addr >> UFM_ADDR_EXTA_SHIFT) & UFM_EXTA_ADDR)));
            reg.write(UFM_SETUP, (UFM_SETUP_UFM_RD_REQ | UFM_64K_SETUP_ADDR_WE | 
                                  ((addr << UFM_SETUP_UFM_ADDR_OFFSET) & UFM_SETUP_UFM_ADDR)));
            if (!_isReady(reg, DataAvail)) break;

            wdata[index] = reg.read(UFM_RDAT); // Read data.
        }
    if (!reg.isSimMode()) reg.waitForTag(reg.getTag(100));
    reg.write(REV_RESET, REV_RESET_UFMCLK_WE); // Done, Shutdown Flash clock.

    for(int fill(index); fill < size; ++fill) // Fill in unread data.
        wdata[fill] = 0xDEAD;

    return index*2;
}

int RF_64K_UFM::eWrite(Core::HWContext &hwc, int addr, const unsigned char bdata[], int size, bool,bool)
{
    using namespace PHX_RF32_BRICK::MOD_ONLY::RFM; // FIXME use propert default register space when available
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getParent().getRegisterBus());
    reg.setOffs(getParent().getRegOffset()); // Point to our module.

    const unsigned short *wdata((const unsigned short*)bdata); // Convert to word address.
    addr /= 2;
    size /= 2; 

    // Lock access to this MSB board whilc accessing Flash device.
    Cosmos::Mutex::Lock lock(getParent().getMutex());
    reg.write(REV_RESET, REV_RESET_UFMCLK_WE | REV_RESET_UFMCLK); // Startup Flash clock.
    if (!reg.isSimMode()) reg.waitForTag(reg.getTag(100));

    int index(0), chkDat(-1); 
    if (_isReady(reg))
        for(; index < size ; ++index, ++addr) {
            reg.write(UFM_WDAT, wdata[index]);  // Write data to holding register.

            // issue address and write command.
            reg.write(UFM_EXTA, (UFM_EXTA_ADDR_WE | ((addr >> UFM_ADDR_EXTA_SHIFT) & UFM_EXTA_ADDR)));
            reg.write(UFM_SETUP, (UFM_SETUP_UFM_WR_REQ | UFM_64K_SETUP_ADDR_WE | 
                                  ((addr << UFM_SETUP_UFM_ADDR_OFFSET) & UFM_SETUP_UFM_ADDR)));
            if (!_isReady(reg, WaitWrite)) break;

            // issue command to read
            reg.write(UFM_SETUP, UFM_SETUP_UFM_RD_REQ);
            if (!_isReady(reg, DataAvail)) break;

            chkDat = reg.read(UFM_RDAT);
            if (!reg.isSimMode() &&
                (chkDat != wdata[index]))
                break; // Check error, exit loop and throw error.

            chkDat = -1; // Clear chkDat for next write.
        }
    if (!reg.isSimMode()) reg.waitForTag(reg.getTag(100));
    reg.write(REV_RESET, REV_RESET_UFMCLK_WE); // Done, Shutdown Flash clock.

    if (chkDat >= 0) {
        std::stringstream detail;
        detail<<getName()<<" wrote 0x"<<std::hex<<(wdata[index]&0xffff)<<" read 0x"<<chkDat<<std::dec;
        COSMOS_THROW(Cosmos::RuntimeError, "CPLD Flash write error", detail.str());
    }
    return index;
}

int RF_64K_UFM::clear(Core::HWContext &hwc, int addr, int size)
{
    using namespace PHX_RF32_BRICK::MOD_ONLY::RFM; // FIXME use propert default register space when available
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getParent().getRegisterBus());
    reg.setOffs(getParent().getRegOffset()); // Point to our module.

    bool sector2(addr >= getSize()/2); // Determine if Sector 1 or 2

    // Lock access to this MSB board while accessing Flash device.
    Cosmos::Mutex::Lock lock(getParent().getMutex());
    reg.write(REV_RESET, REV_RESET_UFMCLK_WE | REV_RESET_UFMCLK); // Startup Flash clock.
    if (!reg.isSimMode()) reg.waitForTag(reg.getTag(100));

    bool ok(false);
    if (_isReady(reg)) {
        // issue erase command and address, put upper bit of address into sector1/2 clear position.
        reg.write(UFM_SETUP, (UFM_SETUP_UFM_ER_REQ | UFM_64K_SETUP_ADDR_WE | 
                              (sector2 ? UFM_64K_SETUP_ADDR_ER : 0)));
        ok = _isReady(reg, WaitClear);
    }
    if (!reg.isSimMode()) reg.waitForTag(reg.getTag(100));
    reg.write(REV_RESET, REV_RESET_UFMCLK_WE); // Done, Shutdown Flash clock.

    if (!ok) addr = 0;
    else addr = (sector2 ? getSize() : getSize()/2) -1;
    return addr;
}

//------------------------------------------------------------------------------------------------
