/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "DIBUBoard.h" // Assure can compile standalone.
#include "dmd_initMgr/UTLDMDInit.h"
#include "config/infrastructures/InfrastrucSupport/caldata/No_calCalData.h"

// DIBU registers

#define BI_FW_REV                     0x000004
#define BI_LB_CHK                     0x000038

#define BI_RLY_PWR_CTRL               0x0001AC

#define IC_VERSION                    0x1c0000
#define IC_DIB_PRESENT                0x1c0040
#define IC_UTIL_PWR_CSR               0x1c0048

#define IC_CBIT_OUT_LOLO              0x1c0088
#define IC_CBIT_OUT_LOHI              0x1c008c
#define IC_CBIT_OUT_HILO              0x100090
#define IC_CBIT_OUT_HIHI              0x100094
#define IC_CBIT_IN_LO                 0x1c0098
#define IC_CBIT_IN_HI                 0x1c009C


// Bits in BI_RLY_PWR_CTRL
#define RLY_PWR_FORCE_ENABLE        0x00000001

// Bits in IC_UTIL_PWR_CSR
#define LBPS_CSR_PWR_EN_VP5         0x00000001
#define LBPS_CSR_PWR_EN_VP5_WE      0x00000002
#define LBPS_CSR_PWR_EN_VP5_OK      0x00001000
#define LBPS_CSR_PWR_EN_VN5         0x00000004
#define LBPS_CSR_PWR_EN_VN5_WE      0x00000008
#define LBPS_CSR_PWR_EN_VN5_OK      0x00002000
#define LBPS_CSR_PWR_EN_V5R         0x00000010
#define LBPS_CSR_PWR_EN_V5R_WE      0x00000020
#define LBPS_CSR_PWR_EN_V5R_OK      0x00004000
#define LBPS_CSR_PWR_EN_VP12        0x00000040
#define LBPS_CSR_PWR_EN_VP12_WE     0x00000080
#define LBPS_CSR_PWR_EN_VP12_OK     0x00008000
#define LBPS_CSR_PWR_EN_VP24        0x00000100
#define LBPS_CSR_PWR_EN_VP24_WE     0x00000200
#define LBPS_CSR_PWR_EN_VP24_OK     0x00010000
#define LBPS_CSR_PWR_5V_FAULT       0x00100000
#define LBPS_CSR_PWR_UTIL_PWR_EN    0x00040000

using namespace LTXC;
using Diamond::DIBUBoard;

//-----------------------------------------------------------------------------
DIBUBoard::DIBUBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus) :
	InstrumentModule(iInfo, "DIBU"),
	_BI_Fpga(iInfo, getName()+"_BI"),
	_IC_Fpga(iInfo, getName()+"_IC"),
	_myBus(rBus),
	_i2cBusID(_serialBusMutex, 0x1c0240, "i2cId", _myBus), // IC_DIBPROM_I2C_PRESCALE_LO
	_i2cBusGP(_serialBusMutex, 0x1c0200, "i2cGp", _myBus)  // IC_DIB_I2C_PRESCALE_LO
{
	_lbrdInterface.setParent(*this);
	registerFpga(_BI_Fpga);
	registerFpga(_IC_Fpga);
}

DIBUBoard::~DIBUBoard()
{
}


