//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage AwgHsb board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#ifndef AwgHsbBoard_H
#define AwgHsbBoard_H



#include "TestHeadBoard.h"

#define AWGHSB_HS_KEY 0xDEADBEEF
#define AWGHSB_PINS                                 2

#define AWGHSB_ZERO_BASED_PIN(p)		   (((p>0)&&(p<3))?(p-1):0)

#define AWGHSB_CAL_CHANNEL_COUNT                    2
#define AWGHSB_CAL_FILTER_FREQUENCY_COUNT           4
#define AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT    4
#define AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT   4
#define AWGHSB_CAL_CONNECTION_MODE_COUNT            5



#ifdef __cplusplus // Required for compatibility with CVI

extern	BOOL      AwgHsbUseOldDacCodes(UINT slot);
extern  void      AwgHsbLoadSwitchCount(UINT slot);
#include <list> 
#include <vector>

const double            AWGHSB_RANGE_NO_CHANGE   =   99.99;
const double            AWGHSB_RANGE_NONE        =  -99.99;
const double            AWGHSB_RANGE_MAX         =   2.5;
const double            AWGHSB_RANGE_MIN         =   0.15625;

#define                 I_FS(gainCode)     ((1.2/10.0e3)*((27.0/12.0) + ((6.0/1024.0) * gainCode)) * 32)
#define                 AWGHSB_MAX_NUM_WAVES 100
typedef enum
{
    AWGHSB_CHAN_1=1,		 
    AWGHSB_CHAN_2,		 
    AWGHSB_CHAN_DUAL		 
} AWGHSB_CHAN;

#define AWGHSB_CHAN_ENUM_COUNT	 3

typedef enum
{
     AWGHSB_CLKSEL_EXT_SYS = 0,  // External System Clock (coax)
     AWGHSB_CLKSEL_EXT_DUT,      // External DUT Clock (direct to ADC sample clock)
     AWGHSB_CLKSEL_DDS,          // DDS Clock 
     AWGHSB_CLKSEL_SYNC_1,       // SyncBus Line 1 Clock
     AWGHSB_CLKSEL_SYNC_2,       // ... Line 2
     AWGHSB_CLKSEL_SYNC_3,       // ... Line 3
     AWGHSB_CLKSEL_SYNC_4,       // ... Line 4
     AWGHSB_CLKSEL_SYNC_5,       // ... Line 5
     AWGHSB_CLKSEL_SYNC_6,       // ... Line 6,
     AWGHSB_CLKSEL_SYNC_7,       // ... Line 7,
     AWGHSB_CLKSEL_SYNC_8,       // ... Line 8,
     AWGHSB_CLKSEL_NONE          // No Clock Selected
} AWGHSB_CLKSEL;


typedef enum 
{
 /*0*/    AWGHSB_CONN_NONE = 0,               // 00  
 /*1*/    AWGHSB_CONN_DUT_SE_P_A,             // 01  K1               K13
 /*2*/    AWGHSB_CONN_DUT_SE_N_A,             // 02  K3               K15
 /*3*/    AWGHSB_CONN_DUT_DIFF_A,             // 03  K1, K3           K13, K15
 /*4*/    AWGHSB_CONN_DUT_SE_P_B,             // 08  K7               K4
 /*5*/    AWGHSB_CONN_DUT_SE_N_B,             // 10  K9               K6
 /*6*/    AWGHSB_CONN_DUT_DIFF_B,             // 18  K7, K9           K4, K6
 /*7*/    AWGHSB_CONN_ABUS_SE_P,              // 40  
 /*8*/    AWGHSB_CONN_ABUS_SE_N,              // 80
 /*9*/    AWGHSB_CONN_ABUS_DIFF,              // C0
 /*10*/   AWGHSB_CONN_ABUS_SE_P_KELVIN,       // 40  
 /*11*/   AWGHSB_CONN_ABUS_SE_N_KELVIN,       // 80
 /*12*/   AWGHSB_CONN_ABUS_DIFF_KELVIN,       // C0
 /*13*/   AWGHSB_CONN_CAL_SE_P,               // 40  
 /*14*/   AWGHSB_CONN_CAL_SE_N,               // 80
 /*15*/   AWGHSB_CONN_CAL_DIFF,               // C0
 /*16*/   AWGHSB_CONN_COAX_SYS,               // 00
 /*17*/   AWGHSB_CONN_COAX_USER,              // 00
 /*18*/   AWGHSB_CONN_COAX_CAL,               // 00
 /*19*/   AWGHSB_CONN_DUT_SE_P_A_ABUS_1,      // 01 loop-thru, no connect to ADC 
 /*20*/   AWGHSB_CONN_DUT_SE_N_A_ABUS_3,      // 02
 /*21*/   AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3,    // 03
 /*22*/   AWGHSB_CONN_DUT_SE_P_B_ABUS_1,      // 08
 /*23*/   AWGHSB_CONN_DUT_SE_N_B_ABUS_3,      // 10
 /*24*/   AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3,    // 18
 /*25*/   AWGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN,      // 41 loop-thru, no connect to ADC 
 /*26*/   AWGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN,      // 82
 /*27*/   AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN,    // C3
 /*28*/   AWGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN,      // 48
 /*29*/   AWGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN,      // 90
 /*30*/   AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN,    // D8
 /*31*/   AWGHSB_CONN_MAX
} AWGHSB_CONN_TYPE;

typedef enum
{
    AWGHSB_SYNC_START,
    AWGHSB_SYNC_STOP,
    AWGHSB_SYNC_SINGLESTEP,
    AWGHSB_SYNC_NEXT,
    AWGHSB_SYNC_TRIGGER
} AWGHSB_SYNC_CONNECT;

typedef enum
{
    AWGHSB_START_MUX,
    AWGHSB_STOP_MUX,
    AWGHSB_TRIG_MUX
} AWGHSB_TRIGGER_MUX;

typedef enum
{
    AWGHSB_OFFSET_NONE = 0,
    AWGHSB_OFFSET_DUT_A,
    AWGHSB_OFFSET_DUT_B,
    AWGHSB_OFFSET_DAC,
    AWGHSB_OFFSET_ABUS1,
    AWGHSB_OFFSET_GND
} AWGHSB_OFFSET_TYPE;


