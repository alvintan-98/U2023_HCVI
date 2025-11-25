/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "HDVIBIModule.h" // 1st include to assure can compile standalone.
#include "core/instrument_generic/generic/Instrument.h"
#include "instrument_generic/jtag/JTagMaster.h"

#include "registers/HDVI.h"

using namespace LTXC;
using Diamond::HDVIBIModule;

namespace {
	enum { HDVI_BI_PWR_CTRL = 0x48 }; // Undefined register.

  	class HdviSimMapper : public Diamond::DmdSimRegMapper {
	public:
		HdviSimMapper() {}
		~HdviSimMapper() {}

		int getMemSize() const { 
			return 0x30000; } // 192K.

		unsigned int mapToMem(unsigned int raddr, Core::Register &reg) const {
			int addr(raddr &= 0x00fffc);
			raddr &= 0xfffffc;
			if (raddr < 0x810000) return addr;          // BI / control is 64k-0
			if (raddr < 0x880000) return addr+ 0x10000; // Group select is 64k-1
			return addr + 0x20000; // Everything else is group2
		}

		int getCopyRng(unsigned int baseAddr, int reqSize) const {
			// Force to fit in memory window.
			if (baseAddr >= getMemSize()) return 0;
			int secAddr(baseAddr & 0xffff); // Section addr in blocks of 64k.
			if (secAddr + reqSize < 0x10000) return reqSize;
			return 0x10000 - secAddr;
		}

	private: // Disallow copies of any kind.
		HdviSimMapper(const HdviSimMapper&);
		HdviSimMapper &operator=(const HdviSimMapper&);
	};

	HdviSimMapper _myMapper;
}

//-----------------------------------------------------------------------------
HDVIBIModule::HDVIBIModule(const Core::InstrumentInfo &iInfo, Core::PciDevice &pci, 
						   Core::JTagFpga &BIFpga, Core::RegisterBus &dbus,
						   const Core::InstrumentId *brdId) :
	Diamond::BusSM(iInfo, pci, dbus),
	_BI_Fpga(BIFpga),
	_brdId(brdId)
{
	registerFpga(_BI_Fpga, true);
}

HDVIBIModule::~HDVIBIModule()
{
}

Diamond::DmdSimRegMapper &HDVIBIModule::getSimMapper()
{
	return _myMapper;
}

//-----------------------------------------------------------------------------
namespace {
    const char *doPFlg(getenv("CONFIG_CHECK_BUILDID"));
}

#include "include/user/UnisonRelease.h"
void HDVIBIModule::constructJtagChain(Core::JTagPort &chain)
{
    if ((doPFlg != 0) && (doPFlg[0] == '1')) // Print for plugin revision validation.
        std::cout<<"Config-DriverModule HDVI-BI: BuildId:"<<UTL_UNISON_RELEASE
                 <<" installDir:"<<getInstrInfo().getInstr().getInstallDir()<<std::endl;
    
    // Construct the JTag devices on each chain.
    
    // Diamond BI - ep_jdev not registered
    Core::JTagDevice *bi_jdev, *ep_jdev;
    if (getId().variationId() >= "13") { // Variation >= 13 has Spartan 6
        bi_jdev = new Core::JTagDevice(chain, "BI_XC6S", 2, Core::JTagDevice::getControl("XC6S"));
        ep_jdev = new Core::JTagDevice(chain, "BI_XCF",  1, Core::JTagDevice::getControl("XCF"));
    }
    else {
        bi_jdev = new Core::JTagDevice(chain, "BI_XC2S",   2, Core::JTagDevice::getControl("XC2S"));
        ep_jdev = new Core::JTagDevice(chain, "BI_XCF04S", 1, Core::JTagDevice::getControl("XCFS"));
    }
    _BI_Fpga.setJTagDevice(*bi_jdev);
}

//-----------------------------------------------------------------------
bool HDVIBIModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	Core::PciDevice::InvokeToken protBus(hwc, getPciDevice(), "Plx8112Protect");
	if (_state >= Configured) {
		using namespace DMD_HDVI::DMD::HDVI;
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(*_regBuses[0]);
		reg.write(CSCHDVI_BI_LBUSCLK, 0x1752); // Overwrite with debug value
		unsigned int hwr1 = reg.read(CSCHDVI_BI_FWREVISION); // Read revision register
		unsigned int dbg1 = reg.read(CSCHDVI_BI_LBUSCLK); // Read debug value
		reg.write(CSCHDVI_BI_LBUSCLK, 0x54e9);
		unsigned int hwr2 = reg.read(CSCHDVI_BI_FWREVISION); // Read registers again
		unsigned int dbg2 = reg.read(CSCHDVI_BI_LBUSCLK);
		alive = ((hwr1 == hwr2) && 
			(dbg1 == 0x1752) &&
			(dbg2 == 0x54e9)); // Make sure everything matches
		alive |= hwc.isSimMode();
	}
	else if (_state >= Instanciated) {
		return Diamond::BusSM::isAlive(hwc, str);
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void HDVIBIModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	Core::PciDevice::InvokeToken protBus(hwc, getPciDevice(), "Plx8112Protect");
	using namespace DMD_HDVI::DMD::HDVI;
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getInstrBus());
	if (cmode >= InstrumentConfig::Load && 
		reg.read(HDVI_BI_PWR_CTRL) == 0xFFFFFFFF) { // Just loaded FPGA's and can't talk to registers
		powerOnReset(hwc); // Force localbus on 9656 to re-initialize
		hwc.usDelay().wait();
	}
	if (isAlive(hwc)) {
		reg.setRegisterBus(getInstrBus());
		unsigned int designRev = reg.read(CSCHDVI_BI_FWREVISION); // Get the BI FPGA revision
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		Core::JTagPort *ICPort(getInstrInfo().getInstr().getBus().findJTagPort("JTagB1")); // Re-validate the IC JTAG chain
		if (ICPort)
			ICPort -> master().validatePorts(hwc);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//-----------------------------------------------------------------------
