/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "SampleBoard.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "SampleBoardCalData.h"

//#include "registers/BoardName.h"
#include "registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::SampleInstr::BoardHW;

//-----------------------------------------------------------------------------
BoardHW::BoardHW(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::JTagPort &jport):
    InstrumentModule(iInfo, "BoardHW"),
    _myFpga(iInfo, getName()),
    _myBus(rBus)
{
	registerFpga(_myFpga);

    _myFpga.setJTagDevice
		(*new Core::JTagDevice(jport, getName(), 1, Core::JTagDevice::getControl("XC3S")));

	// TODO: ** Update read status from board HW. **
	using namespace CPIN_ONLY::SEG1::CPIN; // Set to FPGA register space.
	CpiRegBus &mir(static_cast<CpiRegBus&>(_myBus.wrappedBus()));
	// ** Replace with real status register / bit(s).
	// SBUS_STAT bit 29 pick as an unused bit simply to have a 
	//  dummy status bit to read that should always be 0.
	_iStatusErr = mir.registerStatusItem("MyName::ERROR", Core::HwStatus::Error,
										 SBUS_STAT, 0x20000000, 0, true);
}

BoardHW::~BoardHW()
{
}


//-----------------------------------------------------------------------
void BoardHW::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	// CPIn inserts FPGA_DIAG automatically.
	return;

	/*
	// Use basic segRsrc Iter for 1 register instance per FPGA.
	TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),1));
	using namespace CPIN_ONLY::SEG1; // Set to FPGA register space.
	rset.insert(RegisterObj(getInstrTypeInfo(), "FPGA", 0xfffffff0, RegisterObj::DiagOnly,
							_myBus.getRegisterTable().getReg(CPIN::FPGA_DIAG),
							&_myBus.getRegisterTable().getReg(CPIN::I2C_RD), sItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "FPGA", 0xffffffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(CPIN::I2C_RD),
							&_myBus.getRegisterTable().getReg(CPIN::FPGA_DIAG), sItr));
	*/
}

void BoardHW::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	// CPIn provides Remote SegBus LFSR automatically.
	return;
	/* 	// Use basic segRsrc Iter for 1 register instance per FPGA.
	TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),1));
	using namespace Core::TestSupport;
	using namespace CPIN_ONLY::SEG1; // Set to FPGA register space.
	// At a minimum include the SegBus remote Lfsr hydrant.
	RegisterObj lfsrDat(getInstrTypeInfo(), "FPGA",
						CPIN::SBUS_LFSR_SEED, RegisterObj::MemoryPort,
						_myBus.getRegisterTable().getReg(CPIN::SBUS_LFSR), 0, sItr);
	RegisterObj lfsrCsr(getInstrTypeInfo(), "FPGA", 0,
						RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						_myBus.getRegisterTable().getReg(CPIN::RSRC_MSK_P), 0, sItr);
	HydControlReg lfsrHyd(new Phoenix::TestSupport::CpiLfsrHydCtrlReg(lfsrDat, lfsrCsr, 
																	  CPIN::RSRC_MSK_P_SBUS_LFSR_ERR));
	hset.insert(TestHydrant("FPGA_LFSR", lfsrDat, lfsrHyd));
	*/
}
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool BoardHW::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		using namespace CPIN_ONLY::SEG1::CPIN; // Set to Segment1 fpga rev info..
		reg.setRegisterBus(_myBus);
		reg.write(FPGA_DIAG, 0xa382);  // Try to talk to FPGA fpga regs.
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
// Also sets the FPGA revisions for all FPGAs and CPLDs
void BoardHW::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	using namespace CPIN_ONLY::SEG1; // Set to our segment Bus.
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
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Initalize the FPGA (may occur multiple times after power-on).
void BoardHW::selfInit(Core::HWContext &hwc)
{
	using namespace LTXC :: Phoenix :: SampleInstr;
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			SampleBoardCalData &caldata(SampleBoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
		}
		catch (Cosmos::BaseException &exc) {
			std::cout<<std::endl
				<<"**** Warning: Failed to reference calData."<<std::endl
				<<" Instrument="<<getInstrInfo().getName()
				<<" Slot="<<getInstrInfo().getSlotId()
				<<", error:"<<exc.getErrorData().getDetail()
				<<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
}

// Reset from any condition.
void BoardHW::selfReset(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_myBus);

	/*
	using namespace SAMPLEBOARD::SEG1::MYFPGA; // Set to Segment1-FPGA register space.
	reg.write(STATUS, STATUS_ERRFLAGS); // Reset errors that could have occured during config setup.

	reg.write(EVNTO_CSR, (EVNTO_CSR_SEL0_WE  | EVNTO_CSR_SEL1_WE  |
						  EVNTO_CSR_OE0_WE   | EVNTO_CSR_OE1_WE   | 
						  EVNTO_CSR_DIAG0_WE | EVNTO_CSR_DIAG1_WE | EVNTO_CSR_DIAG_EN_WE));
	reg.write(BRD_CSR, (BRD_CSR_MODE_WE |
	                    BRD_CSR_MODEX));

	hwc.usDelay() |= reg.getTag(100).get(); // post a 100us to let reset set out.
	*/
}

//-----------------------------------------------------------------------
bool BoardHW::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	if (!_iStatusErr->isSet()) 
		return false; // Exit if no errs to process

	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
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


void BoardHW::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

void BoardHW::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------------------