typedef enum
{
    AWGHSB_OFFSET_REF_NONE = 0,
    AWGHSB_OFFSET_REF_DUT_A,
    AWGHSB_OFFSET_REF_DUT_B,
    AWGHSB_OFFSET_REF_INT_DAC,
    AWGHSB_OFFSET_REF_GND,
    AWGHSB_OFFSET_REF_ABUS_1,
    AWGHSB_OFFSET_REF_MAX
} AWGHSB_OFFSET_REF;


typedef enum
{
    AWGHSB_FILTER_NONE = 0,     // disconnected
    AWGHSB_FILTER_100MHZ,
    AWGHSB_FILTER_70MHZ,
    AWGHSB_FILTER_50MHZ,
    AWGHSB_FILTER_10MHZ,
    AWGHSB_FILTER_BYPASS,
    AWGHSB_FILTER_NO_CHANGE     // bypass state change
} AWGHSB_FILTER;

typedef enum
{
    AWGHSB_ATTEN_IN = 0,
    AWGHSB_ATTEN_OUT,
    AWGHSB_ATTEN_USER,
    AWGHSB_ATTEN_SYS
} AWGHSB_ATTENUATOR_TYPE;

typedef enum
{
    AWGHSB_ATTEN_OPEN = 0,
    AWGHSB_ATTEN_0DB,
    AWGHSB_ATTEN_3DB,
    AWGHSB_ATTEN_6DB,
    AWGHSB_ATTEN_9DB
} AWGHSB_ATTENUATION_TYPE;

typedef enum
{
    AWGHSB_COMPDAC_P = 0,
    AWGHSB_COMPDAC_N
} AWGHSB_COMPDAC_TYPE;

typedef enum 
{
    AWGHSB_DAC_CMD = 0X0,
    AWGHSB_DAC_CTRL1,
    AWGHSB_DAC_CTRL2,
    AWGHSB_DAC_SYNC1,
    AWGHSB_DAC_SYNC2,
    AWGHSB_DAC_SYNC3,
    AWGHSB_DAC_SYNC4,
    AWGHSB_DAC_SYNC5,
    AWGHSB_DAC_PLL1,
    AWGHSB_DAC_PLL2,
    AWGHSB_DAC_MISC1,
    AWGHSB_DAC_IDAC1,
    AWGHSB_DAC_IDAC2,
    AWGHSB_DAC_ADAC1_1,
    AWGHSB_DAC_ADAC1_2,
    AWGHSB_DAC_QDAC1,
    AWGHSB_DAC_QDAC2,
    AWGHSB_DAC_ADAC2_1,
    AWGHSB_DAC_ADAC2_2,
    AWGHSB_DAC_IRQ = 0x19
} AWGHSB_DAC_REG;

// Valid Trigger Sources
typedef enum 
{		 
    AWGHSB_TRIGGER_CPU=0,		 // trigger on CPU
    AWGHSB_TRIGGER_SYNC,		 // 
    AWGHSB_TRIGGER_DIV,
    AWGHSB_TRIGGER_LAST_ENUM
} AWGHSB_TRIGGER;

typedef enum
{
    AWGHSB_IDLE=0,
    AWGHSB_INIT,
    AWGHSB_LOAD,
    AWGHSB_FETCH,
    AWGHSB_WAIT,
    AWGHSB_ARM,
    AWGHSB_RUN,
    AWGHSB_STATE_ERROR
}AWGHSB_STATE;
typedef enum
{
    AWGHSB_DUT_POS_RELAY,
    AWGHSB_DUT_NEG_RELAY,
    AWGHSB_DUT_P_A_RELAY,
    AWGHSB_DUT_P_B_RELAY,
    AWGHSB_DUT_N_A_RELAY,
    AWGHSB_DUT_N_B_RELAY,
    AWGHSB_ABUS1_P_RELAY,
    AWGHSB_ABUS2_RELAY,
    AWGHSB_ABUS3_N_RELAY,
    AWGHSB_ABUS4_RELAY,
    AWGHSB_SYS_COAX_RELAY,
    AWGHSB_USER_COAX_RELAY,
    AWGHSB_CAL_COAX_RELAY,
    AWGHSB_OUTPUT_RELAY,
    AWGHSB_REF_A_RELAY,
    AWGHSB_REF_B_RELAY,
    AWGHSB_OFFSET_DAC_RELAY,
    AWGHSB_OFFSET_GROUND_RELAY,
    AWGHSB_GDT_RELAY_MAX
} AWGHSB_GDT_RELAY;


typedef enum
{	
    AWGHSB_RELAY_OPEN = 0,
    AWGHSB_RELAY_CLOSE
} AWGHSB_RELAY_STATE;

typedef enum {AWGHSB_DIV_DDS, AWGHSB_FREQ_DDS} AWGHSB_DDS;
typedef enum {AWGHSB_INT_10MHZ, AWGHSB_EXT_10MHZ} AWGHSB_10MHZ_CLK;

typedef enum
{
    AWGHSB_LIST_START_END_OOP,		 //start NEXT waveform at CURRENT waveform end, out of phase
    AWGHSB_LIST_START_IMM_OOP,		 //start NEXT waveform immediately, out of phase
    AWGHSB_LIST_START_END_IP,		 //start NEXT waveform at CURRENT waveform end, in phase
    AWGHSB_LIST_START_IMM_IP,		 //start NEXT waveform immediately, in phase
    AWGHSB_LIST_STOP_END,		 		 //stop CURRENT waveform at end of memory
    AWGHSB_LIST_STOP_IMMEDIATE,		 //stop CURRENT waveform immediately
    AWGHSB_LIST_LAST_ENUM
} AWGHSB_LIST;

typedef enum
{
    AWGHSB_SBUS_MSTR_WF_CMPLT=0,
    AWGHSB_SBUS_MSTR_MRKR_BIT,
    AWGHSB_SBUS_MSTR_LAST_ENUM
} AWGHSB_SBUS_MSTR;

typedef enum 
{
    AWGHSB_CAL_POINT_0,  // Note that the code is dependent upon the AWGHSB_CAL_POINT_TYPE enum value being identical to the array index.
    AWGHSB_CAL_POINT_1,  // Do not add enums before or between AWGHSB_CAL_POINT_0 and AWGHSB_CAL_POINT_1
    AWGHSB_CAL_POINT_LAST
} AWGHSB_CAL_POINT_TYPE;

