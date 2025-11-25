//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// PPVI board status and calibration information.
//---------------------------------------------------------------------------

#ifndef QfviBoard_H
#define QfviBoard_H

#include "TestHeadBoard.h"
#include "ViFifo.h" 
#include "QfviBoardEnums.h"

#define QFVI_PINS 4
#define QFVIX_PINS 8

#define QFVI_MEASURE_TAG unsigned short
#define QFVI_INVALID_MEASURE_TAG 0xFFFF
#define QFVI_MAX_VOLTAGE   		 60.0 // 60V
#define QFVI_MAX_CURRENT   		 5.0  // 5A

struct QfviChannelState
{
    double              m_ic_forceDac;
	double              m_ic_clampHiDac;
	double              m_ic_clampLoDac;
	double		        m_ic_clampRange;
    double		        m_ic_range;
    double		        m_ic_measureRange;     // Voltage only.
    double		        m_ic_currentMeasureRange;     // <- m_ic_range when m_mode == CURRENT
    double		        m_ic_lastMeasureRange;  
	double		        m_ic_lastVoltageMeasureRange;  
	double		        m_ic_lastCurrentMeasureRange;  
	double              m_ic_lastVoltageMeasure; // <- m_lastMeasure
	double              m_ic_lastCurrentMeasure; // <- m_lastMeasure
	double			    m_ic_posRail;
	double			    m_ic_negRail;
	char 				m_interconnectText[128];

// Should be programmed automatically
	double              m_clampHiDac; // <- m_clampVHiDac/m_clampIHiDac
	double              m_clampLoDac; // <- m_clampVLoDac/m_clampILoDac
	QFVI_RANGES         m_clampRange; // <- m_iClampRange/m_vClampRange
	double              m_lastMeasure; // <- m_lastVoltageMeasure/m_lastCurrentMeasure
    QFVI_RANGES         m_lastMeasureRange; // <- m_lastVoltageMeasureRange/m_lastCurrentMeasureRange
	int 				m_clampAlarmPlus; // <- m_clampAlarms
	int  				m_clampAlarmMinus; // <- m_clampAlarms
	int  				m_temperatureAlarm; // <- m_gateAlarms
	int  				m_dutyAlarm; // <- m_gateAlarms
	int 				m_TransientAlarmHigh; // <- m_TransientAlarms  Transient Detect high limit alarm flag
	int  				m_TransientAlarmLow;  // <- m_TransientAlarms  Transient Detect low limit alarm flag

// should be programmed by the user
    double              m_forceDac;
    double              m_clampVHiDac;
    double              m_clampVLoDac;
    double              m_clampIHiDac;
    double              m_clampILoDac;
    int                 m_averageCount;
    int                 m_measureSamples;
	int                 m_gated;
    QFVI_RANGES         m_range;
    QFVI_RANGES         m_iClampRange;
	QFVI_RANGES         m_iClampLastRange;
    QFVI_RANGES         m_vClampRange;

	QFVI_RANGES         m_measureRange;     // Voltage only.
	int 				m_measureFilter;
	double              m_lastVoltageMeasure;
	double              m_lastCurrentMeasure;

    QFVI_RANGES         m_lastVoltageMeasureRange;
    QFVI_RANGES         m_lastCurrentMeasureRange;
    QFVI_CHANNEL_MODE   m_lastMeasureMode;
	double				m_lastMeasurePeriod;
    QFVI_CHANNEL_MODE   m_measureMode;
	double				m_measurePeriod;
    QFVI_CHANNEL_MODE   m_mode; //force mode
    QFVI_GATE_SOURCE    m_gateSource;
    QFVI_GATEOFF_MODE   m_gateOffMode;
    QFVI_CONNECTION_MODE m_connection;
    QFVI_SWITCH_MODE    m_switchMode; //! Is gate off required
    QFVI_MEASURE_MODE   m_measureSetupMode;
    int                 m_measureIsSetup;
    SYNCBUS_LINE        m_measureSyncbusLine;
    QFVI_CLAMP_ALARM_STATE m_clampAlarms;
    QFVI_GATE_ALARM_STATE  m_gateAlarms;
    QFVI_TRANSIENT_ALARM_STATE m_TransientAlarms; // Transient Detect alarm flags state
    QFVI_CHANNEL_MODE   m_TransientVImode;    // Transient Detect mode (V or I)
    QFVI_TRANSIENT_STATUS m_TransientLimMode; // Transient Detect limits mode
    double 	            m_TransientHighLimit; // Transient Detect high limit value
    double              m_TransientLowLimit;  // Transient Detect low limit value
    int                 m_TransientEnable;    // Transient Detect enable flag
    double			    m_posRail;
    double			    m_negRail;
	double			    m_posRailDac;
	double			    m_negRailDac;
	QFVI_POWER_RAIL		m_railSwitch;
	int				    m_railAutoMode; 
	int				    m_disableExpertDutyCycle; // this is to select continuous operation
    int                 m_ampMeterCompensation;
    int                 m_modulation;
    QFVI_RELAY_COMMAND  m_relays [QFVI_RELAY_LAST];