void DIBUBoard::setLbrdHandler(Core::Instrument &inst)
{
	_lbrdInterface.setHandler(inst);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Diamond::LoadBoard::HwInterface &DIBUBoard::getLbrdIf()
{
	return _lbrdInterface;
}

namespace {
    const char *doPFlg(getenv("CONFIG_CHECK_BUILDID"));
}

#include "include/user/UnisonRelease.h"
void DIBUBoard::constructJtagChains(Core::JTagPort &chain1, Core::JTagPort &chain2)
{
    if ((doPFlg != 0) && (doPFlg[0] == '1')) // Print for plugin revision 
        std::cout<<"Config-DriverModule DIBU: BuildId:"<<UTL_UNISON_RELEASE
                 <<" installDir:"<<getInstrInfo().getInstr().getInstallDir()<<std::endl;

    // Construct the JTag devices on each chain.

    // Diamond BI & IC - xx_eep not registered
	// Note: IC devices are in reverse order (2,1) from the BI (1,2)
    Core::JTagDevice *bi_jdev, *bi_eep, *ic_jdev, *ic_eep;
    if (getId().variationId() >= "20") { // Variation >= 20 has Spartan 6
        bi_jdev = new Core::JTagDevice(chain1, "BI_XC6S", 1, Core::JTagDevice::getControl("XC6S"));
        bi_eep  = new Core::JTagDevice(chain1, "BI_XCF",  2, Core::JTagDevice::getControl("XCF"));

        ic_jdev = new Core::JTagDevice(chain2, "IC_XC6S", 2, Core::JTagDevice::getControl("XC6S"));
        ic_eep  = new Core::JTagDevice(chain2, "IC_XCF",  1, Core::JTagDevice::getControl("XCF"));
    }
    else {
        bi_jdev = new Core::JTagDevice(chain1, "BI_XC2S", 1, Core::JTagDevice::getControl("XC2S"));
        bi_eep  = new Core::JTagDevice(chain1, "BI_XC18", 2, Core::JTagDevice::getControl("XC18VSLO"));

        ic_jdev = new Core::JTagDevice(chain2, "IC_XC2S", 2, Core::JTagDevice::getControl("XC2S"));
        ic_eep  = new Core::JTagDevice(chain2, "IC_XC18", 1, Core::JTagDevice::getControl("XC18VSLO"));
    }
    _BI_Fpga.setJTagDevice(*bi_jdev);
    _IC_Fpga.setJTagDevice(*ic_jdev);
}

void DIBUBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
}

void DIBUBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
}

bool DIBUBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
#if 0
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		reg.write(BI_LB_CHK, 0xa382);  // Try to talk to Local Bus
		unsigned int hwr1 = reg.read(BI_FW_REV);
		unsigned int dbg1 = reg.read(BI_LB_CHK);
		reg.write(BI_LB_CHK, 0xdb91);
		unsigned int hwr2 = reg.read(BI_FW_REV);
		unsigned int dbg2 = reg.read(BI_LB_CHK);
		alive = ((hwr1 == hwr2) &&
				 ((dbg1 & 0xffff) == 0xa382) &&
				 ((dbg2 & 0xffff) == 0xdb91));
#else  /* 1 */
		alive = true;
#endif /* 1 */
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

// Finalize the config (occurs 1 time object instance).
void DIBUBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if ((_state != Configured) || !isAlive(hwc)) {
		if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
			_state = ConfigError;
		return;
	}
	_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_myBus);

	unsigned int designRev = reg.read(BI_FW_REV); // Get the result for BI
	setFpgaDesignRev(_BI_Fpga, designRev, designRev);

	designRev = reg.read(IC_VERSION); // Get the result for IC
	setFpgaDesignRev(_IC_Fpga, designRev, designRev);
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void DIBUBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_DMDInit();
}

// Initalize the DIBU (may occur multiple times after power-on).
void DIBUBoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object has been instantiated before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			No_calCalData &caldata(No_calCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
		}
		catch (Cosmos::BaseException &exc) {
			std::cout<<std::endl
				<<"**** Warning: Failed to reference calData."<<std::endl
				<<" Instrument="<<getInstrInfo().getName()
				<<" Slot="<<getInstrInfo().getSlotId()
				<<", error:"<<exc.getErrorData().getDetail()
				<<std::endl;
		}
	}
}

// Reset from any condition.
void DIBUBoard::selfReset(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_myBus);

	// Turn off the Relay Power override
	reg.write(BI_RLY_PWR_CTRL, 0 /*RLY_PWR_FORCE_ENABLE*/);

	// Disable the LoadBoard power
	reg.write(IC_UTIL_PWR_CSR, (LBPS_CSR_PWR_EN_VP5_WE  | LBPS_CSR_PWR_EN_VN5_WE  |
								LBPS_CSR_PWR_EN_V5R_WE  | LBPS_CSR_PWR_EN_VP12_WE | LBPS_CSR_PWR_EN_VP24_WE ));

	hwc.usDelay() |= reg.getTag(2000).get(); // post a 2ms wait after disabling power.
}

