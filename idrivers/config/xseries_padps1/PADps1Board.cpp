/****************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
#include "PADps1Board.h" // 1st include to assure can compile standalone.
#include "PADps1Globals.h"
#include "config/xseries_initMgr/UTLXInit.h"
#include "testerbus/hwaccess/HWContext.h"
#include "XDB/Xseries/derived/registers/PADPS1.h"

using namespace LTXC;
using Xseries::PADps1Board;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

//#define HW_DEBUG

//-----------------------------------------------------------------------------
namespace {
  unsigned const DIFF_RELAY_CH_FS_LINK(0xFF); // link force and sense lines via 1kOhm
  int const CLAMPDAC_DATA_SHIFT(2);  //__HACK__ Bit chart is wrong and would require lots of SW re-write if fixed
}

//-----------------------------------------------------------------------------
PADps1Board::PADps1Board(Core::InstrumentInfo const &iInfo, Core::RegisterBus &rBus) :
  InstrumentModule(iInfo, UTL_HWTYPE_PADPS1),
  biFpga(iInfo, "PADPS1"),
  myBus(rBus)
{
  registerFpga(biFpga);
  biFpga.setLoadDelay(200000);

  //-------------------------------------------------------------------------
  //-- Register named poller registers. These are read about once every 500ns.
  //-- If multiple registers are read, each adds another 500ns to loop time.
  //-- multiple status checks from 1 register handled in 1 read cycle.
  // none
}

//-----------------------------------------------------------------------------
PADps1Board::~PADps1Board()
{
}

//-----------------------------------------------------------------------
void PADps1Board::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
  // No capture register thus no need to add any extra PADPS1 register test here
}

//-----------------------------------------------------------------------
void PADps1Board::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
  // no hydrant capture register thus no need to add any extra PADPS1 register test here
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// read/write tests should be implemented if/when dynamic loading is used
bool PADps1Board::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  bool alive(true);
  if (_state >= Configured) {
    // fpga not dynamically loaded and no diag reg to write so nothing to do
  }
  if (str) *str << getStateString(alive);
  return alive || hwc.isSimMode();
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void PADps1Board::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (_state != Configured) return; // Do not redo other than first time.

  if (isAlive(hwc)) {
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(myBus);
    unsigned int designRev((reg.read(IDPROM) & IDPROM_FPGA_REV) >> IDPROM_FPGA_REV_OFFSET);
    setFpgaDesignRev(biFpga, designRev, designRev);
    _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
  }
  else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
    _state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void PADps1Board::instantiateDrivers(Core::InstrumentTypeInfo &)
{
  UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the PADps1 (may occur multiple times after power-on).
void PADps1Board::selfInit(Core::HWContext &hwc)
{
  selfReset(hwc);
}

//-----------------------------------------------------------------------
// Reset from any condition.
void PADps1Board::selfReset(Core::HWContext &hwc)
{
  myBus.tracerMark("Begin PADps1Board::selfReset");
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(myBus);
  reg.write(PAR_ADC_CSR, 0); // stop adc measurements prior to config
  reg.waitForTag(reg.getTag(10)); //TODO delay wait?
  // no need of these if BOARD_CSR_BOARD_RESET is called
  reg.write(FO_RELAY, FO_RELAY_FORCE_RLY_RESET << FO_RELAY_FORCE_RLY_OFFSET);
  reg.write(SE_RELAY, SE_RELAY_SENSE_RLY_RESET << SE_RELAY_SENSE_RLY_OFFSET);
  reg.write(AB_RELAY, ((AB_RELAY_CALBUS_RESET << AB_RELAY_CALBUS_OFFSET) |
                       (AB_RELAY_AB_RLY4_RESET << AB_RELAY_AB_RLY4_OFFSET) |
                       (AB_RELAY_AB_RLY3_RESET << AB_RELAY_AB_RLY3_OFFSET) |
                       (AB_RELAY_AB_RLY2_RESET << AB_RELAY_AB_RLY2_OFFSET) |
                       (AB_RELAY_AB_RLY1_RESET << AB_RELAY_AB_RLY1_OFFSET)));
  reg.write(CA_RELAY, CA_RELAY_CH_RESET << CA_RELAY_CH_OFFSET);
  reg.write(DIFF_RELAY, DIFF_RELAY_CH_FS_LINK << DIFF_RELAY_CH_OFFSET);
  reg.write(P20V_POS_RAIL_EN, P20V_POS_RAIL_EN_CH_RESET << P20V_POS_RAIL_EN_CH_OFFSET);
  reg.write(ISHARE_INTERNAL, ((ISHARE_INTERNAL_M7_S8_RESET << ISHARE_INTERNAL_M7_S8_OFFSET) |
                              (ISHARE_INTERNAL_M3_S4_RESET << ISHARE_INTERNAL_M3_S4_OFFSET) |
                              (ISHARE_INTERNAL_M5_S8_RESET << ISHARE_INTERNAL_M5_S8_OFFSET) |
                              (ISHARE_INTERNAL_M5_S7_RESET << ISHARE_INTERNAL_M5_S7_OFFSET) |
                              (ISHARE_INTERNAL_M5_S6_RESET << ISHARE_INTERNAL_M5_S6_OFFSET) |
                              (ISHARE_INTERNAL_M1_S8_RESET << ISHARE_INTERNAL_M1_S8_OFFSET) |
                              (ISHARE_INTERNAL_M1_S7_RESET << ISHARE_INTERNAL_M1_S7_OFFSET) |
                              (ISHARE_INTERNAL_M1_S6_RESET << ISHARE_INTERNAL_M1_S6_OFFSET) |
                              (ISHARE_INTERNAL_M1_S5_RESET << ISHARE_INTERNAL_M1_S5_OFFSET) |
                              (ISHARE_INTERNAL_M1_S4_RESET << ISHARE_INTERNAL_M1_S4_OFFSET) |
                              (ISHARE_INTERNAL_M1_S3_RESET << ISHARE_INTERNAL_M1_S3_OFFSET) |
                              (ISHARE_INTERNAL_M1_S2_RESET << ISHARE_INTERNAL_M1_S2_OFFSET)));
  reg.write(ISHARE_EXTERNAL, ((ISHARE_EXTERNAL_MST_OUT_EN_RESET << ISHARE_EXTERNAL_MST_OUT_EN_OFFSET) |
                              (0/*ISHARE_EXTERNAL_MST_IN_EN_RESET*/ << ISHARE_EXTERNAL_MST_IN_EN_OFFSET) |
                              (ISHARE_EXTERNAL_M_EXT_SLV_RESET << ISHARE_EXTERNAL_M_EXT_SLV_OFFSET)));
  reg.write(GATEOFF, GATEOFF_CH);

  for (unsigned chan(0); chan < MAX_RESOURCES_PER_BOARD_PADPS1; ++chan) {
    reg.write(CH1_CSR + chan, ((CH1_CSR_I_RANGE_RESET << CH1_CSR_I_RANGE_OFFSET) |
                               0x01 << CH1_CSR_FV_RANGE_OFFSET |
                               CH1_CSR_FORCE_VOLTAGE)); // FV R8V (R5uA)
    reg.write(CH1_FORCEDAC + chan, 0X7FF << CH1_FORCEDAC_DATA_OFFSET); //0V //TODO need apply calcoeffs
    reg.write(CH1_COMP + chan, (CH1_COMP_DC_TEST_RESET << CH1_COMP_DC_TEST_OFFSET) | (1 << CH1_COMP_COMP_TIME_OFFSET)); // slowest to avoid oscillation: g2=1.5, g1=0, ct=5ms
    reg.write(PAR_NUM_SAMPLES_1 + chan, (PAR_NUM_SAMPLES_1_SAMPLES_RESET << PAR_NUM_SAMPLES_1_SAMPLES_OFFSET));
    reg.write(PAR_SKIP_1 + chan, (PAR_SKIP_1_COUNT_RESET << PAR_SKIP_1_COUNT_OFFSET));
    reg.write(PAR_CSR_1 + chan, (PAR_CSR_1_MEAS_CLR |
                                 PAR_CSR_1_CAP_MODE_WE | (PAR_CSR_1_CAP_MODE_RESET << PAR_CSR_1_CAP_MODE_OFFSET) |
                                 PAR_CSR_1_MRANGE_WE | (0x5 << PAR_CSR_1_MRANGE_OFFSET))); // 1A
  }

  double const ICLAMP_MAX(1.02);
  double const CI_LSB(1.146 / 1024.0); // 10 bit data
  unsigned const iclampData((static_cast<unsigned int>(static_cast<int>(ICLAMP_MAX / CI_LSB + 0.5)) << (CLAMPDAC_DATA_SHIFT + CLAMPDAC_1_4_DATA_OFFSET)) & CLAMPDAC_1_4_DATA); // or 0x400
  unsigned idx(0);
