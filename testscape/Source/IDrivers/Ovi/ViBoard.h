//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// VI 16 and OVI board status and calibration information.
//---------------------------------------------------------------------------

#ifndef ViBoard_h
#define ViBoard_h

#include "TestHeadBoard.h"
#include "ViFifo.h"
#include "ViBoardEnums.h"

#define OVI_PINS 8
#define VI16_PINS 16

#define VI_MEASURE_TAG unsigned short
#define VI_INVALID_MEASURE_TAG 0xFFFF

#define VI_RANGE_MAX VI_RANGE_AUTO

#define VI_FIFO_SIZE            4096

// Compatibility defines.
#define OVI_RANGE_16V           VI_RANGE_16V
#define OVI_RANGE_0V            VI_RANGE_0V
#define OVI_RANGE_1A            VI_RANGE_1A
#define OVI_RANGE_50MA          VI_RANGE_50MA
#define OVI_RANGE_5MA           VI_RANGE_5MA
#define OVI_RANGE_500UA         VI_RANGE_500UA
#define OVI_RANGE_50UA          VI_RANGE_50UA
#define OVI_RANGE_5UA           VI_RANGE_5UA
#define OVI_RANGE_AUTO          VI_RANGE_AUTO
#define OVI_RANGES              VI_RANGES
    
#define OVI_MODE_VOLTAGE        VI_MODE_VOLTAGE
#define OVI_MODE_CURRENT        VI_MODE_CURRENT
#define OVI_MODE_DIFFERENTIAL   VI_MODE_DIFFERENTIAL
#define OVI_CHANNEL_MODE        VI_CHANNEL_MODE

#define	OVI_RELAY_OPEN          VI_RELAY_OPEN
#define	OVI_RELAY_CLOSE         VI_RELAY_CLOSE
#define OVI_RELAY_COMMAND       VI_RELAY_COMMAND

#define	OVI_RELAY_FORCE         VI_RELAY_FORCE    
#define	OVI_RELAY_SENSE         VI_RELAY_SENSE
#define	OVI_RELAY_CALIBRATION   VI_RELAY_CALIBRATION
#define	OVI_RELAY_CBITS         VI_RELAY_CBITS
#define	OVI_RELAY_MOD           VI_RELAY_MOD
#define	OVI_RELAY_MOD_GS        VI_RELAY_MOD_GS
#define	OVI_RELAY_OUTPUT        VI_RELAY_OUTPUT
#define OVI_RELAY_SET           VI_RELAY_SET

#define	OVI_LOBAND              VI_LOBAND
#define	OVI_HIBAND              VI_HIBAND
#define	OVI_BAND_DEFAULT        VI_BAND_DEFAULT
#define OVI_CONTROL_MODE        VI_CONTROL_MODE
    
#define OVISTATUS_OK            VISTATUS_OK      
#define OVISTATUS_WARNING       VISTATUS_WARNING 
#define OVISTATUS_ERROR         VISTATUS_ERROR   
#define OVISTATUS               VISTATUS
                                             
#define OVI_ALARM_NONE          VI_ALARM_NONE    
#define OVI_ALARM_POSITIVE      VI_ALARM_POSITIVE
#define OVI_ALARM_NEGATIVE      VI_ALARM_NEGATIVE
#define OVI_ALARM_BOTH          VI_ALARM_BOTH    
#define OVI_ALARM_STATE         VI_ALARM_STATE
                                             
#define OVI_INTERNAL            VI_INTERNAL      
#define OVI_ASYNC_TRIGGER       VI_ASYNC_TRIGGER 
#define OVI_SYNC                VI_SYNC          
#define OVI_MEASURE_MODE        VI_MEASURE_MODE
                                             
#define OVI_LOCAL               VI_LOCAL         
#define OVI_REMOTE              VI_REMOTE        
#define OVI_VM                  VI_VM            
#define OVI_CONNECTION_MODE     VI_CONNECTION_MODE

