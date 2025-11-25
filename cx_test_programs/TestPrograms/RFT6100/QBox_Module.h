/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// Search Engine Constants
#define MAX_TARGETS  4
#define MAX_ITERATIONS  64
#define LINEAR_SEARCH  9999
#define BINARY_SEARCH  9998
#define SLOPE_SEARCH  9997

extern short log_amp_ovi_number;
extern short log_amp_ovi_channel;
extern short log_amp_ovi_slot;
extern float crest_factor;
extern float IF_gain_delta[4],IF_gain_data[2];
extern BOOL measure_if_gain_response;
// Search Engine variables
extern BOOL SearchDone;
extern int SearchIterations,TransferFunctionSign,ThisSearch,ThisIteration;

extern double SearchTarget,SearchTolerance,SearchSlope;
extern float SearchStep,MaxForceValue,MinForceValue,MaxMeasureValue,MinMeasureValue,LastMeasureValues[2];
extern float ForceValues[MAX_ITERATIONS],MeasureValues[MAX_ITERATIONS][2];
extern float LastValidForceValues[5][MAX_TARGETS];
extern int iterationsPerSearch[5][MAX_TARGETS];
// Log detector calibration values
// These arrays are used to perform a linear best fit to the last three measured values of the search for the calibration of the log amp
extern double AT_A[2][2],AT_Y[2],det_AT_A,det_slope_matrix,det_intercept_matrix;
extern double cdma_volt_per_db[3][2][MAX_TARGETS];  // 1 = PCSA, 2 = PCSB, 3 = CELL (collumn one is slope, collumn 2 is intercept)
extern double wcdma_volt_per_db[3][2][MAX_TARGETS];
extern double cw_volt_per_db[3][2];
extern BOOL servo_using_log_amp;
extern BOOL log_amp_calibrated_cell,log_amp_calibrated_pcs_a,log_amp_calibrated_pcs_b,log_amp_calibrated_wcdma;
extern BOOL log_amp_calibrated_cw;
// Qbox Globals        
extern short QBOX_dutsite_port,QBOX_mode;
extern short QBOX_path;

extern float  window_rfp[16384];





//  These 7 constants define the mode of the QBOX 	
//#define QBOX_PATH_OFF  0
//#define QBOX_THRU  1
//#define QBOX_AMPS  2
//#define QBOX_PCS  3
//#define QBOX_IMT  4
//#define QBOX_COUPLER_REFL  5
//#define QBOX_SOURCE  6

// These constants define the dut interface ports to the QBOX
#define CELL_PORT  QBOX_PORT18
#define PCSA_PORT  QBOX_PORT19
#define PCSB_PORT  QBOX_PORT21

// These constants define the DSP requirements for modulated carrier measurements
//#define PI  rad(180.0)

// WCDMA has frame rate  10ms  38,400 points at 3.84Ms/s data rate
#define WCDMA_IQ_SOURCE_DATA_SIZE  38400*4
#define WCDMA_IQ_SOURCE_SAMPLE_RATE  3.84 MHz*4
#define WCDMA_MOD_CARRIER_MEASURE_SIZE  WCDMA_IQ_SOURCE_DATA_SIZE*2
#define WCDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE  WCDMA_IQ_SOURCE_SAMPLE_RATE*2
#define WCDMA_IF_FREQ  WCDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE/4
#define WCDMA_RES_BW  WCDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE/WCDMA_MOD_CARRIER_MEASURE_SIZE
#define WCDMA_MODULATION_BW  3.84 MHz

