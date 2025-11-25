//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// PPVI board status and calibration information.
//---------------------------------------------------------------------------

#ifndef PpviBoard_H
#define PpviBoard_H

#include "TestHeadBoard.h"

#define PPVI_PINS 2

#define PPVI_MEASURE_TAG unsigned short
#define PPVI_INVALID_MEASURE_TAG 0xFFFF

typedef enum
{
	PPVI_CHAN1 = 1,
	PPVI_CHAN2
}   PPVI_CHANNEL;

typedef enum
{
    PPVI_RANGE_100V = 0,
    PPVI_RANGE_X50_MOD_POS,
    PPVI_RANGE_X50_MOD_NEG,
    PPVI_RANGE_X5_MOD_POS,
    PPVI_RANGE_X5_MOD_NEG,
    PPVI_RANGE_50V,
    PPVI_RANGE_25V,
    PPVI_RANGE_10V,
    PPVI_RANGE_5V,
    PPVI_RANGE_2P5V,
    PPVI_RANGE_10A,
    PPVI_RANGE_500MA,
    PPVI_RANGE_50MA,
    PPVI_RANGE_5MA,
    PPVI_RANGE_500UA,
    PPVI_RANGE_50UA,
    PPVI_RANGE_5UA,
    PPVI_RANGE_AUTO,
    PPVI_RANGE_NO_CHANGE
}   PPVI_RANGES;

#define PPVI_RANGE_MAX PPVI_RANGE_AUTO

typedef enum
{
    PPVI_MODE_VOLTAGE = 0,
    PPVI_MODE_CURRENT,
    PPVI_MODE_DIFFERENTIAL,
    PPVI_MODE_VMETER_LS,
    PPVI_MODE_VMETER_HS,
    PPVI_MODE_POS_RAIL,
    PPVI_MODE_NEG_RAIL
}   PPVI_CHANNEL_MODE;

typedef enum
{
	PPVI_INTERNAL = 0,
	PPVI_ASYNC_TRIGGER,
    PPVI_SYNC
}   PPVI_MEASURE_MODE;

typedef enum
{
	PPVI_CPU = 0,
    PPVI_SYNCBUS
}   PPVI_GATE_SOURCE;

typedef enum
{
	PPVI_EDGE = 0,
    PPVI_LEVEL
}   PPVI_GATE_TRIG_MODE;

typedef enum
{
    PPVI_GATEOFF_HIGH_Z = 0,
    PPVI_GATEOFF_LOW_Z,
    PPVI_GATEOFF_DEFAULT
}   PPVI_GATEOFF_MODE;

typedef enum
{
    PPVI_GATE_COMMAND_ON = 0,
    PPVI_GATE_COMMAND_OFF_LOW_Z,
    PPVI_GATE_COMMAND_OFF_HIGH_Z
}   PPVI_GATE_COMMAND;

typedef enum
{	
	PPVI_MOD_100V_NORMAL = 0,
	PPVI_MOD_100V_INVERTED,
	PPVI_MOD_10V_NORMAL,
	PPVI_MOD_10V_INVERTED
}   PPVI_MODULATION;

typedef enum
{	
	PPVI_MOD_DUT = 0,
	PPVI_MOD_DGS,
	PPVI_MOD_ABUS3,
	PPVI_MOD_ABUS4,
	PPVI_MOD_DISC
}   PPVI_MODULATION_SOURCE_INCOMPLETE;

typedef enum
{	
	PPVI_MODULATION_DUT = 0,
	PPVI_MODULATION_ABUS,
	PPVI_MODULATION_DISC
}   PPVI_MODULATION_SOURCE;

typedef enum
{
	PPVI_LOCAL = 0,
	PPVI_REMOTE,
    PPVI_VM,
    PPVI_DISCONNECTED
}   PPVI_CONNECTION_MODE;

typedef enum
{
	PPVI_GATE_SWITCH = 0,
	PPVI_HOT_SWITCH
}   PPVI_SWITCH_MODE;

typedef enum
{	
	PPVI_RELAY_OPEN = 0,
	PPVI_RELAY_CLOSE
}   PPVI_RELAY_COMMAND;

