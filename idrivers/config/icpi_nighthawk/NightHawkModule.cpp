/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "NightHawkModule.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"

#include "registers/CPIN_ONLY.h"

using namespace LTXC;
using ICpiSupport::NightHawkModule;

namespace { 
    // NightHawk is a Xilinx Virtex 6 device.
	//                                  FpgaFamily Speed IBits IdCode UserCode ProgMask ProgExpect
	Core::JTagDevice::DevControl _xc6v130t("XC6V",   30,  10,  0x3c9,   0x3c8,   0x23,   0x21);
}

//-----------------------------------------------------------------------------
NightHawkModule::NightHawkModule(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus,
								 ICpiSupport::NightHawkPciFE::GpioLoadPort &ldPort):
    InstrumentModule(iInfo, "NightHawk"),
	_lcrfCode(iInfo, "LcrfCode", ldPort.getSpiBus(), 0x800000, 256, 5), // Limit to 5MHz
    _lcrfFpga(iInfo, getName(), _lcrfCode, &ldPort, false), // Xilinx FPGA use no inversion. 
    _myBus(rBus)
{
	registerFpga(_lcrfFpga);
	_lcrfFpga.setLoadDelay(20000000); // LCRF needs 20sec delay to configure the FPGA from flash.

	Phoenix::CpiRegBus &mir(static_cast<Phoenix::CpiRegBus&>(_myBus.wrappedBus()));
	/*_iStatusErr = mir.registerStatusItem("SDU::ERROR", Core::HwStatus::Error, STATUS, 
										 (STATUS_LBPS_ADC_ERR | STATUS_SEGCLK_LOCK | STATUS_CLK100_LOCK),
										 (STATUS_SEGCLK_LOCK | STATUS_CLK100_LOCK), true);

	// Our busy / info bits are registered without save (accessable by "name" lookup when/where needed).
	_iStatusHwBsy = mir.registerStatusItem("BUSY",  Core::HwStatus::Busy,  STATUS, STATUS_CAL_BUSY,    0,true);
	*/
}

NightHawkModule::~NightHawkModule()
{
}

//-----------------------------------------------------------------------------
void NightHawkModule::setJTagDev(Core::JTagDevice *jdev)
{
    if (jdev)
		_lcrfFpga.setJTagDevice(*jdev);
}

const Core::JTagDevice::DevControl &NightHawkModule::getJTagDevControl()
{
    // NightHawk is a Xilinx Virtex 6 device.
	return _xc6v130t;
}

Core::Eeprom *NightHawkModule::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Code") return &_lcrfCode;
	if (nameList && name.empty()) *nameList = "Code";
	return 0; 
}

//-----------------------------------------------------------------------
void NightHawkModule::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	// CPIn include SegBus IP module registers.

	/*	TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),1));
	using namespace Core::TestSupport;
	using namespace NightHawk; // NightHawk lived on Seg1 bus.
	rset.insert(RegisterObj(getInstrTypeInfo(), "NightHawk", 0xfffffff0, RegisterObj::DiagOnly,
							_myBus.getRegisterTable().getReg(NHK_DIAG1),
							&_myBus.getRegisterTable().getReg(NHK_DIAG2), sItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "NightHawk", 0xffffffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(NHK_DIAG2),
							&_myBus.getRegisterTable().getReg(NHK_DIAG1), sItr));
	*/
}

namespace {
	using namespace Core::TestSupport;

	enum {
		FPGA_DMA_CTRL = 0x104,
		FPGA_DMA_SADDR= 0x200,
		FPGA_DMA_LEN  = 0x204,
		AWG_DATA_PORT = 0x208,
		DIG_DATA_PORT = 0x20c };

	class NhkMemControl : public BaseHydControlReg {
		const RegisterObj _mPort;
		const RegisterObj _dAddr;
		const RegisterObj _dLen;
		const RegisterObj _dCtrl;

		~NhkMemControl() { } // Only deletable by destroy method.
	public:
		NhkMemControl(const RegisterObj &port, const RegisterObj &addr, const RegisterObj &len, const RegisterObj &ctrl):
			_mPort(port), _dAddr(addr), _dLen(len), _dCtrl(ctrl) { }

