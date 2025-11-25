//---------------------------------------------------------------------------------------------------------------------
// DspHRBoard.h
//---------------------------------------------------------------------------------------------------------------------
//
// 2005-09-14 jvf   SPR 103545     - added waveform support
// 2004-12-08 DTM   SPR 91854      - Bumped AWGHR_CAL_CONNECTIONS from 3 to 4 to add cal for SE NEG connection.
// 2004-10-25 jvf   SPR 94011      - fixed offset DAC offset calfactor
// 2003-09-18 jvf   SPR 70935      - changed pins definition 
// 2003-09-12 jvf   SPR 77890      - changed status display handling
// 2003-02-19 jvf   SPR LTXun25249 - added notch filter calibration
// 2011-06-27 sboyajya SPR 136066  - AWGHR shared memory usage problem
//---------------------------------------------------------------------------------------------------------------------

#ifndef DspHRBoard_H
#define DspHRBoard_H


//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
//include "TestHeadBoard.h"
#include "GDspHr.h"
#include "../Dsp/DspBoard.h"



//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// AWGHR DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define AWGHR_CHANS_PER_SLOT              2
#define AWGHR_CAL_RANGES                  5
#define AWGHR_CAL_FILTERS                 3
#define AWGHR_CAL_CONNECTIONS_NO_SE_NEG   3   // Cal connections with no SE NEG
#define AWGHR_CAL_CONNECTIONS             4   // Cal connections with SE NEG

#define AWGHR_HS_KEY          0xF3597BD1

//---------------------------------------------------------------------------------------------------------------------
// DIGHR DEFINES
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// GENERIC DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define DIGHR_MEM_SIZE                DSPHR_MEM_SIZE
#define DIGHR_MAX_FREQUENCY           500000.0
#define DIGHR_CLOCK_FACTOR            32.0
#define DIGHR_OFFSET_DAC_FS           6.25f
#define DIGHR_OFFSET_DAC_LIMIT        6.0f
#define DIGHR_OFFSET_DAC_FACTOR       5242.88f                    // 0x10000 / (AWGHR_OFFSET_DAC_FS * 2)
#define DIGHR_SOURCE_DAC_FACTOR       31457.28f                   // 0x10000 * 6.0 / 6.25 / 2
#define DIGHR_DEFAULT_TIMEOUT         3.0f

#define DIGHR_CHANS_PER_SLOT  2
#define DIGHR_CAL_RANGES      5
#define DIGHR_CAL_FILTERS     6
#define DIGHR_CAL_CONNECTIONS 3

#define DIGHR_HS_KEY          0x8727A061



#ifdef __cplusplus // Required for compatibility with Solaris

//---------------------------------------------------------------------------------------------------------------------
// GETTIMEOFDAY (Windows version)
//---------------------------------------------------------------------------------------------------------------------
#ifdef WIN32
#include <time.h>

struct timeval
{
  long int tv_sec;
  long int tv_usec;
};

struct timezone
{
  int tz_minuteswest;
  int tz_dsttime;
};

INVENTORY_API int gettimeofday(struct timeval *tv, struct timezone *tz);
#endif

typedef enum
{
	DSPHR_GDT_INTERNAL_CLOCK,
	DSPHR_GDT_CLOCK_SYNC_1, 
	DSPHR_GDT_CLOCK_SYNC_2,
	DSPHR_GDT_CLOCK_SYNC_3,
	DSPHR_GDT_CLOCK_SYNC_4,
	DSPHR_GDT_CLOCK_SYNC_5,
	DSPHR_GDT_CLOCK_SYNC_6,
	DSPHR_GDT_CLOCK_SYNC_7,
	DSPHR_GDT_CLOCK_SYNC_8

}  DSPHR_GDT_CLOCK_SELECT;

typedef enum
{
	DSPHR_GDT_CLOCK_A,
	DSPHR_GDT_CLOCK_B

}	DSPHR_GDT_INT_CLOCK;

typedef enum
{
		DSPHR_STATE_IDLE,
		DSPHR_STATE_RUNNING,
		DSPHR_NUM_STATES

}  DSPHR_RUN_STATE;

//---------------------------------------------------------------------------------------------------------------------
// STRUCTS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// AWGHR STRUCTS
//---------------------------------------------------------------------------------------------------------------------
struct AwgHRChannelState
{
  bool                  running;