// CDMA pilot data rate is 1.2288Mcps and length of pilot sequences is 32768 (2^15)
#define CDMA_IQ_SOURCE_DATA_SIZE  8192*2 
#define CDMA_IQ_SOURCE_SAMPLE_RATE  CDMA_MODULATION_BW*16
#define CDMA_MOD_CARRIER_MEASURE_SIZE  CDMA_IQ_SOURCE_DATA_SIZE
#define CDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE  CDMA_IQ_SOURCE_SAMPLE_RATE
#define CDMA_IF_FREQ  CDMA_MODULATION_BW*2  // with hi side lo, the digitized spectrum is not inverted if use 3*CDMA_RES_BW
#define ACPR_IF_FREQ  CDMA_ACPR_RES_BW*2475.0
#define CDMA_RES_BW  CDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE/CDMA_MOD_CARRIER_MEASURE_SIZE
#define CDMA_RES_BW_HS  HS_DIG_SAMPLE_RATE_CDMA/HS_DIG_MEASURE_SIZE
#define CDMA_MODULATION_BW  1.2288 MHz
#define HS_DIG_SAMPLE_RATE_CDMA  CDMA_MODULATION_BW*32 // 39.3216MHz
#define HS_DIG_MEASURE_SIZE  CDMA_IQ_SOURCE_DATA_SIZE*3 //(HS_DIG_SAMPLE_RATE_CDMA/CDMA_IQ_SOURCE_SAMPLE_RATE) // oversampling must still occupy source UTP
//#define HS_DIG_MEASURE_SIZE  CDMA_IQ_SOURCE_DATA_SIZE*round(HS_DIG_SAMPLE_RATE_CDMA/CDMA_IQ_SOURCE_SAMPLE_RATE) // oversampling must still occupy source UTP
// ACPR Constants for PCS and CELL 

#define CELL_OFFSET_1  885 KHz
#define PCS_OFFSET_1  1.25 MHz
#define CELL_PCS_OFFSET_2  1.98 MHz
#define CDMA_OFFSET_BW  30 KHz
#define CDMA_BW_NORMALIZATION  10.0*log(CDMA_MODULATION_BW/CDMA_OFFSET_BW)
#define CDMA_ACPR_IF_ENV  CDMA_IF_FREQ
#define CDMA_ACPR_ENV_BW  CDMA_MODULATION_BW
#define CDMA_ACPR_MEASURE_SAMPLE_RATE  CDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE
#define CDMA_ACPR_MEASURE_SIZE  CDMA_MOD_CARRIER_MEASURE_SIZE
#define CDMA_ACPR_BW_NORMALIZATION  10.0*log(CDMA_ACPR_ENV_BW/CDMA_OFFSET_BW)
#define CDMA_ACPR_RES_BW  CDMA_ACPR_MEASURE_SAMPLE_RATE/CDMA_ACPR_MEASURE_SIZE
// ACLR Constants for IMT (WCDMA)

#define WCDMA_OFFSET_1  5.0 MHz
#define WCDMA_OFFSET_2  10.0 MHz
#define WCDMA_OFFSET_BW  3.84 MHz

// RX NOISE Constants

#define CELL_RX_NOISE_OFFSET  45.0 MHz
#define PCS_RX_NOISE_OFFSET  80.0 MHz
#define WCDMA_RX_NOISE_OFFSET  190.0 MHz
#define RX_NOISE_MEASURE_BW  1 MHz
#define RX_NOISE_MEASURE_SAMPLE_RATE  9.8304 MHz //5.12MHz
#define RX_NOISE_MEASURE_SIZE  4096		
#define RX_NOISE_IF_FREQ  RX_NOISE_MEASURE_SAMPLE_RATE/8.0
#define RX_NOISE_RES_BW  RX_NOISE_MEASURE_SAMPLE_RATE/RX_NOISE_MEASURE_SIZE

// QBOX Transmit Band frequencies

#define WCDMA_CARRIER_FREQ  1950.0 MHz
#define PCS_CARRIER_FREQ  1875.0 MHz
#define CELL_CARRIER_FREQ  836.52 MHz


void Search_Setup(int SearchType, float MaxForce, float MinForce, double Target, double Tolerance, int MaxIterations, int TFsign, float SearchSeed);
void SearchEval(float MeasureData);
void Qbox_Measure_Modulated_Power(QBOX_PORT dutsite_port, float pin, double carrier_freq,float * modulated_power,float *log_amp_voltage);
void Qbox_Measure_Adj_Channel_Power(QBOX_PORT dutsite_port, float pin,double carrier_freq,float *channel_power_dbc);
void Qbox_Measure_Rx_Channel_Noise(QBOX_PORT dutsite_port,double tx_carrier_freq,double rx_offset_freq,float * noise_pwr_dbm_per_hz);
