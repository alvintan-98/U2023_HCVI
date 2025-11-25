//
// Copyright (c) 2005 LTX Corp.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Board Support information.
// This module is used to manage DIGHSB board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#ifndef DIGHSB_BOARD_H
#define DIGHSB_BOARD_H

#include "TestHeadBoard.h"

#define DIGHSB_MEM_SIZE_EMUL        1024
#define DIGHSB_REG_SPACE            512

// constants
#define DIGHSB_NUM_CHANNELS            2
#define DIGHSB_PINS                    2
#define DIGHSB_CONNECTIONS             6
#define DIGHSB_RANGES                  13
#define DIGHSB_FILTERS                 4
#define DIGHSB_COMP_DAC_TYPES          2
#define DIGHSB_NAME                    "DIGHSB"
#define DIGHSB_MAX_CLOCK_FREQUENCY     105E+006
#define DIGHSB_DEFAULT_CLOCK_FREQ      75E+006
#define DIGHSB_MIN_CLOCK_FREQUENCY     50E+006
#define DIGHSB_MIN_CLOCK_FREQ_W_DECI   50E+006/(4096*16) //After the 4 stages of decimation (2^4)
                                                         // PCD will kick in to achieve the disired sample rate
#define DIGHSB_MIN_CLOCK_FREQ_W_PCD    50E+006/4096



typedef enum
{
    DIGHSB_CHAN_1 = 1,
    DIGHSB_CHAN_2,
    DIGHSB_CHAN_DUAL
} DIGHSB_CHAN;


typedef enum
{
     DIGHSB_CLKSEL_EXT_SYS = 0,  // External System Clock (coax)
     DIGHSB_CLKSEL_EXT_DUT,      // External DUT Clock (direct to ADC sample clock)
     DIGHSB_CLKSEL_DDS,          // DDS Clock 
     DIGHSB_CLKSEL_SYNC_1,       // SyncBus Line 1 Clock
     DIGHSB_CLKSEL_SYNC_2,       // ... Line 2
     DIGHSB_CLKSEL_SYNC_3,       // ... Line 3
     DIGHSB_CLKSEL_SYNC_4,       // ... Line 4
     DIGHSB_CLKSEL_SYNC_5,       // ... Line 5
     DIGHSB_CLKSEL_SYNC_6,       // ... Line 6,
     DIGHSB_CLKSEL_SYNC_7,       // ... Line 7,
     DIGHSB_CLKSEL_SYNC_8,       // ... Line 8,
     DIGHSB_CLKSEL_NONE          // No Clock Selected
} DIGHSB_CLKSEL;


