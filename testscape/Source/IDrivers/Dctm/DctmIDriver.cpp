//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmIDriver.cpp
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// 2007-04-03 jvf   SPR 113322 - created
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <math.h>
#include <values.h>
#include <sys/stat.h>

#include "DctmIDriver.h"
#include "IDriver.h"

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS / DECLARATIONS
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// pointer to dctm board class
#define dctm(slot) ((DctmBoard*)GetTestHeadBoard(slot, TH_SLOT_DCTM))

// global info object (data independent of channel)
iDctm idctm;

// debug flag
static DCTM_DEBUG DctmDebug = DCTM_DEBUG_OFF;


//#################################################################################################################################################################################
// API
//#################################################################################################################################################################################
//#################################################################################################################################################################################
// INIT
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmBoardInit
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// full board initialization
// - resets shadow data
// - resets DC FPGA
// - determine baseline (based on part number and rider present flag
// - check multiple DC self tests
// - resets AC FPGA (if rider present)
// - checks multiple AC self tests  (if rider present)
// - load DC calfactors
// - calls DctmSetDefault(slot) to initialize board
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmBoardInit (UINT slot, double setpoint)
{
    // Debug
    bool pwrUpDebug = (getenv("DCTM_DEBUG_TRMD")!=NULL);
    FILE *fp = NULL;
    if( pwrUpDebug )
    {
        fp = fopen("/tmp/Dctm_debug.txt", "a");
        fprintf(fp, "DDctmBoardInit (%i, %f):  ENTERING\n", slot, setpoint);
        fflush(fp);
    }

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmBoardInit(slot=%d, setpoint=%f)", slot, setpoint);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // reset shadow
  dctm(slot)->ResetHs();

  // update cal info
  if (!StiIDriver::IsEmulating())
  {
    struct stat file_info;
    time_t time_now = time(NULL);
    char cal_filename[100];
    sprintf(cal_filename, "/opt/ltx_nic/calfiles/dctm-%d", slot);
    if (!stat(cal_filename, &file_info))
    {
      float cal_age = (float)(time_now - file_info.st_mtime) / 3600.0;
      dctm(slot)->ShadowCalAge(cal_age);
      dctm(slot)->ShadowCalStatus(DCTM_CAL_MODE_STANDARD, cal_age < dctm(slot)->GetCalInterval(DCTM_CAL_MODE_STANDARD));
      dctm(slot)->ShadowCalStatus(DCTM_CAL_MODE_ENHANCED, cal_age < dctm(slot)->GetCalInterval(DCTM_CAL_MODE_ENHANCED));
    }
  }

  // initialize DC FPGA and wait 1ms (HYDRA_BRD_CSR bit 0)
  DctmWriteReg16(slot, 0x009, BIT(0));
  WaitWithSlotWrite(10000, slot);

  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

  if (!testerType.compare("Xseries")) // legacy tester
  {
    // shadow DC eeprom data 
    if (!StiIDriver::IsEmulating())
    {
      StiFlashHeader eeprom;
      ReadEEPromHeader(slot, eeprom);
      dctm(slot)->ShadowEEPromHeader(DCTM_STAGE_DC, eeprom);
    }

    // check for AC board (assume present if simulation)
    dctm(slot)->ShadowACPresent(true);
    if (!StiIDriver::IsEmulating())
      if (!DctmGetStatus(slot, DCTM_BRD_FLAG_DC_AC_PRESENT) || atoi((dctm(slot)->GetEEPromHeader(DCTM_STAGE_DC)).GetBoardVersion()) < 3)
	dctm(slot)->ShadowACPresent(false);

    // determine baseline based on AC presence
    dctm(slot)->ShadowBaseline(dctm(slot)->GetACPresent() ? 2 : 1);
  }
  else if (!testerType.compare("PHX")) // PHX tester
  {
    LTXC::Core::Instrument *instr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    LTXC::Core::InstrumentModule *actm = instr->findModule("AudioRider");
    if (DctmGetStatus(slot, DCTM_BRD_FLAG_DC_AC_PRESENT)/*actm != 0*/)
    {
      dctm(slot)->ShadowACPresent(true);
      // determine baseline based on AC presence
      dctm(slot)->ShadowBaseline(2);
    }
    else
    {
      dctm(slot)->ShadowACPresent(false);
      // determine baseline based on AC presence
      dctm(slot)->ShadowBaseline(1);
    }
  }

  // save DC FPGA revision (make it 9999 for simulation)
  dctm(slot)->ShadowFPGARevision(DCTM_STAGE_DC, 9999);
  if (!StiIDriver::IsEmulating())
    dctm(slot)->ShadowFPGARevision(DCTM_STAGE_DC, (DctmReadReg16(slot, 0x001) >> 8) & 0x00FF);

  // backplane shift register selt test (HYDRA_MISC_REG bit [6])
  if (DctmGetStatus(slot, DCTM_BRD_FLAG_DC_BACKPLANE_CHAIN_FAILED))
    DctmPrint("DCTM SLOT %d failed backplane shift register self test", slot);

  // thermal module shift register selt test (HYDRA_MISC_REG bit [3])
  if (DctmGetStatus(slot, DCTM_BRD_FLAG_DC_THMD_CHAIN_FAILED))
    DctmPrint("DCTM SLOT %d failed thermal module shift register self test", slot);

  // channel shift register selt test (HYDRA_CH_CSR bit [15])
  for (short pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
    if (DctmGetStatus(slot, pin, DCTM_FLAG_DSRC_CHANNEL_CHAIN_FAILED))
      DctmPrint("DCTM SLOT %d failed DC channel %d shift register self test", slot, pin);

  // 10MHz pll lock (HYDRA_BRD_CSR bits [9])
  if (!DctmGetStatus(slot, DCTM_BRD_FLAG_DC_10MHZ_PLL_LOCKED))
    DctmPrint("DCTM SLOT %d failed DC 10MHz PLL lock", slot);

  // 33MHz pll lock (HYDRA_BRD_CSR bits [8])
  if (!DctmGetStatus(slot, DCTM_BRD_FLAG_DC_33MHZ_PLL_LOCKED))
    DctmPrint("DCTM SLOT %d failed DC 33MHz PLL lock", slot);

  // DDR2 initialization (HYDRA_BRD_CSR bit [12])
  if (!DctmGetStatus(slot, DCTM_BRD_FLAG_DC_DDR2_INIT_COMPLETED))
    DctmPrint("DCTM SLOT %d failed DC DDR2 initialization", slot);

  // initialize AC (if present)
  if (dctm(slot)->GetACPresent()) 
  {
    // initialize AC FPGA and wait 1ms (HYDRA_AC_BRD_CSR bit 0)
    DctmWriteReg16(slot, 0x109, BIT(0));
    WaitWithSlotWrite(10000, slot);

    // shadow eeprom data
    if (!StiIDriver::IsEmulating())
    {
      StiFlashHeader eeprom;
      ReadEEPromHeader(slot, eeprom, 0x101);
      dctm(slot)->ShadowEEPromHeader(DCTM_STAGE_AC, eeprom);
    }

    // save FPGA revision (make it 9999 for simulation)
    dctm(slot)->ShadowFPGARevision(DCTM_STAGE_AC, 9999);
    if (!StiIDriver::IsEmulating())
      dctm(slot)->ShadowFPGARevision(DCTM_STAGE_AC, (DctmReadReg16(slot, 0x101) >> 8) & 0x00FF);

    // analog bus shift register selt test (HYDRA_AC_MISC_REG bit [6])
    if (DctmGetStatus(slot, DCTM_BRD_FLAG_AC_ABUS_CHAIN_FAILED))
      DctmPrint("DCTM SLOT %d failed analog bus shift register self test", slot);

    // power monitor shift register selt test (HYDRA_AC_MISC_REG bit [3])
    if (DctmGetStatus(slot, DCTM_BRD_FLAG_AC_POWER_MON_CHAIN_FAILED))
      DctmPrint("DCTM SLOT %d failed power monitor shift register self test", slot);

    // channel shift register selt test (HYDRA_ACH_CSR bit [15])
    for (short pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
      if (DctmGetStatus(slot, pin, DCTM_FLAG_ASRC_CHANNEL_CHAIN_FAILED))
        DctmPrint("DCTM SLOT %d failed AC channel %d shift register self test", slot, pin);

    // DDR2 initialization (HYDRA_AC_BRD_CSR bit [12])
    if (!DctmGetStatus(slot, DCTM_BRD_FLAG_AC_DDR2_INIT_COMPLETED))
      DctmPrint("DCTM SLOT %d failed AC DDR2 initialization", slot);

    // 10MHz pll lock (HYDRA_AC_BRD_CSR bits [9])
    if (!DctmGetStatus(slot, DCTM_BRD_FLAG_AC_10MHZ_PLL_LOCKED))
      DctmPrint("DCTM SLOT %d failed AC 10MHz PLL lock", slot);

    // 33MHz pll lock (HYDRA_AC_BRD_CSR bits [8])
    if (!DctmGetStatus(slot, DCTM_BRD_FLAG_AC_33MHZ_PLL_LOCKED))
      DctmPrint("DCTM SLOT %d failed AC 33MHz PLL lock", slot);
  }

  // set user cal factors to nominal and reload them to fpga
  if (dctm(slot)->GetCalibration())
    for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
      for (DCTM_DSRC_DIFF_MODE diff = DCTM_DSRC_DIFF_MODE_PSEUDO ; diff <= DCTM_DSRC_DIFF_MODE_FULL ; ++diff)
        for (DCTM_DSRC_RANGE range = DCTM_DSRC_RANGE_1_375V ; range <= DCTM_DSRC_RANGE_11V ; ++range)
        {
          dctm(slot)->GetCalibration()->SetDCSrcGainUser(pin, diff, range, 1.0);
          dctm(slot)->GetCalibration()->SetDCSrcOffsetUser(pin, diff, range, 0.0);
        }

  // load DC cal factors
  DctmLoadDCSrcFactors(slot);

  // reset board
  if( pwrUpDebug ) fprintf(fp, "DctmBoardInit (%i, %f):  calling DctmSetDefault(%i, %f)\n", slot,setpoint,slot,setpoint);
  if( pwrUpDebug ) fflush(fp);  
  if (DctmSetDefault(slot, setpoint) != STISTATUS_OK)
    return STISTATUS_ERROR;

#if 0
  // dump cal factors
  FILE* a = fopen("/opt/ltx_nic/calfiles/dctm-calfactors", "w");
  fprintf(a, "\nSRC FREQUENCY : ");
  for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
    fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACSrcFrequency(frequency));
  for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
  {
    for (DCTM_ASRC_NOTCH filter = (DCTM_ASRC_NOTCH)0 ; filter < DCTM_ASRC_NOTCH_CAL_NUM ; ++filter)
      for (DCTM_ASRC_DIRECTION direction = (DCTM_ASRC_DIRECTION)0 ; direction < DCTM_ASRC_DIRECTION_NUM ; ++direction)
      {
        fprintf(a, "\n[%d] NOTCH GAIN[F=%d][D=%d] : ", pin, filter, direction);
        for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
          fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACSrcNotchGain(pin, filter, direction, harmonic));
      }
    for (DCTM_ASRC_NOTCH filter = (DCTM_ASRC_NOTCH)0 ; filter < DCTM_ASRC_NOTCH_CAL_NUM ; ++filter)
      for (DCTM_ASRC_DIRECTION direction = (DCTM_ASRC_DIRECTION)0 ; direction < DCTM_ASRC_DIRECTION_NUM ; ++direction)
      {
        fprintf(a, "\n[%d] NOTCH PHASE[F=%d][D=%d] : ", pin, filter, direction);
        for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
          fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACSrcNotchPhase(pin, filter, direction, harmonic));
      }
    for (DCTM_ASRC_RANGE range = (DCTM_ASRC_RANGE)0 ; range < DCTM_ASRC_RANGE_NUM ; ++range)
    {
      fprintf(a, "\n[%d] OFFSET GAIN[R=%d] : ", pin, range);
      for (DCTM_ASRC_CONN connection = (DCTM_ASRC_CONN)0 ; connection < DCTM_ASRC_CONN_NUM ; ++connection)
        fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACSrcOffsetGain(pin, range, connection));
    }
    for (DCTM_ASRC_RANGE range = (DCTM_ASRC_RANGE)0 ; range < DCTM_ASRC_RANGE_NUM ; ++range)
    {
      fprintf(a, "\n[%d] OFFSET OFFSET[R=%d] : ", pin, range);
      for (DCTM_ASRC_CONN connection = (DCTM_ASRC_CONN)0 ; connection < DCTM_ASRC_CONN_NUM ; ++connection)
        fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACSrcOffsetOffset(pin, range, connection));
    }
    for (DCTM_ASRC_RANGE range = (DCTM_ASRC_RANGE)0 ; range < DCTM_ASRC_RANGE_NUM ; ++range)
    {
      fprintf(a, "\n[%d] CMRR CODE[R=%d] : ", pin, range);
      for (DCTM_ASRC_CONN connection = (DCTM_ASRC_CONN)0 ; connection < DCTM_ASRC_CONN_NUM ; ++connection)
        fprintf(a, "%04X ", dctm(slot)->GetCalibration()->GetACSrcCMRRCode(pin, range, connection));
    }
    for (DCTM_ASRC_RANGE range = (DCTM_ASRC_RANGE)0 ; range < DCTM_ASRC_RANGE_NUM ; ++range)
      for (DCTM_ASRC_CONN connection = (DCTM_ASRC_CONN)0 ; connection < DCTM_ASRC_CONN_NUM ; ++connection)
      {
        fprintf(a, "\n[%d] SINE GAIN[R=%d][C=%d] : ", pin, range, connection);
        for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
          fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACSrcGain(pin, range, connection, frequency));
      }
    for (DCTM_ASRC_RANGE range = (DCTM_ASRC_RANGE)0 ; range < DCTM_ASRC_RANGE_NUM ; ++range)
      for (DCTM_ASRC_CONN connection = (DCTM_ASRC_CONN)0 ; connection < DCTM_ASRC_CONN_NUM ; ++connection)
      {
        fprintf(a, "\n[%d] SINE OFFSET[R=%d][C=%d] : ", pin, range, connection);
        for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
          fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACSrcOffset(pin, range, connection, frequency));
      }
    for (DCTM_ASRC_RANGE range = (DCTM_ASRC_RANGE)0 ; range < DCTM_ASRC_RANGE_NUM ; ++range)
      for (DCTM_ASRC_CONN connection = (DCTM_ASRC_CONN)0 ; connection < DCTM_ASRC_CONN_NUM ; ++connection)
      {
        fprintf(a, "\n[%d] SINE PHASE[R=%d][C=%d] : ", pin, range, connection);
        for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
          fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACSrcPhase(pin, range, connection, frequency));
      }
    for (DCTM_ASRC_RANGE range = (DCTM_ASRC_RANGE)0 ; range < DCTM_ASRC_RANGE_NUM ; ++range)
      for (DCTM_ASRC_CONN connection = (DCTM_ASRC_CONN)0 ; connection < DCTM_ASRC_CONN_NUM ; ++connection)
        for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
        {
          fprintf(a, "\n[%d] CORRECTION GAIN[R=%d][C=%d][F=%d] : ", pin, range, connection, frequency);
          for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
            fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACSrcHarmonicGain(pin, range, connection, frequency, harmonic));
        }
    for (DCTM_ASRC_RANGE range = (DCTM_ASRC_RANGE)0 ; range < DCTM_ASRC_RANGE_NUM ; ++range)
      for (DCTM_ASRC_CONN connection = (DCTM_ASRC_CONN)0 ; connection < DCTM_ASRC_CONN_NUM ; ++connection)
        for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
        {
          fprintf(a, "\n[%d] CORRECTION PHASE[R=%d][C=%d][F=%d] : ", pin, range, connection, frequency);
          for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
            fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACSrcHarmonicPhase(pin, range, connection, frequency, harmonic));
        }
    for (DCTM_ASRC_RANGE range = (DCTM_ASRC_RANGE)0 ; range < DCTM_ASRC_RANGE_NUM ; ++range)
      for (DCTM_ASRC_CONN connection = (DCTM_ASRC_CONN)0 ; connection < DCTM_ASRC_CONN_NUM ; ++connection)
        for (DCTM_ASRC_NOTCH filter = (DCTM_ASRC_NOTCH)0 ; filter < DCTM_ASRC_NOTCH_CAL_NUM ; ++filter)
          for (DCTM_ASRC_AMPLITUDE amplitude = (DCTM_ASRC_AMPLITUDE)0 ; amplitude < DCTM_ASRC_AMPLITUDE_NUM ; ++amplitude)
          {
            fprintf(a, "\n[%d] CORRECTION GAIN[R=%d][C=%d][F=%d][A=%d] : ", pin, range, connection, filter, amplitude);
            for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
              fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACSrcHarmonicCorrectionGain(pin, range, connection, filter, amplitude, harmonic));
          }
    for (DCTM_ASRC_RANGE range = (DCTM_ASRC_RANGE)0 ; range < DCTM_ASRC_RANGE_NUM ; ++range)
      for (DCTM_ASRC_CONN connection = (DCTM_ASRC_CONN)0 ; connection < DCTM_ASRC_CONN_NUM ; ++connection)
        for (DCTM_ASRC_NOTCH filter = (DCTM_ASRC_NOTCH)0 ; filter < DCTM_ASRC_NOTCH_CAL_NUM ; ++filter)
          for (DCTM_ASRC_AMPLITUDE amplitude = (DCTM_ASRC_AMPLITUDE)0 ; amplitude < DCTM_ASRC_AMPLITUDE_NUM ; ++amplitude)
          {
            fprintf(a, "\n[%d] CORRECTION PHASE[R=%d][C=%d][F=%d][A=%d] : ", pin, range, connection, filter, amplitude);
            for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
              fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACSrcHarmonicCorrectionPhase(pin, range, connection, filter, amplitude, harmonic));
          }
  }
  fprintf(a, "\nMSR FREQUENCY DIRECT: ");
  for (short frequency = 0 ; frequency < DCTM_AMSR_FREQ_DIRECT_NUM ; frequency++)
    fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACMsrFrequencyDirect(frequency));
  fprintf(a, "\nMSR FREQUENCY NULL: ");
  for (short frequency = 0 ; frequency < DCTM_AMSR_FREQ_NULL_NUM ; frequency++)
    fprintf(a, "%11.8f ", dctm(slot)->GetCalibration()->GetACMsrFrequencyNull(frequency));
  fclose(a);