  char                  waveform[ 255 ];
  int                   waveformNum;
  unsigned int         points;
  unsigned short        loop;
  float                 offset;
  float                 gain;
  DSPHR_CLOCKSELECT     clock;
  AWGHR_RANGETYPE       range;
  AWGHR_FILTERTYPE      filter;
  AWGHR_CONNECTIONTYPE  connection;
  DSPHR_TRIGGERSRC      trigger;

  DSPHR_MARKERTYPE      marker;
  DSPHR_MARKERTYPE		markerSelect;

  BOOL					marker1Sync[ NUM_SYNCBUS_LINES ];
  BOOL					marker2Sync[ NUM_SYNCBUS_LINES ];
 
  BOOL				    marker1Enabled;
  BOOL				    marker2Enabled;

  char 					markerPattern[ 255 ];
  int 					markerPatternNum;

  bool                  nominal;

  float                 dcOutput;

  DSPHR_GDT_CLOCK_SELECT gdtClock;
  DSPHR_GDT_INT_CLOCK	clockAB;			//	which clock is the internal clock now
  double				sampleRate;			//	internal clock

  DSPHR_PCLOCKMODE      dutClkMode;			//	DUT clock
  double				dutClkRate;			//	DUT clock

  AWGHR_RELAY_COMMAND	relays[ AWGHR_NUM_OUTPUTS ];

  DSP_RUN_STATE		runState;

  int                   pinNumber; // Envision resource number;
};

struct AwgHRHardwareStatus
{
  int                   m_key;

  double                frequency[3];
  DSPHR_PCLOCKMODE      mode;
  AwgHRChannelState		chanState[ AWGHR_CHANS_PER_SLOT ];
};

//---------------------------------------------------------------------------------------------------------------------
// DIGHR STRUCTS
//---------------------------------------------------------------------------------------------------------------------

#define DigHRChannelStateSampleFrequency( clockSelect, ddsFreqArray )                           \
    (                                                                                           \
        ( (clockSelect) != DSPHR_CLOCK_A && (clockSelect) != DSPHR_CLOCK_B ) ?                  \
            0.0 : (                                                                             \
                    (ddsFreqArray)[ (clockSelect)==DSPHR_CLOCK_A ? DSPHR_DDS_A : DSPHR_DDS_B ]  \
                  )                                                                             \
    )

#define DigHRDutClkFrequency(ddsFreqArray)  (ddsFreqArray)[DSPHR_DDS_P]

struct DigHRChannelState
{
  DSPHR_DDSTYPE         ddsClock;      // channel is using DDS clock A or B for sample clock, shadows DSPHR_DDS_A | DSPHR_DDS_B depending on DigHRChannelState::clock  ddsClock = ( clock==DSPHR_CLOCK_A ? DSPHR_DDS_A : DSPHR_DDS_B )
  double                sampleFrequency;  // sample frequency of ddsClock used by channel, shadows DigHRHardwareStatus::frequency[DigHRChannelState::clock] 
  double                dutClkFrequency;  // shadows DigHRHardwareStatus::frequency[DSPHR_DDS_P]
  DSPHR_PCLOCKMODE      dutClkMode;       // channel is using DDS clock P "mode" for DUT Clock, shadows DigHRHardwareStatus::mode
  
  DSP_RUN_STATE       running;
  unsigned int         points;     // number of samples to collect
  double                offset;
  DSPHR_CLOCKSELECT     clock;      // sample clock source
  DIGHR_RANGETYPE       range; 
  
  // these three must be kept in agreement
  DIGHR_FILTERTYPE      filter;
  DIGHR_LP_FILTERTYPE   lpFilter;
  DIGHR_BR_FILTERTYPE   brFilter;

  DSPHR_TRIGGERSRC      trigger;   // 
  DSPHR_MARKERTYPE      marker;
  bool                  nominal;
  timeval               start_time;
  int                   pinNumber; // Envision resource number;
  
  DIGHR_CONNECTIONTYPE  connection; 
  BOOL Ana1Switch;
  BOOL DutPosSwitch;
  BOOL AuxPosSwitch;
  BOOL AuxNegSwitch;
  BOOL DutNegSwitch;
  BOOL Ana2Switch;
  
};

struct DigHRHardwareStatus
{
  int     m_key;

  double                frequency[3]; // DDS clock A/B SampleRates & PClock rate
  DSPHR_PCLOCKMODE      mode;         // PClock waveform (DUT Clock)

  DigHRChannelState channelStates[DIGHR_CHANS_PER_SLOT];
  bool chanOk(UINT chan) const { return ( chan < DIGHR_CHANS_PER_SLOT ); }
  DIGHR_CONNECTIONTYPE  SetConnection( UINT chan, DIGHR_CONNECTIONTYPE connection );
  