typedef enum
{	
	PPVI_RELAY_FORCE = 0,
	PPVI_RELAY_SENSE,
	PPVI_RELAY_MEASURE_SENSE,
	PPVI_RELAY_CALIBRATION,
	PPVI_RELAY_HF_TO_HS,
	PPVI_RELAY_HS_TO_MS,
	PPVI_RELAY_OUTPUT     // FORCE and SENSE.
}   PPVI_RELAY_SET;

typedef enum
{	
	PPVI_RELAY_MOD_DUT = 0,
	PPVI_RELAY_MOD_DGS,
	PPVI_RELAY_MOD_ANA3,
	PPVI_RELAY_MOD_ANA4
}   PPVI_MOD_RELAY;

typedef enum
{	
	PPVI_RELAY_GS_GND = 0,
	PPVI_RELAY_CAL_GND
}   PPVI_GS_RELAY;

typedef enum
{	
	PPVI_ALARM_NONE = 0,
	PPVI_ALARM_POSITIVE,
	PPVI_ALARM_NEGATIVE,
	PPVI_ALARM_BOTH
}   PPVI_CLAMP_ALARM_STATE;

typedef enum
{	
	PPVI_ALARM_OK = 0,
	PPVI_ALARM_GATE,
	PPVI_ALARM_DUTY,
	PPVI_ALARM_GATE_BOTH
}   PPVI_GATE_ALARM_STATE;

typedef enum
{	
	PPVI_RAIL_40V = 0,
	PPVI_RAIL_100V
}   PPVI_POWER_RAIL;

typedef struct
{
    double              m_forceDac  ;
    PPVI_RANGES         m_range     ;
    double              m_bandWidth ;
    double              m_maxPulsePeriod;
}   PpviModeParms;

struct PpviChannelState
{
    double              m_forceDac   ;
    double              m_clampHiDac ;
    double              m_clampLoDac ;
    double              m_clampVHiDac;
    double              m_clampVLoDac;
    double              m_clampIHiDac;
    double              m_clampILoDac;
    double              m_lastMeasure;
    double              m_lastVoltageMeasure;
    double              m_lastCurrentMeasure;
    double              m_measurePeriod;
    double              m_lastMeasurePeriod;
    double              m_bandWidth  ;
    double              m_maxPulsePeriod;
    double              m_pulsePeriod;
    int                 m_averageCount;
    int                 m_measureSamples;
    BOOL                m_gated      ;
    PPVI_RANGES         m_range      ;
    PPVI_RANGES         m_clampRange ;
    PPVI_RANGES         m_iClampRange;
    PPVI_RANGES         m_vClampRange;
    PPVI_RANGES         m_measureRange;     // Voltage only.
    PPVI_RANGES         m_currentMeasureRange; //???
    PPVI_RANGES         m_lastMeasureRange;
    PPVI_RANGES         m_lastVoltageMeasureRange;
    PPVI_RANGES         m_lastCurrentMeasureRange;
    PPVI_CHANNEL_MODE   m_measureMode;
    PPVI_CHANNEL_MODE   m_lastMeasureMode;
    PPVI_CHANNEL_MODE   m_mode      ;
    PPVI_GATE_SOURCE    m_gateSource;
    PPVI_GATEOFF_MODE   m_gateOffMode;
    PPVI_GATE_COMMAND   m_gateCommand;
    PPVI_CONNECTION_MODE m_connection;
    BOOL                m_measureSenseConnected;
    PPVI_MODULATION     m_modulation;
    PPVI_MODULATION_SOURCE m_modulationSource;
    PPVI_SWITCH_MODE    m_switchMode;
    PPVI_MEASURE_MODE   m_measureSetupMode;
    BOOL                m_measureIsSetup;
    SYNCBUS_LINE        m_measureSyncbusLine;
    PPVI_CLAMP_ALARM_STATE m_clampAlarms;
    BOOL                m_clampAlarmPlus;
    BOOL                m_clampAlarmMinus;
    PPVI_GATE_ALARM_STATE  m_gateAlarms;
    BOOL                m_gateAlarm;
    BOOL                m_dutyAlarm;
    PPVI_CHANNEL_MODE   m_modeIndex;
    PpviModeParms       m_modeParms[PPVI_MODE_DIFFERENTIAL];
    PPVI_CHANNEL_MODE   m_measureModeIndex;
    PPVI_RANGES         m_measureRanges[PPVI_MODE_DIFFERENTIAL + 1];
    PPVI_RELAY_COMMAND  m_localGroundSense;
    PPVI_POWER_RAIL     m_posRail;
    PPVI_POWER_RAIL     m_negRail;
    BOOL                m_ampMeterCompensation;
    BOOL                m_highPowerOn;
    double              m_boardTemperature[3];
    int                 m_FIFOCount;
    int                 m_samplesReadFromFIFO;
    PPVI_RELAY_COMMAND  m_relays [PPVI_RELAY_OUTPUT];
    PPVI_RELAY_COMMAND  modulationRelays [PPVI_RELAY_MOD_ANA4 + 1];
    int                 m_pinNumber;  // Envision resource number;
};