typedef enum 
{                                       //     CH1              CH2 
 /*0*/    DIGHSB_CONN_NONE = 0,               // 00  
 /*1*/    DIGHSB_CONN_DUT_SE_P_A,             // 01  K1               K13
 /*2*/    DIGHSB_CONN_DUT_SE_N_A,             // 02  K3               K15
 /*3*/    DIGHSB_CONN_DUT_DIFF_A,             // 03  K1, K3           K13, K15
 /*4*/    DIGHSB_CONN_DUT_A_AC_COUPLED,       // 03  K1, K3           K13, K15
 /*5*/    DIGHSB_CONN_DUT_SE_P_B,             // 08  K7               K4
 /*6*/    DIGHSB_CONN_DUT_SE_N_B,             // 10  K9               K6
 /*7*/    DIGHSB_CONN_DUT_DIFF_B,             // 18  K7, K9           K4, K6
 /*8*/    DIGHSB_CONN_DUT_B_AC_COUPLED,       // 18  K7, K9           K4, K6
 /*9*/    DIGHSB_CONN_ABUS_SE_P,              // 40  
 /*10*/   DIGHSB_CONN_ABUS_SE_N,              // 80
 /*11*/   DIGHSB_CONN_ABUS_DIFF,              // C0
 /*12*/   DIGHSB_CONN_ABUS_AC_COUPLED,        // C0
 /*13*/   DIGHSB_CONN_ABUS_SE_P_KELVIN,       // 40  
 /*14*/   DIGHSB_CONN_ABUS_SE_N_KELVIN,       // 80
 /*15*/   DIGHSB_CONN_ABUS_DIFF_KELVIN,       // C0
 /*16*/   DIGHSB_CONN_ABUS_AC_COUPLED_KELVIN, // C0
 /*17*/   DIGHSB_CONN_CALBUS_SE_P,            // 40  
 /*18*/   DIGHSB_CONN_CALBUS_SE_N,            // 80
 /*19*/   DIGHSB_CONN_CALBUS_DIFF,            // C0
 /*20*/   DIGHSB_CONN_COAX_SYS,               // 00
 /*21*/   DIGHSB_CONN_COAX_USER,              // 00
 /*22*/   DIGHSB_CONN_COAX_CAL,               // 00
 /*23*/   DIGHSB_CONN_DUT_SE_P_A_ABUS_1,      // 41 loop-thru, no connect to ADC 
 /*24*/   DIGHSB_CONN_DUT_SE_N_A_ABUS_3,      // 82
 /*25*/   DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3,    // C3
 /*26*/   DIGHSB_CONN_DUT_SE_P_B_ABUS_1,      // 48
 /*27*/   DIGHSB_CONN_DUT_SE_N_B_ABUS_3,      // 90
 /*28*/   DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3,    // D8
 /*29*/   DIGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN,      // 41 loop-thru, no connect to ADC 
 /*30*/   DIGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN,      // 82
 /*31*/   DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN,    // C3
 /*32*/   DIGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN,      // 48
 /*33*/   DIGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN,      // 90
 /*34*/   DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN,    // D8
 /*35*/   DIGHSB_CONN_MAX
} DIGHSB_CONN_TYPE;   // This controls the DIGHSB_DUT_RLY register

typedef enum
{
    DIGHSB_DUT_POS_RELAY,
    DIGHSB_DUT_NEG_RELAY,
    DIGHSB_DUT_P_A_RELAY,
    DIGHSB_DUT_P_B_RELAY,
    DIGHSB_DUT_N_A_RELAY,
    DIGHSB_DUT_N_B_RELAY,
    DIGHSB_ABUS1_P_RELAY,
    DIGHSB_ABUS2_RELAY,
    DIGHSB_ABUS3_N_RELAY,
    DIGHSB_ABUS4_RELAY,
    DIGHSB_SYS_COAX_RELAY,
    DIGHSB_USER_COAX_RELAY,
    DIGHSB_CAL_COAX_RELAY,
    DIGHSB_DUT_COAX_RELAY,
    DIGHSB_REF_A_RELAY,
    DIGHSB_REF_B_RELAY,
    DIGHSB_OFFSET_DAC_RELAY,
    DIGHSB_OFFSET_GROUND_RELAY,
    DIGHSB_GDT_RELAY_MAX
} DIGHSB_GDT_RELAY;


typedef enum
{	
    DIGHSB_RELAY_OPEN = 0,
    DIGHSB_RELAY_CLOSE
} DIGHSB_RELAY_STATE;

typedef enum
{
    DIGHSB_SYNC_START,
    DIGHSB_SYNC_STOP,
    DIGHSB_SYNC_SINGLESTEP,
    DIGHSB_SYNC_TRIGGER
} DIGHSB_SYNC_CONNECT;

typedef enum
{
   DIGHSB_START_MUX,
   DIGHSB_STOP_MUX,
   DIGHSB_TRIG_MUX
} DIGHSB_TRIGGER_MUX;