bool DIBUBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus &)
{
	return false;
}

void DIBUBoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

void DIBUBoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
DIBUBoard::LbrdIf::LbrdIf(): _parent(0)
{
}

DIBUBoard::LbrdIf::~LbrdIf()
{
}

void DIBUBoard::LbrdIf::setParent(DIBUBoard &par)
{
	_parent = &par;
}

void DIBUBoard::LbrdIf::setHandler(Core::Instrument &inst)
{
	_handler = &inst;
}

Core::Instrument &DIBUBoard::LbrdIf::getHandler()
{
	if (_handler) return *_handler;
	COSMOS_THROW(Cosmos::RuntimeError,
				 "DIBU::lbrdGetHandler Handler instrument not initialized.",
				 (_parent->getIndexName()+"::"+_parent->getName()));
}

bool DIBUBoard::LbrdIf::isLbrdPresent(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	int rslt(reg.read(IC_DIB_PRESENT) & 0x1);
	return (rslt != 0);
}

bool DIBUBoard::LbrdIf::isHvAuthorized(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	int rslt(reg.read(BI_RLY_PWR_CTRL) & 0x2);
	return (rslt != 0);
}

bool DIBUBoard::LbrdIf::isLbrdPowerOk(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	int rslt(reg.read(IC_UTIL_PWR_CSR));
	return ((rslt & LBPS_CSR_PWR_5V_FAULT) != 0);
}

bool DIBUBoard::LbrdIf::isLbrdPowerEnable(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	int rslt(reg.read(IC_UTIL_PWR_CSR));
	return ((rslt & LBPS_CSR_PWR_UTIL_PWR_EN) != 0);
}

bool DIBUBoard::LbrdIf::isCalBusBusy(Core::HWContext &hwc)
{
    return false;
}

int DIBUBoard::LbrdIf::lbrdPowerAvailable() const
{
	return (LoadBoard::VP5p0  | LoadBoard::VN5p0  | LoadBoard::VP12p0 | 
			LoadBoard::V5Rly  | LoadBoard::VP24p0);
}

bool DIBUBoard::LbrdIf::lbrdPowerEnable(Core::HWContext &hwc, int pwrMask)
{
	int nonavail(pwrMask & ~lbrdPowerAvailable());
	if (nonavail) 
		COSMOS_THROW(Cosmos::RuntimeError,
					 "DIBU::lbrdPowerEnable Non supported voltage requested",
					 (_parent->getIndexName()+"::"+_parent->getName()));

	int onMsk(0);
	if (pwrMask & LoadBoard::VP5p0)  onMsk |= LBPS_CSR_PWR_EN_VP5_WE  | LBPS_CSR_PWR_EN_VP5;
	if (pwrMask & LoadBoard::VN5p0)  onMsk |= LBPS_CSR_PWR_EN_VN5_WE  | LBPS_CSR_PWR_EN_VN5;
	if (pwrMask & LoadBoard::VP12p0) onMsk |= LBPS_CSR_PWR_EN_VP12_WE | LBPS_CSR_PWR_EN_VP12;
	if (pwrMask & LoadBoard::V5Rly)  onMsk |= LBPS_CSR_PWR_EN_V5R_WE  | LBPS_CSR_PWR_EN_V5R;
	if (pwrMask & LoadBoard::VP24p0) onMsk |= LBPS_CSR_PWR_EN_VP24_WE | LBPS_CSR_PWR_EN_VP24;
	
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);

	bool changed(false);
	int onReq(onMsk & (LBPS_CSR_PWR_EN_VP5 | LBPS_CSR_PWR_EN_VP12 |
					   LBPS_CSR_PWR_EN_VN5 | LBPS_CSR_PWR_EN_VP24 | 
					   LBPS_CSR_PWR_EN_V5R ));
	int pstat(reg.read(IC_UTIL_PWR_CSR));
	if (((pstat ^ onReq) & onReq)) {
		reg.write(IC_UTIL_PWR_CSR,onMsk);		// Need to turn something on.
		changed = true;
	}
	Cosmos::MicroSecDelay::wait(reg.getTag(0).get());
	Cosmos::MicroSecDelay::wait(50000);  // Wait 50ms sec for supplies to powerup.

	return changed;
}

