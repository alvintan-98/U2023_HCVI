//
// Copyright (c) 2004 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// FCS board status and calibration information.
//---------------------------------------------------------------------------

#ifndef FcsBoard_H
#define FcsBoard_H

#include "TestHeadBoard.h"

#define FCS_PINS 2

#define FCS_MEASURE_TAG unsigned short
#define FCS_INVALID_MEASURE_TAG 0xFFFF

typedef enum
{
    FCS_CHAN1 = 1,
    FCS_CHAN2
}   FCS_CHANNEL;

typedef enum
{
    FCS_RANGE_5V = 0,
    FCS_RANGE_2P5V,
    FCS_RANGE_1P25V,
    FCS_RANGE_P625V,
    FCS_RANGE_20A,
    FCS_RANGE_5A,
    FCS_RANGE_500MA,
    FCS_RANGE_50MA,
    FCS_RANGE_AUTO,
    FCS_RANGE_NO_CHANGE
}   FCS_RANGES;

#define FCS_RANGE_MAX FCS_RANGE_AUTO

typedef enum
{
    FCS_MODE_VOLTAGE = 0,
    FCS_MODE_CURRENT,
    FCS_MODE_POS_RAIL,
    FCS_MODE_NEG_RAIL
}   FCS_CHANNEL_MODE;

typedef enum
{
	FCS_INTERNAL = 0,
	FCS_ASYNC_TRIGGER,
    FCS_SYNC
}   FCS_MEASURE_MODE;

typedef enum
{
	FCS_CPU = 0,
    FCS_SYNCBUS
}   FCS_GATE_SOURCE;

typedef enum
{
	FCS_EDGE = 0,
    FCS_LEVEL
}   FCS_GATE_TRIG_MODE;

typedef enum
{
    FCS_GATEOFF_HIGH_Z = 0,
    FCS_GATEOFF_LOW_Z,
    FCS_GATEOFF_DEFAULT
}   FCS_GATEOFF_MODE;

typedef enum
{
	FCS_DISCONNECTED = 0,
    FCS_CONNECTED
}   FCS_CONNECTION_MODE;
#define FCS_OUTPUT FCS_CONNECTED

typedef enum
{
	FCS_GATE_SWITCH = 0,
	FCS_HOT_SWITCH
}   FCS_SWITCH_MODE;

typedef enum
{	
	FCS_RELAY_OPEN = 0,
	FCS_RELAY_CLOSE
}   FCS_RELAY_COMMAND;

typedef enum
{	
    FCS_RELAY_FORCE_NEG = 0,
    FCS_RELAY_FORCE_POS,
    FCS_RELAY_MEASURE_SENSE,
    FCS_RELAY_DIAG_SENSE,
    FCS_RELAY_HCAL_VSENSE,
    FCS_RELAY_CLEAN,
    FCS_RELAY_GROUND_POS,
    FCS_RELAY_CALIBRATION_POS,
    FCS_RELAY_CALIBRATION_NEG,
    FCS_RELAY_OUTPUT     // FORCE_NEG and FORCE_POS.
}   FCS_RELAY_SET;

typedef enum
{	
    FCS_RELAY_CALR_FORCEH = 0,
    FCS_RELAY_CALR_FORCEL,
    FCS_RELAY_CALR_SENSEH,
    FCS_RELAY_CALR_SENSEL,
    FCS_RELAY_CALR_ANLG1,
    FCS_RELAY_P3_OHM_SHORT
}   FCS_CAL_RELAY_SET;

typedef enum
{	
    FCS_ALARM_NONE = 0,
    FCS_ALARM_POSITIVE,
    FCS_ALARM_NEGATIVE,
    FCS_ALARM_BOTH
}   FCS_OVER_DRIVE_ALARM_STATE;

typedef enum
{	
    FCS_ALARM_OK = 0,
    FCS_ALARM_GATE,
    FCS_ALARM_DUTY,
    FCS_ALARM_GATE_BOTH
}   FCS_GATE_ALARM_STATE;

