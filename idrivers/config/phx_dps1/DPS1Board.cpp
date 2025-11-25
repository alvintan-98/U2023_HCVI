/****************************************************************************\
* (c) Copyright 2015-2017, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
#include <cmath>
#include "DPS1Board.h" // 1st include to assure can compile standalone.
#include "DPS1Globals.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"

//#define DPS1_TRACE_INIT_RESET
//#define DPS1_DEBUG_TIME
#define DPS1_USE_XDB_POWER_FACTORS

#ifdef DPS1_DEBUG_TIME
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
#endif

using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;
using Phoenix::DPS1Board;

namespace {
  bool skipResetStatusCheck = !!::getenv("DPS1_SKIP_RESET_STATUS_CHECK");  // set this flag to skip reporting of non-zero status reg content @ end of board reset
  bool skipIsinkTimeoutCheck = !!::getenv("DPS1_SKIP_ISINK_TIMEOUT_CHECK");  // set this flag when working with boards that don't have correct isink engaged detection circuitry & firmware
  bool isProtoBoard = !!::getenv("DPS1_PROTO_BOARD");  // set this flag when working with proto boards that only have 2 channels

  unsigned const DPS1_KDAC_REF_RESET_CMD(0x230000);
  unsigned const DPS1_KDAC_TH_DAC_CODE_DEFAULT(0xFFu);
  double const DPS1_VDAC_R6V_MAX_VOUT(6.094755);  // for the 6V range
  double const DPS1_VDAC_R6V_MIN_VOUT(0.0);  // for the 6V range
  double const DPS1_VDAC_NUM_CODES(65536.0);
  double const DPS1_VDAC_R6V_LSB((DPS1_VDAC_R6V_MAX_VOUT - DPS1_VDAC_R6V_MIN_VOUT) / (DPS1_VDAC_NUM_CODES-1));  // for the 6V range
  double const DPS1_VDAC_RESET_V(0.0);  // 0V
  unsigned const DPS1_DAC_V_REF_VAL_RESET(((DPS1_VDAC_RESET_V - DPS1_VDAC_R6V_MIN_VOUT) / DPS1_VDAC_R6V_LSB) + 0.5);  // DAC Code for 0V in the 6V range
  double const DPS1_IDAC_MAX_IOUT(8.0);
  double const DPS1_IDAC_MIN_IOUT(0.0);
  double const DPS1_IDAC_NUM_CODES(65536.0);
  double const DPS1_IDAC_LSB((DPS1_IDAC_MAX_IOUT - DPS1_IDAC_MIN_IOUT) / (DPS1_IDAC_NUM_CODES-1));
  double const DPS1_IDAC_RESET_I(10.0e-3);  // 10mA
  unsigned const DPS1_DAC_I_REF_VAL_RESET(((DPS1_IDAC_RESET_I - DPS1_IDAC_MIN_IOUT) / DPS1_IDAC_LSB) + 0.5);  // DAC Code for 10mA
  int const DPS1_POWER_CALC_TIME(static_cast<int>(ceil((20.0 / 50.0e6) * 1e6)));  // rounded up value to 1uS
  // Meas Config Busy depends on power calculation/validity determination time + time to serialize data to the channels + overhead + settling time
  int const usTimeoutMaxMeasCfgBusy(DPS1_POWER_CALC_TIME + (5 * MAX_RESOURCES_PER_BOARD_DPS1) + 3 + 148); // 148.0 = slowest ADC Filter time (10 tau) + (worst case of CBIT Switch Busy, ADC Meas Type Busy, ADC MIRange Busy) + guardband(10% of 135us)
  int const DPS1_ADC_IO_TIME((1 * MAX_RESOURCES_PER_BOARD_DPS1) + usTimeoutMaxMeasCfgBusy + 4);  // time for an input range change to show up on the output = (1us MUX switching time per ch) + settling time + (4us ADC sample time)
  int const DPS1_DAC_CAL_CORRECT_TIME(static_cast<int>(ceil((20.0 / 50.0e6) * 1e6)));  // rounded up value to 1uS (per step loop)
  int const DPS1_DAC_UPDATE_TIME(static_cast<int>(ceil(((20.0 / 50.0e6) + (20.0 / 50.0e6) + (36.0 / 12.5e6)) * 1e6)));  // Power Calculation (~20 cycles @ 50MHz) + Cal Correct Time (~20 cycles @ 50MHz) + Send Data to DAC Time (36 cycles @ 12.5MHz) converted to microseconds
  int const DPS1_DAC_SLEW_RATE(20);  // 20uS per stepping of DAC output by the F/W
  int const DPS1_DAC_CODES_PER_STEP(DAC_V_SLEW_VAL_RESET);
  int const DPS1_SEND_DAC_DATA_MAX_TIME(static_cast<int>(ceil(((4.0 + (4.0 + 16.0 + 12.0)) / 12.5e6) * 1e6)) + DPS1_DAC_SLEW_RATE);  // ~4 clocks of overhead + (4 bits addr + 16 bits data + 12 bits pad) @ 12.5MHz in microseconds
  int const DPS1_SLEW_RATE_MAX_DURATION(static_cast<int>(ceil(DPS1_VDAC_NUM_CODES / DPS1_DAC_CODES_PER_STEP) * DPS1_SEND_DAC_DATA_MAX_TIME));
  int const DPS1_DAC_SETTLE_TIME(8);  // AD5065 Output Voltage Settling Time Spec (max = 8us)
  int const DPS1_ISINK_CONTROL_LOOP_SETTLE_TIME(5000);  // SPR 167292 - Isink control loop settling time guardbanded to 8.5 time constants (5ms)
  int const usTimeoutMaxPowerCalcBusy(static_cast<int>(ceil(((20.0 * 5 * MAX_RESOURCES_PER_BOARD_DPS1) / 50.0e6) * 1e6))); // (~20 cycles @ 50MHz) + guardband(recalc time for all 5 factors for all channels)
  int const usTimeoutMaxIDacBusy(static_cast<int>(ceil((usTimeoutMaxPowerCalcBusy + DPS1_DAC_CAL_CORRECT_TIME + DPS1_SEND_DAC_DATA_MAX_TIME + DPS1_DAC_SETTLE_TIME) * 1.5)));
  int const usTimeoutMaxVDacBusy(usTimeoutMaxIDacBusy + static_cast<int>(ceil(DPS1_SLEW_RATE_MAX_DURATION * 1.5)));
  int const usTimeoutMaxKDacBusy(7 * MAX_RESOURCES_PER_BOARD_DPS1); // (5us+guardband) * max number of channels
  int const usTimeoutMaxGangSWBusy(500);  // 500us
  int const usTimeoutMaxOutConBusy(10); // (2us = single channel PowerCalcBusy + MAX4533C T_on(max=1000ns))
  int const usTimeoutMaxCalSWBusy(25); //Measured at 18us 

#ifdef DPS1_USE_XDB_POWER_FACTORS
int const DPS1_DAC_I_ADJ_VAL_RESET (DAC_I_ADJ_VAL_RESET);
int const DPS1_VOH_VAL_RESET       (VOH_VAL_RESET);
int const DPS1_PRES_8A_VAL_RESET   (PRES_8A_VAL_RESET);
int const DPS1_PRES_2A_VAL_RESET   (PRES_2A_VAL_RESET);
int const DPS1_PRES_LT2A_VAL_RESET (PRES_LT2A_VAL_RESET);
int const DPS1_PWR_LIMIT_VAL_RESET (PWR_LIMIT_PWR_LIMIT_RESET);
#else
int const DPS1_DAC_I_ADJ_VAL_RESET (0x05C3);
int const DPS1_VOH_VAL_RESET       (0x1F81);
int const DPS1_PRES_8A_VAL_RESET   (0x0143);
int const DPS1_PRES_2A_VAL_RESET   (0x0576);
int const DPS1_PRES_LT2A_VAL_RESET (0x2FE2);
int const DPS1_PWR_LIMIT_VAL_RESET (0x39828DFC);
#endif
}

//-----------------------------------------------------------------------------
DPS1Board::DPS1Board(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::JTagPort &chain):
  InstrumentModule(iInfo, "DPS1"),
  hHog(iInfo, "HHog"),
  myBus(rBus)
{
  registerFpga(hHog);

  // Construct our JTag chain. // Our fpga is a Xilinx Spartan 6.
  // This jtag device handle is used to program the FPGA.
  hHog.setJTagDevice(*new Core::JTagDevice(chain, hHog.getName(), 1, Core::JTagDevice::getControl("XC6S")));

  using namespace PHX_DPS1::SEG1::HHOG; // Set to HHOG FPGA register space.
  CpiRegBus &mir(static_cast<CpiRegBus &>(myBus.wrappedBus()));

  //-------------------------------------------------------------------------
  //-- Register named poller registers. These are read about once every 500ns.
  //-- If multiple registers are read, each adds another 500ns to loop time.
  //-- multiple status checks from 1 register handled in 1 read cycle.
  iConnectBusy   = mir.registerStatusItem("CONNECT_BUSY",   Core::HwStatus::Busy,  STATUS, STATUS_OUT_CON_BUSY,    0, true);
  iCalSWBusy     = mir.registerStatusItem("CAL_SW_BUSY",    Core::HwStatus::Busy,  STATUS, STATUS_CAL_SW_BUSY,     0, true);
  iCalSWPending  = mir.registerStatusItem("CAL_SW_PENDING", Core::HwStatus::Busy,  STATUS, STATUS_CAL_SW_PENDING,  0, true);
  iGangSWBusy    = mir.registerStatusItem("GANG_SW_BUSY",   Core::HwStatus::Busy,  STATUS, STATUS_GANG_CFG_BUSY,   0, true);
  iMeasBusy      = mir.registerStatusItem("MEAS_BUSY",      Core::HwStatus::Busy,  STATUS, STATUS_MEAS_CSR_BUSY,   0, true);
  iMeasArmed     = mir.registerStatusItem("MEAS_ARMED",     Core::HwStatus::Busy,  STATUS, STATUS_MEAS_CSR_ARM,    0, true);
  iMeasCfgBusy   = mir.registerStatusItem("MEAS_CFG_BUSY",  Core::HwStatus::Busy,  STATUS, STATUS_MEAS_SW_BUSY,    0, true);
  iDacBusy       = mir.registerStatusItem("DAC_BUSY",       Core::HwStatus::Busy,  STATUS, STATUS_DAC_CSR_BUSY,    0, true);
  iDacRngBusy    = mir.registerStatusItem("DAC_RNG_BUSY",   Core::HwStatus::Busy,  STATUS, STATUS_DAC_RNG_BUSY,    0, true);
  iTrigStatus    = mir.registerStatusItem("TRIGGER_STATUS", Core::HwStatus::Error, STATUS, STATUS_TRIG_ERR,        0, true);
  iPowerCalcBusy = mir.registerStatusItem("POWER_BUSY",     Core::HwStatus::Busy,  STATUS, STATUS_PWR_CAL_BUSY,    0, true);
  iPowerAlarm    = mir.registerStatusItem("POWER_ALARM",    Core::HwStatus::Error, PWR_CSR, PWR_CSR_PWR_OVLD_ALM,  0, true);
  iPowerError    = mir.registerStatusItem("POWER_ERROR",    Core::HwStatus::Error, STATUS, STATUS_PWR_SENSE_ERR,   0, true);
  iClampIStatus  = mir.registerStatusItem("ICLAMP_STATUS",  Core::HwStatus::Error, STATUS, STATUS_ICLAMP_ALARM,    0, true);
  iKDacBusy      = mir.registerStatusItem("KDAC_BUSY",      Core::HwStatus::Busy,  STATUS, STATUS_KELVIN_DAC_BUSY, 0, true);
  iKelvinStatus  = mir.registerStatusItem("KELVIN_STATUS",  Core::HwStatus::Error, STATUS, STATUS_KELVIN_ALARM,    0, true);
  iDacSerAct     = mir.registerStatusItem("DAC_SER_ACT",    Core::HwStatus::Busy,  STATUS, STATUS_DAC_SER_ACT,     0, true);
  iMeasErr       = mir.registerStatusItem("MEAS_ERR",       Core::HwStatus::Error, STATUS, STATUS_MEAS_CSR_ERR,    0, true);
  iSinkBusy      = mir.registerStatusItem("ISINK_BUSY",     Core::HwStatus::Busy,  STATUS, STATUS_ISNK_ENGAGED,    0, true);
  iMeasOverflow  = mir.registerStatusItem("MEAS_OVERFLOW",  Core::HwStatus::Error, MEAS_CSR, MEAS_CSR_OF,          0, true);
}

DPS1Board::~DPS1Board()
{
}

//-----------------------------------------------------------------------
void DPS1Board::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
  using namespace Core::TestSupport;
  // No capture register thus no need to add any extra HHOG register test here
  // The register CPIN::FPGA_DIAG is already covered in CPInativeModule.cpp.
}

void DPS1Board::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
  using namespace Core::TestSupport;
  using namespace PHX_DPS1::SEG1::HHOG; // Set to FPGA register space.
  // Use basic per-resource (0-15) Iter 
  TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1));

  // The Lfsr hydrant CPIN::SBUS_LFSR is already covered in CPInativeModule.cpp.
  RegisterObj hhogDat(getInstrTypeInfo(), "HHOG", MDAT_DAT, RegisterObj::MemoryPort,
                      myBus.getRegisterTable().getReg(MDAT), 0, sItr);

  RegisterObj hhogPtr(getInstrTypeInfo(), "HHOG", MDAT_P_PTR, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
                      myBus.getRegisterTable().getReg(MDAT_P), 0, sItr);

  HydControlReg hhogHyd(new BasicMemAddrReg(hhogPtr, MDAT_P_PTR));
  hset.insert(TestHydrant("HHOG_CAPT", hhogDat, hhogHyd));
}

//--------------------------------------------------------------------------
bool DPS1Board::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  bool alive(false);
  if (_state >= Configured) {
    Core::Register &reg(hwc.getRegister());
    using namespace PHX_DPS1::SEG1::CPIN; // Set to Segment1 fpga rev info
    reg.setRegisterBus(myBus);
    reg.write(FPGA_DIAG, 0xa382); // Try to talk to FPGA fpga regs
    unsigned int hwr1 = reg.read(FPGA_REV);
    unsigned int dbg1 = reg.read(FPGA_DIAG);
    reg.write(FPGA_DIAG, 0xdb91);
    unsigned int hwr2 = reg.read(FPGA_REV);
    unsigned int dbg2 = reg.read(FPGA_DIAG);
    alive = ((hwr1 == hwr2) &&
             ((dbg1 & 0xffff) == 0xa382) &&
             ((dbg2 & 0xffff) == 0xdb91));
  }
  if (str) *str << getStateString(alive);
  return alive || hwc.isSimMode();
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void DPS1Board::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (_state != Configured) return; // Do no redo other than first time.

  Core::Register &reg(hwc.getRegister());

  // Issue a reset on our external interface, Not the HW / Instrument itself.
  static_cast<CpiRegBus &>(myBus.wrappedBus()).resetExternalInterface(reg);
  
  if (isAlive(hwc)) {
    _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
    using namespace PHX_DPS1::SEG1; // Set to Segment1 fpga rev info..
    reg.setRegisterBus(myBus);
    unsigned int designRev(reg.read(CPIN::FPGA_REV));
    unsigned int pureRev(designRev & (CPIN::FPGA_REV_MAJOR | CPIN::FPGA_REV_MINOR));
    setFpgaDesignRev(hHog, designRev, pureRev);
  }
  else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
    _state = ConfigError;
}

// Initialize the FPGA registers following a CPI initiated reset of the FPGA and external devices
// (may occur multiple times after power-on).
void DPS1Board::selfInit(Core::HWContext &hwc)
{
#ifdef DPS1_TRACE_INIT_RESET
  std::cout<<"DPS1Board::selfInit(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
  selfReset(hwc);
}

// Reset from any condition.
void DPS1Board::selfReset(Core::HWContext &hwc)
{
#ifdef DPS1_TRACE_INIT_RESET
  std::cout<<"DPS1Board::selfReset(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
#ifdef DPS1_DEBUG_TIME
  Cosmos::CpuTickTime time0;
#endif
  Core::Register &reg(hwc.getRegister());
  Core::Resource statusRsrc(myBus.getRsrcId());
  reg.setResource(statusRsrc); // Talk to all channels
  using namespace PHX_DPS1::SEG1::HHOG;

#ifdef HH_PERFORM_HARD_RESET
  // Presumes FPGA is in its default/reset state,  e.g. after a CPIn local reset was performed
  // TODO - Modify only those registers that need to be changed to something other than the FPGA default/reset values
#else // Use the Soft Reset algorithm
  unsigned int clearClampAlarmDelay_us(250);  // Prior to Isink control loop settling time being introduced this value was 2860.
                                              // At values of 125 or less, kelvin alarms are reported on the first run of cmiService following a power cycle.
  char *tmp = getenv("DPS1_DEBUG_CLEAR_CLAMP_ALARM_DELAY");
  if ( (NULL != tmp) && ('\0' != *tmp) )
    clearClampAlarmDelay_us = static_cast<unsigned int>(strtoul(tmp, NULL, 10));

  // Abort any armed or active measurement
  {
    reg.write(MEAS_CSR, (MEAS_CSR_MEAS_ERR | MEAS_CSR_OF | MEAS_CSR_TRIG_ERR | MEAS_CSR_MEAS_TRIG_MODE_WE | MEAS_CSR_ABORT | MEAS_CSR_HWTRIG_EN_WE));
    //reg.waitForTag(reg.getTag(2)); // It seems 1280ns delay due to the MEAS_CSR_ABORT is not needed here
  }

  // Set default current clamp (ISrc = 10mA) before disconnecting and changing VDAC to avoid potential damage and clamp alarm
  reg.write(DAC_I_REF, DAC_I_REF_VAL_WE | ((DPS1_DAC_I_REF_VAL_RESET << DAC_I_REF_VAL_OFFSET) & DAC_I_REF_VAL));

  // Disconnect Outputs
  {
    reg.write(DPS_CTRL, (DPS_CTRL_OUTPUT_CONNECT_WE | ((DPS_CTRL_OUTPUT_CONNECT_RESET << DPS_CTRL_OUTPUT_CONNECT_OFFSET) & DPS_CTRL_OUTPUT_CONNECT)));
    // wait for CONNECT_BUSY to be de-asserted
    Phoenix::CpiStatusPooler status(hwc, "CONNECT_BUSY");
    // segRsrcTimedOut has same lifetime as status
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(statusRsrc, usTimeoutMaxOutConBusy));
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Waiting for disconnect command completion for Slot(" << getSlotId() << ")";
      COSMOS_THROW(Cosmos::RuntimeError, "Disconnect timeout", msg.str());
    }
    reg.setResource(statusRsrc); // restore setup to talk to all channels
  }

  // Disable Voltage Slewing
  reg.write(DAC_V_SLEW, DAC_V_SLEW_EN_WE);

  // Disable Power Calculations
  reg.write(PWR_CSR, PWR_CSR_PWR_CAL_EN_WE);

  // Disable Cal Bypass and set default Vrange (6v)
  // CAL registers were inited by caldata handler
  reg.write(DAC_CSR, ((DAC_CSR_CAL_BYPASS_MODE_WE | ((DAC_CSR_CAL_BYPASS_MODE_RESET << DAC_CSR_CAL_BYPASS_MODE_OFFSET) & DAC_CSR_CAL_BYPASS_MODE)) |
                      (DAC_CSR_DAC_RNG_WE | ((DAC_CSR_DAC_RNG_RESET << DAC_CSR_DAC_RNG_OFFSET) & DAC_CSR_DAC_RNG))));

  // Set default voltage (0v) and wait for the Isink monitor control loop to settle
  reg.write(DAC_V_REF, DAC_V_REF_VAL_WE | ((DPS1_DAC_V_REF_VAL_RESET << DAC_V_REF_VAL_OFFSET) & DAC_V_REF_VAL));
  hwc.usDelay().wait(reg.getTag(DPS1_ISINK_CONTROL_LOOP_SETTLE_TIME).get());

  // Enable ISINK
  reg.write(DPS_CTRL, (DPS_CTRL_ISNK_DISABLE_WE | ((DPS_CTRL_ISNK_DISABLE_RESET << DPS_CTRL_ISNK_DISABLE_OFFSET) & DPS_CTRL_ISNK_DISABLE)));

  // Disable Ganging
  {
    reg.write(GANG_CFG_SET, (GANG_CFG_SET_D15 | GANG_CFG_SET_D14 | GANG_CFG_SET_D13 | GANG_CFG_SET_D12 |
                             GANG_CFG_SET_D11 | GANG_CFG_SET_D10 | GANG_CFG_SET_D9  | GANG_CFG_SET_D8  |
                             GANG_CFG_SET_D7  | GANG_CFG_SET_D6  | GANG_CFG_SET_D5  | GANG_CFG_SET_D4  |
                             GANG_CFG_SET_D3  | GANG_CFG_SET_D2  | GANG_CFG_SET_D1  | GANG_CFG_SET_D0)
              );
    reg.write(GANG_CFG_CLR, (GANG_CFG_CLR_D29 | GANG_CFG_CLR_D28 |
                             GANG_CFG_CLR_D27 | GANG_CFG_CLR_D26 | GANG_CFG_CLR_D25 | GANG_CFG_CLR_D24 |
                             GANG_CFG_CLR_D23 | GANG_CFG_CLR_D22 | GANG_CFG_CLR_D21 | GANG_CFG_CLR_D20 |
                             GANG_CFG_CLR_D19 | GANG_CFG_CLR_D18 | GANG_CFG_CLR_D17 | GANG_CFG_CLR_D16)
              );
    // Wait for the GANG_CFG_BUSY bit to be clear
    Phoenix::CpiStatusPooler status(hwc, "GANG_SW_BUSY");
    // segRsrcTimedOut has same lifetime as status
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(statusRsrc, usTimeoutMaxGangSWBusy));
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Waiting for Gang Config completion for Slot(" << getSlotId() << ")";
      COSMOS_THROW(Cosmos::RuntimeError, "Gang Config timeout", msg.str());
    }
    reg.setResource(statusRsrc); // restore setup to talk to all channels
  }

  // Disconnect from Cal Bus
  reg.write(CAL_CONNECT, CAL_CONNECT_EN_WE | ((CAL_CONNECT_EN_RESET << CAL_CONNECT_EN_OFFSET) & CAL_CONNECT_EN));

  // Reset Cal Switches
  {
    // Reset all 32 cal support switches (2 registers, with WE bits), then write
    // the PROG bit to flush the changes out to the switches.
    // The reset state for all switches in CAL_SW_LO and CAL_SW_HI is 0, and the
    // WE bits are always in the odd-numbered bit positions, as of functional
    // spec v0.28.  This avoids having to shift and mask a value for each
    // individual bitfield.  For these two registers, 0xAAAAAAAA means "enable
    // all WE bits, and set all data bits to zero."
    reg.write(CAL_SW_LO,  0xAAAAAAAA);  // bits 15:14 are reserved
    reg.write(CAL_SW_HI,  0xAAAAAAAA);  // bits 19:18 are reserved
    reg.write(CAL_SW_CSR, (CAL_SW_CSR_HIGH_EN_WE | ((CAL_SW_CSR_HIGH_EN_RESET << CAL_SW_CSR_HIGH_EN_OFFSET) & CAL_SW_CSR_HIGH_EN)) | CAL_SW_CSR_PROG);
    // wait for CAL_SW_BUSY to be de-asserted
    Phoenix::CpiStatusPooler status(hwc, "CAL_SW_BUSY");
    // segRsrcTimedOut has same lifetime as status
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(statusRsrc, usTimeoutMaxCalSWBusy));
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Waiting for CAL switch connection settling times for Slot(" << getSlotId() << ")";
      COSMOS_THROW(Cosmos::RuntimeError, "CAL SWITCH timeout", msg.str());
    }
    reg.setResource(statusRsrc); // restore setup to talk to all channels
  }

  // Set Power Calculation constants
  // DAC_I_ADJ, VOH, PRES_8A, PRES_2A, PRES_LT2A, PWR_LIMIT
#ifndef DPS1_USE_XDB_POWER_FACTORS
  std::cout << "NOTE - DPS1Board::selfReset(Slot " << getSlotId() << ") is using experimental power factors, not XDB defined values!" << std::endl;
#endif
  reg.write(DAC_I_ADJ, DAC_I_ADJ_VAL_WE | ((DPS1_DAC_I_ADJ_VAL_RESET << DAC_I_ADJ_VAL_OFFSET) & DAC_I_ADJ_VAL));
  reg.write(VOH, VOH_VAL_WE | ((DPS1_VOH_VAL_RESET << VOH_VAL_OFFSET) & VOH_VAL));
  reg.write(PRES_8A, PRES_8A_VAL_WE | ((DPS1_PRES_8A_VAL_RESET << PRES_8A_VAL_OFFSET) & PRES_8A_VAL));
  reg.write(PRES_2A, PRES_2A_VAL_WE | ((DPS1_PRES_2A_VAL_RESET << PRES_2A_VAL_OFFSET) & PRES_2A_VAL));
  reg.write(PRES_LT2A, PRES_LT2A_VAL_WE | ((DPS1_PRES_LT2A_VAL_RESET << PRES_LT2A_VAL_OFFSET) & PRES_LT2A_VAL));
  reg.write(PWR_LIMIT, (DPS1_PWR_LIMIT_VAL_RESET << PWR_LIMIT_PWR_LIMIT_OFFSET) & PWR_LIMIT_PWR_LIMIT);

  // Set default MEAS_CONFIG & DPS_CTRL
  {
    // Set default Filter to Bypass equivalent value (not the F/W default value)
    // Use 8V range by default for Measure Voltage
    reg.write(MEAS_CONFIG, (MEAS_CONFIG_IDDQ_FET_SW_WE | ((MEAS_CONFIG_IDDQ_FET_SW_RESET << MEAS_CONFIG_IDDQ_FET_SW_OFFSET) & MEAS_CONFIG_IDDQ_FET_SW) |
                            MEAS_CONFIG_ADC_IFILT_WE | ((/*MEAS_CONFIG_ADC_IFILT_RESET*/ 1 << MEAS_CONFIG_ADC_IFILT_OFFSET) & MEAS_CONFIG_ADC_IFILT) |
                            MEAS_CONFIG_MEAS_SRC_CAL_WE | ((MEAS_CONFIG_MEAS_SRC_CAL_RESET << MEAS_CONFIG_MEAS_SRC_CAL_OFFSET) & MEAS_CONFIG_MEAS_SRC_CAL) |
                            MEAS_CONFIG_MEAS_SRC_VI_WE | ((MEAS_CONFIG_MEAS_SRC_VI_RESET << MEAS_CONFIG_MEAS_SRC_VI_OFFSET) & MEAS_CONFIG_MEAS_SRC_VI) |
                            MEAS_CONFIG_MEAS_VRNG_WE | ((/*MEAS_CONFIG_MEAS_VRNG_RESET*/ 1 << MEAS_CONFIG_MEAS_VRNG_OFFSET) & MEAS_CONFIG_MEAS_VRNG) |
                            MEAS_CONFIG_MEAS_IRNG_WE | ((MEAS_CONFIG_MEAS_IRNG_RESET << MEAS_CONFIG_MEAS_IRNG_OFFSET) & MEAS_CONFIG_MEAS_IRNG)));
    // Default MI range is 2A, so HRNG FET SW should be on
    reg.write(DPS_CTRL, (DPS_CTRL_IDDQ_EN_WE     | ((DPS_CTRL_IDDQ_EN_RESET << DPS_CTRL_IDDQ_EN_OFFSET) & DPS_CTRL_IDDQ_EN)) |
                        (DPS_CTRL_HRNG_FET_SW_WE | ((/*DPS_CTRL_HRNG_FET_SW_RESET*/ 1 << DPS_CTRL_HRNG_FET_SW_OFFSET) & DPS_CTRL_HRNG_FET_SW)));
  }

  // Enable voltage slewing
  {
    reg.write(DAC_V_SLEW, (DAC_V_SLEW_EN_WE | ((DAC_V_SLEW_EN_RESET << DAC_V_SLEW_EN_OFFSET) & DAC_V_SLEW_EN) |
                           DAC_V_SLEW_VAL_WE | ((DAC_V_SLEW_VAL_RESET << DAC_V_SLEW_VAL_OFFSET) & DAC_V_SLEW_VAL)));
    // wait for DAC BUSY to be de-asserted
    Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY,DAC_RNG_BUSY");
    // segRsrcTimedOut has same lifetime as status
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(statusRsrc, usTimeoutMaxVDacBusy));
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Waiting for voltage and current clamp DAC changes for Slot(" << getSlotId() << ")";
      COSMOS_THROW(Cosmos::RuntimeError, "DAC timeout", msg.str());
    }
    reg.setResource(statusRsrc); // restore setup to talk to all channels
  }

  // Reset Kelvin Alarm elements
  {
    // initialize Kelvin DAC's to reset SPI_ERR and use internal reference of 4.096V
    reg.write(KDAC_CFG, (KDAC_CFG_SPI_ERR | KDAC_CFG_SPI_WE | ((0 << KDAC_CFG_SPI_CS_SEL_OFFSET) & KDAC_CFG_SPI_CS_SEL) |
                         ((DPS1_KDAC_REF_RESET_CMD << KDAC_CFG_SPI_CMD_OFFSET) & KDAC_CFG_SPI_CMD)));

    // wait for SPI_CMD_BUSY to be de-asserted
    Phoenix::CpiStatusPooler status(hwc, "KDAC_BUSY");
    // segRsrcTimedOut has same lifetime as status
    Core::Resource const &cs0segRsrcTimedOut(status.appendWaitAndCheckTimeout(statusRsrc, usTimeoutMaxKDacBusy));
    if (cs0segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Waiting for CS0 REF SPI command completion for Slot(" << getSlotId() << ")";
      COSMOS_THROW(Cosmos::RuntimeError, "KDAC timeout", msg.str());
    }

    if ( !isProtoBoard ) {
      reg.setResource(statusRsrc); // restore setup to talk to all channels

      reg.write(KDAC_CFG, (KDAC_CFG_SPI_ERR | KDAC_CFG_SPI_WE | ((1 << KDAC_CFG_SPI_CS_SEL_OFFSET) & KDAC_CFG_SPI_CS_SEL) |
          ((DPS1_KDAC_REF_RESET_CMD << KDAC_CFG_SPI_CMD_OFFSET) & KDAC_CFG_SPI_CMD)));

      // wait for SPI_CMD_BUSY to be de-asserted
      Core::Resource const &cs1segRsrcTimedOut(status.appendWaitAndCheckTimeout(statusRsrc, usTimeoutMaxKDacBusy));
      if (cs1segRsrcTimedOut.any()) {
        std::ostringstream msg;
        msg << "Waiting for CS1 REF SPI command completion for Slot(" << getSlotId() << ")";
        COSMOS_THROW(Cosmos::RuntimeError, "KDAC timeout", msg.str());
      }
    }

    reg.setResource(statusRsrc); // restore setup to talk to all channels

    // default KDAC Threshold should be maximum value 0xFF
    reg.write(KDAC_TH, KDAC_TH_DAC_CODE_WE | ((DPS1_KDAC_TH_DAC_CODE_DEFAULT << KDAC_TH_DAC_CODE_OFFSET) & KDAC_TH_DAC_CODE));

    // Wait for KDAC Busy to be de-asserted
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(statusRsrc, usTimeoutMaxKDacBusy));
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Waiting for Kelvin Alarm Threshold command completion for Slot(" << getSlotId() << ")";
      COSMOS_THROW(Cosmos::RuntimeError, "KDAC timeout", msg.str());
    }

    reg.setResource(statusRsrc); // restore setup to talk to all channels
  }

  // Clear Power Alarms/Faults and Enable Power Calculations
  {
    reg.write(PWR_CSR, (PWR_CSR_PD_RST | PWR_CSR_PWR_OVLD_ALM_LATCHED |
                       (PWR_CSR_PWR_CAL_EN_WE | ((PWR_CSR_PWR_CAL_EN_RESET << PWR_CSR_PWR_CAL_EN_OFFSET) & PWR_CSR_PWR_CAL_EN))));

    // Wait for Power Busy to be de-asserted
    Phoenix::CpiStatusPooler status(hwc, "POWER_BUSY");
    // segRsrcTimedOut has same lifetime as status
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(statusRsrc, usTimeoutMaxPowerCalcBusy));
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Waiting for Power command completion for Slot(" << getSlotId() << ")";
      COSMOS_THROW(Cosmos::RuntimeError, "Power timeout", msg.str());
    }

    reg.setResource(statusRsrc); // restore setup to talk to all channels
  }

  // Set default measurement attributes
  reg.write(SAMP_INT, (SAMP_INT_VAL_RESET << SAMP_INT_VAL_OFFSET) & SAMP_INT_VAL);
  reg.write(SAMP_SIZE, SAMP_SIZE_VAL_WE | ((SAMP_SIZE_VAL_RESET << SAMP_SIZE_VAL_OFFSET) & SAMP_SIZE_VAL));
  reg.write(AVG_SIZE, AVG_SIZE_VAL_WE | ((AVG_SIZE_VAL_RESET << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL));
  // no need to init SAMP_CNT since it gets reset via MEAS_CSR_ABORT
  // no need to reset MDAT, MDAT_P since we don't access the capture memory in reset. These registers are managed by methods that access capture memory.
  reg.write(ADC_WPTR, ADC_WPTR_ADR_WE | ((ADC_WPTR_ADR_RESET << ADC_WPTR_ADR_OFFSET) & ADC_WPTR_ADR));
  // no need to init TRG_SRC_SEL since it depends on unset MEAS_CSR_HWTRIG_EN

  // Finalize reset of remaining measurement subsystem elements
  {
    // Set default MEAS_CSR
    reg.write(MEAS_CSR, (MEAS_CSR_MEAS_ERR | MEAS_CSR_OF | MEAS_CSR_TRIG_ERR | MEAS_CSR_MEAS_TRIG_MODE_WE | MEAS_CSR_HWTRIG_EN_WE));

    // Wait for measure elements to complete their reset actions
    Phoenix::CpiStatusPooler status(hwc, "MEAS_BUSY,MEAS_ARMED,MEAS_CFG_BUSY");
    // segRsrcTimedOut has same lifetime as status
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(statusRsrc, usTimeoutMaxMeasCfgBusy));
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Waiting for measure engine idle and measure config completion for Slot(" << getSlotId() << ")";
      COSMOS_THROW(Cosmos::RuntimeError, "Measure subsystem timeout", msg.str());
    }

    reg.setResource(statusRsrc); // restore setup to talk to all channels
  }

  // fpga debug ILA_* registers already initialized when restart_tester issues local reset

  if ( 0 < clearClampAlarmDelay_us ) {
    // Clear the current clamp flag after giving the Iclamp circuit enough time to react to the DAC_I_REF change
    hwc.usDelay().wait(reg.getTag(clearClampAlarmDelay_us).get());
  }
  reg.write(DAC_CSR, DAC_CSR_OVRCURRLATCH);

  if ( !skipResetStatusCheck && !reg.isSimMode() ) {
    unsigned int status(reg.read(STATUS)); // Read the raw status
    if ( 0 != status )
      std::cerr << "Warning @ end of board reset: DPS1(Slot " << getSlotId() << "), Non-zero status register content [0x" << std::hex << status << std::dec << "]" << std::endl;
  }