struct PpviGateState
{
    double              onTime ;
    PPVI_GATE_TRIG_MODE triggerMode;
    SYNCBUS_LINE        syncbusLine;
};

#define PPVI_FIFO_SIZE          4096
#define PPVI_BAND_NOCHANGE      0.0
#define PPVI_BAND_DEFAULT       PPVI_BAND_NOCHANGE

#ifdef __cplusplus // Required for compatibility with CVI

#define PPVI_HS_KEY 0x0F0F0F0F
struct PpviHardwareStatus
{
    int m_key;
    PPVI_RELAY_COMMAND gsRelays     [PPVI_RELAY_CAL_GND  + 1];
    PpviChannelState channelStatus  [PPVI_PINS];
    PpviGateState gateStatus;
};

class INVENTORY_API StiPpviShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    BOOL IsStateChanged (UINT pin, PPVI_CHANNEL_MODE mode, PPVI_RANGES fRange, double bandWidth, BOOL ampMeterCompensation);
    void SetForce       (UINT pin, double force);
    void SetVClamps     (UINT pin, double vClampHi, double vClampLo, PPVI_RANGES vClampRange);
    void SetIClamps     (UINT pin, double iClampHi, double iClampLo, PPVI_RANGES iClampRange);
    void SetBandWidth   (UINT pin, double bandWidth);
    void SetSetMeasure  (UINT pin, PPVI_CHANNEL_MODE mode, PPVI_RANGES range);
    void SetMeasureSetup(UINT pin, int measureSamples, double period, PPVI_MEASURE_MODE mode, SYNCBUS_LINE line);
    void SetMeasure     (UINT pin, double measuredValue, PPVI_RANGES range, PPVI_CHANNEL_MODE mode, int average);
    void SetRange       (UINT pin, PPVI_RANGES range, PPVI_CHANNEL_MODE mode);
    void SetRelay       (UINT pin, PPVI_RELAY_SET set, PPVI_RELAY_COMMAND command);
    void SetGSRelay     (PPVI_GS_RELAY relay,  PPVI_RELAY_COMMAND command);
    void SetModRelay    (UINT pin, PPVI_MOD_RELAY relay, PPVI_RELAY_COMMAND command);
    void SetConnection  (UINT pin, PPVI_CONNECTION_MODE connection, PPVI_SWITCH_MODE switchMode);
    void SetSwitchMode  (UINT pin, PPVI_SWITCH_MODE switchMode);
    void SetModulation  (UINT pin, PPVI_MODULATION_SOURCE source, PPVI_MODULATION mode);
    void SetMeasureSenseConnection (UINT pin, BOOL connected);
    void SetGateControl (PPVI_GATE_SOURCE source, PPVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line);
    void SetGateTime    (double onTime);
    void SetPowerRails  (UINT pin, PPVI_POWER_RAIL posRail, PPVI_POWER_RAIL negRail);
    void SetAmpMeterComp(UINT pin, BOOL comp);
    void SetClampAlarms (UINT pin, PPVI_CLAMP_ALARM_STATE alarm);
    void SetGateAlarms  (UINT pin, PPVI_GATE_ALARM_STATE alarm);
    void SetGateOffMode (UINT pin, PPVI_GATEOFF_MODE mode);
    void SetHighPowerOn (BOOL powerOn);
    void SetBoardTemperature (int thermometer, double temperature);
    void SetPulseSetup  (UINT pin, double pulsePeriod);
    void SetFIFOCount   (int count);
    int  GetFIFOCount   (UINT chan) const; //SPR114552_DROTH    
    void SetPinNumber   (UINT pin, int pinNumber);
    void IncrementSamplesReadFromFIFO (void);
    void ClearSamplesReadFromFIFO     (void);
    PPVI_RANGES GetMeasureRange (UINT pin) const;
    PPVI_CHANNEL_MODE GetMeasureMode (UINT pin) const;
    PPVI_RANGES GetIClampRange  (UINT pin) const;
    PPVI_RANGES GetVClampRange  (UINT pin) const;
    PPVI_RANGES GetRange        (UINT pin) const;
    PPVI_CHANNEL_MODE GetMode   (UINT pin) const;
    PPVI_SWITCH_MODE GetSwitchMode (UINT pin) const;
    PPVI_GATEOFF_MODE GetGateOffMode (UINT pin) const;
    PPVI_POWER_RAIL GetPowerRail(UINT pin, BOOL pos) const;
    double GetLastVoltageMeasure(UINT pin) const;
    double GetForce             (UINT pin) const;
    double GetBandWidth         (UINT pin) const;
    double GetVClampHi          (UINT pin) const;
    double GetVClampLo          (UINT pin) const;
    double GetIClampHi          (UINT pin) const;
    double GetIClampLo          (UINT pin) const;
    int  GetMeasureSamples      (UINT pin) const;
    int  GetPinNumber           (UINT pin) const;
    BOOL IsMeasureSetup         (UINT pin) const;
    BOOL IsAnyMeasureSetupOnBoard (void) const;

    BOOL   GetGated     (UINT pin) const;
    void   SetGated     (UINT pin, BOOL in);

    StiPpviShadow ();
    StiPpviShadow (const StiPpviShadow&);
    StiPpviShadow& operator = (const StiPpviShadow&);
    virtual ~StiPpviShadow ();
    // Hardware status structure accessors go here.
    
    const PpviChannelState& GetChannelState (UINT pin);
          PpviChannelState* GetChannelStatePtr (UINT pin);
    const PpviChannelState& GetChannel(UINT pin) const;
    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
    PpviHardwareStatus* GetHs (void);
    void SetTestState (UINT pin, PpviChannelState* testState);
    void SwitchModeIndex (UINT pin);
    void SwitchMeasureModeIndex (UINT pin);
