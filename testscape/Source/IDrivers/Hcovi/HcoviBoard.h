//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// HCOVI board status and calibration information.
//---------------------------------------------------------------------------

#ifndef HcoviBoard_H
#define HcoviBoard_H

#include "TestHeadBoard.h"
#include "ViFifo.h"
#include "HcoviBoardEnums.h"

#define HCOVI_PINS 8

#define HCOVI_MEASURE_TAG unsigned short
#define HCOVI_INVALID_MEASURE_TAG 0xFFFF
#define HCOVI_RANGE_MAX HCOVI_RANGE_AUTO
#define MAX_PARALLELED_CHANNELS 16
#define HCOVI_PIN_NAME_LENGTH 24

struct HcoviParallelList
{
    UINT slots [MAX_PARALLELED_CHANNELS];
    UINT pins  [MAX_PARALLELED_CHANNELS];
    int  count;
};

struct HcoviDeviantCompensation
{
    BOOL                traceActive;
    HCOVI_RANGES        range;
    double              gain;
    double              time;
    double              capacitance;
};

struct HcoviModeParms
{
    double              forceDac  ;
    double              clampHiDac;
    double              clampLoDac;
    HCOVI_RANGES        range     ;
    HCOVI_RANGES        clampRange;
    int                 paralleledWithThisMaster;
};

struct HcoviChannelState
{
    double              forceDac;
    double              forceDacParallel;
    double              clampHiDac;
    double              clampLoDac;
    double              clampHiDacParallel;
    double              clampLoDacParallel;
    double              lastMeasure;
    double              lastVoltageMeasure;
    double              lastCurrentMeasure;
    double              measurePeriod;
    double              lastMeasurePeriod;
    int                 averageCount;
    int                 measureSamples;
    BOOL                gated;
    HCOVI_RANGES        range;
    HCOVI_RANGES        clampRange;
    HCOVI_RANGES        voltageMeasureRange;
    HCOVI_RANGES        currentMeasureRange;
    HCOVI_RANGES        lastVoltageMeasureRange;
    HCOVI_RANGES        lastCurrentMeasureRange;
    HCOVI_RANGES        lastMeasureRange;
    HCOVI_COMP_GAIN2    compensationGain2;
    HCOVI_COMP_GAIN1    compensationGain1;
    HCOVI_COMP_TIME     compensationTime;
    HCOVI_COMP_DCTEST   compensationDCTest;
    double              compensationCap;    // Current setting by cap on master
    double              compensationCapGain;// On Master and Slaves
    double              compensationCapTime;// On Master and Slaves
    BOOL                safeSettingsActive;
    HcoviDeviantCompensation deviantCompensation;   // Tracked on master
    HCOVI_CHANNEL_MODE  lastMeasureMode;
    HCOVI_CHANNEL_MODE  measureMode;
    HCOVI_CHANNEL_MODE  mode;
    HCOVI_CONNECTION_MODE connection;
    HCOVI_CONNECTION_MODE analogConnection;
    BOOL                measureSenseConnected;
    HCOVI_SWITCH_MODE   switchMode;
    HCOVI_MEASURE_MODE  measureSetupMode;
    BOOL                measureIsSetup;
    SYNCBUS_LINE        measureSyncbusLine;
    HCOVI_CLAMP_ALARM_STATE clampAlarms;
    BOOL                clampAlarmPlus;
    BOOL                clampAlarmMinus;
    BOOL                temperatureAlarm;
    HCOVI_RELAY_COMMAND relays [HCOVI_RELAY_OUTPUT];
    BOOL                internalSlaves[HCOVI_PINS];
    HCOVI_PARALLEL_STATE parallelState;
    int                 paralleledWithThisMaster;
    char                masterPinName[HCOVI_PIN_NAME_LENGTH];
    BOOL                externalSlave;
    HCOVI_CHANNEL_MODE  modeIndex;
    HcoviModeParms      modeParms[HCOVI_MODE_DIFFERENTIAL];
    HCOVI_CHANNEL_MODE  measureModeIndex;
    HCOVI_RANGES        measureRanges[HCOVI_MODE_DIFFERENTIAL + 1];
    HCOVI_RELAY_COMMAND localGroundSense;
    int                 analogForceLine;
    int                 analogSenseLine;
    double              boardTemperature;
    int                 FIFOCount;
    int                 samplesReadFromFIFO;
    int                 pinNumber;  // Envision resource number;
};

