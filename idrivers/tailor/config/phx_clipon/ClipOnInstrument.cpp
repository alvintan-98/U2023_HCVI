/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ClipOnInstrument.h" // Assure can compile standalone
#include "tailor/config/infrastructure/TailorInstrument.h"
#include <boost/lexical_cast.hpp>

// Include ClipOn register definitions.
#define INSTALL_REGTABLE 1
#include "registers/PHX_CLIPON.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using namespace PHX_CLIPON;
using Tailor::ClipOnInstrument;

namespace {
    Tailor::TailorFactory<ClipOnInstrument> 
        myFac(Tailor::TailorInstrument::simClipOnId().getFullName().c_str());
    static const unsigned int i2cOffset(SEG1::COBT::I2C_CSR-SEG1::CPIN::I2C_CSR); // Needed for _calcFunc of I2C object

	const XDB::RegisterTable cobtRegs("ClipOn", PHX_CLIPON::SEG1::COBT::installRegTable);
}

//-----------------------------------------------------------------------------
ClipOnInstrument::ClipOnInstrument(const Core::InstrumentId &id, Tailor::TailorHwInterface &hwif):
    TailorInstrModule(id, hwif),
    _topHatItf(*this, getTailorHwInterface()), 
    _myFpga(getInstrInfo(), "ClipOn")
{
    getTailorHwInterface().registerLayeredInterface(_topHatItf);
    registerFpga(_myFpga);
    _myFpga.setLoadDelay(100000);
    _myFpga.setJTagDevice(*new Core::JTagDevice(hwif.getJTagPort(0), getName(), 1, Core::JTagDevice::getControl("XC6S")));

    static_cast<Phoenix::CpiRegBus&>(getTailorHwInterface().getRegisterBus().wrappedBus()).mergeRegTable(cobtRegs);
}

ClipOnInstrument::~ClipOnInstrument()
{
}

void ClipOnInstrument::finalizeConstruction()
{
    _topHatItf.finalizeConstruction();
}

void ClipOnInstrument::identifyUnisonIDrivers()
{
}

void ClipOnInstrument::instantiateDrivers()
{
}

const std::string &ClipOnInstrument::getInstallDir() const
{
	return myFac.findInstallDir();
}

const std::string &ClipOnInstrument::getFactoryName() const
{
	return myFac.name();
}

//-----------------------------------------------------------------------------
bool ClipOnInstrument::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
	  Core::Register &reg(hwc.getRegister());
	  using namespace SEG1::CPIN; // Set to Segment1 fpga rev info..
	  reg.setRegisterBus(getTailorHwInterface().getRegisterBus());
	  reg.write(FPGA_DIAG, 0xa382);  // Try to talk to fpga regs.
	  unsigned int hwr1 = reg.read(FPGA_REV);
	  unsigned int dbg1 = reg.read(FPGA_DIAG);
	  reg.write(FPGA_DIAG, 0xdb91);
	  unsigned int hwr2 = reg.read(FPGA_REV);
	  unsigned int dbg2 = reg.read(FPGA_DIAG);
	  alive = ((hwr1 == hwr2) &&
		   ((dbg1 & 0xffff) == 0xa382) &&
		   ((dbg2 & 0xffff) == 0xdb91));
	  alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