  private:

  DIGHR_CONNECTIONTYPE SetSwitches( UINT chan, DIGHR_CONNECTIONTYPE  connection );
};


//---------------------------------------------------------------------------------------------------------------------
// DigHrWaveform
//---------------------------------------------------------------------------------------------------------------------
struct DigHrWaveform
{
  char                  name[256];
  ULONG                 points;
  ULONG                 address;
};



//---------------------------------------------------------------------------------------------------------------------
// AWGHR CLASSES
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// StiAwgHRCalibration
//---------------------------------------------------------------------------------------------------------------------
class INVENTORY_API StiAwgHRCalibration : public CObject
{
  public: 
                          StiAwgHRCalibration   ();
                          StiAwgHRCalibration   (const StiAwgHRCalibration&);
    virtual               ~StiAwgHRCalibration  ();
    StiAwgHRCalibration&  operator =            (const StiAwgHRCalibration&);
    void                  Serial_Write          (CArchive& ar, short startConnection, short endConnection);
    void                  Serial_Read           (CArchive& ar, short startConnection, short endConnection);
    void                  Serialize             (CArchive& ar);
    void                  Text_Out              (CStdioFile& inFile, short startConnection, short endConnection);
    void                  SerializeTextOut      (CStdioFile& outFile);
    int                   Text_In               (CStdioFile& inFile, short startConnection, short endConnection);
    int                   SerializeTextIn       (CStdioFile& inFile);
    double                GetOffsetOffset       (UINT pin, UINT connection) const;
    double                GetOffsetGain         (UINT pin, UINT connection) const;
    double                GetSourceOffset       (UINT pin, UINT range, UINT filter, UINT connection) const;
    double                GetSourceGain         (UINT pin, UINT range, UINT filter, UINT connection) const;
    void                  SetOffsetOffset       (UINT pin, UINT connection, double value);
    void                  SetOffsetGain         (UINT pin, UINT connection, double value); 
    void                  SetSourceOffset       (UINT pin, UINT range, UINT filter, UINT connection, double value); 
    void                  SetSourceGain         (UINT pin, UINT range, UINT filter, UINT connection, double value); 

  private:
    CalFactor             m_offset[AWGHR_CHANS_PER_SLOT][AWGHR_CAL_CONNECTIONS];
    CalFactor             m_source[AWGHR_CHANS_PER_SLOT][AWGHR_CAL_RANGES][AWGHR_CAL_FILTERS][AWGHR_CAL_CONNECTIONS];
};


//---------------------------------------------------------------------------------------------------------------------
// StiAwgHRShadow
//---------------------------------------------------------------------------------------------------------------------
class INVENTORY_API StiAwgHRShadow : public CObject
{
  public:                   
                          StiAwgHRShadow        ();
                          StiAwgHRShadow        (const StiAwgHRShadow&);
    virtual               ~StiAwgHRShadow       ();
    StiAwgHRShadow&       operator =            (const StiAwgHRShadow&);
    void                  SetupHardwareStatus   (char* ptr, BOOL initialize);
    AwgHRHardwareStatus*  GetHs                 (void);
    void                  SetFrequency          (DSPHR_DDSTYPE dds, double frequency);
    void                  SetMode               (DSPHR_PCLOCKMODE mode);
    void                  SetRunning            (UINT pin, bool running);
    void                  SetWaveform           (UINT pin, const char *waveform);
    void                  SetWaveformNum        (UINT pin, int waveformNum);
    void                  SetPoints             (UINT pin, unsigned int points);
    void                  SetLoop               (UINT pin, unsigned short loop);
    void                  SetOffset             (UINT pin, float offset);
    void                  SetGain               (UINT pin, float gain);
    void                  SetDCOutput           (UINT pin, float dcOutput);
    void                  SetDCOutputRelay      (UINT pin, bool relayDCOutput);
    void                  SetClock              (UINT pin, DSPHR_CLOCKSELECT clock);
    void                  SetRange              (UINT pin, AWGHR_RANGETYPE range);
    void                  SetFilter             (UINT pin, AWGHR_FILTERTYPE filter);
    void                  SetConnection         (UINT pin, AWGHR_CONNECTIONTYPE connection);
    void                  SetTrigger            (UINT pin, DSPHR_TRIGGERSRC trigger);
    void                  SetMarker             (UINT pin, DSPHR_MARKERTYPE marker);
    void                  SetMarkerSelect       (UINT pin, DSPHR_MARKERTYPE markerSelect);
    void                  SetMarkerPattern      (UINT pin, char *markerPattern);
    void                  SetMarkerPatternNum   (UINT pin, int markerPatternNum);
    void                  SetMarkerSyncConn  	(UINT pin, DSPHR_MARKERTYPE	markerType, SYNCBUS_LINE line );
    void                  ClearMarkerSyncConn   (UINT pin, DSPHR_MARKERTYPE	markerType, SYNCBUS_LINE line );
    void                  SetNominal            (UINT pin, bool nominal);
    void                  SetPinNumber          (UINT pin, int pinNumber);
    int                   GetPinNumber          (UINT pin);