bool DIBUBoard::LbrdIf::lbrdPowerCheck(Core::HWContext &hwc, int pwrMask)
{
	int nonavail(pwrMask & ~lbrdPowerAvailable());
	if (nonavail) 
		COSMOS_THROW(Cosmos::RuntimeError, "DIBU::lbrdPowerCheck Non supported voltage requested", "");
	if (!isLbrdPowerOk(hwc)) {
		return false; // Cannot be ok if global is bad.
	}
	int chkMsk(0);
	if (pwrMask & LoadBoard::VP5p0)  chkMsk |= (LBPS_CSR_PWR_EN_VP5_OK  | LBPS_CSR_PWR_EN_VP5 );
	if (pwrMask & LoadBoard::VN5p0)  chkMsk |= (LBPS_CSR_PWR_EN_VN5_OK  | LBPS_CSR_PWR_EN_VN5 );
	if (pwrMask & LoadBoard::VP12p0) chkMsk |= (LBPS_CSR_PWR_EN_VP12_OK | LBPS_CSR_PWR_EN_VP12);
	if (pwrMask & LoadBoard::V5Rly)  chkMsk |= (LBPS_CSR_PWR_EN_V5R_OK  | LBPS_CSR_PWR_EN_V5R );
	if (pwrMask & LoadBoard::VP24p0) chkMsk |= (LBPS_CSR_PWR_EN_VP24_OK | LBPS_CSR_PWR_EN_VP24);
	
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	int pstat(reg.read(IC_UTIL_PWR_CSR));
	return (((pstat ^ chkMsk) & chkMsk) == 0);
}
//----------------------------------------------------------------------------------
namespace {
	const Cosmos::BitMask _wrCB0("  0-15");
	const Cosmos::BitMask _wrCB1(" 16-31");
	const Cosmos::BitMask _wrCB2(" 32-47");
	const Cosmos::BitMask _wrCB3(" 48-63");
	const Cosmos::BitMask _rdCB0(" 0-31");
	const Cosmos::BitMask _rdCB1("32-63");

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

void DIBUBoard::LbrdIf::cBitControl(Core::HWContext &hwc, const Cosmos::BitMask &msk, const Cosmos::BitMask &data)
{
	if (msk.empty()) return;	// Nothing to do.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	if (msk.hasIntersect(_wrCB0)) programCBits(reg, IC_CBIT_OUT_LOLO, _wrCB0, msk, data);
	if (msk.hasIntersect(_wrCB1)) programCBits(reg, IC_CBIT_OUT_LOHI, _wrCB1, msk, data);
	if (msk.hasIntersect(_wrCB2)) programCBits(reg, IC_CBIT_OUT_HILO, _wrCB2, msk, data);
	if (msk.hasIntersect(_wrCB3)) programCBits(reg, IC_CBIT_OUT_HIHI, _wrCB3, msk, data);
}

void DIBUBoard::LbrdIf::cBitStatus(Core::HWContext &hwc, const Cosmos::BitMask &msk, Cosmos::BitMask &data)
{
	data = 0; // Clear without memory release.
	if (msk.empty()) return;	// Nothing to do.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent->_myBus);
	if (msk.hasIntersect(_rdCB0)) readCBits(reg, IC_CBIT_IN_LO, _rdCB0, msk, data);
	if (msk.hasIntersect(_rdCB1)) readCBits(reg, IC_CBIT_IN_HI, _rdCB1, msk, data);
}

//-----------------------------------------------------------------------------------------
