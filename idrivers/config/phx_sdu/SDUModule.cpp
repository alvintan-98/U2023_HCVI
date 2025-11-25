/*************************************************************************\
* (c) Copyright 2010-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "SDUModule.h" // Assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "registers/SDU.h"
#include "config/infrastructures/InfrastrucSupport/caldata/No_calCalData.h"

using namespace LTXC;
using Phoenix::SDUModule;

//-----------------------------------------------------------------------------
SDUModule::SDUModule(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus):
    InstrumentModule(iInfo, "SDU"),
    _myFpga(iInfo, getName()),
    _myBus(rBus),
    _lbrdBus(_myBus),
    _serialBusMutex(__FILE__),
    _i2cBus0(_serialBusMutex, 0, "SduLbrdId",  _myBus),
    _i2cBus1(_serialBusMutex, 1, "SduLbrdI2c", _myBus),
    _spiBus0(_serialBusMutex, 0, "LbrdSpi", _myBus)
{
	_lbrdInterface.setParent(*this);
	registerFpga(_myFpga);

	using namespace SDU::SEG1::SDU;
	CpiRegBus &mir(static_cast<CpiRegBus&>(_myBus.wrappedBus()));
	_iStatusErr = mir.registerStatusItem("SDU::ERROR", Core::HwStatus::Error, STATUS, 
										 (STATUS_LBPS_ADC_ERR | STATUS_SEGCLK_LOCK | STATUS_CLK100_LOCK),
										 (STATUS_SEGCLK_LOCK | STATUS_CLK100_LOCK), true);

	// Our busy / info bits are registered without save (accessable by "name" lookup when/where needed).
	_iStatusLbrdDetect = mir.registerStatusItem(SduCtl_Mirror::LBRD_DETECT, Core::HwStatus::Info, STATUS, STATUS_LBPRSNT, 0,true);
	_iStatusLbrdHvauth = mir.registerStatusItem(SduCtl_Mirror::LBRD_HVAUTH, Core::HwStatus::Info, STATUS, STATUS_HVATHZD, 0,true);
	_iStatusLbrdPwrOk = mir.registerStatusItem("LBRD:PWROK",  Core::HwStatus::Error, STATUS, STATUS_LBPS_GOOD,   0,true);
	_iStatusLbrdPwrEna = mir.registerStatusItem("LBRD:PWRENA", Core::HwStatus::Info,  STATUS, STATUS_PWR_EN_STAT, 0,true);
	_iStatusCalBusBsy = mir.registerStatusItem("CALBUS_BSY",  Core::HwStatus::Busy,  STATUS, STATUS_CAL_BUSY,    0,true);
}

SDUModule::~SDUModule()
{
}

void SDUModule::finalizeConstruction()
{
	getInstrInfo().getInstr().getBus().registerI2cBus(_i2cBus0);
	getInstrInfo().getInstr().getBus().registerI2cBus(_i2cBus1);
}

void SDUModule::setLbrdHandler(Core::Instrument &inst)
{
	_lbrdInterface.setHandler(inst);
}

//-----------------------------------------------------------------------------
void SDUModule::setJTagDev(Core::JTagDevice *jdev)
{
    if (jdev)
    _myFpga.setJTagDevice(*jdev);
}

const Core::JTagDevice::DevControl &SDUModule::getJTagDevControl()
{
    // SDU is a Spartan 3A device.
    return Core::JTagDevice::getControl("XC3S");
}

//-----------------------------------------------------------------------------
Phoenix::LoadBoard::HwInterface &SDUModule::getLbrdIf()
{
	return _lbrdInterface;
}

//-----------------------------------------------------------------------
void SDUModule::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),1));
	using namespace Core::TestSupport;
	using namespace SDU; // SDU lived on Seg1 bus.
	// CPIn inserts FPGA_DIAG automatically.
	rset.insert(RegisterObj(getInstrTypeInfo(), "SDU", 0xffffffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(SEG1::SDU::SPI_RD),
							&_myBus.getRegisterTable().getReg(SEG1::CPIN::I2C_RD), sItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "SDU", 0xffffffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(SEG1::SDU::I2C_RD),
							&_myBus.getRegisterTable().getReg(SEG1::CPIN::SPI_RD), sItr));
}

void SDUModule::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	// CPIn provides Remote SegBus LFSR automatically.
}

bool SDUModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		using namespace SDU::SEG1::CPIN; // Set to Segment1 fpga rev info..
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
void SDUModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	using namespace SDU::SEG1; // Set to our segment Bus.
	if (_state != Configured) return; // Do no redo other than first time.

	// Issue a reset on our external interface, Not the HW / Instrument itself.
	static_cast<CpiRegBus&>(_myBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		unsigned int designRev(reg.read(CPIN::FPGA_REV));
		unsigned int   pureRev(designRev & (CPIN::FPGA_REV_MAJOR | CPIN::FPGA_REV_MINOR));
		setFpgaDesignRev(_myFpga, designRev, pureRev);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Initalize the SDU (may occur multiple times after power-on).
void SDUModule::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object has been instantiated before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			No_calCalData &caldata(No_calCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
			// No hardware cal to load.
		}
		catch (Cosmos::BaseException &exc) {
			std::cout<<std::endl
				<<"**** Warning: Failed to reference calData."<<std::endl
				<<" Instrument="<<getInstrInfo().getName()
				<<" Slot="<<getInstrInfo().getSlotId()
				<<", error:"<<exc.getErrorData().getDetail()
				<<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
}

// Reset from any condition.
void SDUModule::selfReset(Core::HWContext &hwc)
{
	using namespace SDU::SEG1::SDU; // Set to Segment1-SDU register space.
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
	reg.write(LBPS_CSR, (LBPS_CSR_PWR_ENA_WE | LBPS_CSR_PWR_ENA | // Re-able circuitBreak for lbrd power.
						 LBPS_CSR_PWR_EN_5V_WE  | LBPS_CSR_PWR_EN_M5V_WE | // Turn off all supplies.
						 LBPS_CSR_PWR_EN_5VR_WE | LBPS_CSR_PWR_EN_12V_WE |
						 LBPS_CSR_PWR_EN_15V_WE | LBPS_CSR_PWR_EN_M15V_WE | 
						 LBPS_CSR_PWR_EN_48V_WE));
	hwc.usDelay() |= reg.getTag(2000).get(); // post a 2ms wait after disabling power.

}

//-----------------------------------------------------------------------
bool SDUModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	if (!_iStatusErr->isSet()) 
		return false; // Exit if no errs to process

	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	if (reg.isSimMode()) return false;

	using namespace SDU::SEG1::SDU; // Set to Segment1-SDU register space.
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


void SDUModule::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

void SDUModule::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
SDUModule::LbrdSpi::LbrdSpi(Cosmos::Mutex &mu, int pId, const std::string &name, Core::RegisterBus &bus) :
  CpiSpi(mu, pId, name, bus, SDU::SEG1::SDU::SPI_CSR, true)
{
}

SDUModule::LbrdSpi::~LbrdSpi()
{
}

unsigned int SDUModule::LbrdSpi::_calcSpeed(int speed)
{
	int rval(0); // Default to 3.125MHz, faster speeds not reliable
	_speed = 390625; // Save speed (in bytes/sec) for block operations
	if (speed < 3125000) { // Speed
	  _speed = 195312; // Slowest possible speed, 1.5625MHz, 195.312KBytes/sec
	  rval |= SDU::SEG1::SDU::SPI_CSR_HALF_SPEED;	// Select slowest speed
	}
	return rval;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
SDUModule::LbrdIf::LbrdIf(): _parent(0)
{
}

SDUModule::LbrdIf::~LbrdIf()
{
}

void SDUModule::LbrdIf::setParent(SDUModule &par)
{
	_parent = &par;
}

void SDUModule::LbrdIf::setHandler(Core::Instrument &inst)
{
	_handler = &inst;
}

Core::Instrument &SDUModule::LbrdIf::getHandler()
{
	if (_handler) return *_handler;
	COSMOS_THROW(Cosmos::RuntimeError,
				 "SDU::lbrdGetHandler Handler instrument not initialized.",
				 (_parent->getIndexName()+"::"+_parent->getName()));
}

bool SDUModule::LbrdIf::isLbrdPresent(Core::HWContext &)
{
    return _parent->_iStatusLbrdDetect->isSet();
}

bool SDUModule::LbrdIf::isHvAuthorized(Core::HWContext &)
{
    return _parent->_iStatusLbrdHvauth->isSet();
}

bool SDUModule::LbrdIf::isLbrdPowerOk(Core::HWContext &)
{
    return _parent->_iStatusLbrdPwrOk->isSet();
}

bool SDUModule::LbrdIf::isLbrdPowerEnable(Core::HWContext &)
{
    return _parent->_iStatusLbrdPwrEna->isSet();
}

bool SDUModule::LbrdIf::isCalBusBusy(Core::HWContext &)
{
    return _parent->_iStatusCalBusBsy->isSet();
}

int SDUModule::LbrdIf::lbrdPowerAvailable() const
{
	Core::HWContext hwc;
	return (LoadBoard::VP5p0  | LoadBoard::VN5p0  | LoadBoard::VP12p0 | 
			LoadBoard::VP15p0 | LoadBoard::VN15p0 | 
			LoadBoard::V5Rly  | LoadBoard::Bulk48 | (_parent->isAlive(hwc) ? 0 : LoadBoard::NotAlive));
}

bool SDUModule::LbrdIf::lbrdPowerEnable(Core::HWContext &hwc, int pwrMask)
{
	int nonavail(pwrMask & ~lbrdPowerAvailable());
	if (nonavail) 
		COSMOS_THROW(Cosmos::RuntimeError,
					 "SDU::lbrdPowerEnable Non supported voltage requested",
					 (_parent->getIndexName()+"::"+_parent->getName()));

	using namespace SDU::SEG1::SDU; // Set to Segment1-SDU register space.
	int onMsk(LBPS_CSR_PWR_ENA_WE | LBPS_CSR_PWR_ENA); // Always need PwrEna.
	if (pwrMask & LoadBoard::VP5p0)  onMsk |= LBPS_CSR_PWR_EN_5V_WE   | LBPS_CSR_PWR_EN_5V;
	if (pwrMask & LoadBoard::VN5p0)  onMsk |= LBPS_CSR_PWR_EN_M5V_WE  | LBPS_CSR_PWR_EN_M5V;
	if (pwrMask & LoadBoard::VP15p0) onMsk |= LBPS_CSR_PWR_EN_15V_WE  | LBPS_CSR_PWR_EN_15V;
	if (pwrMask & LoadBoard::VN15p0) onMsk |= LBPS_CSR_PWR_EN_M15V_WE | LBPS_CSR_PWR_EN_M15V;
	if (pwrMask & LoadBoard::VP12p0) onMsk |= LBPS_CSR_PWR_EN_12V_WE  | LBPS_CSR_PWR_EN_12V;
	if (pwrMask & LoadBoard::V5Rly)  onMsk |= LBPS_CSR_PWR_EN_5VR_WE  | LBPS_CSR_PWR_EN_5VR;
	if (pwrMask & LoadBoard::Bulk48) onMsk |= LBPS_CSR_PWR_EN_48V_WE  | LBPS_CSR_PWR_EN_48V;
	
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);

	bool longWait(false);
	bool changed(false);
	int onReq(onMsk & (LBPS_CSR_PWR_EN_5V  | LBPS_CSR_PWR_EN_15V  | LBPS_CSR_PWR_EN_12V | 
					   LBPS_CSR_PWR_EN_M5V | LBPS_CSR_PWR_EN_M15V | 
					   LBPS_CSR_PWR_EN_5VR | LBPS_CSR_PWR_EN_48V  | LBPS_CSR_PWR_ENA));
	int pstat(reg.read(LBPS_CSR));
	if (((pstat ^ onReq) & onReq)) {
		reg.write(LBPS_CSR,	onMsk);		// Need to turn something on.
		longWait = (~pstat & onReq & LBPS_CSR_PWR_EN_48V) != 0; // If 48V req a longwait is needed.
		changed = true;
	}
    if (!_parent->_iStatusLbrdPwrEna->isSet()) { // Need to trigger power on.
		reg.write(LB_CSR, (LB_CSR_PS_EN | LB_CSR_PS_EN_WE));
		longWait |= (pstat & LBPS_CSR_PWR_EN_48V) != 0; // If 48V req a longwait is needed.
		changed = true;
	}
	Cosmos::MicroSecDelay::wait(reg.getTag(0).get());
	if (longWait)
		Cosmos::MicroSecDelay::wait(900000); // Wait 900ms sec for 48V powerup. see: SPR139130
	else 
		Cosmos::MicroSecDelay::wait(50000);  // Wait 50ms sec for supplies to powerup.

	return changed;
}

bool SDUModule::LbrdIf::lbrdPowerCheck(Core::HWContext &hwc, int pwrMask)
{
	int nonavail(pwrMask & ~lbrdPowerAvailable());
	if (nonavail) 
		COSMOS_THROW(Cosmos::RuntimeError, "SDU::lbrdPowerCheck Non supported voltage requested",
					 "");
    if (!_parent->_iStatusLbrdPwrOk->isSet() || 
		!_parent->_iStatusLbrdPwrEna->isSet()) return false; // Cannot be ok if global is bad.

	using namespace SDU::SEG1::SDU; // Set to Segment1-SDU register space.
	int chkMsk(LBPS_CSR_PWR_ENA);
	if (pwrMask & LoadBoard::VP5p0)  chkMsk |= LBPS_CSR_PWR_STAT_5V;
	if (pwrMask & LoadBoard::VN5p0)  chkMsk |= LBPS_CSR_PWR_STAT_M5V;
	if (pwrMask & LoadBoard::VP12p0) chkMsk |= LBPS_CSR_PWR_STAT_12V;
	if (pwrMask & LoadBoard::VP15p0) chkMsk |= LBPS_CSR_PWR_STAT_15V;
	if (pwrMask & LoadBoard::VN15p0) chkMsk |= LBPS_CSR_PWR_STAT_M15V;
	if (pwrMask & LoadBoard::V5Rly)  chkMsk |= LBPS_CSR_PWR_STAT_5VR;
	if (pwrMask & LoadBoard::Bulk48) chkMsk |= LBPS_CSR_PWR_STAT_48V;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	int pstat(reg.read(LBPS_CSR));
	return (((pstat ^ chkMsk) & chkMsk) == 0);
}

//----------------------------------------------------------------------------------
namespace {
	const Cosmos::BitMask _wrCB0("  0-15");
	const Cosmos::BitMask _wrCB1(" 16-31");
	const Cosmos::BitMask _wrCB2(" 32-47");
	const Cosmos::BitMask _wrCB3(" 48-63");
	const Cosmos::BitMask _wrCB4(" 64-79");
	const Cosmos::BitMask _wrCB5(" 80-95");
	const Cosmos::BitMask _wrCB6(" 96-111");
	const Cosmos::BitMask _wrCB7("112-127");
	const Cosmos::BitMask _rdCB0(" 0-31");
	const Cosmos::BitMask _rdCB1("32-63");
	const Cosmos::BitMask _rdCB2("64-95");
	const Cosmos::BitMask _rdCB3("96-127");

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

void SDUModule::LbrdIf::cBitControl(Core::HWContext &hwc, const Cosmos::BitMask &msk, const Cosmos::BitMask &data)
{
	if (msk.empty()) return;	// Nothing to do.
	using namespace SDU::SEG1::SDU; // Set to Segment1-SDU register space.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	if (msk.hasIntersect(_wrCB0)) programCBits(reg, CBIT000_OUT, _wrCB0, msk, data);
	if (msk.hasIntersect(_wrCB1)) programCBits(reg, CBIT016_OUT, _wrCB1, msk, data);
	if (msk.hasIntersect(_wrCB2)) programCBits(reg, CBIT032_OUT, _wrCB2, msk, data);
	if (msk.hasIntersect(_wrCB3)) programCBits(reg, CBIT048_OUT, _wrCB3, msk, data);
	if (msk.hasIntersect(_wrCB4)) programCBits(reg, CBIT064_OUT, _wrCB4, msk, data);
	if (msk.hasIntersect(_wrCB5)) programCBits(reg, CBIT080_OUT, _wrCB5, msk, data);
	if (msk.hasIntersect(_wrCB6)) programCBits(reg, CBIT096_OUT, _wrCB6, msk, data);
	if (msk.hasIntersect(_wrCB7)) programCBits(reg, CBIT112_OUT, _wrCB7, msk, data);
}

void SDUModule::LbrdIf::cBitStatus(Core::HWContext &hwc, const Cosmos::BitMask &msk, Cosmos::BitMask &data)
{
	data = 0; // Clear without memory release.
	if (msk.empty()) return;	// Nothing to do.
	using namespace SDU::SEG1::SDU; // Set to Segment1-SDU register space.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	if (msk.hasIntersect(_rdCB0)) readCBits(reg, CBIT000_IN, _rdCB0, msk, data);
	if (msk.hasIntersect(_rdCB1)) readCBits(reg, CBIT032_IN, _rdCB1, msk, data);
	if (msk.hasIntersect(_rdCB2)) readCBits(reg, CBIT064_IN, _rdCB2, msk, data);
	if (msk.hasIntersect(_rdCB3)) readCBits(reg, CBIT096_IN, _rdCB3, msk, data);
}

//----------------------------------------------------------------------------------
bool SDUModule::LbrdIf::isDutSiteEnableOn(Core::HWContext &hwc)
{
	using namespace SDU::SEG1::SDU; // Set to Segment1-SDU register space.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	int lbstat(reg.read(LB_CSR));
	return ((lbstat & LB_CSR_BP_LB_PRESENT_RB) != 0);
}

SDUModule::LbrdIf::DutSiteForce SDUModule::LbrdIf::setDutSiteEnable(Core::HWContext &hwc, SDUModule::LbrdIf::DutSiteForce mode)
{
	using namespace SDU::SEG1::SDU; // Set to Segment1-SDU register space.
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