//typedef enum
//{	
//    FCS_RAIL_40V = 0,
//    FCS_RAIL_100V
//}   FCS_POWER_RAIL;

struct FcsChannelState
{
    double              m_forceDac   ;
    double              m_lastMeasure;
    int                 m_averageCount;
    int                 m_measureSamples;
    BOOL                m_gated      ;
    FCS_RANGES          m_range      ;
    FCS_RANGES          m_measureRange;     // Voltage only.
    FCS_RANGES          m_lastMeasureRange;
    FCS_CHANNEL_MODE    m_lastMeasureMode;
    FCS_CHANNEL_MODE    m_measureMode;
    FCS_CHANNEL_MODE    m_mode      ;
    FCS_GATE_SOURCE     m_gateSource;
    FCS_GATEOFF_MODE    m_gateOffMode;
    FCS_CONNECTION_MODE m_outputConnection;
    FCS_CONNECTION_MODE m_measureConnection;
    FCS_SWITCH_MODE     m_switchMode;
    FCS_MEASURE_MODE    m_measureSetupMode;
    BOOL                m_measureIsSetup;
    SYNCBUS_LINE        m_measureSyncbusLine;
    BOOL                m_underCurrentAlarm;
    BOOL                m_underCurrentShutdown;
    FCS_OVER_DRIVE_ALARM_STATE m_overCurrentAlarms;
    FCS_GATE_ALARM_STATE m_gateAlarms;
//    FCS_POWER_RAIL      m_posRail;
//    FCS_POWER_RAIL      m_negRail;
    FCS_RELAY_COMMAND   m_relays [FCS_RELAY_OUTPUT];
};

struct FcsGateState
{
    double              onTime ;
    FCS_GATE_TRIG_MODE  triggerMode;
    SYNCBUS_LINE        syncbusLine;
};

#define FCS_FIFO_SIZE          4096
#define FCS_BAND_NOCHANGE      0.0
#define FCS_BAND_DEFAULT       FCS_BAND_NOCHANGE
//define FCS_BAND_DEFAULT       5300.0

#ifdef __cplusplus // Required for compatibility with CVI

#define FCS_HS_KEY 0x0F0F0F0F
struct FcsHardwareStatus
{
    int m_key;
    FCS_RELAY_COMMAND calRelays     [FCS_RELAY_P3_OHM_SHORT + 1];
    FcsChannelState channelStatus   [FCS_PINS];
    FcsGateState gateStatus;
};

class INVENTORY_API StiFcsShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    BOOL IsStateChanged (UINT pin, FCS_CHANNEL_MODE mode, FCS_RANGES fRange);
    void SetForce       (UINT pin, double force);
    void SetSetMeasure  (UINT pin, FCS_CHANNEL_MODE mode, FCS_RANGES range);
    void SetMeasureSetup(UINT pin, int measureSamples, FCS_MEASURE_MODE mode, SYNCBUS_LINE line);
    void SetMeasure     (UINT pin, double measuredValue, FCS_RANGES range, FCS_CHANNEL_MODE mode, int average);
    void SetRange       (UINT pin, FCS_RANGES range, FCS_CHANNEL_MODE mode);
    void SetRelay       (UINT pin, FCS_RELAY_SET set, FCS_RELAY_COMMAND command);
    void SetCalRelay    (FCS_CAL_RELAY_SET relay,  FCS_RELAY_COMMAND command);
    void SetConnection  (UINT pin, FCS_CONNECTION_MODE connection, FCS_SWITCH_MODE switchMode);
    void SetMeasureConnection (UINT pin, FCS_CONNECTION_MODE connected);
    void SetGateControl (FCS_GATE_SOURCE source, FCS_GATE_TRIG_MODE mode, SYNCBUS_LINE line);
    void SetGateTime    (double onTime);
