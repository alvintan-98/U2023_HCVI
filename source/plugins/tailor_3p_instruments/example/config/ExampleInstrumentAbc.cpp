#include "ExampleInstrumentAbc.h" // Assure can compile standalone

#include <algorithm>
#include "boost/lexical_cast.hpp"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/ResourceManager.h"
#include "instrument_generic/jtag/JTagDevice.h"

#include "SampleFpgaRegDefinition.h"

using DeveloperXyz::ExampleInstrAbc;

namespace {
    // Factory that creates our instrument ConfigDriver.
    //  NAME MUST match what is programmed into TailorModuleID on instrument.
    //  Use Unison 'ewrite' utility to program ID.
    LTXC::Tailor::TailorFactory<DeveloperXyz::ExampleInstrAbc> myFac("LTXC_PHX_TEXAMPLE");

    // Define how to talk to our FPGA's,  Info in FPGA vendor BSDL description file.
    const LTXC::Core::JTagDevice::DevControl fpga1TypeControl("XC7K" // Xilinx_Kintex7 fpga info.
                                                              , 30   // 30MHz JTag Speed.
                                                              , 6    // 6bit instruction length
                                                              , 0x09 // DeviceID instruction code
                                                              , 0x08 // UserData  instruction code
                                                              , 0x23 // Mask for IStatus.
                                                              , 0x21 // Expect Configured IStatus value
                                                              );

    const LTXC::Core::JTagDevice::DevControl fpga2TypeControl("EP3SL" // Altera Stratix III
                                                              , 33    // 33Hz JTag Speed.
                                                              , 10    // 10bit instruction length
                                                              , 0x006 // DeviceID instruction code
                                                              , 0x007 // UserData  instruction code
                                                              , 0x003 // Mask for IStatus.
                                                              , 0x001 // Expect Configured IStatus value
                                                              );
}

//-----------------------------------------------------------------------------
ExampleInstrAbc::ExampleInstrAbc(const LTXC::Core::InstrumentId &id, LTXC::Tailor::TailorHwInterface &hwif):
    TailorInstrModule(id, hwif),
    _fpga1(getInstrInfo(), "FPGA1"),
    _fpga2(getInstrInfo(), "FPGA2")
{
    registerFpga(_fpga1, true); // True = force nextFpga (fpga2) to be reloaded any time Fpga1 is loaded.
    registerFpga(_fpga2); 
}

ExampleInstrAbc::~ExampleInstrAbc()
{
}

void ExampleInstrAbc::finalizeConstruction()
{
    // Called at end of Instrument construction sequence allowing registration 
    //  and setup to be performed where the parent instrument object is usable.

    // Register JTag programming interface for FPGA's. 
    LTXC::Core::JTagPort &chain(getTailorHwInterface().getJTagPort(0));
    _fpga1.setJTagDevice(*new LTXC::Core::JTagDevice(chain, _fpga1.getName(), 0, fpga1TypeControl)); // First device in chain(0)
    _fpga2.setJTagDevice(*new LTXC::Core::JTagDevice(chain, _fpga2.getName(), 1, fpga2TypeControl)); // Second device in chain(1)
}

//-----------------------------------------------------------------------------
void ExampleInstrAbc::identifyUnisonIDrivers()
{
    // Nothing to do yet.
}

void ExampleInstrAbc::instantiateDrivers()
{
    // Nothing to do yet.
}

const std::string &ExampleInstrAbc::getInstallDir() const
{
	return myFac.findInstallDir();
}

const std::string &ExampleInstrAbc::getFactoryName() const
{
	return myFac.name();
}

//-----------------------------------------------------------------------------
int ExampleInstrAbc::getResourceSpaceSize() const
{
    return 4;  // Number of Hw channels we implement.
}

