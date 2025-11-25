//---------------------------------------------------------------------------------------------------------------------
// DigHrIDriver.h
//---------------------------------------------------------------------------------------------------------------------
//
// 2005-09-14 jvf   SPR 103545     - provide multiple measures support
// 2003-09-18 jvf   SPR 70935      - updated for checker
// 2003-09-12 jvf   SPR 77890      - changed status display handling
// 2003-02-17 jvf   SPR LTXun25723 - fixed generic code
//---------------------------------------------------------------------------------------------------------------------

#ifndef DigHrIDriver_H
#define DigHrIDriver_H



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "DspHrIDriver.h"



//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// REGISTERS ADDRESS
//---------------------------------------------------------------------------------------------------------------------
#define DIGHR_INC                     0x0080
#define DIGHR_VER(p)                  (0x0100+DIGHR_INC*(p-1))
#define DIGHR_CTRL(p)                 (0x0101+DIGHR_INC*(p-1))
#define DIGHR_ADDR_L(p)               (0x0102+DIGHR_INC*(p-1))
#define DIGHR_ADDR_H(p)               (0x0103+DIGHR_INC*(p-1))
#define DIGHR_LEN_L(p)                (0x0104+DIGHR_INC*(p-1))
#define DIGHR_LEN_H(p)                (0x0105+DIGHR_INC*(p-1))
#define DIGHR_STATUS(p)               (0x0106+DIGHR_INC*(p-1))
#define DIGHR_OFFSET(p)               (0x0142+DIGHR_INC*(p-1))
#define DIGHR_RELAYS(p)               (0x0143+DIGHR_INC*(p-1))


//---------------------------------------------------------------------------------------------------------------------
// REGISTERS BIT DEFINES
//---------------------------------------------------------------------------------------------------------------------
// DIGHR_CTRL
#define DIGHR_CPU_TRIGGER             0x0001
#define DIGHR_STOP_TRIGGER_MODE       0x0002
#define DIGHR_IMMED_TRIGGER_MODE      0x0004
#define DIGHR_EXT_SYNC_ENABLE         0x0008
#define DIGHR_SYNCBUS_TRIGGER_ENABLE  0x0010   
#define DIGHR_MARKER_1_ENABLE         0x0200
#define DIGHR_MARKER_2_ENABLE         0x0400
#define DIGHR_SYNCBUS_TRIGGER_MASK    0x00E0
#define DIGHR_SYNCBUS_TRIGGER_SHIFT   5
// DIGHR_STATUS
#define DIGHR_RUNNING                 0x0001
// DIGHR_RELAYS
#define DIGHR_AUX_P                   0x0002 // K10
#define DIGHR_AUX_N                   0x0004 // K6
#define DIGHR_DUT_P                   0x0008 // K11
#define DIGHR_DUT_N                   0x0010 // K7
#define DIGHR_24DB_ATTEN              0x0020 // K5
#define DIGHR_18DB_ATTEN              0x0040 // K4
#define DIGHR_12DB_ATTEN              0x0080 // K3
#define DIGHR_6DB_ATTEN               0x0100 // K2
#define DIGHR_0DB_ATTEN               0x0200 // K1
#define DIGHR_BRF_NOTCH_BEFORE        0x0400 // K15
#define DIGHR_LPF_BYPASS              0x0800 // K14
#define DIGHR_LPF_NOISE               0x1000 // K12
#define DIGHR_LPF_ANTIALIAS           0x2000 // K8
#define DIGHR_BRF_BYPASS              0x4000 // K13
#define DIGHR_BRF_NOTCH_AFTER         0x8000 // K9
#define DIGHR_ATTEN_SHIFT             5 

#define DIGHR_ATTEN_MASK              (~(DIGHR_0DB_ATTEN | DIGHR_6DB_ATTEN | DIGHR_12DB_ATTEN | DIGHR_18DB_ATTEN | DIGHR_24DB_ATTEN))
#define DIGHR_CONN_MASK               (~(DIGHR_AUX_N | DIGHR_AUX_P | DIGHR_DUT_N | DIGHR_DUT_P))
#define DIGHR_FILTER_MASK             (~(DIGHR_BRF_BYPASS | DIGHR_BRF_NOTCH_BEFORE | DIGHR_BRF_NOTCH_AFTER | DIGHR_LPF_BYPASS | DIGHR_LPF_ANTIALIAS | DIGHR_LPF_NOISE))




//---------------------------------------------------------------------------------------------------------------------
// STRUCTS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DigHrCalFactors
//---------------------------------------------------------------------------------------------------------------------
typedef struct
{
  double offset_gain;
  double measure_offset;
  double measure_gain;
} DigHrCalFactors;