#define	OVI_CHAN1               VI_CHAN1
#define	OVI_CHAN2               VI_CHAN2
#define	OVI_CHAN3               VI_CHAN3
#define	OVI_CHAN4               VI_CHAN4
#define	OVI_CHAN5               VI_CHAN5
#define	OVI_CHAN6               VI_CHAN6
#define	OVI_CHAN7               VI_CHAN7
#define	OVI_CHAN8               VI_CHAN8
#define OVI_CHANNEL             VI_CHANNEL

// 50uA and 5uA gains are based on the 5mA measurements.  However, this must be adjusted by the
// Ratio of the current sense resisters. SPR: 115076, Brian Hunter
#define VI_CHAN_LOW_I_GAIN_ADJ  (10110.0 / 9992.4)

#ifdef __cplusplus // Required for compatibility with Solaris

struct ViModeParms
{
    double              m_forceDac   ;
    double              m_clampADac  ;
    double              m_clampBDac  ;
    VI_RANGES           m_range      ;
    VI_RANGES           m_clampRange ;
    VI_CONTROL_MODE     m_bandWidth  ;
};

struct ViChannelState
{
    double              m_forceDac   ;
    double              m_clampADac  ;
    double              m_clampBDac  ;
    double              m_lastMeasure;
    double              m_lastVoltageMeasure;
    double              m_lastCurrentMeasure;
    double              m_measurePeriod;
    double              m_lastMeasurePeriod;
    int                 m_averageCount;
    int                 m_measureSamples;
    BOOL                m_gated      ;
    BOOL                m_isGating   ;
    VI_RANGES           m_range      ;
    VI_RANGES           m_clampRange ;
    VI_RANGES           m_measureRange;
    VI_RANGES           m_currentMeasureRange; 
    VI_RANGES           m_lastMeasureRange;
    VI_RANGES           m_lastVoltageMeasureRange;
    VI_RANGES           m_lastCurrentMeasureRange;
    VI_CHANNEL_MODE     m_measureMode;
    VI_CHANNEL_MODE     m_lastMeasureMode;
    VI_CHANNEL_MODE     m_mode      ;
    VI_CONTROL_MODE     m_bandWidth ;
    VI_CONNECTION_MODE  m_connection;
    VI_CONNECTION_MODE  m_analogConnection;
    OVI_MODULATION      m_modulation;
    VI_SWITCH_MODE      m_switchMode;
    VI_MEASURE_MODE     m_measureSetupMode;
    BOOL                m_measureIsSetup;
    int                 m_adjustCurrentClamps;  // 1 up, -1 down, 0 not.
    SYNCBUS_LINE        m_syncbusLine;
    VI_ALARM_STATE      m_clampAlarms;
    BOOL                m_clampAlarmPlus;
    BOOL                m_clampAlarmMinus;
    BOOL                m_temperatureAlarms;
    VI_RELAY_COMMAND    m_relays [VI_RELAY_ANALOG_SWITCH + 1];
    VI_CHANNEL_MODE     m_modeIndex;
    ViModeParms         m_modeParms[VI_MODE_DIFFERENTIAL];
    VI_CHANNEL_MODE     m_measureModeIndex;
    VI_RANGES           m_measureRanges[VI_MODE_DIFFERENTIAL + 1];
    double              m_adjustedFromClampADac  ;
    double              m_adjustedFromClampBDac  ;
    VI_RANGES           m_adjustedFromClampRange ;
    int                 m_analogForceLine;
    int                 m_analogSenseLine;
    VI_RELAY_COMMAND    m_localGroundSense;
    BOOL                m_isVi16B;
    BOOL                m_vi16BExtended;
    double              m_boardTemperature;
    int                 m_FIFOCount;
    int                 m_samplesReadFromFIFO;
    int                 m_pinNumber; // Envision resource number;
};

#define VI16_HS_KEY 0x13579BDF
#define OVI_HS_KEY 0x13579BDF
struct ViHardwareStatus
{
    int m_key;
    BOOL            m_isVi16B;
    BOOL            m_vi16BExtended;
    ViChannelState  channelStatus[VI16_PINS];
};