#define HCOVI_FIFO_SIZE          4096

#define HCOVI_HS_KEY 0xFEFDFCFB

#ifdef __cplusplus // Required for compatibility with CVI

struct HcoviHardwareStatus
{
    int m_key;
    HCOVI_RELAY_COMMAND abRelays    [HCOVI_RELAY_ABUS4 + 1];
    HCOVI_RELAY_COMMAND gsRelays    [HCOVI_RELAY_CAL_GND  + 1];
    HCOVI_PARALLEL_BUS  masterBus;
    HCOVI_PARALLEL_BUS  slaveBus;
    HcoviChannelState channelStatus [HCOVI_PINS];
};

class INVENTORY_API StiHcoviShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    BOOL IsStateChanged (UINT pin, HCOVI_CHANNEL_MODE mode, HCOVI_RANGES fRange);
    BOOL AreClampsChanged(UINT pin, double clampHi, double clampLo);
    BOOL IsIMeasureChanged(UINT pin, HCOVI_RANGES iMeasureRange);
    void SetForce       (UINT pin, double force);
    void SetClamps      (UINT pin, double clampHi, double clampLo, HCOVI_RANGES clampRange);
    void SetSetMeasure  (UINT pin, HCOVI_CHANNEL_MODE mode, HCOVI_RANGES range);
    void SetSetMeasureCurrent (UINT pin, HCOVI_RANGES range);
    void SetMeasureSetup(UINT pin, int measureSamples, double period, HCOVI_MEASURE_MODE mode, SYNCBUS_LINE line);
    void SetMeasure     (UINT pin, double measuredValue, HCOVI_RANGES range, HCOVI_CHANNEL_MODE mode, int average);
    void SetRange       (UINT pin, HCOVI_RANGES range, HCOVI_CHANNEL_MODE mode);
    void SetRelay       (UINT pin, HCOVI_RELAY_SET set, HCOVI_RELAY_COMMAND command);
    void SetCompensation(UINT pin, HCOVI_COMP_GAIN1 gain1, HCOVI_COMP_GAIN2 gain2, HCOVI_COMP_TIME time, HCOVI_COMP_DCTEST dcTest);
    void SetCompensationUser (UINT pin, double gain, double time);
    void GetCompensationUser (UINT pin, double& gain, double& time);
    void SetCompensationCap  (UINT pin, double capacitance);
    void SetCompensationDeviantRange (UINT pin, double capacitance, HCOVI_RANGES iRange, double gain, double time, BOOL active);
    void SetABRelay     (HCOVI_BOARD_RELAY_SET relay, HCOVI_RELAY_COMMAND command);
    void SetGSRelay     (HCOVI_GS_RELAY relay,  HCOVI_RELAY_COMMAND command);
    void SetConnection  (UINT pin, HCOVI_CONNECTION_MODE connection, HCOVI_SWITCH_MODE switchMode);
    void SetAnalogConnection (UINT pin, HCOVI_CONNECTION_MODE connection);
    void SetBoardTemperature  (double temperature);
    void SetFIFOCount   (int count);
    int  GetFIFOCount (UINT chan) const; // SPR114552_DROTH
    void IncrementSamplesReadFromFIFO (void);
    void ClearSamplesReadFromFIFO     (void);
    void SetClampAlarms (UINT pin, HCOVI_CLAMP_ALARM_STATE alarm);
    void SetTemperatureAlarm (UINT pin, BOOL alarm);
    void SetParallel    (UINT masterPin, UINT slavePin, BOOL parallel, const char* masterPinName);
    void SetParallelCount (UINT masterPin, int count, BOOL parallel);
    void SetExternalSlave(UINT slavePin, BOOL parallel);
    void SetMasterBus   (HCOVI_PARALLEL_BUS master);
    void SetSlaveBus    (HCOVI_PARALLEL_BUS slave);
    void SetPinNumber   (UINT pin, int pinNumber);
    BOOL IsDeviantSetup (UINT pin, double capacitance, HCOVI_RANGES iRange) const;
    HCOVI_RANGES GetVoltageMeasureRange (UINT pin) const;
    HCOVI_RANGES GetCurrentMeasureRange (UINT pin) const;
    HCOVI_CHANNEL_MODE GetMeasureMode (UINT pin) const;
    HCOVI_RANGES GetClampRange   (UINT pin) const;
    HCOVI_RANGES GetRange        (UINT pin) const;
    HCOVI_CHANNEL_MODE GetMode   (UINT pin) const;
    HCOVI_SWITCH_MODE GetSwitchMode (UINT pin) const;
	double GetForce             (UINT pin) const;
	double GetClampHi           (UINT pin) const;
	double GetClampLo           (UINT pin) const;
    HCOVI_COMP_TIME GetCompensationTime  (UINT pin) const;
    BOOL GetDeviantCompSettings (UINT pin, double* gain, double* time) const;
    int  GetPinNumber           (UINT pin) const;
    BOOL GetParallelChannelList (UINT pin, HcoviParallelList& list);
    BOOL GetBase1ParallelChannelList (UINT pin, HcoviParallelList& list);
    HCOVI_PARALLEL_STATE GetParallelState (UINT pin) const;

    BOOL   GetGated     (UINT pin) const;
    void   SetGated     (UINT pin, BOOL in);

    StiHcoviShadow ();
    StiHcoviShadow (const StiHcoviShadow&);
    StiHcoviShadow& operator = (const StiHcoviShadow&);
    virtual ~StiHcoviShadow ();
    // Hardware status structure accessors go here.
    
          HcoviChannelState* GetChannelStatePtr (UINT pin);
    const HcoviChannelState& GetChannel(UINT pin) const;
    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
    HcoviHardwareStatus* GetHs(void);
    void SetTestState (UINT pin, HcoviChannelState* testState);
    void SwitchModeIndex (UINT pin);
    void SwitchMeasureModeIndex (UINT pin);
