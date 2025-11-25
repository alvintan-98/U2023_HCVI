/*************************************************************************\
* (c) Copyright 2010-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "SDU3Module.h" // Assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"

using namespace LTXC;
using namespace PHX_VTAP;
using Phoenix::SDU3Module;

//-----------------------------------------------------------------------------
SDU3Module::SDU3Module(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus):
    InstrumentModule(iInfo, "VTMC_SDU"),
    _myBus(rBus),
    _serialBusMutex(__FILE__),
    _i2cBus0(_serialBusMutex, 0, "LbrdId",  _myBus, SEG2::VTMC::I2C_CSR),
    _i2cBus1(_serialBusMutex, 1, "LbrdI2c", _myBus, SEG2::VTMC::I2C_CSR),
    _spiBus0(_serialBusMutex, 0, "LbrdSpi", _myBus)
{
	_lbrdInterface.setParent(*this);

	using namespace SEG2::VTMC;
	CpiRegBus &mir(static_cast<CpiRegBus&>(_myBus.wrappedBus()));
	_iStatusErr = mir.registerStatusItem("VTMC_SDU::ERROR", Core::HwStatus::Error, STATUS, 
					     (STATUS_LBPS_ADC_ERR | STATUS_SEGCLK_LOCK | STATUS_CLK100_LOCK),
					     (STATUS_SEGCLK_LOCK | STATUS_CLK100_LOCK), true);
	// Our busy / info bits are registered without save (accessable by "name" lookup when/where needed).
	_iStatusLbrdDetect = mir.registerStatusItem(SduCtl_Mirror::LBRD_DETECT, Core::HwStatus::Info, STATUS, STATUS_LBPRSNT, 0,true);
	_iStatusLbrdHvauth = mir.registerStatusItem(SduCtl_Mirror::LBRD_HVAUTH, Core::HwStatus::Info, STATUS, STATUS_HVATHZD, 0,true);
	_iStatusLbrdPwrOk = mir.registerStatusItem("LBRD:PWROK",  Core::HwStatus::Error, STATUS, STATUS_LBPS_GOOD,   0,true);
	_iStatusLbrdPwrEna = mir.registerStatusItem("LBRD:PWRENA", Core::HwStatus::Info,  STATUS, STATUS_PWR_EN_STAT, 0,true);
	_iStatusCalBusBsy = mir.registerStatusItem("CALBUS_BSY",  Core::HwStatus::Busy,  STATUS, STATUS_CAL_BUSY,    0,true);
}

SDU3Module::~SDU3Module()
{
}

void SDU3Module::finalizeConstruction()
{
	getInstrInfo().getInstr().getBus().registerI2cBus(_i2cBus0);
	getInstrInfo().getInstr().getBus().registerI2cBus(_i2cBus1);
}

void SDU3Module::setLbrdHandler(Core::Instrument &inst)
{
	_lbrdInterface.setHandler(inst);
}

//-----------------------------------------------------------------------------
Phoenix::LoadBoard::HwInterface &SDU3Module::getLbrdIf()
{
	return _lbrdInterface;
}

//-----------------------------------------------------------------------
void SDU3Module::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),2));
	using namespace Core::TestSupport;
	// CPIn inserts FPGA_DIAG automatically.
	rset.insert(RegisterObj(getInstrTypeInfo(), "VTMC_SDU", 0xffffffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(SEG2::VTMC::SPI_RD),
							&_myBus.getRegisterTable().getReg(SEG2::VTMC::I2C_RD), sItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "VTMC_SDU", 0xffffffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(SEG2::VTMC::I2C_RD),
							&_myBus.getRegisterTable().getReg(SEG2::VTMC::SPI_RD), sItr));
}

void SDU3Module::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	// CPIn provides Remote SegBus LFSR automatically.
}

bool SDU3Module::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		using namespace SEG2::VTMC; // Set to Segment2 fpga rev info..
		reg.setRegisterBus(_myBus);
		reg.write(FPGA_DIAG, 0xa382);  // Try to talk to SDU fpga regs.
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

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void SDU3Module::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	// Issue a reset on our external interface, Not the HW / Instrument itself.
	static_cast<CpiRegBus&>(_myBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Initalize the SDU (may occur multiple times after power-on).
void SDU3Module::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
}

// Reset from any condition.
void SDU3Module::selfReset(Core::HWContext &hwc)
{
	using namespace SEG2::VTMC; // Set to Segment1-SDU register space.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_myBus);
	// Clear all events: Set Hardwire lbrd eventA/B to segEvent0/0.
	reg.write(STATUS, STATUS_LBPS_ADC_ERR); // Reset adc errors that could have occured during config setup.

	reg.write(EVNTO_CSR, (EVNTO_CSR_SEL0_WE  | EVNTO_CSR_SEL1_WE  |
						  EVNTO_CSR_OE0_WE   | EVNTO_CSR_OE1_WE   | 
						  EVNTO_CSR_DIAG0_WE | EVNTO_CSR_DIAG1_WE | EVNTO_CSR_DIAG_EN_WE));
	reg.write(EVNTI_CSR, (EVNTI_CSR_SEL0_WE | EVNTI_CSR_SEL1_WE |
						  EVNTI_CSR_SEL2_WE | EVNTI_CSR_SEL3_WE | 
						  EVNTI_CSR_SEL4_WE | EVNTI_CSR_SEL5_WE | 
						  EVNTI_CSR_SEL6_WE | EVNTI_CSR_SEL7_WE));
	reg.write(LB_CSR, (LB_CSR_HVAUTHZD_WE | // Disable all diag overrides.
					   LB_CSR_BP_LB_PRESENT_OVR_WE | 
					   LB_CSR_DIAG_MODE_WE |
					   LB_CSR_LB_PRESENT_WE));
	reg.write(LBPS_CSR, (LBPS_CSR_PWR_EN_5V_WE | // Turn off all supplies.
			     LBPS_CSR_PWR_EN_15V_WE | LBPS_CSR_PWR_EN_M15V_WE));
	hwc.usDelay() |= reg.getTag(2000).get(); // post a 2ms wait after disabling power.

}

//-----------------------------------------------------------------------
bool SDU3Module::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	if (!_iStatusErr->isSet()) 
		return false; // Exit if no errs to process

	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	if (reg.isSimMode()) return false;

	using namespace SEG2::VTMC; // Set to Segment1-SDU register space.
	reg.setRegisterBus(_myBus);

	unsigned int sduStat(reg.read(STATUS)); // Read the raw status.

	// Process Sdu error status.
	std::stringstream detail;
	detail<<"SDUERR(0x"<<std::hex<<sduStat<<std::dec<<"):";
	if ((sduStat ^ (STATUS_SEGCLK_LOCK | STATUS_CLK100_LOCK))
		& (STATUS_SEGCLK_LOCK | STATUS_CLK100_LOCK)) {
		if (!(sduStat & STATUS_SEGCLK_LOCK)) detail<<" SEGCLK";
		if (!(sduStat & STATUS_CLK100_LOCK)) detail<<" CLK100";
		//XXXX Need to issue local reset to board.
	}
	if (sduStat & STATUS_LBPS_ADC_ERR) {
		detail<<" LBPS_ADC_ERR";
		reg.write(STATUS, STATUS_LBPS_ADC_ERR);
	}
	estat.insertError(getSlotId(), 0x40000010, detail.str());
	return true;
}


void SDU3Module::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

void SDU3Module::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
SDU3Module::LbrdSpi::LbrdSpi(Cosmos::Mutex &mu, int pId, const std::string &name, Core::RegisterBus &bus) :
  CpiSpi(mu, pId, name, bus, SEG2::VTMC::SPI_CSR, true)
{
}

SDU3Module::LbrdSpi::~LbrdSpi()
{
}

unsigned int SDU3Module::LbrdSpi::_calcSpeed(int speed)
{
	int rval(0); // Default to 3.125MHz, faster speeds not reliable
	_speed = 390625; // Save speed (in bytes/sec) for block operations
	if (speed <= 3125000) { // Speed
	  _speed = 195312; // Slowest possible speed, 1.5625MHz, 195.312KBytes/sec
	  rval |= SEG1::VTMC::SPI_CSR_HALF_SPEED;	// Select slowest speed
	}
	return rval;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
SDU3Module::LbrdIf::LbrdIf(): _parent(0)
{
}

SDU3Module::LbrdIf::~LbrdIf()
{
}

void SDU3Module::LbrdIf::setParent(SDU3Module &par)
{
	_parent = &par;
}

void SDU3Module::LbrdIf::setHandler(Core::Instrument &inst)
{
	_handler = &inst;
}

Core::Instrument &SDU3Module::LbrdIf::getHandler()
{
	if (_handler) return *_handler;
	COSMOS_THROW(Cosmos::RuntimeError,
				 "SDU::lbrdGetHandler Handler instrument not initialized.",
				 (_parent->getIndexName()+"::"+_parent->getName()));
}

bool SDU3Module::LbrdIf::isLbrdPresent(Core::HWContext &)
{
    return _parent->_iStatusLbrdDetect->isSet();
}

bool SDU3Module::LbrdIf::isHvAuthorized(Core::HWContext &)
{
    return _parent->_iStatusLbrdHvauth->isSet();
}

bool SDU3Module::LbrdIf::isLbrdPowerOk(Core::HWContext &)
{
    return _parent->_iStatusLbrdPwrOk->isSet();
}

bool SDU3Module::LbrdIf::isLbrdPowerEnable(Core::HWContext &)
{
    return _parent->_iStatusLbrdPwrEna->isSet();
}

bool SDU3Module::LbrdIf::isCalBusBusy(Core::HWContext &)
{
    return _parent->_iStatusCalBusBsy->isSet();
}

int SDU3Module::LbrdIf::lbrdPowerAvailable() const
{
	return (LoadBoard::VP5p0 | LoadBoard::VP15p0 | LoadBoard::VN15p0);
}

bool SDU3Module::LbrdIf::lbrdPowerEnable(Core::HWContext &hwc, int pwrMask)
{
	int nonavail(pwrMask & ~lbrdPowerAvailable());
	if (nonavail) 
		COSMOS_THROW(Cosmos::RuntimeError,
					 "SDU::lbrdPowerEnable Non supported voltage requested",
					 (_parent->getIndexName()+"::"+_parent->getName()));

	using namespace SEG2::VTMC; // Set to Segment2-SDU register space.
	int onMsk(0); // Always need PwrEna.
	if (pwrMask & LoadBoard::VP5p0)  onMsk |= LBPS_CSR_PWR_EN_5V_WE   | LBPS_CSR_PWR_EN_5V;
	if (pwrMask & LoadBoard::VP15p0) onMsk |= LBPS_CSR_PWR_EN_15V_WE  | LBPS_CSR_PWR_EN_15V;
	if (pwrMask & LoadBoard::VN15p0) onMsk |= LBPS_CSR_PWR_EN_M15V_WE | LBPS_CSR_PWR_EN_M15V;
	
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);

	bool changed(false);
	int onReq(onMsk & (LBPS_CSR_PWR_EN_5V  | LBPS_CSR_PWR_EN_15V | LBPS_CSR_PWR_EN_M15V));
	int pstat(reg.read(LBPS_CSR));
	if (((pstat ^ onReq) & onReq)) {
		reg.write(LBPS_CSR,	onMsk);		// Need to turn something on.
		changed = true;
	}
    if (!_parent->_iStatusLbrdPwrEna->isSet()) { // Need to trigger power on.
		reg.write(LB_CSR, (LB_CSR_PS_EN | LB_CSR_PS_EN_WE));
		changed = true;
	}
	Cosmos::MicroSecDelay::wait(reg.getTag(0).get());
	Cosmos::MicroSecDelay::wait(50000);  // Wait 50ms sec for supplies to powerup.

	return changed;
}

bool SDU3Module::LbrdIf::lbrdPowerCheck(Core::HWContext &hwc, int pwrMask)
{
	int nonavail(pwrMask & ~lbrdPowerAvailable());
	if (nonavail) 
		COSMOS_THROW(Cosmos::RuntimeError, "SDU::lbrdPowerCheck Non supported voltage requested",
					 "");
    if (!_parent->_iStatusLbrdPwrOk->isSet() || 
		!_parent->_iStatusLbrdPwrEna->isSet()) return false; // Cannot be ok if global is bad.

	using namespace SEG2::VTMC; // Set to Segment1-SDU register space.
	int chkMsk(0);
	if (pwrMask & LoadBoard::VP5p0)  chkMsk |= LBPS_CSR_PWR_STAT_5V;
	if (pwrMask & LoadBoard::VP15p0) chkMsk |= LBPS_CSR_PWR_STAT_15V;
	if (pwrMask & LoadBoard::VN15p0) chkMsk |= LBPS_CSR_PWR_STAT_M15V;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	int pstat(reg.read(LBPS_CSR));
	return (((pstat ^ chkMsk) & chkMsk) == 0);
}

//----------------------------------------------------------------------------------
namespace {
	const Cosmos::BitMask _wrCB0("  0-15");
	const Cosmos::BitMask _wrCB1(" 16-31");
	const Cosmos::BitMask _rdCB0(" 0-31");

	void programCBits(Core::Register &reg, unsigned int func, const Cosmos::BitMask &ctl,
					  const Cosmos::BitMask &mask, const Cosmos::BitMask &data) {
		unsigned int rmsk(mask.extract(ctl.first()));
		unsigned int rdat(data.extract(ctl.first()));
		rmsk &= 0xffff;
		rdat &= 0xffff;
		rmsk <<= 16;
		reg.write(func, (rmsk | rdat));
	}

	void readCBits(Core::Register &reg, unsigned int func, const Cosmos::BitMask &ctl,
				   const Cosmos::BitMask &mask, Cosmos::BitMask &data) {
		unsigned int rmsk(mask.extract(ctl.first()));
		unsigned int rdat(reg.read(func));
		rdat &= rmsk;
		data.insert(ctl.first(), rdat);
	}
}

void SDU3Module::LbrdIf::cBitControl(Core::HWContext &hwc, const Cosmos::BitMask &msk, const Cosmos::BitMask &data)
{
	if (msk.empty()) return;	// Nothing to do.
	using namespace SEG2::VTMC; // Set to Segment1-SDU register space.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	if (msk.hasIntersect(_wrCB0)) programCBits(reg, CBIT000_OUT, _wrCB0, msk, data);
	if (msk.hasIntersect(_wrCB1)) programCBits(reg, CBIT016_OUT, _wrCB1, msk, data);
}

void SDU3Module::LbrdIf::cBitStatus(Core::HWContext &hwc, const Cosmos::BitMask &msk, Cosmos::BitMask &data)
{
	data = 0; // Clear without memory release.
	if (msk.empty()) return;	// Nothing to do.
	using namespace SEG2::VTMC; // Set to Segment1-SDU register space.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	if (msk.hasIntersect(_rdCB0)) readCBits(reg, CBIT000_IN, _rdCB0, msk, data);
}

//----------------------------------------------------------------------------------
bool SDU3Module::LbrdIf::isDutSiteEnableOn(Core::HWContext &hwc)
{
	using namespace SEG2::VTMC; // Set to Segment1-SDU register space.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	int lbstat(reg.read(LB_CSR));
	return ((lbstat & LB_CSR_BP_LB_PRESENT_RB) != 0);
}

SDU3Module::LbrdIf::DutSiteForce SDU3Module::LbrdIf::setDutSiteEnable(Core::HWContext &hwc, SDU3Module::LbrdIf::DutSiteForce mode)
{
	using namespace SEG2::VTMC; // Set to Segment1-SDU register space.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);

	int lbstat(reg.read(LB_CSR));
    int rval = 0;
    switch (mode) {
    case DutSiteQuery: break; // Read status only.
    case DutSiteForceON:  rval = LB_CSR_BP_LB_PRESENT_OVR; // Force mode.
    case DutSiteForceOFF:
        reg.write(LB_CSR, (LB_CSR_DIAG_MODE_WE    | LB_CSR_DIAG_MODE | // Enter diag mode.
                           LB_CSR_BP_LB_PRESENT_OVR_WE | rval));
        break;
    default: // Clear diag mode, let dut site go to default value.
        reg.write(LB_CSR,  LB_CSR_DIAG_MODE_WE | LB_CSR_BP_LB_PRESENT_OVR_WE);
        break;
    }
    if ((lbstat & LB_CSR_DIAG_MODE)    == 0) return DutSiteDefault;
    if ((lbstat & LB_CSR_BP_LB_PRESENT_OVR) == 0) return DutSiteForceOFF;
    return DutSiteForceON;
}

//-----------------------------------------------------------------------------------------
