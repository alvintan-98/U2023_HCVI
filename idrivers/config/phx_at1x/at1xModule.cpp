/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

#include "at1xModule.h" // 1st include to assure can compile standalone.
#include "config/phx_at1x/at1xAdcCal.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"    // for CpiRegisterBus
#include "at1xGlobals.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "at1xAdcTraining.h"
#include "support_lib/at1x_config_support/cal_data/at1xSi5338.h"

using namespace LTXC;
using namespace LTXC::PHX_AT1x;
using namespace Phoenix;
using namespace PHX_AT1x_INSTRUMENT;    // for AT1xModule

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
AT1xI2cBus::AT1xI2cBus(Cosmos::Mutex &mu, int pId, const std::string &name, Core::RegisterBus &bus):
    CpiI2c(mu, pId, name, bus)
{
    if ((pId < 0) || (pId > 0))
        COSMOS_THROW(Cosmos::RuntimeError, "AT1xI2cBus Illegal port", "");
}

//-----------------------------------------------------------------------
AT1xI2cBus::~AT1xI2cBus()
{
}

//-----------------------------------------------------------------------
unsigned int AT1xI2cBus::_calcFunc(unsigned int func)
{
    return func - SEG1::CPIN::I2C_CSR + SEG1::CHEZ::WF_I2C_CSR;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
AT1xModuleSection::AT1xModuleSection(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::JTagPort &jport) :
    InstrumentModule(iInfo, UTL_PHX_MODULE_AT1x + rBus.getName(false)),
    _myFpga(iInfo, UTL_PHX_MODULE_AT1x),
    _myBus(rBus),
    _serialBusMutex(__FILE__),
    _i2cWfmsBus0(_serialBusMutex, 0, "WfmsI2c_"+ rBus.getName(false), _myBus)
{
    registerFpga(_myFpga);
  
    // Construct our JTag chain.
    //  This jtag device handle is used to program the FPGA.
    // TODO:: Update the FPGA type (XC7K) to match STGPAT
    _myFpga.setJTagDevice(*new Core::JTagDevice(jport, getName(), 1, Core::JTagDevice::getControl("XC7K")));
    using namespace PHX_AT1x; // Set to our segment Bus.
    // TODO:: uncomment to register status item when needed
    CpiRegBus &mir(static_cast<CpiRegBus &>(_myBus.wrappedBus()));
    _iBdmsBusy = mir.registerStatusItem("BDMS_BUSY", Core::HwStatus::Busy, LTXC::PHX_AT1x::SEG1::CHEZ::STATUS, LTXC::PHX_AT1x::SEG1::CHEZ::STATUS_BDMS_BUSY, 0, true);
    _iWfmsBusy = mir.registerStatusItem("WFMS_BUSY", Core::HwStatus::Busy, LTXC::PHX_AT1x::SEG1::CHEZ::STATUS, LTXC::PHX_AT1x::SEG1::CHEZ::STATUS_WFMS_BUSY, 0, true);
    _iTDBusy   = mir.registerStatusItem("TD_DBUSY", Core::HwStatus::Busy, LTXC::PHX_AT1x::SEG1::CHEZ::STATUS, LTXC::PHX_AT1x::SEG1::CHEZ::STATUS_TD_DBUSY, 0, true);
    _iSWBusy   = mir.registerStatusItem("SW_BUSY", Core::HwStatus::Busy, LTXC::PHX_AT1x::SEG1::CHEZ::STATUS, LTXC::PHX_AT1x::SEG1::CHEZ::STATUS_SW_BUSY, 0, true);
    _isLinBusy = mir.registerStatusItem("LIN_BUSY", Core::HwStatus::Busy, LTXC::PHX_AT1x::SEG1::CHEZ::STATUS, LTXC::PHX_AT1x::SEG1::CHEZ::STATUS_LIN_BUSY, 0, true);
}

//-----------------------------------------------------------------------
AT1xModuleSection::~AT1xModuleSection()
{
}

//-----------------------------------------------------------------------
void AT1xModuleSection::finalizeConstruction()
{
    getInstrInfo().getInstr().getBus().registerI2cBus(_i2cWfmsBus0);
}

//-----------------------------------------------------------------------
void AT1xModuleSection::addTestRegisters(Core::TestSupport::RegisterSet & /*rset*/) const
{
    // TODO:::Insert fpga section when PHX_AT1x.h is ready
}

//-----------------------------------------------------------------------
void AT1xModuleSection::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
    // TODO:: 16 channels per segment iter
}

// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
//--------------------------------------------------------------------------
bool AT1xModuleSection::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    bool alive(false);
    if (hwc.isSimMode()) {
        alive = true;
    } else if (_state >= Configured) {
        Core::Register &reg(hwc.getRegister());
        using namespace PHX_AT1x::SEG1::CPIN; // Set to Segment1 fpga rev info..
        reg.setRegisterBus(_myBus);
        unsigned int hwr3 = reg.read(PHX_AT1x::SEG1::CHEZ::STATUS);
        reg.write(FPGA_DIAG, 0xa382);         // Try to talk to FPGA fpga regs.
        unsigned int hwr1 = reg.read(FPGA_REV);
        unsigned int dbg1 = reg.read(FPGA_DIAG);
        reg.write(FPGA_DIAG, 0xdb91);
        unsigned int hwr2 = reg.read(FPGA_REV);
        unsigned int dbg2 = reg.read(FPGA_DIAG);
        alive = ((hwr1 == hwr2) &&
                 (hwr3 != 0xdeadbad1) && 
                 ((dbg1 & 0xffff) == 0xa382) &&
                 ((dbg2 & 0xffff) == 0xdb91));
    }
    if (str) *str << getStateString(alive);
    return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void AT1xModuleSection::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (_state != Configured) return; // Do no redo other than first time.
    // Issue a reset on our external interface, Not the HW / Instrument itself.
    Core::Register &reg(hwc.getRegister());
    static_cast<CpiRegBus &>(_myBus.wrappedBus()).resetExternalInterface(reg);

    if (isAlive(hwc)) {
        _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
        reg.setRegisterBus(_myBus);
        using namespace PHX_AT1x::SEG1::CPIN; // Set to our segment Bus.
        unsigned int designRev(reg.read(FPGA_REV));
        unsigned int pureRev(designRev & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
        setFpgaDesignRev(_myFpga, designRev, pureRev);
    }
    else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
        _state = ConfigError;
}

//-----------------------------------------------------------------------
// Initalize the FPGA (may occur multiple times after power-on).
void AT1xModuleSection::selfInit(Core::HWContext &hwc)
{
    using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

    if (!hwc.isSimMode())  {
        Core::Register &reg(hwc.getRegister());
     
        Core::Resource rsrc(_myBus.getRsrcId());
        reg.setResource(rsrc);
        // Put all rsrc to DUT_safe_mode
        reg.write(SW_DUT_CONNECT, SW_DUT_CONNECT_DUT_SAFE_WE | SW_DUT_CONNECT_DUT_SAFE);

        // set default settling time to 5000us
        unsigned int settlingTime = 5000;  
        reg.write(BD_RAIL_PWR_SW_TIME, BD_RAIL_PWR_SW_TIME_VAL_WE | ((settlingTime << BD_RAIL_PWR_SW_TIME_VAL_OFFSET) & BD_RAIL_PWR_SW_TIME_VAL));

        // Reset Segbus Interface to attach to FPGA, Issue a reset on our external interface, Not the HW / Instrument itself.
        static_cast<CpiRegBus &>(_myBus.wrappedBus()).resetExternalInterface(reg);

        reg.setRegisterBus(_myBus);
        Si5338(_myBus).init();
        LTXC::Cosmos::MicroSecDelay(350e3).wait();
        WFMS_ADC(reg, 0).train();
        WFMS_ADC(reg, 1).train();
        // need to calibrate ADC after the training
        AT1xAdcCal::getInstance()->setIsAdcTraining(true);
    }
    selfReset(hwc);
}

//-----------------------------------------------------------------------
// Reset from any condition.
void AT1xModuleSection::selfReset(Core::HWContext &hwc)
{
    //using namespace PHX_AT1x::SEG1::CHEZ;

    //Core::Register &reg(hwc.getRegister());
    //reg.setRegisterBus(_myBus);
    // TODO:: Need to fill up later when the hw's init setup procedure is ready 

}

//-----------------------------------------------------------------------
// Returns true is an error was detected
bool AT1xModuleSection::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{

    // TODO:: Need to fill up later when the status bits are ready 
    bool retVal = true;
    return retVal;
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