// constants
#define AWGHSB_MAX_CLOCK_FREQUENCY		 250E+006
#define	AWGHSB_DEFAULT_CLOCK_FREQ		 75E+006
#define AWGHSB_MIN_CLOCK_FREQUENCY		 75E+006
#define AWGHSB_MIN_CLOCK_FREQUENCY_W_INTP	 75E+006/4
#define AWGHSB_MIN_CLOCK_FREQ_W_PCD              AWGHSB_MIN_CLOCK_FREQUENCY/65536
#define AWGHSB_MEM_SIZE		 		 1<<24	     // 16M
#define AWGHSB_SEQ_MEM_SIZE		 	 1<<11	     // 2K
#define AWGHSB_WAVE_NAME_LENGTH		 	 64
#define AWGHSB_SEQUENCE_NAME_LENGTH	 	 128
#define AWGHSB_MAX_DMA   	         	 2048
#define AWGHSB_WAVE_DMA_LEN                      1<<20
#define AWGHSB_MAX_TIMEOUT		 	 10.0        // arbitrarilly 10 seconds


struct AWGHSB_WAVEFORM_TYPE
{
    char    name[AWGHSB_WAVE_NAME_LENGTH]; //awg,seq
    char    asPattern[AWGHSB_WAVE_NAME_LENGTH]; //seq
    ULONG   exAddress; //awg,seq
    ULONG   inAddress; //seq
    ULONG   numPoints; //awg,seq
    BOOL    addressReset; //seq
    USHORT  repeat; //seq
    ULONG   stopOffset;//seq
    USHORT  loopCount;  //awg,seq
    USHORT  loopBackDma; //seq
    BOOL    endTriggered; //seq
    BOOL    stopImmediate; //seq
    BOOL    seqJump; //seq
    BOOL    frameFlag; //seq
    BOOL    stopFlag; //seq
    USHORT  setFlags; //seq
    USHORT  resetFlags; //seq
    BOOL    markerEnabled; //seq
    BOOL    markerSingleShot; //seq
    UINT    markerAddress; //seq
    UINT    jumpAddress; //seq
    BOOL    syncSlave; //seq
    BOOL    syncEnabled; //seq
    BOOL    syncLine; //seq
    UINT    swIntpRatio;//awg,seq 
    UINT    hwIntpRatio; //awg,seq
    double  dacRate; //awg,seq
    BOOL    complex; //awg,seq
    double  scaleVal; //awg,seg
    AWGHSB_WAVEFORM_TYPE()
    {
        name[0]          ='\0';
        asPattern[0]     ='\0';
        exAddress        = 0;
        inAddress        = 0;
        numPoints        = 0;
        addressReset     = TRUE;
        repeat           = 0; // play the waveform indefinately
        stopOffset       = 0; //should be equal to numPoints for single waveform
        loopCount        = 1;
        loopBackDma      = 0;
        endTriggered     = FALSE;
        stopImmediate    = FALSE;
        seqJump          = FALSE;
        frameFlag        = FALSE;
        stopFlag         = FALSE;
        setFlags         = 0;
        resetFlags       = 0;
        markerEnabled    = FALSE;
        markerSingleShot = FALSE;
        markerAddress    = 0;
        jumpAddress      = 0;   
        syncSlave        = FALSE;
        syncEnabled      = FALSE;
        syncLine         = 0;
        swIntpRatio      = 0;
        hwIntpRatio      = 0;
        dacRate          = 0;
        complex          = FALSE;
        scaleVal         = 1.0;
    };
};

typedef std::list<AWGHSB_WAVEFORM_TYPE> AwgHsbWaveformList;

struct AWGHSB_SEQUENCE_TYPE
{
    char                   name[AWGHSB_SEQUENCE_NAME_LENGTH];
    UINT                   address;
    AwgHsbWaveformList     waveletList;
    BOOL                   isOpen;
};

typedef std::list<AWGHSB_SEQUENCE_TYPE> AwgHsbSequenceList;

class AwgHsbState
{
public:
    AwgHsbState();

    double	    clockFreq;
    BOOL            extendedModeFlag;
    BOOL            sampleRateModeFlag;
    AWGHSB_CLKSEL   clockSelect;
    STEPREG	    vcoDivider;
    STEPREG	    clkDivider;
    UINT	    boardRev;
    BOOL	    syncBusLinesInUse[SYNCBUS_LINE_8+1];
};

struct AwgHsbDma
{
    char      name[AWGHSB_WAVE_NAME_LENGTH];
    int       address;
    AwgHsbDma *next;
    AwgHsbDma()
    {
        *name      = '\0';
         address   = -1;
         next      = NULL;
    }
};
class AwgHsbChannelState
{
public:
    AwgHsbChannelState();

    double		    range;
    AWGHSB_FILTER	    filter;
    AWGHSB_TRIGGER	    trigger[AWGHSB_TRIG_MUX+1]; //3 - START, STOP and SINGLESTEP
    AWGHSB_CONN_TYPE	    connection; 
    AWGHSB_OFFSET_TYPE	    reference;
    SYNCBUS_LINE            syncCon[AWGHSB_SYNC_TRIGGER+1]; //3 - START, STOP and SINGLESTEP
    BOOL		    markerEnabled;
    float		    offset;
    double                  sampleRate;
    BOOL                    sampleRateModeFlag;
    double                  clockFreq;
    double                  loFrequency;
    AWGHSB_RELAY_STATE      gdtRelays[AWGHSB_GDT_RELAY_MAX]; //These relays do not reflect the real hardware relays, some cases, each relay here
                                                            //represents the state of more than one real hardware relays.
    AWGHSB_CLKSEL           sampleClock;
    BOOL                    clockMode;
    BOOL                    extendedModeFlag;
    BOOL                    DUCFlag;
    UINT                    interpolationRatio;
    UINT                    divVal;
    BOOL		    master;
    AWGHSB_STATE	    state;
    UINT		    gain;
    float		    patternGain;
    USHORT		    loopCount;
    BOOL		    sysCoaxConnected;
    BOOL		    usrCoaxConnected;
    BOOL		    calCoaxConnected;
    BOOL                    invertQ;
    AWGHSB_ATTENUATION_TYPE atten[4];
    float                   offsetDac;
    UINT                    offsetDacBits;
    float                   compDac[2];
    UINT                    compDacBits[2];
    SYNCBUS_LINE            markerLine;
    BOOL                    holdLastValFlag;
    BOOL                    seqDualStart;
    USHORT                  seqFlag;
    double                  staticDc;
    double                  dcOnStopVal;
    double                  sineFreq;
    double                  sinePhase;
    char                    clearMarkerName[AWGHSB_WAVE_NAME_LENGTH];
    int                     selectedWaveform;  
    UINT                    selectedNumPoints;
    UINT                    waveformOffset;
    UINT                    selectedClearMarker;  
    char                    jumpPatternName[AWGHSB_WAVE_NAME_LENGTH];
    UINT                    selectedJumpPattern;  
    int                     pinNumber; // Envision resource number;
};

