//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// HVVI board status and calibration information.
//---------------------------------------------------------------------------

#ifndef HvviBoard_H
#define HvviBoard_H

#include "TestHeadBoard.h"
#include "ViFifo.h"

#define HVVI_PINS 8

#define HVVI_MEASURE_TAG unsigned short
#define HVVI_INVALID_MEASURE_TAG 0xFFFF

#define HVVI_MAX_VOLTAGE     100.0 // 100V
#define HVVI_MAX_CURRENT   	 0.5   // 0.5A

typedef enum
{
	HVVI_CHAN1 = 1,
	HVVI_CHAN2,
	HVVI_CHAN3,
	HVVI_CHAN4,
	HVVI_CHAN5,
	HVVI_CHAN6,
	HVVI_CHAN7,
	HVVI_CHAN8
}   HVVI_CHANNEL;

typedef enum
{
    HVVI_RANGE_100V = 0,				//	0
    HVVI_RANGE_X50_MOD_POS,
    HVVI_RANGE_X50_MOD_NEG,
    HVVI_RANGE_X5_MOD_POS,
    HVVI_RANGE_X5_MOD_NEG,
    HVVI_RANGE_50V,						//	5
    HVVI_RANGE_25V,
    HVVI_RANGE_10V,
    HVVI_RANGE_5V,
    HVVI_RANGE_2P5V,
    HVVI_RANGE_500MA,					//	10
    HVVI_RANGE_50MA,
    HVVI_RANGE_5MA,
    HVVI_RANGE_500UA,
    HVVI_RANGE_50UA,
    HVVI_RANGE_5UA,						//	15
    HVVI_RANGE_AUTO,
    HVVI_RANGE_NO_CHANGE
}   HVVI_RANGES;

const	int	HVVI_RANGE_MAX 		   =  HVVI_RANGE_AUTO;
const 	int	HVVI_MEASURE_RANGE_MAX =  HVVI_RANGE_AUTO + 10;	//	need 10 more entries for parallel ADCs even though 
															//	HVVI_RANGE_X50_MOD_POS, HVVI_RANGE_X50_MOD_POS, 
															//	HVVI_RANGE_X5_MOD_POS and HVVI_RANGE_X5_MOD_NEG are not 
															//	to be used
typedef enum
{
    HVVI_MODE_VOLTAGE = 0,
    HVVI_MODE_CURRENT,
    HVVI_MODE_DIFFERENTIAL,
    HVVI_MODE_POS_RAIL,
    HVVI_MODE_NEG_RAIL
}   HVVI_CHANNEL_MODE;

typedef enum
{
	HVVI_INTERNAL = 0,
	HVVI_ASYNC_TRIGGER,
    HVVI_SYNC
}   HVVI_MEASURE_MODE;

typedef enum
{
	HVVI_CPU = 0,
    HVVI_SYNCBUS
}   HVVI_GATE_SOURCE;

typedef enum
{
	HVVI_EDGE = 0,
    HVVI_LEVEL
}   HVVI_GATE_TRIG_MODE;

typedef enum
{
    HVVI_GATEOFF_HIGH_Z = 0,
    HVVI_GATEOFF_LOW_Z  ,
    HVVI_GATEOFF_DEFAULT
}   HVVI_GATEOFF_MODE;

typedef enum
{
    HVVI_GATE_COMMAND_ON = 0,
    HVVI_GATE_COMMAND_OFF_LOW_Z,
    HVVI_GATE_COMMAND_OFF_HIGH_Z
}   HVVI_GATE_COMMAND;

typedef enum
{	
	HVVI_MOD_100V_NORMAL = 0,
	HVVI_MOD_100V_INVERTED,
	HVVI_MOD_10V_NORMAL,
	HVVI_MOD_10V_INVERTED
}   HVVI_MODULATION;