class INVENTORY_API StiViShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    StiViShadow ();
    StiViShadow (const StiViShadow&);
    StiViShadow& operator = (const StiViShadow&);
    virtual ~StiViShadow ();

          ViChannelState* GetChannelStatePtr (UINT pin);
    BOOL IsStateChanged (UINT pin, VI_CHANNEL_MODE mode, double clampHi, double clampLo, VI_RANGES fRange, VI_RANGES clampRange, VI_CONTROL_MODE bandWidth);
    void SetGating      (UINT pin, BOOL isGating);
    void SetChannel     (UINT pin, double force, double clampHi, double clampLo, VI_CONTROL_MODE m_bandWidth);
    void SetRange       (UINT pin, VI_RANGES range, VI_RANGES clampRange, VI_CHANNEL_MODE mode);
    void SetRelay       (UINT pin, VI_RELAY_SET set, VI_RELAY_COMMAND command);
    void SetConnection  (UINT pin, VI_CONNECTION_MODE connection, VI_SWITCH_MODE switchMode);
    void SetModulation  (UINT pin, OVI_MODULATION     modulation);
    void SetAnalogConnection (UINT pin, VI_CONNECTION_MODE connection);
    void SetSetMeasure  (UINT pin, VI_CHANNEL_MODE mode, VI_RANGES range);
	void SetMeasureSetup(UINT pin, int measureSamples, double period, VI_MEASURE_MODE mode, SYNCBUS_LINE line);
    void SetMeasure     (UINT pin, double measuredValue, VI_RANGES range, VI_CHANNEL_MODE mode, int average);
    void SetAdjustCurrentClamps (UINT pin, BOOL adjustCurrentClamps);
    void SetClampAlarms (UINT pin, VI_ALARM_STATE alarm);
    void SetBoardTemperature  (double temperature);
    void SetFIFOCount   (int count);
    int GetFIFOCount   (UINT chan) const; //SPR114552_DROTH
    void IncrementSamplesReadFromFIFO (void);
    void ClearSamplesReadFromFIFO     (void);
    void SetTemperatureAlarms (UINT pin, BOOL alarm);
    void SwitchModeIndex (UINT pin);
    void SwitchMeasureModeIndex (UINT pin);
    void SetVi16BExtended (BOOL extended);
    void SetABRelays    (STEPREG relays);
    void SetGSRelays    (STEPREG relays);
    void SetVi16B       (BOOL b);
    void SetPinNumber   (UINT pin, int pinNumber);
    VI_CONTROL_MODE GetBandWidth (UINT pin) const;
    VI_CHANNEL_MODE GetMode (UINT pin) const;
    VI_CHANNEL_MODE GetMeasureMode (UINT pin) const;
    VI_SWITCH_MODE  GetSwitchMode (UINT pin) const;
    VI_RANGES GetMeasureRange (UINT pin) const;
    VI_RANGES GetClampRange (UINT pin) const;
    VI_RANGES GetAdjustedFromClampRange (UINT pin) const;
    VI_RANGES GetRange  (UINT pin) const;
	OVI_MODULATION GetModulation (UINT pin) const;
	VI_CONNECTION_MODE GetConnection (UINT pin) const;
    double GetForceDac  (UINT pin) const;
    double GetClampADac (UINT pin) const;
    double GetClampBDac (UINT pin) const;
    double GetAdjustedFromClampADac (UINT pin) const;
    double GetAdjustedFromClampBDac (UINT pin) const;
    BOOL  AreCurrentClampsAdjusted (UINT pin) const;
    int  GetPinNumber       (UINT pin) const;
    BOOL GetVi16BExtended   (void) const;

    BOOL   GetGated     (UINT pin) const;
    void   SetGated     (UINT pin, BOOL in);
    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
    ViHardwareStatus* GetHs (void);
    ViChannelState* GetChannelPtr(UINT pin);
    void SetTestState (UINT pin, ViChannelState* testState);
    const ViChannelState& GetChannel(UINT pin) const;
