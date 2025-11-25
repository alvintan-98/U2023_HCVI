/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DD1096BIModule.h" // 1st include to assure can compile standalone.
#include "core/instrument_generic/generic/Instrument.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "testerbus/manager/TesterBusIf.h"

#include "registers/DPIN96.h"

using namespace LTXC;
using Diamond::DD1096BIModule;

//-----------------------------------------------------------------------------
DD1096BIModule::DD1096BIModule(const Core::InstrumentInfo &iInfo, Core::PciDevice &pci,
							   Core::JTagEepFpga &BIFpga, Core::RegisterBus &dbus,
							   const Core::InstrumentId *brdId) :
	Diamond::BusSM(iInfo, pci, dbus),
	_BI_Fpga(BIFpga),
	_brdId(brdId)
{
	registerFpga(_BI_Fpga, true);

	setAttribute("FpgaReload", "NotDutSafe"); // When BI reloads, dut side (Venus PEIC) power-rails go away.
}

//-----------------------------------------------------------------------------
DD1096BIModule::~DD1096BIModule()
{
}

//-----------------------------------------------------------------------------
namespace {
    const char *doPFlg(getenv("CONFIG_CHECK_BUILDID"));
}

#include "include/user/UnisonRelease.h"
void DD1096BIModule::constructJtagChain(Core::JTagPort &chain)
{
    if ((doPFlg != 0) && (doPFlg[0] == '1')) // Print for plugin revision validation.
        std::cout<<"Config-DriverModule DD1096-BI: BuildId:"<<UTL_UNISON_RELEASE
                 <<" installDir:"<<getInstrInfo().getInstr().getInstallDir()<<std::endl;

	// Construct the JTag devices on each chain.
    Core::JTagDevice *bi_jdev, *ep_jdev;
    if (getId().variationId() >= "55") { // Variation >= 55 has Spartan 6
        bi_jdev = new Core::JTagDevice(chain, "BI_XC6S", 2, Core::JTagDevice::getControl("XC6S"));
        ep_jdev = new Core::JTagDevice(chain, "BI_XCF",  1, Core::JTagDevice::getControl("XCF"));
	}
	else {
        bi_jdev = new Core::JTagDevice(chain, "BI_XC2S",   2, Core::JTagDevice::getControl("XC2S"));
        ep_jdev = new Core::JTagDevice(chain, "BI_XCF04S", 1, Core::JTagDevice::getControl("XCFS"));
	}
	_BI_Fpga.setJTagDevice(*bi_jdev);
	_BI_Fpga.setJTagEeprom(*ep_jdev);
}

//-----------------------------------------------------------------------
bool DD1096BIModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
		using namespace DMD_DPIN96::DMD;
		Core::PciDevice::InvokeToken protBus(hwc, getPciDevice(), "Plx8112Protect");
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(*_regBuses[0]);
		reg.write(DPIN96_BI::BI_LB_CHK, 0x1936); // Overwrite with debug value
		unsigned int hwr1 = reg.read(DPIN96_BI::BI_FW_REV); // Read revision register
		unsigned int dbg1 = reg.read(DPIN96_BI::BI_LB_CHK); // Read debug value
		reg.write(DPIN96_BI::BI_LB_CHK, 0xa2cf);
		unsigned int hwr2 = reg.read(DPIN96_BI::BI_FW_REV); // Read registers again
		unsigned int dbg2 = reg.read(DPIN96_BI::BI_LB_CHK);
		alive = ((hwr1 == hwr2) && 
				 (dbg1 == 0x1936) &&
				 (dbg2 == 0xa2cf)); // Make sure everything matches
		alive |= hwc.isSimMode();
	}
	else if (_state >= Instanciated)
		alive = Diamond::BusSM::isAlive(hwc, str);
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
namespace {

	// XLATE table defines to map IC, VMC, OMNI into non-page space.
	int const VMC0_MAP_OFFS = 0x0080000;
	int const   IC_MAP_OFFS = 0x0100000;
	int const OML0_MAP_OFFS = 0x0200000; // Omni has L/H 1Meg sections.
	int const OMH0_MAP_OFFS = 0x0300000;
	int const VMC1_MAP_OFFS = 0x0480000; // Bit 22 = Even/odd selects 0/1
	int const DMA5_MAP_OFFS = 0x0500000; // Sec5-1Meg window reserved for pattern dma usage;
	int const OML1_MAP_OFFS = 0x0600000;
	int const OMH1_MAP_OFFS = 0x0700000;
	int const LEGACY_HWADDR = 0x0800000; // Upper 8Meg window indicates legacy hwAddr.

	int const  VMC_MAP_MASK = 0x0ff0000; // VMC has a tight map of 32K, but use 64k as smallest.
	int const VMC0_MAP_DEST = 0x8800000;
	int const VMC1_MAP_DEST = 0x9800000;