//---------------------------------------------------------------------------------------------------------------------
// DigHrStatus
//---------------------------------------------------------------------------------------------------------------------
typedef struct
{
  double                frequency[3];                      // DDS A, B and P
  DSPHR_PCLOCKMODE      mode;                              // DDS P mode
  bool                  status[DIGHR_CHANS_PER_SLOT];      // true=active, false=idle
  unsigned int         points[DIGHR_CHANS_PER_SLOT];
  float                 offset[DIGHR_CHANS_PER_SLOT];
  DSPHR_CLOCKSELECT     clock[DIGHR_CHANS_PER_SLOT];
  DIGHR_RANGETYPE       range[DIGHR_CHANS_PER_SLOT];
  DIGHR_FILTERTYPE      filter[DIGHR_CHANS_PER_SLOT];
  DIGHR_CONNECTIONTYPE  connection[DIGHR_CHANS_PER_SLOT];
  DSPHR_TRIGGERSRC      trigger[DIGHR_CHANS_PER_SLOT];
  DSPHR_MARKERTYPE      marker[DIGHR_CHANS_PER_SLOT];
  bool                  nominal[DIGHR_CHANS_PER_SLOT];
} DigHrStatus; 



//---------------------------------------------------------------------------------------------------------------------
// PROTOTYPES
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DRIVER CALLS
//---------------------------------------------------------------------------------------------------------------------
C_DRIVER_API IDRIVERS_API STISTATUS DigHrBoardInit            (UINT slot, BOOL memory);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrClearWaveforms       (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrConnect              (UINT slot, UINT pin, DIGHR_CONNECTIONTYPE connection);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrDisconnect           (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrDisableMarker        (UINT slot, UINT pin, DSPHR_MARKERTYPE marker);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrEnableMarker         (UINT slot, UINT pin, DSPHR_MARKERTYPE marker);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetMarker            (UINT slot, UINT pin, DSPHR_MARKERTYPE marker);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrReadData             (UINT slot, UINT pin, ULONG points, short *data,
                                                                float timeout, const char *waveform = NULL);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrReadBinaryData       (UINT slot, UINT pin, ULONG startAddress, ULONG points, short *data,
                                                                float timeout);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrReadWaveform         (UINT slot, UINT pin, ULONG points, float* data,
                                                                float timeout, const char *waveform = NULL);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrReadWaveformDouble   (UINT slot, UINT pin, ULONG points, double* data,
                                                                float timeout, const char *waveform = NULL);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSelectClock          (UINT slot, UINT pin, DSPHR_CLOCKSELECT clock);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetClock             (UINT slot, DSPHR_DDSTYPE dds, double frequency);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetDutClock          (UINT slot, DSPHR_PCLOCKMODE mode, double frequency);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetFilter            (UINT slot, UINT pin, DIGHR_FILTERTYPE filter);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetOffset            (UINT slot, UINT pin, float offset);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetPoints            (UINT slot, UINT pin, ULONG points);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetTrigger           (UINT slot, UINT pin, DSPHR_TRIGGERSRC trigger);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetMode              ( UINT slot, UINT pin, DSPHR_PCLOCKMODE mode );
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetRange             (UINT slot, UINT pin, float range);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrStart                (UINT slot, UINT pin, ULONG points,
                                                                DSPHR_TRIGGERSRC trigger, bool sync, 
                                                                const char *waveform = NULL);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrStop                 (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrTrigger              (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrWait                 (UINT slot, UINT pin,
                                                                float timeout = DIGHR_DEFAULT_TIMEOUT);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrReadMarker           (UINT slot, UINT pin, ULONG points, short *data,
                                                                DSPHR_MARKERTYPE marker,
                                                                float timeout=DIGHR_DEFAULT_TIMEOUT,
                                                                const char *waveform = NULL);

#ifdef __cplusplus
StiDigHRBoard*                      DigHrBoard                (UINT slot);
#endif

C_DRIVER_API              STISTATUS DigHrGotoStoredState      (UINT slots, UINT channels, DigHRChannelState& storedState); 
C_DRIVER_API              STISTATUS DigHrTestAndUpdateState   (UINT slot, UINT pin, DigHRChannelState& testState);


//---------------------------------------------------------------------------------------------------------------------
// CALIBRATION CALLS
//---------------------------------------------------------------------------------------------------------------------
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetOffsetGain        (UINT slot, UINT pin, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetMeasureOffset     (UINT slot, UINT pin, UINT range, UINT filter,
                                                                UINT connection, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetMeasureGain       (UINT slot, UINT pin, UINT range, UINT filter,
                                                                UINT connection, double gain);
void                                DigHrGetCalibration       (UINT slot, UINT pin, DigHrCalFactors *cal);
C_DRIVER_API IDRIVERS_API STISTATUS DigHrSetNominalCalFactors (UINT slot, UINT pin, bool nominal);


//---------------------------------------------------------------------------------------------------------------------
// ERROR HANDLING CALLS
//---------------------------------------------------------------------------------------------------------------------
STISTATUS                           DigHrError                (const char *function_name, const char *format, ...);
bool                                ValidDigHrPin             (UINT pin, bool dual=true);
bool                                ValidDigHrSlot            (UINT slot);


//---------------------------------------------------------------------------------------------------------------------
// DEBUG CALLS
//---------------------------------------------------------------------------------------------------------------------
STISTATUS                           DigHrDebug                (bool);


#endif // DigHrIDriver_H