typedef enum
{	
	HVVI_MOD_DUT = 0,
	HVVI_MOD_DGS,
	HVVI_MOD_ABUS3,
	HVVI_MOD_ABUS4,
	HVVI_MOD_DISC
}   HVVI_MODULATION_SOURCE_INCOMPLETE;

typedef enum
{	
	HVVI_MODULATION_DUT = 0,
	HVVI_MODULATION_ABUS,
	HVVI_MODULATION_DISC
}   HVVI_MODULATION_SOURCE;

typedef enum
{
	HVVI_LOCAL = 0,
	HVVI_REMOTE,
    HVVI_VM,
    HVVI_DISCONNECTED
}   HVVI_CONNECTION_MODE;

typedef enum
{
	HVVI_GATE_SWITCH = 0,
	HVVI_HOT_SWITCH
}   HVVI_SWITCH_MODE;

typedef enum
{	
	HVVI_RELAY_OPEN = 0,
	HVVI_RELAY_CLOSE
}   HVVI_RELAY_COMMAND;

typedef enum
{	
	HVVI_RELAY_FORCE = 0,
	HVVI_RELAY_SENSE,
	HVVI_RELAY_CALIBRATION,
	HVVI_RELAY_OUTPUT     // FORCE and SENSE.
}   HVVI_RELAY_SET;

typedef enum
{	
	HVVI_RELAY_MOD_DUT = 0,
	HVVI_RELAY_MOD_DGS,
	HVVI_RELAY_MOD_ANA3,
	HVVI_RELAY_MOD_ANA4
}   HVVI_MOD_RELAY;

typedef enum
{	
	HVVI_RELAY_GS_GND = 0,
	HVVI_RELAY_CAL_GND
}   HVVI_GS_RELAY;

typedef enum
{	
	HVVI_ALARM_NONE = 0,
	HVVI_ALARM_POSITIVE,
	HVVI_ALARM_NEGATIVE,
	HVVI_ALARM_BOTH
}   HVVI_CLAMP_ALARM_STATE;

typedef enum
{	
	HVVI_ALARM_OK = 0,
	HVVI_ALARM_GATE,
	HVVI_ALARM_DUTY,
	HVVI_ALARM_GATE_BOTH
}   HVVI_GATE_ALARM_STATE;

typedef enum
{
	HVVI_RAIL_POSITIVE = 0,	// Positive rails:+120V,  -60V  Force Voltage: -40V .. +100V
	HVVI_RAIL_NEGATIVE,		// Negative rails: +60V, -120V  Force Voltage:-100V ..  +40V
	HVVI_RAIL_BALANCED,		// Balanced rails: +60V,  -60V  Force Voltage: -40V ..  +40V
	HVVI_RAIL_FULL,			// Full rails:    +120V, -120V  Force Voltage:-100V .. +100V
	HVVI_RAIL_AUTO,			// Rails auto change mode
}	HVVI_POWER_RAIL;

#define HVVI_RAIL_MAX HVVI_RAIL_AUTO

// Transient Detect alarm flags state
typedef enum
{
	HVVI_TRANSIENT_ALARM_NONE = 0,
	HVVI_ALARM_TRANSIENT_HIGHLIMIT,
	HVVI_ALARM_TRANSIENT_LOWLIMIT,
	HVVI_TRANSIENT_ALARM_BOTH,
	HVVI_TRANSIENT_STATE_NO_CHANGE
}   HVVI_TRANSIENT_ALARM_STATE;

// Transient Detect limits mode
typedef enum
{
	HVVI_TRANSIENT_TRIP_HIGH = 0, // Transient detection on high boundary
	HVVI_TRANSIENT_TRIP_LOW,      // Transient detection on low boundary
	HVVI_TRANSIENT_TRIP_BOTH,     // Transient detection on both boundaries
	HVVI_TRANSIENT_TRIP_NONE,     // Transient detection disabled
	HVVI_TRANSIENT_TRIP_NO_CHANGE // Transient detection limits mode no change
}   HVVI_TRANSIENT_STATUS;

