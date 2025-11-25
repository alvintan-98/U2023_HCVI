//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PRISMCPLD.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   PRISM CPLD Module
*/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "PRISMCPLD.h"

#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

// PHX_PRISM XDB/Phoenix/derived registers.
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using namespace LTXC::PHX_PRISM;
using namespace PHX_PRISM::CPLD;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PRISMCPLD methods
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PRISMCPLD::PRISMCPLD
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
PRISMCPLD::PRISMCPLD(Core::InstrumentInfo& instr_info, Core::SPI_Bus& spi_bus, Core::RegisterBus& reg_bus, const XDB::RegisterTable &cpld_regs):
    InstrumentModule(instr_info, "PRISMCPLD"),
    _spi_bus(spi_bus, reg_bus, "CPLD", 1, true, cpld_regs),
    _bus(_spi_bus.registerToBusManager()),
    _cpld(instr_info, getName())
{
    registerFpga(_cpld);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PRISMCPLD::isAlive
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool PRISMCPLD::isAlive(Core::HWContext &hwc, std::ostream *str)
{
    bool alive(false);
    if (_state >= Configured) {
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_bus);
        using namespace PHX_PRISM::CPLD;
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
// PRISMCPLD::finalizeConstruction
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void PRISMCPLD::finalizeConstruction(Core::JTagDevice *jdev)
{
    if (jdev) {
        _cpld.setJTagDevice(*jdev);
        getInstrInfo().getInstr().getBus().registerRegBus(_bus);
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PRISMCPLD::configFinalize
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void PRISMCPLD::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode config_mode)
{
    if (_state == Configured) {
        if (isAlive(hwc)) {
            _state = IsAlive;
            Core::Register &reg(hwc.getRegister());
            reg.setRegisterBus(_bus);
            using namespace PHX_PRISM::CPLD;
            unsigned int design_rev(reg.read(HBDCPLD::FPGA_REV));
            unsigned int pure_rev(design_rev & (HBDCPLD::FPGA_REV_MAJOR | HBDCPLD::FPGA_REV_MINOR));
            setFpgaDesignRev(_cpld, design_rev, pure_rev);
        }
        else if (_state != NeedsFpga)
            _state = ConfigError;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PRISMCPLD::checkAndClearStatus
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool PRISMCPLD::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
    // No check and clear status at present
    return false;
}