          AwgHRChannelState* GetChannelStatePtr (UINT pin);
    const AwgHRChannelState& GetChannel(UINT pin) const;

	void SetTestState (UINT pin, AwgHRChannelState* testState);


  private:
    AwgHRHardwareStatus*  	m_hs;
    AwgHRHardwareStatus   	m_altHs;
	AwgHRChannelState*      m_testState;

};


//---------------------------------------------------------------------------------------------------------------------
// StiAwgHRBoard
//---------------------------------------------------------------------------------------------------------------------
class INVENTORY_API StiAwgHRBoard : public StiTestHeadBoard
{
  public:                   

	const StiAwgHRShadow &GetShadow (void) const {return m_shadow;}
    StiAwgHRShadow 	  	 &ModShadow (void)       {return m_shadow;}

                          StiAwgHRBoard         ();
                          StiAwgHRBoard         (const StiAwgHRBoard&);
    virtual               ~StiAwgHRBoard        ();
    StiAwgHRBoard&        operator =            (const StiAwgHRBoard&);
    void                  Serialize             (CArchive& ar);
    void                  SerializeCal          (CArchive& ar);
    void                  SerializeCalTextOut   (CStdioFile& outFile);
    int                   SerializeCalTextIn    (CStdioFile& inFile);
    void                  CopyCalFactors        (StiTestHeadBoard* testHeadBoard);
    StiAwgHRCalibration*  GetCalibration        (void);
    void                  ShadowFrequency       (DSPHR_DDSTYPE dds, double frequency);
    void                  ShadowMode            (DSPHR_PCLOCKMODE mode);
    void                  ShadowRunning         (UINT pin ,bool running);
    void                  ShadowWaveform        (UINT pin, const char *waveform);
    void                  ShadowWaveformNum     (UINT pin, int waveformNum );
    void                  ShadowPoints          (UINT pin, unsigned int points);
    void                  ShadowLoop            (UINT pin, unsigned short loop);
    void                  ShadowOffset          (UINT pin, float offset);
    void                  ShadowGain            (UINT pin, float gain);
    void                  ShadowDCOutput        (UINT pin, float dcOutput);
    void                  ShadowDCOutputRelay   (UINT pin, bool relayDCOutput );
    void                  ShadowClock           (UINT pin, DSPHR_CLOCKSELECT clock);
    void                  ShadowRange           (UINT pin, AWGHR_RANGETYPE range);
    void                  ShadowFilter          (UINT pin, AWGHR_FILTERTYPE filter);
    void                  ShadowConnection      (UINT pin, AWGHR_CONNECTIONTYPE connection);
    void                  ShadowTrigger         (UINT pin, DSPHR_TRIGGERSRC trigger);
    void                  ShadowMarker          (UINT pin, DSPHR_MARKERTYPE marker);
    void                  ShadowMarkerSelect    (UINT pin, DSPHR_MARKERTYPE markerSelect);
    void                  ShadowMarkerPattern   (UINT pin, char *waveform);
    void                  ShadowMarkerPatternNum(UINT pin, int markerPatternNum );
    void                  ShadowMarkerSyncConn  (UINT pin, DSPHR_MARKERTYPE	markerType, SYNCBUS_LINE line );
    void                  ClearMarkerSyncConn   (UINT pin, DSPHR_MARKERTYPE	markerType, SYNCBUS_LINE line );
    void                  ShadowNominal         (UINT pin, bool nominal);
    void                  ShadowPinNumber       (UINT pin, int pinNumber) {m_shadow.SetPinNumber (pin + 1, pinNumber);}
    int                   GetPinNumber          (UINT pin) {return m_shadow.GetPinNumber(pin);}
    double                GetFrequency          (DSPHR_DDSTYPE dds); 
    bool                  GetRunning            (UINT pin);
    char*                 GetWaveform           (UINT pin);
    int                   GetWaveformNum        (UINT pin);
    int                   GetMarkerPatternNum   (UINT pin);
    unsigned int         GetPoints             (UINT pin);
    float                 GetGain               (UINT pin);
    DSPHR_GDT_INT_CLOCK	  GetDDSClock			(UINT pin);
    DSPHR_CLOCKSELECT     GetClock              (UINT pin);
    AWGHR_RANGETYPE       GetRange              (UINT pin);
    AWGHR_FILTERTYPE      GetFilter             (UINT pin);
    AWGHR_CONNECTIONTYPE  GetConnection         (UINT pin);
    DSPHR_MARKERTYPE      GetMarker             (UINT pin);
    bool                  GetNominal            (UINT pin);
	//sboyajya SPR 136066: This function needs to initialize hardware status address for AWGHR board.
	void SetHardwareStatusAddress (char* in, BOOL initialize);