// Range Full Scale type
typedef enum
{
	HVVI_FULL_SCALE_FORCE = 0,	  		// Force full scale
	HVVI_FULL_SCALE_CLAMP, 		  		// Clamp full scale
	HVVI_FULL_SCALE_MAIN_MEASURE, 		// Main measure full scale
	HVVI_FULL_SCALE_PARALLEL_MEASURE, 	// Parallel measure full scale (only HVVIx)
	HVVI_FULL_SCALE_MAX					// Full scale type maximum value
}   HvviFullScaleType;

typedef struct
{
    double              forceDac  ;
    HVVI_RANGES         range     ;
    double              bandWidth ;
    double              maxPulsePeriod;
}   HvviModeParms;

struct HvviChannelState
{
    double              forceDac   ;
    double              clampHiDac ;
    double              clampLoDac ;
    double              clampVHiDac;
    double              clampVLoDac;
    double              clampIHiDac;
    double              clampILoDac;
    double              lastMeasure;
    double              lastVoltageMeasure;
    double              lastCurrentMeasure;
    double              measurePeriod;
    double              lastMeasurePeriod;
    double              bandWidth  ;
    double              maxPulsePeriod;
    double              pulsePeriod;
    int                 averageCount;
    int                 measureSamples;
    BOOL                gated      ;
    HVVI_RANGES         range      ;
    HVVI_RANGES         clampRange ;
    HVVI_RANGES         iClampRange;
    HVVI_RANGES         vClampRange;
    HVVI_RANGES         measureRange;     // Voltage only.
    HVVI_RANGES         currentMeasureRange; //???
    HVVI_RANGES         lastMeasureRange;
    HVVI_RANGES         lastVoltageMeasureRange;
    HVVI_RANGES         lastCurrentMeasureRange;
    HVVI_CHANNEL_MODE   lastMeasureMode;
    HVVI_CHANNEL_MODE   measureMode;
    HVVI_CHANNEL_MODE   mode      ;
    HVVI_GATE_SOURCE    gateSource;
    HVVI_GATEOFF_MODE   gateOffMode;
    HVVI_GATE_COMMAND   gateCommand;
    HVVI_CONNECTION_MODE connection;
    HVVI_MODULATION     modulation;
    HVVI_MODULATION_SOURCE modulationSource;
    HVVI_SWITCH_MODE    switchMode;
    HVVI_MEASURE_MODE   measureSetupMode;
    BOOL                measureIsSetup;
    SYNCBUS_LINE        measureSyncbusLine;
    HVVI_CLAMP_ALARM_STATE clampAlarms;
    BOOL                clampAlarmPlus;
    BOOL                clampAlarmMinus;
    HVVI_GATE_ALARM_STATE  gateAlarms;
    BOOL                gateAlarm;
    BOOL                dutyAlarm;
    HVVI_CHANNEL_MODE   modeIndex;
    HvviModeParms       modeParms[HVVI_MODE_DIFFERENTIAL];
    HVVI_CHANNEL_MODE   measureModeIndex;
    HVVI_RANGES         measureRanges[HVVI_MODE_DIFFERENTIAL + 1];
    HVVI_RELAY_COMMAND  localGroundSense;
    BOOL                ampMeterCompensation;
    BOOL                highPowerOn;
    double              boardTemperature[3];
    int                 FIFOCount;
    int                 samplesReadFromFIFO;
    HVVI_RELAY_COMMAND  relays [HVVI_RELAY_OUTPUT];
    int                 pinNumber;  // Envision resource number;
    HVVI_POWER_RAIL     rails;  // selected rails (only for HVVIx)
    BOOL                auto_rails; // the flag "rails auto change mode" (only for HVVIx)
    BOOL                rails_changed; // the flag "the rails has been changed" (only for HVVIx)
    BOOL                m_TransientAlarmHigh; // Transient Detect high limit alarm flag (only for HVVIx)
    BOOL                m_TransientAlarmLow;  // Transient Detect low limit alarm flag (only for HVVIx)
    HVVI_TRANSIENT_ALARM_STATE m_TransientAlarms; // Transient Detect alarm flags state (only for HVVIx)
    HVVI_CHANNEL_MODE   m_TransientVImode;    // Transient Detect mode (V or I) (only for HVVIx)
    HVVI_TRANSIENT_STATUS m_TransientLimMode; // Transient Detect limits mode (only for HVVIx)
    double              m_TransientHighLimit; // Transient Detect high limit value (only for HVVIx)
    double              m_TransientLowLimit;  // Transient Detect low limit value (only for HVVIx)
    BOOL                m_TransientEnable;    // Transient Detect enable flag (only for HVVIx)
};