private:
    HcoviChannelState*      GetChannelPtr(UINT pin);
    HcoviHardwareStatus*    m_hs;        // Shared memory.
    HcoviChannelState*      m_testState;
    UINT testPin;
    HcoviHardwareStatus     m_altHs;
};

class INVENTORY_API StiHcoviCalibration : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    double  GetForceGain        (int pin, int range) const {return  m_forceSet  [pin][range].gain;}
    void    SetForceGain        (int pin, int range, double value) {m_forceSet  [pin][range].gain = value;}
    double  GetForceOffset      (int pin, int range) const {return  m_forceSet  [pin][range].offset;}
    void    SetForceOffset      (int pin, int range, double value) {m_forceSet  [pin][range].offset = value;}
    double  GetMeasureGain      (int pin, int range) const {return  m_measureSet[pin][range].gain;}
    void    SetMeasureGain      (int pin, int range, double value) {m_measureSet[pin][range].gain = value;}
    double  GetMeasureOffset    (int pin, int range) const {return  m_measureSet[pin][range].offset;}
    void    SetMeasureOffset    (int pin, int range, double value) {m_measureSet[pin][range].offset = value;}
    double  GetParallelMeasureGain  (int pin, int slaves, int range) const;
    void    SetParallelMeasureGain  (int pin, int slaves, int range, double value);
    double  GetParallelMeasureOffset(int pin, int slaves, int range) const;
    void    SetParallelMeasureOffset(int pin, int slaves, int range, double value);

    StiHcoviCalibration ();
    StiHcoviCalibration (const StiHcoviCalibration&);
    StiHcoviCalibration& operator = (const StiHcoviCalibration&);
    virtual ~StiHcoviCalibration ();

	// Serialization support items
	void Serialize(CArchive& ar);
	void SerializeTextOut(CStdioFile& outFile);
	int SerializeTextIn(CStdioFile& inFile);
    static int StringToRangeEnum (const char * string);
