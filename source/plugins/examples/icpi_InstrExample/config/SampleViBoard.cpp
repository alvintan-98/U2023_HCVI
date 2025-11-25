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
#include "SampleViBoard.h" // 1st include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"

#include "SampleFpgaRegDefinition.h"

using DeveloperXyz::SampleViBoard;

namespace {
	// Our FPGA JTag chain has some other devices which need described.
	//  JTag dev control defines:                  Device  Max Clk Instr DevId  UserId  Status Good  
	//                                           Type Name  Speed  Bits  Code   Code     Mask  Expect
	LTXC::Core::JTagDevice::DevControl _xc6vDevCtl("XC6V",    30,   10,  0x3c9, 0x3c8,   0x23, 0x21);
	LTXC::Core::JTagDevice::DevControl _cpldDevCtl("MAX7K",   10,   10,  0x059, 0x007,   0x00, 0x00);
}

//-----------------------------------------------------------------------------
SampleViBoard::SampleViBoard(const LTXC::Core::InstrumentInfo &iInfo, LTXC::Core::RegisterBus &rBus, 
                             LTXC::Core::JTagPort &jport):
    InstrumentModule(iInfo, "ViBoard"),
	_myFpga(iInfo, "VIDEV"),
    _myBus(rBus)
{
	registerFpga(_myFpga);

	// Construct our JTag chain.  // Our fpga is a Xilinix Spartan 3, 
	//  This jtag device handle is used to program the FPGA.
    _myFpga.setJTagDevice(*new LTXC::Core::JTagDevice(jport, _myFpga.getName(), 1, _xc6vDevCtl));
	new LTXC::Core::JTagDevice(jport, "CPLD1", 2, _cpldDevCtl); // second device on chain.
	new LTXC::Core::JTagDevice(jport, "CPLD2", 3, _cpldDevCtl); // third device on chain.
}

SampleViBoard::~SampleViBoard()
{
}

//--------------------------------------------------------------------------
bool SampleViBoard::isAlive(LTXC::Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
		LTXC::Core::Register &reg(hwc.getRegister());
        using namespace DeveloperXyz::ExampleInstr_ABC;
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
void SampleViBoard::configFinalize(LTXC::Core::HWContext &hwc, LTXC::Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	// Issue a reset on our external interface, Not the HW / Instrument itself.
    static_cast<LTXC::Phoenix::CpiRegBus&>(_myBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
        using namespace DeveloperXyz::ExampleInstr_ABC;
		LTXC::Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		unsigned int designRev(reg.read(MY_FPGA::FPGA_REV));
		unsigned int   pureRev(designRev);
		setFpgaDesignRev(_myFpga, designRev, pureRev);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Initalize the FPGA (may occur multiple times after power-on).
void SampleViBoard::selfInit(LTXC::Core::HWContext &hwc)
{
	selfReset(hwc);
}

// Reset from any condition.
void SampleViBoard::selfReset(LTXC::Core::HWContext &hwc)
{
	LTXC::Core::Register &reg(hwc.getRegister());
    using namespace DeveloperXyz::ExampleInstr_ABC;
	reg.setRegisterBus(_myBus);  // Reset errors that could have occured during config setup.
	reg.write(MY_FPGA::MAIN_STATUS, (MY_FPGA::MAIN_STATUS_ERR1 |
									 MY_FPGA::MAIN_STATUS_ERR2 |
									 MY_FPGA::MAIN_STATUS_ERR3 |
									 MY_FPGA::MAIN_STATUS_ERR4));

	hwc.usDelay() |= reg.getTag(100).get(); // post a 100us to let reset set out.
}

//-----------------------------------------------------------------------
bool SampleViBoard::checkAndClearStatus(LTXC::Core::TesterBus::ErrorStatus &estat)
{
    
    using namespace DeveloperXyz::ExampleInstr_ABC;
	LTXC::Core::HWContext hwc;
	LTXC::Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_myBus);  // Reset errors that could have occured during config setup.
    int mainErrs(reg.read(MY_FPGA::MAIN_STATUS));
    if (mainErrs & (MY_FPGA::MAIN_STATUS_ERR1 |
                    MY_FPGA::MAIN_STATUS_ERR2 |
                    MY_FPGA::MAIN_STATUS_ERR3 |
                    MY_FPGA::MAIN_STATUS_ERR4)) {

        if (reg.isSimMode()) return false;

        //using namespace FPGA::SEG1::FPGA; // Set to Segment1-FPGA register space.
        unsigned int sduStat(0); //reg.read(STATUS)); // Read the raw status.
        // Process Sdu error status.
        std::stringstream detail;
        detail<<"BRDERR(0x"<<std::hex<<mainErrs<<std::dec<<"):";

        estat.insertError(getSlotId(), 0x40000010, detail.str());
        return true;
    }
    return false;
}


//-----------------------------------------------------------------------------------------