// Create the special Resource Groups for the instrument (slot).
void ExampleInstrAbc::createSpecialGroups()
{
    LTXC::Core::ResourceManager &rMgr(LTXC::Core::ResourceManager::Reference());

	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	std::string tailorBase("Slot");
	std::string hwtypeName(getName());
	if (std::string::npos != hwtypeName.find("PHX_"))
		hwtypeName.erase(0, 4);

	LTXC::Cosmos::BitMask iMsk;
	tailorBase += boost::lexical_cast<std::string>(getSlotId()) + "." + hwtypeName + "_";
    for(int i(0), j(getBaseRsrc()); i < getResourceSpaceSize(); ++i, ++j) {
        LTXC::Cosmos::BitMask tMsk;
        tMsk += j; // Assign our ResourceItem# 
        iMsk += j; // Grow mask for instrument.
        rMgr.createResourceGroup(tailorBase+boost::lexical_cast<std::string>(i+1), tMsk);
    }
    rMgr.growResourceGroup(hwtypeName, iMsk); // Assign to our Hwtype (grow across multiple slots)
}

//-----------------------------------------------------------------------------
bool ExampleInstrAbc::dutSafe(LTXC::Core::HWContext&)
{
    return true;  // FPGA's can be reloaded without affecting Dut safety (no Voltage Glitches).
}

void ExampleInstrAbc::configFinalize(LTXC::Core::HWContext &hwc, ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	// If the TopHat instrument uses the segbus from the ClipOn, then uncomment the following line.
	// getTailorHwInterface().enableRegBusInterface(hwc, true); // Enable segbus to TopHat

	if (isAlive(hwc)) {
        _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.

        LTXC::Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(getTailorHwInterface().getRegisterBus());

        using namespace ExampleInstr_ABC::MY_FPGA; // Set our Register namespace
        unsigned int designRev1(reg.read(FPGA_REV));
        unsigned int   pureRev1(designRev1 & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
        setFpgaDesignRev(_fpga1, designRev1, pureRev1);

        unsigned int designRev2(reg.read(FPGA2_REV));
        unsigned int   pureRev2(designRev2 & (FPGA2_REV_MAJOR | FPGA2_REV_MINOR));
        setFpgaDesignRev(_fpga2, designRev2, pureRev2);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//-----------------------------------------------------------------------------
// Status check methods:
bool ExampleInstrAbc::isAlive(LTXC::Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
        LTXC::Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(getTailorHwInterface().getRegisterBus());

        using namespace ExampleInstr_ABC::MY_FPGA; // Set our Register namespace
        reg.write(FPGA_DIAG, 0x5a82);  // Try to talk to segIP diag fpga regs.
        unsigned int hwr1 = reg.read(FPGA_REV);
        unsigned int dbg1 = reg.read(FPGA_DIAG);
        reg.write(FPGA_DIAG, 0xdb43);
        unsigned int hwr2 = reg.read(FPGA_REV);
        unsigned int dbg2 = reg.read(FPGA_DIAG);
        alive = ((hwr1 == hwr2) &&
                 ((dbg1 & 0xffff) == 0x5a82) &&
                 ((dbg2 & 0xffff) == 0xdb43));

        alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

bool ExampleInstrAbc::checkAndClearStatus(LTXC::Core::TesterBus::ErrorStatus &estat)
{
    LTXC::Core::HWContext hwc;
    LTXC::Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getTailorHwInterface().getRegisterBus());

    using namespace ExampleInstr_ABC::MY_FPGA; // Set our Register namespace
    int errMsk(MAIN_STATUS_OERR |
               MAIN_STATUS_ERR1 |
               MAIN_STATUS_ERR2 |
               MAIN_STATUS_ERR3 |
               MAIN_STATUS_ERR4);

    int errVal(reg.read(MAIN_STATUS) & errMsk);
    if (errVal == 0) 
        return false; // No errors detected.

    std::stringstream detail;
    detail<<"ERR(0x"<<std::hex<<errVal<<std::dec<<"):";
    // Add detail of error if desired (ideally no more than 20 characters).

    reg.write(MAIN_STATUS, errMsk); // Clear latched error status.

	estat.insertError(getSlotId(), LTXC::Core::TesterBus::ErrorStatus::WarnErr, detail.str());
    return true;
}

//-----------------------------------------------------------------------------
// Reset instrument to default conditions. Executes at program load / reload.
void ExampleInstrAbc::selfReset(LTXC::Core::HWContext &hwc)
{
    LTXC::Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getTailorHwInterface().getRegisterBus());

    using namespace ExampleInstr_ABC::MY_FPGA; // Set our Register namespace
    reg.write(SEQ_CONTROL, 0);
    reg.write(PIN_CTRL,    0);
}

//-----------------------------------------------------------------------------