private:
    void LoadCompatible  (CalFactor parallelMeasureCSet [HCOVI_PINS][HCOVI_RANGE_MAX]);
    void StoreCompatible (CalFactor parallelMeasureCSet [HCOVI_PINS][HCOVI_RANGE_MAX]);
    CalFactor m_forceSet           [HCOVI_PINS][HCOVI_RANGE_MAX];
    CalFactor m_measureSet         [HCOVI_PINS][HCOVI_RANGE_MAX];
    CalFactor m_parallelMeasureSet [HCOVI_PINS/2][HCOVI_PINS][HCOVI_RANGE_MAX - HCOVI_RANGE_1A];
};

class INVENTORY_API StiHcoviBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    const StiHcoviShadow& GetShadow (void) const {return m_shadow;}
          StiHcoviShadow& ModShadow (void)       {return m_shadow;}
    StiHcoviBoard ();
    StiHcoviBoard (const StiHcoviBoard&);
    StiHcoviBoard& operator = (const StiHcoviBoard&);
    virtual ~StiHcoviBoard ();

	// Serialization support items
	void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);
    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    void ResetRegisterShadow (void); 
    BOOL GetParallelChannelList (UINT pin, HcoviParallelList& list)
                      {return m_shadow.GetParallelChannelList (pin, list);}
    BOOL GetBase1ParallelChannelList (UINT pin, HcoviParallelList& list)
                      {return m_shadow.GetBase1ParallelChannelList (pin, list);}
    BOOL IsStateChanged(UINT pin, HCOVI_CHANNEL_MODE mode, HCOVI_RANGES fRange)
                      {return m_shadow.IsStateChanged(pin, mode, fRange);}
    BOOL AreClampsChanged(UINT pin, double clampHi, double clampLo)
                      {return m_shadow.AreClampsChanged (pin, clampHi, clampLo);}
    BOOL IsIMeasureChanged(UINT pin, HCOVI_RANGES iMeasureRange)
                      {return m_shadow.IsIMeasureChanged (pin, iMeasureRange);}
    void ShadowForce  (UINT pin, double force) {m_shadow.SetForce(pin, force);}
    void ShadowClamps (UINT pin, double clampHi, double clampLo, HCOVI_RANGES clampRange)
                      {m_shadow.SetClamps (pin, clampHi, clampLo, clampRange);}
    void ShadowMeasure(UINT pin, double measureValue, HCOVI_RANGES range, HCOVI_CHANNEL_MODE mode, int average) 
                      {m_shadow.SetMeasure(pin, measureValue, range, mode, average);}
    void ShadowRange (UINT pin, HCOVI_RANGES range, HCOVI_CHANNEL_MODE mode) 
                      {m_shadow.SetRange(pin, range, mode);}
    void ShadowMeasureSetup(UINT pin, int measureSamples, double period, HCOVI_MEASURE_MODE mode, SYNCBUS_LINE line) 
                      {m_shadow.SetMeasureSetup(pin, measureSamples, period, mode, line);}
    void ShadowSetMeasure(UINT pin, HCOVI_CHANNEL_MODE mode, HCOVI_RANGES range) 
                      {m_shadow.SetSetMeasure(pin, mode, range);}
    void ShadowSetMeasureCurrent(UINT pin, HCOVI_RANGES range) {m_shadow.SetSetMeasureCurrent(pin, range);}
    void ShadowABRelay (HCOVI_BOARD_RELAY_SET relay, HCOVI_RELAY_COMMAND command) {m_shadow.SetABRelay(relay, command);}
    void ShadowGSRelay (HCOVI_GS_RELAY relay,  HCOVI_RELAY_COMMAND command) {m_shadow.SetGSRelay (relay, command);}
    void ShadowRelay (UINT pin, HCOVI_RELAY_SET set, HCOVI_RELAY_COMMAND command) {m_shadow.SetRelay(pin, set, command);}
    void ShadowCompensation(UINT pin, HCOVI_COMP_GAIN1 gain1, HCOVI_COMP_GAIN2 gain2, HCOVI_COMP_TIME time, HCOVI_COMP_DCTEST dcTest) 
                      {m_shadow.SetCompensation(pin, gain1, gain2, time, dcTest);}
    void ShadowCompensationUser (UINT pin, double gain, double time)
                      {m_shadow.SetCompensationUser(pin, gain, time);}
    void GetCompensationUser (UINT pin, double& gain, double &time)
                      {m_shadow.GetCompensationUser(pin, gain, time);}
    void ShadowCompensationCap  (UINT pin, double capacitance)
                      {m_shadow.SetCompensationCap(pin, capacitance);}
    void ShadowCompensationDeviantRange (UINT pin, double capacitance, HCOVI_RANGES iRange, double gain, double time, BOOL active)
                      {m_shadow.SetCompensationDeviantRange(pin, capacitance, iRange, gain, time, active);}
    void ShadowConnection (UINT pin, HCOVI_CONNECTION_MODE connection, HCOVI_SWITCH_MODE switchMode) 
                      {m_shadow.SetConnection(pin, connection, switchMode);}
    void ShadowAnalogConnection (UINT pin, HCOVI_CONNECTION_MODE connection) {m_shadow.SetAnalogConnection(pin, connection);}
    void ShadowBoardTemperature (double temperature) {m_shadow.SetBoardTemperature (temperature);}
    void ShadowFIFOCount (int count) {m_shadow.SetFIFOCount (count);}
    void ShadowClearReadCount (void) {m_shadow.ClearSamplesReadFromFIFO ();}
    void ShadowIncrementReadCount (void) {m_shadow.IncrementSamplesReadFromFIFO ();}
    void ShadowClampAlarms (UINT pin, HCOVI_CLAMP_ALARM_STATE alarm) {m_shadow.SetClampAlarms(pin, alarm);}
    void ShadowTemperatureAlarm (UINT pin, BOOL alarm) {m_shadow.SetTemperatureAlarm(pin, alarm);}

    void ShadowParallel    (UINT masterPin, UINT slavePin, BOOL parallel, const char* masterPinName)  {m_shadow.SetParallel (masterPin, slavePin, parallel, masterPinName);}
    void ShadowParallelCount (UINT masterPin, int count, BOOL parallel)  {m_shadow.SetParallelCount (masterPin, count, parallel);}
    void ShadowExternalSlave (UINT slavePin, BOOL parallel){m_shadow.SetExternalSlave(slavePin, parallel);}
    void ShadowMasterBus   (HCOVI_PARALLEL_BUS master)      {m_shadow.SetMasterBus   (master);}
    void ShadowSlaveBus    (HCOVI_PARALLEL_BUS slave)       {m_shadow.SetSlaveBus    (slave);}
    void ShadowPinNumber   (UINT pin, int pinNumber)        {m_shadow.SetPinNumber (pin, pinNumber);}
    HCOVI_PARALLEL_STATE GetParallelState (UINT pin) const {return m_shadow.GetParallelState(pin);}
    BOOL GetGated (UINT pin) const {return m_shadow.GetGated(pin);}
    void SetGated (UINT pin, BOOL in) {m_shadow.SetGated(pin, in);}
    StiHcoviCalibration* GetCalibration (void) {return &m_calibration;}
    HcoviHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
    static HCOVI_RANGES RangeFromString (const char* rangeString);
    BOOL AddMeasureTag (UINT sequenceTag);
    BOOL AddMeasureTag (UINT pin, UINT diffPin, HCOVI_CHANNEL_MODE mode, HCOVI_RANGES range, int samples);
    HCOVI_MEASURE_TAG GetNextMeasureTag ();
    void ResetMeasureTags ();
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
    StiHcoviShadow m_shadow;
    StiHcoviCalibration m_calibration;
    int  m_setupSampleCount;
    UINT m_measureStart;
    UINT m_measureEnd;
    HCOVI_MEASURE_TAG m_measureTags[HCOVI_FIFO_SIZE];
    int  m_fifoCount;
    UINT m_fifoStart;
    UINT m_fifoEnd;
    STEPREG m_fifoQueue [HCOVI_FIFO_SIZE];
};

#endif // __cplusplus

#endif