	int const OMNI_MAP_MASK = 0x0f00000; // Omni pages are 1Meg in size.
	int const OML0_MAP_DEST = 0x0800000;
	int const OML1_MAP_DEST = 0x1800000;
	int const OMH0_MAP_DEST = 0x0C00000;
	int const OMH1_MAP_DEST = 0x1C00000;

	int const ICSY_MAP_OFFS = 0x0100000; // IC has sparse mapping, remapped into 340K window.
	int const ICEP_MAP_OFFS = 0x0140000; //  It consumes 5 xlate tables to do this.
	int const ICHA_MAP_OFFS = 0x0150000;
	int const ICHB_MAP_OFFS = 0x0160000;
	int const ICHC_MAP_OFFS = 0x0170000;

	int const ICSY_MAP_MASK = 0x0fc0000;
	int const ICEP_MAP_MASK = 0x0ff0000;
	int const  ICH_MAP_MASK = 0x0ff0000;
	int const ICSY_MAP_DEST = 0x4800000;
	int const ICHA_MAP_DEST = 0x4A00000;
	int const ICEP_MAP_DEST = 0x4B00000;
	int const ICHB_MAP_DEST = 0x4C00000;
	int const ICHC_MAP_DEST = 0x4D00000;

	void setupMapping(Core::Register &reg) {
		using namespace DMD_DPIN96::DMD;
		// Setup the constant DPin Board memory map using the XLATE tables.
		// Use maps 1,2,3,4,5,6,7 for primary items that are to be used
		//  on legacy systems without latest BI upgrade if possible.
		//  REM maps 8-11 are only available on BI's after Oct-2011.
		// ** Smallest map allocation size = 64k by convention.
		// Mapping:                                   xlate table#
		//  0x000000 -  0x00ffff == BI      (  64K)     -
		//  0x080000 -  0x08ffff == VMC0    (  64K)     1
		//  0x100000 -  0x13ffff == ICSys   ( 256K)     2
		//  0x140000 -  0x14ffff == ICEep   (  64K)    11
		//  0x150000 -  0x15ffff == ICHA    (  64K)     7
		//  0x160000 -  0x16ffff == ICHB    (  64K)     9
		//  0x170000 -  0x17ffff == ICHC    (  64K)    10
		//  0x200000 -  0x2fffff == OMNI0-L (1024K)     3    # Full OMNI in L/H 1Meg pages.
		//  0x300000 -  0x3fffff == OMNI0-H (1024K)     4
		//  0x480000 -  0x48ffff == VMC1    (  64K)     5
		// * Reserve XLATE0 and Page 5 for pattern loader usage (backward compatible)
		//  0x600000 -  0x6fffff == OMNI1-L (1024K)     6
		//  0x700000 -  0x7fffff == OMNI1-H (1024K)     8
		//  ***********************
		//  0x800000 -  0xffffff ==  Page access to IC / VMC / OMNI 

		reg.write(DPIN96_BI::BI_XLATE_MASK1,  VMC_MAP_MASK);
		reg.write(DPIN96_BI::BI_XLATE_BASE1, VMC0_MAP_OFFS | 1);
		reg.write(DPIN96_BI::BI_XLATE_DEST1, VMC0_MAP_DEST);

		reg.write(DPIN96_BI::BI_XLATE_MASK2, ICSY_MAP_MASK);
		reg.write(DPIN96_BI::BI_XLATE_BASE2, ICSY_MAP_OFFS | 1);
		reg.write(DPIN96_BI::BI_XLATE_DEST2, ICSY_MAP_DEST);

		reg.write(DPIN96_BI::BI_XLATE_MASK11,ICEP_MAP_MASK);
		reg.write(DPIN96_BI::BI_XLATE_BASE11,ICEP_MAP_OFFS | 1);
		reg.write(DPIN96_BI::BI_XLATE_DEST11,ICEP_MAP_DEST);

		reg.write(DPIN96_BI::BI_XLATE_MASK7,  ICH_MAP_MASK);
		reg.write(DPIN96_BI::BI_XLATE_BASE7, ICHA_MAP_OFFS | 1);
		reg.write(DPIN96_BI::BI_XLATE_DEST7, ICHA_MAP_DEST);

		reg.write(DPIN96_BI::BI_XLATE_MASK9,  ICH_MAP_MASK);
		reg.write(DPIN96_BI::BI_XLATE_BASE9, ICHB_MAP_OFFS | 1);
		reg.write(DPIN96_BI::BI_XLATE_DEST9, ICHB_MAP_DEST);

		reg.write(DPIN96_BI::BI_XLATE_MASK10, ICH_MAP_MASK);
		reg.write(DPIN96_BI::BI_XLATE_BASE10,ICHC_MAP_OFFS | 1);
		reg.write(DPIN96_BI::BI_XLATE_DEST10,ICHC_MAP_DEST);

		reg.write(DPIN96_BI::BI_XLATE_MASK3, OMNI_MAP_MASK);
		reg.write(DPIN96_BI::BI_XLATE_BASE3, OML0_MAP_OFFS | 1);
		reg.write(DPIN96_BI::BI_XLATE_DEST3, OML0_MAP_DEST);

		reg.write(DPIN96_BI::BI_XLATE_MASK4, OMNI_MAP_MASK);
		reg.write(DPIN96_BI::BI_XLATE_BASE4, OMH0_MAP_OFFS | 1);
		reg.write(DPIN96_BI::BI_XLATE_DEST4, OMH0_MAP_DEST);

		reg.write(DPIN96_BI::BI_XLATE_MASK5,  VMC_MAP_MASK);
		reg.write(DPIN96_BI::BI_XLATE_BASE5, VMC1_MAP_OFFS | 1);
		reg.write(DPIN96_BI::BI_XLATE_DEST5, VMC1_MAP_DEST);

		reg.write(DPIN96_BI::BI_XLATE_MASK6, OMNI_MAP_MASK);
		reg.write(DPIN96_BI::BI_XLATE_BASE6, OML1_MAP_OFFS | 1);
		reg.write(DPIN96_BI::BI_XLATE_DEST6, OML1_MAP_DEST);

		reg.write(DPIN96_BI::BI_XLATE_MASK8, OMNI_MAP_MASK);
		reg.write(DPIN96_BI::BI_XLATE_BASE8, OMH1_MAP_OFFS | 1);
		reg.write(DPIN96_BI::BI_XLATE_DEST8, OMH1_MAP_DEST);
	}
}

