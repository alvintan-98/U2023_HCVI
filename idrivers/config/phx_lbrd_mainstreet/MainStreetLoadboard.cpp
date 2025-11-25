/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "MainStreetLoadboard.h"
#include "core/instrument_generic/i2c/I2cDeviceScanner.h"
#include "cosmos/cosmlib/numeric/EngValue.h"
#include "cosmos/cosmlib/time/CpuTickTime.h"
#include "cosmos/cosmlib/string_util/EnvAccess.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/FingerChickletModule.h"   // for FingerChickletModule


using namespace LTXC;
using Phoenix::MainStreetLbrd;
using Phoenix::MainStreetLbrdDmdx;
using Phoenix::MainStreetLbrdVtap5;
using CommonSys::LoadBoardFactory;
using CommonSys::FingerChickletModule;

const int lbrdStackPos(0);

//-----------------------------------------------------------------------------
namespace {
    LoadBoardFactory<MainStreetLbrdDmdx> MainStreetLbrdFac("LTXC_PHX_MAINSTREET");
    LoadBoardFactory<MainStreetLbrdVtap5> MainStreetLbrdVtap5Fac("LTXC_PHX_MAINSTREET_VTAP5");
  //    LoadBoardFactory<MainStreetLbrdVtap10> MainStreetLbrdVtap10Fac("LTXC_PHX_MAINSTREET_VTAP10");
    std::string                      MainStreetName("MAINSTREET");

    enum { NumSlotsDmdx = 20, NumSlotsVtap5 = 6, NumSlotsVtap10 = 11 };

	Cosmos::BitMask i2cResetCBit("40");

	enum {
		FNGR_PWR_GOOD    = 0x40,
		FNGR_PWR_DISABLE = 0xDF,
		FNGR_PWR_ENABLE  = 0xFF,
		POWERON_TIMEOUT  = 400000 
	};

	Core::InstrumentId   const _nullInstrId;

        int mainstreetDebug(0);
	void enable_debug() {
	  mainstreetDebug = Cosmos::EnvAccess::getInt("PHX_MAINSTREET_DEBUG", 0);
	}
        static const double adcLsb = Core::I2C_MAX1239Adc::getAdcLsb();
        static const int numAdcChans = 12;
        static const std::string unkStr("**Unknown**");
        double chanLsb[numAdcChans] = {
	  (4402*adcLsb)/402,    // 15V
	  (4402*adcLsb)/402,    // 15V Finger
	  (3000*adcLsb)/1000,   // 5V
	  (3000*adcLsb)/1000,   // 5V Relay
	  (3000*adcLsb)/1000,   // 5V Finger
	  (2000*adcLsb)/1000,   // 3.6V Finger
	  (2000*adcLsb)/1000,   // 3.3V
	  (9980*adcLsb)/4990,   // 3.3V ID
	  (2000*adcLsb)/1000,   // 3.3V Finger
	  (-4990*adcLsb)/1000,  // -5V
	  (-10000*adcLsb)/1000, // -15V
	  (-10000*adcLsb)/1000  // -15V Finger
	};
        std::string supplyName[numAdcChans] = {
	  "P15V", "P15VFinger", "P5V", "P5VRelay", "P5VFinger", "P3.6VFinger", "P3.3V", "P3.3VID", "P3.3VFinger",
	  "N5V", "N15V", "N15VFinger"
	};
}

//-----------------------------------------------------------------------------
MainStreetLbrd::MainStreetLbrd(const Core::InstrumentId &brdId, LoadBoard::HwInterface &hwIf):
    LoadBoard(brdId, hwIf, lbrdStackPos, /* eepromSize*/ 65536)
{
  enable_debug();
}

//-----------------------------------------------------------------------------
MainStreetLbrdDmdx::MainStreetLbrdDmdx(const Core::InstrumentId &brdId, LoadBoard::HwInterface &hwIf):
    MainStreetLbrd(brdId, hwIf), 
	_i2cExpd0(hwIf.i2cBus(), 0, Core::I2C_Bus::S400k, "Slot0,Slot1,Slot2,Slot3,Slot4,Slot5,Slot6,Slot7"),
	_i2cExpd1(hwIf.i2cBus(), 1, Core::I2C_Bus::S400k, "Slot8,Slot9,Slot10,Slot11,Slot12,Slot13,Slot14,Slot15"),
	_i2cExpd2(hwIf.i2cBus(), 2, Core::I2C_Bus::S400k, "Slot16,Slot17,Slot18,Slot19,Sp1,Sp2,PwrMon,Sp3"),
	_pwrGpio(hwIf.i2cBus(), 0x48, Core::I2C_Bus::S400k)
{
	_i2cExpd0.gang(_i2cExpd1);
	_i2cExpd0.gang(_i2cExpd2);
	for(int i(0); i<8; ++i) _myBus.registerI2cBus(_i2cExpd0.getBus(i));
	for(int i(0); i<8; ++i) _myBus.registerI2cBus(_i2cExpd1.getBus(i));
	for(int i(0); i<4; ++i) _myBus.registerI2cBus(_i2cExpd2.getBus(i));
	_myBus.registerI2cBus(_i2cExpd2.getBus(6));
	_myBus.finalizeConstruction(hwIf);

}

