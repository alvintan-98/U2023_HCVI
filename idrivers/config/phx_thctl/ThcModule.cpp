/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ThcModule.h" // 1st include to assure can compile standalone.
#include "core/testerbus/manager/TesterBusIf.h"
#include "cosmos/cosmlib/numeric/EngValue.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "config/infrastructures/PhxInfrastruc/configurator/PciFabric.h"
#include "cosmos/cosmlib/string_util/OStreamFlags.h"
#include "ThctlImaFabric.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"

#include <iomanip>

using namespace LTXC;
using Phoenix::ThcModule;

namespace {
}

//--------------------------------------------------------------------------
ThcModule::ThcModule(Core::InstrumentInfo &iInfo, Core::RegisterBus &bus, bool isThctl3):
        InstrumentModule(iInfo, "THC"), _myBus(bus), _ldPort(_myBus), _myFpga(iInfo, getName(), _ldPort), _imaFabric(0),
	_thcLoadPort(getInstrInfo(), 20, _myBus),
	_codeFlash(0), // defined in constructor
	_spiFpga(0), // defined in constructor
	_isThctl3(isThctl3)
{ 
	registerFpga(_myFpga, true); // Force FLASH to load if the SRAM loads
	_myFpga.setLoadDelay(2000000); // 2 seconds Allows the system to reset from loss of TH READY

	if (_isThctl3)
		// iInfo,name,spi,size,pageSize,speed
		_codeFlash = new Core::SPI_FlashX25(getInstrInfo(), "CodeFlash", _thcLoadPort.getSpiBus(), 0x800000, 256, 5);
	else
		_codeFlash = new Core::SPI_FlashXilinx(getInstrInfo(), "CodeFlash", _thcLoadPort.getSpiBus(), 0x108000, 5);

	_spiFpga = new Core::SpiFlashFpga(getInstrInfo(), "THCFlash", *_codeFlash, &_thcLoadPort, false);
	registerFpga(*_spiFpga);

	using namespace THCTL::SEG2::THC;
	CpiRegBus &mir(static_cast<CpiRegBus&>(_myBus.wrappedBus()));
	// Usage notes for registerStatusItem:
	// Arg1:  status item name, must be unique for all drivers.
	// Arg2:  status item type (e.g. error flag, tag delay)
	// Arg3:  Register (function name)
	// Arg4:  Register bit-fields to look at
	// Arg5:  XOR mask (which bit-fields to invert when forming the status flag)
	// Arg6:  Whether the final one-bit status item should be active-high (true)
	// or active-low (false).
	// See section 3.9.1.1 of 
	// http://pdeng.ltxc.com/projects/Phoenix/Phase_3_-_Design./Engineering/FPGA/CPIn/Phx_CPIn_FS.doc
	// for further details.
	_iStatusErr = mir.registerStatusItem("THC::ERROR", Core::HwStatus::Error, TH_CSR, 
										 (TH_CSR_ERR8 | TH_CSR_ERR7 | TH_CSR_ERR6 |
										  TH_CSR_ERR5 | TH_CSR_ERR4 | TH_CSR_ERR3 |
										  TH_CSR_ERR2 | TH_CSR_ERR1 | TH_CSR_ERR0), 0,true);
	mir.registerStatusItem("THC::DC_BSY", Core::HwStatus::Busy, TH_CSR, 
										 (TH_CSR_BSY8 | TH_CSR_BSY7 | TH_CSR_BSY6 |
										  TH_CSR_BSY5 | TH_CSR_BSY4 | TH_CSR_BSY3 |
										  TH_CSR_BSY2 | TH_CSR_BSY1 | TH_CSR_BSY0), 0,true);

	// Our busy / info bits are registered without save (accessable by "name" lookup when/where needed).
	mir.registerStatusItem("REF50_BSY",  Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY9, 0,true);
	mir.registerStatusItem("DCSEQ4_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY8, 0,true);
	mir.registerStatusItem("DCSEQ3_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY7, 0,true);
	mir.registerStatusItem("DCSEQ2_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY6, 0,true);
	mir.registerStatusItem("DCSEQ1_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY5, 0,true);
	mir.registerStatusItem("DCSEQ0_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY4, 0,true);
	mir.registerStatusItem("DCNSEQ_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY3, 0,true);
	mir.registerStatusItem("DCDAC_BSY",  Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY2, 0,true);
	mir.registerStatusItem("DCADC_BSY",  Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY1, 0,true);
	mir.registerStatusItem("CALBUS_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY0, 0,true);
}

ThcModule::~ThcModule()
{
	if (_codeFlash)
		delete _codeFlash; // Proper cleanup
	_codeFlash = 0; // Avoid dangling pointer

	if (_spiFpga) 
		delete _spiFpga; // Proper cleanup
	_spiFpga = 0; // Avoid dangling pointer
}

void ThcModule::establishImaFabric(ThctlImaFabric &fab)
{ 
	_imaFabric = &fab; 
}

void ThcModule::setJTagDev(Core::JTagDevice *jdev) 
{
	if (jdev) _myFpga.setJTagDevice(*jdev);
}

const Core::JTagDevice::DevControl &ThcModule::getJTagDevControl(bool isThctl3)
{
	if (isThctl3)
		return *new Core::JTagDevice::DevControl("XC7S", 20,   6,    0x09,   0x08,  0x23,  0x21); // Xilinx Spartan 7 for THCTL3
	return Core::JTagDevice::getControl("XC3SAN"); // Xilinx Spartan 3AN for THCTL
}

//-----------------------------------------------------------------------
void ThcModule::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),2));
	using namespace Core::TestSupport;
	using namespace THCTL::SEG2; // THC in on Seg2 bus.
	// CPIn inserts FPGA_DIAG automatically.
	rset.insert(RegisterObj(getInstrTypeInfo(), "THC", 0xffffffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(THC::I2C_RD), 0, sItr));
}

void ThcModule::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	// CPIn provides Remote SegBus LFSR automatically.
}

//--------------------------------------------------------------------------
bool ThcModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		using namespace THCTL::SEG2; // Set to Segment1 access.
		reg.setRegisterBus(_myBus);
		reg.write(CPIN::FPGA_DIAG, 0x1523);	// Try to talk to EVS fpga regs.
		unsigned int hwr1 = reg.read(CPIN::FPGA_REV);
		unsigned int dbg1 = reg.read(CPIN::FPGA_DIAG);
		reg.write(CPIN::FPGA_DIAG, 0xace7);
		unsigned int hwr2 = reg.read(CPIN::FPGA_REV);
		unsigned int dbg2 = reg.read(CPIN::FPGA_DIAG);
		alive = ((hwr1 == hwr2) && 
				 ((dbg1 & 0xffff) == 0x1523) &&
				 ((dbg2 & 0xffff) == 0xace7));
		alive |= hwc.isSimMode();

		//The Tref ADC (AD7610) must be configured by Software after Power-up prior to initiating a Measure. 
		//The AD7610's Configuration register powers up in an 'unknown' state. The TREF's TH_DC_ADC register provides 
		//the fields for Configuring the ADC. It is fine to Configure & initiate the Convert with the same register 
		//write (Firmware automatically transfers configuration byte to ADC prior to initiating a Convert request) 
		using namespace THCTL::SEG2::THC; // Set to Segment2-THC register space.
		reg.write(TH_DC_ADC,TH_DC_ADC_CFG_WE | TH_DC_ADC_CFG |  //0x30000000  Initiate Configuration transfer to ADC
				 TH_DC_ADC_STRT_WE | TH_DC_ADC_STRT |          //0x C000000  Set Start bit
				 TH_DC_ADC_RNG_WE | TH_DC_ADC_RNG |            //0x 3800000  Set ADC Input Range: -10V to +10V
				 TH_DC_ADC_PD_WE  |                            //0x  400000  Set to 0 to Power up ADC
				 TH_DC_ADC_BIN_WE | TH_DC_ADC_BIN |            //0x  180000  Straight binary
				 TH_DC_ADC_CVT );                              //0x   20000  Start Convert Cycle
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Initialize for THC FPGA load.
void ThcModule::configInitialize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	// Disable event-link to the slots when THC is going away for (re)load.
	//  If not disabled, the PLL's on the CPI's will loose there clock
	//  and may enter a un-recoverable state, needing power-cycle/reload to correct.
	if (_imaFabric) {
	        _thcLoadPort.setSpiShadow(_imaFabric -> getPciFabric().getSlotSpi());
		if (cmode >= InstrumentConfig::Load) {
		        _imaFabric->disableEventLink(hwc);
			hwc.usDelay().wait();		// Wait for all slots before continuing.
		}
	}
	InstrumentModule::configInitialize(hwc, cmode);
}

// Finalize the config (occurs 1 time object instance).
void ThcModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	using namespace THCTL::SEG2; // Set to our segment Bus.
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
		setFpgaDesignRev(*_spiFpga, designRev, pureRev);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//-----------------------------------------------------------------------
bool ThcModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	if (!_iStatusErr->isSet()) 
		return false; // Exit if no errs to process

	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());

	using namespace THCTL::SEG2::THC; // Set to Segment2-THC register space.
	reg.setRegisterBus(_myBus);

	unsigned int thcStat(reg.read(TH_CSR)); // Read the raw status.

	// Process Thc error status.
	std::stringstream detail;
	detail<<"THCERR(0x"<<std::hex<<thcStat<<std::dec<<"):";

	if (thcStat & (TH_CSR_ERR8 |
				   TH_CSR_ERR5 |
				   TH_CSR_ERR4)) {
		if (thcStat & TH_CSR_ERR8) detail<<" CLK100";
		if (thcStat & TH_CSR_ERR5) detail<<" INT_DLL";
		if (thcStat & TH_CSR_ERR4) detail<<" NOT_RDY";
		//XXXX Need to issue local reset to board.
	}
	if (thcStat & TH_CSR_ERR7) {
		detail<<" DDS_I2C";
		reg.write(I2C_CSR, (I2C_CSR_COL_ERR |
							I2C_CSR_NAK_ERR |
							I2C_CSR_NSI_ERR |
							I2C_CSR_RD_ERR |
							I2C_CSR_WR_ERR));
	}
	if (thcStat & TH_CSR_ERR6) {
		detail<<" TSENSE_I2C";
		reg.write(TH_FAN_CSR, TH_FAN_CSR_TI2CF);
	}
	if (thcStat & (TH_CSR_ERR3 |
				   TH_CSR_ERR2)) {
		if (thcStat & TH_CSR_ERR3) detail<<" DCSWA";
		if (thcStat & TH_CSR_ERR2) detail<<" DCSEQ";
		reg.write(TH_DC_CSR, TH_DC_CSR_SEQERR_CLR);
	}
	if (thcStat & (TH_CSR_ERR1 |
				   TH_CSR_ERR0)) {
		if (thcStat & TH_CSR_ERR1) detail<<" FANCTL";
		if (thcStat & TH_CSR_ERR0) {
			int terr(reg.read(TH_FAN_CSR));
			Cosmos::BitMask emsk;
			if (terr & TH_FAN_CSR_TFAIL0) emsk += 0;
			if (terr & TH_FAN_CSR_TFAIL1) emsk += 1;
			if (terr & TH_FAN_CSR_TFAIL2) emsk += 2;
			if (terr & TH_FAN_CSR_TFAIL3) emsk += 3;
			if (terr & TH_FAN_CSR_TFAIL4) emsk += 4;
			if (terr & TH_FAN_CSR_TFAIL5) emsk += 5;
			if (terr & TH_FAN_CSR_TFAIL6) emsk += 6;
			if (terr & TH_FAN_CSR_TFAIL7) emsk += 7;
			if (terr & TH_FAN_CSR_TFAIL8) emsk += 8;
			if (terr & TH_FAN_CSR_TFAIL9) emsk += 9;
			detail<<" OVERTEMP("<<emsk<<")";
		}
		reg.write(TH_FAN_CSR, TH_FAN_CSR_RSTFAIL);
	}
	estat.insertError(getSlotId(), 0x40000010, detail.str());
	return true;
}