//    void SetPowerRails  (UINT pin, FCS_POWER_RAIL posRail, FCS_POWER_RAIL negRail);
    void SetUnderCurrentAlarms  (UINT pin, BOOL alarm);
    void SetShutdownEnable      (UINT pin, BOOL enable);
    void SetOverDriveAlarms     (UINT pin, FCS_OVER_DRIVE_ALARM_STATE alarm);
    void SetGateAlarms  (UINT pin, FCS_GATE_ALARM_STATE alarm);
    void SetGateOffMode (UINT pin, FCS_GATEOFF_MODE mode);
    FCS_RANGES GetMeasureRange (UINT pin) const;
    FCS_CHANNEL_MODE GetMeasureMode (UINT pin) const;
    FCS_RANGES GetRange        (UINT pin) const;
    FCS_CHANNEL_MODE GetMode   (UINT pin) const;
    FCS_SWITCH_MODE GetSwitchMode (UINT pin) const;
    FCS_GATEOFF_MODE GetGateOffMode (UINT pin) const;
//    FCS_POWER_RAIL GetPowerRail(UINT pin, BOOL pos) const;
	double GetForce             (UINT pin) const;
	int  GetMeasureSamples      (UINT pin) const;
    BOOL IsMeasureSetup         (UINT pin) const;

    BOOL   GetGated     (UINT pin) const;
    void   SetGated     (UINT pin, BOOL in);

    StiFcsShadow ();
    StiFcsShadow (const StiFcsShadow&);
    StiFcsShadow& operator = (const StiFcsShadow&);
    virtual ~StiFcsShadow ();
    // Hardware status structure accessors go here.
    
    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
    FcsHardwareStatus* GetHs (void);
private:
    FcsChannelState* GetChannelPtr(UINT pin);
    const FcsChannelState& GetChannel(UINT pin) const;
    FcsHardwareStatus* m_hs;        // Shared memory.
    FcsHardwareStatus m_altHs;
};

class INVENTORY_API StiFcsCalibration : public CObject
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
    STEPREG GetAnalogCMRDac  (int pin)                    const {return m_analogCmrDac[pin];}
    void    SetAnalogCMRDac  (int pin, STEPREG value)           {m_analogCmrDac[pin] = value;}
    STEPREG GetAnalogSpareDac(void) const {return m_analogSpareDac;}
    void    SetAnalogSpareDac(STEPREG value) {m_analogSpareDac = value;}

    StiFcsCalibration ();
    StiFcsCalibration (const StiFcsCalibration&);
    StiFcsCalibration& operator = (const StiFcsCalibration&);
    virtual ~StiFcsCalibration ();

	// Serialization support items
	void Serialize(CArchive& ar);
	void SerializeTextOut(CStdioFile& outFile);
	int SerializeTextIn(CStdioFile& inFile);
    static int StringToRangeEnum (const char * string);
private:
    STEPREG   m_analogSpareDac;
    STEPREG   m_analogCmrDac    [FCS_PINS];
    CalFactor m_forceSet        [FCS_PINS][FCS_RANGE_MAX];
    CalFactor m_measureSet      [FCS_PINS][FCS_RANGE_MAX];
};

