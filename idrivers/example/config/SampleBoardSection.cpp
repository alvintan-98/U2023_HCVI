/*******************************************************************\
* (c) Copyright 2011-2012, LTX-Credence Corporation                *
*   This Example Driver Reference Code includes Confidential,      *
*   Proprietary Information and is a trade secret of LTX-Credence. *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/
#include "SampleBoardSection.h" // 1st include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"

#include "SampleFpgaRegDefinition.h"

using namespace VENDORX; // For our code development.
using DMDX_INSTR_ABC::BrdHwSection;

namespace {
	// Our FPGA JTag chain has some other devices which need described.
	//  JTag dev control defines:                  Device  Max Clk Instr DevId  UserId  Status Good  
	//                                           Type Name  Speed  Bits  Code   Code     Mask  Expect
	LTXC::Core::JTagDevice::DevControl _xc6vDevCtl("XC6V",    30,   10,  0x3c9, 0x3c8,   0x23, 0x21);
	LTXC::Core::JTagDevice::DevControl _cpldDevCtl("MAX7K",   10,   10,  0x059, 0x007,   0x00, 0x00);

	std::string determineName(const std::string &busName) {
		return (busName[busName.size() -1] == '1') ? "LoChannels" : "HiChannels";
	}
}

//-----------------------------------------------------------------------------
BrdHwSection::BrdHwSection(const LTXC::Core::InstrumentInfo &iInfo, LTXC::Core::RegisterBus &rBus, 
						   LTXC::Core::JTagPort &jport):
    InstrumentModule(iInfo, determineName(rBus.getName(false))),
	_myFpga(iInfo, "myFpga"),
    _myBus(rBus)
{
	registerFpga(_myFpga);

	// Construct our JTag chain.  // Our fpga is a Xilinix Spartan 3, 
	//  This jtag device handle is used to program the FPGA.
    _myFpga.setJTagDevice(*new LTXC::Core::JTagDevice(jport, getName().substr(0,6), 1, _xc6vDevCtl));
	new LTXC::Core::JTagDevice(jport, "CPLD1", 2, _cpldDevCtl); // second device on chain.
	new LTXC::Core::JTagDevice(jport, "CPLD2", 3, _cpldDevCtl); // third device on chain.
}

BrdHwSection::~BrdHwSection()
{
}

//-----------------------------------------------------------------------
void BrdHwSection::addTestRegisters(LTXC::Core::TestSupport::RegisterSet &rset) const
{
	// CPIn defines Remote SegBusIP FPGA_DIAG register.

	using namespace LTXC::Core::TestSupport;
	const LTXC::XDB::RegisterInfo &pinData(_myBus.getRegisterTable().getReg(MY_FPGA::PIN_DATA));
	rset.insert(RegisterObj(getInstrTypeInfo(), "FPGA", MY_FPGA::PIN_DATA_VAL, RegisterObj::BasicTest,
							pinData, 0, new ModMaskRegRsrcIter(getInstrTypeInfo(),pinData.getRsrcs(),getName())));
}

void BrdHwSection::addTestHydrants(LTXC::Core::TestSupport::HydrantSet &hset) const
{
	// CPIn defines Remote SegBusIP LFSR automatically.

	using namespace LTXC::Core::TestSupport; // Limit hydrants to global items for speed testing.
	ModMaskRegRsrcIter *rItr(new ModMaskRegRsrcIter(getInstrTypeInfo(),"0",getName()));

	RegisterObj seqMem(getInstrTypeInfo(), "FPGA", MY_FPGA::SEQ_MEM_DATA, RegisterObj::MemoryPort, 
					   _myBus.getRegisterTable().getReg(MY_FPGA::SEQ_MEM), 0, rItr);
	RegisterObj seqPtr(getInstrTypeInfo(), "FPGA", MY_FPGA::SEQ_MEM_P_ADR,
					   RegisterObj::AddrPointer+RegisterObj::DoNotTest,
					   _myBus.getRegisterTable().getReg(MY_FPGA::SEQ_MEM_P), 0, rItr);
	HydControlReg seqHyd(new BasicMemAddrReg(seqPtr, MY_FPGA::SEQ_MEM_P_ADR));
	hset.insert(TestHydrant("FPGA_SEQMEM", seqMem, seqHyd));
}

//--------------------------------------------------------------------------
bool BrdHwSection::isAlive(LTXC::Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
		LTXC::Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		reg.write(MY_FPGA::FPGA_DIAG, 0xa382);  // Try to talk to FPGA fpga regs.
		unsigned int hwr1 = reg.read(MY_FPGA::FPGA_REV);
		unsigned int dbg1 = reg.read(MY_FPGA::FPGA_DIAG);
		reg.write(MY_FPGA::FPGA_DIAG, 0xdb91);
		unsigned int hwr2 = reg.read(MY_FPGA::FPGA_REV);
		unsigned int dbg2 = reg.read(MY_FPGA::FPGA_DIAG);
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
void BrdHwSection::configFinalize(LTXC::Core::HWContext &hwc, LTXC::Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	// Issue a reset on our external interface, Not the HW / Instrument itself.
	static_cast<LTXC::Phoenix::CpiRegBus&>(_myBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		LTXC::Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		unsigned int designRev(reg.read(MY_FPGA::FPGA_REV));
		unsigned int   pureRev(designRev);
		setFpgaDesignRev(_myFpga, designRev, pureRev);

		//----------------------------------------------------------------------------
		// ** Only create poller items if FPGA is alive.
		//-- Register named poller registers.  These are read about once every 500ns.
		//--  If multiple registers are read, each adds another 500ns to loop time.
		//--  multiple status checks from 1 register handled in 1 read cycle.
		// MainErr Global register read, HW rolls all bits into 1.
		_iMainErr  = _myBus.registerStatusItem
			(new LTXC::Core::HwRegisterStatus(_myBus.getRsrcId(), MY_FPGA::MAIN_STATUS, 
										  MY_FPGA::MAIN_STATUS_OERR, 
										  0, true, "MAIN_ERR", LTXC::Core::HwStatus::Error));

		// AnaSeq Error, AllRsrc wire-or read of all sequecers, 3 bits ored to 1 status item.
		_iAnaSeqErr  = _myBus.registerStatusItem 
			(new LTXC::Core::HwRegisterStatus(_myBus.getRsrcId(), MY_FPGA::ANASEQ_STATUS, 
											  (MY_FPGA::MAIN_STATUS_ERR1 | 
											   MY_FPGA::MAIN_STATUS_ERR2 |
											   MY_FPGA::MAIN_STATUS_ERR3),
											  0, true, "ANASEQ_ERR", LTXC::Core::HwStatus::Error));

		// DUT Alarm, AllRsrc wire-or read of all pins to 1 status item.
		_iDutAlarm = _myBus.registerStatusItem
			(new LTXC::Core::HwRegisterStatus(_myBus.getRsrcId(), MY_FPGA::PIN_STATUS, 
											  MY_FPGA::PIN_STATUS_ALARM,
											  0, true, "DUT_ALARM", LTXC::Core::HwStatus::Error));

		// Sequencer busy, AllRsrc wire-or read of all sequencers to 1 status item.
		_iSeqBusy = _myBus.registerStatusItem
			(new LTXC::Core::HwRegisterStatus(_myBus.getRsrcId(), MY_FPGA::ANASEQ_STATUS, 
											  MY_FPGA::ANASEQ_STATUS_BUSY,
											  0, true, "DUT_BUSY", LTXC::Core::HwStatus::Busy));

		// *** Adc busy is typically a noise event.  Only status monitor if this is 
		//     used in a pin-list type setup where busy covers a multi-sample / multi-pin 
		//     measurement sequence DO NOT mirror if each sample for each pin triggers busy.
		//_iAdcBusy = _myBus.registerStatusItem
		//(new LTXC::Core::HwRegisterStatus(_myBus.getRsrcId(), MY_FPGA::PIN_STATUS, 
		//MY_FPGA::PIN_STATUS_ADCBSY,
		//0, true, "ADC_BUSY", LTXC::Core::HwStatus::Busy));
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Initalize the FPGA (may occur multiple times after power-on).
void BrdHwSection::selfInit(LTXC::Core::HWContext &hwc)
{
	selfReset(hwc);
}

// Reset from any condition.
void BrdHwSection::selfReset(LTXC::Core::HWContext &hwc)
{
	LTXC::Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_myBus);  // Reset errors that could have occured during config setup.
	reg.write(MY_FPGA::MAIN_STATUS, (MY_FPGA::MAIN_STATUS_ERR1 |
									 MY_FPGA::MAIN_STATUS_ERR2 |
									 MY_FPGA::MAIN_STATUS_ERR3 |
									 MY_FPGA::MAIN_STATUS_ERR4));

	hwc.usDelay() |= reg.getTag(100).get(); // post a 100us to let reset set out.
}

//-----------------------------------------------------------------------
bool BrdHwSection::checkAndClearStatus(LTXC::Core::TesterBus::ErrorStatus &estat)
{
	if (!_iMainErr.valid()) return false;
	if (!_iMainErr->isSet() &&
		!_iAnaSeqErr->isSet() &&
		!_iDutAlarm->isSet())
		return false; // Exit if no errs to process

	LTXC::Core::HWContext hwc;
	LTXC::Core::Register &reg(hwc.getRegister());
	if (reg.isSimMode()) return false;

	reg.setRegisterBus(_myBus);

	//using namespace FPGA::SEG1::FPGA; // Set to Segment1-FPGA register space.
	unsigned int sduStat(0); //reg.read(STATUS)); // Read the raw status.

	// Process Sdu error status.
	std::stringstream detail;
	detail<<"BRDERR(0x"<<std::hex<<sduStat<<std::dec<<"):";

	/*	if ((sduStat ^ (STATUS_SEGCLK_LOCK | STATUS_CLK100_LOCK))
		& (STATUS_SEGCLK_LOCK | STATUS_CLK100_LOCK)) {
		if (!(sduStat & STATUS_SEGCLK_LOCK)) detail<<" SEGCLK";
		if (!(sduStat & STATUS_CLK100_LOCK)) detail<<" CLK100";
		//XXXX Need to issue local reset to board.
	}
	if (sduStat & STATUS_LBPS_ADC_ERR) {
		detail<<" LBPS_ADC_ERR";
		reg.write(STATUS, STATUS_LBPS_ADC_ERR);
		} */
	estat.insertError(getSlotId(), 0x40000010, detail.str());
	return true;
}


//-----------------------------------------------------------------------------------------
