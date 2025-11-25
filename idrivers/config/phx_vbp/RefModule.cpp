/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RefModule.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"

#include <iomanip>

using namespace LTXC;
using namespace PHX_VTAP;
using namespace Phoenix;
using Phoenix::RefModule;

namespace {
  const Core::InstrumentId dfltId("LTXC","PHX_VTREF","00.AA","974-1676");
	std::string nullStr;
}

//--------------------------------------------------------------------------
RefInstr::RefInstr(const Core::InstrumentId &refId, Core::RegisterBus &bus, Core::I2C_Bus &i2c, Core::JTagPort &jTag, const std::string &installDir):
        Instrument(refId), _myBus(_instrInfo, bus),
	_refEep(_instrInfo, "VTREF", i2c, 0, 8192), // Eeprom is 8k bytes.
	_refDiag (_refEep, "VTREFId-Scratch", ScratchStart, ScratchSize),
	_refId   (new Core::EepromSection(_refEep, "Id", IdStart, IdSize)),
	_refHist (new Core::EepromSection(_refEep, "History", HistoryStart, _refEep.getSize()-ScratchSize-IdSize)),
	_refMod(_instrInfo, bus, i2c, jTag),
	_installDir(installDir)
{
	registerCore(_myBus, _refId, _refHist, Core::Eeprom::getNullEeprom());
	registerModule(_refMod);
	registerEeprom(_refDiag);
	_refMod.finalizeConstruction();
}

RefInstr::~RefInstr()
{
}

//-----------------------------------------------------------------------
bool RefInstr::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
        return _refMod.checkAndClearStatus(estat);
}

const Core::InstrumentId &RefInstr::getDefaultId()
{
	return dfltId;
}

const std::string &RefInstr::getInstallDir() const
{
	return _installDir;
}

const std::string &RefInstr::getFactoryName() const 
{
	return dfltId.getSystemDriverName();
}

void RefInstr::hwProbe(Core::HWContext&)
{
}

void RefInstr::instantiateDrivers()
{
}

void RefInstr::initialize(Core::HWContext &hwc)
{
	// VTREF must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

void RefInstr::fullReset(Core::HWContext &hwc)
{
	// VTREF must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

void RefInstr::powerOnReset(Core::HWContext &hwc)
{
}

void RefInstr::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;
}

void RefInstr::selfInit(Core::HWContext &hwc)
{
	if (!isConfigured()) return; // Skip if not configured.
	selfReset(hwc);
}

void RefInstr::selfReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return; // Skip if not configured.

}

void RefInstr::fastReset(Core::HWContext&)
{
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RefInstr::BusModule::BusModule(Core::InstrumentInfo &iInfo, Core::RegisterBus &segBus):
        InstrumentBusSM(iInfo, "VTREFBusSM"), _eLink(iInfo), _segBus(segBus)
{
  registerRegBus(Core::RegisterBus::getNullBus()); // Just to get the expected one on index 2
  registerRegBus(Core::RegisterBus::getNullBus());
  registerRegBus(segBus);
}

RefInstr::BusModule::~BusModule()
{
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RefModule::RefModule(const Core::InstrumentInfo &iInfo, Core::RegisterBus &bus, Core::I2C_Bus &i2c, Core::JTagPort &jTag):
        InstrumentModule(iInfo, "VTMC_REF"), _myFpga(iInfo, getName()), _myBus(bus),
        _serialBusMutex(__FILE__),
        _i2cBus(_serialBusMutex, 0, "VTRefPwrSeq", _myBus, SEG2::VTREF::I2C_CSR),
        _spiBus(_serialBusMutex, 0, "VTRefCalSpi", _myBus),
        _dataFlash(iInfo, "DataFlash", _spiBus,    0x800000, 256, 32),
        _hotTemp(0, "Hot Outlet", i2c, 0)
{ 
        iInfo.getInstr().registerEeprom
	        (*new CpiFlash(iInfo, CpiFlash::CalData, _dataFlash));
	registerFpga(_myFpga); // Register our Fpga to our module.
	_myFpga.setJTagDevice(*new Core::JTagDevice(jTag, getName(), 1, Core::JTagDevice::getControl("XC6S")));
}

RefModule::~RefModule()
{
}

void RefModule::finalizeConstruction()
{
	getInstrInfo().getInstr().getBus().registerI2cBus(_i2cBus);
}

//-----------------------------------------------------------------------
void RefModule::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),2));
	using namespace Core::TestSupport;
	using namespace SEG2; // VTREF in on Seg2 bus.
	rset.insert(RegisterObj(getInstrTypeInfo(), "VTREF", 0xfffffff0, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(VTREF::FPGA_DIAG), 0, sItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "VTREF", 0xffffffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(VTREF::TH_SPI_RD),
							&_myBus.getRegisterTable().getReg(VTREF::I2C_RD), sItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "VTREF", 0xffffffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(VTREF::I2C_RD),
							&_myBus.getRegisterTable().getReg(VTREF::TH_SPI_RD), sItr));
}