typedef enum
{
    DIGHSB_CALBUS_NONE = 0,
    DIGHSB_CALBUS_SE_P,
    DIGHSB_CALBUS_SE_N,
    DIGHSB_CALBUS_DIFF,
    DIGHSB_CALBUS_COAX_SYS,    //Currently this path is not used for cal            
    DIGHSB_CALBUS_COAX_USER,   //Currently this path is not used for cal              
    DIGHSB_CALBUS_COAX_CAL,    //Currently this path is not used for cal               
    DIGHSB_CALBUS_SE_P_KELVIN,
    DIGHSB_CALBUS_SE_N_KELVIN,
    DIGHSB_CALBUS_DIFF_KELVIN,
    DIGHSB_CALBUS_OFFSET_DAC,
    DIGHSB_CALBUS_MAX
} DIGHSB_CALBUS_CONN_TYPE;


typedef enum
{
    DIGHSB_RANGE_NONE =0 ,  // disconnected
    DIGHSB_RANGE_75MV,      // 0dB atten X16 gain
    DIGHSB_RANGE_100MV,     // 3dB  X16
    DIGHSB_RANGE_150MV,     // 6dB  X16
    DIGHSB_RANGE_200MV,     // 9dB  X16
    DIGHSB_RANGE_310MV,     // 0dB  X4
    DIGHSB_RANGE_400MV,     // 3dB  X4
    DIGHSB_RANGE_625MV,     // 6dB  X4
    DIGHSB_RANGE_875MV,     // 9dB  X4
    DIGHSB_RANGE_1_25V,     // 0dB  X1
    DIGHSB_RANGE_1_75V,     // 3dB  X1
    DIGHSB_RANGE_2_5V,      // 6dB  X1
    DIGHSB_RANGE_3_5V,      // 9dB  X1
    DIGHSB_RANGE_5V,        // 12dB atten X1 Gain
    DIGHSB_RANGE_NO_CHANGE
} DIGHSB_RANGE;


typedef enum
{
    DIGHSB_FILTER_NONE = 0,     // disconnected
    DIGHSB_FILTER_40MHZ,
    DIGHSB_FILTER_28MHZ,
    DIGHSB_FILTER_22MHZ,
    DIGHSB_FILTER_BYPASS,
    DIGHSB_FILTER_NO_CHANGE     // bypass state change
} DIGHSB_FILTER;


typedef enum 
{    
    DIGHSB_TRIGGER_CPU = 0,
    DIGHSB_TRIGGER_SYNC,
    DIGHSB_TRIGGER_DIV,
    DIGHSB_TRIGGER_LAST_ENUM
} DIGHSB_TRIGGER;


typedef enum
{
    DIGHSB_MEAS_COMPLETE=0,
    DIGHSB_SBUS_MSTR_MODE_2,
    DIGHSB_SBUS_MSTR_MODE_3
} DIGHSB_SBUS_MSTR_MODE;


typedef enum 
{
    DIGHSB_MAG = 0,
    DIGHSB_TIME,
    DIGHSB_FREQ,
    DIGHSB_MAG_PHASE
} DIGHSB_MEASURE_TYPE;


typedef enum
{
    DIGHSB_OFFSET_NONE = 0,
    DIGHSB_OFFSET_DUT_A,
    DIGHSB_OFFSET_DUT_B,
    DIGHSB_OFFSET_DAC,
    DIGHSB_OFFSET_ABUS,
    DIGHSB_OFFSET_GND
} DIGHSB_OFFSET_TYPE;

typedef enum
{
    DIGHSB_ATTEN_OPEN = 0,
    DIGHSB_ATTEN_0DB,
    DIGHSB_ATTEN_3DB,
    DIGHSB_ATTEN_6DB,
    DIGHSB_ATTEN_9DB,
    DIGHSB_ATTEN_12DB
} DIGHSB_ATTEN_TYPE;

typedef enum
{
    DIGHSB_GAIN_OFF = 0,
    DIGHSB_GAIN_X1,
    DIGHSB_GAIN_X4,
    DIGHSB_GAIN_X16
} DIGHSB_GAIN_TYPE;

typedef enum
{
    DIGHSB_COMPDAC_P = 0,
    DIGHSB_COMPDAC_M
} DIGHSB_COMPDAC_TYPE;