struct AwgHsbHardwareStatus
{
    int                         m_key;
    // Hardware Status data goes here.
    struct AwgHsbChannelState	channelStatus[AWGHSB_PINS];
    struct AwgHsbState		awgHsbStatus;

};

class INVENTORY_API StiAwgHsbShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    StiAwgHsbShadow ();
    StiAwgHsbShadow (const StiAwgHsbShadow&);
    StiAwgHsbShadow& operator = (const StiAwgHsbShadow&);
    virtual ~StiAwgHsbShadow ();
    // Hardware status structure accessors go here.

	// "SET" shadow functions
    void SetClockFreq		     (double freq);
    void SetExtendedModeFlag	     (BOOL flag);
    void SetSeqStartModeFlag	     (UINT pin, BOOL flag);
    void SetSeqFlag	             (UINT pin, USHORT flag);
    void SetSampleRate		     (UINT pin, double sampleRate);
    void SetSampleRateModeFlag	     (BOOL flag);
    void SetLoFrequency		     (UINT pin, double loFreq);
    void SetStaticDc     	     (UINT pin, double val);
    void SetDcOnStop     	     (UINT pin, double val);
    void SetHoldLastValFlag          (UINT pin, BOOL flag);
    void SetDUCFlag                  (UINT pin, BOOL flag);
    void SetInvertQ                  (UINT pin, BOOL flag);
    void SetMarkerLine               (UINT pin, SYNCBUS_LINE line);
    void SetInterpolationRatio       (UINT pin, UINT value);
    void SetDivVal		     (UINT pin, UINT divVal);
    void SetSelectedClock	     (AWGHSB_CLKSEL clkSel);
    void SetRange		     (UINT pin, double range);
    void SetConnection		     (UINT pin, AWGHSB_CONN_TYPE connection);
    void SetUserCoax		     (UINT pin, BOOL userCoax);
    void SetSystemCoax		     (UINT pin, BOOL sysCoax);
    void SetCalCoax		     (UINT pin, BOOL calCoax);
    void SetFilter		     (UINT pin, AWGHSB_FILTER filter);
    void SetMarkerState	             (UINT pin, BOOL enabled);
    void SetTrigger		     (UINT pin, AWGHSB_TRIGGER_MUX trigMux, AWGHSB_TRIGGER trigger);
    void SetReference	             (UINT pin, AWGHSB_OFFSET_TYPE reference);
    void SetVcoDivider	             (STEPREG value);
    void SetClkDivider	             (STEPREG value);
    void SetBoardRev	             (UINT rev);
    void SetPatternGain		     (UINT pin, float gain);
    void SetGain		     (UINT pin, UINT gain);
    void SetOffset		     (UINT pin, float offset);
    void SetWaveformOffset	     (UINT pin, UINT offset);
    void SetSelectedNumPoints	     (UINT pin, UINT pointCount);
    void SetSyncLineInUse	     (SYNCBUS_LINE thisLine, BOOL inUse); 
    void SetState        	     (UINT pin, AWGHSB_STATE state);
    void SetLoopCount	             (UINT pin, USHORT loopCount);
    void SetSyncbusMasterState       (UINT pin, BOOL state);
    void SetAttenuation              (UINT pin, AWGHSB_ATTENUATOR_TYPE attenuator ,AWGHSB_ATTENUATION_TYPE attenuation);
    void SetSelectedWaveform         (UINT pin, int idx);
    void SetSelectedClearMarker      (UINT pin, UINT idx);
    void SetClearMarkerName          (UINT pin, const char *name);
    void SetSelectedJumpPattern      (UINT pin, UINT idx); 
    void SetOffsetDac                (UINT pin, float value);
    void SetOffsetDacBits            (UINT pin, UINT bits);
    void SetCompDac                  (UINT pin, AWGHSB_COMPDAC_TYPE, float value);
    void SetCompDacBits              (UINT pin, AWGHSB_COMPDAC_TYPE, UINT bits);
    void SetSyncCon                  (UINT pin, AWGHSB_SYNC_CONNECT syncConnection, SYNCBUS_LINE syncLine);
    void SetPinNumber                (UINT pin, int pinNumber);
    void SetClockMode                (UINT pin, BOOL mode);
    void SetSineFreq		     (UINT pin, double freq);
    void SetSinePhase		     (UINT pin, double phase);
    void SetAllGdtOutputRelays       (UINT pin, AWGHSB_RELAY_STATE state);
    void SetGdtRelay                 (UINT pin, AWGHSB_GDT_RELAY relay, AWGHSB_RELAY_STATE state);
    // "GET" shadow functions
    
    AWGHSB_RELAY_STATE               GetGdtRelay            (UINT pin, AWGHSB_GDT_RELAY relay);
    BOOL                             GetClockMode           (UINT pin);
    double		             GetRange               (UINT pin);
    AWGHSB_CONN_TYPE	             GetConnection          (UINT pin);
    BOOL         	             GetUserCoax            (UINT pin);
    BOOL         	             GetSystemCoax          (UINT pin);
    BOOL         	             GetCalCoax             (UINT pin);
    AWGHSB_FILTER	             GetFilter              (UINT pin);
    double		             GetClockFreq           (void);
    BOOL 		             GetExtendedModeFlag    (void);
    BOOL                             GetSeqStartModeFlag    (UINT pin);
    BOOL 		             GetSampleRateModeFlag  (void);
    double                           GetSampleRate	    (UINT pin);
    double                           GetLoFrequency	    (UINT pin);
    BOOL                             GetHoldLastValFlag     (UINT pin);
    BOOL                             GetDUCFlag             (UINT pin);
    UINT                             GetInterpolationRatio  (UINT pin);
    UINT                             GetDivVal	            (UINT pin);
    AWGHSB_CLKSEL	      	     GetSelectedClock       (void);
    SYNCBUS_LINE                     GetSyncCon             (UINT pin, AWGHSB_SYNC_CONNECT syncConnection);
    BOOL			     GetMarkerState         (UINT pin);
    SYNCBUS_LINE                     GetMarkerLine          (UINT pin);
    AWGHSB_TRIGGER		     GetTrigger             (UINT pin, AWGHSB_TRIGGER_MUX trigMux);
    AWGHSB_OFFSET_TYPE	             GetReference           (UINT pin);
    STEPREG			     GetVcoDivider          (void);
    STEPREG			     GetClkDivider          (void);
    UINT			     GetBoardRev            (void);
    UINT			     GetGain                (UINT pin);
    float			     GetPatternGain         (UINT pin);
    float			     GetOffset              (UINT pin);
    UINT 			     GetWaveformOffset      (UINT pin);
    UINT			     GetSelectedNumPoints   (UINT pin);
    int 			     GetSelectedWaveform    (UINT pin);
    BOOL			     IsSyncBusLineInUse     (SYNCBUS_LINE thisLine);
    AWGHSB_STATE		     GetState               (UINT pin);
    USHORT			     GetLoopCount           (UINT pin);
    BOOL			     GetSyncbusMasterState  (UINT pin);
    AWGHSB_ATTENUATION_TYPE          GetAttenuation         (UINT pin, AWGHSB_ATTENUATOR_TYPE attenuator);
    int                              GetAttenuationVal      (UINT pin, AWGHSB_ATTENUATOR_TYPE attenuator);
    float                            GetOffsetDac           (UINT pin);
    UINT                             GetOffsetDacBits       (UINT pin);
    float                            GetCompDac             (UINT pin, AWGHSB_COMPDAC_TYPE);
    UINT                             GetCompDacBits         (UINT pin, AWGHSB_COMPDAC_TYPE);
    int                              GetPinNumber           (UINT pin);
    double                           GetSineFreq	    (UINT pin);
    double                           GetSinePhase	    (UINT pin);
    
    void                             SetupHardwareStatus    (char* ptr, BOOL initialize);
    BOOL                             HardwareStatusValid    (void);
    AwgHsbHardwareStatus*            GetHs                  (void);
    const   AwgHsbChannelState&      GetChannel             (UINT pin) const;
    AwgHsbChannelState*              GetChannelPtr          (UINT pin);
    const   AwgHsbChannelState&      GetChannelState        (UINT pin);
    AwgHsbChannelState*              GetChannelStatePtr     (UINT pin);
    void                             SetTestState           (UINT pin, AwgHsbChannelState* testState);