private:
    double MaxPulsePeriod (double current);
    PpviChannelState* GetChannelPtr(UINT pin);
    PpviHardwareStatus* m_hs;        // Shared memory.
    PpviChannelState* m_testState;
    UINT testPin;
    PpviHardwareStatus m_altHs;
};

class INVENTORY_API StiPpviCalibration : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    double  GetForceGain     (int pin, int range) const {return  m_forceSet  [pin][range].gain;}
    void    SetForceGain     (int pin, int range, double value) {m_forceSet  [pin][range].gain = value;}
    double  GetForceOffset   (int pin, int range) const {return  m_forceSet  [pin][range].offset;}
    void    SetForceOffset   (int pin, int range, double value) {m_forceSet  [pin][range].offset = value;}
    double  GetMeasureGain   (int pin, int range) const {return  m_measureSet[pin][range].gain;}
    void    SetMeasureGain   (int pin, int range, double value) {m_measureSet[pin][range].gain = value;}
    double  GetMeasureOffset (int pin, int range) const {return  m_measureSet[pin][range].offset;}
    void    SetMeasureOffset (int pin, int range, double value) {m_measureSet[pin][range].offset = value;}
    double  GetVMeterGain    (int pin, int range) const {return  m_vMeterSet [pin][range].gain;}
    void    SetVMeterGain    (int pin, int range, double value) {m_vMeterSet [pin][range].gain = value;}
    double  GetVMeterOffset  (int pin, int range) const {return  m_vMeterSet [pin][range].offset;}
    void    SetVMeterOffset  (int pin, int range, double value) {m_vMeterSet [pin][range].offset = value;}
    STEPREG GetLowZOffset    (int pin, int range) const {return  m_lowZOffsetDac [pin][range];}
    void    SetLowZOffset    (int pin, int range, STEPREG value){m_lowZOffsetDac [pin][range] = value;}
    STEPREG GetHighZOffset   (int pin, int range) const {return  m_highZOffsetDac[pin][range];}
    void    SetHighZOffset   (int pin, int range, STEPREG value){m_highZOffsetDac[pin][range] = value;}
    STEPREG GetCMRDac        (int pin) const {return m_cmrDac[pin];}
    void    SetCMRDac        (int pin, STEPREG value)  {m_cmrDac[pin] = value;}
    STEPREG GetAnalogCMRDac  (int pinHi, int pinLo) const {return m_analogCmrDac[pinHi][pinLo];}
    void    SetAnalogCMRDac  (int pinHi, int pinLo, STEPREG value) {m_analogCmrDac[pinHi][pinLo] = value;}
    STEPREG GetVMeterCMRDac  (int pinHi, int pinLo) const {return m_vMeterCmrDac[pinHi][pinLo];}
    void    SetVMeterCMRDac  (int pinHi, int pinLo, STEPREG value) {m_vMeterCmrDac[pinHi][pinLo] = value;}
    STEPREG GetAnalogSpareDac(void) const {return m_analogSpareDac;}
    void    SetAnalogSpareDac(STEPREG value) {m_analogSpareDac = value;}

    StiPpviCalibration ();
    StiPpviCalibration (const StiPpviCalibration&);
    StiPpviCalibration& operator = (const StiPpviCalibration&);
    virtual ~StiPpviCalibration ();

    // Serialization support items
    void Serialize(CArchive& ar);
    void SerializeTextOut(CStdioFile& outFile);
    int SerializeTextIn(CStdioFile& inFile);
    static int StringToRangeEnum (const char * string);