typedef enum
{
    DIGHSB_NO_CAL = 0,
    DIGHSB_NOMINAL_CAL,
    DIGHSB_ACTUAL_CAL
} DIGHSB_CAL_TYPE;

typedef enum
{
    DIGHSB_IDLE=0,
    DIGHSB_INIT,
    DIGHSB_LOAD,
    DIGHSB_FETCH,
    DIGHSB_WAIT,
    DIGHSB_ARM,
    DIGHSB_RUN,
    DIGHSB_STATE_ERROR
}DIGHSB_STATE;

typedef enum
{
    DIGHSB_NEWFW_IDLE=0,    //ready
    DIGHSB_NEWFW_SSTEP,     //singlestep & triggered
    DIGHSB_NEWFW_ARM,       //Arm
    DIGHSB_NEWFW_RUN,       //Running, Triggered
    DIGHSB_NEWFW_STOP,      //Stopped
    DIGHSB_NEWFW_WAIT,      //Waiting for another trigger - already at least one trigger received
    DIGHSB_NEWFW_SSTEP_ARM, //singlestep arm
    DIGHSB_NEWFW_FILL       //Filling memory to modulo 4 requirement
}DIGHSB_NEWFW_STATE;

typedef enum {DIGHSB_DIV_DDS, DIGHSB_FREQ_DDS} DIGHSB_DDS;
typedef enum {DIGHSB_INT_10MHZ, DIGHSB_EXT_10MHZ} DIGHSB_10MHZ_CLK;

struct DigHsbEmualtedMemory
{
    STEPREG dataIO[DIGHSB_PINS][DIGHSB_MEM_SIZE_EMUL];
    STEPREG marker[DIGHSB_PINS][DIGHSB_MEM_SIZE_EMUL];
};

#define DIGHSB_MAX_NUM_WAVES 100

typedef struct
{
    char    name[64];
    ULONG   address;
    ULONG   userDefinedNumPoints;
    ULONG   numPoints;
    USHORT  loops;
    BOOL    complex;
    BOOL    sixteenBits;
    USHORT  utpAverage;
} DIGHSB_WAVEFORM;

class DigHsbState
{
public:
    DigHsbState();

    DIGHSB_CLKSEL   clockSelect;
    STEPREG         vcoDivider;
    STEPREG         clkDivider;
    UINT            boardRev;
};

class DigHsbChannelState
{
public:
    DigHsbChannelState();

    DIGHSB_GAIN_TYPE    gain;
    DIGHSB_ATTEN_TYPE   atten;
    float               offsetDac;
    UINT                offsetDacBits;
    float               compDac[2];
    UINT                compDacBits[2];

    BOOL                selectedSixteenBits;
//    BOOL                sixteenBits;
    USHORT              loopCount; 
    UINT                utpAverage;
    UINT                lastStartAddress;
    USHORT              state;
    DIGHSB_TRIGGER      trigger[3];//3 - START, STOP and SINGLESTEP
    SYNCBUS_LINE        syncCon[3]; //3 - START, STOP and SINGLESTEP

    DIGHSB_RANGE        range;
    DIGHSB_FILTER       filter;
    DIGHSB_CONN_TYPE    connection; 
    DIGHSB_OFFSET_TYPE  reference;
    BOOL                markerEnabled;

    DIGHSB_CLKSEL       sampleClock;
    double              sampleRate;
    double              loFrequency;
    double              carrierFrequency;
    double              clockFreq;