private:
    AwgHsbHardwareStatus*            m_hs;        // Shared memory.
    AwgHsbChannelState*              m_testState;
    UINT                             testPin;
    AwgHsbHardwareStatus             m_altHs;
};

class INVENTORY_API StiAwgHsbCalibration : public CObject
{
public:										


	// arrays that map cal factor array indices to enum descriptor strings
	const char *m_calChannelEnumDescriptors[AWGHSB_CAL_CHANNEL_COUNT];
	const char *m_calFilterEnumDescriptors[AWGHSB_CAL_FILTER_FREQUENCY_COUNT];
	const char *m_calAttenuatorEnumDescriptors[AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT];
	const char *m_calConnectionModeEnumDescriptors[AWGHSB_CAL_CONNECTION_MODE_COUNT];

    //-------------------- 'get' or 'set' functions--------------

	//DAC code gets
	void GetGainAndCompDacCodes(int chanEnum, int filterEnum, int inAttenuatorTypeEnum, int outAttenuatorTypeEnum, int connEnum, 
												  STEPREG *gainDacCode, STEPREG *compDacCodeP, STEPREG *compDacCodeN, float voltage,
												  int slot );
	STEPREG GetOffsetDacCode(int chanEnum, int outAttenuatorTypeEnum, int connEnum, float voltage);

	void GetCompDacCodesForDc(int chanEnum, int outAttenuatorTypeEnum, int connEnum, 
												STEPREG *compDacCodeP, STEPREG *compDacCodeN, float voltage);
	//cal factor gets and sets
	float	GetCalFactorFullScaleVoltage (int chanEnum, int filterEnum, int inAttenuatorTypeEnum, 
                 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum) 
	             const {return m_calFactorFullScaleVoltage
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetFilterCalFactorArrayIndex(filterEnum)]
					 [GetAttenuatorCalFactorArrayIndex(inAttenuatorTypeEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum];
				 }
	STEPREG	GetCalFactorSymmetryCompDacCode (int chanEnum, int filterEnum, int inAttenuatorTypeEnum, 
                 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum) 
	             const {return m_calFactorSymmetryCompDacCode
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetFilterCalFactorArrayIndex(filterEnum)]
					 [GetAttenuatorCalFactorArrayIndex(inAttenuatorTypeEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum];
				 }
	float	GetCalFactorOffsetVoltage (int chanEnum, 
                 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum) 
	             const {return m_calFactorOffsetVoltage
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum];
				 }
	float	GetCalFactorDcVoltage (int chanEnum, 
                 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum) 
	             const {return m_calFactorDcVoltage
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum];
				 }
	int	GetCalFactorFullScaleGainDacCode (int calPointTypeEnum, int slot) const 
				 {
					 //	SPR 170573 - use old dac value for old board else new dac value
					if ( AwgHsbUseOldDacCodes( slot ) && (calPointTypeEnum == AWGHSB_CAL_POINT_1) ) 
						return 0x3AD;
					return m_calFactorFullScaleGainDacCode[calPointTypeEnum];
				 }
	int	GetCalFactorSymmetryGainDacCode (int calPointTypeEnum, int slot) const 
				 {
					 //	SPR 170573 - use old dac value for old board else new dac value
					if ( AwgHsbUseOldDacCodes( slot ) && (calPointTypeEnum == AWGHSB_CAL_POINT_1) ) 
						return 0x3AD;
				 	return m_calFactorSymmetryGainDacCode[calPointTypeEnum];
				 }
	int	GetCalFactorOffsetOffsetDacCode (int calPointTypeEnum) 
	             const {return m_calFactorOffsetOffsetDacCode[calPointTypeEnum];
				 }
	int	GetCalFactorDcCompDacCode (int calPointTypeEnum) 
	             const {return m_calFactorDcCompDacCode[calPointTypeEnum];
				 }

	void	SetCalFactorFullScaleVoltage (int chanEnum, int filterEnum, int inAttenuatorTypeEnum, 
				 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum, float value) 
				 {m_calFactorFullScaleVoltage
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetFilterCalFactorArrayIndex(filterEnum)]
					 [GetAttenuatorCalFactorArrayIndex(inAttenuatorTypeEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum] = value;
				 }
	void	SetCalFactorSymmetryCompDacCode (int chanEnum, int filterEnum, int inAttenuatorTypeEnum, 
				 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum, STEPREG value) 
				 {m_calFactorSymmetryCompDacCode
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetFilterCalFactorArrayIndex(filterEnum)]
					 [GetAttenuatorCalFactorArrayIndex(inAttenuatorTypeEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum] = value;
				 }
	void	SetCalFactorOffsetVoltage (int chanEnum, 
				 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum, float value) 
				 {m_calFactorOffsetVoltage
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum] = value;
				 }
	void	SetCalFactorDcVoltage (int chanEnum, 
				 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum, float value) 
				 {m_calFactorDcVoltage
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum] = value;
				 }

	//comp DAC gain get and set
	float	GetCompDacGain (int chanEnum, 
                 int outAttenuatorTypeEnum, int connEnum) 
	             const {return m_compDacGain
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)];
                 }
	void	SetCompDacGain (int chanEnum, int outAttenuatorTypeEnum, int connEnum, float value) 
				 {m_compDacGain
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)] = value;
                 }