void ClipOnInstrument::configFinalize(Core::HWContext &hwc, ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	// Issue a reset on our external interface, Not the HW / Instrument itself.
	static_cast<Phoenix::CpiRegBus&>(getTailorHwInterface().getRegisterBus().wrappedBus()).resetExternalInterface(hwc.getRegister());

	if (isAlive(hwc)) {
	  // Issue a reset on our external interface, Not the HW / Instrument itself.
	  using namespace SEG1::CPIN; // Set to our segment Bus.
	  _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	  Core::Register &reg(hwc.getRegister());
	  reg.setRegisterBus(getTailorHwInterface().getRegisterBus());
	  unsigned int designRev(reg.read(FPGA_REV));
	  unsigned int   pureRev(designRev & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
	  setFpgaDesignRev(_myFpga, designRev, pureRev);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
	  _state = ConfigError;
}

void ClipOnInstrument::selfReset(Core::HWContext &hwc)
{
}

// Create the special Resource Groups for the instrument.
void ClipOnInstrument::createSpecialGroups()
{
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk;

	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	std::string tailorBase("Slot");
	std::string hwtypeName(getName());
	if (std::string::npos != hwtypeName.find("PHX_"))
		hwtypeName.erase(0, 4);
	tailorBase += boost::lexical_cast<std::string>(getSlotId()) + "." + hwtypeName + "_";
	tMsk = "0";
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
	rMgr.createResourceGroup(tailorBase+boost::lexical_cast<std::string>(1), tMsk);
	rMgr.growResourceGroup(hwtypeName, tMsk);
}
//-----------------------------------------------------------------------------

ClipOnInstrument::BowTieI2c::BowTieI2c(Cosmos::Mutex &mutex, int portId, const std::string &name, Core::RegisterBus &regBus):
  CpiI2c(mutex, portId, name, regBus)
{
}

unsigned int ClipOnInstrument::BowTieI2c::_calcFunc(unsigned int func)
{
  return (func+i2cOffset);
}

//-----------------------------------------------------------------------------
ClipOnInstrument::TopHatInterface::TopHatInterface(ClipOnInstrument &par, TailorHwInterface &parItf):
    _parent(par), _parentItf(parItf),
    _serialMutex((_parentItf.parentInstrInfo().getName()+"_Serial").c_str()),
    _spi0(_serialMutex, 0, "TopHat_Spi0", _parentItf.getRegisterBus(), SEG1::COBT::SPI_CSR), 
    _spi1(_serialMutex, 1, "TopHat_Spi1", _parentItf.getRegisterBus(), SEG1::COBT::SPI_CSR),
    _i2c(_serialMutex, 0, "TopHat_I2c", _parentItf.getRegisterBus())
{
}

ClipOnInstrument::TopHatInterface::~TopHatInterface()
{
}

void ClipOnInstrument::TopHatInterface::finalizeConstruction()
{
	Core::InstrumentBusSM &busSM(parentInstrInfo().getInstr().getBus());
	busSM.registerI2cBus(_i2c);

	// Register Spi port 0 and 1 for generic Debug access.
	busSM.registerSpiBusForDebugAccess(_spi0); 
    busSM.registerSpiBusForDebugAccess(_spi1);
}

const Core::InstrumentInfo &ClipOnInstrument::TopHatInterface::parentInstrInfo()
{
    return _parentItf.parentInstrInfo();
}

Core::RegisterBus &ClipOnInstrument::TopHatInterface::getRegisterBus()
{
    return _parentItf.getRegisterBus();
}

Core::I2C_Bus &ClipOnInstrument::TopHatInterface::getI2cBus(int idx)
{
    if (idx == 0) return _parentItf.getI2cBus(idx+1); // Prevent TopHat from getting the ClipOn ID-I2c
    return _i2c;
}

int ClipOnInstrument::TopHatInterface::numI2cBuses()  const
{
    return 2;
}

Core::SPI_Bus &ClipOnInstrument::TopHatInterface::getSpiBus(int idx) 
{
    if (idx == 1) return _spi1;
    return _spi0;
}

int ClipOnInstrument::TopHatInterface::numSpiBuses()  const
{
    return 2;
}

Core::JTagPort &ClipOnInstrument::TopHatInterface::getJTagPort(int idx)
{
  return _parentItf.getJTagPort(idx+1); // Prevent TopHat from getting the ClipOn JTAG
}

int ClipOnInstrument::TopHatInterface::numJTagPorts() const
{
    return 2;
}

Core::USB_Port &ClipOnInstrument::TopHatInterface::getUsbPort(int idx)
{
    return _parentItf.getUsbPort(idx);
}

int ClipOnInstrument::TopHatInterface::numUsbPorts() const
{
    return 1;
}

// If the TopHat uses the segbus from ClipOn, it must call this method in configFinalize first thing with enable == true.
void ClipOnInstrument::TopHatInterface::enableRegBusInterface(Core::HWContext &hwc, bool enable)
{
    using namespace SEG1::COBT;
    Core::Register &reg(hwc.getRegister());
    static_cast <Phoenix::CPInativeModule&> (parentInstrInfo().getInstr().getBus()).issueLocalReset(hwc);
    Cosmos::MicroSecDelay::wait(100000);
    reg.setRegisterBus(getRegisterBus());
    reg.write(RST, (enable ? RST_M_SEGBUS_EN : 0) | RST_M_SEGBUS_EN_WE); // SPR 162518. COBT 1.1.2+ disables segbus master by default, we must enable it on tophats that use the segbus.
    for (int i(100);i > 0;--i) {
      if ((reg.read(STATUS) & STATUS_DCM_SEGMSTR_LOCK) || hwc.isSimMode())
	break;
      Cosmos::MicroSecDelay::wait(100);
    }
}
//-----------------------------------------------------------------------------