    USHORT              divVal;
    USHORT              decimationRatio;
    unsigned64          loTuningWord;
    BOOL                DDCFlag;
    BOOL                burstFlag;
    BOOL                testModeFlag;
    BOOL                utpTestModeFlag;
    BOOL                master;
    SYNCBUS_LINE        line;
    DIGHSB_RELAY_STATE  gdtRelays[DIGHSB_GDT_RELAY_MAX]; //These relays do not reflect the real hardware relays, some cases, each relay here
                                       //represents the state of more than one real hardware relays.
    BOOL                clockMode;
    UINT                selectedWaveform;
    UINT                selectedNumPoints;
    UINT                selectedLoops;
    UINT                selectedAddress;
    DIGHSB_WAVEFORM     waveformList[DIGHSB_MAX_NUM_WAVES];
    UINT                curUsedWaveform; 
    int                 pinNumber; // Envision resource number;
};

#define DIGHSB_HS_KEY 0xC0FFEE0

#ifdef __cplusplus // Required for compatibility with CVI

struct DigHsbHardwareStatus
{
    int m_key;
    // Hardware Status data goes here.
    struct DigHsbChannelState   channelStatus[DIGHSB_PINS];
    struct DigHsbState          digHsbStatus;
};


//All Shadow functions with pin parameter are 1-based pin numbers
// Shadow functions must subtract 1 from the pin to get the 0-based array index

class INVENTORY_API StiDigHsbShadow : public CObject
{
    public:                                        
    StiDigHsbShadow             ();
    StiDigHsbShadow             (const StiDigHsbShadow&);
    StiDigHsbShadow& operator = (const StiDigHsbShadow&);
    virtual ~StiDigHsbShadow    ();
    // Hardware status structure accessors go here.

    //-------------------- 'get' or 'set' functions--------------
    
    // "SET" shadow functions
    void    SetGain                (UINT pin, DIGHSB_GAIN_TYPE gain);
    void    SetAttenuation         (UINT pin, DIGHSB_ATTEN_TYPE atten);
    void    SetOffsetDac           (UINT pin, float value);
    void    SetOffsetDacBits       (UINT pin, UINT bits);
    void    SetCompDacBits         (UINT pin, DIGHSB_COMPDAC_TYPE, UINT bits);
    
    void    SetClockFreq           (double freq);
    void    SetSelectedClock       (DIGHSB_CLKSEL clkSel);
    void    SetRange               (UINT pin, DIGHSB_RANGE range);
    void    SetConnection          (UINT pin, DIGHSB_CONN_TYPE connection);
    void    SetFilter              (UINT pin, DIGHSB_FILTER filter);
    void    SetTmuConnectState     (UINT pin, BOOL connected);
    void    SetMarkerState         (UINT pin, BOOL enabled);
//    void    SetSixteenBits         (UINT pin, BOOL flag);
    void    SetTrigger		   (UINT pin, DIGHSB_TRIGGER_MUX trigMux, DIGHSB_TRIGGER trigger);
    void    SetReference           (UINT pin, DIGHSB_OFFSET_TYPE reference);
    void    SetClkDivider          (STEPREG value);
    void    SetDecimationRatio     (UINT pin, STEPREG value);
    void    SetDDCFlag             (UINT pin, BOOL flag);
    void    SetBurstFlag           (UINT pin, BOOL flag);
    void    SetTestModeFlag        (UINT pin, BOOL flag);
    void    SetUTPTestModeFlag     (UINT pin, BOOL flag);
    void    SetVcoDivider          (STEPREG value);
    void    SetBoardRev            (UINT rev);
    void    SetOverRangeFlag       (UINT pin, BOOL state);
    void    SetTimeOutFlag         (UINT pin, BOOL state);
    void    SetSampleRate	   (UINT pin, DIGHSB_CLKSEL clock, double sampleRate);
    void    SetLoFrequency	   (UINT pin, double loFreq);
    void    SetCarrierFrequency	   (UINT pin, double carrierFreq);
    void    SetSelectedWaveform    (UINT pin, UINT idx);
    void    SetSelectedNumPoints   (UINT pin, UINT numPoints);
    void    SetSelectedLoops       (UINT pin, UINT loops);
    void    SetSelectedAddress     (UINT pin, UINT adr);
    void    SetSelectedSixteenBits (UINT pin, BOOL sixteenBits);
    void    SetDivVal		   (UINT pin, USHORT divVal);
    void    SetUtpAverage	   (UINT pin, UINT utpAvg);
    void    SetSyncCon             (UINT pin, DIGHSB_SYNC_CONNECT syncConnection, SYNCBUS_LINE syncLine);
    void    SetLoTuningWord        (UINT pin, unsigned64 tuningWord);
    void    SetState        	   (UINT pin, USHORT state);
    void    SetLoopCount	   (UINT pin, USHORT loopCount);
    void    SetPinNumber           (UINT pin, int pinNumber);
    int     GetPinNumber           (UINT pin);