// Finalize the config (occurs 1 time object instance).
void DD1096BIModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	using namespace DMD_DPIN96::DMD;
	Core::PciDevice::InvokeToken protBus(hwc, getPciDevice(), "Plx8112Protect");
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getInstrBus());
	  
	if ((reg.read(DPIN96_BI::BI_XLATE_BASE1) == VMC0_MAP_OFFS) &&
	        (_state != Configured)) return; // Do not redo other than first time.

	reg.write(DPIN96_BI::BI_RST, 0x1); // Reset the board interface
	// NO Reads until delay finishes. Otherwise BI locks up.
	hwc.usDelay().wait(100000);	// Initiate a 100ms delay.

	setupMapping(reg);

	if (isAlive(hwc)) {
	        reg.setRegisterBus(getInstrBus());
		unsigned int designRev = reg.read(DPIN96_BI::BI_FW_REV); // Get the BI FPGA revision
		setFpgaDesignRev(_BI_Fpga, designRev, designRev); // Set the FPGA Design rev to allow for SW revision checking.
		Core::TesterBusIf testerBusIf;
		if (testerBusIf.getSystemConfiguratorName() == "PHX")
		        reg.write(DPIN96_BI::BI_TRG_BKPL,0xFF800000);
		_state = IsAlive;
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//-----------------------------------------------------------------------
// Reset from any condition.
void DD1096BIModule::selfReset(Core::HWContext &hwc)
{
	BusSM::selfReset(hwc);

	using namespace DMD_DPIN96::DMD;
	Core::Register &reg(hwc.getRegister());
	Core::PciDevice::InvokeToken protBus(hwc, getPciDevice(), "Plx8112Protect");
	reg.setRegisterBus(*_regBuses[0]);
	reg.write(DPIN96_IC::IC_DCM_SCRAM_CSR0, 0x8); // Reset IC MasterMode controller.
	reg.write(DPIN96_BI::BI_MASTER_MODE_CSR0, 0x8); // Reset BI MasterMode controller.
	Cosmos::MicroSecDelay::wait(reg.getTag(0).get());

	reg.write(DPIN96_IC::IC_DCM_SCRAM_CSR0,   0x2); // Disable MasterMode by default.
	reg.write(DPIN96_BI::BI_MASTER_MODE_CSR0, 0x0);
}

//-----------------------------------------------------------------------------
int DD1096BIModule::calcLegacyHwAddr(int hwaddr, int &legacyAddr)
{
	// Lookup based on defined windows: 
	// Mapping:                                   xlate table#
	//  0x000000 -  0x00ffff == BI      (  64K)     -
	//  0x080000 -  0x08ffff == VMC0    (  64K)     1
	//  0x100000 -  0x13ffff == ICSys   ( 256K)     2
	//  0x140000 -  0x14ffff == ICEep   (  64K)    11
	//  0x150000 -  0x15ffff == ICHA    (  64K)     7
	//  0x160000 -  0x16ffff == ICHB    (  64K)     9
	//  0x170000 -  0x17ffff == ICHC    (  64K)    10
	//  0x200000 -  0x2fffff == OMNI0-L (1024K)     3    # Full OMNI in L/H 1Meg pages.
	//  0x300000 -  0x3fffff == OMNI0-H (1024K)     4
	//  0x480000 -  0x48ffff == VMC1    (  64K)     5
	// * Reserve XLATE0 and Page 5 for pattern loader usage (backward compatible)
	//  0x600000 -  0x6fffff == OMNI1-L (1024K)     6
	//  0x700000 -  0x7fffff == OMNI1-H (1024K)     8
	//  ***********************
	//  0x800000 -  0xffffff ==  Legacy Page access to IC / VMC / OMNI 

	if (hwaddr <  OML0_MAP_OFFS) { // BI / VMC0 / IC area
		if (hwaddr <  ICEP_MAP_OFFS) { // BI / VMC0 / IC-SY area
			if (hwaddr <  VMC0_MAP_OFFS) { // BI
				legacyAddr = hwaddr;
				if (hwaddr == DMD_DPIN96::DMD::DPIN96_BI::BI_PAGE) return -2;  // trigger save page.
				return 0;
			}
			if (hwaddr <  ICSY_MAP_OFFS) { // VMC0
				legacyAddr = ((hwaddr & ~VMC_MAP_MASK) | VMC0_MAP_DEST) & 0x0ffffff;
				return (VMC0_MAP_DEST & 0xf000000) / 0x1000000;
			}
			// IC-Sys area.
			legacyAddr = ((hwaddr & ~ICSY_MAP_MASK) | ICSY_MAP_DEST) & 0x0ffffff;
			return (ICSY_MAP_DEST & 0xf000000) / 0x1000000;
		}
		if (hwaddr <  ICHB_MAP_OFFS) { // IC-EP / HA
			if (hwaddr <  ICHA_MAP_OFFS) { // IC-EP area
				legacyAddr = ((hwaddr & ~ICEP_MAP_MASK) | ICEP_MAP_DEST) & 0x0ffffff;
				return (ICEP_MAP_DEST & 0xf000000) / 0x1000000;
			}
			// IC-HA area
			legacyAddr = ((hwaddr & ~ICH_MAP_MASK) | ICHA_MAP_DEST) & 0x0ffffff;
			return (ICHA_MAP_DEST & 0xf000000) / 0x1000000;
		}
		if (hwaddr <  ICHC_MAP_OFFS) { // IC-HB area
			legacyAddr = ((hwaddr & ~ICH_MAP_MASK) | ICHB_MAP_DEST) & 0x0ffffff;
			return (ICHB_MAP_DEST & 0xf000000) / 0x1000000;
		}
		// IC-HC area
		legacyAddr = ((hwaddr & ~ICH_MAP_MASK) | ICHC_MAP_DEST) & 0x0ffffff;
		return (ICHC_MAP_DEST & 0xf000000) / 0x1000000;
	}
	if (hwaddr <  OML1_MAP_OFFS) { // OMNI0 / VMC1 / Sec5 area
		if (hwaddr <  VMC1_MAP_OFFS) { // OMNI-0 area
			if (hwaddr <  OMH0_MAP_OFFS) { // OMNI-0 Lo area
				legacyAddr = ((hwaddr & ~OMNI_MAP_MASK) | OML0_MAP_DEST) & 0x0ffffff;
				return (OML0_MAP_DEST & 0xf000000) / 0x1000000;
			}
			// OMNI-0 Hi area
			legacyAddr = ((hwaddr & ~OMNI_MAP_MASK) | OMH0_MAP_DEST) & 0x0ffffff;
			return (OMH0_MAP_DEST & 0xf000000) / 0x1000000;
		}
		if (hwaddr <  DMA5_MAP_OFFS) { 	// VMC1 area
			legacyAddr = ((hwaddr & ~VMC_MAP_MASK) | VMC1_MAP_DEST) & 0x0ffffff;
			return (VMC1_MAP_DEST & 0xf000000) / 0x1000000;
		}
		legacyAddr = hwaddr; // Must be Sec5 dma selection to get here. Pass thru.
		return -1;
	}
	if (hwaddr < LEGACY_HWADDR) { // OMNI1 area
		if (hwaddr <  OMH1_MAP_OFFS) { // OMNI-1 Lo area
			legacyAddr = ((hwaddr & ~OMNI_MAP_MASK) | OML1_MAP_DEST) & 0x0ffffff;
			return (OML1_MAP_DEST & 0xf000000) / 0x1000000;
		}
		// OMNI-1 Hi area
		legacyAddr = ((hwaddr & ~OMNI_MAP_MASK) | OMH1_MAP_DEST) & 0x0ffffff;
		return (OMH1_MAP_DEST & 0xf000000) / 0x1000000;
	}
	legacyAddr = hwaddr; // Must be legacy page access.
	return -1;
}

//---------------------------------------------------------------------------