//temporary cal factor gets and sets
	float	GetTemporaryCalFactorFullScaleVoltage (int chanEnum, int filterEnum, int inAttenuatorTypeEnum, 
				 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum) 
				 const {return m_tempCalFactorFullScaleVoltage
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetFilterCalFactorArrayIndex(filterEnum)]
					 [GetAttenuatorCalFactorArrayIndex(inAttenuatorTypeEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum];
				 }
	STEPREG	GetTemporaryCalFactorSymmetryCompDacCode (int chanEnum, int filterEnum, int inAttenuatorTypeEnum, 
				 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum) 
				 const {return m_tempCalFactorSymmetryCompDacCode
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetFilterCalFactorArrayIndex(filterEnum)]
					 [GetAttenuatorCalFactorArrayIndex(inAttenuatorTypeEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum];
				 }
	float	GetTemporaryCalFactorOffsetVoltage (int chanEnum, 
				 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum) 
				 const {return m_tempCalFactorOffsetVoltage
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum];
				 }
	float	GetTemporaryCalFactorDcVoltage (int chanEnum, 
				 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum) 
				 const {return m_tempCalFactorDcVoltage
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum];
				 }
	void	SetTemporaryCalFactorFullScaleVoltage (int chanEnum, int filterEnum, int inAttenuatorTypeEnum, 
				 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum, float value) 
				 {m_tempCalFactorFullScaleVoltage
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetFilterCalFactorArrayIndex(filterEnum)]
					 [GetAttenuatorCalFactorArrayIndex(inAttenuatorTypeEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum] = value;
				 }
	void	SetTemporaryCalFactorSymmetryCompDacCode (int chanEnum, int filterEnum, int inAttenuatorTypeEnum, 
				 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum, STEPREG value) 
				 {m_tempCalFactorSymmetryCompDacCode
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetFilterCalFactorArrayIndex(filterEnum)]
					 [GetAttenuatorCalFactorArrayIndex(inAttenuatorTypeEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum] = value;
				 }
	void	SetTemporaryCalFactorOffsetVoltage (int chanEnum, 
				 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum, float value) 
				 {m_tempCalFactorOffsetVoltage
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum] = value;
				 }
	void	SetTemporaryCalFactorDcVoltage (int chanEnum, 
				 int outAttenuatorTypeEnum, int connEnum, int calPointTypeEnum, float value) 
				 {m_tempCalFactorDcVoltage
					 [GetChannelCalFactorArrayIndex(chanEnum)]
					 [GetAttenuatorCalFactorArrayIndex(outAttenuatorTypeEnum)]
					 [GetConnectionCalFactorArrayIndex(connEnum)]
					 [calPointTypeEnum] = value;
				 }

	//cal enum gets
	int	GetCalChannelEnum (int ChannelCalFactorArrayIndex) 
	             const {return m_calChannelEnums[ChannelCalFactorArrayIndex];
				 }
	int	GetCalFilterEnum (int FilterCalFactorArrayIndex) 
	             const {return m_calFilterEnums[FilterCalFactorArrayIndex];
				 }
	int	GetCalAttenuatorEnum (int AttenuatorCalFactorArrayIndex) 
	             const {return m_calAttenuatorEnums[AttenuatorCalFactorArrayIndex];
				 }
	int	GetCalConnectionModeEnum (int ConnectionCalFactorArrayIndex) 
	             const {return m_calConnectionModeEnums[ConnectionCalFactorArrayIndex];
				 }

	//Set cal filter arrays for board type
	void	SetCalFilterArraysForBoardType (bool boardIsSwg);  // 2/18/08 Chuck Brooks SPR 118851 add support for SWG
	
	// Constructors/destructor
    StiAwgHsbCalibration ();
    StiAwgHsbCalibration (const StiAwgHsbCalibration&);
    StiAwgHsbCalibration& operator = (const StiAwgHsbCalibration&);
    virtual ~StiAwgHsbCalibration ();

	// Serialization support items
    void Serialize(CArchive& ar);
    void SerializeTextOut(CStdioFile& outFile);
    int SerializeTextIn(CStdioFile& inFile);
    void WriteTempCalFactorTxtFile(CStdioFile& outFile);

	// Update cal factors from temporary cal factor arrays
	void updateCalFactorsFromTemporaryCalFactorArrays(void);

	// Coax output Gets & Sets
	bool GetCoaxOutputIsTerminated(int chanEnum, int connEnum)
		const {return m_coaxOutputIsTerminated[GetChannelCalFactorArrayIndex(chanEnum)][GetConnectionCalFactorArrayIndex(connEnum)];
		}
	void SetCoaxOutputIsTerminated(int chanEnum, int connEnum, bool state){
			m_coaxOutputIsTerminated[GetChannelCalFactorArrayIndex(chanEnum)][GetConnectionCalFactorArrayIndex(connEnum)] = state;
		}
	float GetCoaxOutputLoadResistance(int chanEnum, int connEnum)
		const {return m_coaxOutputLoadResistance[GetChannelCalFactorArrayIndex(chanEnum)][GetConnectionCalFactorArrayIndex(connEnum)];
		}
	void SetCoaxOutputLoadResistance(int chanEnum, int connEnum, float resistance){
			m_coaxOutputLoadResistance[GetChannelCalFactorArrayIndex(chanEnum)][GetConnectionCalFactorArrayIndex(connEnum)] = resistance;
		}

    // Sets a flag to know if the RF generator has a 1V I/Q limit
    void SetRFGenIQLimit1V(bool rfgenIQLimit1V) {m_RFGenIQLimit1V = rfgenIQLimit1V;}
    bool IsRFGenIQLimit1V() {return m_RFGenIQLimit1V;}
    
    void SetRFGenIQOutputAtten(bool rfgenIQOutputAtten){m_RFGenIQOutputAtten = rfgenIQOutputAtten;}
    