        //Waveform reference by name support
    void    AddWaveform            (UINT pin, const char *wave, ULONG startAddress, UINT numPoints, USHORT loops, USHORT utpAverage, BOOL complex,BOOL sixteenBits);//Add a Waveform to the list
    BOOL    GetWaveform            (UINT pin, const char *name, DIGHSB_WAVEFORM &wave);//Retrieve a waveform from the list, by name

    void    SetClockMode           (UINT pin, BOOL mode);
    BOOL    GetClockMode           (UINT pin);

    void    SetAllGdtRelays        (UINT pin, DIGHSB_RELAY_STATE state);
    void    SetGdtRelay            (UINT pin, DIGHSB_GDT_RELAY relay, DIGHSB_RELAY_STATE state);

    // "GET" shadow functions
    float                   GetOffsetDac           (UINT pin);
    UINT                    GetOffsetDacBits       (UINT pin);
    UINT                    GetLastStartAddress    (UINT pin);
    double                  GetClockFreq           (void);
    double                  GetSampleRate          (UINT pin);
    double                  GetLoFrequency         (UINT pin);
    BOOL                    GetDDCFlag             (UINT pin);
    BOOL                    GetBurstFlag           (UINT pin);
    BOOL                    GetTestModeFlag        (UINT pin);
    BOOL                    GetUTPTestModeFlag     (UINT pin);
    BOOL                    GetSelectedSixteenBits (UINT pin);
    USHORT                  GetDivVal	           (UINT pin);
    SYNCBUS_LINE            GetSyncCon             (UINT pin, DIGHSB_SYNC_CONNECT syncConnection);
    USHORT                  GetDecimationRatio     (UINT pin);
    BOOL                    GetOverRangeFlag       (UINT pin);
    BOOL                    GetTimeOutFlag         (UINT pin);
    STEPREG                 GetClkDivider          (void);
    STEPREG                 GetVcoDivider          (void);
    DIGHSB_RANGE            GetRange               (UINT pin);
    DIGHSB_CONN_TYPE        GetConnection          (UINT pin);
    DIGHSB_FILTER           GetFilter              (UINT pin);
    DIGHSB_CLKSEL           GetSelectedClock       (void);
    DIGHSB_TRIGGER	    GetTrigger             (UINT pin, DIGHSB_TRIGGER_MUX trigMux);
    DIGHSB_OFFSET_TYPE      GetReference           (UINT pin);
    USHORT       	    GetState               (UINT pin);
    void                    SetupHardwareStatus    (char* ptr, BOOL initialize);
    BOOL                    HardwareStatusValid    (void);
const   DigHsbChannelState& GetChannel                  (UINT pin) const;
        DigHsbChannelState* GetChannelPtr               (UINT pin);
        DigHsbChannelState* GetChannelStatePtr          (UINT pin);
private:
    DigHsbHardwareStatus*   m_hs;        // Shared memory.
    DigHsbChannelState*     m_testState;
    UINT                    testPin;
    DigHsbHardwareStatus    m_altHs;
};

//All Calibration functions with pin parameter are 1-based pin numbers
// Calibration functions must subtract 1 from the pin to get the 0-based array index