struct HvviGateState
{
    double              onTime ;
    HVVI_GATE_TRIG_MODE triggerMode;
    SYNCBUS_LINE        syncbusLine;
};

#define HVVI_FIFO_SIZE          4096
#define HVVI_BAND_NOCHANGE      0.0
#define HVVI_BAND_DEFAULT       HVVI_BAND_NOCHANGE

#define HVVI_HS_KEY 0xFEFDFCFB

#ifdef __cplusplus // Required for compatibility with CVI

struct HvviHardwareStatus
{
    int m_key;
    HVVI_RELAY_COMMAND modulationRelays [HVVI_RELAY_MOD_ANA4 + 1];
    HVVI_RELAY_COMMAND gsRelays         [HVVI_RELAY_CAL_GND  + 1];
    HvviChannelState channelStatus      [HVVI_PINS];
    HvviGateState gateStatus;
};

class INVENTORY_API StiHvviShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    BOOL IsStateChanged (UINT pin, HVVI_CHANNEL_MODE mode, HVVI_RANGES fRange, double bandWidth, BOOL ampMeterCompensation);
    void SetForce       (UINT pin, double force);
    void SetVClamps     (UINT pin, double vClampHi, double vClampLo, HVVI_RANGES vClampRange);
    void SetIClamps     (UINT pin, double iClampHi, double iClampLo, HVVI_RANGES iClampRange);
    void SetBandWidth   (UINT pin, double bandWidth);
    void SetSetMeasure  (UINT pin, HVVI_CHANNEL_MODE mode, HVVI_RANGES range);
    void SetMeasureSetup(UINT pin, int measureSamples, double period, HVVI_MEASURE_MODE mode, SYNCBUS_LINE line);
    void SetMeasure     (UINT pin, double measuredValue, HVVI_RANGES range, HVVI_CHANNEL_MODE mode, int average);
    void SetRange       (UINT pin, HVVI_RANGES range, HVVI_CHANNEL_MODE mode);
    void SetRelay       (UINT pin, HVVI_RELAY_SET set, HVVI_RELAY_COMMAND command);
    void SetGSRelay     (HVVI_GS_RELAY relay,  HVVI_RELAY_COMMAND command);
    void SetModRelay    (HVVI_MOD_RELAY relay, HVVI_RELAY_COMMAND command);
    void SetConnection  (UINT pin, HVVI_CONNECTION_MODE connection, HVVI_SWITCH_MODE switchMode);
    void SetSwitchMode  (UINT pin, HVVI_SWITCH_MODE switchMode);
    void SetModulation  (UINT pin, HVVI_MODULATION_SOURCE source, HVVI_MODULATION mode);
    void SetGateControl (HVVI_GATE_SOURCE source, HVVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line);
    void SetGateTime    (double onTime);
    void SetAmpMeterComp(UINT pin, BOOL comp);
    void SetClampAlarms (UINT pin, HVVI_CLAMP_ALARM_STATE alarm);
    void SetGateAlarms  (UINT pin, HVVI_GATE_ALARM_STATE alarm);
    void SetGateOffMode (UINT pin, HVVI_GATEOFF_MODE mode);
    void SetHighPowerOn (BOOL powerOn);
    void SetBoardTemperature (int thermometer, double temperature);
    void SetFIFOCount   (int count);
    int  GetFIFOCount   (UINT chan) const; //SPR114552_DROTH
    void SetPinNumber   (UINT pin, int pinNumber);
    void IncrementSamplesReadFromFIFO (void);
    void ClearSamplesReadFromFIFO     (void);
    void SetPulseSetup  (UINT pin, double pulsePeriod);
    HVVI_RANGES GetMeasureRange (UINT pin) const;
    HVVI_CHANNEL_MODE GetMeasureMode (UINT pin) const;
    HVVI_RANGES GetIClampRange  (UINT pin) const;
    HVVI_RANGES GetRange        (UINT pin) const;
    HVVI_CHANNEL_MODE GetMode   (UINT pin) const;
    HVVI_SWITCH_MODE GetSwitchMode (UINT pin) const;
    HVVI_GATEOFF_MODE GetGateOffMode (UINT pin) const;
    double GetLastVoltageMeasure(UINT pin) const;
    double GetForce             (UINT pin) const;
    double GetBandWidth         (UINT pin) const;
    double GetIClampHi          (UINT pin) const;
    double GetIClampLo          (UINT pin) const;
    int  GetMeasureSamples      (UINT pin) const;
    int  GetPinNumber           (UINT pin) const;
    BOOL IsAnyMeasureSetupOnBoard (void) const;

    BOOL   GetGated     (UINT pin) const;
    void   SetGated     (UINT pin, BOOL in);
    HVVI_POWER_RAIL GetRails (UINT pin) const; //HVVIx
    void SetRails (UINT pin, HVVI_POWER_RAIL rails); //HVVIx

    void SetTransientDetectAlarms (UINT pin, HVVI_TRANSIENT_ALARM_STATE alarm, HVVI_TRANSIENT_ALARM_STATE mask = HVVI_TRANSIENT_ALARM_BOTH);
    void SetTransientDetect (UINT pin, HVVI_CHANNEL_MODE VImode, HVVI_TRANSIENT_STATUS limMode, double highlimit, double lowlimit, BOOL enable);
    void SetTransientDetectEnable (UINT pin, BOOL enable);
    HVVI_TRANSIENT_STATUS GetTransientLimMode (UINT pin) const;
    double GetTransientHighLimit (UINT pin) const;
    double GetTransientLowLimit (UINT pin) const;
    BOOL GetTransientEnable (UINT pin) const;

    StiHvviShadow ();
    StiHvviShadow (const StiHvviShadow&);
    StiHvviShadow& operator = (const StiHvviShadow&);
    virtual ~StiHvviShadow ();
    // Hardware status structure accessors go here.
    
          HvviChannelState* GetChannelStatePtr (UINT pin);
    const HvviChannelState& GetChannel(UINT pin) const;
    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
    HvviHardwareStatus* GetHs(void);
    void SetTestState (UINT pin, HvviChannelState* testState);
    void SwitchModeIndex (UINT pin);
    void SwitchMeasureModeIndex (UINT pin);