private:
    STEPREG   m_analogSpareDac;
    STEPREG   m_analogCmrDac    [PPVI_PINS][PPVI_PINS];
    STEPREG   m_vMeterCmrDac    [PPVI_PINS][PPVI_PINS];
    STEPREG   m_cmrDac          [PPVI_PINS];
    CalFactor m_forceSet        [PPVI_PINS][PPVI_RANGE_MAX];
    CalFactor m_measureSet      [PPVI_PINS][PPVI_RANGE_MAX];
    CalFactor m_vMeterSet       [PPVI_PINS][PPVI_RANGE_MAX];
    STEPREG   m_lowZOffsetDac   [PPVI_PINS][PPVI_RANGE_MAX];
    STEPREG   m_highZOffsetDac  [PPVI_PINS][PPVI_RANGE_MAX];
};

class INVENTORY_API StiPpviBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    const StiPpviShadow& GetShadow (void) const {return m_shadow;}
          StiPpviShadow& ModShadow (void)       {return m_shadow;}
    StiPpviBoard ();
    StiPpviBoard (const StiPpviBoard&);
    StiPpviBoard& operator = (const StiPpviBoard&);
    virtual ~StiPpviBoard ();

    // Serialization support items
    void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);
    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    void ResetRegisterShadow (void);  
    BOOL IsStateChanged(UINT pin, PPVI_CHANNEL_MODE mode, PPVI_RANGES fRange, double bandWidth, BOOL ampMeterCompensation)
                      {return m_shadow.IsStateChanged(pin, mode, fRange, bandWidth, ampMeterCompensation);}
    void ShadowForce  (UINT pin, double force) {m_shadow.SetForce(pin, force);}
    void ShadowVClamps(UINT pin, double vClampHi, double vClampLo, PPVI_RANGES clampRange)
                      {m_shadow.SetVClamps (pin, vClampHi, vClampLo, clampRange);}
    void ShadowIClamps(UINT pin, double iClampHi, double iClampLo, PPVI_RANGES clampRange)
                      {m_shadow.SetIClamps (pin, iClampHi, iClampLo, clampRange);}
    void ShadowBandWidth(UINT pin, double bandWidth)
                      {m_shadow.SetBandWidth(pin, bandWidth);}
    void ShadowMeasure(UINT pin, double measureValue, PPVI_RANGES range, PPVI_CHANNEL_MODE mode, int average) 
                      {m_shadow.SetMeasure(pin, measureValue, range, mode, average);}
    void ShadowRange (UINT pin, PPVI_RANGES range, PPVI_CHANNEL_MODE mode) 
                      {m_shadow.SetRange(pin, range, mode);}
    void ShadowMeasureSetup(UINT pin, int measureSamples, double period, PPVI_MEASURE_MODE mode, SYNCBUS_LINE line) 
                      {m_shadow.SetMeasureSetup(pin, measureSamples, period, mode, line);}
    void ShadowSetMeasure(UINT pin, PPVI_CHANNEL_MODE mode, PPVI_RANGES range) 
                      {m_shadow.SetSetMeasure(pin, mode, range);}
    void ShadowGSRelay (PPVI_GS_RELAY relay,  PPVI_RELAY_COMMAND command) {m_shadow.SetGSRelay (relay, command);}
    void ShadowModRelay(UINT pin, PPVI_MOD_RELAY relay, PPVI_RELAY_COMMAND command) {m_shadow.SetModRelay(pin, relay, command);}
    void ShadowRelay (UINT pin, PPVI_RELAY_SET set, PPVI_RELAY_COMMAND command) {m_shadow.SetRelay(pin, set, command);}
    void ShadowConnection (UINT pin, PPVI_CONNECTION_MODE connection, PPVI_SWITCH_MODE switchMode) 
                      {m_shadow.SetConnection(pin, connection, switchMode);}
    void ShadowSwitchMode (UINT pin, PPVI_SWITCH_MODE switchMode)  {m_shadow.SetSwitchMode(pin, switchMode);}
    void ShadowModulation (UINT pin, PPVI_MODULATION_SOURCE source, PPVI_MODULATION mode) {m_shadow.SetModulation(pin, source, mode);}
    void ShadowMeasureSenseConnection (UINT pin, BOOL connected) {m_shadow.SetMeasureSenseConnection(pin, connected);}
    void ShadowGateControl (PPVI_GATE_SOURCE source, PPVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
                      {m_shadow.SetGateControl(source, mode, line);}
    void ShadowGateTime (double onTime) {m_shadow.SetGateTime(onTime);}
    void ShadowPowerRails  (UINT pin, PPVI_POWER_RAIL posRail, PPVI_POWER_RAIL negRail) {m_shadow.SetPowerRails(pin, posRail, negRail);}
    void ShadowAmpMeterComp(UINT pin, BOOL comp) {m_shadow.SetAmpMeterComp(pin, comp);}
    void ShadowClampAlarms (UINT pin, PPVI_CLAMP_ALARM_STATE alarm) {m_shadow.SetClampAlarms(pin, alarm);}
    void ShadowGateAlarms  (UINT pin, PPVI_GATE_ALARM_STATE alarm)  {m_shadow.SetGateAlarms (pin, alarm);}
    void ShadowPulseSetup  (UINT pin, double pulsePeriod)           {m_shadow.SetPulseSetup (pin, pulsePeriod);}
    void ShadowHighPowerOn (BOOL powerOn) {m_shadow.SetHighPowerOn (powerOn);}
    void ShadowBoardTemperature (int thermometer, double temperature) {m_shadow.SetBoardTemperature (thermometer, temperature);}
    void ShadowFIFOCount (int count) {m_shadow.SetFIFOCount (count);}
    void ShadowClearReadCount (void) {m_shadow.ClearSamplesReadFromFIFO ();}
    void ShadowIncrementReadCount (void) {m_shadow.IncrementSamplesReadFromFIFO ();}
    void ShadowPinNumber   (UINT pin, int pinNumber)        {m_shadow.SetPinNumber (pin, pinNumber);}

    void ShadowGateOffMode (UINT pin, PPVI_GATEOFF_MODE mode)  {m_shadow.SetGateOffMode (pin, mode);}
    BOOL GetGated (UINT pin) const {return m_shadow.GetGated(pin);}
    void SetGated (UINT pin, BOOL in) {m_shadow.SetGated(pin, in);}
    StiPpviCalibration* GetCalibration (void) {return &m_calibration;}
    PpviHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
    static PPVI_RANGES RangeFromString (const char* rangeString);
    BOOL AddMeasureTag (UINT sequenceTag);
    BOOL AddMeasureTag (UINT pin, UINT pinDiff, PPVI_CHANNEL_MODE mode, PPVI_RANGES range, int samples);
    PPVI_MEASURE_TAG GetNextMeasureTag ();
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
private:
    UINT AddToMeasurePointer (UINT pointer, UINT increment);
    StiPpviShadow m_shadow;
    StiPpviCalibration m_calibration;
    int  m_setupSampleCount;
    UINT m_measureStart;
    UINT m_measureEnd;
    PPVI_MEASURE_TAG m_measureTags[PPVI_FIFO_SIZE];
    int  m_fifoCount;
    UINT m_fifoStart;
    UINT m_fifoEnd;
    STEPREG m_fifoQueue [PPVI_FIFO_SIZE];
};

#endif // __cplusplus

#endif