#endif // Hard vs Soft Reset

#ifdef DPS1_DEBUG_TIME
  Cosmos::CpuTickTime time1;
  std::cout << "=> DPS1Board::selfReset() execution time = " << (time1.time(time0)*1e6) << " us" << std::endl;
#endif
}

//-----------------------------------------------------------------------
// This method is implemented based on the presumption that it is called once per DPS1 board (i.e. once per slot = per segment)
bool DPS1Board::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  if (iConnectBusy->isClear()   &&
      iCalSWBusy->isClear()     &&
      iCalSWPending->isClear()  &&
      iGangSWBusy->isClear()    &&
      iMeasBusy->isClear()      &&
      iMeasArmed->isClear()     &&
      iMeasCfgBusy->isClear()   &&
      iDacBusy->isClear()       &&  // iDacSerAct is a subset of iDacBusy
      iDacRngBusy->isClear()    &&
      iTrigStatus->isClear()    &&
      iPowerCalcBusy->isClear() &&
      iPowerAlarm->isClear()    &&
      iPowerError->isClear()    &&
      iClampIStatus->isClear()  &&
      iKDacBusy->isClear()      &&
      iKelvinStatus->isClear()  &&
      iMeasErr->isClear()       &&
      (skipIsinkTimeoutCheck || iSinkBusy->isClear())
      )
    return false; // Exit if no errs to process

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  if (reg.isSimMode()) return false;

  reg.setRegisterBus(myBus); // write all pins per segment on per pin registers

  using namespace PHX_DPS1::SEG1::HHOG;
  unsigned int status(reg.read(STATUS)); // Read the raw status

  // Process error status
  std::ostringstream detail;
  detail << "DPS1xERR(0x" << std::hex << status << std::dec << "):";
  // Try to clear Items that can be cleared
  if (status & STATUS_PWR_SENSE_ERR) {
    // perform task on all pins of the whole board since power fault is per board
    // Set default current clamp (10ma)
    reg.write(DAC_I_REF, DAC_I_REF_VAL_WE | ((DPS1_DAC_I_REF_VAL_RESET << DAC_I_REF_VAL_OFFSET) & DAC_I_REF_VAL));
    // disconnect outputs
    reg.write(DPS_CTRL, DPS_CTRL_OUTPUT_CONNECT_WE | ((DPS_CTRL_OUTPUT_CONNECT_RESET << DPS_CTRL_OUTPUT_CONNECT_OFFSET) & DPS_CTRL_OUTPUT_CONNECT));
    reg.write(DAC_V_SLEW, DAC_V_SLEW_EN_WE); // disable slewControl
    // Set default Gate-Off-LoZ voltage (0v)
    reg.write(DAC_V_REF, DAC_V_REF_VAL_WE | ((DAC_V_REF_VAL_RESET << DAC_V_REF_VAL_OFFSET) & DAC_V_REF_VAL));
    // no need to wait for Isink to go inactive or DAC settling time since we are shutting down
    reg.write(PWR_CSR, PWR_CSR_PD_RST); // reset analog power down circuitry, clear STATUS_PWR_SENSE_ERR status bit
    hwc.usDelay().wait(reg.getTag(5000).get());  // wait 5mS
    detail << (iPowerError->isSet() ? " PWR_SENSE!" : " PWR_SENSE");
  }
  if (status & STATUS_PWR_OVLD_ALM) {
    detail << " PWR_OVLD";
    reg.write(PWR_CSR, PWR_CSR_PWR_OVLD_ALM_LATCHED); // Clear the power overload error status
  }
  if (status & STATUS_ICLAMP_ALARM) {
    detail << " ICLAMP";
    reg.write(DAC_CSR, DAC_CSR_OVRCURRLATCH); // Clear the current clamp error status
  }
  if (status & (STATUS_TRIG_ERR|STATUS_MEAS_CSR_ERR)) {
    unsigned regData(0);
    if (status & STATUS_TRIG_ERR) {
      detail << " TRIG";
      regData |= MEAS_CSR_TRIG_ERR;
    }
    if (status & STATUS_MEAS_CSR_ERR) {
      detail << " MEAS_ERR";
      regData |= MEAS_CSR_MEAS_ERR;
    }
    reg.write(MEAS_CSR, regData); // Clear the measurement error status bits
  }
  if (status & (STATUS_MEAS_CSR_ARM|STATUS_MEAS_CSR_BUSY)) {
    if ((STATUS_MEAS_CSR_ARM|STATUS_MEAS_CSR_BUSY) == (status & (STATUS_MEAS_CSR_ARM|STATUS_MEAS_CSR_BUSY))) {
      detail << " MEAS_ARM+BUSY!";  // This is an invalid state for the measurement engine!
    } else {
      detail << ((status & STATUS_MEAS_CSR_ARM) ? " MEAS_ARM" : " MEAS_BUSY");
    }
    reg.write(MEAS_CSR, MEAS_CSR_ABORT | MEAS_CSR_HWTRIG_EN_WE);  // Clear the arm/busy status
    // TODO - Determine if this use case should, as per FPGA FS, wait up to 1280nS for the abort to complete
  }
  if (status & STATUS_ISNK_ENGAGED)    detail << " ISINK";
  if (status & STATUS_KELVIN_DAC_BUSY) detail << " KDAC";
  if (status & STATUS_KELVIN_ALARM)    detail << " KELVIN";
  if (status & STATUS_GANG_CFG_BUSY)   detail << " GANG_CFG";
  if (status & STATUS_MEAS_SW_BUSY)    detail << " MEAS_CFG";
  if (status & STATUS_CAL_SW_PENDING)  detail << " CAL_PEND";
  if (status & STATUS_CAL_SW_BUSY)     detail << " CAL_SW";
  if (status & STATUS_OUT_CON_BUSY)    detail << " OUT_CON";
  if (status & STATUS_PWR_CAL_BUSY)    detail << " PWR_CALC";
  if (status & STATUS_DAC_RNG_BUSY)    detail << " DAC_RNG";
  if (status & STATUS_DAC_CSR_BUSY)    detail << " DAC_CSR";

  estat.insertError(getSlotId(), 0x40000010, detail.str());
  return true;
}