	char 				m_interconnectMode[40];
	int					m_masterChannel;
	int 				m_interconnectChannelNumber;
	int					m_iShareMasterChannel; // this is used for current sharing circuit in the hardware

	double              gateOnTime ;
	QFVI_GATE_TRIG_MODE gateTriggerMode;
	SYNCBUS_LINE        gateSyncbusLine;

	double              m_bandwidth;
	double              m_loopGain;
	int					m_fifoCount;
	double				m_boardTemperature;
};

#define QFVI_FIFO_SIZE          4096

#ifdef __cplusplus // Required for compatibility with CVI

#define QFVI_HS_KEY 0x0F0F0F0F
struct QfviHardwareStatus
{
    int m_key;
    QfviChannelState channelStatus  [QFVIX_PINS];
};

class INVENTORY_API StiQfviShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
//	BOOL IsStateChanged (UINT pin, QFVI_CHANNEL_MODE mode, QFVI_RANGES fRange, BOOL ampMeterCompensation) ;

	void SetForce       (UINT pin, double force);
	void SetBandWidth   (UINT pin, double bw);
	void SetLoopGain    (UINT pin, double bw);
    void SetVClamps     (UINT pin, double vClampHi, double vClampLo, QFVI_RANGES vClampRange);
    void SetIClamps     (UINT pin, double iClampHi, double iClampLo, QFVI_RANGES iClampRange);
    void SetSetMeasure  (UINT pin, QFVI_CHANNEL_MODE mode, QFVI_RANGES range, BOOL filter);
    void SetMeasureSetup(UINT pin, int measureSamples, QFVI_MEASURE_MODE mode, SYNCBUS_LINE line, double period);
	QFVI_MEASURE_MODE GetMeasureSetupMode(UINT pin) const;
	double GetMeasurePeriod (UINT pin) const;
    SYNCBUS_LINE        GetMeasureSyncbusLine(UINT pin) const;
    void SetMeasure     (UINT pin, double measuredValue, QFVI_RANGES range, QFVI_CHANNEL_MODE mode, int average);
    void UpdateMeasureValue     (UINT pin, double measuredValue);    

    void SetRange       (UINT pin, QFVI_RANGES range, QFVI_CHANNEL_MODE mode);
	void SetRelay       (UINT pin, QFVI_RELAY_SET set, QFVI_RELAY_COMMAND command);
	void SetConnection  (UINT pin, QFVI_CONNECTION_MODE connection, QFVI_SWITCH_MODE switchMode);
    void SetModulation  (UINT pin, int mode);
	void SetGateControl (UINT pin, QFVI_GATE_SOURCE source, QFVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line);
    void SetGateTime    (UINT pin, double onTime);

    void SetPowerRails  (UINT pin, double posRail, double negRail, double posRailDac, double negRailDac, QFVI_POWER_RAIL switch_status);
	void SetPowerRailsMode  (UINT pin, int automatic);
	int GetPowerRailsMode  (UINT pin);
	int GetDutyCycleModeOverride  (UINT pin) const; // TRUE = always automatic
	void SetDutyCycleModeOverride  (UINT pin, int override);
	void SetAmpMeterComp(UINT pin, int comp);

	void SetClampAlarms (UINT pin, QFVI_CLAMP_ALARM_STATE alarm);
    void SetGateAlarms  (UINT pin, QFVI_GATE_ALARM_STATE alarm);
    void SetTransientDetectAlarms (UINT pin, QFVI_TRANSIENT_ALARM_STATE alarm, QFVI_TRANSIENT_ALARM_STATE mask = QFVI_TRANSIENT_ALARM_BOTH);

	   void SetGateOffMode (UINT pin, QFVI_GATEOFF_MODE mode);
    QFVI_RANGES GetMeasureRange (UINT pin) const;
    QFVI_CHANNEL_MODE GetMeasureMode (UINT pin) const;
    QFVI_RANGES GetIClampRange  (UINT pin) const;
    QFVI_RANGES GetIClampLastRange  (UINT pin) const;
    QFVI_RANGES GetVClampRange  (UINT pin) const;

    QFVI_RANGES GetRange        (UINT pin) const;
    QFVI_CHANNEL_MODE GetMode   (UINT pin) const; 
    QFVI_SWITCH_MODE GetSwitchMode (UINT pin) const;
    QFVI_GATEOFF_MODE GetGateOffMode (UINT pin) const;
    double GetPowerRail(UINT pin, BOOL pos) const;
	double GetPowerRailDac(UINT pin, BOOL pos) const;
	QFVI_POWER_RAIL GetPowerRailSwitch (UINT pin) const;
	QFVI_RELAY_COMMAND GetRelay (UINT pin, QFVI_RELAY_SET set) const;
	double GetForce             (UINT pin) const;
	double GetVClampHi          (UINT pin) const;
    double GetVClampLo          (UINT pin) const;
	double GetIClampHi          (UINT pin) const;
	double GetIClampLo          (UINT pin) const;

