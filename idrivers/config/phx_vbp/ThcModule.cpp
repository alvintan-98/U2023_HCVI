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
#include "cosmos/cosmlib/string_util/OStreamFlags.h"
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"

#include <iomanip>

using namespace LTXC;
using namespace PHX_VTAP;
using Phoenix::ThcModule;

namespace {
}

//--------------------------------------------------------------------------
ThcModule::ThcModule(Core::InstrumentInfo &iInfo, Core::RegisterBus &bus):
  InstrumentModule(iInfo, "VTMC_THC"), _myBus(bus)
{ 
	using namespace SEG2::VTMC;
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
	_iStatusErr = mir.registerStatusItem("THC::ERROR", Core::HwStatus::Error, TH_CSR, TH_CSR_ERR8, 0,true);
	mir.registerStatusItem("THC::DC_BSY", Core::HwStatus::Busy, TH_CSR, 
										 (TH_CSR_BSY9 | TH_CSR_BSY8 | TH_CSR_BSY7 | TH_CSR_BSY6 |
										  TH_CSR_BSY5 | TH_CSR_BSY4 | TH_CSR_BSY3 |
										  TH_CSR_BSY2 | TH_CSR_BSY1 | TH_CSR_BSY0), 0,true);

	// Our busy / info bits are registered without save (accessable by "name" lookup when/where needed).
	mir.registerStatusItem("DDS_BSY",  Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY9, 0,true);
	mir.registerStatusItem("DCSEQ4_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY8, 0,true);
	mir.registerStatusItem("DCSEQ3_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY7, 0,true);
	mir.registerStatusItem("DCSEQ2_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY6, 0,true);
	mir.registerStatusItem("DCSEQ1_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY5, 0,true);
	mir.registerStatusItem("DCSEQ0_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY4, 0,true);
	mir.registerStatusItem("DCNSEQ_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY3, 0,true);
	mir.registerStatusItem("DCDAC_BSY",  Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY2, 0,true);
	mir.registerStatusItem("DCADC_BSY",  Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY1, 0,true);
	mir.registerStatusItem("THCCALBUS_BSY", Core::HwStatus::Busy, TH_CSR, TH_CSR_BSY0, 0,true);
}

ThcModule::~ThcModule()
{
}

//-----------------------------------------------------------------------
void ThcModule::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),2));
	using namespace Core::TestSupport;
	// CPIn inserts FPGA_DIAG automatically.
	rset.insert(RegisterObj(getInstrTypeInfo(), "VTMC_THC", 0xffffffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(SEG2::VTMC::TH_I2C_RD), 0, sItr));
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
		using namespace SEG2; // Set to Segment2 access.
		reg.setRegisterBus(_myBus);
		reg.write(VTMC::FPGA_DIAG, 0x1523);	// Try to talk to THC regs.
		unsigned int hwr1 = reg.read(VTMC::FPGA_REV);
		unsigned int dbg1 = reg.read(VTMC::FPGA_DIAG);
		reg.write(VTMC::FPGA_DIAG, 0xace7);
		unsigned int hwr2 = reg.read(VTMC::FPGA_REV);
		unsigned int dbg2 = reg.read(VTMC::FPGA_DIAG);
		alive = ((hwr1 == hwr2) && 
				 ((dbg1 & 0xffff) == 0x1523) &&
				 ((dbg2 & 0xffff) == 0xace7));
		alive |= hwc.isSimMode();

		//The VTref ADC (AD7610) must be configured by Software after Power-up prior to initiating a Measure. 
		//The AD7610's Configuration register powers up in an 'unknown' state. The VTREF's TH_DC_ADC register provides 
		//the fields for Configuring the ADC. It is fine to Configure & initiate the Convert with the same register 
		//write (Firmware automatically transfers configuration byte to ADC prior to initiating a Convert request) 
		using namespace SEG2::VTREF; // Set to Segment2 access.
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

// Finalize the config (occurs 1 time object instance).
void ThcModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//-----------------------------------------------------------------------
bool ThcModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	return false;
}

//--------------------------------------------------------------------------
void ThcModule::displayConfig(Core::HWContext &context, std::ostream &str, 
							  Core::ConfigDisplay::Flags flgs, const std::string &offsIn) const
{
	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	using namespace SEG2::VTMC; // Set to Segment2-THC register space.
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
			for (int i(0);i < 3;i++) {
			  str<<"<Fan"<<i+1<<">"<<(reg.read(MC_TACHV0+i*4)*60)<<std::setw(1)<<"</Fan"<<i+1<<std::endl<<offsIn;
			}
		}
		else if ((int) flgs & Core::ConfigDisplay::Name)
		  str << *this << std::endl << offsIn;
		displayExtra(context, str, flgs, "");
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
		str<<" Fan Speed=(";
		for (int i(0);i < 3;i++) str<<((reg.read(MC_TACHV0+i*4)*15)/2)<<std::setw(1)<<((i<2) ? "," : ") RPM");
		str << std::endl;
		offs += "  ";
	}
	else if ((int) flgs & Core::ConfigDisplay::Name) {
	  str << offs << *this << std::endl;
	  offs += "  ";
	}
	displayExtra(context, str, flgs, offs);
}

//-----------------------------------------------------------------------------