#ifdef HW_DEBUG
  std::cout << "PADps1Board::selfReset:" << std::endl;
#endif
  for ( ; idx < 8; ++idx) { // 8 rsrcs P/N clamps dac values
    reg.write(CLAMPDAC_1_4, (idx << CLAMPDAC_1_4_REG_SEL_OFFSET) | iclampData);
#ifdef HW_DEBUG
    std::cout << "    idx=" << idx << std::hex << ", iclampData=0x" << iclampData << ", CLAMPDAC_1_4=0x" << (reg.read(CLAMPDAC_1_4) & CLAMPDAC_1_4_DATA) << std::dec << std::endl;
#endif
    reg.write(CLAMPDAC_5_8, (idx << CLAMPDAC_5_8_REG_SEL_OFFSET) | iclampData);
#ifdef HW_DEBUG
    std::cout << "    idx=" << idx << std::hex << ", iclampData=0x" << iclampData << ", CLAMPDAC_5_8=0x" << (reg.read(CLAMPDAC_5_8) & CLAMPDAC_5_8_DATA) << std::dec << std::endl;
#endif
  }
#ifdef HW_DEBUG
  std::cout << std::endl;
#endif
  reg.write(CLAMPDAC_1_4, (idx << CLAMPDAC_1_4_REG_SEL_OFFSET) | (0xE << CLAMPDAC_1_4_DATA_OFFSET)); // CTRL0 binary, R1 internal 2V, DOUT enabled
  reg.write(CLAMPDAC_5_8, (idx << CLAMPDAC_5_8_REG_SEL_OFFSET) | (0xE << CLAMPDAC_5_8_DATA_OFFSET));
  reg.write(CLAMPDAC_1_4, (++idx << CLAMPDAC_1_4_REG_SEL_OFFSET) | (0xF << CLAMPDAC_1_4_DATA_OFFSET)); // CTRL1 fast speed
  reg.write(CLAMPDAC_5_8, (idx << CLAMPDAC_5_8_REG_SEL_OFFSET) | (0xF << CLAMPDAC_5_8_DATA_OFFSET));

  // configure ADC
  reg.write(PAR_ADC_CSR, PAR_ADC_CSR_WEADCCR | (PAR_ADC_CSR_ADCCR_RESET << PAR_ADC_CSR_ADCCR_OFFSET)); // TODO should not need this
  reg.write(PAR_SRATE, PAR_SRATE_SR_RESET << PAR_SRATE_SR_OFFSET);
  reg.waitForTag(reg.getTag(10)); //TODO needed >0.5us after ADCCR
  // reenable ADC
  reg.write(PAR_ADC_CSR, PAR_ADC_CSR_STRT); // reenable ADC
  reg.waitForTag(reg.getTag(10)); //TODO needed >0.5us after ADCCR

  reg.write(BOARD_CSR, (BOARD_CSR_ALARM_CLEAR | BOARD_CSR_CLR_TEMP_ERR |
                        (BOARD_CSR_EXT_RESET_EN_RESET << BOARD_CSR_EXT_RESET_EN_OFFSET) |
                        (BOARD_CSR_ALARM_EN_RESET << BOARD_CSR_ALARM_EN_OFFSET)));
  //reg.waitForTag(reg.getTag(4)); //TODO needed ~3us after BOARD_CSR_BOARD_RESET?
  myBus.tracerMark("End PADps1Board::selfReset");
}

//-----------------------------------------------------------------------
bool PADps1Board::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  return false; // Exit if no errs to process
}