private:
    HvviChannelState* GetChannelPtr(UINT pin);
    HvviHardwareStatus* m_hs;        // Shared memory.
    HvviChannelState* m_testState;
    UINT testPin;
    HvviHardwareStatus m_altHs;
};

class INVENTORY_API StiHvviCalibration : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
	double  GetForceGain     (int pin, int range, int rail = 0) const {return  m_forceSet[rail][pin][range].gain;}
	void    SetForceGain     (int pin, int range, double value, int rail = 0) {m_forceSet[rail][pin][range].gain = value;}
	double  GetForceOffset   (int pin, int range, int rail = 0) const {return  m_forceSet[rail][pin][range].offset;}
	void    SetForceOffset   (int pin, int range, double value, int rail = 0) {m_forceSet[rail][pin][range].offset = value;}
    double  GetMeasureGain   (int pin, int range) const {return  m_measureSet[pin][range].gain;}
    void    SetMeasureGain   (int pin, int range, double value) {m_measureSet[pin][range].gain = value;}
    double  GetMeasureOffset (int pin, int range) const {return  m_measureSet[pin][range].offset;}
    void    SetMeasureOffset (int pin, int range, double value) {m_measureSet[pin][range].offset = value;}
    STEPREG GetLowZOffset    (int pin, int range) const {return  m_lowZOffsetDac [pin][range];}
    void    SetLowZOffset    (int pin, int range, STEPREG value){m_lowZOffsetDac [pin][range] = value;}
    STEPREG GetHighZOffset   (int pin, int range) const {return  m_highZOffsetDac[pin][range];}
    void    SetHighZOffset   (int pin, int range, STEPREG value){m_highZOffsetDac[pin][range] = value;}
    STEPREG GetCMRDac        (int pin) const {return m_cmrDac[pin];}
    void    SetCMRDac        (int pin, STEPREG value) {m_cmrDac[pin] = value;}
    STEPREG GetAnalogCMRDac  (int pinHi, int pinLo) const {return m_analogCmrDac[pinHi][pinLo];}
    void    SetAnalogCMRDac  (int pinHi, int pinLo, STEPREG value) {m_analogCmrDac[pinHi][pinLo] = value;}
    STEPREG GetAnalogSpareDac(void) const {return m_analogSpareDac;}
    void    SetAnalogSpareDac(STEPREG value) {m_analogSpareDac = value;}
    // Transient detect
    double  GetTransientDetectHighGain  (int pin, int range) const {return  m_transientDetectHighSet  [pin][range].gain;}
    void    SetTransientDetectHighGain  (int pin, int range, double value) {m_transientDetectHighSet  [pin][range].gain = value;}
    double  GetTransientDetectHighOffset(int pin, int range) const {return  m_transientDetectHighSet  [pin][range].offset;}
    void    SetTransientDetectHighOffset(int pin, int range, double value) {m_transientDetectHighSet  [pin][range].offset = value;}
    double  GetTransientDetectLowGain  (int pin, int range) const {return  m_transientDetectLowSet  [pin][range].gain;}
    void    SetTransientDetectLowGain  (int pin, int range, double value) {m_transientDetectLowSet  [pin][range].gain = value;}
    double  GetTransientDetectLowOffset(int pin, int range) const {return  m_transientDetectLowSet  [pin][range].offset;}
    void    SetTransientDetectLowOffset(int pin, int range, double value) {m_transientDetectLowSet  [pin][range].offset = value;}

    StiHvviCalibration ();
    StiHvviCalibration (const StiHvviCalibration&);
    StiHvviCalibration& operator = (const StiHvviCalibration&);
    virtual ~StiHvviCalibration ();

    // Serialization support items
    void Serialize(CArchive& ar);
    void SerializeTextOut(CStdioFile& outFile);
    int SerializeTextIn(CStdioFile& inFile);
    static int StringToRangeEnum (const char * string);
    static int StringToRailsEnum (const char * string);
