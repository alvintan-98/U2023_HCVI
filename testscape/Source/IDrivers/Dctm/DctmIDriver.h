//---------------------------------------------------------------------------------------------------------------------
// DctmIDriver.h
//---------------------------------------------------------------------------------------------------------------------
//
// 2007-04-03 jvf   SPR 113322 - created
//---------------------------------------------------------------------------------------------------------------------
#ifndef DctmIDriver_H
#define DctmIDriver_H


//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "DctmInfo.h"
#include "../StepBusIo.h"
#include "DctmBoard.h"


//---------------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//---------------------------------------------------------------------------------------------------------------------
// bit operations

enum DCTM_ASRC_DAC_REG0
{
  AD1955_PCM_DATA_24_BITS         = 0x0000,
  AD1955_PCM_DATA_20_BITS         = BIT(2),
  AD1955_PCM_DATA_18_BITS         = BIT(3),
  AD1955_PCM_DATA_16_BITS         = BIT(3) | BIT(2),
  AD1955_PCM_DATA_I2S             = 0x0000,
  AD1955_PCM_DATA_RIGHT_JUSTIFIED = BIT(4),
  AD1955_PCM_DATA_DSP             = BIT(5),
  AD1955_PCM_DATA_LEFT_JUSTIFIED  = BIT(5) | BIT(4),
  AD1955_DEEMPHASIS_CURVE_NONE    = 0x0000,
  AD1955_DEEMPHASIS_CURVE_44_1KHZ = BIT(6),
  AD1955_DEEMPHASIS_CURVE_32KHZ   = BIT(7),
  AD1955_DEEMPHASIS_CURVE_48KHZ   = BIT(7) | BIT(6),
  AD1955_PCM_FS_48KHZ             = 0x0000,
  AD1955_PCM_FS_96KHZ             = BIT(8),
  AD1955_PCM_FS_192KHZ            = BIT(9),
  AD1955_OUTPUT_STEREO            = 0x0000,
  AD1955_OUTPUT_MONO_LEFT         = BIT(11),
  AD1955_OUTPUT_MONO_RIGHT        = BIT(11) | BIT(10),
  AD1955_DATA_FORMAT_PCM          = 0x0000,
  AD1955_DATA_FORMAT_EXTERNAL_DF  = BIT(12),
  AD1955_DATA_FORMAT_SACD_SLAVE   = BIT(13),
  AD1955_DATA_FORMAT_SACD_MASTER  = BIT(13) | BIT(12),
  AD1955_NOT_MUTED                = 0x0000,
  AD1955_MUTED                    = BIT(14),
  AD1955_OPERATION                = 0x0000,
  AD1955_POWERED_DOWN             = BIT(15)
};

enum DCTM_AC_SRC_DAC_REG1
{
  AD1955_SACD_PHASE_EDGE_RISING  = 0x0000,
  AD1955_SACD_PHASE_EDGE_FALLING = BIT(2),
  AD1955_SACD_BIT_NORMAL         = 0x0000,
  AD1955_SACD_BIT_INVERTED       = BIT(3),
  AD1955_SACD_PHASE_0            = 0x0000,
  AD1955_SACD_PHASE_1            = BIT(4),
  AD1955_SACD_PHASE_2            = BIT(5),
  AD1955_SACD_PHASE_3            = BIT(5) | BIT(4),
  AD1955_SACD_MODE_NORMAL        = 0x0000,
  AD1955_SACD_MODE_PHASE         = BIT(6),
  AD1955_SACD_BIT_RATE_64XFS     = 0x0000,
  AD1955_SACD_BIT_RATE_128XFS    = BIT(7),
  AD1955_ZERO_FLAG_POLARITY_HIGH = 0x0000,
  AD1955_ZERO_FLAG_POLARITY_LOW  = BIT(8),
  AD1955_MCLK_MODE_256XFS        = 0x0000,
  AD1955_MCLK_MODE_512XFS        = BIT(9),
  AD1955_MCLK_MODE_768XFS        = BIT(10)
};


