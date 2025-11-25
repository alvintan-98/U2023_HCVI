//---------------------------------------------------------------------------------------------------------------------
// AwgHrIDriver.h
//---------------------------------------------------------------------------------------------------------------------
//
// 2004-10-25 jvf   SPR 94011      - fixed offset DAC offset calfactor
// 2003-09-18 jvf   SPR 70935      - updated for checker
// 2003-09-12 jvf   SPR 77890      - changed status display handling
// 2003-02-17 jvf   SPR LTXun25723 - fixed generic code
// 2003-01-20 jvf   SPR LTXun25252 - changed notch filter to bandpass
// 2003-01-08 jvf   SPR LTXun24890 - added connect marker syntax
//---------------------------------------------------------------------------------------------------------------------

#ifndef AwgHrIDriver_H
#define AwgHrIDriver_H



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "DspHrIDriver.h"



//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// GENERAL DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define AWGHR_MEM_SIZE                  (DSPHR_MEM_SIZE/2)
#define AWGHR_MAX_FREQUENCY             768000.0
#define AWGHR_CLOCK_FACTOR              32.0
#define AWGHR_OFFSET_DAC_FS             6.25f
#define AWGHR_OFFSET_DAC_LIMIT          6.0f
#define AWGHR_OFFSET_DAC_FACTOR         5242.72f            // (2^(16-1)-1) / AWGHR_OFFSET_DAC_FS
#define AWGHR_SOURCE_DAC_FS             6.276
#define AWGHR_SOURCE_DAC_LIMIT          6.0
#define AWGHR_SOURCE_DAC_FACTOR         1336616.794136393   // (2^(24-1)-1) / AWGHR_SOURCE_DAC_FS
#define AWGHR_GAIN(range)               ((float)AWGHR_SOURCE_DAC_LIMIT/range)
#define AWGHR_MAX_GAIN                  1.8f
#define AWGHR_ADD_FACTOR                83538.559592f       // 1 / (2^4 * (AWGHR_SOURCE_DAC_FS * 2 / 2^24))
#define AWGHR_DEFAULT_TIMEOUT           3.0f


//---------------------------------------------------------------------------------------------------------------------
// REGISTERS DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define AWGHR_INC                       0x0080
#define AWGHR_VER(p)                    (0x0100+AWGHR_INC*(p-1))
#define AWGHR_CTRL(p)                   (0x0101+AWGHR_INC*(p-1))
#define AWGHR_ADDR_L(p)                 (0x0102+AWGHR_INC*(p-1))
#define AWGHR_ADDR_H(p)                 (0x0103+AWGHR_INC*(p-1))
#define AWGHR_LEN_L(p)                  (0x0104+AWGHR_INC*(p-1))
#define AWGHR_LEN_H(p)                  (0x0105+AWGHR_INC*(p-1))
#define AWGHR_LOOP(p)                   (0x0106+AWGHR_INC*(p-1))
#define AWGHR_STATUS(p)                 (0x0108+AWGHR_INC*(p-1))
#define AWGHR_SYNC(p)                   (0x0109+AWGHR_INC*(p-1))
#define AWGHR_FORCE_L(p)                (0x010A+AWGHR_INC*(p-1))
#define AWGHR_FORCE_H(p)                (0x010B+AWGHR_INC*(p-1))
#define AWGHR_FORCE(p)                  (0x010C+AWGHR_INC*(p-1))
#define AWGHR_OFFSET(p)                 (0x0142+AWGHR_INC*(p-1))
#define AWGHR_RELAYS(p)                 (0x0143+AWGHR_INC*(p-1))
#define AWGHR_MULT(p)                   (0x0144+AWGHR_INC*(p-1))
#define AWGHR_ADD(p)                    (0x0145+AWGHR_INC*(p-1))


