/*************************************************************************\
* (c) Copyright 2010-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "MULTIWAVEBIModule.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "XDB/DMD/derived/registers/MultiWave.h"

using namespace LTXC;
using Diamond::MULTIWAVEBIModule;

namespace {

	class MWaveSimMapper : public Diamond::DmdSimRegMapper {
	public:
		MWaveSimMapper() {}
		~MWaveSimMapper() {}

		int getMemSize() const { 
			return 0x1000 * 6; } // 6 - 4K pages, 2 BI + 4 channels.

		unsigned int mapToMem(unsigned int raddr, Core::Register &reg) const {
			int addr (raddr & 0x001ffc);
			raddr &= 0x1ffffc;
			if (raddr < 0x2000) return addr; // BI is first 2 pages.
			return (addr & 0xffc) + 0x2000 + ((raddr & 0x18000) / 8);
		}

		int getCopyRng(unsigned int baseAddr, int reqSize) const {
			// Force to fit in memory window.
			if (baseAddr >= getMemSize()) return 0;
			int secAddr(baseAddr & 0x0fff); // Section addr in blocks of 4k.
			if (secAddr + reqSize < 0x1000) return reqSize;
			return 0x1000 - secAddr;
		}

	private: // Disallow copies of any kind.
		MWaveSimMapper(const MWaveSimMapper&);
		MWaveSimMapper &operator=(const MWaveSimMapper&);
	};

	MWaveSimMapper _myMapper;
}

//-----------------------------------------------------------------------------
MULTIWAVEBIModule::MULTIWAVEBIModule(const Core::InstrumentInfo &iInfo, Core::PciDevice &pci, 
									 Core::JTagFpga &BIFpga, Core::RegisterBus &dbus,
									 const Core::InstrumentId *brdId) :
	Diamond::BusSM(iInfo, pci, dbus),
	_BI_Fpga(BIFpga),
	_brdId(brdId)
{
	registerFpga(_BI_Fpga, true);
	_BI_Fpga.setLoadDelay(6000000); // Wait 6 seconds before continuing after load
}

MULTIWAVEBIModule::~MULTIWAVEBIModule()
{
}

Diamond::DmdSimRegMapper &MULTIWAVEBIModule::getSimMapper()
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
        Core::JTagDevice::DevControl devControl_PLX9656 ("PLX9656", 5, 2, 0x1, 0x1, 0, 0); // Force 5 MHZ because of board limitations

        unsigned int getMultiWaveRev(Core::Register &reg, unsigned int addr) {
	  reg.write(addr, 1); // Get version build number
	  unsigned int rev = reg.read(addr);
	  reg.write(addr, 0); // Clear Seg0 timeout status.
	  rev |= reg.read(addr) << 8;
	  return rev;
	}
}

//-----------------------------------------------------------------------------
void MULTIWAVEBIModule::constructJtagChain(Core::JTagPort &chain)
{
    // Construct the JTag devices on each chain.

    // Multiwave BI
    Core::JTagDevice *bi_jdev = new Core::JTagDevice(chain, "BI_XC4V", 1, Core::JTagDevice::getControl("XC4V"));
    _BI_Fpga.setJTagDevice(*bi_jdev);

    // No FPGA required since we do not want to reprogram this device with software release updates.
    new Core::JTagDevice(chain, "BI_CPLD",    2,  Core::JTagDevice::getControl("XC2C"));
    new Core::JTagDevice(chain, "BI_FLASH",   3,  Core::JTagDevice::getControl("XCF"));
    if (getId().variationId() <= "40") // New MWAVE with PLX removed from chain
            new Core::JTagDevice(chain, "PCI-LCL",  4,  devControl_PLX9656);
}

//-----------------------------------------------------------------------
bool MULTIWAVEBIModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	using namespace DMD_MULTIWAVE::DMD::MW_BI;
	if (_state >= Instanciated) {
		Core::PciDevice::InvokeToken protBus(hwc, getPciDevice(), "Plx8112Protect");
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(*_regBuses[0]);
		reg.write(BI_REG_TEST, 0x1936);
		unsigned int hwr1 = reg.read(BI_PLD_VER);
		unsigned int dbg1 = reg.read(BI_REG_TEST);
		reg.write(BI_REG_TEST, 0xa2cf);
		unsigned int hwr2 = reg.read(BI_PLD_VER);
		unsigned int dbg2 = reg.read(BI_REG_TEST);
		alive = ((hwr1 == hwr2) && 
			(dbg1 == ~0x1936) &&
			(dbg2 == ~0xa2cf));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void MULTIWAVEBIModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		Core::PciDevice::InvokeToken protBus(hwc, getPciDevice(), "Plx8112Protect");
		Core::JTagPort *ICPort(getInstrInfo().getInstr().getBus().findJTagPort("JTagB0")); // Re-validate the IC JTAG chain
		if (ICPort) {
			ICPort -> master().validatePorts(hwc);
		}
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(*_regBuses[0]);
		unsigned int designRev = getMultiWaveRev(reg, DMD_MULTIWAVE::DMD::MW_BI::BI_PLD_VER);
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//-----------------------------------------------------------------------------