//---------------------------------------------------------------------------------------------------------------------
// PROTOTYPES
//---------------------------------------------------------------------------------------------------------------------
// API
// init
STISTATUS           DctmBoardInit                             (UINT slot, double setpoint = 0.0);
STISTATUS           DctmSetDefault                            (UINT slot, double setpoint = 0.0);
STISTATUS           DctmSetDefault                            (UINT slot, UINT pin);
STISTATUS           DctmSetDCDefault                          (UINT slot, UINT pin);
STISTATUS           DctmSetACDefault                          (UINT slot, UINT pin);
// board                                                      
STISTATUS           DctmConnectTestPoint                      (UINT slot, UINT pin, DCTM_TEST_POINT test_point, DCTM_TEST_POINT_SELECTION selection);
STISTATUS           DctmSetTRMDMode                           (UINT slot, DCTM_TRMD_MODE mode, double setpoint = 0.0);
// dc                                                         
STISTATUS           DctmConnectDC                             (UINT slot, UINT pin, unsigned long long relays_close);
STISTATUS           DctmDisconnectDC                          (UINT slot, UINT pin, unsigned long long relays_open);
STISTATUS           DctmGenerateDCSelfTestTriggers            (UINT slot, UINT pin);
// dc source                                                  
STISTATUS           DctmGetDCSrcOutput                        (UINT slot, UINT pin, double *src_output);
STISTATUS           DctmLoadDCSrcFactors                      (UINT slot);
STISTATUS           DctmSetDCSrcBuckRefDAC                    (UINT slot, unsigned short code);
STISTATUS           DctmSetDCSrcBuckRefMode                   (UINT slot, UINT pin, DCTM_DSRC_BUCK_REF_MODE mode);
STISTATUS           DctmSetDCSrcCoarseDAC                     (UINT slot, UINT pin, DCTM_DSRC_COARSE_DAC coarse_dac);
STISTATUS           DctmSetDCSrcConnection                    (UINT slot, UINT pin, DCTM_DSRC_CONN conn);
STISTATUS           DctmSetDCSrcDAC                           (UINT slot, UINT pin, DCTM_DSRC_DAC dac, unsigned short code);
STISTATUS           DctmSetDCSrcDiffMode                      (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff);
STISTATUS           DctmSetDCSrcFineBuck                      (UINT slot, UINT pin, DCTM_DSRC_FINE_BUCK fine_buck);
STISTATUS           DctmSetDCSrcOffset                        (UINT slot, UINT pin, double offset, bool force = false);
STISTATUS           DctmSetDCSrcOffsetToGround                (UINT slot, UINT pin);
STISTATUS           DctmSetDCSrcOutput                        (UINT slot, UINT pin, double output);
STISTATUS           DctmSetDCSrcRange                         (UINT slot, UINT pin, double level, double* range = NULL);
STISTATUS           DctmSetDCSrcSignalGenerator               (UINT slot, UINT pin, DCTM_DSRC_WAVEFORM waveform, double from, unsigned int steps, double step);
STISTATUS           DctmStartDCSrc                            (UINT slot, UINT pin, SYNCBUS_LINE line, unsigned int triggers = 0, double period = 0.0);
STISTATUS           DctmStopDCSrc                             (UINT slot, UINT pin);
// dc measure                                                 
STISTATUS           DctmGetDCMsrOverrangeStatus               (UINT slot, UINT pin, int overrangeFlag, bool* clipping);
STISTATUS           DctmGetDCMsrPointsCaptured                (UINT slot, UINT pin, unsigned int* points);
STISTATUS           DctmGetDCMsrValue                         (UINT slot, UINT pin, DCTM_DMSR_RESULT result, double *msr_value);
STISTATUS           DctmGetDCMsrValues                        (UINT slot, UINT pin, double *hi, double* lo, double* mh, double* ml);
STISTATUS           DctmReadDCMsrCapture                      (UINT slot, UINT pin, double* data, double wait = 1.0, bool* clipping = NULL, bool dut = false);
STISTATUS           DctmReadDCMsrCapture                      (UINT slot, UINT pin, double* hi_data, double* lo_data, double* ss_data, double wait = 1.0, bool* clipping = NULL, bool dut = false);
STISTATUS           DctmSetDCMsrCapture                       (UINT slot, UINT pin, unsigned int points, DCTM_DMSR_CAPTURE_MODE mode, unsigned int samples, double delay);
STISTATUS           DctmSetDCMsrConnection                    (UINT slot, UINT pin, DCTM_DMSR_CONN conn);
STISTATUS           DctmSetDCMsrFilter                        (UINT slot, UINT pin, DCTM_DMSR_FILTER filter);
STISTATUS           DctmSetDCMsrMode                          (UINT slot, UINT pin, DCTM_DMSR_MODE mode);
STISTATUS           DctmSetDCMsrRange                         (UINT slot, UINT pin, double level, double* range = NULL);
STISTATUS           DctmSetDCMsrSignalInversion               (UINT slot, UINT pin, DCTM_DMSR_INVERSION hi, DCTM_DMSR_INVERSION lo);
STISTATUS           DctmStartDCMsr                            (UINT slot, UINT pin, SYNCBUS_LINE line = SYNCBUS_LINE_DISABLED, unsigned int triggers = 0, double period = 0.0);
STISTATUS           DctmStopDCMsr                             (UINT slot, UINT pin);
STISTATUS 					DctmWaitDCMsr 														(UINT slot, UINT pin, double wait);
// ac                                                         
STISTATUS           DctmConnectAC                             (UINT slot, UINT pin, unsigned long long relays_close);
STISTATUS           DctmDisconnectAC                          (UINT slot, UINT pin, unsigned long long relays_open);
// ac source                                                  
STISTATUS           DctmGetACSrcInitialPhase                  (UINT slot, UINT pin, double* phase);
STISTATUS           DctmSetACSrcAmplitude                     (UINT slot, UINT pin, double amplitude, unsigned short wave = 1, bool force = false);
STISTATUS           DctmSetACSrcConfiguration                 (UINT slot, UINT pin, DCTM_ASRC_CONFIG config);
STISTATUS           DctmSetACSrcConnection                    (UINT slot, UINT pin, DCTM_ASRC_CONN_OUT conn);
STISTATUS           DctmSetACSrcDAC                           (UINT slot, UINT pin, DCTM_ASRC_DAC dac, unsigned short code);
STISTATUS           DctmSetACSrcDACMute                       (UINT slot, UINT pin, DCTM_ASRC_DAC dac, bool mute);
STISTATUS           DctmSetACSrcDifferentialOffset            (UINT slot, UINT pin, double offset, DCTM_ASRC_DAC dac = DCTM_ASRC_DAC_SINE);
STISTATUS           DctmSetACSrcFilter                        (UINT slot, DCTM_ASRC_NOTCH filter);
STISTATUS           DctmSetACSrcFrequency                     (UINT slot, UINT pin, double frequency, unsigned short wave = 1, DCTM_ASRC_DAC = DCTM_ASRC_DAC_SINE, bool force = false);
STISTATUS           DctmSetACSrcFundamental                   (UINT slot, UINT pin, double frequency, double amplitude, double phase, double dc_offset = 0.0, bool force = false);
STISTATUS           DctmSetACSrcHarmonic                      (UINT slot, UINT pin, unsigned short harmonic, double amplitude, double phase);
STISTATUS           DctmSetACSrcMute                          (UINT slot, UINT pin, bool mute);
STISTATUS           DctmSetACSrcOffset                        (UINT slot, UINT pin, double offset);
STISTATUS           DctmSetACSrcPhase                         (UINT slot, UINT pin, double phase, unsigned short wave = 1);
STISTATUS           DctmSetACSrcRange                         (UINT slot, UINT pin, double level, double* range = NULL, bool force = false);
STISTATUS           DctmSetACSrcTrigger                       (UINT slot, UINT pin, DCTM_ASRC_TRIGGER mode);
STISTATUS           DctmSetACSrcWaveform                      (UINT slot, UINT pin, double frequency, double amplitude, double phase, unsigned short wave = 1, DCTM_ASRC_DAC dac = DCTM_ASRC_DAC_SINE, bool force = false);
STISTATUS           DctmSetACSrcWaveformShape                 (UINT slot, UINT pin, DCTM_ASRC_WAVEFORM waveform);
STISTATUS           DctmStartACSrc                            (UINT slot, UINT pin, SYNCBUS_LINE line = SYNCBUS_LINE_DISABLED);
STISTATUS           DctmStopACSrc                             (UINT slot, UINT pin);
// ac measure                                                 
STISTATUS           DctmReadACMsrCapture                      (UINT slot, UINT pin, double* data, double wait = 1.0, bool* clipping = NULL, signed int* raw_data = NULL);
STISTATUS           DctmSetACMsrCapture                       (UINT slot, UINT pin, unsigned int points, double tone = 0.0, unsigned short utp_average = 1);
STISTATUS           DctmSetACMsrDelay                         (UINT slot, UINT pin, double delay);
STISTATUS           DctmSetACMsrClock                         (UINT slot, UINT pin, DCTM_AMSR_CLOCK clock, bool wait = true);
STISTATUS           DctmSetACMsrConfiguration                 (UINT slot, UINT pin, DCTM_AMSR_CONFIG config);
STISTATUS           DctmSetACMsrConnection                    (UINT slot, UINT pin, DCTM_AMSR_CONN conn, bool force = false);
STISTATUS           DctmSetACMsrFilter                        (UINT slot, UINT pin, DCTM_AMSR_FILTER filter);
STISTATUS           DctmSetACMsrMode                          (UINT slot, UINT pin, DCTM_AMSR_MODE mode);
STISTATUS           DctmSetACMsrPoints                        (UINT slot, UINT pin, unsigned int points, unsigned short utp_average = 1);
STISTATUS           DctmSetACMsrRange                         (UINT slot, UINT pin, double level, double* range = NULL);
STISTATUS           DctmSetACMsrSampleRate                    (UINT slot, double sample_rate);
STISTATUS           DctmSetACMsrTrigger                       (UINT slot, UINT pin, DCTM_AMSR_TRIGGER mode);
STISTATUS           DctmStartACMsr                            (UINT slot, UINT pin, SYNCBUS_LINE line = SYNCBUS_LINE_DISABLED, double delay = 0.0);
STISTATUS           DctmStopACMsr                             (UINT slot, UINT pin);
STISTATUS 					DctmWaitACMsr 														(UINT slot, UINT pin, double wait);
// support                                                    
STISTATUS           DctmGetBoardID                            (UINT slot, DCTM_STAGE stage, unsigned short* board_id);
STISTATUS           DctmGetFPGARevision                       (UINT slot, DCTM_STAGE stage, unsigned short* fpga_revision);
STISTATUS           DctmGetMonitor                            (UINT slot, DCTM_BRD_MONITOR monitor, double *value);
STISTATUS           DctmGetMonitor                            (UINT slot, UINT pin, DCTM_MONITOR monitor, double *value);
bool                DctmGetRiderPresent                       (UINT slot);
STISTATUS           DctmGetStatus                             (UINT slot, DCTM_BRD_FLAG flag, bool* status);
STISTATUS           DctmGetStatus                             (UINT slot, UINT pin, DCTM_FLAG flag, bool* status);
STISTATUS           DctmReadMemory                            (UINT slot, DCTM_STAGE stage, unsigned int address, unsigned int words, unsigned short* data);
STISTATUS           DctmReadRegister                          (UINT slot, unsigned short address, unsigned short* value);
STISTATUS           DctmReadRegister                          (UINT slot, UINT pin, unsigned short address, unsigned short* value);
STISTATUS           DctmWriteMemory                           (UINT slot, DCTM_STAGE stage, unsigned int address, unsigned int words, unsigned short* data);
STISTATUS           DctmWriteRegister                         (UINT slot, unsigned short address, unsigned short value);
STISTATUS           DctmWriteRegister                         (UINT slot, UINT pin, unsigned short address, unsigned short value);
                                                              
