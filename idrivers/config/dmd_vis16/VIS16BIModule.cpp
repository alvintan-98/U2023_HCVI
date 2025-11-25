/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "VIS16BIModule.h" // 1st include to assure can compile standalone.
#include "core/instrument_generic/generic/Instrument.h"
#include "instrument_generic/jtag/JTagMaster.h"

using namespace LTXC;
using Diamond::VIS16BIModule;

#include "registers/VIS16.h"
using namespace DMD_VIS16::DMD; // For registers

//-----------------------------------------------------------------------------
namespace {

	class Vis16SimMapper : public Diamond::DmdSimRegMapper {
	public:
		Vis16SimMapper() {}
		~Vis16SimMapper() {}

		int getMemSize() const { 
			return 0x1000 * 18; } // 4K * 16 channels + 4k IC control + 4k BI.

		unsigned int mapToMem(unsigned int raddr, Core::Register &reg) const {
			int page(raddr & 0x1ff000);
			int addr(raddr & 0x000ffc);
			if (raddr < 0x001000) return addr;          // BI        is 4k-0
			if (raddr < 0x178000) return addr + 0x2000; // IC Group  is 4k-Chan0 only
			if (raddr < 0x180000) return addr + 0x1000; // IC Global is 4k-1
			return addr + 0x2000 + ((page & 0x78000) >> 3); // Return page limits.
		}

		int getCopyRng(unsigned int baseAddr, int reqSize) const {
			// Force to fit in memory window.
			if (baseAddr >= getMemSize()) return 0;
			int secAddr(baseAddr & 0xfff); // Section addr in blocks of 4k.
			if (secAddr + reqSize < 0x1000) return reqSize;
			return 0x1000 - secAddr;
		}

	private: // Disallow copies of any kind.
		Vis16SimMapper(const Vis16SimMapper&);
		Vis16SimMapper &operator=(const Vis16SimMapper&);
	};

	Vis16SimMapper _myMapper;
}

//-----------------------------------------------------------------------------
VIS16BIModule::VIS16BIModule(const Core::InstrumentInfo &iInfo, Core::PciDevice &pci, 
							 Core::JTagFpga &BIFpga, Core::RegisterBus &dbus,
							 const Core::InstrumentId *brdId) :
	Diamond::BusSM(iInfo, pci, dbus),
	_BI_Fpga(BIFpga),
	_brdId(brdId)
{
	registerFpga(_BI_Fpga, true);
	_BI_Fpga.setLoadDelay(4000000);
}

VIS16BIModule::~VIS16BIModule()
{
}

Diamond::DmdSimRegMapper &VIS16BIModule::getSimMapper()
{
	return _myMapper;
}

//-----------------------------------------------------------------------------
namespace {
	// DevControl constructor:
	//const std::string &name   // Device family name.
	//unsigned int       speed  // JTag Speed supported by device family.
	//unsigned int       iLen   // Instruction register length.
	//unsigned int       idCode // DeviceID Instruction code.
	//unsigned int       ucCode // UserCode Instruction code.
	//unsigned int       iPMask // Istatus Programmed mask.
	//unsigned int       iPExp  // Istatus Programmed expect value.

	// /csc/proj/Diamond/PROJECTS/NGDB/Background_Data/PLX_Tech_info/PCI_9656BA_Data_Book_v1.3_13Jan09.pdf
	Core::JTagDevice::DevControl devControl_PLX9656 ("PLX9656", 10, 2, 0x1, 0x1, 0, 0);
}

//-----------------------------------------------------------------------------
void VIS16BIModule::constructJtagChain(Core::JTagPort &chain)
{
	// Construct the JTag devices on the chain.

	// Diamond BI
	Core::JTagDevice *bi_jdev = new Core::JTagDevice(chain, "BI", 1, Core::JTagDevice::getControl("XC3S"));
	if(bi_jdev)
		_BI_Fpga.setJTagDevice(*bi_jdev);

	// No FPGA required since we do not want to reprogram this device with software release updates.
	new Core::JTagDevice(chain, "PLX", 2, devControl_PLX9656);
	new Core::JTagDevice(chain, "BI_FLASH", 3, Core::JTagDevice::getControl("XCFS"));
}

void VIS16BIModule::powerOnReset(Core::HWContext &hwc)
{
	BusSM::powerOnReset(hwc); // Do normal reset, which on VIS16 has the IC Fpga's power-cycle and load from flash.

	hwc.usDelay() |= 6500000;	// Initiate a 6.5s wait for reset to settle out.
					// This delay covers VIS16 board pwr cycle
					// and downstream fpga's (not BI) reload.
}

//-----------------------------------------------------------------------
bool VIS16BIModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	enum { RST_TIMEOUT = 400 };
	bool alive(false);
	Core::PciDevice::InvokeToken protBus(hwc, getPciDevice(), "Plx8112Protect");
	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(*_regBuses[0]);
		if (!reg.isSimMode()) { // Only wait if it is currently sequencing.
			// Ignore 0xFFFFFFFF value when bus is not alive to avoid delays, below checks will fail it
			for(int i(0); i < RST_TIMEOUT && reg.read(VIS16_BI::BI_RST) < 0x80; i++)
				Cosmos::MicroSecDelay::wait(10000); // Wait until power sequencing complete or timeout
		}
		reg.write(VIS16_BI::BI_REG_TEST, 0x1936); // Overwrite with debug value
		unsigned int hwr1 = reg.read(VIS16_BI::BI_PLD_BUILD); // Read revision register
		unsigned int dbg1 = reg.read(VIS16_BI::BI_REG_TEST); // Read debug value
		reg.write(VIS16_BI::BI_REG_TEST, 0xa2cf);
		unsigned int hwr2 = reg.read(VIS16_BI::BI_PLD_BUILD); // Read registers again
		unsigned int dbg2 = reg.read(VIS16_BI::BI_REG_TEST);
		alive = ((hwr1 == hwr2) && 
			 (dbg1 == ~0x1936) &&
			 (dbg2 == ~0xa2cf)); // Make sure everything matches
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
void VIS16BIModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.
	Core::Register &reg(hwc.getRegister());
	Core::PciDevice::InvokeToken protBus(hwc, getPciDevice(), "Plx8112Protect");
	reg.setRegisterBus(*_regBuses[0]);
	if (cmode >= InstrumentConfig::Load && 
		reg.read(VIS16_BI::BI_RST) == 0xFFFFFFFF) { // Just loaded FPGA's and can't talk to registers
		powerOnReset(hwc); // Force localbus on 9656 to re-initialize
		hwc.usDelay().wait();
	}
	if (isAlive(hwc)) {
		reg.setRegisterBus(*_regBuses[0]);
		reg.write(VIS16_BI::BI_PLD_VER, 0); // Get version build number
		unsigned int designRev = reg.read(VIS16_BI::BI_PLD_BUILD) & 0xFF;
		designRev |= reg.read(VIS16_BI::BI_PLD_VER) << 8;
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