class INVENTORY_API StiDigHsbCalibration : public CObject
{
public:                                        
        StiDigHsbCalibration     ();
        StiDigHsbCalibration     (double (*mGain)[DIGHSB_CONNECTIONS][DIGHSB_RANGES][DIGHSB_FILTERS], 
                                  double (*mOffset)[DIGHSB_CONNECTIONS][DIGHSB_RANGES][DIGHSB_FILTERS], 
                                  UINT (*cDS)[DIGHSB_CONNECTIONS][DIGHSB_RANGES][DIGHSB_FILTERS][DIGHSB_COMP_DAC_TYPES],
                                  double *oSDG, double *oSDO);
        StiDigHsbCalibration     (const StiDigHsbCalibration&);
        StiDigHsbCalibration&    operator = (const StiDigHsbCalibration&);
virtual ~StiDigHsbCalibration    ();

    //-------------------- 'get' or 'set' functions--------------
    double  GetMeasureGain      (UINT pin, UINT connection, UINT range, UINT filter) const {return m_gain[pin-1][connection][range][filter];}
    void    SetMeasureGain      (UINT pin, UINT connection, UINT range, UINT filter, double value)  {m_gain[pin-1][connection][range][filter] = value;}
    double  GetMeasureOffset    (UINT pin, UINT connection, UINT range, UINT filter) const  {return m_offset[pin-1][connection][range][filter];}
    void    SetMeasureOffset    (UINT pin, UINT connection, UINT range, UINT filter, double value)  {m_offset[pin-1][connection][range][filter] = value;}
    UINT    GetCompDacSetting   (UINT pin, UINT connection, UINT range, UINT filter, UINT dacType) const  { return compDacSetting[pin-1][connection][range][filter][dacType];}
    void    SetCompDacSetting   (UINT pin, UINT connection, UINT range, UINT filter, UINT dacType, UINT dacCode)  {compDacSetting[pin-1][connection][range][filter][dacType] = dacCode;}

    double  GetOffsetDacGain      (UINT pin) const {return offsetDacGain[pin-1];}
    void    SetOffsetDacGain      (UINT pin, double value)  {offsetDacGain[pin-1] = value;}
    double  GetOffsetDacOffset    (UINT pin) const  {return offsetDacOffset[pin-1];}
    void    SetOffsetDacOffset    (UINT pin, double value)  {offsetDacOffset[pin-1] = value;}
    UINT    CalculateOffsetDacCode(UINT pin, float volt);
    float   CalculateMeasuredVal      (UINT pin, UINT connection, UINT range, UINT filter, UINT adcMeasCode);


    // Serialization support items
    void    Serialize        (CArchive& ar);
    void    SerializeTextOut (CStdioFile& outFile);
    int     SerializeTextIn  (CStdioFile& inFile);
private:
    double  m_gain         [DIGHSB_PINS][DIGHSB_CONNECTIONS][DIGHSB_RANGES][DIGHSB_FILTERS];
    double  m_offset       [DIGHSB_PINS][DIGHSB_CONNECTIONS][DIGHSB_RANGES][DIGHSB_FILTERS];
    double  offsetDacGain  [DIGHSB_PINS];
    double  offsetDacOffset[DIGHSB_PINS];
    UINT    compDacSetting [DIGHSB_PINS][DIGHSB_CONNECTIONS][DIGHSB_RANGES][DIGHSB_FILTERS][DIGHSB_COMP_DAC_TYPES];
};



//All Board functions with pin parameter are 1-based pin numbers
// Board functions must subtract 1 from the pin to get the 0-based array index

class INVENTORY_API StiDigHsbBoard : public StiTestHeadBoard
{
public:
                                    StiDigHsbBoard   ();
virtual                             ~StiDigHsbBoard  ();
                                    StiDigHsbBoard   (const StiDigHsbBoard&);
        StiDigHsbBoard&  operator    =               (const StiDigHsbBoard&);

const   StiDigHsbShadow         &GetShadow                  (void) const {return m_shadow;}
        StiDigHsbShadow         *GetShadowPtr               (void) {return &m_shadow;}
        BOOL                    HardwareStatusValid         (void) {return m_shadow.HardwareStatusValid();}
        void                    SetHardwareStatusAddress    (char* in, BOOL initialize);
        void                    ShadowPinNumber(UINT pin, int pinNumber) {m_shadow.SetPinNumber (pin, pinNumber);}