MainStreetLbrd::~MainStreetLbrd()
{
	// Null out the instr name resource, it is now Null.
	Core::ResourceManager::Reference().createResourceGroup(getId().partName(), Cosmos::BitMask::emptyMask());

	const InstrModList &mods(getModules());
    for(int i(0); i < mods.size(); ++i)
		delete mods[i];
}

int MainStreetLbrdDmdx::NumSlots() const
{
        return NumSlotsDmdx;
}

const std::string &MainStreetLbrd::getName() const
{
	return MainStreetName;
}

const std::string &MainStreetLbrd::getInstallDir() const
{
    return MainStreetLbrdFac.findInstallDir();
}

const std::string &MainStreetLbrd::getFactoryName() const
{
    return MainStreetLbrdFac.name();
}

void MainStreetLbrd::identifyUnisonIDrivers()
{
}

Core::I2C_Bus &MainStreetLbrdDmdx::_getI2cBus(int slot)
{
	if (slot < 8)  return _i2cExpd0.getBus(slot);
	if (slot < 16) return _i2cExpd1.getBus(slot-8);
	if (slot < 20) return _i2cExpd2.getBus(slot-16);
	return _i2cExpd2.getBus(6);
}

//-----------------------------------------------------------------------------
// Resets and re-enables the power if power was off, or forceReset is set.
// Returns the value of Mainstreet schematic signal FNGR_PWR_GOOD
// 
bool MainStreetLbrd::applyPowerAndReset(Core::HWContext &hwc, bool forceReset)
{
    if (hwc.isSimMode()) return false;
    const int pwrMask(LoadBoard::VP5p0 | LoadBoard::VP15p0 | LoadBoard::VN15p0);

    // Algorithm looks at previous state of SDU power, Mainstreet FNGR_PWR_GOOD.
    //
    // * Returns early if both SDU Power and FNGR_PWR are both initially OK,
    // * Turn on SDU Power.
    // * If SDU Power was previously on, but either (FNGR_PWR was off, or forceReset)
    //	 reset the Mainstreet power monitor, by toggling FNGR_PWR_DISABLE/FNGR_PWR_ENABLE.
    // * loop with timeout waiting for both SDU Power and FNGR_PWR_GOOD.
    // 
    Cosmos::CpuTickTime chkStart;
    // Turn on the power (if it was off).  Nochange if already on.
    // Unconditionally resets the SDU's electronic circuit breaker.
    bool powerChanged	 = getHwInterface().lbrdPowerEnable(hwc, pwrMask);

    // Unconditionally trigger a CBit pulse on the I2C Mux Tree to assure we have I2C access 
    //	otherwise we are trying to talk to dead-space since nothing on the Mainstreet can communicate.
    getHwInterface().cBitControl(hwc, i2cResetCBit, i2cResetCBit);	// Toggle i2cReset on.
    hwc.usDelay().wait(hwc.getRegister().getTag(500).get()); // Pulse On for 500us.
    getHwInterface().cBitControl(hwc, i2cResetCBit, Cosmos::BitMask::emptyMask()); // Then turn Off.
    hwc.usDelay().wait(hwc.getRegister().getTag(200).get()); // Wait 200us (2 - 10bit words @ 100k bits).
    //------------------------------------------------------
    bool fngr_pwr_good(!powerChanged && (powerGPIO().getGpio(hwc) & FNGR_PWR_GOOD) && !forceReset);
    if (fngr_pwr_good) 
        return true;

    //------------------------------------------------------
    // Wait for SDU power before looking for anything on the Mainstreet.
    Cosmos::CpuTickTime startSDU;
    if (powerChanged) 
        hwc.usDelay().wait(hwc.getRegister().getTag(10000).get()); // 10ms
    int checks(1);
    Cosmos::MicroSecDelay SDU_timer(POWERON_TIMEOUT);
    while (!getHwInterface().lbrdPowerCheck(hwc, pwrMask) && !SDU_timer.isDone()) {
        checks++;
        hwc.usDelay().wait(hwc.getRegister().getTag(10000).get()); // 10ms
    }
    Cosmos::CpuTickTime stopSDU;
    if (!getHwInterface().lbrdPowerCheck(hwc, pwrMask)) {
        std::cout<<getIndexName()<<":"<<getName()<<" SDU powerOn time out, checked " << checks << " times"
                 << " in " << (int)(1000 * Cosmos::SecondsValue(stopSDU.time(startSDU))) << " mSec" << std::endl;
        return false;
    }

    // SDU power is on now.	 
    // Unconditionally trigger a CBit pulse on the I2C Mux Tree to assure we have I2C access 
    //	otherwise we are trying to talk to dead-space since nothing on the Mainstreet can communicate.
    getHwInterface().cBitControl(hwc, i2cResetCBit, i2cResetCBit);	// Toggle i2cReset on.
    hwc.usDelay().wait(hwc.getRegister().getTag(500).get()); // Pulse On for 500us.
    getHwInterface().cBitControl(hwc, i2cResetCBit, Cosmos::BitMask::emptyMask()); // Then turn Off.
    hwc.usDelay().wait(hwc.getRegister().getTag(200).get()); // Wait 200us (2 - 10bit words @ 100k bits).
    
    int trys(0); // Verify we have access to the powerGPIO device.
    while(!powerGPIO().isAvailable(hwc) && ++trys < 4) { // Re-pulse the i2c reset lines with a longer delay.
        getHwInterface().cBitControl(hwc, i2cResetCBit, i2cResetCBit);	// Toggle i2cReset on.
        hwc.usDelay().wait(hwc.getRegister().getTag(2000).get()); // Pulse On for 2ms.
        getHwInterface().cBitControl(hwc, i2cResetCBit, Cosmos::BitMask::emptyMask()); // Then turn Off.
        hwc.usDelay().wait(hwc.getRegister().getTag(500).get()); // Wait 500us
    }
    Cosmos::CpuTickTime stopI2c;
    if (!powerGPIO().isAvailable(hwc)) {
        std::cout<<getIndexName()<<":"<<getName()<<" Mainstreet I2C-GPIO power control not available.  Tried " 
                 << trys << " times in " << Cosmos::SecondsValue(stopI2c.time(stopSDU))<<std::endl;
        return false;
    }

    //------------------------------------------------------
    // SDUPower and GPIO access is OK. Trigger FingerBoard powerOn
    Cosmos::CpuTickTime startFNGR;
    trys = 0;
    fngr_pwr_good = (powerGPIO().getGpio(hwc) & FNGR_PWR_GOOD);
    while(!fngr_pwr_good && ++trys < 4) {
        if (!powerChanged // SDU PowerCycle auto-triggers Fngr power enable.
            || trys > 1) {  // But on following trys reset the Mainstreet power controller
            powerGPIO().setGpio(hwc, FNGR_PWR_DISABLE); 
            hwc.usDelay().wait(hwc.getRegister().getTag(2000).get()); // 2ms
            powerGPIO().setGpio(hwc, FNGR_PWR_ENABLE);
        }
        Cosmos::MicroSecDelay FNGR_timer(POWERON_TIMEOUT);
        while(!fngr_pwr_good && !FNGR_timer.isDone()) {
            hwc.usDelay().wait(hwc.getRegister().getTag(5000).get()); // 5ms
            fngr_pwr_good = (powerGPIO().getGpio(hwc) & FNGR_PWR_GOOD);
        }
    }
    Cosmos::CpuTickTime stopFNGR;
    fngr_pwr_good = (powerGPIO().getGpio(hwc) & FNGR_PWR_GOOD); // Re-read after loop check.
    if (!fngr_pwr_good)
        std::cout<<getIndexName()<<":"<<getName()<<" Timeout waiting for FNGR_PWR_GOOD, checked tried " 
                 << trys << " times in " << Cosmos::SecondsValue(stopFNGR.time(startFNGR)) 
                 <<" powerGPIO="<<powerGPIO().isAvailable(hwc)
                 <<" SduPower="<<getHwInterface().lbrdPowerCheck(hwc, pwrMask)
                 << std::endl;
    
    return fngr_pwr_good;
}