private:
    ViHardwareStatus* m_hs;        // Shared memory.
    ViChannelState* m_testState;
    UINT testPin;
    ViHardwareStatus m_altHs;
};

class INVENTORY_API Point2D
{
public:
	Point2D() { x = 0.0; y = 0.0; }
	Point2D( double _x, double _y ) { x = _x;  y = _y; }
	Point2D( const Point2D &p ) { *this = p; }
	~Point2D() {}

	Point2D& operator=( const Point2D &p ) {
		x = p.x;
		y = p.y;
		return *this;
	}
	
	bool operator==( const Point2D &p ) const {
		if ( x == p.x  &&  y == p.y )
			return true;
		else
			return false;
	}

	bool operator<( const Point2D &p ) const { return (y < p.y); }
	static bool AbsLessThan( const Point2D &a, const Point2D &b );

	double x;
	double y;
};

#include <vector>
using std::vector;

class INVENTORY_API Plot2D : public vector<Point2D>
{
public:
	Plot2D() {}
	Plot2D( unsigned int sz );
	Plot2D( const Plot2D &pl );
	~Plot2D() {}

	Plot2D& operator=( const Plot2D &pl ) ;

	double InterpolateLinear( double x ) const;
};

INVENTORY_API bool AbsLessThan( double a, double b );

typedef vector<double> DoubleArr;

typedef enum {	// when adding new modes use different bits for them
	VI_V_STD_ACCURACY = 0,
	VI_V_HI_ACCURACY = 1
} VI_CAL_MODE;


class INVENTORY_API StiViCalibration : public CObject
{
public:										
	void AssignUForcePoints( int pin, int range, const Plot2D &p ) { m_UForceCal[pin][range] = p; }
	double AdjustUForceValue( int pin, int range, double &val ) const { return val = m_UForceCal[pin][range].InterpolateLinear(val); }

	void AssignUMeasurePoints( int pin, int range, const Plot2D &p ) { m_UMeasureCal[pin][range] = p; }
	double AdjustUMeasureValue( int pin, int range, double &val ) const { return val = m_UMeasureCal[pin][range].InterpolateLinear(val); }

	//-------------------- 'get' or 'set' functions--------------
	void SetVCalMode( VI_CAL_MODE mode ) { m_CalMode = mode; }
	VI_CAL_MODE GetVCalMode() const { return m_CalMode; }

	void SetVCalPnts( const DoubleArr &p ) { m_darrCalPoints = p; }
	const DoubleArr& GetVCalPnts() const { return m_darrCalPoints; }

    double GetForceGain     (int pin, int range) const {return m_forceSet[pin][range].gain;}
    void SetForceGain       (int pin, int range, double value) {m_forceSet[pin][range].gain = value;}
    double GetForceOffset   (int pin, int range) const {return m_forceSet[pin][range].offset;}
    void SetForceOffset     (int pin, int range, double value) {m_forceSet[pin][range].offset = value;}
    double GetMeasureGain   (int pin, int range) const {return m_measureSet[pin][range].gain;}
    void SetMeasureGain     (int pin, int range, double value) {m_measureSet[pin][range].gain = value;}
    double GetMeasureOffset (int pin, int range) const {return m_measureSet[pin][range].offset;}
    void SetMeasureOffset   (int pin, int range, double value) {m_measureSet[pin][range].offset = value;}
    double GetDifferentialGain   (int pin1, int pin2, int range) const {return m_differentialSet [pin1][pin2][range].gain;}
    void SetDifferentialGain     (int pin1, int pin2, int range, double value) {m_differentialSet[pin1][pin2][range].gain = value;}
    double GetDifferentialOffset (int pin1, int pin2, int range) const {return m_differentialSet [pin1][pin2][range].offset;}
    void SetDifferentialOffset   (int pin1, int pin2, int range, double value) {m_differentialSet[pin1][pin2][range].offset = value;}
    STEPREG GetCMRDac       (int pin) const {return m_cmrDac[pin];}
    void    SetCMRDac       (int pin, STEPREG value) {m_cmrDac[pin] = value;}