  private:
    StiAwgHRCalibration   m_calibration;
    StiAwgHRShadow        m_shadow;
};



//---------------------------------------------------------------------------------------------------------------------
// DIGHR CLASSES
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// StiDigHRCalibration
//---------------------------------------------------------------------------------------------------------------------
class INVENTORY_API StiDigHRCalibration : public CObject
{
  public:                   
                          StiDigHRCalibration   ();
                          StiDigHRCalibration   (const StiDigHRCalibration&);
    virtual               ~StiDigHRCalibration  ();

    StiDigHRCalibration&  operator =            (const StiDigHRCalibration&);
    void                  Serialize             (CArchive& ar);
    void                  SerializeTextOut      (CStdioFile& outFile);
    int                   SerializeTextIn       (CStdioFile& inFile);
    double                GetOffsetGain         (UINT pin) const;
    double                GetMeasureOffset      (UINT pin, UINT range, UINT filter, UINT connection) const; 
    double                GetMeasureGain        (UINT pin, UINT range, UINT filter, UINT connection) const; 
    void                  SetOffsetGain         (UINT pin, double value);
    void                  SetMeasureOffset      (UINT pin, UINT range, UINT filter, UINT connection, double value);
    void                  SetMeasureGain        (UINT pin, UINT range, UINT filter, UINT connection, double value);

  private:
    CalFactor             m_offset[DIGHR_CHANS_PER_SLOT];
    CalFactor             m_measure[DIGHR_CHANS_PER_SLOT][DIGHR_CAL_RANGES][DIGHR_CAL_FILTERS][DIGHR_CAL_CONNECTIONS];
};


//---------------------------------------------------------------------------------------------------------------------
// StiDigHRShadow
//---------------------------------------------------------------------------------------------------------------------
class INVENTORY_API StiDigHRShadow : public CObject
{
  public:                   
                          StiDigHRShadow        ();
                          StiDigHRShadow        (const StiDigHRShadow&);
    virtual               ~StiDigHRShadow       ();
    StiDigHRShadow&       operator =            (const StiDigHRShadow&);
    void                  SetupHardwareStatus   (char* ptr, BOOL initialize);
    DigHRHardwareStatus*  GetHs                 (void);
    void                  SetFrequency          (DSPHR_DDSTYPE dds, double frequency);
    void                  SetMode               (DSPHR_PCLOCKMODE mode);
    void                  SetRunning            (UINT pin, DSP_RUN_STATE running);
    void                  SetPoints             (UINT pin, unsigned int points);
    void                  SetOffset             (UINT pin, float offset);
    void                  SetClock              (UINT pin, DSPHR_CLOCKSELECT clock);
    void                  SetRange              (UINT pin, DIGHR_RANGETYPE range);
    void                  SetFilter             (UINT pin, DIGHR_FILTERTYPE filter);
    void                  SetConnection         (UINT pin, DIGHR_CONNECTIONTYPE connection);
    void                  SetTrigger            (UINT pin, DSPHR_TRIGGERSRC trigger);
    void                  SetMarker             (UINT pin, DSPHR_MARKERTYPE marker);
    void                  SetNominal            (UINT pin, bool nominal);
    void                  SetStartTime          (UINT pin, timeval start_time);
    void                  SetPinNumber          (UINT pin, int pinNumber);
    int                   GetPinNumber          (UINT pin);
    void                  SetTestState          (UINT pin, DigHRChannelState* testState);

  private:
    DigHRHardwareStatus*  m_hs;
    DigHRHardwareStatus   m_altHs;
    DigHRChannelState*    m_testState;
    UINT testPin;
};