//---------------------------------------------------------------------------------------------------------------------
// REGISTER BITS DEFINES
//---------------------------------------------------------------------------------------------------------------------
// AWGHR_CTRL
#define AWGHR_CPU_TRIGGER               0x0001
#define AWGHR_STOP_TRIGGER_MODE         0x0002
#define AWGHR_IMMED_TRIGGER_MODE        0x0004
#define AWGHR_EXT_SYNC_ENABLE           0x0008
#define AWGHR_SYNCBUS_TRIGGER_ENABLE    0x0010   
#define DSPHR_MARKER_1_ENABLE           0x0200
#define DSPHR_MARKER_2_ENABLE           0x0400
#define AWGHR_LOOP_COUNT_ENABLE         0x0800
#define AWGHR_SYNCBUS_TRIGGER_MASK      0x00E0
#define AWGHR_SYNCBUS_TRIGGER_SHIFT     5

#define DSPHR_MARKER_ENA_MASK           ~(DSPHR_MARKER_1_ENABLE | DSPHR_MARKER_2_ENABLE)

// AWGHR_STATUS
#define AWGHR_RUNNING                   0x0001

// AWGHR_RLY_CTRL
#define AWGHR_LS_ON                     0x0001 // U8*, U9, U15*		//	NOTE : on schematic is actually LS_OFF
#define AWGHR_LS_AUX_N                  0x0002 // U11  
#define AWGHR_LS_DUT_N                  0x0004 // U10
#define AWGHR_AUX_N                     0x0008 // K10
#define AWGHR_AUX_P                     0x0010 // K1
#define AWGHR_DUT_N                     0x0020 // K11		//	NOTE : This is really SRC_NEG on the schematic
#define AWGHR_DUT_P                     0x0040 // K2		//	NOTE : This is really SRC_POS on the schematic
#define AWGHR_FLTR_BYPASS               0x0080 // K12
#define AWGHR_24DB_ATTEN                0x0100 // K9
#define AWGHR_18DB_ATTEN                0x0200 // K8
#define AWGHR_12DB_ATTEN                0x0400 // K7
#define AWGHR_6DB_ATTEN                 0x0800 // K6
#define AWGHR_0DB_ATTEN                 0x1000 // K5
#define AWGHR_FLTR_BANDPASS             0x2000 // K3
#define AWGHR_FLTR_NOISE_REDUCTION      0x4000 // K13
#define AWGHR_FLTR_RECONSTRUCTION       0x8000 // K4
#define AWGHR_ATTEN_MASK	            (~(AWGHR_24DB_ATTEN | AWGHR_18DB_ATTEN | AWGHR_12DB_ATTEN | AWGHR_6DB_ATTEN |\
                                           AWGHR_0DB_ATTEN ))
#define AWGHR_CONN_MASK                 (~(AWGHR_LS_ON | AWGHR_LS_AUX_N | AWGHR_LS_DUT_N | AWGHR_AUX_N | AWGHR_AUX_P |\
                                           AWGHR_DUT_N | AWGHR_DUT_P))
#define AWGHR_FILTER_MASK               (~(AWGHR_FLTR_RECONSTRUCTION | AWGHR_FLTR_NOISE_REDUCTION |\
                                           AWGHR_FLTR_BANDPASS | AWGHR_FLTR_BYPASS))
#define AWGHR_RELAYS_RESET              (AWGHR_LS_DUT_N | AWGHR_LS_AUX_N | AWGHR_FLTR_BYPASS | AWGHR_0DB_ATTEN)
#define AWGHR_ATTEN_SHIFT               8 

// AWGHR CONNECTIONS
#define AWGHR_SEP_LS_LOC                (AWGHR_DUT_P                                | AWGHR_LS_AUX_N | AWGHR_LS_ON)
#define AWGHR_SEP_LS_REM                (AWGHR_DUT_P                                | AWGHR_LS_AUX_N              )
#define AWGHR_SEN                       (              AWGHR_DUT_N | AWGHR_LS_DUT_N | AWGHR_LS_AUX_N | AWGHR_LS_ON)
#define AWGHR_DIF                       (AWGHR_DUT_P | AWGHR_DUT_N | AWGHR_LS_DUT_N | AWGHR_LS_AUX_N | AWGHR_LS_ON)