//-----------------------------------------------------------------------------
void MainStreetLbrd::hwProbe(Core::HWContext &hwc) 
{
	const Instrument::InstrModList &mList(getModules());
	std::set<std::string> knownNames; // Make set of known modules.
	for(int i(0); i < mList.size(); ++i) 
		knownNames.insert(mList[i]->getName());

	applyPowerAndReset(hwc, true);

	if (hwc.isSimMode()) return;

	for(int i(0); i < NumSlots(); ++i) {
		Core::I2C_Bus &i2c(_getI2cBus(i));

		Cosmos::BitMask scanIds("0xb0, 0xb2");
		Cosmos::BitMask availIds;
		Core::I2C_DeviceScanner(i2c).scan(hwc, scanIds, availIds);

		for(Cosmos::BitMask::iterator itr(availIds.begin()); !itr.atEnd(); ++itr) {
			int devId(*itr);
			std::string modName(((devId&2)?"Chicklet":"Finger")+i2c.name());
			if (!knownNames.count(modName)) {
				// Make a temporary FCId-only object to recognize the eeprom format
				FingerChickletModule idMod(*this, modName, i2c, devId);
				doConfigFinal(idMod, hwc, Update); // Read the eeprom
				const Core::InstrumentId &modId(idMod.getId()); // for debug
				const std::string &typeName(modId.getFullName()); // for debug

				Core::InstrumentModule *mod(0);

				CommonSys::FingerChickletFactoryItf *factory(NULL);
				factory = FingerChickletModule::findFingerChickletFactory(modId);
				if (factory) {
					mod = factory->create(*this,  // parent loadboard
						modName, i2c, devId);
				}
				else {
					if (mainstreetDebug) {
					std::cout
						<< "MainStreetLbrd: constructing " << '"' << typeName << '"' << " module"
						<< " for " << modName << std::endl;
					}
					mod = (new FingerChickletModule(*this, modName, i2c, devId));
				}
				doConfigFinal(*mod, hwc, Update); // re-reads the IdEeprom

				registerModule(*mod); // add it to mainstreet's module list
			}
		}
    }
}