private:

	// Coax output termination state array
	bool m_coaxOutputIsTerminated[AWGHSB_CAL_CHANNEL_COUNT][AWGHSB_CAL_CONNECTION_MODE_COUNT];
	// Coax output load resistance array
	float m_coaxOutputLoadResistance[AWGHSB_CAL_CHANNEL_COUNT][AWGHSB_CAL_CONNECTION_MODE_COUNT];

	float Interpolate(float inval, float inCoef0, float inCoef1, float outCoef0, float outCoef1);

	// Functions that map all enum values to cal factor array indices
	int GetChannelCalFactorArrayIndex(int chanEnum) const;
	int GetFilterCalFactorArrayIndex(int filterEnum) const;
	int GetAttenuatorCalFactorArrayIndex(int attenuatorTypeEnum) const;
	int GetConnectionCalFactorArrayIndex(int connEnum) const;
	void InitializeCalArrays(void);

	// Function that maps all connection enum values to the connection enums of calibration
	int GetCalConnectionEnum(int connEnum) const;

	// cal factor arrays
	float m_calFactorCompDacGain[AWGHSB_CAL_CHANNEL_COUNT][AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT][AWGHSB_CAL_CONNECTION_MODE_COUNT];
	float m_calFactorFullScaleVoltage[AWGHSB_CAL_CHANNEL_COUNT][AWGHSB_CAL_FILTER_FREQUENCY_COUNT]
		[AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT][AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT]
		[AWGHSB_CAL_CONNECTION_MODE_COUNT][AWGHSB_CAL_POINT_LAST];
    STEPREG m_calFactorSymmetryCompDacCode[AWGHSB_CAL_CHANNEL_COUNT][AWGHSB_CAL_FILTER_FREQUENCY_COUNT]
		[AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT][AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT]
		[AWGHSB_CAL_CONNECTION_MODE_COUNT][AWGHSB_CAL_POINT_LAST];
    float m_calFactorOffsetVoltage[AWGHSB_CAL_CHANNEL_COUNT]
		[AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT]
		[AWGHSB_CAL_CONNECTION_MODE_COUNT][AWGHSB_CAL_POINT_LAST];
    float m_calFactorDcVoltage[AWGHSB_CAL_CHANNEL_COUNT]
		[AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT]
		[AWGHSB_CAL_CONNECTION_MODE_COUNT][AWGHSB_CAL_POINT_LAST];
	int m_calFactorFullScaleGainDacCode[AWGHSB_CAL_POINT_LAST];
	int m_calFactorSymmetryGainDacCode[AWGHSB_CAL_POINT_LAST];
	int m_calFactorOffsetOffsetDacCode[AWGHSB_CAL_POINT_LAST];
	int m_calFactorDcCompDacCode[AWGHSB_CAL_POINT_LAST];

	// comp DAC gain array
    float m_compDacGain[AWGHSB_CAL_CHANNEL_COUNT][AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT][AWGHSB_CAL_CONNECTION_MODE_COUNT];

	// temporary cal factor arrays
	float m_tempCalFactorFullScaleVoltage[AWGHSB_CAL_CHANNEL_COUNT][AWGHSB_CAL_FILTER_FREQUENCY_COUNT]
		[AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT][AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT]
		[AWGHSB_CAL_CONNECTION_MODE_COUNT][AWGHSB_CAL_POINT_LAST];
    STEPREG m_tempCalFactorSymmetryCompDacCode[AWGHSB_CAL_CHANNEL_COUNT][AWGHSB_CAL_FILTER_FREQUENCY_COUNT]
		[AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT][AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT]
		[AWGHSB_CAL_CONNECTION_MODE_COUNT][AWGHSB_CAL_POINT_LAST];
    float m_tempCalFactorOffsetVoltage[AWGHSB_CAL_CHANNEL_COUNT]
		[AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT]
		[AWGHSB_CAL_CONNECTION_MODE_COUNT][AWGHSB_CAL_POINT_LAST];
    float m_tempCalFactorDcVoltage[AWGHSB_CAL_CHANNEL_COUNT]
		[AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT]
		[AWGHSB_CAL_CONNECTION_MODE_COUNT][AWGHSB_CAL_POINT_LAST];

	// arrays that map cal factor array indices to enum values
	// Public accessors expose these arrays for use during characterization to set the state of the instrument 
	int m_calChannelEnums[AWGHSB_CAL_CHANNEL_COUNT];
	int m_calFilterEnums[AWGHSB_CAL_FILTER_FREQUENCY_COUNT];
	int m_calAttenuatorEnums[AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT];
	int m_calConnectionModeEnums[AWGHSB_CAL_CONNECTION_MODE_COUNT];
	bool m_RFGenIQLimit1V;
	bool m_RFGenIQOutputAtten;   //use more attenuation on the output of the SWG rather than the amplifier input to attenuate transients on the output JPK
};