//	int  GetMeasureSamples      (UINT pin) const;
//    BOOL IsMeasureSetup         (UINT pin) const;

    int   GetGated     (UINT pin) const;
    void   SetGated     (UINT pin, int in);

    void SetTransientDetect (UINT pin, QFVI_CHANNEL_MODE VImode, QFVI_TRANSIENT_STATUS limMode, double highlimit, double lowlimit, int enable);
    void SetTransientDetectEnable (UINT pin, int enable);
    QFVI_TRANSIENT_STATUS GetTransientLimMode (UINT pin) const;
    double GetTransientHighLimit (UINT pin) const;
    double GetTransientLowLimit (UINT pin) const;
    int GetTransientEnable (UINT pin) const;

///////////////////
    void SetInterconnectMode  (UINT pin, const char* mode, int masterChannel, int iShareMaster, int intChanNum);
	const char* GetInterconnectMode (UINT pin) const;
	int GetIShareMasterChannel (UINT pin) const;
//////////////////


    StiQfviShadow ();
    StiQfviShadow (const StiQfviShadow&);
    StiQfviShadow& operator = (const StiQfviShadow&);
    virtual ~StiQfviShadow ();
    // Hardware status structure accessors go here.
		  QfviChannelState* GetChannelStatePtr (UINT pin);
	const QfviChannelState& GetChannel(UINT pin) const;
	QfviChannelState* GetChannelPtr(UINT pin);
    const QfviChannelState& GetHwChannel(UINT pin) const;

	void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
    QfviHardwareStatus* GetHs (void);
	BOOL SetupSequenceShadow();
	//void SetupSequenceHs();
	char* GetSequenceHs(); //!Note that Sequencer object is responsible for freeing memory pointer received via this call!
	void RemoveSequenceShadow();
	void ResetChannelState(QfviChannelState& chs); //!Resets the channel shadow to the default values after hardware reset!
	void SetEmptyChannelState(QfviChannelState& chs); //!Resets the channel shadow to 'no value' value (TR_NO_FLOAT, ENUM_NO_CHANGE etc)!
	void UpdateShadow(QfviHardwareStatus* hs); //!Will combine current shadow state wil the shadow state in the parameter variable
	void SetCalBusGroundDisabled(BOOL in); // TRUE = disabled
	BOOL GetCalBusGroundDisabled();
private:
	void UpdateChannelState(UINT pin, QfviChannelState& chs); //!Will combine current channel state wil the channel state in the parameter variable
    QfviHardwareStatus* m_hs;        // Shared memory.
    QfviHardwareStatus m_altHs;
	QfviHardwareStatus* m_sequenceHs;
	BOOL m_seqHsSentToSequence; //safety mechanism to avoid memory leaks
    QfviChannelState*      m_testState;
	BOOL m_recordingSequence;
	BOOL m_disableCalBusGround;
    UINT m_QfviPinsCount;
};