        void                    CopyCalFactors              (StiTestHeadBoard* testHeadBoard);
        StiDigHsbCalibration*   GetCalibration              (void) {return &m_calibration;}
        StiDigHsbCalibration*   GetNominalCalibration       (void) {return &n_calibration;}
        void                    SetChanTimeout              (int pin, double val) {m_timeout[pin-1] = val;}
        double                  GetChanTimeout              (int pin) {return m_timeout[pin-1];}
        void                    SetChanMeasureType          (int pin, DIGHSB_MEASURE_TYPE measType) {m_measureType[pin-1] = measType;}
        DIGHSB_MEASURE_TYPE     GetChanMeasureType          (int pin) {return m_measureType[pin-1];}
        void                    SetChanMeasureBin           (int pin, UINT bin) {m_measureBin[pin-1] = bin;}
        UINT                    GetChanMeasureBin           (int pin) {return m_measureBin[pin-1];}
        BOOL                    OverRangeWarnDisabled       (int pin) {return m_overRangeWarnFlag[pin-1];}
        void                    SetOverRangeWarnFlag        (int pin, BOOL disabled) {m_overRangeWarnFlag[pin-1]=disabled;}

        BOOL                    GetOverRangeFlag            (UINT pin);
        void                    SetOverRangeFlag            (UINT pin, BOOL state);
        BOOL                    GetTimeOutFlag              (UINT pin);
        void                    SetTimeOutFlag              (UINT pin, BOOL state);
        DIGHSB_CAL_TYPE         GetCalType                  (UINT pin) {return m_calType[pin-1];}
        void                    SetCalType                  (UINT pin, DIGHSB_CAL_TYPE calType) {m_calType[pin-1]=calType;} 
        void                    Serialize                   (CArchive& ar);
        void                    SerializeCal                (CArchive& ar);     // Calibration factors.
        void                    SerializeCalTextOut         (CStdioFile& outFile);
        int                     SerializeCalTextIn          (CStdioFile& inFile);

        //Waveform reference by name support
        void                    AddWaveform                 (UINT pin, const char *wave, ULONG startAddress, UINT numPoints, USHORT loops, USHORT utpAverage = 1, BOOL complex = FALSE, BOOL sixteenBits = FALSE);//Add a Waveform to the list
        BOOL                    GetWaveform                 (UINT pin, const char *name, DIGHSB_WAVEFORM &wave);//Retrieve a waveform from the list, by name
        BOOL                    GetWaveform                 (UINT pin, UINT idx, DIGHSB_WAVEFORM &wave);//Retrieve a waveform from the list, by name

        //Register support
        void                    ResetRegisterShadow         (void);
        BOOL                    IsRegisterIllegal           (UINT address);
        BOOL                    IsRegisterNoShadow          (UINT address);
        BOOL                    IsRegisterMustShadow        (UINT address);

private:
    
    StiDigHsbCalibration    m_calibration;
    StiDigHsbCalibration    n_calibration;
    StiDigHsbShadow         m_shadow;
    double                  m_timeout[DIGHSB_PINS];
    DIGHSB_MEASURE_TYPE     m_measureType[DIGHSB_PINS];
    DIGHSB_CAL_TYPE         m_calType[DIGHSB_PINS];
    UINT                    m_measureBin[DIGHSB_PINS];
    BOOL                    m_overRangeWarnFlag[DIGHSB_PINS];
    BOOL                    m_overRangeFlag[DIGHSB_PINS];
    BOOL                    m_timeOutFlag[DIGHSB_PINS];
};

#endif // __cplusplus

#endif