void MainStreetLbrd::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode mode)
{
	LoadBoard::configFinalize(hwc, mode);

	Core::ResourceManager::Reference().createResourceGroup(getId().partName(), getInstrInfo().getRsrcId().getMask());
}

void MainStreetLbrd::initialize (Core::HWContext &hwc) 
{
	Phoenix::LoadBoard::initialize(hwc);

	// Must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

void MainStreetLbrd::fullReset(Core::HWContext &hwc) 
{
	// Must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

void MainStreetLbrd::selfReset(Core::HWContext &hwc) 
{
	applyPowerAndReset(hwc, true);
}

//-----------------------------------------------------------------------------
MainStreetLbrdVtap5::MainStreetLbrdVtap5(const Core::InstrumentId &brdId, LoadBoard::HwInterface &hwIf):
    MainStreetLbrd(brdId, hwIf), 
    _i2cExpd0(hwIf.i2cBus(), 0, Core::I2C_Bus::S400k, "Slot1,Slot2,Slot3,Slot4,Slot5,Slot0"),
    _pwrGpio(hwIf.i2cBus(), 0x48, Core::I2C_Bus::S400k),
    _i2cAdc(_i2cExpd0.getBus(7), Core::I2C_MAX1239Adc::MAX1239, numAdcChans, chanLsb)
{
	for(int i(0); i<=5; ++i) _myBus.registerI2cBus(_i2cExpd0.getBus(i));
	_myBus.finalizeConstruction(hwIf);
}

int MainStreetLbrdVtap5::NumSlots() const
{
        return NumSlotsVtap5;
}


Core::I2C_Bus &MainStreetLbrdVtap5::_getI2cBus(int slot)
{
	if (slot <= 5)  return _i2cExpd0.getBus(slot);
	return _i2cExpd0.getBus(7);
}

//-----------------------------------------------------------------------------
// Resets and re-enables the power if power was off, or forceReset is set.
// Returns the value of Mainstreet schematic signal FNGR_PWR_GOOD
// 
bool MainStreetLbrdVtap5::applyPowerAndReset(Core::HWContext &hwc, bool forceReset)
{
	if (hwc.isSimMode()) return false;
    bool pwrOk(MainStreetLbrd::applyPowerAndReset(hwc, forceReset));

    if (_i2cAdc.isAvailable(hwc)) {
        _i2cAdc.initOS(hwc); // Setup the ADC the way we need it
        if (mainstreetDebug) {
            for (int j(0);j < numAdcChans;j++)
                std::cout<<getIndexName()<<":"<<getName()<<" Mainstreet chan " 
                         << getSupplyName(j) << ", ADC = " << _i2cAdc.readAdc(hwc, j) << std::endl;
        }
    }
    else if (pwrOk)  // Other messages already displayed if power in NOT ok.
        std::cout<<getIndexName()<<":"<<getName()<<" Mainstreet ADC is not available." << std::endl; 

    return pwrOk;
}

double MainStreetLbrdVtap5::readSupply(Core::HWContext &hwc, int chan)
{
  return _i2cAdc.readAdc(hwc, chan);
}

const std::string &MainStreetLbrdVtap5::getSupplyName(int chan) const
{
  if (chan < 0 || chan >= numAdcChans)
    return unkStr;
  return supplyName[chan];
}

//-----------------------------------------------------------------------------