class INVENTORY_API StiQfviCalibration : public CObject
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

    double  GetTransientDetectHighGain  (int pin, int range) const {return  m_transientDetectHighSet  [pin][range].gain;}
    void    SetTransientDetectHighGain  (int pin, int range, double value) {m_transientDetectHighSet  [pin][range].gain = value;}
    double  GetTransientDetectHighOffset(int pin, int range) const {return  m_transientDetectHighSet  [pin][range].offset;}
    void    SetTransientDetectHighOffset(int pin, int range, double value) {m_transientDetectHighSet  [pin][range].offset = value;}
    double  GetTransientDetectLowGain  (int pin, int range) const {return  m_transientDetectLowSet  [pin][range].gain;}
    void    SetTransientDetectLowGain  (int pin, int range, double value) {m_transientDetectLowSet  [pin][range].gain = value;}
    double  GetTransientDetectLowOffset(int pin, int range) const {return  m_transientDetectLowSet  [pin][range].offset;}
    void    SetTransientDetectLowOffset(int pin, int range, double value) {m_transientDetectLowSet  [pin][range].offset = value;}

    double  GetPowerSupplyGain   (int pin, int rail) const {QFVI_DEBUG_ASSERT(rail<QFVI_RAIL_MAX); return  m_powerSupplySet[pin][rail].gain;}
	void    SetPowerSupplyGain   (int pin, int rail, double value) {QFVI_DEBUG_ASSERT(rail<QFVI_RAIL_MAX); m_powerSupplySet[pin][rail].gain = value;}
	double  GetPowerSupplyOffset (int pin, int rail) const {QFVI_DEBUG_ASSERT(rail<QFVI_RAIL_MAX); return  m_powerSupplySet[pin][rail].offset;}
	void    SetPowerSupplyOffset (int pin, int rail, double value) {QFVI_DEBUG_ASSERT(rail<QFVI_RAIL_MAX); m_powerSupplySet[pin][rail].offset = value;}



	STEPREG  GetLowZOffset (int pin, int range) const {return  m_lowZOffsetDac[pin][range];}
	void    SetLowZOffset (int pin, int range, STEPREG value) {m_lowZOffsetDac[pin][range] = value;}

	STEPREG  GetHighZOffset (int pin, int range) const {return  m_highZOffsetDac[pin][range];}
	void    SetHighZOffset (int pin, int range, STEPREG value) {m_highZOffsetDac[pin][range] = value;}



    StiQfviCalibration ();
    StiQfviCalibration (const StiQfviCalibration&);
    StiQfviCalibration& operator = (const StiQfviCalibration&);
    virtual ~StiQfviCalibration ();

	// Serialization support items
	void Serialize(CArchive& ar);
	void SerializeTextOut(CStdioFile& outFile);
	int SerializeTextIn(CStdioFile& inFile);
    bool isPHXTester();

private:
    STEPREG   m_analogSpareDac;
    STEPREG   m_analogCmrDac           [QFVIX_PINS][QFVIX_PINS];
    STEPREG   m_vMeterCmrDac           [QFVIX_PINS][QFVIX_PINS];
    STEPREG   m_cmrDac                 [QFVIX_PINS];
    CalFactor m_forceSet               [QFVIX_PINS][QFVI_RANGE_MAX];
    CalFactor m_measureSet             [QFVIX_PINS][QFVI_RANGE_MAX];
    CalFactor m_transientDetectHighSet [QFVIX_PINS][QFVI_RANGE_MAX];
    CalFactor m_transientDetectLowSet  [QFVIX_PINS][QFVI_RANGE_MAX];
    CalFactor m_vMeterSet              [QFVIX_PINS][QFVI_RANGE_MAX];
    STEPREG   m_lowZOffsetDac          [QFVIX_PINS][QFVI_RANGE_MAX];
    STEPREG   m_highZOffsetDac         [QFVIX_PINS][QFVI_RANGE_MAX];
	CalFactor m_powerSupplySet         [QFVIX_PINS][QFVI_RAIL_MAX];
    UINT m_QfviPinsCount;
};

struct QfviChannelFifo
{
	int  m_setupSampleCount;
	UINT m_measureStart;
	UINT m_measureEnd;
	QFVI_MEASURE_TAG m_measureTags[QFVI_FIFO_SIZE];
    int  m_fifoCount;
    UINT m_fifoStart;
    UINT m_fifoEnd;
    STEPREG m_fifoQueue [QFVI_FIFO_SIZE];
};



