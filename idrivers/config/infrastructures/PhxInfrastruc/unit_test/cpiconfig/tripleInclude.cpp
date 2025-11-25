#include "testerbus/hwaccess/HWContext.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "registers/THCTL.h"
#include "registers/SDU.h"

using namespace LTXC;

//----------------------------------------------------------------------------------
int access3THCTL(Core::HWContext &hwc)
{
	const Core::Resource &rsrc(hwc.getResource());
	Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
	if (!iBase) return -1;
	Core::Instrument &instr(iBase->getInstrument());

	Core::Register &reg(hwc.getRegister());	
	{ // Access Segment 0 register:
		reg.setRegisterBus(*instr.getBus().getRegBuses()[0]);
		reg.write(THCTL::SEG0::CPIN::SEG_DIAG, 0x12394);
		unsigned int rev1 = reg.read(THCTL::SEG0::CPIN::FPGA_REV);
		unsigned int val1 = reg.read(THCTL::SEG0::CPIN::SEG_DIAG);
		reg.write(THCTL::SEG0::CPIN::SEG_DIAG, 0xabcde);
		unsigned int rev2 = reg.read(THCTL::SEG0::CPIN::FPGA_REV);
		unsigned int val2 = reg.read(THCTL::SEG0::CPIN::SEG_DIAG);
		if ((rev1 != rev2) || (val1 != 0x12394) || (val2 != 0xabcde)) return 1;
	}

	{ // Access Segment 1 register:
		reg.setRegisterBus(*instr.getBus().getRegBuses()[1]);
		reg.write(THCTL::SEG1::CPIN::SEG_DIAG, 0xc259a);
		unsigned int rev1 = reg.read(THCTL::SEG1::CPIN::FPGA_REV);
		unsigned int val1 = reg.read(THCTL::SEG1::CPIN::SEG_DIAG);
		reg.write(THCTL::SEG1::CPIN::SEG_DIAG, 0x491b5);
		unsigned int rev2 = reg.read(THCTL::SEG1::CPIN::FPGA_REV);
		unsigned int val2 = reg.read(THCTL::SEG1::CPIN::SEG_DIAG);
		if ((rev1 != rev2) || (val1 != 0xc259a) || (val2 != 0x491b5)) return 2;
	}

	{ // Access Segment 2 register:
		reg.setRegisterBus(*instr.getBus().getRegBuses()[2]);
		reg.write(THCTL::SEG2::CPIN::SEG_DIAG, 0xd801b);
		unsigned int rev1 = reg.read(THCTL::SEG2::CPIN::FPGA_REV);
		unsigned int val1 = reg.read(THCTL::SEG2::CPIN::SEG_DIAG);
		reg.write(THCTL::SEG2::CPIN::SEG_DIAG, 0x65432);
		unsigned int rev2 = reg.read(THCTL::SEG2::CPIN::FPGA_REV);
		unsigned int val2 = reg.read(THCTL::SEG2::CPIN::SEG_DIAG);
		if ((rev1 != rev2) || (val1 != 0xd801b) || (val2 != 0x65432)) return 3;
	}


	{ // Access Segment 0 register:
		reg.setRegisterBus(*instr.getBus().getRegBuses()[0]);
		unsigned int val = reg.read(THCTL::SEG0::CPIN::SEG_DIAG);
		if (val != 0xabcde) return 4;
	}

	{ // Access Segment 1 register:
		reg.setRegisterBus(*instr.getBus().getRegBuses()[1]);
		unsigned int val = reg.read(THCTL::SEG1::CPIN::SEG_DIAG);
		if (val != 0x491b5) return 5;
	}

	{ // Access Segment 2 register:
		reg.setRegisterBus(*instr.getBus().getRegBuses()[2]);
		unsigned int val = reg.read(THCTL::SEG2::CPIN::SEG_DIAG);
		if (val != 0x65432) return 3;
	}
	return 0;
}

//----------------------------------------------------------------------------------
int access3SDU(Core::HWContext &hwc)
{
	const Core::Resource &rsrc(hwc.getResource());
	Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
	if (!iBase) return -1;
	Core::Instrument &instr(iBase->getInstrument());

	Core::Register &reg(hwc.getRegister());	
	{ // Access Segment 0 register:
		reg.setRegisterBus(*instr.getBus().getRegBuses()[0]);
		reg.write(SDU::SEG0::CPIN::SEG_DIAG, 0x12394);
		unsigned int rev1 = reg.read(SDU::SEG0::CPIN::FPGA_REV);
		unsigned int val1 = reg.read(SDU::SEG0::CPIN::SEG_DIAG);
		reg.write(SDU::SEG0::CPIN::SEG_DIAG, 0xabcde);
		unsigned int rev2 = reg.read(SDU::SEG0::CPIN::FPGA_REV);
		unsigned int val2 = reg.read(SDU::SEG0::CPIN::SEG_DIAG);
		if ((rev1 != rev2) || (val1 != 0x12394) || (val2 != 0xabcde)) return 1;
	}

	{ // Access Segment 1 register:
		reg.setRegisterBus(*instr.getBus().getRegBuses()[1]);
		reg.write(SDU::SEG1::CPIN::SEG_DIAG, 0xc259a);
		unsigned int rev1 = reg.read(SDU::SEG1::CPIN::FPGA_REV);
		unsigned int val1 = reg.read(SDU::SEG1::CPIN::SEG_DIAG);
		reg.write(SDU::SEG1::CPIN::SEG_DIAG, 0x491b5);
		unsigned int rev2 = reg.read(SDU::SEG1::CPIN::FPGA_REV);
		unsigned int val2 = reg.read(SDU::SEG1::CPIN::SEG_DIAG);
		if ((rev1 != rev2) || (val1 != 0xc259a) || (val2 != 0x491b5)) return 2;
	}

	{ // Access Segment 2 register:
		reg.setRegisterBus(*instr.getBus().getRegBuses()[2]);
		reg.write(SDU::SEG2::CPIN::SEG_DIAG, 0xd801b);
		unsigned int rev1 = reg.read(SDU::SEG2::CPIN::SBUS_CTL);
		unsigned int val1 = reg.read(SDU::SEG2::CPIN::SEG_DIAG);
		reg.write(SDU::SEG2::CPIN::SEG_DIAG, 0x65432);
		unsigned int rev2 = reg.read(SDU::SEG2::CPIN::SBUS_CTL);
		unsigned int val2 = reg.read(SDU::SEG2::CPIN::SEG_DIAG);
		if ((rev1 != rev2) || (val1 != 0xd801b) || (val2 != 0x65432)) return 3;
	}


	{ // Access Segment 0 register:
		reg.setRegisterBus(*instr.getBus().getRegBuses()[0]);
		unsigned int val = reg.read(SDU::SEG0::CPIN::SEG_DIAG);
		if (val != 0xabcde) return 4;
	}

	{ // Access Segment 1 register:
		reg.setRegisterBus(*instr.getBus().getRegBuses()[1]);
		unsigned int val = reg.read(SDU::SEG1::CPIN::SEG_DIAG);
		if (val != 0x491b5) return 5;
	}

	{ // Access Segment 2 register:
		reg.setRegisterBus(*instr.getBus().getRegBuses()[2]);
		unsigned int val = reg.read(SDU::SEG2::CPIN::SEG_DIAG);
		if (val != 0x65432) return 3;
	}
	return 0;
}

//----------------------------------------------------------------------------------
