/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DPS16BIModule.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/jtag/JTagMaster.h"

#include "registers/DPS16.h"

using namespace LTXC;
using Diamond::DPS16BIModule;

//-----------------------------------------------------------------------------
namespace {

	class Dps16SimMapper : public Diamond::DmdSimRegMapper {
	public:
		Dps16SimMapper() {}
		~Dps16SimMapper() {}

		int getMemSize() const { 
			return 0x41000; } // 256k + 4K.

		unsigned int mapToMem(unsigned int raddr, Core::Register &reg) const {
			raddr &= 0x1ffffc;
			if (raddr < 0x1000) return raddr + 0x40000; // BI is at 256K point
			return ((raddr & 0x0f0000) / 4) | (raddr & 0x00ffff);
		}

		int getCopyRng(unsigned int baseAddr, int reqSize) const {
			// Force to fit in memory window.
			if (baseAddr >= getMemSize()) return 0;
			int secSize(0x10000);
			if (baseAddr >= 0x40000) secSize = 0x1000;
			int secAddr(baseAddr & 0xffff); // Section addr in blocks of 64k.
			if (secAddr + reqSize < secSize) return reqSize;
			return secSize - secAddr;
		}

	private: // Disallow copies of any kind.
		Dps16SimMapper(const Dps16SimMapper&);
		Dps16SimMapper &operator=(const Dps16SimMapper&);
	};

	Dps16SimMapper _myMapper;
}

//-----------------------------------------------------------------------------
DPS16BIModule::DPS16BIModule(const Core::InstrumentInfo &iInfo, Core::PciDevice &pci, 
							 Core::JTagFpga &BIFpga, Core::RegisterBus &dbus,
							 const Core::InstrumentId *brdId) :
	Diamond::BusSM(iInfo, pci, dbus),
	_BI_Fpga(BIFpga),
	_brdId(brdId)
{
	registerFpga(_BI_Fpga, true);
}

DPS16BIModule::~DPS16BIModule()
{
}

Diamond::DmdSimRegMapper &DPS16BIModule::getSimMapper()
{
	return _myMapper;
}

//-----------------------------------------------------------------------------
namespace {
    const char *doPFlg(getenv("CONFIG_CHECK_BUILDID"));
}

#include "include/user/UnisonRelease.h"
void DPS16BIModule::constructJtagChain(Core::JTagPort &chain)
{
    if ((doPFlg != 0) && (doPFlg[0] == '1')) // Print for plugin revision 
        std::cout<<"Config-DriverModule DPS16-BI: BuildId:"<<UTL_UNISON_RELEASE
                 <<" installDir:"<<getInstrInfo().getInstr().getInstallDir()<<std::endl;

    // Construct the JTag devices on each chain.

    // Diamond BI - ep_jdev not registered
    Core::JTagDevice *bi_jdev, *ep_jdev;
    if (getId().variationId() >= "10") { // Variation >= 10 has Spartan 6
        bi_jdev = new Core::JTagDevice(chain, "BI_XC6S", 1, Core::JTagDevice::getControl("XC6S"));
        ep_jdev = new Core::JTagDevice(chain, "BI_XCF",  2, Core::JTagDevice::getControl("XCF"));
    }
    else {
        bi_jdev = new Core::JTagDevice(chain, "BI_XC2S", 1, Core::JTagDevice::getControl("XC2S"));
        ep_jdev = new Core::JTagDevice(chain, "BI_XC18", 2, Core::JTagDevice::getControl("XC18VSLO"));
    }
    _BI_Fpga.setJTagDevice(*bi_jdev);
}

//-----------------------------------------------------------------------
bool DPS16BIModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	Core::PciDevice::InvokeToken protBus(hwc, getPciDevice(), "Plx8112Protect");
	if (_state >= Configured) {
		using namespace DMD_DPS16::DMD;
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(*_regBuses[0]);
		reg.write(DPS16_BI::BUSCHECKREG, 0x1936); // Overwrite with debug value
		unsigned int hwr1 = reg.read(DPS16_BI::ARRAYREVREG); // Read revision register
		unsigned int dbg1 = reg.read(DPS16_BI::BUSCHECKREG); // Read debug value
		reg.write(DPS16_BI::BUSCHECKREG, 0xa2cf);
		unsigned int hwr2 = reg.read(DPS16_BI::ARRAYREVREG); // Read registers again
		unsigned int dbg2 = reg.read(DPS16_BI::BUSCHECKREG);
		alive = ((hwr1 == hwr2) && 
			 (dbg1 == 0x1936) &&
			 (dbg2 == 0xa2cf)); // Make sure everything matches
		alive |= hwc.isSimMode();
	}
	else if (_state >= Instanciated)
		return Diamond::BusSM::isAlive(hwc, str);

	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void DPS16BIModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	Core::PciDevice::InvokeToken protBus(hwc, getPciDevice(), "Plx8112Protect");
	using namespace DMD_DPS16::DMD;
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(*_regBuses[0]);
	if (cmode >= InstrumentConfig::Load && 
		reg.read(DPS16_BI::SYSTEMSUPPLYTEMPREG) == 0xFFFFFFFF) { // Just loaded FPGA's and can't talk to registers
		powerOnReset(hwc); // Force localbus on 9656 to re-initialize
		hwc.usDelay().wait();
	}

	if (isAlive(hwc)) {
		unsigned int regVal, designRev;
		reg.setRegisterBus(*_regBuses[0]);
		regVal = reg.read(DPS16_BI::ARRAYREVREG); // Get the BI FPGA revision
		designRev = (regVal&0xFF) << 16 | (regVal & 0xFF00) | (regVal & 0xE0000000) >> 29;
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		Core::JTagPort *ICPort(getInstrInfo().getInstr().getBus().findJTagPort("JTagB1")); // Re-validate the IC JTAG chain
		if (ICPort)
			ICPort -> master().validatePorts(hwc);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//-----------------------------------------------------------------------------