class INVENTORY_API StiQfviBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    const StiQfviShadow& GetShadow (void) const {return m_shadow;}
	      StiQfviShadow& ModShadow (void)       {return m_shadow;}
    StiQfviBoard ();
    StiQfviBoard (const StiQfviBoard&);
    StiQfviBoard& operator = (const StiQfviBoard&);
    virtual ~StiQfviBoard ();

	// Serialization support items
	void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);
    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    void ResetRegisterShadow (void);  
//    BOOL IsStateChanged(UINT pin, QFVI_CHANNEL_MODE mode, QFVI_RANGES fRange, BOOL ampMeterCompensation)
//                      {return m_shadow.IsStateChanged(pin, mode, fRange,  ampMeterCompensation);}

	void ShadowForce  (UINT pin, double force) {m_shadow.SetForce(pin, force);}
	void ShadowBandWidth (UINT pin, double bw) {m_shadow.SetBandWidth(pin, bw);}
	void ShadowLoopGain (UINT pin, double bw) {m_shadow.SetLoopGain(pin, bw);}
    void ShadowVClamps(UINT pin, double vClampHi, double vClampLo, QFVI_RANGES clampRange)
                      {m_shadow.SetVClamps (pin, vClampHi, vClampLo, clampRange);}
    void ShadowIClamps(UINT pin, double iClampHi, double iClampLo, QFVI_RANGES clampRange)
                      {m_shadow.SetIClamps (pin, iClampHi, iClampLo, clampRange);}
    void ShadowMeasure(UINT pin, double measureValue, QFVI_RANGES range, QFVI_CHANNEL_MODE mode, int average) 
                      {m_shadow.SetMeasure(pin, measureValue, range, mode, average);}
    void UpdateShadowMeasureValue(UINT pin, double measureValue) 
                      {m_shadow.UpdateMeasureValue(pin, measureValue);} 
    void ShadowRange (UINT pin, QFVI_RANGES range, QFVI_CHANNEL_MODE mode) 
                      {m_shadow.SetRange(pin, range, mode);}
    void ShadowMeasureSetup(UINT pin, int measureSamples, QFVI_MEASURE_MODE mode, SYNCBUS_LINE line, double period) 
                      {m_shadow.SetMeasureSetup(pin, measureSamples, mode, line, period);}
    void ShadowSetMeasure(UINT pin, QFVI_CHANNEL_MODE mode, QFVI_RANGES range, BOOL filter) 
                      {m_shadow.SetSetMeasure(pin, mode, range, filter);}
    void ShadowRelay (UINT pin, QFVI_RELAY_SET set, QFVI_RELAY_COMMAND command) {m_shadow.SetRelay(pin, set, command);}
    void ShadowConnection (UINT pin, QFVI_CONNECTION_MODE connection, QFVI_SWITCH_MODE switchMode) 
                      {m_shadow.SetConnection(pin, connection, switchMode);}
    void ShadowGateControl (UINT pin, QFVI_GATE_SOURCE source, QFVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
                      {m_shadow.SetGateControl(pin, source, mode, line);}
    void ShadowGateTime (UINT pin, double onTime) {m_shadow.SetGateTime(pin, onTime);}
	
    void ShadowPowerRails  (UINT pin, double posRail, double negRail, double posRailDac, double negRailDac, QFVI_POWER_RAIL qfvi_switch) {m_shadow.SetPowerRails(pin, posRail, negRail, posRailDac, negRailDac, qfvi_switch);}
	void SetPowerRailsMode (UINT pin, int automatic) {m_shadow.SetPowerRailsMode(pin, automatic);}
	int GetPowerRailsMode (UINT pin) {return m_shadow.GetPowerRailsMode(pin);}

	void ShadowAmpMeterComp(UINT pin, int comp) {m_shadow.SetAmpMeterComp(pin, comp);}
	void ShadowModulation  (UINT pin, int mode) {m_shadow.SetModulation(pin, mode);}
	void ShadowClampAlarms (UINT pin, QFVI_CLAMP_ALARM_STATE alarm) {m_shadow.SetClampAlarms(pin, alarm);}
    void ShadowGateAlarms  (UINT pin, QFVI_GATE_ALARM_STATE alarm)  {m_shadow.SetGateAlarms (pin, alarm);}
	void ShadowTransientDetectAlarms (UINT pin, QFVI_TRANSIENT_ALARM_STATE alarm, QFVI_TRANSIENT_ALARM_STATE mask = QFVI_TRANSIENT_ALARM_BOTH)
					  {m_shadow.SetTransientDetectAlarms(pin, alarm, mask);}
    void ShadowGateOffMode (UINT pin, QFVI_GATEOFF_MODE mode)  {m_shadow.SetGateOffMode (pin, mode);}

	void ShadowCalBusGroundDisabled (BOOL mode)  {m_shadow.SetCalBusGroundDisabled(mode);}
	BOOL IsCalBusGroundDisabled () {return m_shadow.GetCalBusGroundDisabled();}
    
    void ShadowInterconnectMode  (UINT pin, const char* mode, int masterChannel, int iShareMaster, int intChanNum) {m_shadow.SetInterconnectMode (pin, mode, masterChannel, iShareMaster, intChanNum);}

    int GetGated (UINT pin) const {return m_shadow.GetGated(pin);}
    void SetGated (UINT pin, int in) {m_shadow.SetGated(pin, in);}
	StiQfviCalibration* GetCalibration (void) {return &m_calibration;}
    QfviHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
	char* GetSequenceHs() {return m_shadow.GetSequenceHs();} //!Note that Sequencer object is responsible for freeing memory pointer received via this call!
	void ApplySequenceHs(char* hs) {m_shadow.UpdateShadow((QfviHardwareStatus*)hs); }
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
    BOOL AddMeasureTag  (UINT sequenceTag);
    BOOL AddMeasureTag (UINT pin, QFVI_CHANNEL_MODE mode, QFVI_RANGES range, int samples);
    QFVI_MEASURE_TAG GetNextMeasureTag (UINT pin);
    void ResetMeasureTags (UINT pin);
    int  GetSetupSampleCount (UINT pin) const {return m_fifo[pin].m_setupSampleCount;}
    void ResetFifoQueue (UINT pin);
    int  GetFifoQueueCount (UINT pin)  const {return (pin<QFVIX_PINS)?m_fifo[pin].m_fifoCount:-1;} // SPR114552_DROTH
    BOOL IsRegisterIllegal    (UINT address);
    BOOL IsRegisterNoShadow   (UINT address);
    BOOL IsRegisterMustShadow (UINT address);
	BOOL SetupSequenceRegisterShadow ();
	void RemoveSequenceRegisterShadow ();
	UINT QfviPinsCount() {return m_QfviPinsCount;}
    void ShadowSetTransientDetect (UINT pin, QFVI_CHANNEL_MODE VImode, QFVI_TRANSIENT_STATUS limMode, double highlimit, double lowlimit, int enable)
                      {m_shadow.SetTransientDetect (pin, VImode, limMode, highlimit, lowlimit, enable);}
    void ShadowSetTransientDetectEnable (UINT pin, int enable)
                      {m_shadow.SetTransientDetectEnable (pin, enable);}
    
    void ShadowFifoCount(UINT pin, int numberFifoSamples, int samples, BOOL waitForFifo_en) {SetFifoCount(pin, numberFifoSamples, samples, waitForFifo_en);} //SPR160038
    BOOL SetFifoCount(UINT pin, int numberFifoSamples, int samples, BOOL waitForFifo_en); //SPR160038
    int GetFifoCount (UINT pin)  const {return (pin<QFVIX_PINS) ? m_numberFifoSamples[pin] : -1;} //SPR160038
    BOOL IsWaitForFifo (UINT pin)  const {return (pin<QFVIX_PINS) ? m_waitForFifo_en[pin] : FALSE;} //SPR160038
    int GetMeasureSamples (UINT pin)  const {return (pin<QFVIX_PINS) ? m_samples[pin] : -1;} //SPR160038

private:
    UINT AddToMeasurePointer (UINT pointer, UINT increment);
    StiQfviShadow m_shadow;
    StiQfviCalibration m_calibration;
    int  m_setupSampleCount;
    UINT m_measureStart;
    UINT m_measureEnd;
    UINT m_QfviPinsCount;

	//Per channel measure tags
	QfviChannelFifo m_fifo[QFVIX_PINS];
	int m_numberFifoSamples[QFVIX_PINS]; //SPR160038
	BOOL m_waitForFifo_en[QFVIX_PINS]; //SPR160038
	int m_samples[QFVIX_PINS]; //SPR160038
};

#endif // __cplusplus

#endif