class INVENTORY_API StiAwgHsbBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    const StiAwgHsbShadow& GetShadow   (void) const {return m_shadow;}
    StiAwgHsbShadow	  *GetShadowPtr(void) {return &m_shadow;}
    StiAwgHsbBoard (UINT slot);
    StiAwgHsbBoard (const StiAwgHsbBoard&);
    StiAwgHsbBoard& operator = (const StiAwgHsbBoard&);
    virtual ~StiAwgHsbBoard ();

	// Serialization support items
	void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);
    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    StiAwgHsbCalibration* GetCalibration (void) {return &m_calibration;}
    AwgHsbHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
    void ShadowPinNumber(UINT pin, int pinNumber) {m_shadow.SetPinNumber (pin + 1, pinNumber);}

	//Waveform reference by name support
    UINT AddWaveform(UINT pin, const char *wave, UINT numPoints, USHORT swIntpRatio=0, USHORT hwIntpRatio=0, double dacRate=0, BOOL complex = FALSE, double scaleVal = 1.0);//Add a Waveform to the list
    BOOL GetWaveform(UINT pin, const char *name, AWGHSB_WAVEFORM_TYPE &wave, int *idx = NULL);//Retrieve a waveform from the list, by name
    AWGHSB_WAVEFORM_TYPE *GetWaveform(UINT pin, const char *name);
    UINT GetWaveformCount(UINT pin);//Return number of waveforms in the list for this pin
    BOOL GetWaveform(UINT pin, UINT index, AWGHSB_WAVEFORM_TYPE &wave);//Retrieve a waveform based on its numeric position in the list
    BOOL DeleteWaveform (UINT pin, const char *wave);//Delete a waveform from the list for this pin
    void DeleteAllWaveforms (UINT pin);//Delete all waveforms from list for this pin
    AwgHsbWaveformList GetWaveformList(UINT pin);
    void ClearAllMarkers (UINT pin); 
    BOOL ClearMarker (UINT pin, const char *wave); 
    BOOL AddDmaToTable(UINT pin, const char *name,  int dmaAddr);
    AwgHsbDma **GetDmaTable(UINT pin);
    int GetDmaFromTable(UINT pin, const char *name);
    void DelAllDmasFromTable(UINT pin);
    BOOL  DefineSequence(UINT pin, const char *sequence);
    BOOL  AddWaveletToSequence(UINT pin, AWGHSB_WAVEFORM_TYPE &wavelet);
    AWGHSB_SEQUENCE_TYPE& EndDefineSequence(UINT pin);
    BOOL   GetSequence(UINT pin, const char *name, AWGHSB_SEQUENCE_TYPE &sequence);//Retrieve a sequence from the list, by name
    UINT GetSequenceCount(UINT pin);//Return number of sequences in the list for this pin
    BOOL GetSequence(UINT pin, UINT index, AWGHSB_SEQUENCE_TYPE &wave);//Retrieve a waveform based on its numeric position in the list

    BOOL DeleteSequence(UINT pin, const char* sequenceName); // Delete a sequence from the list for this pin
    void DeleteAllSequences (UINT pin);//Delete all sequences from list for this pin
    void DumpAllSequences (UINT pin);
    /*
    UINT GetSequenceCount(UINT pin);//Return number of sequences in the list for this pin
    BOOL GetSequence(UINT pin, UINT index, AWGHSB_SEQUENCE_TYPE &sequence);//Retrieve a sequence based on its numeric position in the list
    AwgHsbSequenceList GetSequenceList(UINT pin);
    */
    //channel parameters
    void	SetChanTimeout(UINT pin, double timeout);
    double	GetChanTimeout(UINT pin);

    //Register support
    void ResetRegisterShadow(void);
    BOOL IsRegisterIllegal    (UINT address);
    BOOL IsRegisterNoShadow   (UINT address);
    BOOL IsRegisterMustShadow (UINT address);
    BOOL GetTimeOutFlag       (UINT pin);
    void SetTimeOutFlag       (UINT pin, BOOL state);

    /// Tells if the connected RF generator has a 1V limiter at the I/Q inputs
    BOOL IsRFGenIQLimit1V     () const {return m_RFGenIQLimit1V;}
    
    /// Tells if the connected RF generator requires more attenuation on the swg output attenuator 
    /// to minimize transients and protect against tripping the 1V limiter circuit on the I/Q inputs
    BOOL IsRFGenIQOutputAtten () const {return m_RFGenIQOutputAtten;}

private:
    StiAwgHsbShadow	   m_shadow;
    StiAwgHsbCalibration   m_calibration;
    AwgHsbWaveformList	   m_waveformList[AWGHSB_PINS];
    AwgHsbSequenceList     m_sequenceList[AWGHSB_PINS];
    AwgHsbDma             *m_dmaTable[AWGHSB_PINS][AWGHSB_MAX_DMA];
    BOOL                   m_timeOutFlag[AWGHSB_PINS];
    double		   m_chanTimeout[AWGHSB_PINS];
    BOOL                   m_RFGenIQLimit1V;
    BOOL                   m_RFGenIQOutputAtten;   //use more attenuation on the output of the SWG rather than the amplifier input to attenuate transients on the output JPK

};

// structure used for *Parallel functions to concurrently write multiple pins and wait once
struct RangeInfo {
    // utl input variables
    int const slot;
    int const pin; // Warning: does not support AWGHSB_CHAN_DUAL
    double const range;

    // testscape temporary variables
    bool isRFGenIQLimit1V;
    StiAwgHsbShadow *shadow;

    int gainDacCodeIdx;
    enum { GAIN_CODE_LEN = 16, PATTERN_GAIN_LEN = 64 };
    UINT gainDacCodes[GAIN_CODE_LEN];

    bool isWritePatternGain;
    float patternGains[PATTERN_GAIN_LEN];

    RangeInfo(int slot, int pin, double range) :
        slot(slot), pin(pin), range(range),
        gainDacCodeIdx(-1), gainDacCodes(),
        isWritePatternGain(false), patternGains() {
    }

    void fillGainCodes(UINT gainCode); // fill gainDacCodes[] and set gainDacCodeIdx
};
typedef std::vector<RangeInfo *> RangeInfoPtrList;
#endif // __cplusplus

#endif