    StiViCalibration ();
    StiViCalibration (const StiViCalibration&);
    StiViCalibration& operator = (const StiViCalibration&);
    virtual ~StiViCalibration ();

	// Serialization support items
	void Serialize(CArchive& ar);
	void Serialize(CArchive& ar, BOOL Vi16B);
	void SerializeTextOut(CStdioFile& outFile);
	int SerializeTextIn(CStdioFile& inFile);
    static int StringToRangeEnum (const char * string);
	const unsigned short m_iNumUranges;	// = VI_RANGE_1A

	Plot2D		m_UForceCal[VI16_PINS][VI_RANGE_1A];
	Plot2D		m_UMeasureCal[VI16_PINS][VI_RANGE_1A];
private:
	VI_CAL_MODE	m_CalMode;
	DoubleArr	m_darrCalPoints;
    STEPREG     m_cmrDac     [VI16_PINS]; // VI16B only
    CalFactor   m_forceSet   [VI16_PINS][VI_RANGE_MAX];
    CalFactor   m_measureSet [VI16_PINS][VI_RANGE_MAX];
    CalFactor   m_differentialSet [VI16_PINS][VI16_PINS][VI_RANGE_0V];
};

class INVENTORY_API StiViBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    const StiViShadow& GetShadow (void) const {return m_shadow;}
          StiViShadow& ModShadow (void)       {return m_shadow;}
    StiViBoard (UINT numberOfChannels, BOOL isVi16B = FALSE);
    StiViBoard (const StiViBoard&);
    StiViBoard& operator = (const StiViBoard&);
    virtual ~StiViBoard ();

	// Serialization support items
	void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);
    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    void ResetRegisterShadow    (void);  
    BOOL IsRegisterIllegal      (UINT address);
    BOOL IsRegisterNoShadow     (UINT address);
    BOOL IsRegisterMustShadow   (UINT address);
    void ShadowGating(UINT pin, BOOL isGating) {m_shadow.SetGating(pin, isGating);}
    BOOL IsStateChanged(UINT pin, VI_CHANNEL_MODE mode, double clampHi, double clampLo, VI_RANGES fRange, VI_RANGES clampRange, VI_CONTROL_MODE bandWidth)
                      {return m_shadow.IsStateChanged(pin, mode, clampHi, clampLo, fRange, clampRange, bandWidth);}
    void ShadowChannel(UINT pin, double force, double clampHi, double clampLo, VI_CONTROL_MODE mode)
                      {m_shadow.SetChannel(pin, force, clampHi, clampLo, mode);}
    void ShadowMeasure(UINT pin, double measureValue, VI_RANGES range, VI_CHANNEL_MODE mode, int average) 
                      {m_shadow.SetMeasure(pin, measureValue, range, mode, average);}
    void ShadowRange (UINT pin, VI_RANGES range, VI_RANGES clampRange, VI_CHANNEL_MODE mode) 
                      {m_shadow.SetRange(pin, range, clampRange, mode);}
    void ShadowRelay (UINT pin, VI_RELAY_SET set, VI_RELAY_COMMAND command) {m_shadow.SetRelay(pin, set, command);}
    void ShadowConnection (UINT pin, VI_CONNECTION_MODE connection, VI_SWITCH_MODE switchMode) 
                      {m_shadow.SetConnection(pin, connection, switchMode);}
    void ShadowModulation (UINT pin, OVI_MODULATION     modulation) {m_shadow.SetModulation(pin, modulation);}
    void ShadowAnalogConnection (UINT pin, VI_CONNECTION_MODE connection) {m_shadow.SetAnalogConnection(pin, connection);}
    void ShadowSetMeasure  (UINT pin, VI_CHANNEL_MODE mode, VI_RANGES range)
                      {m_shadow.SetSetMeasure(pin, mode, range);}
    void ShadowAdjustCurrentClamps (UINT pin, int adjustCurrentClamps) {m_shadow.SetAdjustCurrentClamps(pin, adjustCurrentClamps);}
    void ShadowMeasureSetup(UINT pin, int measureSamples, double period, VI_MEASURE_MODE mode, SYNCBUS_LINE line) 
                      {m_shadow.SetMeasureSetup(pin, measureSamples, period, mode, line);}
    void ShadowBoardTemperature (double temperature) {m_shadow.SetBoardTemperature (temperature);}
    void ShadowFIFOCount (int count) {m_shadow.SetFIFOCount (count);}
    void ShadowClearReadCount (void) {m_shadow.ClearSamplesReadFromFIFO ();}
    void ShadowIncrementReadCount (void) {m_shadow.IncrementSamplesReadFromFIFO ();}
    void ShadowClampAlarms (UINT pin, VI_ALARM_STATE alarm) {m_shadow.SetClampAlarms(pin, alarm);}
    void ShadowTemperatureAlarms (UINT pin, BOOL alarm) {m_shadow.SetTemperatureAlarms (pin, alarm);}
    void ShadowVi16BExtended (BOOL extended) {m_shadow.SetVi16BExtended (extended);}
    void ShadowABRelays (STEPREG relays) {m_shadow.SetABRelays (relays);}
    void ShadowGSRelays (STEPREG relays) {m_shadow.SetGSRelays (relays);}
    void ShadowPinNumber(UINT pin, int pinNumber) {m_shadow.SetPinNumber (pin, pinNumber);}

    BOOL GetGated (UINT pin) const {return m_shadow.GetGated(pin);}
    void SetGated (UINT pin, BOOL in) {m_shadow.SetGated(pin, in);}
    VI_CONNECTION_MODE GetConnection (UINT pin) {return m_shadow.GetConnection (pin);}
    VI_CONTROL_MODE GetBandWidth (UINT pin) {return m_shadow.GetBandWidth (pin);}
    BOOL GetVi16BExtended (void) {return m_shadow.GetVi16BExtended ();}
    StiViCalibration* GetCalibration (void) {return &m_calibration;}
    StiViCalibration* GetCalibrationBExtended (void) {return &m_calibrationBExtended;}
    ViHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
    UINT GetNumberOfChannels (void) const {return m_numberOfChannels;}
    UINT IsVi16B (void) const {return m_isVi16B;}
    static VI_RANGES RangeFromString (const char* rangeString);
    BOOL AddMeasureTag (UINT sequenceTag);
    BOOL AddMeasureTag (UINT pin, UINT diffPin, VI_CHANNEL_MODE mode, VI_RANGES range, int samples);
    VI_MEASURE_TAG GetNextMeasureTag ();
    void ResetMeasureTags ();
    void SetFirstSequenceSetFlag(UINT pin, BOOL setInSequence);
    BOOL GetFirstSequenceSetFlag(UINT pin);
    BOOL SetupSequenceRegisterShadow (void);                               
    int  GetSetupSampleCount (void) const {return m_setupSampleCount;}
    void SetSetupSampleCount (int in) {m_setupSampleCount = in;}
    BOOL SaveFifoValue (STEPREG fifoValue);
    STEPREG GetNextFifoValue ();
    void ResetFifoQueue ();
    int  GetFifoQueueCount (void) const {return m_fifoCount;}
private:
    UINT AddToMeasurePointer (UINT pointer, UINT increment);
    UINT m_numberOfChannels;
    UINT m_isVi16B;
    StiViShadow m_shadow;
    StiViCalibration m_calibration;
    StiViCalibration m_calibrationBExtended;
    int  m_setupSampleCount;
    UINT m_measureStart;
    UINT m_measureEnd;
    VI_MEASURE_TAG m_measureTags[VI_FIFO_SIZE];
    BOOL m_firstSequenceSetFlag[VI16_PINS];
    int  m_fifoCount;
    UINT m_fifoStart;
    UINT m_fifoEnd;
    STEPREG m_fifoQueue [VI_FIFO_SIZE];
};

#endif // __cplusplus

#endif