		unsigned int minAccessSize() const { return 2; } // Block size is 64 bits.
		unsigned int maxMemSize()    const { return 0xffffff; } // 24bit address.
		bool needsControlledWr(bool) const { return true; } // Needs controlled write.
		bool needsControlledRd(bool) const { return true; } // Needs controlled read.

		void initForTest(Core::Register &reg, unsigned int baseAddr, bool) const {
			_dCtrl.dataWrite(reg, 1);         // Reset the interface: upper/lower toggle = 0
			_dAddr.dataWrite(reg, baseAddr);  // set memaddr
		}
		unsigned int getWordAccessCount(Core::Register&, unsigned int, unsigned int wsize) const { 
			return wsize; 
		}

		void doControlledWr(Core::Register &reg, bool dmaReq, const Cosmos::ConstArrayOfInt &wdat) const { 
			_dLen .dataWrite(reg, wdat.size()*2); // set data len.
			_dCtrl.dataWrite(reg, ((_mPort.getAddr() == AWG_DATA_PORT)
								   ? 0x4    // Trigger Awg memory write.
								   : 0x2)); // Trigger Dig memory write.
			if (dmaReq)
				reg.dmaWrite(_mPort.getAddr(), wdat); // Trigger memory read operation 
			else 
				for(int i(0); i < wdat.size(); ++i) 
					_mPort.dataWrite(reg, wdat[i]);
		}
		void doControlledRd(Core::Register &reg, bool dmaReq, Cosmos::ArrayOfInt &rdat) const { 
			_dLen .dataWrite(reg, rdat.size()*2); // set data len.
			_dCtrl.dataWrite(reg, ((_mPort.getAddr() == AWG_DATA_PORT)
								   ? 0x10   // Trigger Awg memory read.
								   : 0x8)); // Trigger Dig memory read.
			if (dmaReq)
				reg.dmaRead(_mPort.getAddr(), rdat); // Trigger memory read operation 
			else 
				for(int i(0); i < rdat.size(); ++i) 
					rdat[i] = _mPort.dataRead(reg);
		}

	private: // Disallow copies of any kind.
		NhkMemControl(const NhkMemControl&);
		NhkMemControl &operator=(const NhkMemControl&);
	};
}

void NightHawkModule::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
    if (_myBus.getName(false) != "Seg1") return; // If CPIx (BigBus) version skip.

	Phoenix::TestSupport::SegBusRegRsrcIter *sbItr(new Phoenix::TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1));

	RegisterObj awgData(getInstrTypeInfo(), "NHK", 0x0000ffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(AWG_DATA_PORT), 0, sbItr);
	RegisterObj digData(getInstrTypeInfo(), "NHK", 0xffffffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(DIG_DATA_PORT), 0, sbItr);
	RegisterObj dmaAddr(getInstrTypeInfo(), "NHK", 0xffffffff, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						_myBus.getRegisterTable().getReg(FPGA_DMA_SADDR), 0, sbItr);
	RegisterObj dmaLen (getInstrTypeInfo(), "NHK", 0xffffffff, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						_myBus.getRegisterTable().getReg(FPGA_DMA_LEN), 0, sbItr);
	RegisterObj dmaCtrl(getInstrTypeInfo(), "NHK", 0xffffffff, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						_myBus.getRegisterTable().getReg(FPGA_DMA_CTRL), 0, sbItr);

	hset.insert(TestHydrant("AWG_MEM", awgData, new NhkMemControl(awgData, dmaAddr, dmaLen, dmaCtrl)));
	hset.insert(TestHydrant("DIG_MEM", digData, new NhkMemControl(digData, dmaAddr, dmaLen, dmaCtrl)));
}