//--------------------------------------------------------------------------
void ThcModule::displayConfig(Core::HWContext &context, std::ostream &str, 
							  Core::ConfigDisplay::Flags flgs, const std::string &offsIn) const
{
	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG2::THC; // Set to Segment2-THC register space.
	reg.setRegisterBus(_myBus);
	int thMisc(reg.read(TH_MISC)); // Read the raw status.
	bool ext10M(thMisc & TH_MISC_CLK_SEL);
	bool ima0(getSlotId()<32);

	if (Cosmos::OStreamFlags::isXml(str)) {
		str <<offsIn<<"<Module>";
		if ((int) flgs & Core::ConfigDisplay::Id) {
			str << *this << ((ext10M)?"<ext10MHz/>":"<int10MHz/>");
			int ppre(str.precision());
			if (ima0)
				str<<"<ClkRef>"<<std::setprecision(-2)<<std::setw(1)
				   <<Cosmos::FrequencyValue(Core::TesterBusIf().getMasterClockFreq())
				   <<"</ClkRef>"<<std::setprecision(-2);
			str<<"<IsAlive>";
			isAlive(context, &str);
			str<<"</IsAlive>"<<std::endl<<offsIn;
		}
		else if ((int) flgs & Core::ConfigDisplay::Name)
		  str << *this << std::endl << offsIn;
		displayExtra(context, str, flgs, "");
		if (doesExist() && ((int) flgs & Core::ConfigDisplay::Fpgas))
			for(Core::FpgaList::const_iterator itr(getFpgaList().begin()); itr!=getFpgaList().end(); itr++)
							str << *(*itr);
		str <<"</Module>"<<std::endl;
		return;
	}

	std::string offs(offsIn);
	if ((int) flgs & Core::ConfigDisplay::Id) {
		str << offs << *this;
		if (ext10M) str << " 10Mhz=extern";
		if (ima0) {
			int ppre(str.precision());
			str<<" ClkRef="<<std::setprecision(-2)<<std::setw(1)
			   <<Cosmos::FrequencyValue(Core::TesterBusIf().getMasterClockFreq())
			   <<std::setprecision(ppre);
		}
		str<<" ";
		isAlive(context, &str);
		str << std::endl;
		offs += "  ";
	}
	else if ((int) flgs & Core::ConfigDisplay::Name) {
	  str << offs << *this << std::endl;
	  offs += "  ";
	}
	displayExtra(context, str, flgs, offs);
	if (doesExist() && ((int) flgs & Core::ConfigDisplay::Fpgas))
		for(Core::FpgaList::const_iterator itr(getFpgaList().begin()); itr!=getFpgaList().end(); itr++)
			str << offs << *(*itr) << std::endl;
}

//-----------------------------------------------------------------------------