#define AWGHR_AUX_SEP_LS_LOC            (AWGHR_AUX_P               | AWGHR_LS_DUT_N                  | AWGHR_LS_ON)
#define AWGHR_AUX_SEP_LS_REM            (AWGHR_AUX_P               | AWGHR_LS_DUT_N                               )
#define AWGHR_AUX_SEN                   (              AWGHR_AUX_N | AWGHR_LS_DUT_N | AWGHR_LS_AUX_N | AWGHR_LS_ON)
#define AWGHR_AUX_DIF                   (AWGHR_AUX_P | AWGHR_AUX_N | AWGHR_LS_DUT_N | AWGHR_LS_AUX_N | AWGHR_LS_ON)



//---------------------------------------------------------------------------------------------------------------------
// STRUCTS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// AwgHrWaveform
//---------------------------------------------------------------------------------------------------------------------
struct struct_AwgHrWaveform
{
  char                          name[255];
  unsigned int                 address;
  unsigned int                 points;
  unsigned int                 available_points;
  bool                          maxvolt;
  float                         range;
  float                         maxvalue;
  float                         minvalue;
  struct struct_AwgHrWaveform  *next;
};

typedef struct struct_AwgHrWaveform AwgHrWaveform;

//---------------------------------------------------------------------------------------------------------------------
// GLOBAL
//---------------------------------------------------------------------------------------------------------------------
// AwgHrWaveform
extern	AwgHrWaveform *awghrWaveform[OEM_TOTAL_SLOTS][AWGHR_CHANS_PER_SLOT];


//---------------------------------------------------------------------------------------------------------------------
// AwgHrCalFactors
//---------------------------------------------------------------------------------------------------------------------
typedef struct
{
  double source_gain;
  double source_offset;
  double offset_gain;
  double offset_offset;
} AwgHrCalFactors;


//---------------------------------------------------------------------------------------------------------------------
// AwgHrStatus
//---------------------------------------------------------------------------------------------------------------------
typedef struct
{
  double                frequency[3];
  DSPHR_PCLOCKMODE      mode;
  bool                  running[AWGHR_CHANS_PER_SLOT];
  char                  waveform[AWGHR_CHANS_PER_SLOT][255];
  unsigned int         points[AWGHR_CHANS_PER_SLOT];
  unsigned short        loop[AWGHR_CHANS_PER_SLOT];
  float                 offset[AWGHR_CHANS_PER_SLOT];
  float                 gain[AWGHR_CHANS_PER_SLOT];
  DSPHR_CLOCKSELECT     clock[AWGHR_CHANS_PER_SLOT];
  AWGHR_RANGETYPE       range[AWGHR_CHANS_PER_SLOT];
  AWGHR_FILTERTYPE      filter[AWGHR_CHANS_PER_SLOT];
  AWGHR_CONNECTIONTYPE  connection[AWGHR_CHANS_PER_SLOT];
  DSPHR_TRIGGERSRC      trigger[AWGHR_CHANS_PER_SLOT];
  DSPHR_MARKERTYPE      marker[AWGHR_CHANS_PER_SLOT];
  bool                  nominal[AWGHR_CHANS_PER_SLOT];
} AwgHrStatus; 