bool NightHawkModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		alive = true;
		// FIXME ... should confirm write/read workds, to an FPGA register
		using namespace CPIN_ONLY::SEG1::CPIN; // Set to Segment1 fpga rev info..
		reg.setRegisterBus(_myBus);
		reg.write(FPGA_DIAG, 0xa382);  // Try to talk to NightHawk fpga regs.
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
void NightHawkModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	// Issue a reset on our external interface, Not the HW / Instrument itself.
	static_cast<Phoenix::CpiRegBus&>(_myBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

	bool alive(isAlive(hwc));
	if (!alive) // Try to bring back to life with a local board reset.
		for(int i(0); i<100; ++i) {
			Cosmos::MicroSecDelay::wait(250000); // Allow 25.sec for lcrf to come to life.
			// Issue a reset on our external interface, Not the HW / Instrument itself.
			static_cast<Phoenix::CpiRegBus&>(_myBus.wrappedBus()).resetExternalInterface(hwc.getRegister());
			if (alive = isAlive(hwc)) break;
		}

	if (alive) 
    {
            _state = IsAlive;
			Cosmos::MicroSecDelay::wait(25000000); // Allow 25 sec for lcrf peripherals to come to life.
    }
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;

	// Set the FPGA Design rev to allow for SW revision checking.
	//  Do this even if bad so rev is set as the hw presents it.
	using namespace CPIN_ONLY::SEG1::CPIN; // Set to our segment Bus.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_myBus);
	unsigned int designRev(reg.read(FPGA_REV));
	unsigned int   pureRev(designRev & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
	setFpgaDesignRev(_lcrfFpga, designRev, pureRev);
}

// Initalize the NightHawk (may occur multiple times after power-on).
void NightHawkModule::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
}

// Reset from any condition.
void NightHawkModule::selfReset(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_myBus);
	/*
	using namespace NightHawk::SEG1::NightHawk; // Set to Segment1-NightHawk register space.
	// Clear all events: Set Hardwire lbrd eventA/B to segEvent0/0.
	reg.write(EVNTO_CSR, (EVNTO_CSR_SEL0_WE  | EVNTO_CSR_SEL1_WE  |
						  EVNTO_CSR_OE0_WE   | EVNTO_CSR_OE1_WE   | 
						  EVNTO_CSR_DIAG0_WE | EVNTO_CSR_DIAG1_WE | EVNTO_CSR_DIAG_EN_WE));
	reg.write(EVNTI_CSR, (EVNTI_CSR_SEL0_WE | EVNTI_CSR_SEL1_WE |
						  EVNTI_CSR_SEL2_WE | EVNTI_CSR_SEL3_WE | 
						  EVNTI_CSR_SEL4_WE | EVNTI_CSR_SEL5_WE | 
						  EVNTI_CSR_SEL6_WE | EVNTI_CSR_SEL7_WE));
	reg.write(LB_CSR, (LB_CSR_HVAUTHZD_WE | // Disable all diag overrides.
					   LB_CSR_DUT_SITE_OVR_WE | 
					   LB_CSR_XMODE_WE |
					   LB_CSR_LBPRSNT_WE));
	reg.write(LBPS_CSR, (LBPS_CSR_PWR_ENA_WE | LBPS_CSR_PWR_ENA | // Re-able circuitBreak for lbrd power.
						 LBPS_CSR_PWR_EN_5V_WE  | LBPS_CSR_PWR_EN_M5V_WE | // Turn off all supplies.
						 LBPS_CSR_PWR_EN_5VR_WE | LBPS_CSR_PWR_EN_12V_WE |
						 LBPS_CSR_PWR_EN_15V_WE | LBPS_CSR_PWR_EN_M15V_WE | 
						 LBPS_CSR_PWR_EN_48V_WE));
	*/
	hwc.usDelay() |= reg.getTag(2000).get(); // post a 2ms wait after disabling power.

}

//-----------------------------------------------------------------------
bool NightHawkModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	return false; // Exit if no errs to process
	if (!_iStatusErr->isSet()) 
		return false; // Exit if no errs to process

	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	if (reg.isSimMode()) return false;

	/*
	using namespace NightHawk::SEG1::NightHawk; // Set to Segment1-NightHawk register space.
	reg.setRegisterBus(_myBus);

	unsigned int sduStat(reg.read(STATUS)); // Read the raw status.

	// Process Sdu error status.
	std::stringstream detail;
	detail<<"NightHawkERR(0x"<<std::hex<<sduStat<<std::dec<<"):";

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
	*/
	return true;
}


//-----------------------------------------------------------------------------