class INVENTORY_API StiFcsBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    const StiFcsShadow& GetShadow (void) const {return m_shadow;}
    StiFcsBoard ();
    StiFcsBoard (const StiFcsBoard&);
    StiFcsBoard& operator = (const StiFcsBoard&);
    virtual ~StiFcsBoard ();

	// Serialization support items
	void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);
    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    void ResetRegisterShadow (void);  
    BOOL IsStateChanged(UINT pin, FCS_CHANNEL_MODE mode, FCS_RANGES fRange)
                      {return m_shadow.IsStateChanged(pin, mode, fRange);}
    void ShadowForce  (UINT pin, double force) {m_shadow.SetForce(pin, force);}
    void ShadowMeasure(UINT pin, double measureValue, FCS_RANGES range, FCS_CHANNEL_MODE mode, int average) 
                      {m_shadow.SetMeasure(pin, measureValue, range, mode, average);}
    void ShadowRange (UINT pin, FCS_RANGES range, FCS_CHANNEL_MODE mode) 
                      {m_shadow.SetRange(pin, range, mode);}
    void ShadowMeasureSetup(UINT pin, int measureSamples, FCS_MEASURE_MODE mode, SYNCBUS_LINE line) 
                      {m_shadow.SetMeasureSetup(pin, measureSamples, mode, line);}
    void ShadowSetMeasure(UINT pin, FCS_CHANNEL_MODE mode, FCS_RANGES range) 
                      {m_shadow.SetSetMeasure(pin, mode, range);}
    void ShadowCalRelay (FCS_CAL_RELAY_SET relay,  FCS_RELAY_COMMAND command) {m_shadow.SetCalRelay (relay, command);}
    void ShadowRelay (UINT pin, FCS_RELAY_SET set, FCS_RELAY_COMMAND command) {m_shadow.SetRelay(pin, set, command);}
    void ShadowConnection (UINT pin, FCS_CONNECTION_MODE connection, FCS_SWITCH_MODE switchMode) 
                      {m_shadow.SetConnection(pin, connection, switchMode);}
    void ShadowMeasureConnection (UINT pin, FCS_CONNECTION_MODE connected) {m_shadow.SetMeasureConnection(pin, connected);}
    void ShadowGateControl (FCS_GATE_SOURCE source, FCS_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
                      {m_shadow.SetGateControl(source, mode, line);}
    void ShadowGateTime (double onTime) {m_shadow.SetGateTime(onTime);}
//    void ShadowPowerRails  (UINT pin, FCS_POWER_RAIL posRail, FCS_POWER_RAIL negRail) {m_shadow.SetPowerRails(pin, posRail, negRail);}
    void ShadowUnderCurrentAlarms (UINT pin, BOOL alarm)                    {m_shadow.SetUnderCurrentAlarms(pin, alarm);}
    void ShadowShutdownEnable  (UINT pin, BOOL enable)                      {m_shadow.SetShutdownEnable (pin, enable);}
    void ShadowOverDriveAlarms (UINT pin, FCS_OVER_DRIVE_ALARM_STATE alarm) {m_shadow.SetOverDriveAlarms(pin, alarm);}
    void ShadowGateAlarms (UINT pin, FCS_GATE_ALARM_STATE alarm)            {m_shadow.SetGateAlarms (pin, alarm);}

    void ShadowGateOffMode (UINT pin, FCS_GATEOFF_MODE mode)  {m_shadow.SetGateOffMode (pin, mode);}
    BOOL GetGated (UINT pin) const {return m_shadow.GetGated(pin);}
    void SetGated (UINT pin, BOOL in) {m_shadow.SetGated(pin, in);}
    StiFcsCalibration* GetCalibration (void) {return &m_calibration;}
    FcsHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
    static FCS_RANGES RangeFromString (const char* rangeString);
    BOOL AddMeasureTag (UINT sequenceTag);
    BOOL AddMeasureTag (UINT pin, FCS_CHANNEL_MODE mode, FCS_RANGES range, int samples);
    FCS_MEASURE_TAG GetNextMeasureTag ();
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
    StiFcsShadow m_shadow;
    StiFcsCalibration m_calibration;
    int  m_setupSampleCount;
    UINT m_measureStart;
    UINT m_measureEnd;
    FCS_MEASURE_TAG m_measureTags[FCS_FIFO_SIZE];
    int  m_fifoCount;
    UINT m_fifoStart;
    UINT m_fifoEnd;
    STEPREG m_fifoQueue [FCS_FIFO_SIZE];
};

#endif // __cplusplus

#endif