//---------------------------------------------------------------------------------------------------------------------
// PROTOTYPES
//---------------------------------------------------------------------------------------------------------------------
//---­-----------------------------------------------------------------------------------------------------------------
// EXTERNAL CALLS
//---­-----------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DRIVER CALLS
//---------------------------------------------------------------------------------------------------------------------
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrBoardInit            (UINT slot, BOOL memory);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrConnect              (UINT slot, UINT pin, AWGHR_CONNECTIONTYPE connection);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrConnectMarker        (UINT slot, UINT pin, DSPHR_MARKERTYPE marker,
                                                                SYNCBUS_LINE line);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrDisableMarker        (UINT slot, UINT pin, DSPHR_MARKERTYPE marker);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrDisconnect           (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrEnableMarker         (UINT slot, UINT pin, DSPHR_MARKERTYPE marker);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrLoadData             (UINT slot, UINT pin, const char *waveform, ULONG points,
                                                                ULONG *data);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrLoadMarker           (UINT slot, UINT pin, DSPHR_MARKERTYPE marker,
                                                                const char *pattern, ULONG points, USHORT *data);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrLoadWaveform         (UINT slot, UINT pin, const char *waveform, ULONG points,
                                                                double *data, float maxvolt = 0.0);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSelectClock          (UINT slot, UINT pin, DSPHR_CLOCKSELECT clock);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSetClock             (UINT slot, DSPHR_DDSTYPE clock, double frequency);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSetDCOutput          (UINT slot, UINT pin, double output);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSetDutClock          (UINT slot, DSPHR_PCLOCKMODE mode, double frequency);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSetGain              (UINT slot, UINT pin, float gain);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSetFilter            (UINT slot, UINT pin, AWGHR_FILTERTYPE filter);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSetMarker            (UINT slot, UINT pin, DSPHR_MARKERTYPE marker,
                                                                const char *pattern, USHORT data);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSetOffset            (UINT slot, UINT pin, float offset);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrStart                (UINT slot, UINT pin, const char *waveform,
                                                                DSPHR_TRIGGERSRC trigger, USHORT loop, bool sync);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrStop                 (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrTrigger              (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrUnloadWaveform       (UINT slot, UINT pin, const char *waveform = NULL);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrWait                 (UINT slot, UINT pin,
		                                                     	float timeout = AWGHR_DEFAULT_TIMEOUT);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHrGotoStoredState 	  (UINT slots, UINT channels, const AwgHRChannelState& storedState);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrTestAndUpdateState   (UINT slots, UINT channels, AwgHRChannelState& storedState);


#ifdef __cplusplus
StiAwgHRBoard*                      AwgHrBoard                 (UINT slot);
#endif


//---------------------------------------------------------------------------------------------------------------------
// CALIBRATION CALLS
//---------------------------------------------------------------------------------------------------------------------
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSetOffsetOffset      (UINT slot, UINT pin, UINT connection, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSetOffsetGain        (UINT slot, UINT pin, UINT connection, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSetSourceOffset      (UINT slot, UINT pin, UINT range, UINT filter,
                                                                UINT connection, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSetSourceGain        (UINT slot, UINT pin, UINT range, UINT filter,
                                                                UINT connection, double gain);
void                                AwgHrGetCalibration       (UINT slot, UINT pin, AwgHrCalFactors* cal);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHrSetNominalCalFactors (UINT slot, UINT pin, bool nominal);


//---­-----------------------------------------------------------------------------------------------------------------
// LOCAL CALLS
//---­-----------------------------------------------------------------------------------------------------------------
//---­-----------------------------------------------------------------------------------------------------------------
// WAVEFORM MANAGEMENT CALLS
//---­-----------------------------------------------------------------------------------------------------------------
AwgHrWaveform*                      WaveformCreate            (UINT slot, UINT pin, const char *name, 
                                                                unsigned int points, bool maxvolt = false,
                                                                float range = 1.0, float maxvalue = 0.0,
                                                                float minvalue = 0.0);
AwgHrWaveform*                      WaveformGet               (UINT slot, UINT pin, const char *name, int &waveNum );
void                                WaveformDeleteAll         (UINT slot, UINT pin);
void                                WaveformDelete            (UINT slot, UINT pin, const char *name);
short                               WaveformCount             (UINT slot, UINT pin);


//---------------------------------------------------------------------------------------------------------------------
// ERROR HANDLING CALLS
//---------------------------------------------------------------------------------------------------------------------
STISTATUS                           AwgHrError                (const char *function_name, const char *format, ...);
bool                                ValidAwgHrPin             (UINT pin, bool dual = true);
bool                                ValidAwgHrSlot            (UINT slot);


//---------------------------------------------------------------------------------------------------------------------
// DEBUG CALLS
//---------------------------------------------------------------------------------------------------------------------
STISTATUS                           AwgHrDebug                (bool);


#endif // AwgHrIDriver_H
