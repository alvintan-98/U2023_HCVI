//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPLD.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   DIUGHB CPLD Module
*/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hummingbird
#include "DIGHBCPLD.h"

// core
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"

// HBDIG XDB/Phoenix/derived registers.
#include "registers/HBDIG.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using DIGHB::DIGHBCPLD;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPLD methods
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPLD::DIGHBCPLD
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DIGHBCPLD::DIGHBCPLD(Core::InstrumentInfo& instr_info, Core::SPI_Bus& spi_bus, Core::RegisterBus& reg_bus, const XDB::RegisterTable &cpld_regs):
	InstrumentModule(instr_info, "DIGHBCPLD"),
	_spi_bus(spi_bus, reg_bus, "CPLD", 10, true, cpld_regs),
	_bus(_spi_bus.registerToBusManager()),
	_cpld(instr_info, getName()),
	_detectedSlot(-1)
{
	registerFpga(_cpld);

	if (Core::TesterBusIf().getSystemConfiguratorName() != "PHX") {
		using namespace HBDIG::CPLD;
		Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister()); 
		reg.setRegisterBus(_bus);
		_detectedSlot = reg.read(HBDCPLD::STATUS) & HBDCPLD::STATUS_SLOTID;
	}
	else 
		_detectedSlot = 28; // For Phx config, hardwire to 28 initially.  This will assure we are in the correct module.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPLD::isAlive
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool DIGHBCPLD::isAlive(Core::HWContext &hwc, std::ostream *str)
{
	bool alive(false);
	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_bus);
		using namespace HBDIG::CPLD;
		reg.write(HBDCPLD::FPGA_DIAG, 0xa382);
		unsigned int hwr1 = reg.read(HBDCPLD::FPGA_REV);
		unsigned int dbg1 = reg.read(HBDCPLD::FPGA_DIAG);
		reg.write(HBDCPLD::FPGA_DIAG, 0xdb91);
		unsigned int hwr2 = reg.read(HBDCPLD::FPGA_REV);
		unsigned int dbg2 = reg.read(HBDCPLD::FPGA_DIAG);
		alive = ((hwr1 == hwr2) && ((dbg1 & 0xffff) == 0xa382) && ((dbg2 & 0xffff) == 0xdb91));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPLD::finalizeConstruction
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBCPLD::finalizeConstruction(Core::JTagDevice *jdev)
{
	if (jdev)
		_cpld.setJTagDevice(*jdev);

	getInstrInfo().getInstr().getBus().registerRegBus(_bus);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPLD::configFinalize
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBCPLD::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode config_mode)
{
	if (_state == Configured) {
		if (isAlive(hwc)) {
			_state = IsAlive;
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(_bus);
			using namespace HBDIG::CPLD;
			unsigned int design_rev(reg.read(HBDCPLD::FPGA_REV));
			unsigned int pure_rev(design_rev & (HBDCPLD::FPGA_REV_MAJOR | HBDCPLD::FPGA_REV_MINOR));
			setFpgaDesignRev(_cpld, design_rev, pure_rev);
		}
		else if (_state != NeedsFpga)
			_state = ConfigError;
	}
}

bool DIGHBCPLD::determinePhxSlot()
{
	if (Core::TesterBusIf().getSystemConfiguratorName() == "PHX") {
		// Find our PhxXAdapter slot.
		std::string label("XADP-");
		std::string comment = getId().comment();
		unsigned int pos = comment.find(label);
		if (pos != std::string::npos) {
			std::string serial;
			for (unsigned int i = (pos+label.size()) ; i < comment.size() && isalnum(comment[i]) ; i++)
				serial += comment[i];
			if (!serial.empty()) {
				Core::Resource adapter("PHX_XAdapter");
				for (Core::SlotRsrcIter i_adapter(adapter) ; !i_adapter.atEnd() ; ++i_adapter) {
					const Core::InstrumentInfo &aInfo(i_adapter.getInstrInfo());
					if (aInfo.getId().serialNum() == serial) {
						_detectedSlot = aInfo.getSlotId();
						return true;
					}
				}
			}
		}
	}
	return false; // Not PHX system or not found, leave current assignment alone.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPLD::checkAndClearStatus
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//bool DIGHBCPLD::checkAndClearStatus(Core::TesterBus::ErrorStatus &error_status)
//{
//	if (_status_error->isSet()) 
//	{
//		Core::HWContext hwc;
//		Core::Register &reg(hwc.getRegister());
//		if (!reg.isSimMode()) 
//		{
//			reg.setRegisterBus(_bus);
//			unsigned int status = reg.read(STAT);
//			std::stringstream detail;
//			detail<<"DIGHBERR(0x"<<std::hex<<status<<std::dec<<"):";
//			//if (status & (STAT_ERR_MASK | STATUS_BUSY_MASK))
//			//	reg.write();
//			error_status.insertError(getSlotId(), 0x40000010, detail.str());
//		}
//	}
//	return false;
//}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPLD::getJTagDevControl
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const Core::JTagDevice::DevControl &DIGHBCPLD::getJTagDevControl()
{
	//return Core::JTagDevice::getControl("MAX2");
	// in U5.2 this is a standard device.  
	static Core::JTagDevice::DevControl *devC(new Core::JTagDevice::DevControl("MAX2",   10,  10,   0x006,  0x007, 0x3fb, 0x151)); // Altera MAX2 CPLD
	return *devC;
}