// INTERNAL ONLY                                              
// board                                                      
bool                DctmGetStatus                             (UINT slot, DCTM_BRD_FLAG flag);
bool                DctmGetStatus                             (UINT slot, UINT pin, DCTM_FLAG flag);
// dc                                                         
unsigned long long  DctmGetDCRelaysLogic                      (UINT slot, UINT pin);
// dc source                                                  
void                DctmLoadDCSrcGainFactor                   (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range);
void                DctmLoadDCSrcOffsetFactor                 (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range);
void                DctmLoadDCSrcMatchGainFactor              (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range);
void                DctmLoadDCSrcLinearityFactors             (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range);
void                DctmLoadDCSrcCMRRCodeFactor               (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff);
STISTATUS           DctmSetDCSrcStart                         (UINT slot, UINT pin, double start);
STISTATUS           DctmSetDCSrcStep                          (UINT slot, UINT pin, double steps);
STISTATUS           DctmSetDCSrcSteps                         (UINT slot, UINT pin, unsigned int steps);
STISTATUS           DctmSetDCSrcWaveform                      (UINT slot, UINT pin, DCTM_DSRC_WAVEFORM waveform);
// dc measure                                                 
void                DctmGetDCMsrFactors                       (UINT slot, UINT pin, double* hi_gain, double* lo_gain, double* hi_offset, double* lo_offset, double* hi_cm_gain, double* lo_cm_gain);
void                DctmReadDCMsr                             (UINT slot, UINT pin, unsigned int points, unsigned short* data);
STISTATUS           DctmSetDCMsrDelay                         (UINT slot, UINT pin, double delay);
STISTATUS           DctmSetDCMsrCaptureMode                   (UINT slot, UINT pin, DCTM_DMSR_CAPTURE_MODE mode);
STISTATUS           DctmSetDCMsrPoints                        (UINT slot, UINT pin, unsigned int points);
STISTATUS           DctmSetDCMsrSamples                       (UINT slot, UINT pin, unsigned int samples);
// ac                                                         
unsigned long long  DctmGetACRelaysLogic                      (UINT slot, UINT pin);
void                DctmSetupACDDS                            (UINT slot, DCTM_AC_DDS dds, double frequency, bool reset = false);
// ac source
double              DctmGetACSrcFactor                        (UINT slot, UINT pin, DCTM_ASRC_CAL_FACTOR calfactor, unsigned short harmonic = 0);
void                DctmProgramACSrcAmplitude                 (UINT slot, UINT pin, unsigned short harmonic = 1);
void                DctmProgramACSrcCMRR                      (UINT slot, UINT pin);
void                DctmProgramACSrcDifferentialOffset        (UINT slot, UINT pin);
void                DctmProgramACSrcOffset                    (UINT slot, UINT pin);
void                DctmProgramACSrcPhase                     (UINT slot, UINT pin, unsigned short harmonic = 1);
void                DctmSetupACSrcAD1955                      (UINT slot, UINT pin, DCTM_ASRC_DAC dac, unsigned short r0, unsigned short r1, unsigned short volume = 0x3FFF);
// ac measure                                                 
void                DctmGetDCMsrLogicFactors                  (UINT slot, UINT pin, short* hi_cm, short* lo_cm, short* hi_ss, short* lo_ss);
double              DctmGetACMsrFactor                        (UINT slot, UINT pin, DCTM_AMSR_CAL_FACTOR calfactor);
// support                                                    
DctmBoard*          DctmGetBoard                              (UINT slot);
double              DctmGetInterpolation                      (double value, double factorA1, double factorA2, double factorB1, double factorB2);
STISTATUS           DctmValidate                              (UINT slot, UINT pin = 1);
void                DctmSelectChannel                         (UINT pin, UINT slot);
unsigned long long  DctmReadReg                               (UINT slot, UINT pin, unsigned short address, unsigned short bits);
unsigned short      DctmReadReg16                             (UINT slot, unsigned short address);
unsigned short      DctmReadReg16                             (UINT slot, UINT pin, unsigned short address);
unsigned int       DctmReadReg32                             (UINT slot, UINT pin, unsigned short address);
void                DctmWriteReg                              (UINT slot, UINT pin, unsigned short address, unsigned long long value, unsigned short bits);
void                DctmWriteReg16                            (UINT slot, unsigned short address, unsigned short value);
void                DctmWriteReg32                            (UINT slot, unsigned short address, unsigned int value);
void                DctmWriteReg64                            (UINT slot, unsigned short address, unsigned long long value);
void                DctmWriteReg16                            (UINT slot, UINT pin, unsigned short address, unsigned short value);
void                DctmWriteReg32                            (UINT slot, UINT pin, unsigned short address, unsigned int value);
void                DctmWriteReg48                            (UINT slot, UINT pin, unsigned short address, unsigned long long value);
// debug                                                      
STISTATUS           DctmPrint                                 (char *format, ...);
void                DctmSetDebug                              (DCTM_DEBUG mode);

#endif