private:
    STEPREG   m_analogSpareDac;
    STEPREG   m_analogCmrDac    [HVVI_PINS][HVVI_PINS];
    STEPREG   m_cmrDac          [HVVI_PINS];
    CalFactor m_forceSet        [HVVI_RAIL_MAX][HVVI_PINS][HVVI_RANGE_MAX];
    CalFactor m_measureSet      [HVVI_PINS][HVVI_MEASURE_RANGE_MAX];
    STEPREG   m_lowZOffsetDac   [HVVI_PINS][HVVI_RANGE_MAX];
    STEPREG   m_highZOffsetDac  [HVVI_PINS][HVVI_RANGE_MAX];
    CalFactor m_transientDetectHighSet [HVVI_PINS][HVVI_RANGE_MAX];
    CalFactor m_transientDetectLowSet  [HVVI_PINS][HVVI_RANGE_MAX];
};

class INVENTORY_API StiHvviBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    const StiHvviShadow& GetShadow (void) const {return m_shadow;}
          StiHvviShadow& ModShadow (void)       {return m_shadow;}
    StiHvviBoard ();
    StiHvviBoard (const StiHvviBoard&);
    StiHvviBoard& operator = (const StiHvviBoard&);
    virtual ~StiHvviBoard ();

    // Serialization support items
    void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);
    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    void ResetRegisterShadow (void);  
    BOOL IsStateChanged(UINT pin, HVVI_CHANNEL_MODE mode, HVVI_RANGES fRange, double bandWidth, BOOL ampMeterCompensation)
                      {return m_shadow.IsStateChanged(pin, mode, fRange, bandWidth, ampMeterCompensation);}
    void ShadowForce  (UINT pin, double force) {m_shadow.SetForce(pin, force);}
    void ShadowVClamps(UINT pin, double vClampHi, double vClampLo, HVVI_RANGES clampRange)
                      {m_shadow.SetVClamps (pin, vClampHi, vClampLo, clampRange);}
    void ShadowIClamps(UINT pin, double iClampHi, double iClampLo, HVVI_RANGES clampRange)
                      {m_shadow.SetIClamps (pin, iClampHi, iClampLo, clampRange);}
    void ShadowBandWidth(UINT pin, double bandWidth)
                      {m_shadow.SetBandWidth(pin, bandWidth);}
    void ShadowMeasure(UINT pin, double measureValue, HVVI_RANGES range, HVVI_CHANNEL_MODE mode, int average) 
                      {m_shadow.SetMeasure(pin, measureValue, range, mode, average);}
    void ShadowRange (UINT pin, HVVI_RANGES range, HVVI_CHANNEL_MODE mode) 
                      {m_shadow.SetRange(pin, range, mode);}
    void ShadowMeasureSetup(UINT pin, int measureSamples, double period, HVVI_MEASURE_MODE mode, SYNCBUS_LINE line) 
                      {m_shadow.SetMeasureSetup(pin, measureSamples, period, mode, line);}
    void ShadowSetMeasure(UINT pin, HVVI_CHANNEL_MODE mode, HVVI_RANGES range) 
                      {m_shadow.SetSetMeasure(pin, mode, range);}
    void ShadowGSRelay (HVVI_GS_RELAY relay,  HVVI_RELAY_COMMAND command) {m_shadow.SetGSRelay (relay, command);}
    void ShadowModRelay(HVVI_MOD_RELAY relay, HVVI_RELAY_COMMAND command) {m_shadow.SetModRelay(relay, command);}
    void ShadowRelay (UINT pin, HVVI_RELAY_SET set, HVVI_RELAY_COMMAND command) {m_shadow.SetRelay(pin, set, command);}
    void ShadowConnection (UINT pin, HVVI_CONNECTION_MODE connection, HVVI_SWITCH_MODE switchMode) 
                      {m_shadow.SetConnection(pin, connection, switchMode);}
    void ShadowSwitchMode (UINT pin, HVVI_SWITCH_MODE switchMode)   {m_shadow.SetSwitchMode(pin, switchMode);}
    void ShadowModulation (UINT pin, HVVI_MODULATION_SOURCE source, HVVI_MODULATION mode) {m_shadow.SetModulation(pin, source, mode);}
    void ShadowGateControl (HVVI_GATE_SOURCE source, HVVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
                      {m_shadow.SetGateControl(source, mode, line);}
    void ShadowGateTime (double onTime) {m_shadow.SetGateTime(onTime);}
    void ShadowAmpMeterComp(UINT pin, BOOL comp) {m_shadow.SetAmpMeterComp(pin, comp);}
    void ShadowClampAlarms (UINT pin, HVVI_CLAMP_ALARM_STATE alarm) {m_shadow.SetClampAlarms(pin, alarm);}
    void ShadowGateAlarms  (UINT pin, HVVI_GATE_ALARM_STATE alarm)  {m_shadow.SetGateAlarms (pin, alarm);}
    void ShadowPulseSetup  (UINT pin, double pulsePeriod)           {m_shadow.SetPulseSetup (pin, pulsePeriod);}
    void ShadowHighPowerOn (BOOL powerOn) {m_shadow.SetHighPowerOn (powerOn);}
    void ShadowBoardTemperature (int thermometer, double temperature) {m_shadow.SetBoardTemperature (thermometer, temperature);}
    void ShadowFIFOCount (int count) {m_shadow.SetFIFOCount (count);}
    void ShadowClearReadCount (void) {m_shadow.ClearSamplesReadFromFIFO ();}
    void ShadowIncrementReadCount (void) {m_shadow.IncrementSamplesReadFromFIFO ();}
    void ShadowPinNumber   (UINT pin, int pinNumber)        {m_shadow.SetPinNumber (pin, pinNumber);}
    void ShadowTransientDetectAlarms (UINT pin, HVVI_TRANSIENT_ALARM_STATE alarm, HVVI_TRANSIENT_ALARM_STATE mask = HVVI_TRANSIENT_ALARM_BOTH)
                                      {m_shadow.SetTransientDetectAlarms(pin, alarm, mask);}
    void ShadowSetTransientDetect (UINT pin, HVVI_CHANNEL_MODE VImode, HVVI_TRANSIENT_STATUS limMode, double highlimit, double lowlimit, BOOL enable)
                                  {m_shadow.SetTransientDetect (pin, VImode, limMode, highlimit, lowlimit, enable);}
    void ShadowSetTransientDetectEnable (UINT pin, BOOL enable)
                                        {m_shadow.SetTransientDetectEnable (pin, enable);}

    void ShadowGateOffMode (UINT pin, HVVI_GATEOFF_MODE mode)  {m_shadow.SetGateOffMode (pin, mode);}
    BOOL GetGated (UINT pin) const {return m_shadow.GetGated(pin);}
    void SetGated (UINT pin, BOOL in) {m_shadow.SetGated(pin, in);}
    StiHvviCalibration* GetCalibration (void) {return &m_calibration;}
    HvviHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
    static HVVI_RANGES RangeFromString (const char* rangeString);
    BOOL AddMeasureTag (UINT sequenceTag);
    BOOL AddMeasureTag (UINT pin, UINT diffPin, HVVI_CHANNEL_MODE mode, HVVI_RANGES range, int samples);
    HVVI_MEASURE_TAG GetNextMeasureTag ();
    void ResetMeasureTags ();
    void DuplicateMeasureTag (void);
    int  GetSetupSampleCount (void) const {return m_setupSampleCount;}
    BOOL SaveFifoValue (STEPREG fifoValue);
    STEPREG GetNextFifoValue ();
    void ResetFifoQueue ();
    int  GetFifoQueueCount (void) const {return m_fifoCount;}
    BOOL IsRegisterIllegal    (UINT address);
    BOOL IsRegisterNoShadow   (UINT address);
    BOOL IsRegisterMustShadow (UINT address);
    bool isPHXTester();
    HVVI_POWER_RAIL GetRails (UINT pin) const {return m_shadow.GetRails(pin);} //HVVIx
    void SetRails (UINT pin, HVVI_POWER_RAIL rails) {m_shadow.SetRails(pin, rails);} //HVVIx
private:
    UINT AddToMeasurePointer (UINT pointer, UINT increment);
    StiHvviShadow m_shadow;
    StiHvviCalibration m_calibration;
    int  m_setupSampleCount;
    UINT m_measureStart;
    UINT m_measureEnd;
    HVVI_MEASURE_TAG m_measureTags[HVVI_FIFO_SIZE];
    int  m_fifoCount;
    UINT m_fifoStart;
    UINT m_fifoEnd;
    STEPREG m_fifoQueue [HVVI_FIFO_SIZE];
};

#endif // __cplusplus

#endif