#endif

    if( pwrUpDebug )
    {
        fprintf(fp, "DctmBoardInit(slot,setpoint) :  EXITING\n");
        fflush(fp);        
        fclose(fp);
    }

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDefault
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// board initialization without FPGA reset
// - clears error flags
// - define sync bus operation mode
// - select default test points
// - setup thermal module based on calibration
// - program AC DDS, sample rate and source clock (if rider present)
// - calls DctmSetDefault(slot, pin) to initiliaze each channel
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDefault (UINT slot, double setpoint)
{

    // Debug
    bool pwrUpDebug = (getenv("DCTM_DEBUG_TRMD")!=NULL);
    FILE *fp = NULL;
    if( pwrUpDebug )
    {
        fp = fopen("/tmp/Dctm_debug.txt", "a");
        fprintf(fp, "DctmSetDefault (%i, %f):  ENTERING\n", slot, setpoint);
        fflush(fp);
    }


  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDefault(slot=%d, setpoint=%f)", slot, setpoint);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // ##### dc board #####
  // clear specialty I/O cable and dut site power flags (HYDRA_BRD_CSR bits 5 and 7)
  DctmWriteReg16(slot, 0x009, BIT(5) | BIT(7));

  // set edge trigger mode (HYDRA_SYNC_TRG_MODE)
  DctmWriteReg16(slot, 0x010, 0xAAAA);

  // disbale sync drv (HYDRA_SYNC_DRV)
  DctmWriteReg16(slot, 0x011, 0xAAAA);

  // enable sync rcv (HYDRA_SYNC_RCV)
  DctmWriteReg16(slot, 0x012, 0xFFFF);

  // select external memory (HYDRA_MEM_MISC bit [4] + [5])
  DctmWriteReg16(slot, 0x02A, BIT(5) | BIT(4));

  // select test points
  DctmConnectTestPoint(slot, 1, DCTM_TEST_POINT_1, DCTM_TEST_POINT_SELECTION_DRIVE_0);
  DctmConnectTestPoint(slot, 1, DCTM_TEST_POINT_2, DCTM_TEST_POINT_SELECTION_DRIVE_0);

  if( pwrUpDebug )fprintf(fp, "DctmBoardInit (slot, setpoint):   (dctm(slot)->GetCalibration() =%p\n", dctm(slot)->GetCalibration());
  if( pwrUpDebug )fprintf(fp, "DctmBoardInit (slot, setpoint):   (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated()=%i\n", (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated() ));
  if( pwrUpDebug )fprintf(fp, "DctmBoardInit (slot, setpoint):   (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated() == CCV_PASSED)=%i\n", (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated() == CCV_PASSED));
  if( pwrUpDebug )fprintf(fp, "DctmBoardInit (slot, setpoint):   setpoint=%F\n", setpoint);
  if( pwrUpDebug )fprintf(fp, "DctmBoardInit (slot, setpoint):   DctmSetTRMDMode logic selects mode\n");
  if( pwrUpDebug )fflush(fp);  

  // setup TRMD
  if (setpoint != 0.0)
    DctmSetTRMDMode(slot, DCTM_TRMD_MODE_SERVO_ON, setpoint);
  else if (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated() == CCV_PASSED)
    DctmSetTRMDMode(slot, DCTM_TRMD_MODE_SERVO_ON);
  else
    DctmSetTRMDMode(slot, DCTM_TRMD_MODE_DUTY_CYCLE_ON);

  // ##### ac board #####
  if (dctm(slot)->GetBaseline() >= 2) 
  {
    // select external memory (HYDRA_AC_MEM_MISC bit [4] + [5])
    DctmWriteReg16(slot, 0x12A, BIT(5) | BIT(4));

    // setup DDSs
    DctmSetupACDDS(slot, DCTM_AC_DDS_DIV, 10e6, true);      // 10MHz
    DctmSetupACDDS(slot, DCTM_AC_DDS_MSR, 16e6, true);      // 16MHz
    DctmSetupACDDS(slot, DCTM_AC_DDS_SRC, 12.288e6, true);  // 12.288MHz

    // setup AD1955 internal registers for all 4 channels
    DCTM_ASRC_DAC_REG0 output = dctm(slot)->GetFPGARevision(DCTM_STAGE_AC) < 25 ? AD1955_OUTPUT_MONO_LEFT : AD1955_OUTPUT_STEREO;
    for (short chan = 1 ; chan <= DCTM_CHANNELS_PER_SLOT ; chan++)
    {
      DctmSetupACSrcAD1955(slot, chan, DCTM_ASRC_DAC_SINE, AD1955_PCM_FS_192KHZ | output, AD1955_MCLK_MODE_256XFS);
      DctmSetupACSrcAD1955(slot, chan, DCTM_ASRC_DAC_CORRECTION, AD1955_PCM_FS_192KHZ | output, AD1955_MCLK_MODE_256XFS);
    }

    // setup sample rate for measure clock (DCTM_AC_DDS_MSR setup to 16MHz)
    DctmSetACMsrSampleRate(slot, 1e6);
  }

  // ##### all channels #####
  for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
    DctmSetDefault(slot, pin);

    if( pwrUpDebug )
    {
        fprintf(fp, "DctmSetDefault (slot, setpoint):  EXITING\n");
        fflush(fp);        
        fclose(fp);
    }

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDefault
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// channel initialization
// - calls DctmSetDCDefault(slot, pin) to initialize DC portion of board
// - calls DctmSetACDefault(slot, pin) to initialize AC portion of board (if rider present)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDefault (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDefault(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // ##### dc channel #####
  if (DctmSetDCDefault(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // ##### ac channel #####
  if (dctm(slot)->GetBaseline() >= 2) 
    if (DctmSetACDefault(slot, pin) != STISTATUS_OK)
      return STISTATUS_ERROR;

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCDefault
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DC channel initialization
// - open all relays
// - stop source
// - connect source common mode offset to ground
// - define source range
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCDefault (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDefault(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // ##### dc channel #####
  // open all relays
  DctmDisconnectDC(slot, pin, DCTM_DC_CONN_MASK);

  // ##### dc source channel #####
  // stop
  DctmStopDCSrc(slot, pin);

  // set DAC1 as coarse DAC (HYDRA_CH_DSRC_SR_CHAN_REG0 bits [0] + [1])
  DctmSetDCSrcCoarseDAC(slot, pin, DCTM_DSRC_COARSE_DAC_DAC1);

  // set fine buck off (HYDRA_CH_DSRC_SR_CHAN_REG0 bits [2] + [3])
  DctmSetDCSrcFineBuck(slot, pin, DCTM_DSRC_FINE_BUCK_OFF);

  // set common mode offset to ground
  DctmSetDCSrcOffsetToGround(slot, pin);

  // set range to +/-1.375V
  DctmSetDCSrcRange(slot, pin, 1.375);

  // set signal generator
  DctmSetDCSrcSignalGenerator(slot, pin, DCTM_DSRC_WAVEFORM_RAMP, 0.0, 1, 0.0);

  // set output to 0V
  DctmSetDCSrcOutput(slot, pin, 0.0);

  // select coarse/fine DAC data from signal generator (HYDRA_CH_SG_CNTL bit [14] + [15])
  DctmWriteReg16(slot, pin, 0x0AB, BIT(14) | BIT(15));

  // clear overflow flags (HYDRA_CH_SG_CNTL bits [2,4..6] + [7])
  DctmWriteReg16(slot, pin, 0x0AB, BIT(2) | BIT(4) | BIT(5) | BIT(6) | BIT(7));

  // set connection
  DctmSetDCSrcConnection(slot, pin, DCTM_DSRC_CONN_NONE);

  // ##### dc measure channel #####
  // stop
  DctmStopDCMsr(slot, pin);

  // set connection
  DctmSetDCMsrConnection(slot, pin, DCTM_DMSR_CONN_NONE);

  // set mode
  DctmSetDCMsrMode(slot, pin, DCTM_DMSR_MODE_DIRECT);

  // set range to +/-11V
  DctmSetDCMsrRange(slot, pin, 11.0);

  // set filter to 200kHz lowpass
  DctmSetDCMsrFilter(slot, pin, DCTM_DMSR_FILTER_LOWPASS_200KHZ);

  // set capture mode
  DctmSetDCMsrCapture(slot, pin, 1, DCTM_DMSR_CAPTURE_MODE_AVERAGE, 1, 0.0);

  // set signal inversion to default
  DctmSetDCMsrSignalInversion(slot, pin, DCTM_DMSR_INVERSION_DEFAULT, DCTM_DMSR_INVERSION_DEFAULT);

	// clear clipping flags (HYDRA_CH_CSR bits [10..13])
	DctmWriteReg16(slot, pin, 0x080, BIT(10) | BIT(11) | BIT(12) | BIT(13));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACDefault
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AC channel initialization
// - open all relays
// - check baseline (do not return error if not aplicable)
// - disconnect all relays
// - reset source configuration
// - reset source connection
// - set source common mode offset to 0V
// - set source differential offset to 0V
// - set source waveform shape to sinewave
// - define source waveforms (f0=0Hz/0V, f1=1kHz/0V, f2-f10=0Hz/0V)
// - set source voltage range to 1.375V
// - stop source engine (to force correct state)
// - unmute source DACs
// - reset measure configuration
// - reset measure connection
// - set to measure direct mode
// - set measure voltage range to 16V
// - disable measure low pass filter
// - select measure internal clock
// - set measure capture sample rate to 1MHz
// - set measure capture delay to 0s
// - stop measure engine (to force correct state)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACDefault (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACDefault(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check baseline (do not produce an error)
  if (dctm(slot)->GetBaseline() < 2)
    return STISTATUS_OK;

  // ##### ac channel #####
  // open all relays
  DctmDisconnectAC(slot, pin, DCTM_AC_CONN_MASK);

  // ##### ac source channel #####
  // set ac source config
  DctmSetACSrcConfiguration(slot, pin, DCTM_ASRC_CONFIG_RESET);

  // set ac source connection
  DctmSetACSrcConnection(slot, pin, DCTM_ASRC_CONN_NONE);

  // set ac source common mode offset to 0V
  DctmSetACSrcOffset(slot, pin, 0.0);

  // set ac source range to +/-1.375V
  DctmSetACSrcRange(slot, pin, 1.375, NULL, true);

  // set ac source waveform shape to sine
  DctmSetACSrcWaveformShape(slot, pin, DCTM_ASRC_WAVEFORM_SINE);

  // set ac source DACs to not muted
  DctmSetACSrcDACMute(slot, pin, DCTM_ASRC_DAC_SINE, false);
  DctmSetACSrcDACMute(slot, pin, DCTM_ASRC_DAC_CORRECTION, false);

  // set ac source waveforms
  DctmSetACSrcWaveform(slot, pin, 0.0, 0.0, 0.0, 0, DCTM_ASRC_DAC_SINE);
  DctmSetACSrcWaveform(slot, pin, 1e3, 0.0, 0.0, 1, DCTM_ASRC_DAC_SINE);
  for (unsigned short wave = 2 ; wave < DCTM_ASRC_WAVES_NUM ; wave++)
    DctmSetACSrcWaveform(slot, pin, 0.0, 0.0, 0.0, wave, DCTM_ASRC_DAC_CORRECTION);

  // set ac source differential offset to 0V
  DctmSetACSrcDifferentialOffset(slot, pin, 0.0, DCTM_ASRC_DAC_SINE);

  // start ac source
  DctmStartACSrc(slot, pin);
  WaitWithSlotWrite(50, slot);

  // stop ac source
  DctmStopACSrc(slot, pin);

  // ##### ac measure channel #####
  // set ac measure config
  DctmSetACMsrConfiguration(slot, pin, DCTM_AMSR_CONFIG_RESET);

  // set ac measure connection
  DctmSetACMsrConnection(slot, pin, DCTM_AMSR_CONN_NONE);

  // set ac measure mode
  DctmSetACMsrMode(slot, pin, DCTM_AMSR_MODE_DIRECT);

  // set ac measure range to +/-16V
  DctmSetACMsrRange(slot, pin, 16.0);

  // set ac measure filter to bypass
  DctmSetACMsrFilter(slot, pin, DCTM_AMSR_FILTER_BYPASS);

  // set ac measure clock to measure
  DctmSetACMsrClock(slot, pin, DCTM_AMSR_CLOCK_MEASURE);

  // set ac measure capture to 1 sample, 1kHz, UTP average 1
  DctmSetACMsrCapture(slot, pin, 1, 1e3, 1);

  // set ac measure delay
  DctmSetACMsrDelay(slot, pin, 0.0);

  // stop ac measure
  DctmStopACMsr(slot, pin);

	// clear clipping flags (HYDRA_ACH_CSR bits [12,13])
	DctmWriteReg16(slot, pin, 0x180, BIT(13) | BIT(12));

  return STISTATUS_OK;
}


//#################################################################################################################################################################################
// BOARD
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmConnectTestPoint
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// select test points
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmConnectTestPoint (UINT slot, UINT pin, DCTM_TEST_POINT test_point, DCTM_TEST_POINT_SELECTION selection)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmConnectTestPoint(slot=%d, pin=%d, test_point=%0d, selection=%d)", slot, pin, test_point, selection);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check test point
  if (test_point < DCTM_TEST_POINT_1 || test_point > DCTM_TEST_POINT_2)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid test point %d", slot, pin, test_point);

  // check selection
  if (selection < DCTM_TEST_POINT_SELECTION_DC_MSR_DELAY || selection > DCTM_TEST_POINT_SELECTION_DRIVE_1)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid test point selection %d", slot, pin, selection);

  // check for redundancy
  if (dctm(slot)->GetTestPoint(test_point) == selection)
    return STISTATUS_OK;

  // define bits
  unsigned short value;
  switch (selection)
  {
    case DCTM_TEST_POINT_SELECTION_DC_MSR_DELAY:   value = 0 + pin - 1; break; // 0, 1, 2 or 3
    case DCTM_TEST_POINT_SELECTION_DC_MSR_ACQUIRE: value = 4 + pin - 1; break; // 4, 5, 6 or 7
    case DCTM_TEST_POINT_SELECTION_DRIVE_0:        value = 10;          break; // 10
    case DCTM_TEST_POINT_SELECTION_DRIVE_1:        value = 11;          break; // 11
  }

  // program it
  DctmWriteReg16(slot, 0x045, test_point == DCTM_TEST_POINT_1 ? (BIT(13) | (value << 8)) : (BIT(5) | value));

  // shadow it
  dctm(slot)->ShadowTestPoint(test_point, selection);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetTRMDMode
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetTRMDMode (UINT slot, DCTM_TRMD_MODE mode, double setpoint)
{

    // Debug
    bool pwrUpDebug = (getenv("DCTM_DEBUG_TRMD")!=NULL); 
    FILE *fp = NULL;
    if( pwrUpDebug )
    {
        fp = fopen("/tmp/Dctm_debug.txt", "a");
        fprintf(fp, "DctmSetTRMDMode(%i,%i,%f):  ENTERING\n",slot,mode,setpoint);
        fflush(fp);
    }


  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetTRMDMode(slot=%d, mode=%d, setpoint=%f)", slot, mode, setpoint);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check mode
  if (mode < 0 || mode >= DCTM_TRMD_MODE_NUM)
    return DctmPrint("DCTM SLOT=%d Invalid TRMD mode %d", slot, mode);

  // duty cycle on mode
  if (mode == DCTM_TRMD_MODE_DUTY_CYCLE_ON)
  {
      if( pwrUpDebug ) fprintf(fp, "DctmSetTRMDMode (slot,mode,setpoint):  DCTM_TRMD_MODE_DUTY_CYCLE_ON\n");
      if( pwrUpDebug ) fflush(fp);

    // set period of 16.284kHz and enable thermal filter circuit with duty cycle of 0x51E (HYDRA_TMHD_FREQ_ADDR bits [14..13,11] + [15,12])
    DctmWriteReg16(slot, 0x044, BIT(15) | BIT(12) | BIT(11) | 0x51E);

    // set to sqrt duty cycle off (HYDRA_THMD_BYPASS bits [15])
    DctmWriteReg16(slot, 0x04E, BIT(15));
  }

  // servo on mode
  else
  {
      if( pwrUpDebug ) fprintf(fp, "DctmSetTRMDMode (slot,mode,setpoint):  DCTM_TRMD_MODE_SERVO_ON\n");
      if( pwrUpDebug ) fflush(fp);

    // read setpoint calfactor
    if (setpoint == 0.0 && dctm(slot)->GetCalibration())
      setpoint = dctm(slot)->GetCalibration()->GetDCTemperatureSetPoint();

      // set period of 16.284kHz and enable thermal filter circuit (HYDRA_TMHD_FREQ_ADDR bits [14..13,11] + [15,12])
      DctmWriteReg16(slot, 0x044, BIT(15) | BIT(12));

      // set both high gain 1 and 2 to 16x and apply setpoint (HYDRA_THMD_SETPOINT bits [14..13,11..0] + [15,12])
      unsigned short setpoint12 = (unsigned short)((setpoint - 123.92) * (float)0xFFF / 4.095 / -49.0918);
      DctmWriteReg16(slot, 0x04C, BIT(15) | BIT(14) | BIT(13) | BIT(12) | setpoint12);

      // set divide accumulation to 0 and # of points to accumulate to 1024 (HYDRA_THMD_ACCUM_W1 bits [12..8,3..0] + [15,7])
      unsigned int points = 1024;
      DctmWriteReg16(slot, 0x04A, BIT(15) | BIT(7) | (points >> 16) & 0x000F);
      DctmWriteReg16(slot, 0x04B, points & 0xFFFF);

      // set divider to 8 = 2^3 (HYDRA_THMD_CLAMP bits [4..0] + [7])
      DctmWriteReg16(slot, 0x04D, BIT(7) | 3);

      // set to bypass second filter (HYDRA_THMD_BYPASS bits [6..0] + [11])
      DctmWriteReg16(slot, 0x04E, BIT(11) | BIT(2));
  }

      if( pwrUpDebug )
    {
        fprintf(fp, "DctmSetTRMDMode (slot,mode,setpoint):  EXITING\n");
        fflush(fp);
        fclose(fp);
    }

  return STISTATUS_OK;
}

//#################################################################################################################################################################################
// DC
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmConnectDC
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// closes the specified relays/switches (using a 64 bit mask for all relays/switches)
// relays/switches are defined as DCTM_DC_CONN_??? in GDctm.h
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmConnectDC (UINT slot, UINT pin, unsigned long long relays_close)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmConnectDC(slot=%d, pin=%d, relays=%016llX)", slot, pin, relays_close);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check relays against mask
  if (relays_close & ~(DCTM_DC_CONN_MASK))
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC relays %016llX requested to be connected", slot, pin, relays_close & ~(DCTM_DC_CONN_MASK));

  // close relays if requested
  for (short relay = 0 ; relay < DCTM_DC_RELAY_NUM ; relay++)
    if (relays_close & (1LL << relay))
      //if (!(dctm(slot)->GetDCConnect(pin) & (1LL << relay)))
        DctmWriteReg16(slot, pin, idctm.GetDCRelayAddress((DCTM_DC_RELAY)relay), idctm.GetDCRelayClose((DCTM_DC_RELAY)relay));

  // shadow connections (saves relays that were forced to be closed)
  dctm(slot)->ShadowDCConnect(pin, relays_close);

  // shadow relays status (saves all relays closed including the ones affected by the internal logic)
  dctm(slot)->ShadowDCRelays(pin, DctmGetDCRelaysLogic(slot, pin));

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    for (short relay = 0 ; relay < DCTM_DC_RELAY_NUM ; relay++)
      if (relays_close & (1LL << relay))
        DctmPrint("  %s", idctm.GetDCRelayLabel((DCTM_DC_RELAY)relay));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmDisconnectDC
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// opens the specified relays/switches (using a 64 bit mask for all relays/switches)
// relays/switches are defined as DCTM_CONN_??? in GDctm.h
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmDisconnectDC (UINT slot, UINT pin, unsigned long long relays_open)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmDisconnectDC(slot=%d, pin=%d, relays=%016llX)", slot, pin, relays_open);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check relays to open againt mask
  if (relays_open & ~(DCTM_DC_CONN_MASK))
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC relays %016llX requested to be disconnected", slot, pin, relays_open & ~(DCTM_DC_CONN_MASK));

  // open relays if requested
  for (short relay = 0 ; relay < DCTM_DC_RELAY_NUM ; relay++)
    if (relays_open & (1LL << relay))
      //if (dctm(slot)->GetDCConnect(pin) & (1LL << relay))
        DctmWriteReg16(slot, pin, idctm.GetDCRelayAddress((DCTM_DC_RELAY)relay), idctm.GetDCRelayOpen((DCTM_DC_RELAY)relay));

  // shadow disconnections (saves relays that were forced to be closed)
  dctm(slot)->ShadowDCDisconnect(pin, relays_open);

  // shadow relays status (saves all relays closed including the ones affected by the internal logic)
  dctm(slot)->ShadowDCRelays(pin, DctmGetDCRelaysLogic(slot, pin));

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    for (short relay = 0 ; relay < DCTM_DC_RELAY_NUM ; relay++)
      if (relays_open & (1LL << relay))
        DctmPrint("  %s", idctm.GetDCRelayLabel((DCTM_DC_RELAY)relay));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGenerateDCSelfTestTriggers
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// generates all self test mode source and/or measure triggers as defined in DctmStartDCSrc and/or DctmStartDCMsr
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmGenerateDCSelfTestTriggers (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGenerateDCSelfTestTriggers(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // define self test mode
  unsigned short bits = 0;

  // check for dc source
  if (dctm(slot)->GetDCSrcTrigger(pin) == DCTM_DSRC_TRIGGER_SELF)
    bits |= BIT(0) | BIT(1);

  // check for dc measure
  if (dctm(slot)->GetDCMsrTrigger(pin) == DCTM_DMSR_TRIGGER_SELF)
    bits |= BIT(2) | BIT(3);

  // generate triggers (HYDRA_CH_CSR bits [0] + [1] for src and/or [2] + [3] for msr)
  DctmWriteReg16(slot, pin, 0x080, bits);
  WaitWithSlotWrite(0, slot);// add wait for new cpu

  return STISTATUS_OK;
}


//#################################################################################################################################################################################
// DC SOURCE
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetDCSrcOutput
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the current stable source output value produced by the signal generator in volts
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmGetDCSrcOutput (UINT slot, UINT pin, double *src_output)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetDCSrcOutput(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // read data (HYDRA_CH_SS_W0/1/2)
  long long output = (long long)(((unsigned long long)DctmReadReg16(slot, pin, 0x0B2) << 48) |
                                 ((unsigned long long)DctmReadReg16(slot, pin, 0x0B3) << 32) | 
                                 ((unsigned long long)DctmReadReg16(slot, pin, 0x0B4) << 16));

  // convert to volts (+/-16V)
  *src_output = (double)output / (double)(1LL << 59);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmLoadDCSrcFactors
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// copy calfactors from memory (previously loaded from file during power up) into the FPGA
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmLoadDCSrcFactors (UINT slot)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmLoadDCSrcFactors(slot=%d)", slot);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // for all 4 channels
  for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
  {
    // for all differential modes
    for (unsigned short diff = 0 ; diff < DCTM_DSRC_DIFF_MODE_NUM ; diff++)
    {
      // for all ranges
      for (unsigned short range = 0 ; range < DCTM_DSRC_RANGE_NUM ; range++)
      {
        // load cal factors
        DctmLoadDCSrcGainFactor (slot, pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range);
        DctmLoadDCSrcOffsetFactor (slot, pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range);
        DctmLoadDCSrcMatchGainFactor (slot, pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range);
        DctmLoadDCSrcLinearityFactors (slot, pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range);
      }

      // load common mode rejection ratio cal factor
      DctmLoadDCSrcCMRRCodeFactor (slot, pin, (DCTM_DSRC_DIFF_MODE)diff);
    }
  }

  // Read the BoardID register so as to flush the above register writes completely before moving on
  DctmReadReg16(slot, 0x0);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcBuckRefDAC
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// cal only / no shadow
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcBuckRefDAC (UINT slot, unsigned short code)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcBuckRefDAC(slot=%d, code=%08X)", slot, code);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // program it
  DctmWriteReg16(slot, 0x043, code);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcBuckRefMode
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// cal only / no shadow
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcBuckRefMode (UINT slot, UINT pin, DCTM_DSRC_BUCK_REF_MODE mode)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcBuckRefMode(slot=%d, pin=%d, mode=%d)", slot, pin, mode);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // program it
  DctmWriteReg16(slot, 0x046, mode == DCTM_DSRC_BUCK_REF_MODE_ON ? (pin%2 ? BIT(7) : BIT(6)) : 0);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcCoarseDAC
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects which of the 2 stable source main DACs to be the coarse DAC using DCTM_DSRC_COARSE_DAC definitions in GDctm.h
// DAC1 (DCTM_DSRC_COARSE_DAC_DAC1) is selected by default at reset
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcCoarseDAC (UINT slot, UINT pin, DCTM_DSRC_COARSE_DAC coarse_dac)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcCoarseDAC(slot=%d, pin=%d, DAC=%d)", slot, pin, (short)coarse_dac);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check for redundancy
  if (dctm(slot)->GetDCSrcCoarseDAC(pin) == coarse_dac)
    return STISTATUS_OK;

  // program it (HYDRA_CH_DSRC_SR_CHAN_REG0 bits [0] + [1])
  DctmWriteReg16(slot, pin, 0x0C6, BIT(1) | (coarse_dac == DCTM_DSRC_COARSE_DAC_DAC2 ? BIT(0) : 0));

  // shadow it
  dctm(slot)->ShadowDCSrcCoarseDAC(pin, coarse_dac);

  return STISTATUS_OK;
}
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcConnection
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcConnection (UINT slot, UINT pin, DCTM_DSRC_CONN conn)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcConnection(slot=%d, pin=%d, conn=%d)", slot, pin, conn);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check connection
  if (conn < 0 || conn >= DCTM_DSRC_CONN_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC source connection %d", slot, pin, conn);

  // set full/pseudo differential mode if measure in direct mode
  if (dctm(slot)->GetDCMsrMode(pin) == DCTM_DMSR_MODE_DIRECT)
    DctmSetDCSrcDiffMode(slot, pin, idctm.GetDCSrcConnectionDiffMode(conn));

  // determine relays connected on measure side (we should not disconnect them)
  DCTM_DMSR_CONN msr_conn = dctm(slot)->GetDCMsrConnection(pin);
  unsigned long long msr_relays = 0LL;
  if (msr_conn != DCTM_DMSR_CONN_UNKNOWN)
    if (dctm(slot)->GetDCMsrMode(pin) == DCTM_DMSR_MODE_DIRECT)
      msr_relays = idctm.GetDCMsrConnectionRelaysDirect(msr_conn) | idctm.GetDCMsrConnectionRelaysAB(msr_conn, pin);
    else
      msr_relays = idctm.GetDCMsrConnectionRelaysNull(msr_conn) | idctm.GetDCMsrConnectionRelaysAB(msr_conn, pin);

  // disconnect unnecessary relays
  DctmDisconnectDC(slot, pin, (~(idctm.GetDCSrcConnectionRelays(conn))) & DCTM_DC_CONN_SRC_ALL & (~msr_relays));

  // connect necessary relays
  DctmConnectDC(slot, pin, idctm.GetDCSrcConnectionRelays(conn) | idctm.GetDCSrcConnectionRelaysAB(conn, pin));

  // shadow connection
  dctm(slot)->ShadowDCSrcConnection(pin, conn);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcDAC
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets one of the 4 stable source DACs to the specified code based on DCTM_DSRC_DAC definitions in GDctm.h
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcDAC (UINT slot, UINT pin, DCTM_DSRC_DAC dac, unsigned short code)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcDAC(slot=%d, pin=%d, dac=%d code=%04X)", slot, pin, dac, code);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // internal DACs registers
  unsigned short regs[DCTM_DSRC_DAC_NUM] =
  {
    0x0B0, // HYDRA_CH_SS_CORS_8831
    0x0B1, // HYDRA_CH_SS_FINE_8830
    0x0AE, // HYDRA_CH_SG_CM_DAC
    0x0AF  // HYDRA_CH_CM_CAL_DAC
  };

  // program corresponding DAC
  DctmWriteReg16(slot, pin, regs[dac], code | (dac == DCTM_DSRC_DAC_CM_RR ? 0x1000 : 0x0000));
  
  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcDiffMode
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects the stable source differential mode (full or pseudo) based on DCTM_DSRC_DIFF_MODE definitions in GDctm.h
// pseudo differential mode (DCTM_DSRC_DIFF_MODE_PSEUDO) is selected by default at reset
// source common mode offset has to be updated (calfactors based on differential mode)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcDiffMode (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcDiffMode(slot=%d, pin=%d, diff=%d)", slot, pin, diff);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check differential mode
  if (diff < 0 || diff >= DCTM_DSRC_DIFF_MODE_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC source differential mode %d", slot, pin, diff);

  // check for redundancy
  if (dctm(slot)->GetDCSrcDiffMode(pin) == diff)
    return STISTATUS_OK;

  // shadow it
  dctm(slot)->ShadowDCSrcDiffMode(pin, diff);

  // program it (HYDRA_CH_DSRC_SR_CHAN_REG0 bit [6] + [7])
  DctmWriteReg16(slot, pin, 0x0C6, BIT(7) | (diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? BIT(6) : 0));

  // apply CMRR DAC cal factor
  unsigned short cmrr_code = DCTM_CAL_DSRC_CMRR_CODE_NOM;
  if (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated() == CCV_PASSED)
    cmrr_code = dctm(slot)->GetCalibration()->GetDCSrcCMRRCode(pin, diff);
  DctmSetDCSrcDAC(slot, pin, DCTM_DSRC_DAC_CM_RR, cmrr_code);

  // update common mode offset for new calfactors (by forcing it)
  if (dctm(slot)->GetDCSrcOffsetMode(pin) == DCTM_DSRC_OFFSET_MODE_DAC)
    if (DctmSetDCSrcOffset(slot, pin, dctm(slot)->GetDCSrcOffset(pin), true) != STISTATUS_OK)
      return STISTATUS_OK;

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcFineBuck
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects the stable source fine buck mode (on or off) based on DCTM_DSRC_FINE_BUCK definitions in GDctm.h
// fine buck off (DCTM_DSRC_FINE_BUCK_OFF) is selected by default at reset
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcFineBuck (UINT slot, UINT pin, DCTM_DSRC_FINE_BUCK fine_buck)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcFineBuck(slot=%d, pin=%d, DAC=%d)", slot, pin, fine_buck);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check for redundancy
  if (dctm(slot)->GetDCSrcFineBuck(pin) == fine_buck)
    return STISTATUS_OK;

  // program it (HYDRA_CH_DSRC_SR_CHAN_REG0 bits [2] + [3])
  DctmWriteReg16(slot, pin, 0x0C6, BIT(3) | (fine_buck == DCTM_DSRC_FINE_BUCK_ON ? BIT(2) : 0));

  // shadow it
  dctm(slot)->ShadowDCSrcFineBuck(pin, fine_buck);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcOffset
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the stable source common mode offset value in volts
// CM_DAC switch is selected
// force is an internal feature to allow update when differential mode changes
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcOffset (UINT slot, UINT pin, double offset, bool force)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcOffset(slot=%d, pin=%d, offset=%f)", slot, pin, offset);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check offset
  if (offset < dctm(slot)->GetDCSrcOffsetMin() || offset > dctm(slot)->GetDCSrcOffsetMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC source common mode offset of %fV", slot, pin, offset);

  // check for redundancy
  if (dctm(slot)->GetDCSrcOffsetMode(pin) == DCTM_DSRC_OFFSET_MODE_DAC && dctm(slot)->GetDCSrcOffset(pin) == offset && !force)
    return STISTATUS_OK;

  // get cal factors
  double cm_offset_gain   = DCTM_CAL_DSRC_OFFSET_GAIN_NOM;
  double cm_offset_offset = DCTM_CAL_DSRC_OFFSET_OFFSET_NOM;
  if (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated() == CCV_PASSED)
  {
    cm_offset_gain = dctm(slot)->GetCalibration()->GetDCSrcOffsetGain(pin, dctm(slot)->GetDCSrcDiffMode(pin));
    cm_offset_offset = dctm(slot)->GetCalibration()->GetDCSrcOffsetOffset(pin, dctm(slot)->GetDCSrcDiffMode(pin));
  }

  // display data
	if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  DC SOURCE CM OFFSET  GAIN = %12.9f  OFFSET = %12.9f", cm_offset_gain, cm_offset_offset);

  // apply cal factors
  double cal_offset = (offset - cm_offset_offset) / cm_offset_gain;

  // calculate as 16 bits (+/-11V)
  unsigned short offset16 = (unsigned short)((1.0 - cal_offset / 11.264) * 0.5 * (double)0xFFFF);

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  DC SOURCE CM OFFSET = %12.9f [%04X]", cal_offset, offset16);

  // program offset (HYDRA_CH_SG_CM_DAC)
  DctmWriteReg16(slot, pin, 0x0AE, offset16);

  // shadow offset
  dctm(slot)->ShadowDCSrcOffset(pin, offset);

  // check for redundancy
  if (dctm(slot)->GetDCSrcOffsetMode(pin) == DCTM_DSRC_OFFSET_MODE_DAC)
    return STISTATUS_OK;

  // select common mode to DAC (HYDRA_CH_DSRC_SR_CHAN_REG0 bit [4] + [5])
  DctmWriteReg16(slot, pin, 0x0C6, BIT(5) | BIT(4));

  // shadow mode to dac
  dctm(slot)->ShadowDCSrcOffsetMode(pin, DCTM_DSRC_OFFSET_MODE_DAC);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcOffsetToGround
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connects the stable source common mode offset to ground by closing CM_GND switch
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcOffsetToGround (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcOffsetToGround(slot=%d, pin=%d)\n", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check for redundancy
  if (dctm(slot)->GetDCSrcOffsetMode(pin) == DCTM_DSRC_OFFSET_MODE_GND)
    return STISTATUS_OK;

  // select common mode to ground (HYDRA_CH_DSRC_SR_CHAN_REG0 bit [4] + [5])
  DctmWriteReg16(slot, pin, 0x0C6, BIT(5));

  // shadow mode to ground
  dctm(slot)->ShadowDCSrcOffsetMode(pin, DCTM_DSRC_OFFSET_MODE_GND);

  // shadow offset to 0V
  dctm(slot)->ShadowDCSrcOffset(pin, 0.0);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcOutput
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the stable source output voltage
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcOutput (UINT slot, UINT pin, double output)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcOutput(slot=%d, pin=%d, output=%f)", slot, pin, output);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set output level in volts (output limits will be checked there)
  if (DctmSetDCSrcStart (slot, pin, output) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set start mode as CPU (HYDRA_CH_SG_MODE bits [12..13] + [14])
  DctmWriteReg16(slot, pin, 0x0A0, BIT(14) | BIT(13));

  // shadow start mode
  dctm(slot)->ShadowDCSrcTrigger(pin, DCTM_DSRC_TRIGGER_CPU);

  // shadow waveform
  dctm(slot)->ShadowDCSrcWaveform(pin, DCTM_DSRC_WAVEFORM_DC);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcRange
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects the stable source output range in V
// 1.375V range is selected by default at reset
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcRange (UINT slot, UINT pin, double level, double* range)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcRange(slot=%d, pin=%d, level=%f)", slot, pin, level);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check level constraints
  if (level < dctm(slot)->GetDCSrcRangeMin() || level > dctm(slot)->GetDCSrcRangeMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC source range of %fV", slot, pin, level);

  // find range
  DCTM_DSRC_RANGE index;
  for (index = (DCTM_DSRC_RANGE)0 ; index < DCTM_DSRC_RANGE_NUM ; ++index)
    if (fabs(level) <= idctm.GetDCSrcRangeVoltage(index))      
    {
      if (range)
        *range = idctm.GetDCSrcRangeVoltage(index);
      break;
    }

  // check for redundancy
  if (dctm(slot)->GetDCSrcRange(pin) == index)
    return STISTATUS_OK;

  // program it (HYDRA_CH_DSRC_SR_CHAN_REG0 bits [8..9] + [10])
  DctmWriteReg16(slot, pin, 0x0C6, idctm.GetDCSrcRangeBits(index));

  // shadow it
  dctm(slot)->ShadowDCSrcRange(pin, index);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcSignalGenerator
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// performs a signal generator setup
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcSignalGenerator (UINT slot, UINT pin, DCTM_DSRC_WAVEFORM waveform, double start, unsigned int steps, double step)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcSignalGenerator(slot=%d, pin=%d, waveform=%d, start=%.10lf, steps=%ld, step=%.10lf)", slot, pin, waveform, start, steps, step);

  // set waveform (ramp or triangle)
  if (DctmSetDCSrcWaveform (slot, pin, waveform) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set initial level in volts
  if (DctmSetDCSrcStart (slot, pin, start) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set number os steps
  if (DctmSetDCSrcSteps (slot, pin, steps) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set step size in volts
  if (DctmSetDCSrcStep (slot, pin, step) != STISTATUS_OK)
    return STISTATUS_ERROR;

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmStartDCSrc
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// starts the signal generator engine as defined in DctmSetDCSrcSignalGenerator()
// engine is stopped first if running
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmStartDCSrc (UINT slot, UINT pin, SYNCBUS_LINE line, unsigned int triggers, double period)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmStartDCSrc(slot=%d, pin=%d, line=%d, triggers=%ld, period=%f)", slot, pin, line, triggers, period);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check line (SYNC1 - SYNC8 or DISABLED)
  if (line < SYNCBUS_LINE_1 || line > SYNCBUS_LINE_DISABLED)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid trigger line %d", slot, pin, line);

  // check # of triggers if self test mode
  if (line == SYNCBUS_LINE_DISABLED && (triggers < dctm(slot)->GetDCSelfTestTriggersMin()  || (triggers > dctm(slot)->GetDCSelfTestTriggersMax() && 
      triggers != 0xFFFFFFFF)))
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid number of triggers %ld for self test mode", slot, pin, triggers);

  // check period if self test mode
  if (line == SYNCBUS_LINE_DISABLED && (period < dctm(slot)->GetDCSelfTestPeriodMin() || period > dctm(slot)->GetDCSelfTestPeriodMax()))
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid self test mode period %fs", slot, pin, period);

  // stop source if running
  if (DctmStopDCSrc(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // if sync trigger
  if (line != SYNCBUS_LINE_DISABLED)
  {
    // setup trigger (HYDRA_CH_SG_MODE bits [12..13] + [14])
    DctmWriteReg16(slot, pin, 0x0A0, BIT(14) | BIT(13) | BIT(12) | BIT(11) | (line << 8));

    // shadow trigger
    dctm(slot)->ShadowDCSrcTrigger(pin, (DCTM_DSRC_TRIGGER)(DCTM_DSRC_TRIGGER_SYNC1 + line));
  }

  // if self trigger
  else
  {
    // program period as multiple of 30ns (HYDRA_CH_ST_SG_FREQ_DIV)
    DctmWriteReg32(slot, pin, 0x088, (unsigned int)((period + 15e-9) / 30e-9) - 1);

    // program triggers (HYDRA_CH_ST_SG_STEP_NO)
    DctmWriteReg32(slot, pin, 0x08A, triggers);

    // setup trigger mode (HYDRA_CH_SG_MODE bits [12..13] + [14])
    DctmWriteReg16(slot, pin, 0x0A0, BIT(14) | BIT(12));

    // shadow trigger mode
    dctm(slot)->ShadowDCSrcTrigger(pin, DCTM_DSRC_TRIGGER_SELF);
  }

  // start it by setting the busy bit (HYDRA_CH_SG_CNTL bit [8] + [9])
  DctmWriteReg16(slot, pin, 0x0AB, BIT(9) | BIT(8));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmStopDCSrc
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stops the stable source signal generator engine started by DctmStartDCSrc()
// no action if in DC mode (DCTM_DSRC_TRIGGER_CPU)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmStopDCSrc (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmStopDCSrc(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // return if CPU mode
  if (dctm(slot)->GetDCSrcTrigger(pin) == DCTM_DSRC_TRIGGER_CPU)
    return STISTATUS_OK;

  // stop source engine (HYDRA_CH_SG_MODE bits [12..13] + [14])
  DctmWriteReg16(slot, pin, 0x0A0, BIT(14));

  return STISTATUS_OK;
}


//#################################################################################################################################################################################
// DC MEASURE
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetDCMsrOverrangeStatus
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns DC overranging status 
//		option 0 : any overrange
//		option 1 : HI+ overrange
//		option 2 : HI- overrange
//		option 3 : LO+ overrange
//		option 4 : LO- overrange
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmGetDCMsrOverrangeStatus (UINT slot, UINT pin, int overrangeFlag, bool* clipping )
{
	// display data
	if (DctmDebug != DCTM_DEBUG_OFF)
		DctmPrint("DctmGetDCMsrOverrangeStatus(slot=%d, pin=%d, flag=%d)", slot, pin, overrangeFlag );

	// check slot and pin
	if (DctmValidate(slot, pin) != STISTATUS_OK)
		return STISTATUS_ERROR;

	*clipping = false;
    unsigned short value	= DctmReadReg16(slot, pin, 0x080);
    unsigned short bit[4]	= {BIT(13), BIT(12), BIT(11), BIT(10)};

	switch ( overrangeFlag )
	{
		case	0 :
		{
			for (short i = 0 ; i < 4 ; i++)
			{
				if ( (bool)(value & bit[i]) )		//	any overrange bit will do
				{
					*clipping = true;
					break;
				}
			}
			break;
		}
		case	1 :
		{
			*clipping = (bool)(value & BIT(13));
			break;
		}
		case	2 :
		{
			*clipping = (bool)(value & BIT(12));
			break;
		}
		case	3 :
		{
			*clipping = (bool)(value & BIT(11));
			break;
		}
		case	4 :
		{
			*clipping = (bool)(value & BIT(10));
			break;
		}
	}
	return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetDCMsrPointsCaptured
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the number of points actually captured (if triggers were skipped)
// reports an error if number of points captured is greater than the actual number of points requested to be captured
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmGetDCMsrPointsCaptured (UINT slot, UINT pin, unsigned int* points)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetDCMsrPointsCaptured(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // get number of points actually captured so far (HYDRA_CH_CAP_COUNT_W0/1) or make it all if simulation
  *points = dctm(slot)->GetDCMsrPoints(pin);
  if (!StiIDriver::IsEmulating())
    *points = DctmReadReg32(slot, pin, 0x0EA);

  // check against # of points requested
  if (*points > dctm(slot)->GetDCMsrPoints(pin))
    return DctmPrint("The number of points captured (%d) is greater than the number of points requested (%d)", *points, dctm(slot)->GetDCMsrPoints(pin));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetDCMsrValue
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the last captured dc meter value in V defined by DCTM_DMSR_RESULT in GDctm.h (SS+HI-LO, HI-LO, Hi or LO)
// cal factors are applied if applicable
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmGetDCMsrValue (UINT slot, UINT pin, DCTM_DMSR_RESULT result, double *msr_value)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetDCMsrValue(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check result
  if (result < 0 || result >= DCTM_DMSR_RESULT_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid measure result type %d", slot, pin, result);

  // get values
  double hi, lo, mh, ml;
  DctmGetDCMsrValues(slot, pin, &hi, &lo, &mh, &ml);

  // return requested value
  switch (result)
  {
    case DCTM_DMSR_RESULT_HI_LO : *msr_value = hi - lo; break;
    case DCTM_DMSR_RESULT_HI    : *msr_value = hi;      break;
    case DCTM_DMSR_RESULT_LO    : *msr_value = lo;      break;
    case DCTM_DMSR_RESULT_MH_ML : *msr_value = mh - ml; break;
    case DCTM_DMSR_RESULT_MH    : *msr_value = mh;      break;
    case DCTM_DMSR_RESULT_ML    : *msr_value = ml;      break;
  }

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetDCMsrValues
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the last captured dc meter values in V
// . get calfactors: hi/lo gain, hi/lo offset and hi/lo cm gain
// . get measure logic factors: hi/lo cm and hi/lo ss
// . get source common mode offset
// . get source output
// . calculate measure factor
// . read current hi/lo capture from registers 0xEC/ED and 0xEE/EF
// . calculate hi/lo/mh/ml values by applying calfactors and cm/ss values where applicable
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmGetDCMsrValues (UINT slot, UINT pin, double *hi, double* lo, double* mh, double* ml)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetDCMsrValues(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // get calfactors
  double hi_gain, lo_gain, hi_offset, lo_offset, hi_cm_gain, lo_cm_gain;
  DctmGetDCMsrFactors (slot, pin, &hi_gain, &lo_gain, &hi_offset, &lo_offset, &hi_cm_gain, &lo_cm_gain);

  // get logic for adding commom mode and/or stable source data
  short hi_cm, lo_cm, hi_ss, lo_ss;
  DctmGetDCMsrLogicFactors(slot, pin, &hi_cm, &lo_cm, &hi_ss, &lo_ss);

  // get dc source output
  double ss;
  DctmGetDCSrcOutput (slot, pin, &ss);

  // get dc source common mode offset
  double cm = dctm(slot)->GetDCSrcOffset(pin);

  // calculate measure conversion factor based on range (FACTOR = RANGE * (4.096 / 4.0) / 2^18)
  double factor = idctm.GetDCMsrRangeVoltage(dctm(slot)->GetDCMsrRange(pin)) / 128000.0;

  // read dc measure hi data and apply conversion and calibration factors (HYDRA_CH_MEAS_DATA_HI_W0/1)
  signed int hi32 = (signed int)DctmReadReg32(slot, pin, 0x0EC);
  *hi = (double)hi32 * factor * hi_gain + hi_offset + hi_cm_gain * (hi_cm * cm + hi_ss * ss);
  *mh = *hi + hi_cm * cm + hi_ss * ss;

  // read dc measure lo data and apply conversion and calibration factors (HYDRA_CH_MEAS_DATA_LO_W0/1)
  signed int lo32 = (signed int)DctmReadReg32(slot, pin, 0x0EE);
  *lo = (double)lo32 * factor * lo_gain + lo_offset + lo_cm_gain * (lo_cm * cm + lo_ss * ss);
  *ml = *lo + lo_cm * cm + lo_ss * ss;

  // debug
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  HI:%12.9fV LO:%12.9fV MH:%12.9fV ML:%12.9fV SS:%12.9fV CM:%12.9fV FACTOR:%d", *hi, *lo, *mh, *ml, ss, cm, factor);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmReadDCMsrCapture
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the last capture as differential values (PSEUDO DIFF = SS+HI-LO, FULL DIFF = 2*SS+HI-LO) in V
// cal factors are applied if applicable
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmReadDCMsrCapture (UINT slot, UINT pin, double* data, double wait, bool* clipping, bool dut)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmReadDCMsrCapture(slot=%d, pin=%d, wait=%f, dut=%d)", slot, pin, wait, dut);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // # of samples acquired per point (average mode = 1)
  unsigned int samples_acquired = 1;
  if (dctm(slot)->GetDCMsrCaptureMode(pin) == DCTM_DMSR_CAPTURE_MODE_ACQUIRE)
    samples_acquired = dctm(slot)->GetDCMsrSamples(pin);

  // get total # of points
  unsigned int points = dctm(slot)->GetDCMsrPoints(pin) * samples_acquired;

  // create storage and check it
  double* hi = new double[points];
  double* lo = new double[points];
  double* ss = new double[points];
  if (!hi || !lo || !ss)
  {
    delete [] hi;
    delete [] lo;
    delete [] ss;
    return DctmPrint("DCTM SLOT=%d CHAN=%d Memory allocation error");
  }

  // read data
  STISTATUS status = DctmReadDCMsrCapture (slot, pin, hi, lo, ss, wait, clipping, dut);

  // calculate differential value
  if (status == STISTATUS_OK)
    for (unsigned int i = 0 ; i < points ; i++)
      data[i] = hi[i] - lo[i];

  // delete storage
  delete [] hi;
  delete [] lo;
  delete [] ss;

  return status;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmReadDCMsrCapture
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the last capture as individual values (SS, HI and LO) all in V
// cal factors are applied if applicable
// a check for end of capture is performed before the actual data read and a timeout is considered
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmReadDCMsrCapture (UINT slot, UINT pin, double* hi, double* lo, double* ss, double wait, bool* clipping, bool dut)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmReadDCMsrCapture(slot=%d, pin=%d, wait=%f, dut=%d)", slot, pin, wait, dut);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // calculate # of samples acquired per point requested (average mode = 1)
  unsigned int samples_acquired = 1;
  if (dctm(slot)->GetDCMsrCaptureMode(pin) == DCTM_DMSR_CAPTURE_MODE_ACQUIRE)
    samples_acquired = dctm(slot)->GetDCMsrSamples(pin);

  // calculate total # of points requested to be captured
  unsigned int points_requested = dctm(slot)->GetDCMsrPoints(pin) * samples_acquired;

	// check if timed out
	if (DctmWaitDCMsr(slot, pin, wait) == STISTATUS_WARNING)
	{
		// clear data
		for (unsigned int i = 0 ; i < points_requested ; i++)
			hi[i] = lo[i] = ss[i] = 0.0;

		// return as warning
		return STISTATUS_WARNING;
	}

  // check capture fifo overflow (HYDRA_MEM_STATUS bits [0..3])
  if ((DctmReadReg16(slot, 0x02B) & (pin - 1)) && (!StiIDriver::IsEmulating()))
    DctmPrint("DCTM SLOT=%d CHAN=%d Measure fifo overflow", slot, pin);

  // calculate average divider (acquire mode = 1.0)
  double average_divider = 1.0;
  if (dctm(slot)->GetDCMsrCaptureMode(pin) == DCTM_DMSR_CAPTURE_MODE_AVERAGE)
  {
    double samples_averaged = dctm(slot)->GetDCMsrSamples(pin);
    if (samples_averaged > 16384)
      average_divider = pow(2, (short)(log(samples_averaged-1.0)/log(2))-13);
    average_divider = samples_averaged / average_divider;
  }

  // calculate measure conversion factor based on range and # of samples averaged (RANGE * (4.096 / 4.0) / 2^18 / SAMPLES)
  double factor =  idctm.GetDCMsrRangeVoltage(dctm(slot)->GetDCMsrRange(pin)) / 128000.0 / average_divider;

  // calculate total # of points actually captured (considering skipped triggers)
  unsigned int points_captured;
  if (DctmGetDCMsrPointsCaptured(slot, pin, &points_captured) != STISTATUS_OK)
    return STISTATUS_ERROR;
  points_captured *= samples_acquired;

  // calculate total # number of 16 bit words to read from memory (3 x 32bit words per point = 3 x 2 x 16bit words)
  unsigned int words_to_read = 3 * points_captured * 2;

  // create temporary storage for reading data from memory
  unsigned short* data = new unsigned short[words_to_read];
  if (!data)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Memory allocation error", slot, pin);

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  REQUESTED=%ld  CAPTURED=%ld  ACQUIRED=%d  WORDS=%ld  DIVIDER=%f  FACTOR=%f", points_requested, points_captured, samples_acquired, words_to_read, 
							average_divider, factor);

  // read memory (only valid points)
  if (words_to_read != 0)
    DctmReadMemory(slot, DCTM_STAGE_DC, idctm.GetMemorySize(DCTM_STAGE_DC) / DCTM_CHANNELS_PER_SLOT * (pin - 1), words_to_read, data);

  // get measure calfactors
  double hi_gain, lo_gain, hi_offset, lo_offset, hi_cm_gain, lo_cm_gain;
  DctmGetDCMsrFactors (slot, pin, &hi_gain, &lo_gain, &hi_offset, &lo_offset, &hi_cm_gain, &lo_cm_gain);

  // get logic for adding commom mode and/or stable source data
  short hi_cm, lo_cm, hi_ss, lo_ss;
  DctmGetDCMsrLogicFactors(slot, pin, &hi_cm, &lo_cm, &hi_ss, &lo_ss);

  // get dc source common mode offset
  double cm = dctm(slot)->GetDCSrcOffset(pin);

  // calculate final values (applying cal factors)
  unsigned short* data_tmp = data;
  for (unsigned int i = 0 ; i < points_captured ; i++)
  {
    // read hi, lo and ss values: 2 x 16 bits words converted to a 32 bits signed value
    unsigned int h16, l16;
    h16 = *data_tmp++; 
    l16 = *data_tmp++; 
    signed int hi32 = (signed int)((h16 << 16) | l16);
    h16 = *data_tmp++; 
    l16 = *data_tmp++; 
    signed int lo32 = (signed int)((h16 << 16) | l16);
    h16 = *data_tmp++; 
    l16 = *data_tmp++; 
    signed int ss32 = (signed int)((h16 << 16) | l16);

    // convert stable source value:  28 bits left justified, +/-16V without range dependence (16 / 2^31 = 2^27)
    ss[i] = (double)ss32 / (double)(1 << 27);

    // convert hi and lo measure values and apply calfactors: 17 bits right justified + sign bit left justified
    hi[i] = (double)hi32 * factor * hi_gain + hi_offset + hi_cm_gain * (hi_cm * cm + hi_ss * ss[i]);
    lo[i] = (double)lo32 * factor * lo_gain + lo_offset + lo_cm_gain * (lo_cm * cm + lo_ss * ss[i]);

    // debug all results
    if (DctmDebug == DCTM_DEBUG_DATA)
      DctmPrint("  %06ld HI:%12.9fV [%08X]  LO:%12.9fV [%08X]  SS:%12.9fV [%08X]", i, hi[i], hi32, lo[i], lo32, ss[i], ss32);
  }

  // calculate dut values
  if (dut)
    for (unsigned int i = 0 ; i < points_captured ; i++)
    {
      hi[i] += (hi_cm * cm + hi_ss * ss[i]);
      lo[i] += (lo_cm * cm + lo_ss * ss[i]);
    }

  // clear remaining skipped samples
  for (unsigned int i = points_captured ; i < points_requested ; i++)
    ss[i] = hi[i] = lo[i] = 0.0;

  // return clipping info
  if (clipping)
  {
    unsigned short value = DctmReadReg16(slot, pin, 0x080);
    unsigned short bit[4] = {BIT(13), BIT(12), BIT(11), BIT(10)};
    for (short i = 0 ; i < 4 ; i++)
      clipping[i] = (bool)(value & bit[i]);

    // debug clipping
    if (DctmDebug != DCTM_DEBUG_OFF)
    {
      char* str[] = {"HI+", "HI-", "LO+", "LO-"};
      for (short i = 0 ; i < 4 ; i++)
        if (clipping[i])
          DctmPrint("  OVERRANGE MEASURE %s", str[i]);
    }
  }

  // delete temporary storage
  delete [] data;

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCMsrCapture
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// performs a meter capture setup
// number of points is setup by calling DctmSetDCMsrPoints()
// capture mode (average or acquire) is setup by calling DctmSetDCMsrCaptureMode() and is based on DCTM_DMSR_CAPTURE_MODE definitions in GDctm.h
// number of samples to be averaged or acquired is setup by calling DctmSetDCMsrSamples()
// delay after trigger is setup by calling DctmSetDCMsrDelay()
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCMsrCapture (UINT slot, UINT pin, unsigned int points, DCTM_DMSR_CAPTURE_MODE mode, unsigned int samples, double delay)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCMsrCapture(slot=%d, pin=%d, points=%ld, mode=%d, samples=%ld, delay=%f)", slot, pin, points, mode, samples, delay);

  // set points
  if (DctmSetDCMsrPoints (slot, pin, points) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set mode (average or acquire)
  if (DctmSetDCMsrCaptureMode (slot, pin, mode) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set samples (average or acquire)
  if (DctmSetDCMsrSamples (slot, pin, samples) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set delay
  if (DctmSetDCMsrDelay (slot, pin, delay) != STISTATUS_OK)
    return STISTATUS_ERROR;

  return STISTATUS_OK;
}
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCMsrConnection
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCMsrConnection (UINT slot, UINT pin, DCTM_DMSR_CONN conn)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCMsrConnection(slot=%d, pin=%d, conn=%d)", slot, pin, conn);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check connection
  if (conn < 0 || conn >= DCTM_DMSR_CONN_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure connection %d", slot, pin, conn);

  // determine relays connected on source side (we should not disconnect them)
  DCTM_DSRC_CONN src_conn = dctm(slot)->GetDCSrcConnection(pin);
  unsigned long long src_relays = 0LL;
  if (src_conn != DCTM_DSRC_CONN_UNKNOWN)
    src_relays = idctm.GetDCSrcConnectionRelays(src_conn) | idctm.GetDCSrcConnectionRelaysAB(src_conn, pin);

  // if direct mode
  if (dctm(slot)->GetDCMsrMode(pin) == DCTM_DMSR_MODE_DIRECT)
  {
    // disconnect all relays part of the connection
    DctmDisconnectDC(slot, pin, (~(idctm.GetDCMsrConnectionRelaysDirect(conn))) & DCTM_DC_CONN_MSR_ALL & (~src_relays));

    // connect relays
    DctmConnectDC(slot, pin, idctm.GetDCMsrConnectionRelaysDirect(conn) | idctm.GetDCMsrConnectionRelaysAB(conn, pin));
  }

  // if null mode
  else
  {
    // disconnect all relays part of the connection
    DctmDisconnectDC(slot, pin, (~(idctm.GetDCMsrConnectionRelaysNull(conn))) & DCTM_DC_CONN_MSR_ALL & (~src_relays));

    // connect relays
    DctmConnectDC(slot, pin, idctm.GetDCMsrConnectionRelaysNull(conn) | idctm.GetDCMsrConnectionRelaysAB(conn, pin));

    // set source full/pseudo differential mode
    DctmSetDCSrcDiffMode(slot, pin, idctm.GetDCMsrConnectionDiffMode(conn));
  }

  // shadow connection
  dctm(slot)->ShadowDCMsrConnection(pin, conn);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCMsrFilter
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects the meter filter (200kHz or bypass) based on DCTM_DMSR_FILTER definitions in GDctm.h
// 200kHz low pass filter is selected by default at reset
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCMsrFilter (UINT slot, UINT pin, DCTM_DMSR_FILTER filter)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCMsrFilter(slot=%d, pin=%d, filter=%d)", slot, pin, filter);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check filter
  if (filter < DCTM_DMSR_FILTER_LOWPASS_200KHZ || filter > DCTM_DMSR_FILTER_BYPASS)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure filter %d", slot, pin, filter);

  // check for redundancy
  if (dctm(slot)->GetDCMsrFilter(pin) == filter)
    return STISTATUS_OK;

  // program it (HYDRA_CH_DMTR_SR_CHAN_REG0 bit [8] + [9])
  DctmWriteReg16(slot, pin, 0x0C9, idctm.GetDCMsrFilterBits(filter));

  // shadow it
  dctm(slot)->ShadowDCMsrFilter(pin, filter);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCMsrMode
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects between null mode and direct mode
// . resets the source connection
// . disconnect unnecessary relays
// . connect appropriate relays
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCMsrMode (UINT slot, UINT pin, DCTM_DMSR_MODE mode)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCMsrMode(slot=%d, pin=%d, mode=%d)", slot, pin, mode);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check mode
  if (mode < 0 || mode >= DCTM_DMSR_MODE_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure mode %d", slot, pin, mode);

  // check for redundancy
  if (dctm(slot)->GetDCMsrMode(pin) == mode)
    return STISTATUS_OK;

  // shadow it
  dctm(slot)->ShadowDCMsrMode(pin, mode);

  // reset connection based on new mode
  if (DctmSetDCMsrConnection(slot, pin, dctm(slot)->GetDCMsrConnection(pin)) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // resets source differential mode
  DCTM_DSRC_DIFF_MODE diff_mode;
  if (mode == DCTM_DMSR_MODE_NULL)
    diff_mode = idctm.GetDCMsrConnectionDiffMode(dctm(slot)->GetDCMsrConnection(pin));
  else
    diff_mode = idctm.GetDCSrcConnectionDiffMode(dctm(slot)->GetDCSrcConnection(pin));
  if (DctmSetDCSrcDiffMode(slot, pin, diff_mode) != STISTATUS_OK)
    return STISTATUS_ERROR;

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCMsrRange
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects the meter input voltage range in V
// 11V range is selected by default at reset
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCMsrRange (UINT slot, UINT pin, double level, double* range)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCMsrRange(slot=%d, pin=%d, level=%f)", slot, pin, level);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check level constraints
  if (level < dctm(slot)->GetDCMsrRangeMin() || level > dctm(slot)->GetDCMsrRangeMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure range of %fV", slot, pin, level);

  // find range
  DCTM_DMSR_RANGE index;
  for (index = (DCTM_DMSR_RANGE)0 ; index < DCTM_DMSR_RANGE_NUM ; ++index)
    if (fabs(level) <= idctm.GetDCMsrRangeVoltage(index))      
    {
      if (range)
        *range = idctm.GetDCMsrRangeVoltage(index);
      break;
    }

  // check for redundancy
  if (dctm(slot)->GetDCMsrRange(pin) == index)
    return STISTATUS_OK;

  // program it (HYDRA_CH_DMTR_SR_CHAN_REG0 bits 0, 2, 4 and 5)
  DctmWriteReg16(slot, pin, 0x0C9, idctm.GetDCMsrRangeBits(index));

  // shadow it
  dctm(slot)->ShadowDCMsrRange(pin, index);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCMsrSignalInversion
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// inverts measure DUT relay signals
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCMsrSignalInversion (UINT slot, UINT pin, DCTM_DMSR_INVERSION hi, DCTM_DMSR_INVERSION lo)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCMsrRange(slot=%d, pin=%d, hi=%d, lo=%d)", slot, pin, hi, lo);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check constraints
  if (hi < (DCTM_DMSR_INVERSION)0 || hi >= DCTM_DMSR_INVERSION_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure signal inversion mode %d", slot, pin, hi);

  // check constraints
  if (lo < (DCTM_DMSR_INVERSION)0 || lo >= DCTM_DMSR_INVERSION_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure signal inversion mode %d", slot, pin, lo);

  // program it (HYDRA_SR_BKPL_CH_REG1 bits [10,11,13,14] + [12,15])
  unsigned short hi_bits[DCTM_DMSR_INVERSION_NUM] = { BIT(15), BIT(15) | BIT(14), BIT(15) | BIT(14) | BIT(13) };
  unsigned short lo_bits[DCTM_DMSR_INVERSION_NUM] = { BIT(12), BIT(12) | BIT(11), BIT(12) | BIT(11) | BIT(10) };
  DctmWriteReg16(slot, pin, 0x065, hi_bits[hi] | lo_bits[lo]);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmStartDCMsr
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// starts the meter capture engine as defined in DctmSetDCMsrCapture()
// capture is stopped first is running, by calling DctmStopDCMsr()
// if line = SYNCBUS_LINE_DISABLED and triggers = 0 the capture will start immediatelly
// in this case trigger mode is set to CPU (DCTM_DMSR_TRIGGER_CPU)
// if line = SYNCBUS_LINE_DISABLED and triggers > 0 use DctmGenerateDCSelfTestTriggers() to perform capture
// in this case trigger mode is set to self test (DCTM_DMSR_TRIGGER_SELF)
// if line = SYNCBUS_LINE_1/8 external triggers are needed to perform the capture
// in this case trigger mode is set to SYNC (DCTM_DMSR_TRIGGER_SYNC)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmStartDCMsr (UINT slot, UINT pin, SYNCBUS_LINE line, unsigned int triggers, double period)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmStartDCMsr(slot=%d, pin=%d, line=%d, triggers=%ld, period=%f)", slot, pin, line, triggers, period);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check line (sync1 to sync8 or disabled)
  if (line < SYNCBUS_LINE_1 || line > SYNCBUS_LINE_DISABLED)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure rigger line %d", slot, pin, line);

  // check triggers (if selft test mode)
  if (line == SYNCBUS_LINE_DISABLED && triggers > dctm(slot)->GetDCSelfTestTriggersMax() && triggers != 0xFFFFFFFF)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure number of triggers %ld", slot, pin, triggers);

  // check period (if self test mode)
  if (line == SYNCBUS_LINE_DISABLED && triggers > 0 && (period < dctm(slot)->GetDCSelfTestPeriodMin() || period > dctm(slot)->GetDCSelfTestPeriodMax()))
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid self test mode period %fs", slot, pin, period);

  // stop it first if running
  if (DctmStopDCMsr(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set capture start address (HYDRA_CH_START_ADDR_W0/1)
  unsigned int address = idctm.GetMemorySize(DCTM_STAGE_DC) / DCTM_CHANNELS_PER_SLOT * (pin - 1);
  DctmWriteReg32(slot, 0x030, address);

  // if cpu trigger
  if (line == SYNCBUS_LINE_DISABLED && triggers == 0)
  {
    // setup trigger (HYDRA_CH_MEAS_TRIG bits [12..13] + [14]
    DctmWriteReg16(slot, pin, 0x0E1, BIT(14) | BIT(13));

    // shadow trigger
    dctm(slot)->ShadowDCMsrTrigger(pin, DCTM_DMSR_TRIGGER_CPU);
  }

  // if sync trigger
  else if (line != SYNCBUS_LINE_DISABLED)
  {
    // setup trigger (HYDRA_CH_MEAS_TRIG bits [12..13] + [14]
    DctmWriteReg16(slot, pin, 0x0E1, BIT(14) | BIT(13) | BIT(12) | BIT(11) | (line << 8));

    // shadow trigger
    dctm(slot)->ShadowDCMsrTrigger(pin, (DCTM_DMSR_TRIGGER)(DCTM_DMSR_TRIGGER_SYNC1 + line));
  }

  // if self trigger
  else 
  {
    // program period as multiple of 30ns (HYDRA_CH_ST_MEAS_FREQ_DIV)
    DctmWriteReg32(slot, pin, 0x08C, (unsigned int)(period / 30e-9));

    // program # of triggers (HYDRA_CH_ST_MEAS_STEP_NO)
    DctmWriteReg32(slot, pin, 0x08E, triggers);

    // setup trigger mode
    DctmWriteReg16(slot, pin, 0x0E1, BIT(14) | BIT(12));

    // shadow trigger mode
    dctm(slot)->ShadowDCMsrTrigger(pin, DCTM_DMSR_TRIGGER_SELF);
  }

  // set busy bit and clear error flags (HYDRA_CH_CSR bits [4,8..13] + [5])
  DctmWriteReg16(slot, pin, 0x080, BIT(5) | BIT(4) | BIT(8) | BIT(9) | BIT(10) | BIT(11) | BIT(12) | BIT(13));

	// if self trigger
	if (line == SYNCBUS_LINE_DISABLED && triggers > 0)
	{
		// dummy read to avoid timeout after trigger
		//DctmReadReg16(slot, pin, 0x000);
                WaitWithSlotWrite(12, slot);// wait 12us for the FPGA to process the status bits.
	}

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmStopDCMsr
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stops the meter engine immediatelly if running
// trigger mode is set to cpu
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmStopDCMsr (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmStopDCMsr(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // stop capture if running (HYDRA_CH_CSR bits [2,6,10,14] + [3,7,11,15])
  DctmWriteReg16(slot, pin, 0x080, BIT(5));

  // disable triggers  (HYDRA_CH_MEAS_TRIG bits [12..13] + [14])
  DctmWriteReg16(slot, pin, 0x0E1, BIT(14));

  // shadow trigger
  dctm(slot)->ShadowDCMsrTrigger(pin, DCTM_DMSR_TRIGGER_CPU);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmWaitDCMsr
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// waits for the completion of the measure capture
// times out if applicable
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmWaitDCMsr (UINT slot, UINT pin, double wait)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmWaitDCMsr(slot=%d, pin=%d, wait=%f)", slot, pin, wait);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // wait for measure to be done (or timeout)
  if (!StiIDriver::IsEmulating())
  {
    // save initial time
    timeval t0, t1;
    gettimeofday(&t0, NULL); 
    bool timeout = false;

    // check busy bit (HYDRA_CH_CSR bit [4]) and timeout
    bool busy;
    while ((busy = DctmGetStatus(slot, pin, DCTM_FLAG_DMSR_BUSY)) && !timeout)
    {
      // get time
      gettimeofday(&t1, NULL); 

      // calculate timeout
      timeout = ((t1.tv_sec + t1.tv_usec / 1e6) - (t0.tv_sec + t0.tv_usec / 1e6)) > wait;
    }

    // check if timed out
    if (busy && timeout)
      return STISTATUS_WARNING;
  }

  return STISTATUS_OK;
}


//#################################################################################################################################################################################
// AC
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmConnectAC
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmConnectAC (UINT slot, UINT pin, unsigned long long relays_close)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmConnectAC(slot=%d, pin=%d, relays=%016llX)", slot, pin, relays_close);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check relays to close againt mask
  if (relays_close & ~(DCTM_AC_CONN_MASK))
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC relays %016llX requested to be connected", slot, pin, relays_close & ~(DCTM_AC_CONN_MASK));

  // just return if no relays to close
  if (relays_close == 0LL)
    return STISTATUS_OK;

  // check for mute
  bool mute = false;
  for (short relay = 0 ; relay < DCTM_AC_RELAY_NUM ; relay++)
    if (relays_close & (1LL << relay))
      if (idctm.GetACRelayMute((DCTM_AC_RELAY)relay))
      {
        mute = true;
        break;
      }

  // mute if applicable
  if (mute)
  {
    DctmSetACSrcMute(slot, pin, true);
    WaitWithSlotWrite(200, slot);
  }

  // close relays
  for (short relay = 0 ; relay < DCTM_AC_RELAY_NUM ; relay++)
    if (relays_close & (1LL << relay))
      //if (!(dctm(slot)->GetACConnect(pin) & (1LL << relay)))
        DctmWriteReg16(slot, pin, idctm.GetACRelayAddress((DCTM_AC_RELAY)relay), idctm.GetACRelayClose((DCTM_AC_RELAY)relay));

  // unmute if applicable
  if (mute)
    DctmSetACSrcMute(slot, pin, false);

  // special case for mux
  if (relays_close & DCTM_AC_CONN_MUX)
    dctm(slot)->ShadowACDisconnect(pin, DCTM_AC_CONN_MUX);
  
  // shadow connections
  dctm(slot)->ShadowACConnect(pin, relays_close);

  // shadow relays status
  dctm(slot)->ShadowACRelays(pin, DctmGetACRelaysLogic(slot, pin));

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
  {
    char str1[1000], str2[20];
    strcpy(str1, "");
    for (short relay = 0 ; relay < DCTM_AC_RELAY_NUM ; relay++)
      if (relays_close & (1LL << relay))
      {
        sprintf(str2, "  %s", idctm.GetACRelayLabel((DCTM_AC_RELAY)relay));
        strcat(str1, str2);
      }
    DctmPrint(str1);
  }

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmDisconnectAC
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmDisconnectAC (UINT slot, UINT pin, unsigned long long relays_open)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmDisconnectAC(slot=%d, pin=%d, relays=%016llX)", slot, pin, relays_open);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check relays to open againt mask
  if (relays_open & ~(DCTM_AC_CONN_MASK))
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC relays %016llX requested to be disconnected", slot, pin, relays_open & ~(DCTM_AC_CONN_MASK));

  // just return if no relays to open
  if (relays_open == 0LL)
    return STISTATUS_OK;

  // check for mute
  bool mute = false;
  for (short relay = 0 ; relay < DCTM_AC_RELAY_NUM ; relay++)
    if (relays_open & (1LL << relay))
      if (idctm.GetACRelayMute((DCTM_AC_RELAY)relay))
      {
        mute = true;
        break;
      }

  // mute if applicable
  if (mute)
  {
    DctmSetACSrcMute(slot, pin, true);
    WaitWithSlotWrite(200, slot);
  }

  // open relays
  for (short relay = 0 ; relay < DCTM_AC_RELAY_NUM ; relay++)
    if (relays_open & (1LL << relay))
      //if (dctm(slot)->GetACConnect(pin) & (1LL << relay))
        DctmWriteReg16(slot, pin, idctm.GetACRelayAddress((DCTM_AC_RELAY)relay), idctm.GetACRelayOpen((DCTM_AC_RELAY)relay));

  // unmute if applicable
  if (mute)
    DctmSetACSrcMute(slot, pin, false);

  // shadow disconnections
  dctm(slot)->ShadowACDisconnect(pin, relays_open);

  // shadow relays status
  dctm(slot)->ShadowACRelays(pin, DctmGetACRelaysLogic(slot, pin));

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
  {
    char str1[1000], str2[20];
    strcpy(str1, "");
    for (short relay = 0 ; relay < DCTM_AC_RELAY_NUM ; relay++)
      if (relays_open & (1LL << relay))
      {
        sprintf(str2, "  %s", idctm.GetACRelayLabel((DCTM_AC_RELAY)relay));
        strcat(str1, str2);
      }
    DctmPrint(str1);
  }

  return STISTATUS_OK;
}


//#################################################################################################################################################################################
// AC SOURCE
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetACSrcInitialPhase
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmGetACSrcInitialPhase (UINT slot, UINT pin, double* phase)
{
  // display info
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetACSrcPhaseInterval(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // read back initial phase
  unsigned long long phase48 = (DctmReadReg32(slot, pin, 0x182) << 2) | (DctmReadReg16(slot, pin, 0x181) & 0x0003);
  *phase = dctm(slot)->GetACSrcFrequency(pin) * 2.0 * M_PI * double(phase48) / 4.0 / 192e3;
  *phase = atan2(sin(*phase), cos(*phase)) + DctmGetACMsrFactor(slot, pin, DCTM_AMSR_CAL_FACTOR_PHASE);

  // display info
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  AC SRC INITIAL PHASE = %f (%12llX %f)\n", *phase, phase48, dctm(slot)->GetACSrcFrequency(pin));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcAmplitude
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcAmplitude (UINT slot, UINT pin, double amplitude, unsigned short wave, bool force)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcAmplitude(slot=%d, pin=%d, amplitude=%fV, wave=%d, force=%d)", slot, pin, amplitude, wave, force);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check amplitude constraints (if no force)
  if (~force)
    if (amplitude < dctm(slot)->GetACSrcAmplitudeMin() || amplitude > dctm(slot)->GetACSrcAmplitudeMax())
      return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source amplitude of %fV", slot, pin, amplitude);

  // check amplitude against range (if no force)
  if (~force)
    if (amplitude > idctm.GetACSrcRangeVoltage(dctm(slot)->GetACSrcRange(pin)))
      return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source amplitude of %fV for %fV range", slot, pin, amplitude, idctm.GetACSrcRangeVoltage(dctm(slot)->GetACSrcRange(pin)));

  // check limits
  //if (~force)
  //  if (DctmCheckACSrcLimits(slot, pin, amplitude, dctm(slot)->GetACSrcDifferentialOffset(pin), dctm(slot)->GetACSrcOffset(pin), 
  //                           idctm.GetACSrcRangeVoltage(dctm(slot)->GetACSrcRange(pin))) != STISTATUS_OK)
  //    return STISTATUS_ERROR;

  // check wave index
  if (wave >= DCTM_ASRC_WAVES_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source wave index %d", slot, pin, wave);

  // check for redundancy
  if (dctm(slot)->GetACSrcAmplitude(pin, wave) == amplitude)
    return STISTATUS_OK;

  // shadow it
  dctm(slot)->ShadowACSrcAmplitude(pin, wave, amplitude);

  // program it
  DctmProgramACSrcAmplitude(slot, pin, wave);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcConfiguration
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcConfiguration (UINT slot, UINT pin, DCTM_ASRC_CONFIG config)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcConfiguration(slot=%d, pin=%d, config=%d)", slot, pin, config);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check config
  if (config < 0 || config >= DCTM_ASRC_CONFIG_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source config %d", slot, pin, config);

  // check for redundancy
  if (dctm(slot)->GetACSrcConfig(pin) == config)
    return STISTATUS_OK;

  // shadow config
  dctm(slot)->ShadowACSrcConfig(pin, config);

  // disconnect relays
  DctmDisconnectAC(slot, pin, (~(idctm.GetACSrcConfigRelays(config))) & DCTM_AC_CONN_CONFIG_SRC_ALL);

  // connect relays
  DctmConnectAC(slot, pin, idctm.GetACSrcConfigRelays(config));

  // apply cal factors
  DctmProgramACSrcOffset(slot, pin);
  DctmProgramACSrcCMRR(slot, pin);
  DctmProgramACSrcAmplitude(slot, pin);
  DctmProgramACSrcPhase(slot, pin);
  DctmProgramACSrcDifferentialOffset(slot, pin);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcConnection
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcConnection (UINT slot, UINT pin, DCTM_ASRC_CONN_OUT conn)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcConnection(slot=%d, pin=%d, conn=%d)", slot, pin, conn);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check connection
  if (conn < 0 || conn >= DCTM_ASRC_CONN_OUT_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source connection %d", slot, pin, conn);

  // check for invalid connections
  if (dctm(slot)->GetACMsrMode(pin) == DCTM_AMSR_MODE_NULL)
    if (conn == DCTM_ASRC_CONN_DUT_PSEUDO_DIFF || conn == DCTM_ASRC_CONN_ABUS_PSEUDO_DIFF || conn == DCTM_ASRC_CONN_ABUS_PSEUDO_DIFF_LOOP)
      return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source connection %d while in null config", slot, pin, conn);
  
  // check for redundancy
  if (dctm(slot)->GetACSrcConnection(pin) == conn)
    return STISTATUS_OK;

  // shadow connection
  dctm(slot)->ShadowACSrcConnection(pin, conn);

  // determine relays connected on measure side (we should not disconnect them)
  DCTM_AMSR_CONN msr_conn = dctm(slot)->GetACMsrConnection(pin);
  unsigned long long msr_relays = 0LL;
  if (msr_conn != DCTM_AMSR_CONN_UNKNOWN)
    if (dctm(slot)->GetACMsrMode(pin) == DCTM_AMSR_MODE_DIRECT)
      msr_relays = idctm.GetACMsrConnectionRelaysDirect(msr_conn) | idctm.GetACMsrConnectionRelaysAB(msr_conn, pin);
    else
      msr_relays = idctm.GetACMsrConnectionRelaysNull(msr_conn) | idctm.GetACMsrConnectionRelaysAB(msr_conn, pin);

  // disconnect only relays that are not part of the connection and are not used by the current source connection
  DctmDisconnectAC(slot, pin, (~(idctm.GetACSrcConnectionRelays(conn))) & DCTM_AC_CONN_SRC_ALL & (~msr_relays));

  // connect relays to establish connection
  DctmConnectAC(slot, pin, idctm.GetACSrcConnectionRelays(conn) | idctm.GetACSrcConnectionRelaysAB(conn, pin));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcDAC
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets one of the 2 source DACs to the specified code based on DCTM_ASRC_DAC definitions in GDctm.h
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcDAC (UINT slot, UINT pin, DCTM_ASRC_DAC dac, unsigned short code)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcDAC(slot=%d, pin=%d, dac=%d code=%04X)", slot, pin, dac, code);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // program corresponding DAC (HYDRA_ACH_DAC_CM_V and HYDRA_ACH_DAC_CM_CAL_V)
  if (dac == DCTM_ASRC_DAC_CM_OFFSET)
    DctmWriteReg16(slot, pin, 0x18A, code);
  else
    DctmWriteReg16(slot, pin, 0x18B,  0x1000 | code);
  
  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcDACMute
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// mute the specified DAC
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcDACMute (UINT slot, UINT pin, DCTM_ASRC_DAC dac, bool mute)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcDAC(slot=%d, pin=%d, dac=%d mute=%d)", slot, pin, dac, mute);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // mute corresponding DAC
  DctmWriteReg16(slot, pin, 0x19C, dac == DCTM_ASRC_DAC_SINE ? (mute ? SET(2) : CLEAR(2)) : (mute ? SET(0) : CLEAR(0))); // FIX
  
  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcDifferentialOffset
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcDifferentialOffset (UINT slot, UINT pin, double offset, DCTM_ASRC_DAC dac)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcDifferentialOffset(slot=%d, pin=%d, offset=%f, dac=%d)", slot, pin, offset, dac);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check DC constraints
  if (offset < dctm(slot)->GetACSrcDifferentialOffsetMin() || offset > dctm(slot)->GetACSrcDifferentialOffsetMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source differential offset of %fV", slot, pin, offset);

  // check limits
  //if (DctmCheckACSrcLimits(slot, pin, dctm(slot)->GetACSrcAmplitude(pin), offset, dctm(slot)->GetACSrcOffset(pin), 
  //                         idctm.GetACSrcRangeVoltage(dctm(slot)->GetACSrcRange(pin)))  != STISTATUS_OK)
  //  return STISTATUS_ERROR;

  // check DAC constraints
  if (dac != DCTM_ASRC_DAC_SINE && dac != DCTM_ASRC_DAC_CORRECTION)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source DAC %d", slot, pin, dac);

  // check for redundancy
  if (dctm(slot)->GetACSrcDifferentialOffset(pin) == offset && dctm(slot)->GetACSrcDifferentialOffsetDAC(pin) == dac)
    return STISTATUS_OK;

  // shadow dc
  dctm(slot)->ShadowACSrcDifferentialOffset(pin, offset);

  // shadow dac
  dctm(slot)->ShadowACSrcDifferentialOffsetDAC(pin, dac);

  // program dc
  DctmProgramACSrcDifferentialOffset(slot, pin);

  // program dac
  DctmWriteReg16(slot, pin, 0x19C, dac == DCTM_ASRC_DAC_SINE ? CLEAR(4) : SET(4));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcFilter
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcFilter (UINT slot, DCTM_ASRC_NOTCH filter)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcFilter(slot=%d, filter=%d)", slot, filter);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check filter
  if (filter < 0 || filter >= DCTM_ASRC_NOTCH_NUM)
    return DctmPrint("DCTM SLOT=%d Invalid AC source filter %d", slot, filter);

  // program it (HYDRA_ACH_SRC_SR_CHAN_REG0 bits [8,10,12] + [9,11,13])
  DctmWriteReg16(slot, 0x144, idctm.GetACSrcFilterBits(filter));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcFrequency
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcFrequency (UINT slot, UINT pin, double frequency, unsigned short wave, DCTM_ASRC_DAC dac, bool force)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcFrequency(slot=%d, pin=%d, frequency=%f, wvae=%d, dac=%d, force=%d)", slot, pin, frequency, wave, dac, force);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check frequency constraints
  if (!force)
    if (frequency < dctm(slot)->GetACSrcFrequencyMin() || frequency > dctm(slot)->GetACSrcFrequencyMax())
      return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source frequency of %fHz", slot, pin, frequency);

  // check wave constraints
  if (wave >= DCTM_ASRC_WAVES_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source wave %d", slot, pin, wave);

  // check dac constraints
  if (dac != DCTM_ASRC_DAC_SINE && dac != DCTM_ASRC_DAC_CORRECTION)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source DAC %d", slot, pin, dac);

  // check for redundancy
  if (dctm(slot)->GetACSrcFrequency(pin, wave) == frequency && dctm(slot)->GetACSrcWaveformDAC(pin, wave) == dac)
      return STISTATUS_OK;

  // shadow frequency
  dctm(slot)->ShadowACSrcFrequency(pin, wave, frequency);

  // program wave index (HYDRA_ACH_WAVE_SINE_INDEX bits [0..3] + [4])
  DctmWriteReg16(slot, pin, 0x193, BIT(4) | wave);

  // program frequency using high 48 bits (HYDRA_ACH_WAVE_STEP_LW2/1/0) - Tf * 2PI / 192kHz
  DctmWriteReg48(slot, pin, 0x194, (unsigned long long)(frequency * 2.0 * M_PI / 192e3 * (1LL << 44)));

  // shadow dac selection
  dctm(slot)->ShadowACSrcWaveformDAC(pin, wave, dac);
  
  // program dac selection
  unsigned short dacs = 0x0000;
  for (unsigned short i = 0 ; i < DCTM_ASRC_WAVES_NUM ; i++)
    if (dctm(slot)->GetACSrcWaveformDAC(pin, i) == DCTM_ASRC_DAC_CORRECTION)
        dacs |= (1 << i);
  DctmWriteReg16(slot, pin, 0x19D, dacs);

  // if f1 (for now)
  if (wave == 1)
  {
    // calculate interval
    unsigned int interval = 1;
    if (frequency > 0.0)
    {
      interval = (unsigned int)(frequency * 10e3);
      for (short i = 0 ; i < 13 ; i++)
        interval /= (interval % 2 ? 1 : 2);
      interval /= (interval % 3 ? 1 : 3);
      for (short i = 0 ; i < 7 ; i++)
        interval /= (interval % 5 ? 1 : 5);
      interval = (unsigned int)(192e3 * (double)interval / frequency);
    }
    
    // check interval for redundancy
    if (dctm(slot)->GetACSrcInterval(pin) != interval)
    {
      // shadow it
      dctm(slot)->ShadowACSrcInterval(pin, interval);
    
      // program it
      DctmWriteReg32(slot, pin, 0x18E, interval);
    }
    
    // apply cal factors
    DctmProgramACSrcAmplitude(slot, pin);
    DctmProgramACSrcPhase(slot, pin);
    DctmProgramACSrcDifferentialOffset(slot, pin);
    
    // display info
    if (DctmDebug != DCTM_DEBUG_OFF)
      DctmPrint("  AC SRC INTERVAL = %d\n", interval);
  }

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcFundamental
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcFundamental (UINT slot, UINT pin, double frequency, double amplitude, double phase, double dc, bool force)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcFundamental(slot=%d, pin=%d, frequency=%f, amplitude=%f, phase=%f, dc=%f, force=%d)", slot, pin, frequency, amplitude, phase, dc, force);

  // set f0 to 0Hz, 0V, 0rad
  if (DctmSetACSrcWaveform (slot, pin, 0.0, 0.0, 0.0, 0, DCTM_ASRC_DAC_SINE) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set f2-f10 to 0Hz, 0V, 0rad
  for (unsigned short wave = 2 ; wave < DCTM_ASRC_WAVES_NUM ; wave++)
    if (DctmSetACSrcWaveform (slot, pin, frequency * wave, 0.0, 0.0, wave, DCTM_ASRC_DAC_CORRECTION, true) != STISTATUS_OK)
      return STISTATUS_ERROR;

  // set f1
  if (DctmSetACSrcWaveform (slot, pin, frequency, amplitude, phase, 1, DCTM_ASRC_DAC_SINE, force) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set DC offset in V
  if (DctmSetACSrcDifferentialOffset (slot, pin, dc, DCTM_ASRC_DAC_SINE) != STISTATUS_OK)
    return STISTATUS_ERROR;

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcHarmonic
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcHarmonic (UINT slot, UINT pin, unsigned short wave, double amplitude, double phase)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcHarmonic(slot=%d, pin=%d, wave=%d amplitude=%f, phase=%f)", slot, pin, wave, amplitude, phase);

  // set harmonic
  if ((dctm(slot)->GetACSrcFrequency(pin) * wave) <= dctm(slot)->GetACSrcFrequencyMax())
    if (DctmSetACSrcWaveform (slot, pin, dctm(slot)->GetACSrcFrequency(pin, 1) * wave, amplitude, phase, wave, DCTM_ASRC_DAC_CORRECTION) != STISTATUS_OK)
      return STISTATUS_ERROR;

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcOffset
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcOffset (UINT slot, UINT pin, double offset)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcOffset(slot=%d, pin=%d, offset=%f)", slot, pin, offset);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check offset against constraints
  if (offset < dctm(slot)->GetACSrcOffsetMin() || offset > dctm(slot)->GetACSrcOffsetMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source common mode offset of %fV", slot, pin, offset);

  // check limits
  //if (DctmCheckACSrcLimits(slot, pin, dctm(slot)->GetACSrcAmplitude(pin), dctm(slot)->GetACSrcDifferentialOffset(pin), offset, 
  //                         idctm.GetACSrcRangeVoltage(dctm(slot)->GetACSrcRange(pin)))  != STISTATUS_OK)
  //  return STISTATUS_ERROR;

  // check for redundancy
  if (dctm(slot)->GetACSrcOffset(pin) == offset)
    return STISTATUS_OK;

  // shadow offset
  dctm(slot)->ShadowACSrcOffset(pin, offset);

  // set offset
  DctmProgramACSrcOffset(slot, pin);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcMute
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// mute the ac source (by muting both DACs)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcMute (UINT slot, UINT pin, bool mute)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcMute(slot=%d, pin=%d, mute=%d)", slot, pin, mute);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check for redundancy
  if (dctm(slot)->GetACSrcDACMute(pin, DCTM_ASRC_DAC_SINE) == mute && dctm(slot)->GetACSrcDACMute(pin, DCTM_ASRC_DAC_CORRECTION) == mute)
    return STISTATUS_OK;

  // shadow it
  dctm(slot)->ShadowACSrcDACMute(pin, DCTM_ASRC_DAC_SINE, mute);
  dctm(slot)->ShadowACSrcDACMute(pin, DCTM_ASRC_DAC_CORRECTION, mute);

  // mute/unmute both DACs
  DctmWriteReg16(slot, pin, 0x19C, mute ? SET(2) | SET(0) : CLEAR(2) | CLEAR(0));
  
  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcPhase
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcPhase (UINT slot, UINT pin, double phase, unsigned short wave)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcPhase(slot=%d, pin=%d, phase=%f wave=%d)", slot, pin, phase, wave);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check wave index
  if (wave >= DCTM_ASRC_WAVES_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source wave %d", slot, pin, wave);

  // check for redundancy
  if (dctm(slot)->GetACSrcPhase(pin, wave) == phase)
    return STISTATUS_OK;

  // shadow it
  dctm(slot)->ShadowACSrcPhase(pin, wave, phase);

  // program it
  DctmProgramACSrcPhase(slot, pin, wave);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcRange
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcRange (UINT slot, UINT pin, double level, double* range, bool force)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcRange(slot=%d, pin=%d, level=%f, force=%d)", slot, pin, level, force);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check level constraints
  if (!force)
    if (level < dctm(slot)->GetACSrcAmplitudeMin() || level > dctm(slot)->GetACSrcAmplitudeMax())
      return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source range of %fV", slot, pin, level / (dctm(slot)->GetACMsrMode(pin) == DCTM_AMSR_MODE_DIRECT ? 1 : 10));

  // find range
  DCTM_ASRC_RANGE index;
  for (index = (DCTM_ASRC_RANGE)0 ; index < DCTM_ASRC_RANGE_NUM ; ++index)
    if (fabs(level) <= idctm.GetACSrcRangeVoltage(index))      
    {
      if (range)
        *range = idctm.GetACSrcRangeVoltage(index);
      break;
    }

  // check limits
  //if (~force)
  //  if (DctmCheckACSrcLimits(slot, pin, dctm(slot)->GetACSrcAmplitude(pin), dctm(slot)->GetACSrcDifferentialOffset(pin), dctm(slot)->GetACSrcOffset(pin), 
  //                           idctm.GetACSrcRangeVoltage(index))  != STISTATUS_OK)
  //    return STISTATUS_ERROR;

  // check for redundancy
  if (dctm(slot)->GetACSrcRange(pin) == index)
    return STISTATUS_OK;

  // shadow it (before reset amplitude)
  dctm(slot)->ShadowACSrcRange(pin, index);

  // reset amplitude (before change range and if already defined)
  //double amplitude = dctm(slot)->GetACSrcAmplitude(pin);
  //if (force)
  //  if (DctmSetACSrcAmplitude (slot, pin, 0.0, 1, true) != STISTATUS_OK)
  //    return STISTATUS_ERROR;
  //if (amplitude != MAXDOUBLE)
  //  if (amplitude <= idctm.GetACSrcRangeVoltage(index))
  //    if (DctmSetACSrcAmplitude (slot, pin, amplitude, 1, true) != STISTATUS_OK)
  //      return STISTATUS_ERROR;

  // mute source
  //DctmSetACSrcMute(slot, pin, true);
  //WaituSec(200);

  // program range (HYDRA_ACH_SRC_SR_CHAN_REG0 bits [0,2,4,6] + [1,3,5,7])
  if (dctm(slot)->GetFPGARevision(DCTM_STAGE_AC) < 25 || dctm(slot)->GetACSrcRunning(pin))
    DctmWriteReg16(slot, pin, 0x1C6, idctm.GetACSrcRangeBits(index));

  // apply cal factors
  DctmProgramACSrcOffset(slot, pin);
  DctmProgramACSrcCMRR(slot, pin);
  DctmProgramACSrcAmplitude(slot, pin);
  DctmProgramACSrcPhase(slot, pin);
  DctmProgramACSrcDifferentialOffset(slot, pin);

  // unmute source
  //DctmSetACSrcMute(slot, pin, false);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcTrigger
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects the trigger to start the AC source engine
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcTrigger (UINT slot, UINT pin, DCTM_ASRC_TRIGGER trigger)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcTrigger(slot=%d, pin=%d, trigger=%d)", slot, pin, trigger);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check trigger mode
  if (trigger < 0 || trigger > DCTM_ASRC_TRIGGER_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source trigger %d", slot, pin, trigger);

  // shadow it
  dctm(slot)->ShadowACSrcTrigger(pin, trigger);

  // program it (HYDRA_ACH_WAVE_CNTL bits [0..2,4,5] + [3,6])
  DctmWriteReg16(slot, pin, 0x18D, BIT(6) | BIT(5) | (trigger == DCTM_ASRC_TRIGGER_CPU ? 0 : BIT(4) | BIT(3) | ((short)(trigger - DCTM_ASRC_TRIGGER_SYNC1))));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcWaveform
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcWaveform (UINT slot, UINT pin, double frequency, double amplitude, double phase, unsigned short wave, DCTM_ASRC_DAC dac, bool force)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcWaveform(slot=%d, pin=%d, frequency=%f, amplitude=%f, phase=%f, wave=%d, dac=%d, force=%d)", slot, pin, frequency, amplitude, phase, wave, dac, force);

  // set frequency in Hz
  if (DctmSetACSrcFrequency (slot, pin, frequency, wave, dac, force) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set amplitude in V
  if (DctmSetACSrcAmplitude (slot, pin, amplitude, wave, force) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // set phase in radians
  if (DctmSetACSrcPhase (slot, pin, phase, wave) != STISTATUS_OK)
    return STISTATUS_ERROR;

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACSrcWaveformShape
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACSrcWaveformShape (UINT slot, UINT pin, DCTM_ASRC_WAVEFORM waveform)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACSrcWaveformShape(slot=%d, pin=%d, waveform=%d)", slot, pin, waveform);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check waveform
  if (waveform < 0 || waveform >= DCTM_ASRC_WAVEFORM_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source waveform %d", slot, pin, waveform);

  // check for redundancy
  if (dctm(slot)->GetACSrcWaveform(pin) == waveform)
    return STISTATUS_OK;

  // shadow config
  dctm(slot)->ShadowACSrcWaveform(pin, waveform);

  // program it
  DctmWriteReg16(slot, pin, 0x19C, waveform == DCTM_ASRC_WAVEFORM_SINE ? CLEAR(6) : SET(6));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmStartACSrc
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmStartACSrc (UINT slot, UINT pin, SYNCBUS_LINE line)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmStartACSrc(slot=%d, pin=%d, line=%d)", slot, pin, line);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check trigger line against constraints
  if (line < SYNCBUS_LINE_1 || line > SYNCBUS_LINE_DISABLED)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid trigger line %d", slot, pin, line);

  // stop if running
  if (DctmStopACSrc(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // program dc code (FIX)
  if (dctm(slot)->GetFPGARevision(DCTM_STAGE_AC) >= 25)
    DctmWriteReg32(slot, pin, 0x19E, 0x01000000);

  // wait for pre warm
  WaitWithSlotWrite(100, slot);

  // program range (HYDRA_ACH_SRC_SR_CHAN_REG0 bits [0,2,4,6] + [1,3,5,7])
  if (dctm(slot)->GetFPGARevision(DCTM_STAGE_AC) >= 25)
    DctmWriteReg16(slot, pin, 0x1C6, idctm.GetACSrcRangeBits(dctm(slot)->GetACSrcRange(pin)));

  // insures the range relay is fully closed
  WaitWithSlotWrite(100, slot);

  // program trigger
  if (DctmSetACSrcTrigger(slot, pin, line == SYNCBUS_LINE_DISABLED ?  DCTM_ASRC_TRIGGER_CPU : (DCTM_ASRC_TRIGGER)(DCTM_ASRC_TRIGGER_SYNC1 + line)) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // shadow status
  dctm(slot)->ShadowACSrcRunning(pin, true);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmStopACSrc
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmStopACSrc (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmStopACSrc(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // stop source (HYDRA_ACH_CLK_WAVE_CNTL bits [4..5] + [6])
  DctmWriteReg16(slot, pin, 0x18D, BIT(6));

  // to not hot switch the range relay
  WaitWithSlotWrite(200, slot);

  // clear range (HYDRA_ACH_SRC_SR_CHAN_REG0 bits [0,2,4,6] + [1,3,5,7])
  if (dctm(slot)->GetFPGARevision(DCTM_STAGE_AC) >= 25)
    DctmWriteReg16(slot, pin, 0x1C6, 0x00AA);

  // insures range relays are all open
  WaitWithSlotWrite(20, slot);

  // program dc code (FIX)
  if (dctm(slot)->GetFPGARevision(DCTM_STAGE_AC) >= 25)
    DctmWriteReg32(slot, pin, 0x19E, 0x015A7EF9);

  // shadow trigger
  dctm(slot)->ShadowACSrcTrigger(pin, DCTM_ASRC_TRIGGER_CPU);

  // shadow status
  dctm(slot)->ShadowACSrcRunning(pin, false);

  return STISTATUS_OK;
}

//#################################################################################################################################################################################
// AC MEASURE
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmReadACMsrCapture
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reads back the capture array in V
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmReadACMsrCapture (UINT slot, UINT pin, double* data, double wait, bool* clipping, signed int* raw_data)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmReadACMsrCapture(slot=%d, pin=%d, wait=%f)", slot, pin, wait);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check data
  if (!data)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid data storage", slot, pin);

  // get # points captured
  unsigned int points = dctm(slot)->GetACMsrPointsSaved(pin);

  // get utp average
  unsigned short utp_average = dctm(slot)->GetACMsrUTPAverageSaved(pin);

  // calculate and check total number of 16 bit words to read from memory
  unsigned int words_to_read = points * 2;
  if (words_to_read == 0)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid number of words to read %d", slot, pin, words_to_read);

  // calculate and check minimum wait necessary (based on sample rate and # of points and UTP average)
  double sample_rate = (dctm(slot)->GetACMsrClock(pin) == DCTM_AMSR_CLOCK_MEASURE ? dctm(slot)->GetACMsrSampleRate() : 768e3);
  double wait_min = points * utp_average * (1.0 / sample_rate) + dctm(slot)->GetACMsrDelay(pin);
  if (wait < wait_min)
  {
#if 0
    // warn user		Why warn if you are changing it anyway.
    DctmPrint("DCTM SLOT=%d CHAN=%d Minimun wait of %fs applied", slot, pin, wait_min);
#endif

    // recalculate wait with 10% margin
    wait = wait_min * 1.1;
  }

  // adjust wait for source clock (based on interval)
  if (dctm(slot)->GetACMsrClock(pin) == DCTM_AMSR_CLOCK_SOURCE)
    wait += (dctm(slot)->GetACSrcInterval(pin) / 192e3);

	// check if timed out
	if (DctmWaitACMsr(slot, pin, wait) == STISTATUS_WARNING)
	{
		// clear data
		for (unsigned int i = 0 ; i < points ; i++)
			data[i] = 0.0;

		// return as warning
		return STISTATUS_WARNING;
	}

  // check capture fifo overflow (HYDRA_MEM_STATUS bits [0..3])
  if ((DctmReadReg16(slot, 0x12B) & (pin - 1)) && (!StiIDriver::IsEmulating()))
    DctmPrint("DCTM SLOT=%d CHAN=%d AC Measure fifo overflow", slot, pin);

  // create temporary storage for reading data from memory
  unsigned short* data16 = new unsigned short[words_to_read];
  if (!data16)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Memory allocation error", slot, pin);

  // read memory
  DctmReadMemory(slot, DCTM_STAGE_AC, idctm.GetMemorySize(DCTM_STAGE_AC) / DCTM_CHANNELS_PER_SLOT * (pin - 1), words_to_read, data16);

  // get cal factors
  double gain_factor = DctmGetACMsrFactor(slot, pin, DCTM_AMSR_CAL_FACTOR_GAIN);
  double offset_factor = DctmGetACMsrFactor(slot, pin, DCTM_AMSR_CAL_FACTOR_OFFSET);
  // FIX double phase_factor = DctmGetACMsrFactor(slot, pin, DCTM_AMSR_CAL_FACTOR_PHASE);

  // calculate measure conversion factor based on range and config/connection/mode
  DCTM_AMSR_RANGE range = dctm(slot)->GetACMsrRange(pin);
  DCTM_AMSR_CONFIG config = dctm(slot)->GetACMsrConfig(pin);
  DCTM_AMSR_MODE mode = dctm(slot)->GetACMsrMode(pin);
  double factor = 2.048 / (1 << 17) * idctm.GetACMsrRangeVoltage(range) / idctm.GetACMsrRangeGain(range); 
  if ((config >= DCTM_AMSR_CONFIG_DIFF_NULL && config <= DCTM_AMSR_CONFIG_SE_NEG_NULL) || mode == DCTM_AMSR_MODE_NULL)
    factor /= 11.0;

  // convert to volts and apply cal factors
  for (unsigned int i = 0 ; i < points ; i++)
    data[i] = ((double)((data16[i * 2 + 1] << 16) | data16[i * 2]) * factor / utp_average - offset_factor) / gain_factor;

  // returning clipping info
  if (clipping)
  {
    clipping[0] = DctmGetStatus(slot, pin, DCTM_FLAG_AMSR_OVER_RANGE);
    clipping[1] = DctmGetStatus(slot, pin, DCTM_FLAG_AMSR_UNDER_RANGE);
  }

  // return raw data if requested
  if (raw_data)
    for (unsigned int i = 0 ; i < points ; i++)
      raw_data[i] = (data16[i * 2 + 1] << 16) | data16[i * 2];

  // display info
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  WORDS=%ld  WAIT=%f  FACTOR=%12.10lf  GAIN=%f  OFFSET=%f", words_to_read, wait, factor, gain_factor, offset_factor);

  // display data
  if (DctmDebug == DCTM_DEBUG_DATA)
    for (unsigned int i = 0 ; i < points ; i++)
      DctmPrint("  %06ld %12.9fV [%08X]", i, data[i], (data16[i * 2 + 1] << 16) | data16[i * 2]);

  // delete temporary storage
  delete [] data16;

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACMsrCapture
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// prepares the AC measure to perform a capture
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACMsrCapture (UINT slot, UINT pin, unsigned int points, double frequency, unsigned short utp_average)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACMsrCapture(slot=%d, pin=%d, points=%ld, frequency=%f, utp_average=%d)", slot, pin, points, frequency, utp_average);

  // set # of points
  if (DctmSetACMsrPoints (slot, pin, points, utp_average) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // save frequency
  dctm(slot)->ShadowACMsrFrequency(pin, frequency);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACMsrClock
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects the AC measure clock mode (DCTM_AMSR_CLOCK_SOURCE = uses the AC source clock, DCTM_AMSR_CLOCK_MEASURE = uses the DDS)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACMsrClock (UINT slot, UINT pin, DCTM_AMSR_CLOCK clock, bool wait_marker)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACMsrClock(slot=%d, pin=%d, clock=%d, wait=%d)", slot, pin, clock, wait_marker);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check clock against constraints
  if (clock < 0 || clock >= DCTM_AMSR_CLOCK_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC measure clock %d", slot, pin, clock);

  // check for redundancy
  if ((dctm(slot)->GetACMsrClock(pin) == clock) && (dctm(slot)->GetACMsrMarker(pin) == wait_marker))
    return STISTATUS_OK;

  // shadow it
  dctm(slot)->ShadowACMsrClock(pin, clock);
  dctm(slot)->ShadowACMsrMarker(pin, wait_marker);

  // program it (HYDRA_ACH_CSR bits [6,8] + [7,9])
  DctmWriteReg16(slot, pin, 0x180, idctm.GetACMsrClockBits(clock) | (wait_marker ? CLEAR(8) : SET(8)));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACMsrConfiguration
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACMsrConfiguration (UINT slot, UINT pin, DCTM_AMSR_CONFIG config)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACMsrConfiguration(slot=%d, pin=%d, config=%d)", slot, pin, config);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check config
  if (config < 0 || config >= DCTM_AMSR_CONFIG_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC source config %d", slot, pin, config);

  // disconnect relays
  DctmDisconnectAC(slot, pin, (~(idctm.GetACMsrConfigRelays(config))) & DCTM_AC_CONN_CONFIG_MSR_ALL);

  // connect relays
  DctmConnectAC(slot, pin, idctm.GetACMsrConfigRelays(config));

  // shadow config
  dctm(slot)->ShadowACMsrConfig(pin, config);

  // source configuration for null modes
  if (config == DCTM_AMSR_CONFIG_DIFF_NULL || config == DCTM_AMSR_CONFIG_SE_POS_NULL || config == DCTM_AMSR_CONFIG_SE_NEG_NULL)
    if (dctm(slot)->GetACSrcConfig(pin) == DCTM_ASRC_CONFIG_RESET)
      if (DctmSetACSrcConfiguration(slot, pin, DCTM_ASRC_CONFIG_DIFF) != STISTATUS_OK)
        return STISTATUS_ERROR;

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACMsrConnection
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACMsrConnection (UINT slot, UINT pin, DCTM_AMSR_CONN conn, bool force)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACMsrConnection(slot=%d, pin=%d, conn=%d, force=%d)", slot, pin, conn, force);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check connection
  if (conn < 0 || conn >= DCTM_AMSR_CONN_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC measure connection %d", slot, pin, conn);

  // check for redundancy (if not force)
  if (!force && dctm(slot)->GetACMsrConnection(pin) == conn)
    return STISTATUS_OK;

  // shadow connection
  dctm(slot)->ShadowACMsrConnection(pin, conn);

  // check for invalid configurations
  DCTM_ASRC_CONN_OUT src_conn = dctm(slot)->GetACSrcConnection(pin);
  if (dctm(slot)->GetACMsrMode(pin) == DCTM_AMSR_MODE_NULL)
    if (src_conn == DCTM_ASRC_CONN_DUT_PSEUDO_DIFF || src_conn == DCTM_ASRC_CONN_ABUS_PSEUDO_DIFF || src_conn == DCTM_ASRC_CONN_ABUS_PSEUDO_DIFF_LOOP)
      if (DctmSetACSrcConnection(slot, pin, DCTM_ASRC_CONN_NONE) != STISTATUS_OK)
        return STISTATUS_ERROR;

  // determine relays connected on source side (we should not disconnect them)
  src_conn = dctm(slot)->GetACSrcConnection(pin);
  unsigned long long src_relays = 0LL;
  if (src_conn != DCTM_ASRC_CONN_UNKNOWN)
    src_relays = idctm.GetACSrcConnectionRelays(src_conn) | idctm.GetACSrcConnectionRelaysAB(src_conn, pin);

  // check for direct or null mode
  if (dctm(slot)->GetACMsrMode(pin) == DCTM_AMSR_MODE_DIRECT)
  {
    // disconnect only relays that are not part of the direct connection and are not used by the current measure connection
    DctmDisconnectAC(slot, pin, ~(idctm.GetACMsrConnectionRelaysDirect(conn)) & DCTM_AC_CONN_MSR_ALL & (~src_relays));

    // make connections
    DctmConnectAC(slot, pin, idctm.GetACMsrConnectionRelaysDirect(conn) | idctm.GetACMsrConnectionRelaysAB(conn, pin));
  }
  else
  {
    // disconnect only relays that are not part of the null connection and are not used by the current measure connection
    DctmDisconnectAC(slot, pin, ~(idctm.GetACMsrConnectionRelaysNull(conn)) & DCTM_AC_CONN_MSR_ALL & (~src_relays));

    // make connections
    DctmConnectAC(slot, pin, idctm.GetACMsrConnectionRelaysNull(conn) | idctm.GetACMsrConnectionRelaysAB(conn, pin));
  }

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACMsrDelay
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACMsrDelay (UINT slot, UINT pin, double delay)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACMsrDelay(slot=%d, pin=%d, delay=%f)", slot, pin, delay);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check constraints
  if (delay < dctm(slot)->GetACMsrDelayMin() || delay > dctm(slot)->GetACMsrDelayMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC measure capture delay of %fs", slot, pin, delay);

  // check for redundancy
  if (dctm(slot)->GetACMsrDelay(pin) == delay)
    return STISTATUS_OK;

  // shadow it
  dctm(slot)->ShadowACMsrDelay(pin, delay);

  // program it (HYDRA_ACH_CAP_DELYA_W1/0) (resolution of 30ns)
  DctmWriteReg32(slot, pin, 0x1E4, (unsigned int)(delay / 30e-9));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACMsrFilter
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects the AC measure lowpass filter
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACMsrFilter (UINT slot, UINT pin, DCTM_AMSR_FILTER filter)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACMsrFilter(slot=%d, pin=%d, filter=%d)", slot, pin, filter);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check filter
  if (filter < 0 || filter >= DCTM_AMSR_FILTER_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC measure filter %d", slot, pin, filter);

  // check for redundancy
  if (dctm(slot)->GetACMsrFilter(pin) == filter)
    return STISTATUS_OK;

  // program it (HYDRA_ACH_MTR_SR_CHAN_REG1 bits [2,0] + [3,1])
  DctmWriteReg16(slot, pin, 0x1CA, idctm.GetACMsrFilterBits(filter));

  // shadow it
  dctm(slot)->ShadowACMsrFilter(pin, filter);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACMsrMode
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects between null mode and direct mode
// . resets the source connection
// . disconnect unnecessary relays
// . connect appropriate relays
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACMsrMode (UINT slot, UINT pin, DCTM_AMSR_MODE mode)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACMsrMode(slot=%d, pin=%d, mode=%d)", slot, pin, mode);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check mode
  if (mode < 0 || mode >= DCTM_AMSR_MODE_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC measure mode %d", slot, pin, mode);

  // check for redundancy
  if (dctm(slot)->GetACMsrMode(pin) == mode)
    return STISTATUS_OK;

  // shadow it
  dctm(slot)->ShadowACMsrMode(pin, mode);

  // reset connection based on new mode
  if (DctmSetACMsrConnection(slot, pin, dctm(slot)->GetACMsrConnection(pin), true) != STISTATUS_OK)
    return STISTATUS_ERROR;

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACMsrPoints
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the number of points to be captured
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACMsrPoints (UINT slot, UINT pin, unsigned int points, unsigned short utp_average)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACMsrPoints(slot=%d, pin=%d, points=%ld, utp average=%d)", slot, pin, points, utp_average);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check # points against constraints
  if (points < dctm(slot)->GetACMsrPointsMin() || points > dctm(slot)->GetACMsrPointsMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC measure number of points %ld", slot, pin, points);

  // check UTP average against constraints
  if (utp_average < dctm(slot)->GetACMsrUTPAverageMin() || utp_average > dctm(slot)->GetACMsrUTPAverageMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC measure UTP average of %d", slot, pin, utp_average);

  // check # points x UTP average against 32bit register size
  if ((unsigned long long)(points * utp_average) >= (1LL << 32))
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC measure number of points and UTP average combination %lld", slot, pin, points * utp_average);

  // shadow # points
  dctm(slot)->ShadowACMsrPoints(pin, points);

  // shadow UTP average
  dctm(slot)->ShadowACMsrUTPAverage(pin, utp_average);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACMsrRange
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects the AC measure range in V
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACMsrRange (UINT slot, UINT pin, double level, double* range)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACMsrRange(slot=%d, pin=%d, range=%f)", slot, pin, level);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check level constraints
  if (level < dctm(slot)->GetACMsrRangeMin() || level > dctm(slot)->GetACMsrRangeMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC measure range of %fV", slot, pin, level);

  // find range
  DCTM_AMSR_RANGE index;
  for (index = (DCTM_AMSR_RANGE)0 ; index < DCTM_AMSR_RANGE_NUM ; ++index)
    if (fabs(level) <= idctm.GetACMsrRangeVoltage(index))      
    {
      if (range)
        *range = idctm.GetACMsrRangeVoltage(index);
      break;
    }

  // check for redundancy
  if (dctm(slot)->GetACMsrRange(pin) == index)
    return STISTATUS_OK;

  // program it (HYDRA_ACH_MTR_SR_CHAN_REG1 bits [4,6,8] + [5,7,9])
  DctmWriteReg16(slot, pin, 0x1CA, idctm.GetACMsrRangeBits(index));

  // shadow it
  dctm(slot)->ShadowACMsrRange(pin, index);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACMsrSampleRate
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs the AC measure DDS clock rate when in measure clock mode (DCTM_AMSR_CLOCK_MEASURE)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACMsrSampleRate (UINT slot, double sample_rate)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACMsrSampleRate(slot=%d, sample_rate=%f)", slot, sample_rate);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check constraints
  if (sample_rate < dctm(slot)->GetACMsrSampleRateMin() || sample_rate > dctm(slot)->GetACMsrSampleRateMax())
    return DctmPrint("DCTM SLOT=%d Invalid AC measure sample rate of %fHz", slot, sample_rate);

  // check for redundancy
  if (dctm(slot)->GetACMsrSampleRate() == sample_rate)
    return STISTATUS_OK;

  // program it as 16x (HYDRA_AMTR_DDS_*)
  DctmSetupACDDS(slot, DCTM_AC_DDS_MSR, sample_rate * 16.0);

  // shadow it
  dctm(slot)->ShadowACMsrSampleRate(sample_rate);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetACMsrTrigger
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects the trigger to start the AC measure capture engine
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetACMsrTrigger (UINT slot, UINT pin, DCTM_AMSR_TRIGGER trigger)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetACMsrTrigger(slot=%d, pin=%d, trigger=%d)", slot, pin, trigger);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check trigger mode
  if (trigger < 0 || trigger > DCTM_AMSR_TRIGGER_NUM)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC measure trigger %d", slot, pin, trigger);

  // shadow it
  dctm(slot)->ShadowACMsrTrigger(pin, trigger);

  // program it (HYDRA_ACH_MEAS_TRIG bits [8..10,12,13] + [11,14]
  DctmWriteReg16(slot, pin, 0x1E1, BIT(14) | BIT(13) | (trigger == DCTM_AMSR_TRIGGER_CPU ? 0 : BIT(12) | BIT(11) | (((short)(trigger - DCTM_AMSR_TRIGGER_SYNC1)) << 8)));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmStartACMsr
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// starts the AC measure capture engine immediatelly or prepare it to start from a syncbus line
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmStartACMsr (UINT slot, UINT pin, SYNCBUS_LINE line, double delay)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmStartACMsr(slot=%d, pin=%d, line=%d, delay=%fs)", slot, pin, line, delay);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check trigger line (sync1 to sync8 or disabled)
  if (line < SYNCBUS_LINE_1 || line > SYNCBUS_LINE_DISABLED)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure rigger line %d", slot, pin, line);

  // check delay against constraints
  if (delay < dctm(slot)->GetACMsrDelayMin() || delay > dctm(slot)->GetACMsrDelayMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid AC measure capture delay of %fs", slot, pin, delay);

  // stop it first if running
  if (DctmStopACMsr(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // program capture start address (HYDRA_CH_START_ADDR_W0/1)
  unsigned int address = idctm.GetMemorySize(DCTM_STAGE_AC) / DCTM_CHANNELS_PER_SLOT * (pin - 1);
  DctmWriteReg32(slot, 0x130, address);

  // program number of points (HYDRA_ACH_CAP_LENGTH_W1/0)
  DctmWriteReg32(slot, pin, 0x1E6, dctm(slot)->GetACMsrPoints(pin) * dctm(slot)->GetACMsrUTPAverage(pin));

  // program UTP lenght (HYDRA_ACH_UTP_LENGTH_W1/0)
  DctmWriteReg32(slot, pin, 0x1E8, dctm(slot)->GetACMsrPoints(pin));

  // clear samples captured
  DctmWriteReg32(slot, pin, 0x1EC, 0x0L);

  // clear clipping flags (HYDRA_ACH_CSR bits [12,13])
  DctmWriteReg16(slot, pin, 0x180, BIT(13) | BIT(12));

  // save # points for read
  dctm(slot)->ShadowACMsrPointsSaved(pin, dctm(slot)->GetACMsrPoints(pin));

  // save utp average for read
  dctm(slot)->ShadowACMsrUTPAverageSaved(pin, dctm(slot)->GetACMsrUTPAverage(pin));

  // program delay
  if (DctmSetACMsrDelay(slot, pin, delay) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // program trigger mode
  if (DctmSetACMsrTrigger(slot, pin, line == SYNCBUS_LINE_DISABLED ?  DCTM_AMSR_TRIGGER_CPU : (DCTM_AMSR_TRIGGER)(DCTM_AMSR_TRIGGER_SYNC1 + line)) != STISTATUS_OK)
    return STISTATUS_ERROR;

  WaitWithSlotWrite(12, slot);// wait 12us for the FPGA to process the status bits.

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmStopACMsr
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stops the AC measure capture engine immediatelly
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmStopACMsr (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmStopACMsr(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // disable triggers  (HYDRA_ACH_MEAS_TRIG bits [12..13] + [14])
  DctmWriteReg16(slot, pin, 0x1E1, BIT(14));

  // shadow trigger mode
  dctm(slot)->ShadowACMsrTrigger(pin, DCTM_AMSR_TRIGGER_CPU);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmWaitACMsr
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// waits for the completion of the measure capture
// times out if applicable
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmWaitACMsr (UINT slot, UINT pin, double wait)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmWaitACMsr(slot=%d, pin=%d, wait=%f)", slot, pin, wait);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // wait for measure to be done (or timeout)
  if (!StiIDriver::IsEmulating())
  {
    // save initial time
    timeval t0, t1;
    gettimeofday(&t0, NULL); 
    bool timeout = false;

    // check busy bit (HYDRA_ACH_CSR bit [4]) and timeout
    bool busy;
    while ((busy = DctmGetStatus(slot, pin, DCTM_FLAG_AMSR_BUSY)) && !timeout)
    {
      // get time
      gettimeofday(&t1, NULL); 

      // calculate timeout
      timeout = ((t1.tv_sec + t1.tv_usec / 1e6) - (t0.tv_sec + t0.tv_usec / 1e6)) > wait;
    }

    // check if timed out
    if (busy && timeout)
      return STISTATUS_WARNING;
  }

  return STISTATUS_OK;
}


//#################################################################################################################################################################################
// SUPPORT
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetBoardID
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmGetBoardID (UINT slot, DCTM_STAGE stage, unsigned short* board_id)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetBoardID(slot=%d, stage=%d)", slot, stage);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // return board ID (HYDRA_BDID)
  *board_id = DctmReadReg16(slot, stage == DCTM_STAGE_DC ? 0x000 : 0x100) & 0x3FFF;

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetFPGARevision
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmGetFPGARevision (UINT slot, DCTM_STAGE stage, unsigned short* fpga_revision)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetFPGARevision(slot=%d, stage=%d)", slot, stage);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // return FPGA revision (HYDRA_DBEEPROM / HYDRA_AC_DBEEPROM bits [8..15])
  *fpga_revision = dctm(slot)->GetFPGARevision(stage);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetMonitor
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmGetMonitor (UINT slot, DCTM_BRD_MONITOR monitor, double *value)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetMonitor(slot=%d, monitor=%d)", slot, monitor);

  // board monitor data
  struct
  {
    const char*     label;
    unsigned short  bits;
    unsigned short  ac_bits;
    double          gain;
    double          offset;
  }
  monitors[DCTM_BRD_MONITOR_NUM] = 
  {
     { "BKP +15V",              0x11, 0x00,   7.5,      0.0  },
     { "BKP +5V",               0x13, 0x00,   2.5,      0.0  },
     { "BKP +3.3V",             0x14, 0x00,   1.0,      0.0  },
     { "BKP -15V",              0x19, 0x00,  -7.5,      0.0  },
     { "THMD TEMP",             0x00, 0x00, -49.0918, 123.92 },
     { "REG +10V",              0x30, 0x00,   5.03,     0.0  },
     { "REG -10V",              0x40, 0x00,  -5.0,      0.0  },
     { "REG +2.5V",             0x50, 0x00,   1.0,      0.0  },
     { "REG +1.8V",             0x60, 0x00,   1.0,      0.0  },
     { "REG +1.2V",             0x70, 0x00,   1.0,      0.0  },
     { "AC GND",                0x1E, 0x00,   1.0,      0.0  },
     { "AC +15V",               0x1E, 0x01,   7.5,      0.0  },
     { "AC +18V",               0x1E, 0x02,   9.0,      0.0  },
     { "AC +20V",               0x1E, 0x03,  10.0,      0.0  },
     { "AC -15V",               0x1F, 0x01,  -7.5,      0.0  },
     { "AC -18V",               0x1F, 0x02,  -9.0,      0.0  },
     { "AC -20V",               0x1F, 0x03, -10.0,      0.0  },
     { "AC FPGA +1.2V",         0x1E, 0x14,   1.0,      0.0  },
     { "AC FPGA +1.8V",         0x1E, 0x15,   1.0,      0.0  },
     { "AC FPGA +2.5V",         0x1E, 0x16,   1.0,      0.0  },
     { "AC MTR CLK DIST +3.3V", 0x1E, 0x17,   1.65,     0.0  },
     { "AC PLL +3.3V",          0x1E, 0x18,   1.65,     0.0  },
     { "AC PLL +12V",           0x1E, 0x19,   6.0,      0.0  },
     { "AC PLL +5V",            0x1E, 0x1A,   2.5,      0.0  },
     { "AC PLL/DDS +1.8V",      0x1E, 0x1B,   1.0,      0.0  },
     { "AC SRC DDS +3.3V",      0x1E, 0x1C,   1.65,     0.0  },
     { "AC SRC DDS +1.8V",      0x1E, 0x1D,   1.0,      0.0  },
     { "AC MTR DDS +3.3V",      0x1E, 0x1E,   1.65,     0.0  },
     { "AC MTR DDS +1.8V",      0x1E, 0x1F,   1.0,      0.0  },
   };

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // select monitor (HYDRA_GLB_THMD_SR bits [0..7] + [8])
  DctmWriteReg16(slot, 0x060, BIT(8) | monitors[monitor].bits);
  WaitWithSlotWrite(300, slot);
  if (monitor >= DCTM_BRD_MONITOR_AC_GND)
  {
    DctmWriteReg16(slot, 0x142, BIT(8) | monitors[monitor].ac_bits);
    WaitWithSlotWrite(300, slot);
  }

  // read data and convert to final value (HYDRA_THMD_TEMP bits [0..11])
  *value = ((double)(DctmReadReg16(slot, 0x042) & 0x0FFF) / (double)0xFFF * 4.096 * monitors[monitor].gain + monitors[monitor].offset);

  // set it back to temperature monitor (HYDRA_GLB_THMD_SR bits [0..7] + [8])
  DctmWriteReg16(slot, 0x060, BIT(8) | monitors[DCTM_BRD_MONITOR_THMD_TEMP].bits);

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF) 
    DctmPrint("  %s=%7.3f", monitors[monitor].label, *value);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetMonitor
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmGetMonitor (UINT slot, UINT pin, DCTM_MONITOR monitor, double *value)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetMonitor(slot=%d, pin=%d monitor=%d)", slot, pin, monitor);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // channel monitor data
  struct
  {
    const char*     label;
    unsigned short  bits;
    unsigned short  ac_bits;
    double          gain;
    double          offset;
  }
  monitors[DCTM_MONITOR_NUM] = 
  {
     { "GND",                     0x80,  0x00,  1.000,  0.00 },
     { "REF +2.048V",             0x81,  0x00,  1.000,  0.00 },
     { "DC MSR HI +12V",          0x82,  0x00,  6.000,  0.00 },
     { "DC MSR LO +12V",          0x83,  0x00,  6.000,  0.00 },
     { "DC MSR HI -12V",          0x84,  0x00, -6.000,  0.00 },
     { "DC MSR LO -12V",          0x85,  0x00, -6.000,  0.00 },
     { "DC MSR REG +2.05V",       0x86,  0x00,  1.000,  0.00 },
     { "DC MSR REG +5.25V",       0x87,  0x00,  2.620,  0.00 },
     { "DC SRC GND",              0xC0,  0x00,  1.000,  0.00 },
     { "DC SRC +12V",             0xC1,  0x00,  6.000,  0.00 },
     { "DC SRC -12V",             0xC2,  0x00, -6.050,  0.00 },
     { "DC SRC CM DAC",           0xC3,  0x00, -3.320,  6.74 }, 
     { "DC SRC CM OUTPUT",        0xC0,  0x00,  1.000,  0.00 },
     { "DC SRC COARSE DAC",       0xC1,  0x00,  1.000,  0.00 },
     { "DC SRC FINE DAC",         0xC2,  0x00,  1.000,  0.00 },
     { "DC SRC COARSE+FINE DAC",  0xC3,  0x00,  1.000,  0.00 }, 
     { "DC SRC OUTPUT",           0xC4,  0x00,  1.000,  0.00 },
     { "DC SRC SENSE HI",         0xC5,  0x00,  1.000,  0.00 },
     { "DC SRC SENSE LO",         0xC6,  0x00,  1.000,  0.00 },
     { "REF +4.096V",             0xC7,  0x00,  1.000,  0.00 }, 
     { "AC MTR ADC +5V",          0x1E,  0x04,  2.500,  0.00 }, 
     { "AC SRC F +5V",            0x1E,  0x08,  2.500,  0.00 }, 
     { "AC SRC C +5V",            0x1E,  0x0C,  2.500,  0.00 }, 
     { "AC SRC PULL +15V",        0x1E,  0x10,  7.500,  0.00 }, 
  };

  // program monitor (HYDRA_GLB_THMD_SR bits [0..7] + [8]) and wait 300us
  if (monitor < DCTM_MONITOR_AMTR_ADC_P5V)
  {
    DctmWriteReg16(slot, 0x060, BIT(8) | monitors[monitor].bits | ((pin - 1) << 4));
    WaitWithSlotWrite(300, slot);
  }
  else
  {
    DctmWriteReg16(slot, 0x060, BIT(8) | monitors[monitor].bits);
    DctmWriteReg16(slot, 0x142, BIT(8) | monitors[monitor].ac_bits);
    WaitWithSlotWrite(300, slot);
  }

  // read ADC and convert to final value (HYDRA_THMD_TEMP bits [0..11])
  *value = ((double)(DctmReadReg16(slot, 0x042) & 0x0FFF) / (double)0xFFF * 4.096 * monitors[monitor].gain + monitors[monitor].offset);

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF) 
    DctmPrint("  %s=%7.3f", monitors[monitor].label, *value);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmReadMemory
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmReadMemory (UINT slot, DCTM_STAGE stage, unsigned int address, unsigned int words, unsigned short* data)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmReadMemory(slot=%d, stage=%d, address=%08X, words=%ld)", slot, stage, address, words);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check stage
  if (stage < 0 || stage >= DCTM_STAGE_NUM)
    return DctmPrint("DCTM SLOT=%d Invalid stage %d", slot, stage);

  // check starting address
  if (address >=  idctm.GetMemorySize(stage))
    return DctmPrint("DCTM SLOT=%d Invalid memory address %08X (0x00000000 to %08X)", slot, address, idctm.GetMemorySize(stage) - 1);

  // check # of words
  if (words == 0 || words > (idctm.GetMemorySize(stage) - address))
    return DctmPrint("DCTM SLOT=%d Invalid number of words %ld to read from memory (1 to %ld)", slot, words, idctm.GetMemorySize(stage) - address);

  // while we have something to read
  signed int remaining = (signed int)words;
  while (remaining > 0)
  {
    // program address (HYDRA_CPU_START_ADDR_W0/1 / HYDRA_AC_CPU_START_ADDR_W1/0)
    DctmWriteReg32(slot, 0x020 + idctm.GetMemoryOffset(stage), address);

    // program burst count (BD_BCNT_H/L)
    unsigned int block = min((unsigned int)remaining, (unsigned int)MAX_BURST_SAMPLES);
    DctmWriteReg32(slot, 0x004, block-1);

    // read data (HYDRA_MEM_DATA_W0 / HYDRA_AC_MEM_DATA_W0)
    ReadBurst (slot, 0x025 + idctm.GetMemoryOffset(stage), block, data);

    // debug
    if (DctmDebug == DCTM_DEBUG_REGISTERS)
      for (unsigned int i = 0 ; i < block ; i++)
        DctmPrint("  R %08X %04X", address + i, data[i]);

    // calculate number of points left, new start address and data pointer
    remaining -= block;
    address += MAX_BURST_SAMPLES;
    data += block;
  }

  // check read fifo overflow (HYDRA_MEM_STATUS / HYDRA_AC_MEM_STATUS bit [5])
  if ((DctmReadReg16(slot, 0x02B + idctm.GetMemoryOffset(stage)) & BIT(5)) && (!StiIDriver::IsEmulating()))
    DctmPrint("DCTM slot %d measure fifo overflow", slot);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetStatus
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmGetStatus (UINT slot, DCTM_BRD_FLAG flag, bool* status)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetStatus(slot=%d, flag=%d)", slot, flag);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // board flags (HYDRA_BRD_CSR and HYDRA_MISC)
  struct
  {
    unsigned short  reg;
    unsigned short  bit;
    bool            sim;
  }
  flags[DCTM_BRD_FLAG_NUM] =
  {
    { 0x009, BIT(13), true  }, // HYDRA_BRD_CSR      AC BOARD IS PRESENT
    { 0x009, BIT(12), true  }, //                    DDR2 INIT COMPLETE
    { 0x009, BIT(9),  true  }, //                    10MHZ PLL LOCKED
    { 0x009, BIT(8),  true  }, //                    33MHZ PLL LOCKED
    { 0x009, BIT(5),  false }, //                    DUT SITE POWER WAS OFF
    { 0x009, BIT(4),  false }, //                    DUT SITE POWER OFF
    { 0x041, BIT(7),  false }, // HYDRA_MISC         SPECIALTY I/O CABLE SHIFT REGISTER CHAIN SELT TEST FAILED REMOVE
    { 0x041, BIT(6),  false }, //                    BACKPLANE SHIFT REGISTER CHAIN SELT TEST FAILED
    { 0x041, BIT(3),  false }, //                    THERMAL MODULE SHIFT REGISTER CHAIN SELT TEST FAILED
    { 0x041, BIT(2),  false }, //                    AC I/O SHIFT REGISTER CHAIN SELT TEST FAILED
    { 0x109, BIT(12), true  }, // HYDRA_AC_BRD_CSR   DDR2 INIT COMPLETE
    { 0x109, BIT(9),  true  }, //                    10MHZ PLL LOCKED
    { 0x109, BIT(8),  true  }, //                    33MHZ PLL LOCKED
    { 0x109, BIT(5),  false }, //                    DUT SITE POWER WAS OFF
    { 0x141, BIT(6),  false }, // HYDRA_AC_MISC_REG  ANALOG BUS SHIFT REGISTER CHAIN SELF TEST FAILED
    { 0x141, BIT(3),  false }, //                    POWER MONITOR SHIFT REGISTER CHAIN SELF TEST FAILED
  };

  // read data (fake it for simulation)
  *status = flags[flag].sim;
  if (!StiIDriver::IsEmulating())
    *status = (bool)(DctmReadReg16(slot, flags[flag].reg) & flags[flag].bit);

  return STISTATUS_OK;
}

// channel based version
STISTATUS DctmGetStatus (UINT slot, UINT pin, DCTM_FLAG flag, bool* status)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF && flag != DCTM_FLAG_AMSR_BUSY && flag != DCTM_FLAG_DMSR_BUSY)
    DctmPrint("DctmGetStatus(slot=%d, pin=%d, flag=%d)", slot, pin, flag);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // channel flags (HYDRA_CH_CSR and HYDRA_CH_SG_CNTL)
  struct 
  {
    unsigned short  reg;
    unsigned short  bit;
    bool            sim;
  } 
  flags[DCTM_FLAG_NUM] =
  { 
    { 0x080, BIT(15), false }, // HYDRA_CH_CSR        DC SOURCE CHANNEL SHIFT REGISTER CHAIN SELF TEST
    { 0x080, BIT(9),  false }, //                     DC MEASURE IGNORED PULSES FOR BEEING BUSY
    { 0x080, BIT(8),  false }, //                     DC MEASURE IGNORED PULSES FOR ENOUGH DATA
    { 0x080, BIT(4),  false }, //                     DC MEASURE BUSY
    { 0x0AB, BIT(8),  false }, // HYDRA_CH_SG_CNTL    DC SOURCE SIGNAL GENERATOR BUSY
    { 0x0AB, BIT(7),  false }, //                     DC SOURCE MAIN CAL OVERFLOW
    { 0x0AB, BIT(6),  false }, //                     DC SOURCE OFFSET OVERFLOW
    { 0x0AB, BIT(5),  false }, //                     DC SOURCE MULT DAC GAIN OVERFLOW
    { 0x0AB, BIT(4),  false }, //                     DC SOURCE GAIN OVERFLOW
    { 0x0AB, BIT(2),  false }, //                     DC SOURCE ADDER OVERFLOW
    { 0x180, BIT(15), false }, // HYDRA_ACH_CSR       AC SOURCE CHANNEL SHIFT REGISTER CHAIN SELF TEST
    { 0x180, BIT(13), false }, //                     AC MEASURE OVER RANGE
    { 0x180, BIT(12), false }, //                     AC MEASURE UNDER RANGE
    { 0x180, BIT(4),  false }, //                     AC MEASURE BUSY
  };

  // read data (fake it for simulation)
  *status = flags[flag].sim;
  if (!StiIDriver::IsEmulating())
    *status = (bool)(DctmReadReg16(slot, pin, flags[flag].reg) & flags[flag].bit);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmReadRegister
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmReadRegister (UINT slot, unsigned short address, unsigned short* value)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmReadRegister(slot=%d, address=%04X)", slot, address);

  // check slot
  if (DctmValidate(slot, 1) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // read register
  *value = DctmReadReg16 (slot, address);

  return STISTATUS_OK;
}

STISTATUS DctmReadRegister (UINT slot, UINT pin, unsigned short address, unsigned short* value)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmReadRegister(slot=%d, pin=%d, address=%04X)", slot, pin, address);

  // check slot
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // read register
  *value = DctmReadReg16 (slot, pin, address);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmWriteMemory
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmWriteMemory (UINT slot, DCTM_STAGE stage, unsigned int address, unsigned int words, unsigned short* data)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmWriteMemory(slot=%d, stage=%d, address=%08X, words=%08X)", slot, stage, address, words);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check stage
  if (stage < 0 || stage >= DCTM_STAGE_NUM)
    return DctmPrint("DCTM SLOT=%d Invalid stage %d", slot, stage);

  // check starting address limits
  if (address >=  idctm.GetMemorySize(stage))
    return DctmPrint("DCTM SLOT=%d Invalid memory address %08X (0x00000000 to %08X)", slot, address, idctm.GetMemorySize(stage) - 1);

  // check starting address module of 4
  if (address % 4)
    return DctmPrint("DCTM SLOT=%d Invalid memory address %08X (not module of 4)", slot, address);

  // check # of words
  if (words == 0 || words > (idctm.GetMemorySize(stage) - address))
    return DctmPrint("DCTM SLOT=%d Invalid number of words %ld to read from memory (1 to %ld)", slot, words, idctm.GetMemorySize(stage) - address);

  // program address (HYDRA_CPU_START_ADDR_W0 / HYDRA_AC_CPU_START_ADDR_W0)
  DctmWriteReg32(slot, 0x020 + idctm.GetMemoryOffset(stage), address);

  // write data (HYDRA_MEM_DATA_W0 / HYDRA_AC_MEM_DATA_W0)
  for (unsigned int i = 0 ; i < words ; i++)
    DctmWriteReg16(slot, 0x025 + idctm.GetMemoryOffset(stage), data[i]);

  // display data
  if (DctmDebug == DCTM_DEBUG_REGISTERS)
    for (unsigned int i = 0 ; i < words ; i++)
      DctmPrint("  W %08X %04X", address + i, data[i]);

  // flush 0s when words not module of 4 (HYDRA_MEM_MISC / HYDRA_AC_MEM_MISC bit [0])
  DctmWriteReg16(slot, 0x02A + idctm.GetMemoryOffset(stage), BIT(0));

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmWriteRegister
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmWriteRegister (UINT slot, unsigned short address, unsigned short value)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmWriteRegister(slot=%d, address=%04X, value=%04X)", slot, address, value);

  // check slot
  if (DctmValidate(slot) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // write register
  DctmWriteReg16 (slot, address, value);

  return STISTATUS_OK;
}

STISTATUS DctmWriteRegister (UINT slot, UINT pin, unsigned short address, unsigned short value)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmWriteRegister(slot=%d, pin=%d, address=%04X, value=%04X)", slot, pin, address, value);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // write register
  DctmWriteReg16 (slot, pin, address, value);

  return STISTATUS_OK;
}


//#################################################################################################################################################################################
// INTERNAL
//#################################################################################################################################################################################
//#################################################################################################################################################################################
// BOARD
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetStatus
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// simplified version for internal use only
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool DctmGetStatus (UINT slot, DCTM_BRD_FLAG flag)
{
  // call API
  bool status;
  DctmGetStatus(slot, flag, &status);

  // return result
  return status;
}

bool DctmGetStatus (UINT slot, UINT pin, DCTM_FLAG flag)
{
  // call API
  bool status;
  DctmGetStatus(slot, pin, flag, &status);

  // return result
  return status;
}

//#################################################################################################################################################################################
// DC
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetDCRelaysLogic
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned long long DctmGetDCRelaysLogic (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetDCRelaysLogic(slot=%d, pin=%d)", slot, pin);

  // get connect shadow
  unsigned long long relays = dctm(slot)->GetDCConnect(pin);
  bool dshs_bhs  = relays & DCTM_DC_CONN_RELAY_DSHS_BHS;
  bool dshf_bhf  = relays & DCTM_DC_CONN_RELAY_DSHF_BHF;
  bool dsls_bls  = relays & DCTM_DC_CONN_RELAY_DSLS_BLS;
  bool dslf_blf  = relays & DCTM_DC_CONN_RELAY_DSLF_BLF;
  bool dsdz_bdz  = relays & DCTM_DC_CONN_RELAY_DSDZ_BDZ;
  bool bmh_dmhd  = relays & DCTM_DC_CONN_RELAY_BMH_DMHD;
  bool bml_dmld  = relays & DCTM_DC_CONN_RELAY_BML_DMLD;
  bool dmhd_dmhp = relays & DCTM_DC_CONN_RELAY_DMHD_DMHP;
  bool dmld_dmlp = relays & DCTM_DC_CONN_RELAY_DMLD_DMLP;
  bool dmhd_dmld = relays & DCTM_DC_CONN_RELAY_DMHD_DMLD;
  bool dmhp_dmlp = relays & DCTM_DC_CONN_RELAY_DMHP_DMLP;
  bool dshs_dmhd = relays & DCTM_DC_CONN_RELAY_DSHS_DMHD;
  bool dshs_dmld = relays & DCTM_DC_CONN_RELAY_DSHS_DMLD;
  bool dshs_dmhp = relays & DCTM_DC_CONN_RELAY_DSHS_DMHP;
  bool dsls_dmhd = relays & DCTM_DC_CONN_RELAY_DSLS_DMHD;
  bool dsls_dmld = relays & DCTM_DC_CONN_RELAY_DSLS_DMLD;
  bool dsls_dmlp = relays & DCTM_DC_CONN_RELAY_DSLS_DMLP;
  bool dscm_dmhd = relays & DCTM_DC_CONN_RELAY_DSCM_DMHD;
  bool dscm_dmld = relays & DCTM_DC_CONN_RELAY_DSCM_DMLD;
  bool dmlp_gnd  = relays & DCTM_DC_CONN_RELAY_DMLP_DSDZ;
  bool hpmh_dmhd = relays & DCTM_DC_CONN_RELAY_HPMH_DMHD;
  bool hpmh_dshs = relays & DCTM_DC_CONN_RELAY_HPMH_DSHS;
  bool hpml_dmld = relays & DCTM_DC_CONN_RELAY_HPML_DMLD;
  bool hpml_dsls = relays & DCTM_DC_CONN_RELAY_HPML_DSLS;
  bool hpml_gnd  = relays & DCTM_DC_CONN_RELAY_BRD_HPML_GND;
  bool ab_hpmh   = relays & DCTM_DC_CONN_RELAY_BRD_AB1_HPMH;

  // special logic for measure
  bool dmhd_no_in = (!bmh_dmhd) && (!dsls_dmhd) && (!dscm_dmhd) && (!dshs_dmhd) && (!hpmh_dmhd);
  bool dmld_no_in = (!bml_dmld) && (!dshs_dmld) && (!dscm_dmld) && (!dsls_dmld) && (!hpml_dmld);
  if (dctm(slot)->GetFPGARevision(DCTM_STAGE_AC) < 157)
  {
    dmhd_no_in = (!bmh_dmhd) && (!dsls_dmhd) && (!dscm_dmhd) && (!dshs_dmhd) && ((!hpmh_dmhd) || ((!hpmh_dshs) && (!ab_hpmh)));
    dmld_no_in = (!bml_dmld) && (!dshs_dmld) && (!dscm_dmld) && (!dsls_dmld) && ((!hpml_dmld) || ((!hpml_dsls) && (!hpml_gnd)));
  }
  bool dmhp_no_in = !dshs_dmhp;
  bool dmlp_no_in = !dsls_dmlp && !dmlp_gnd;
  bool dmhd_float = dmhd_no_in && ((!dmhd_dmld) || (dmld_no_in && ((!dmld_dmlp) || (dmlp_no_in && ((!dmhp_dmlp) || dmhp_no_in)))));
  bool dmhp_float = dmhp_no_in && ((!dmhp_dmlp) || (dmlp_no_in && ((!dmld_dmlp) || (dmld_no_in && ((!dmhd_dmld) || dmhd_no_in)))));
  bool dmld_float = dmld_no_in && ((!dmhd_dmld) || (dmhd_no_in && ((!dmhd_dmhp) || (dmhp_no_in && ((!dmhp_dmlp) || dmlp_no_in)))));
  bool dmlp_float = dmlp_no_in && ((!dmhp_dmlp) || (dmhp_no_in && ((!dmhd_dmhp) || (dmhd_no_in && ((!dmhd_dmld) || dmld_no_in)))));

  // initialize logic
  unsigned long long logic = 0LL;

  // update DMHD_DMHP
  if (dmhp_float || dmhd_float)
    logic |= DCTM_DC_CONN_RELAY_DMHD_DMHP;

  // update DMHP_DMLP
  if (dmhp_float && dmhd_float)
    logic |= DCTM_DC_CONN_RELAY_DMHP_DMLP;

  // update DMLD_DMLP
  if (dmlp_float || dmld_float)
    logic |= DCTM_DC_CONN_RELAY_DMLD_DMLP;

  // update DMLP_DSDZ
  if (dmlp_float && dmld_float)
    logic |= DCTM_DC_CONN_RELAY_DMLP_DSDZ;

  // update DSHF_DSHS
  if ((!dshs_bhs) || (!dshf_bhf))
    logic |= DCTM_DC_CONN_RELAY_DSHF_DSHS;

  // update DSLF_DSLS
  if ((!dsls_bls) || (!dslf_blf))
    logic |= DCTM_DC_CONN_RELAY_DSLF_DSLS;

  // update DSDZ_GND
  if (!dsdz_bdz)
    logic |= DCTM_DC_CONN_RELAY_DSDZ_GND;

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
  {                                                                                                                         
    if (logic & DCTM_DC_CONN_RELAY_DMHD_DMHP) DctmPrint("  DMHD_DMHP");
    if (logic & DCTM_DC_CONN_RELAY_DMHP_DMLP) DctmPrint("  DMHP_DMLP");
    if (logic & DCTM_DC_CONN_RELAY_DMLD_DMLP) DctmPrint("  DMLD_DMLP");
    if (logic & DCTM_DC_CONN_RELAY_DMLP_DSDZ) DctmPrint("  DMLP_DSDZ");
    if (logic & DCTM_DC_CONN_RELAY_DSHF_DSHS) DctmPrint("  DSHF_DSHS");
    if (logic & DCTM_DC_CONN_RELAY_DSLF_DSLS) DctmPrint("  DSLF_DSLS");
    if (logic & DCTM_DC_CONN_RELAY_DSDZ_GND)  DctmPrint("  DSDZ_GND");
  }

  // return logic
  return logic;
}

//#################################################################################################################################################################################
// DC SOURCE
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmLoadDCSrcGainFactor
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmLoadDCSrcGainFactor (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmLoadDCSrcGainFactor(slot=%d, pin=%d, diff=%d, range=%d)", slot, pin, diff, range);

  // get cal factor (make it 1/factor to compensate FPGA multiplication)
  double factor = DCTM_CAL_DSRC_GAIN_NOM;
  if (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated() == CCV_PASSED)
    factor = 1.0 / (dctm(slot)->GetCalibration()->GetDCSrcGain(pin, diff, range) * dctm(slot)->GetCalibration()->GetDCSrcGainUser(pin, diff, range));

  // convert cal factor - (32.0V / 22.0V / 1.023984375 x 2^27)
  unsigned int gain = (unsigned int)(factor * double((unsigned int)(0x0B5D22A0 << (DCTM_DSRC_RANGE_NUM-range-1))));

  // write index (HYDRA_CH_SG_CF_INDEX)
  DctmWriteReg16(slot, pin, 0x0A1, BIT(15) | (diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? BIT(14) : 0) | (range << 12) | BIT(11) | 0x7FE);

  // write data (HYDRA_CH_SG_CF_DATA_W0/1)
  DctmWriteReg32(slot, pin, 0x0A2, gain);

  // display data
	if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  DC SRC GAIN (%d, %d, %s, %s) = %.15e", slot, pin, diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? "PSEUDO" : "FULL", idctm.GetDCSrcRangeLabel(range), factor);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmLoadDCSrcOffsetFactor
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmLoadDCSrcOffsetFactor (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmLoadDCSrcOffsetFactor(slot=%d, pin=%d, diff=%d, range=%d)", slot, pin, diff, range);

  // get cal factor (make it -factor to compensate FPGA addition)
  double factor = DCTM_CAL_DSRC_OFFSET_NOM;
  if (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated() == CCV_PASSED)
    factor = (-dctm(slot)->GetCalibration()->GetDCSrcOffset(pin, diff, range)) - dctm(slot)->GetCalibration()->GetDCSrcOffsetUser(pin, diff, range);

  // convert offset cal factor (+/-16V)
  signed int offset = (signed int)(factor * (1L << 27));

  // write index (HYDRA_CH_SG_CF_INDEX)
  DctmWriteReg16(slot, pin, 0x0A1, BIT(15) | (diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? BIT(14) : 0) | (range << 12) | BIT(11) | 0x7FD);

  // write data (HYDRA_CH_SG_CF_DATA_W0/1)
  DctmWriteReg32(slot, pin, 0x0A2, offset);

  // display data
	if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  DC SRC OFFSET (%d, %d, %s, %s) = %.15e", slot, pin, diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? "PSEUDO" : "FULL", idctm.GetDCSrcRangeLabel(range), factor);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmLoadDCSrcMatchGainFactor
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmLoadDCSrcMatchGainFactor (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmLoadDCSrcMatchGainFactor(slot=%d, pin=%d, diff=%d, range=%d)", slot, pin, diff, range);

  // get cal factor
  double factor = DCTM_CAL_DSRC_MATCH_GAIN_NOM;
  if (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated() == CCV_PASSED)
    factor = dctm(slot)->GetCalibration()->GetDCSrcMatchGain(pin, diff, range);

  // get and convert match gain cal factor (2080374784 = (124kOhm / 500Ohm) << 23)
  unsigned int match_gain = (unsigned int)(factor * 2080374784.0);

  // write index (HYDRA_CH_SG_CF_INDEX)
  DctmWriteReg16(slot, pin, 0x0A1, BIT(15) | (diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? BIT(14) : 0) | (range << 12) | BIT(11) | 0x7FF);

  // write data (HYDRA_CH_SG_CF_DATA_W0/1)
  DctmWriteReg32(slot, pin, 0x0A2, match_gain);

  // display data
	if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  DC SRC MATCH GAIN (%d, %d, %s, %s) = %.15e", slot, pin, diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? "PSEUDO" : "FULL", idctm.GetDCSrcRangeLabel(range), factor);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmLoadDCSrcLinearityFactors
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmLoadDCSrcLinearityFactors (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmLoadDCSrcLinearityFactors(slot=%d, pin=%d, diff=%d, range=%d)", slot, pin, diff, range);

  // for each step
  for (short step = 0 ; step < DCTM_CAL_DSRC_LINEARITY_STEPS ; step++)
  {
    // get cal factor (make it -factor to compensate FPGA addition)
    double factor = DCTM_CAL_DSRC_LINEARITY_NOM;
    if (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated() == CCV_PASSED)
      factor = -dctm(slot)->GetCalibration()->GetDCSrcLinearity(pin, diff, range, step);

    // convert cal factor
    signed int linearity = (signed int)(factor * (1L << 27));

    // write index (HYDRA_CH_SG_CF_INDEX)
    DctmWriteReg16(slot, pin, 0x0A1, BIT(15) | (diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? BIT(14) : 0) | (range << 12) | BIT(11) | step);

    // write data (HYDRA_CH_SG_CF_DATA_W0/1)
    DctmWriteReg32(slot, pin, 0x0A2, linearity);

    // display data
		if (DctmDebug != DCTM_DEBUG_OFF)
      DctmPrint("  DC SRC LINEARITY (%d, %d, %s, %s, %d) = %.15e", slot, pin, diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? "PSEUDO" : "FULL", idctm.GetDCSrcRangeLabel(range), step, 
                factor);
  }
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmLoadDCSrcCMRRCodeFactor
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmLoadDCSrcCMRRCodeFactor (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmLoadDCSrcCMRRCodeFactor(slot=%d, pin=%d, diff=%d)", slot, pin, diff);

  // get CMRR code cal factor
  unsigned short cmrr_code = DCTM_CAL_DSRC_CMRR_CODE_NOM;
  if (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated() == CCV_PASSED)
    cmrr_code = dctm(slot)->GetCalibration()->GetDCSrcCMRRCode(pin, diff);

  // write index (HYDRA_CH_SG_CF_INDEX bits [0..10] + [11])
  DctmWriteReg16(slot, pin, 0x0A1, BIT(15) | (diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? BIT(14) : 0) | BIT(11) | 0x7FC);

  // write data (HYDRA_CH_SG_CF_DATA_W0/1)
  DctmWriteReg32(slot, pin, 0x0A2, (unsigned int)cmrr_code);

  // display data
	if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  DC SRC CMRR CODE (%d, %d, %s) = %04X", slot, pin, diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? "PSEUDO" : "FULL", cmrr_code);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcWaveform
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcWaveform (UINT slot, UINT pin, DCTM_DSRC_WAVEFORM waveform)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcWaveform(slot=%d, pin=%d, waveform=%d)", slot, pin, waveform);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check waveform
  if (waveform != DCTM_DSRC_WAVEFORM_RAMP && waveform != DCTM_DSRC_WAVEFORM_TRIANGLE)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid waveform shape %d", slot, pin, waveform);

  // check for redundancy
  if (dctm(slot)->GetDCSrcWaveform(pin) == waveform)
    return STISTATUS_OK;

  // program it (HYDRA_CH_SG_CNTL bit [0] + [1])
  DctmWriteReg16(slot, pin, 0x0AB, (waveform == DCTM_DSRC_WAVEFORM_RAMP ? 0 : BIT(0)) | BIT(1));

  // shadow it
  dctm(slot)->ShadowDCSrcWaveform(pin, waveform);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcStart
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcStart (UINT slot, UINT pin, double start)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcStart(slot=%d, pin=%d, start=%.10lf)", slot, pin, start);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check start against limits
  if (start < dctm(slot)->GetDCSrcRangeMin() || start > dctm(slot)->GetDCSrcRangeMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid source value of %fV", slot, pin, start);

  // check start against range
  if (fabs(start) > idctm.GetDCSrcRangeVoltage(dctm(slot)->GetDCSrcRange(pin)))
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid source value of %fV for %fV range", slot, pin, start, idctm.GetDCSrcRangeVoltage(dctm(slot)->GetDCSrcRange(pin)));
  
  // check start when combined with common mode offset
  if (fabs((dctm(slot)->GetDCSrcOffset(pin) + start)) > dctm(slot)->GetDCSrcRangeMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid source value of %fV when combined with %fV of common mode offset", slot, pin, start, dctm(slot)->GetDCSrcOffset(pin));

  // stop source if running
  if (DctmStopDCSrc(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // select coarse/fine DAC data from signal generator (HYDRA_CH_SG_CNTL bit [14] + [15])
  DctmWriteReg16(slot, pin, 0x0AB, BIT(14) | BIT(15));

  // program it as 32 bits +/-16V (HYDRA_CH_SG_STRT_VALUE_W0/1) 
  DctmWriteReg32(slot, pin, 0x0A4, (unsigned int)((signed int)(start * (1L << 27))));

  // shadow it
  dctm(slot)->ShadowDCSrcStart(pin, start);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcStep
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcStep (UINT slot, UINT pin, double step)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcStep(slot=%d, pin=%d, step=%.10lf)", slot, pin, step);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check step
  if (step < dctm(slot)->GetDCSrcStepMin() || step > dctm(slot)->GetDCSrcStepMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid waveform step size of %fV", slot, pin, step);

  // check step against start, steps and range
  if (fabs(dctm(slot)->GetDCSrcStart(pin) + (double)(dctm(slot)->GetDCSrcSteps(pin)) * step) > idctm.GetDCSrcRangeVoltage(dctm(slot)->GetDCSrcRange(pin)))
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid waveform step size of %fV combined with start value and number of steps", slot, pin, step);

  // check for redundancy
  if (dctm(slot)->GetDCSrcStep(pin) == step)
    return STISTATUS_OK;

  // program it as 48 bits +/-16V (HYDRA_CH_SG_STEP_VALUE_W0/1/2)
  DctmWriteReg48(slot, pin, 0x0A8, (unsigned long long)((long long)(step * (1LL << 43))));

  // shadow it
  dctm(slot)->ShadowDCSrcStep(pin, step);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCSrcSteps
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCSrcSteps (UINT slot, UINT pin, unsigned int steps)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCSrcSteps(slot=%d, pin=%d, steps=%ld)", slot, pin, steps);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check # of steps
  if (steps < dctm(slot)->GetDCSrcStepsMin() || steps > dctm(slot)->GetDCSrcStepsMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid waveform number of steps %ld", slot, pin, steps);

  // check for redundancy
  if (dctm(slot)->GetDCSrcSteps(pin) == steps)
    return STISTATUS_OK;

  // program it (HYDRA_CH_SG_PTS_SLOPE_W0/1)
  DctmWriteReg32(slot, pin, 0x0A6, steps);

  // shadow it
  dctm(slot)->ShadowDCSrcSteps(pin, steps);

  return STISTATUS_OK;
}

//#################################################################################################################################################################################
// DC MEASURE
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetDCMsrFactors
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmGetDCMsrFactors (UINT slot, UINT pin, double* hi_gain, double* lo_gain, double* hi_offset, double* lo_offset, double* hi_cm_gain, double* lo_cm_gain)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetDCMsrFactors(slot=%d, pin=%d)", slot, pin);

  // get cal factors
  *hi_gain = *lo_gain = DCTM_CAL_DMSR_GAIN_NOM;
  *hi_offset = *lo_offset = DCTM_CAL_DMSR_OFFSET_NOM;
  *hi_cm_gain = *lo_cm_gain = DCTM_CAL_DMSR_CM_GAIN_NOM;
  if (dctm(slot)->GetCalibration() && dctm(slot)->GetCalibrated() == CCV_PASSED)
  {
    // get measure range
    DCTM_DMSR_RANGE range = dctm(slot)->GetDCMsrRange(pin);

    // get dc measure gain cal factor
    *hi_gain = dctm(slot)->GetCalibration()->GetDCMsrGain(pin, DCTM_DMSR_SIDE_HI, range);
    *lo_gain = dctm(slot)->GetCalibration()->GetDCMsrGain(pin, DCTM_DMSR_SIDE_LO, range);

    // get dc measure offset cal factor
    *hi_offset = dctm(slot)->GetCalibration()->GetDCMsrOffset(pin, DCTM_DMSR_SIDE_HI, range);
    *lo_offset = dctm(slot)->GetCalibration()->GetDCMsrOffset(pin, DCTM_DMSR_SIDE_LO, range);

    // get dc measure common mode gain cal factor
    *hi_cm_gain = dctm(slot)->GetCalibration()->GetDCMsrCommonModeGain(pin, DCTM_DMSR_SIDE_HI, range);
    *lo_cm_gain = dctm(slot)->GetCalibration()->GetDCMsrCommonModeGain(pin, DCTM_DMSR_SIDE_LO, range);
  }

  // display data
	if (DctmDebug != DCTM_DEBUG_OFF)
  {
    DctmPrint("  DC MEASURE GAIN     HI = %12.9f  LO = %12.9f", *hi_gain, *lo_gain);
    DctmPrint("  DC MEASURE OFFSET   HI = %12.9f  LO = %12.9f", *hi_offset, *lo_offset);
    DctmPrint("  DC MEASURE CM GAIN  HI = %12.9f  LO = %12.9f", *hi_cm_gain, *lo_cm_gain);
  }
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetDCMsrLogicFactors
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the logic for common mode and stable source application
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmGetDCMsrLogicFactors (UINT slot, UINT pin, short* hi_cm, short* lo_cm, short* hi_ss, short* lo_ss)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetDCMsrLogicFactors(slot=%d, pin=%d)", slot, pin);

  // define logic for adding commom mode and/or stable source data
  unsigned long long relays = dctm(slot)->GetDCRelays(pin);
  bool dmhd_dmhp = relays & DCTM_DC_CONN_RELAY_DMHD_DMHP;
  bool dmld_dmlp = relays & DCTM_DC_CONN_RELAY_DMLD_DMLP;
  bool dmhd_dmld = relays & DCTM_DC_CONN_RELAY_DMHD_DMLD;
  bool dmhp_dmlp = relays & DCTM_DC_CONN_RELAY_DMHP_DMLP;
  bool dshs_dmhd = relays & DCTM_DC_CONN_RELAY_DSHS_DMHD;
  bool dshs_dmld = relays & DCTM_DC_CONN_RELAY_DSHS_DMLD;
  bool dshs_dmhp = relays & DCTM_DC_CONN_RELAY_DSHS_DMHP;
  bool dsls_dmhd = relays & DCTM_DC_CONN_RELAY_DSLS_DMHD;
  bool dsls_dmld = relays & DCTM_DC_CONN_RELAY_DSLS_DMLD;
  bool dsls_dmlp = relays & DCTM_DC_CONN_RELAY_DSLS_DMLP;
  bool dscm_dmhd = relays & DCTM_DC_CONN_RELAY_DSCM_DMHD;
  bool dscm_dmld = relays & DCTM_DC_CONN_RELAY_DSCM_DMLD;

  // hi logic
  *hi_cm = *hi_ss = 0;
  if (dshs_dmhp || (dshs_dmld && dmld_dmlp && dmhp_dmlp) || (dshs_dmld && dmhd_dmld && dmhd_dmhp))
  {
    *hi_cm = 1;
    *hi_ss = 1;
  }
  else if ((dsls_dmlp && dmhp_dmlp) || (dsls_dmlp && dmld_dmlp && dmhd_dmld && dmhd_dmhp) || 
           (dsls_dmhd && dmhd_dmhp) || (dsls_dmhd && dmhd_dmld && dmld_dmlp && dmhp_dmlp))
  {
    *hi_cm = 1;
    *hi_ss = dctm(slot)->GetDCSrcDiffMode(pin) == DCTM_DSRC_DIFF_MODE_FULL ? -1 : 0;
  }

  // lo logic
  *lo_cm = *lo_ss = 0;
  if (dsls_dmlp || (dsls_dmhd && dmhd_dmhp && dmhp_dmlp) || (dsls_dmhd && dmhd_dmld && dmld_dmlp))
  {
    *lo_cm = 1;
    *lo_ss = dctm(slot)->GetDCSrcDiffMode(pin) == DCTM_DSRC_DIFF_MODE_FULL ? -1 : 0;
  }
  else if ((dshs_dmhp && dmhp_dmlp) || (dshs_dmhp && dmhd_dmhp && dmhd_dmld && dmld_dmlp) || 
           (dshs_dmld && dmld_dmlp) || (dshs_dmld && dmhd_dmld && dmhd_dmhp && dmhp_dmlp))
  {
    *lo_cm = 1;
    *lo_ss = 1;
  }

  // additional common mode logic
  if (dctm(slot)->GetDCSrcOffsetMode(pin) == DCTM_DSRC_OFFSET_MODE_GND)
  {
    *hi_cm = 0;
    *lo_cm = 0;
  }

  // debug logic
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint(" HI_CM=%d HI_SS=%d LO_CM=%d LO_SS=%d", *hi_cm, *hi_ss, *lo_cm, *lo_ss);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCMsrDelay
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCMsrDelay (UINT slot, UINT pin, double delay)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCMsrDelay(slot=%d, pin=%d, delay=%f)", slot, pin, delay);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check constraints
  if (delay < dctm(slot)->GetDCMsrDelayMin() || delay > dctm(slot)->GetDCMsrDelayMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure delay of %fs", slot, pin, delay);

  // check for redundancy
  if (dctm(slot)->GetDCMsrDelay(pin) == delay)
    return STISTATUS_OK;

  // program it as us (HYDRA_CH_CAP_DELAY_W0/1)
  DctmWriteReg32(slot, pin, 0x0E4, (unsigned int)(delay * 1e6));

  // shadow it
  dctm(slot)->ShadowDCMsrDelay(pin, delay);

  return STISTATUS_OK;
}
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCMsrPoints
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCMsrPoints (UINT slot, UINT pin, unsigned int points)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCMsrPoints(slot=%d, pin=%d, points=%ld)", slot, pin, points);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check constraints
  if (points < dctm(slot)->GetDCMsrPointsMin() || points > dctm(slot)->GetDCMsrPointsMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure number of points %ld", slot, pin, points);

  // program it without redundancy check (HYDRA_CH_LENGTH_W0/1)
  DctmWriteReg32(slot, pin, 0x0E6, points);

  // shadow it
  dctm(slot)->ShadowDCMsrPoints(pin, points);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCMsrCaptureMode
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCMsrCaptureMode (UINT slot, UINT pin, DCTM_DMSR_CAPTURE_MODE mode)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCMsrCaptureMode(slot=%d, pin=%d, mode=%ld)", slot, pin, mode);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check mode
  if (mode != DCTM_DMSR_CAPTURE_MODE_AVERAGE && mode != DCTM_DMSR_CAPTURE_MODE_ACQUIRE)
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure capture mode %d", slot, pin, mode);

  // check for redundancy
  if (dctm(slot)->GetDCMsrCaptureMode(pin) == mode)
    return STISTATUS_OK;

  // setup capture mode (HYDRA_CH_MEAS_TRIG bits [7] + [6])
  DctmWriteReg16(slot, pin, 0x0E1, BIT(7) | (mode == DCTM_DMSR_CAPTURE_MODE_ACQUIRE ? BIT(6) : 0));

  // shadow it
  dctm(slot)->ShadowDCMsrCaptureMode(pin, mode);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDCMsrSamples
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmSetDCMsrSamples (UINT slot, UINT pin, unsigned int samples)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetDCMsrSamples(slot=%d, pin=%d, samples=%ld)", slot, pin, samples);

  // check slot and pin
  if (DctmValidate(slot, pin) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // check constraints
  if (samples < dctm(slot)->GetDCMsrSamplesMin() || samples > dctm(slot)->GetDCMsrSamplesMax())
    return DctmPrint("DCTM SLOT=%d CHAN=%d Invalid DC measure number of samples to average/acquire %ld", slot, pin, samples);

  // check for redundancy
  if (dctm(slot)->GetDCMsrSamples(pin) == samples)
    return STISTATUS_OK;

  // program it (HYDRA_CH_POINT_AVG_W0)
  DctmWriteReg32(slot, pin, 0x0E8, samples);

  // program divider (HYDRA_CH_DATA_DIV)
  DctmWriteReg16(slot, pin, 0x0E2, samples > 0x4000 ? (unsigned short)(log(samples-1)/log(2))-13 : 0x0000);

  // shadow it
  dctm(slot)->ShadowDCMsrSamples(pin, samples);

  return STISTATUS_OK;
}



//#################################################################################################################################################################################
// AC
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetACRelaysLogic
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned long long DctmGetACRelaysLogic (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetACRelaysLogic(slot=%d, pin=%d)", slot, pin);

  // get connect shadow
  unsigned long long relays = dctm(slot)->GetACConnect(pin);

  // initialize logic
  unsigned long long logic = 0LL;

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
  {                                                                                                                         
    if (logic & DCTM_AC_CONN_MH_DIRECT) DctmPrint("  AMH_DIRECT");
    if (logic & DCTM_AC_CONN_MH_BTSTRP) DctmPrint("  AMH_BTSTRP");
    if (logic & DCTM_AC_CONN_ML_DIRECT) DctmPrint("  AML_DIRECT");
    if (logic & DCTM_AC_CONN_ML_BTSTRP) DctmPrint("  AML_BTSTRP");
  }

  // return logic
  return logic;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetupACDDS
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmSetupACDDS (UINT slot, DCTM_AC_DDS dds, double frequency, bool reset)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetupACDDS(slot=%d, dds=%d, frequency=%f)", slot, dds, frequency);

  // Debug
  bool pwrUpDebug = (getenv("DCTM_DEBUG_DDS")!=NULL);
  FILE *fp = NULL;
  if( pwrUpDebug )
  {
      fp = fopen("/tmp/Dctm_debug.txt", "a");
      fprintf(fp, "DctmSetupACDDS (%i, %i, %f, %i):  ENTERING\n", slot, dds, frequency, reset);
      fflush(fp);
  }

  // DDS definitions
  enum { DATA3, DATA2, DATA1, DATA0, INST, STAT, CTRL, IORST, IOUPD };
  unsigned short DDS[DCTM_AC_DDS_NUM] = {0x160, 0x169, 0x172};

  // reset DDS if requested
  if (reset)
  {
    // special handling for src DDS
    if (dds == DCTM_AC_DDS_SRC)
    {
      // assert AD1955 PWRST (only channel 1)
      DctmWriteReg16(slot, 1, 0x180, 0x03);

      // disable source clock
      DctmWriteReg16(slot, 0x109, CLEAR(2));
    }

    DctmWriteReg16(slot, IORST + DDS[dds], 0x0000);
    DctmWriteReg16(slot, CTRL  + DDS[dds], dds == DCTM_AC_DDS_SRC ? 0x0000 : 0x0008);
    DctmWriteReg64(slot, DATA3 + DDS[dds], 0x0000000000004010LL);
    DctmWriteReg16(slot, INST  + DDS[dds], 0x0000);
    WaitWithSlotWrite(100, slot);
    DctmWriteReg16(slot, IOUPD + DDS[dds], 0x0000);
    DctmWriteReg64(slot, DATA3 + DDS[dds], 0xFF07007900000000LL);
    DctmWriteReg16(slot, INST  + DDS[dds], 0x0001);
    WaitWithSlotWrite(100, slot);
    DctmWriteReg16(slot, IOUPD + DDS[dds], 0x0000);
  }

  // program tunning word
  DctmWriteReg64(slot, DATA3 + DDS[dds], (unsigned long long)(frequency * (1 << 20) + 0.5));
  DctmWriteReg16(slot, INST  + DDS[dds], 0x0006);
  WaitWithSlotWrite(100, slot);
  DctmWriteReg16(slot, IOUPD + DDS[dds], 0x0000);
  WaitWithSlotWrite(50, slot);

  //DEBUG DDS
  if( pwrUpDebug )
  {
      DctmWriteReg16(slot, INST + DDS[dds], 0x0080); 
      WaitWithSlotWrite(50, slot);
      short w3 = DctmReadReg16(slot, DATA3 + DDS[dds]);
      short w2 = DctmReadReg16(slot, DATA2 + DDS[dds]);
      short w1 = DctmReadReg16(slot, DATA1 + DDS[dds]);
      short w0 = DctmReadReg16(slot, DATA0 + DDS[dds]);
      fprintf(fp, "DctmSetupACDDS(slot,dds,frequency,reset):  dds%i, Reg0 %x %x %x %x\n",dds,w3,w2,w1,w0);
      fflush(fp);

      DctmWriteReg16(slot, INST + DDS[dds], 0x0082); 
      WaitWithSlotWrite(50, slot);
      w3 = DctmReadReg16(slot, DATA3 + DDS[dds]);
      w2 = DctmReadReg16(slot, DATA2 + DDS[dds]);
      w1 = DctmReadReg16(slot, DATA1 + DDS[dds]);
      w0 = DctmReadReg16(slot, DATA0 + DDS[dds]);
      fprintf(fp, "DctmSetupACDDS(slot,dds,frequency,reset):  dds%i, Reg1 %x %x %x %x\n",dds,w3,w2,w1,w0);
      fflush(fp);

      DctmWriteReg16(slot, INST + DDS[dds], 0x0086);
      WaitWithSlotWrite(50, slot);
      w3 = DctmReadReg16(slot, DATA3 + DDS[dds]);
      w2 = DctmReadReg16(slot, DATA2 + DDS[dds]);
      w1 = DctmReadReg16(slot, DATA1 + DDS[dds]);
      w0 = DctmReadReg16(slot, DATA0 + DDS[dds]);
      fprintf(fp, "DctmSetupACDDS(slot,dds,frequency,reset):  dds%i, Reg6 %x %x %x %x\n",dds,w3,w2,w1,w0);
      fflush(fp);
  }
  
  // special handling for src DDS
  if (dds == DCTM_AC_DDS_SRC)
  {
    // de-assert AD1955 PWRST (only channel 1)
    DctmWriteReg16(slot, 1, 0x180, 0x02); 

    DctmWriteReg16(slot, CTRL + DDS[dds], 0x0008);

    // enable source clock as alternate measure clk
    DctmWriteReg16(slot, 0x109, SET(2));
    WaitWithSlotWrite(50, slot);
  }

    if( pwrUpDebug )
    {
        fprintf(fp, "DctmSetupACDDS(slot,dds,frequency,reset):  EXITING\n", slot, dds, frequency, reset);
        fflush(fp);
        fclose(fp);
    }
}
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetACSrcFactor
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the requested AC source cal factor
// . reads back range, config, connection and frequency (for cal factor selection)
// . applies nominal as default
// . checks for cal object and calibration passed
// . defines cal connection based on config (dcv) or connection (cadence)
// . obtains frequency pair for interpolation (not needed for all)
// . gets cal factor directly or by interpolation and returns it
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double DctmGetACSrcFactor (UINT slot, UINT pin, DCTM_ASRC_CAL_FACTOR calfactor, unsigned short wave)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetACSrcFactor(slot=%d, pin=%d, calfactor=%d, wave=%d)", slot, pin, calfactor, wave);

  // get initial data
  DCTM_ASRC_RANGE range = dctm(slot)->GetACSrcRange(pin);
  DCTM_ASRC_CONFIG config = dctm(slot)->GetACSrcConfig(pin);
  DCTM_ASRC_CONN_OUT conn = dctm(slot)->GetACSrcConnection(pin);
  double frequency = dctm(slot)->GetACSrcFrequency(pin);

  // define nominal cal factors
  double nominals[DCTM_ASRC_CAL_FACTOR_NUM] =
  {
    DCTM_CAL_ASRC_GAIN_NOM,
    DCTM_CAL_ASRC_PHASE_NOM,
    DCTM_CAL_ASRC_OFFSET_NOM,
    DCTM_CAL_ASRC_OFFSET_GAIN_NOM,
    DCTM_CAL_ASRC_OFFSET_OFFSET_NOM,
    DCTM_CAL_ASRC_CMRR_CODE_NOM
  };

  // get nominal calfactor
  double factor = nominals[calfactor];

  // get frequency index (not needed for all factors)
  unsigned short index = dctm(slot)->GetCalibration()->GetACSrcFrequencyIndex(frequency);

  // get cal object
  DctmCalibration* cal = dctm(slot)->GetCalibration();

  // check if calibrated
  if (cal && dctm(slot)->GetCalibrated() == CCV_PASSED)
    if (range != DCTM_ASRC_RANGE_UNKNOWN && config != DCTM_ASRC_CONFIG_UNKNOWN && frequency != MAXDOUBLE)
    {
      // get connection (based on config or connection)
      DCTM_ASRC_CAL_CONN cal_conn = (config != DCTM_ASRC_CONFIG_RESET ? idctm.GetACSrcConfigConnection(config) : idctm.GetACSrcConnectionCal(conn));

      // get frequencies (not needed for all factors)
      double f1 = cal->GetACSrcFrequency(index);
      double f2 = cal->GetACSrcFrequency(index+1);
      
      // get cal factor
      if (calfactor == DCTM_ASRC_CAL_FACTOR_GAIN && wave == 1)
        factor = DctmGetInterpolation(frequency, cal->GetACSrcGain(pin, range, cal_conn, index), cal->GetACSrcGain(pin, range, cal_conn, index+1), f1, f2);
      //else if (calfactor == DCTM_ASRC_CAL_FACTOR_GAIN)
      //  factor = DctmGetInterpolation(frequency, cal->GetACSrcHarmonicGain(pin, range, cal_conn, index, wave-2), cal->GetACSrcHarmonicGain(pin, range, cal_conn, index+1, wave-2), f1, f2);
      else if (calfactor == DCTM_ASRC_CAL_FACTOR_PHASE && wave == 1)
        factor = DctmGetInterpolation(frequency, cal->GetACSrcPhase(pin, range, cal_conn, index), cal->GetACSrcPhase(pin, range, cal_conn, index+1), f1, f2);
      //else if (calfactor == DCTM_ASRC_CAL_FACTOR_PHASE)
      //  factor = DctmGetInterpolation(frequency, cal->GetACSrcHarmonicPhase(pin, range, cal_conn, index, wave-2), cal->GetACSrcHarmonicPhase(pin, range, cal_conn, index+1, wave-2), f1, f2);
      else if (calfactor == DCTM_ASRC_CAL_FACTOR_OFFSET)
        factor = DctmGetInterpolation(frequency, cal->GetACSrcOffset(pin, range, cal_conn, index), cal->GetACSrcOffset(pin, range, cal_conn, index+1), f1, f2);
      else if (calfactor == DCTM_ASRC_CAL_FACTOR_OFFSET_GAIN)
        factor = cal->GetACSrcOffsetGain(pin, range, cal_conn);
      else if (calfactor == DCTM_ASRC_CAL_FACTOR_OFFSET_OFFSET)
        factor = cal->GetACSrcOffsetOffset(pin, range, cal_conn);
      else if (calfactor == DCTM_ASRC_CAL_FACTOR_CMRR_CODE)
        factor = (double)(cal->GetACSrcCMRRCode(pin, range, cal_conn));

      // display data
      if (DctmDebug != DCTM_DEBUG_OFF)
        DctmPrint("  CAL FACTOR(%d): FACTOR=%12.8f INDEX=%d RANGE=%d CONFIG=%d FREQUENCY=%f", calfactor, factor, index, range, config, frequency);
    }

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  AC SRC CAL FACTOR(%d): %f", calfactor, factor);

  // return cal factor
  return factor;
}
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmProgramACSrcAmplitude (individual waveform version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs the AC src amplitude for the specified wave
// . returns if amplitude not set yet (during power up)
// . gets and applies cal factor (gain)
// . programs it as 32 bits scaled by range
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmProgramACSrcAmplitude (UINT slot, UINT pin, unsigned short wave)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmProgramACSrcAmplitude(slot=%d, pin=%d, wave=%d)", slot, pin, wave);

  // check if amplitude already set
  double amplitude = dctm(slot)->GetACSrcAmplitude(pin, wave);
  if (amplitude == MAXDOUBLE)
    return;

  // get cal factor
  double gain_factor = DctmGetACSrcFactor(slot, pin, DCTM_ASRC_CAL_FACTOR_GAIN, wave);

  // apply calfactor
  double amplitude_cal = amplitude / gain_factor;
  
  // program wave index (HYDRA_ACH_WAVE_SINE_INDEX bits [0..3] + [4])
  DctmWriteReg16(slot, pin, 0x193, BIT(4) | wave);

  // program it (HYDRA_ACH_WAVE_SCALE_LW1/0 - 0x4DBA7700=13.8931V => 11V=0x3D8ACEAB ???)
  DctmWriteReg32(slot, pin, 0x19A, (unsigned int)(-amplitude_cal / idctm.GetACSrcRangeVoltage(dctm(slot)->GetACSrcRange(pin)) * 0x38A06BF7L));

  // display cal factors
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  AC SRC AMPLITUDE(%d): %f = %f / %f", wave, amplitude_cal, amplitude, gain_factor);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmProgramACSrcCMRR
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs the common mode rejection ratio DAC
// . gets cal factor
// . programs cal factor as 12 bit DAC code
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmProgramACSrcCMRR (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmProgramACSrcCMRR(slot=%d, pin=%d)", slot, pin);

  // get cal factor
  unsigned short cmrr_factor = (unsigned short)DctmGetACSrcFactor(slot, pin, DCTM_ASRC_CAL_FACTOR_CMRR_CODE);

  // program CMRR DAC
  DctmSetACSrcDAC(slot, pin, DCTM_ASRC_DAC_CMRR, cmrr_factor);  

  // display cal factor
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  AC SRC COMMON MODE REJECTION RATION: %04X", cmrr_factor);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmProgramACSrcDifferentialOffset
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs the AC source differential offset component
// . returns if value not set yet (during power up)
// . gets and applies cal factor
// . programs it as 32 bits
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmProgramACSrcDifferentialOffset (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmProgramACSrcDifferentialOffset(slot=%d, pin=%d)", slot, pin);

  // check if differential offset already set
  double offset = dctm(slot)->GetACSrcDifferentialOffset(pin);
  if (offset == MAXDOUBLE)
    return;

  // get cal factors
  double offset_factor = DctmGetACSrcFactor(slot, pin, DCTM_ASRC_CAL_FACTOR_OFFSET);

  // apply calfactor
  double offset_cal = offset - offset_factor;

  // program it as 24 bits (HYDRA_ACH_WAVE_DC_W1/0)
  DctmWriteReg32(slot, pin, 0x190, (signed int)(offset_cal / idctm.GetACSrcRangeVoltage(dctm(slot)->GetACSrcRange(pin)) * 0x5D8C755BL)); //   0x6C631C1AL));

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  AC SRC DIFFERENTIAL OFFSET: %f = %f - %f", offset_cal, offset, offset_factor);
}
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmProgramACSrcPhase (individual wave version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// program the phase of the specified wave applying cal factors
// . returns if phase is not yet set (during power up)
// . gets and applies cal factors
// . rounds it to +/-PI
// . programs it as 32 bits
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmProgramACSrcPhase (UINT slot, UINT pin, unsigned short wave)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmProgramACSrcPhase(slot=%d, pin=%d, wave=%d)", slot, pin, wave);

  // check if phase already set
  double phase = dctm(slot)->GetACSrcPhase(pin, wave);
  if (phase == MAXDOUBLE)
    return;

  // get cal factor
  double phase_factor = DctmGetACSrcFactor(slot, pin, DCTM_ASRC_CAL_FACTOR_PHASE, wave);

  // apply cal factor
  double phase_cal = phase - phase_factor;

  // adjust it to +/-PI
  phase_cal = atan2(sin(phase_cal), cos(phase_cal));

  // program wave index (HYDRA_ACH_WAVE_SINE_INDEX bits [0..3] + [4])
  DctmWriteReg16(slot, pin, 0x193, BIT(4) | wave);

  // program it as 32 bits (HYDRA_ACH_WAVE_PHASE_LW1/0)
  DctmWriteReg32(slot, pin, 0x198, (signed int)(phase_cal * (1LL << 28)));

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  AC SRC PHASE(%d): %f = %f - %f", wave, phase_cal, phase, phase_factor);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmProgramACSrcOffset
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs the common mode offset DAC
// . returns if offset value not set yet (during power up)
// . gets and applies cal factors (gain and offset)
// . programs it as 16 bits inverted (not 2's complement)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmProgramACSrcOffset (UINT slot, UINT pin)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmProgramACSrcOffset(slot=%d, pin=%d)", slot, pin);

  // check if common mode offset already set
  double offset = dctm(slot)->GetACSrcOffset(pin);
  if (offset == MAXDOUBLE)
    return;

  // get cal factors
  double gain_factor = DctmGetACSrcFactor(slot, pin, DCTM_ASRC_CAL_FACTOR_OFFSET_GAIN);
  double offset_factor = DctmGetACSrcFactor(slot, pin, DCTM_ASRC_CAL_FACTOR_OFFSET_OFFSET);

  // apply cal factors
  double offset_cal = (offset - offset_factor) / gain_factor;

  // program offset as 16 bits inverted (HYDRA_ACH_DAC_CM_V - 0x0000=11.17057V 0xFFFF=-11.17091V)
  DctmWriteReg16(slot, pin, 0x18A, (unsigned short)((10.687068219 - offset_cal) * 0xFFFF / 21.374136437));

  // display cal factors
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  AC SRC COMMON MODE OFFSET: %f = (%f - %f) / %f", offset_cal, offset, offset_factor, gain_factor);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetupACSrcAD1955
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// program the DAC AD1955 internal registers
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmSetupACSrcAD1955 (UINT slot, UINT pin, DCTM_ASRC_DAC dac, unsigned short r0, unsigned short r1, unsigned short volume)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmSetupACSrcAD1955(slot=%d, pin=%d, dac=%d, r0=%04X, r1=%04X, volume=%04X)", slot, pin, dac, r0, r1, volume);

  // program it (HYDRA_ACH_DAC_CNTL/HYDRA_ACH_DAC_CAL_CNTL)
  unsigned short address = (dac == DCTM_ASRC_DAC_SINE ? 0x188 : 0x189);
  DctmWriteReg16(slot, pin, address, r0 & 0xFFF3);                      // DAC control register 0
  DctmWriteReg16(slot, pin, address, (r1 & 0xFFF3) | 0x01);             // DAC control register 1
  DctmWriteReg16(slot, pin, address, ((volume << 2) && 0xFFF3) | 0x10); // DAC left volume register
  DctmWriteReg16(slot, pin, address, ((volume << 2) && 0xFFF3) | 0x11); // DAC right volume register
}

//#################################################################################################################################################################################
// AC MEASURE
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetACMsrFactor
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the requested AC measure cal factor
// . reads back range, filter, config and frequency setup
// . applies nominal as default
// . checks for cal object and calibration passed
// . obtains frequency pair for interpolation
// . gets cal factor pair for interpolation
// . calculates final cal factor by interpolation and returns it
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double DctmGetACMsrFactor (UINT slot, UINT pin, DCTM_AMSR_CAL_FACTOR calfactor)
{
  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("DctmGetACMsrFactor(slot=%d, pin=%d, calfactor=%d)", slot, pin, calfactor);

  // get initial data
  DCTM_AMSR_RANGE range = dctm(slot)->GetACMsrRange(pin);
  DCTM_AMSR_FILTER filter = dctm(slot)->GetACMsrFilter(pin);
  DCTM_AMSR_CONFIG config = dctm(slot)->GetACMsrConfig(pin);
  DCTM_AMSR_CONN conn = dctm(slot)->GetACMsrConnection(pin);
  double frequency = dctm(slot)->GetACMsrFrequency(pin);

  // define cal connection based on config (dcv) or connection (cadence)
  DCTM_AMSR_CONN_DIRECT direct_conn = (config != DCTM_AMSR_CONFIG_RESET ? idctm.GetACMsrConfigConnectionDirect(config) : idctm.GetACMsrConnectionCalDirect(conn));
  DCTM_AMSR_CONN_NULL null_conn = (config != DCTM_AMSR_CONFIG_RESET ? idctm.GetACMsrConfigConnectionNull(config) : idctm.GetACMsrConnectionCalNull(conn));

  // define mode null or direct based on config (dcv) or mode (cadence)
  bool null = ((config >= DCTM_AMSR_CONFIG_DIFF_NULL && config <= DCTM_AMSR_CONFIG_SE_NEG_NULL) || dctm(slot)->GetACMsrMode(pin) == DCTM_AMSR_MODE_NULL);

  // define nominal cal factors
  double factor;
  switch(calfactor)
  {
    case DCTM_AMSR_CAL_FACTOR_GAIN:   factor = null ? DCTM_CAL_AMSR_NULL_GAIN_NOM   : DCTM_CAL_AMSR_DIRECT_GAIN_NOM;   break;
    case DCTM_AMSR_CAL_FACTOR_OFFSET: factor = null ? DCTM_CAL_AMSR_NULL_OFFSET_NOM : DCTM_CAL_AMSR_DIRECT_OFFSET_NOM; break;
    case DCTM_AMSR_CAL_FACTOR_PHASE:  factor = null ? DCTM_CAL_AMSR_NULL_PHASE_NOM  : DCTM_CAL_AMSR_DIRECT_PHASE_NOM;  break;
  }

  // get cal object and check if calibrated
  DctmCalibration* cal = dctm(slot)->GetCalibration();
  if (cal && dctm(slot)->GetCalibrated() == CCV_PASSED)
  {
    // get factors
    unsigned short index;
    double frequency1, frequency2;
    double factor1, factor2;
    if (null)
    {
      index = dctm(slot)->GetCalibration()->GetACMsrFrequencyNullIndex(frequency);
      frequency1 = cal->GetACMsrFrequencyNull(index);
      frequency2 = cal->GetACMsrFrequencyNull(index+1);
      switch(calfactor)
      {
        case DCTM_AMSR_CAL_FACTOR_GAIN:
          factor1 = cal->GetACMsrNullGain(pin, range, filter, null_conn, index);
          factor2 = cal->GetACMsrNullGain(pin, range, filter, null_conn, index+1);
          break;
        case DCTM_AMSR_CAL_FACTOR_OFFSET:
          factor1 = cal->GetACMsrNullOffset(pin, range, filter, null_conn, index);
          factor2 = cal->GetACMsrNullOffset(pin, range, filter, null_conn, index+1);
          break;
        case DCTM_AMSR_CAL_FACTOR_PHASE:
          factor1 = cal->GetACMsrNullPhase(pin, range, filter, null_conn, index);
          factor2 = cal->GetACMsrNullPhase(pin, range, filter, null_conn, index+1);
          break;
      }
    }
    else
    {
      index = dctm(slot)->GetCalibration()->GetACMsrFrequencyDirectIndex(frequency);
      frequency1 = cal->GetACMsrFrequencyDirect(index);
      frequency2 = cal->GetACMsrFrequencyDirect(index+1);
      switch(calfactor)
      {
        case DCTM_AMSR_CAL_FACTOR_GAIN:
          factor1 = cal->GetACMsrDirectGain(pin, range, filter, direct_conn, index);
          factor2 = cal->GetACMsrDirectGain(pin, range, filter, direct_conn, index+1);
          break;
        case DCTM_AMSR_CAL_FACTOR_OFFSET:
          factor1 = cal->GetACMsrDirectOffset(pin, range, filter, direct_conn, index);
          factor2 = cal->GetACMsrDirectOffset(pin, range, filter, direct_conn, index+1);
          break;
        case DCTM_AMSR_CAL_FACTOR_PHASE:
          factor1 = cal->GetACMsrDirectPhase(pin, range, filter, direct_conn, index);
          factor2 = cal->GetACMsrDirectPhase(pin, range, filter, direct_conn, index+1);
          break;
      }
    }

    // get final factor by interpolation
    factor = DctmGetInterpolation(frequency, factor1, factor2, frequency1, frequency2);

    // display data
    if (DctmDebug != DCTM_DEBUG_OFF)
      DctmPrint("  CAL FACTOR: INDEX=%d FACTOR=%f/%f (RANGE=%d FILTER=%d CONFIG=%d FREQUENCY=%f, NULL=%d)", index, factor1, factor2, range, filter, config, frequency, null);
  }

  // display data
  if (DctmDebug != DCTM_DEBUG_OFF)
    DctmPrint("  AC MSR CAL FACTOR(%d): %f", calfactor, factor);

  // return cal factor
  return factor;
}


//#################################################################################################################################################################################
// SUPPORT
//#################################################################################################################################################################################
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetBoard
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DctmBoard* DctmGetBoard (UINT slot)
{
  return (DctmBoard*)GetTestHeadBoard(slot, TH_SLOT_DCTM);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGetInterpolation
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double DctmGetInterpolation (double value, double a1, double a2, double b1, double b2)
{
  return (value - b1) * (a2 - a1) / (b2 - b1) + a1;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmValidate
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmValidate (UINT slot, UINT pin)
{
  // check slot
  if (!dctm(slot))
    return DctmPrint("DCTM Invalid slot %d", slot);

  // check pin
  if (pin < 1 || pin > DCTM_CHANNELS_PER_SLOT)
    return DctmPrint("DCTM Invalid pin %d", pin);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSelectChannel
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmSelectChannel (UINT slot, UINT pin)
{
  // check for redundancy
  if (dctm(slot)->GetSelectedChannel() == pin)
    return;

  // select both DC and AC (HYDRA_CHAN_SEL and HYDRA_AC_CHAN_SEL bit [1..0] + [2])
  WriteRegister(slot, 0x40, BIT(2) | (pin - 1));
  if (dctm(slot)->GetBaseline() >= 2) 
    WriteRegister(slot, 0x140, BIT(2) | (pin - 1));

  // debug
  if (DctmDebug == DCTM_DEBUG_REGISTERS)
    DctmPrint("  W %04X=%04X C=%d", 0x40, BIT(2) | (pin - 1), pin);

  // shadow it
  dctm(slot)->ShadowSelectedChannel(pin);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmReadReg
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned long long DctmReadReg (UINT slot, UINT pin, unsigned short address, unsigned short bits)
{
  // select channel
  if (pin)
    DctmSelectChannel(slot, pin);

  // read register
  unsigned short value16 = 0;
  unsigned long long value = 0LL;
  for (short i = 0 ; i < (bits / 16) ; i++)
  {
    ReadRegister(slot, address + i, &value16);
    value = (value << 16) | value16;
  }

  // debug
  if (DctmDebug == DCTM_DEBUG_REGISTERS)
    for (short i = 0 ; i < (bits / 16) ; i++)
      if (pin)
        DctmPrint("  R %04X=%04X C=%d",  address + i, value, pin);
      else
        DctmPrint("  R %04X=%04X",  address + i, value);

  // return value
  return value;
}

// these versions should be used for registers with address from 0x000:0x007F and 0x100:0x017F
unsigned short     DctmReadReg16 (UINT slot, unsigned short address) { return DctmReadReg(slot, 0, address, 16); }
// these versions should be used for registers with address from 0x080:0x0FF and 0x180:0x1FF
unsigned short     DctmReadReg16 (UINT slot, UINT pin, unsigned short address) { return DctmReadReg(slot, pin, address, 16); }
unsigned int      DctmReadReg32 (UINT slot, UINT pin, unsigned short address) { return DctmReadReg(slot, pin, address, 32); }
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmWriteReg
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmWriteReg (UINT slot, UINT pin, unsigned short address, unsigned long long value, unsigned short bits)
{
  // select channel
  if (pin)
    DctmSelectChannel(slot, pin);

  // write register
  for (short i = 0 ; i < (bits / 16) ; i++)
    WriteRegister(slot, address + i, (unsigned short)(value >> (bits - ((i + 1) * 16))));

  // debug
  if (DctmDebug == DCTM_DEBUG_REGISTERS)
    for (short i = 0 ; i < (bits / 16) ; i++)
      if (pin)
        DctmPrint("  W %04X=%04X C=%d", address + i, (unsigned short)(value >> (bits - ((i + 1) * 16))), pin);
      else
        DctmPrint("  W %04X=%04X", address + i, (unsigned short)(value >> (bits - ((i + 1) * 16))));
}

// these versions should be used for registers with address from 0x000:0x007F and 0x100:0x017F
void DctmWriteReg16 (UINT slot, unsigned short address, unsigned short     value) { DctmWriteReg(slot, 0, address, value, 16); }
void DctmWriteReg32 (UINT slot, unsigned short address, unsigned int      value) { DctmWriteReg(slot, 0, address, value, 32); }
void DctmWriteReg64 (UINT slot, unsigned short address, unsigned long long value) { DctmWriteReg(slot, 0, address, value, 64); }

// these versions should be used for registers with address from 0x080:0x0FF and 0x180:0x1FF
void DctmWriteReg16 (UINT slot, UINT pin, unsigned short address, unsigned short     value) { DctmWriteReg(slot, pin, address, value, 16); }
void DctmWriteReg32 (UINT slot, UINT pin, unsigned short address, unsigned int      value) { DctmWriteReg(slot, pin, address, value, 32); }
void DctmWriteReg48 (UINT slot, UINT pin, unsigned short address, unsigned long long value) { DctmWriteReg(slot, pin, address, value, 48); }
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEBUG
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmPrint
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DctmPrint(char *format, ...)
{
  // format message
  va_list args;
  va_start(args, format);
  char str[1000];
  vsprintf(str, format, args);
  va_end(args);

  // show message
  printf("  %s\n", str);

  // return error
  return STISTATUS_ERROR;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmSetDebug
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmSetDebug (DCTM_DEBUG mode)
{
  // set debug mode
  DctmDebug = mode;
}



// TO BE REMOVED
double DctmACSrcFrequency[DCTM_ASRC_FREQ_NUM];
double DctmACMsrFrequencyDirect[DCTM_AMSR_FREQ_DIRECT_NUM];
double DctmACMsrFrequencyNull[DCTM_AMSR_FREQ_NULL_NUM];