void RefModule::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	using namespace Core::TestSupport;
	using namespace SEG2; // VTREF in on Seg2 bus.
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	RegisterObj lfsrDat(getInstrTypeInfo(), "VTREF", VTREF::SPI_LFSR_SEED, RegisterObj::MemoryPort,
			    _myBus.getRegisterTable().getReg(VTREF::SPI_LFSR), 0, mItr);
	RegisterObj lfsrCsr(getInstrTypeInfo(), "VTREF", 0, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
			    _myBus.getRegisterTable().getReg(VTREF::SPI_RSRC_MSK_P), 0, mItr);
	HydControlReg lfsrHyd(new Phoenix::TestSupport::CpiLfsrHydCtrlReg(lfsrDat, lfsrCsr, VTREF::SPI_RSRC_MSK_P_SBUS_LFSR_ERR));
	hset.insert(TestHydrant("VTREF_LFSR", lfsrDat, lfsrHyd));
}

//--------------------------------------------------------------------------
bool RefModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  //  return true;
	bool alive(false);
	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		using namespace SEG2; // Set to Segment2 access.
		reg.setRegisterBus(_myBus);
		reg.write(VTREF::FPGA_DIAG, 0x1523);	// Try to talk to EVS fpga regs.
		unsigned int hwr1 = reg.read(VTREF::FPGA_REV);
		unsigned int dbg1 = reg.read(VTREF::FPGA_DIAG);
		reg.write(VTREF::FPGA_DIAG, 0xace7);
		unsigned int hwr2 = reg.read(VTREF::FPGA_REV);
		unsigned int dbg2 = reg.read(VTREF::FPGA_DIAG);
		alive = ((hwr1 == hwr2) && 
				 ((dbg1 & 0xffff) == 0x1523) &&
				 ((dbg2 & 0xffff) == 0xace7));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

// Finalize the config (occurs 1 time object instance).
void RefModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	using namespace SEG2; // Set to our segment Bus.
	if (_state != Configured) return; // Do no redo other than first time.

	// Issue a reset on our external interface, Not the HW / Instrument itself.
	static_cast<CpiRegBus&>(_myBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		unsigned int designRev(reg.read(VTREF::FPGA_REV));
		unsigned int   pureRev(designRev & (VTREF::FPGA_REV_MAJOR | VTREF::FPGA_REV_MINOR));
		setFpgaDesignRev(_myFpga, designRev, pureRev);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//-----------------------------------------------------------------------
bool RefModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	return false;
}

double RefModule::getTemp(Core::HWContext &hwc, bool hot) const
{
	if (hot) return _hotTemp.readTemp(hwc);
	return -1.0;
}

//--------------------------------------------------------------------------
RefModule::RefSpi::RefSpi(Cosmos::Mutex &mu, int pId, const std::string &name, Core::RegisterBus &bus):
  CpiSpi(mu, pId, name, bus, SEG2::VTREF::TH_SPI_CSR, false)
{
}

RefModule::RefSpi::~RefSpi()
{
}

unsigned int RefModule::RefSpi::_calcSpeed(int speed)
{
	int rval(2); // Default to 12.50MHz
	if      (speed > 24) {
	  rval = 3;	// Select 25.00MHz
	}
	return rval;
}

void RefModule::RefSpi::read(Core::HWContext &hwc, unsigned char data[], int sz, bool carry)
{
	if (sz <= 0) return;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

	union {
		unsigned int  whole;
		unsigned char byte[4];
	} rdata;
	for(int idx(0); idx < sz; ) {
		int wz = sz - idx;
		union {
			unsigned int  whole;
			unsigned char byte[4];
		} rdata;
		if (wz > 3)
			wz   = 3;			// Limit to 3 bytes at a time.

		reg.write(_calcFunc(SEG1::VTMC::SPI_WR), SEG1::VTMC::SPI_WR_CS | SEG1::VTMC::SPI_WR_RD_RST | (wz << SEG1::VTMC::SPI_WR_SHFT_CNT_OFFSET));
		rdata.whole = reg.read(_calcFunc(SEG1::VTMC::SPI_RD));
		for(int i(0); i < wz; ++idx, ++i)
			data[idx] = rdata.byte[i];
	}

	if (!carry)
		reg.write(_calcFunc(SEG1::VTMC::SPI_WR), 0); // Done, disable CS.
}