//---------------------------------------------------------------------------------------------------------------------
// StiDigHRBoard
//---------------------------------------------------------------------------------------------------------------------
class INVENTORY_API StiDigHRBoard : public StiTestHeadBoard
{
  public:                   
                          StiDigHRBoard         ();
                          StiDigHRBoard         (const StiDigHRBoard&);
    virtual               ~StiDigHRBoard        ();
    StiDigHRBoard&        operator =            (const StiDigHRBoard&);
    void                  CopyCalFactors        (StiTestHeadBoard* testHeadBoard);
    void                  Serialize             (CArchive& ar);
    void                  SerializeCal          (CArchive& ar);
    void                  SerializeCalTextOut   (CStdioFile& outFile);
    int                   SerializeCalTextIn    (CStdioFile& inFile);
    StiDigHRCalibration*  GetCalibration        (void);
    DigHRHardwareStatus*  GetHs                 (void);
    void                  ShadowFrequency       (DSPHR_DDSTYPE dds, double frequency);
    void                  ShadowMode            (DSPHR_PCLOCKMODE mode);
    void                  ShadowRunning         (UINT pin, DSP_RUN_STATE running);
    void                  ShadowPoints          (UINT pin, unsigned int points);
    void                  ShadowOffset          (UINT pin, float offset);
    void                  ShadowClock           (UINT pin, DSPHR_CLOCKSELECT clock);
    void                  ShadowRange           (UINT pin, DIGHR_RANGETYPE range);
    void                  ShadowFilter          (UINT pin, DIGHR_FILTERTYPE filter);
    void                  ShadowConnection      (UINT pin, DIGHR_CONNECTIONTYPE connection);
    void                  ShadowTrigger         (UINT pin, DSPHR_TRIGGERSRC trigger);
    void                  ShadowMarker          (UINT pin, DSPHR_MARKERTYPE marker);
    void                  ShadowNominal         (UINT pin, bool nominal);
    void                  ShadowStartTime       (UINT pin, timeval start_time);
    void                  ShadowPinNumber       (UINT pin, int pinNumber) {m_shadow.SetPinNumber (pin + 1, pinNumber);}
    int                   GetPinNumber          (UINT pin) {return m_shadow.GetPinNumber(pin);}
    double                GetChannelFrequency   (UINT pin); 
    unsigned int         GetPoints             (UINT pin);
    DSPHR_CLOCKSELECT     GetClock              (UINT pin);
    DIGHR_RANGETYPE       GetRange              (UINT pin);
    DIGHR_FILTERTYPE      GetFilter             (UINT pin);
    DIGHR_CONNECTIONTYPE  GetConnection         (UINT pin);
    bool                  GetNominal            (UINT pin);
    timeval               GetStartTime          (UINT pin);
    ULONG                 AddWaveform           (UINT                 pin, 
                                                 const char           *name,
                                                 ULONG                points);
    void                  ClearWaveforms        (UINT                 pin);
    short                 GetWaveform           (UINT                 pin, 
                                                 const char*          name);
    char*                 GetWaveformName       (UINT                 pin,
                                                 short                index)        { return m_waveform[pin-1][index].name; }
    ULONG                 GetWaveformPoints     (UINT                 pin,
                                                 short                index)        { return m_waveform[pin-1][index].points; }
    ULONG                 GetWaveformAddress    (UINT                 pin,
                                                 short                index)        { return m_waveform[pin-1][index].address; }
    short                 GetWaveforms          (UINT                 pin)          { return m_waveforms[pin-1]; }
    
    void SetTestState (UINT pin, DigHRChannelState* testState );    
    void SetHardwareStatusAddress(char* ptr, BOOL initialize);
    
  private:
    StiDigHRCalibration   m_calibration;
    StiDigHRShadow        m_shadow;
    DigHrWaveform*        m_waveform[DIGHR_CHANS_PER_SLOT];
    short                 m_waveforms[DIGHR_CHANS_PER_SLOT];
    ULONG                 m_waveform_next_address[DIGHR_CHANS_PER_SLOT];
};

//---------------------------------------------------------------------------------------------------------------------
// StiDspHRBoard
//---------------------------------------------------------------------------------------------------------------------
// We have this just because is defined at InstrumentConfig.cpp
//---------------------------------------------------------------------------------------------------------------------
class INVENTORY_API StiDspHRBoard : public StiTestHeadBoard
{
};



#endif // __cplusplus

#endif
