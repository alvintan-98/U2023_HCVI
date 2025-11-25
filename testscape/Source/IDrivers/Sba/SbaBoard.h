//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#ifndef SbaBoard_H
#define SbaBoard_H

#include "TestHeadBoard.h"

#define SBA_HS_KEY  0x105090DF
#define SSBA_HS_KEY 0x105090FF


typedef enum
{   
    SBA_DUT_TRIGGER_ONLY = 0,
    SBA_DUT_TRIGGER_CLK
}   SBA_DUT_RECEIVE_MODE;

typedef enum
{   
    SBA_RELAY_OPEN = 0,
    SBA_RELAY_CLOSE
}   SBA_RELAY_STATE;

typedef enum
{   
    SBA_RELAY_LO_SENSE_CAL = 0,     // K2
    SBA_RELAY_LO_FORCE_CAL,         // K3
    SBA_RELAY_HI_FORCE_CAL,         // K4
    SBA_RELAY_HI_SENSE_CAL,         // K5
    SBA_RELAY_GUARD_CAL,            // K6
    SBA_RELAY_GUARD_GND,            // K7
    SBA_RELAY_LO_FORCE_ANA1,        // K8
    SBA_RELAY_LO_SENSE_ANA2,        // K9
    SBA_RELAY_HI_FORCE_ANA1,        // K10
    SBA_RELAY_HI_SENSE_ANA2,        // K11
    SBA_RELAY_HI_FORCE_ANA3,        // K12
    SBA_RELAY_HI_SENSE_ANA4,        // K13
    SBA_RELAY_LO_FORCE_GND,         // K14
    SBA_RELAY_LO_SENSE_GND         // K15
}   SBA_CAL_RELAY_SET;

typedef enum
{   
    SSBA_RELAY_HIGUARD_DVM = 0,     // K35
    SSBA_RELAY_IMEASURE_DVM,        // K20
    SSBA_RELAY_HS_DVM,              // K19
    SSBA_RELAY_HF_DVM,              // K18
    SSBA_RELAY_LF_DVM,              // K17
    SSBA_RELAY_LS_DVM               // K16
}   SSBA_DVM_RELAY_SET;

typedef enum
{   
    SBA_RELAY_VMEASURE_DVM = 0,
    SBA_RELAY_IMEASURE_DVM
}   SBA_DVM_RELAY_SET;

typedef enum
{   
    SBA_RELAY_ANALOGOUT1 = 0,
    SBA_RELAY_ANALOGOUT2,
    SBA_RELAY_ANALOGOUT3,
    SBA_RELAY_ANALOGOUT4,
    SBA_RELAY_DUT_ANALOGOUT1,
    SBA_RELAY_DUT_ANALOGOUT2,
    SBA_RELAY_DUT_ANALOGOUT3,
    SBA_RELAY_DUT_ANALOGOUT4
}   SBA_ANALOG_RELAY_SET;

typedef enum
{   
    SBA_RELAY_ANALOG1_OUT = 0,
    SBA_RELAY_ANALOG2_OUT,
    SBA_RELAY_ANALOG3_IN,
    SBA_RELAY_ANALOG4_IN
}   SBA_ANALOG_MEASURE_RELAY_SET;

typedef enum
{   
    SBA_RELAY_PMU_HI = 0,
    SBA_RELAY_PMU_LO
}   SBA_PMU_CAL_RELAY_SET;

typedef enum
{   
    SBA_KELVIN_HI = 0,
    SBA_KELVIN_LO
}   SBA_KELVIN_SET;

typedef enum
{   
    SBA_DVM_CONN_VOLTAGE = 0,
    SBA_DVM_CONN_CURRENT,
    SBA_DVM_DISCONNECTED
}   SBA_DVM_CONNECTION;

typedef enum
{   
    SBA_DVM_MODE_VOLTAGE = 0,
    SBA_DVM_MODE_CURRENT
}   SBA_DVM_MODE;

typedef enum
{   
    SBA_DVM_RANGE_1V = 0,
    SBA_DVM_RANGE_10V,
    SBA_DVM_RANGE_100V
}   SBA_DVM_VOLTAGE_RANGE;

typedef enum
{   
    SBA_DVM_RANGE_10MA_SLOW = 0,
    SBA_DVM_RANGE_10MA,
    SBA_DVM_RANGE_100MA,
    SBA_DVM_RANGE_1A
}   SBA_DVM_CURRENT_RANGE;

#ifdef __cplusplus // Required for compatibility with Solaris

struct SequenceState
{
    UINT m_handle;
    UINT m_length;
    BOOL m_isScratch;
    char m_name[MAX_SEQ_NAME + 2];
};

struct DVMState
{
    BOOL                    initialized;
    SBA_DVM_CONNECTION      connection;
    SINGLE_CAGE             cage;
    SBA_DVM_MODE            mode;
    UINT                    range;  // Either voltage or current
    BOOL                    remote;
    SBA_DVM_MODE            lastMode;
    double                  lastMeasure;
    double                  lastRange;
    double                  lastResolution;
};

#define TRACKED_SYNC_CONNECTIONS 18
#define PIN_NAME_LENGTH 24

struct AnalogBusConnectionState
{
    TESTHEAD_SLOT_TYPE channelType;
    UINT slot;
    UINT channel;
    char pinName[PIN_NAME_LENGTH];
};

typedef enum
{   
    SYNC_SOURCE_INSTRUMENT = 0,
    SYNC_SOURCE_CAGE,
    SYNC_SOURCE_DUT,
    SYNC_SOURCE_DUT_WITH_CLOCK,
    SYNC_SOURCE_LINE,
    SYNC_SOURCE_SSBI
}   SYNCBUS_CONNECTION_SOURCE;

class SyncBusConnectionState
{
public:
    SyncBusConnectionState (){ memset (this, 0, sizeof (*this)); interCageSyncBusLine = SYNCBUS_LINE_DISABLED;}
//    SyncBusConnectionState (const StiTesterShadow&);
//    SyncBusConnectionState& operator = (const StiTesterShadow&);
//    ~SyncBusConnectionState ();
    BOOL operator == (SyncBusConnectionState&);
    BOOL NotUsed    (void);
    void SetNotUsed (void);

    BOOL master;
    BOOL slave;
    TESTHEAD_SLOT_TYPE channelType;
    UINT slot;
    UINT channel;
    SYNCBUS_LINE interCageSyncBusLine;
    SYNCBUS_CONNECTION_SOURCE interCageSource;
    int  usageMode;
    char pinName[PIN_NAME_LENGTH];
};

struct AnalogBusLineState
{
    AnalogBusConnectionState connectionStatus[TRACKED_SYNC_CONNECTIONS];
};

struct SyncBusLineState
{
    SyncBusConnectionState connectionStatus[TRACKED_SYNC_CONNECTIONS];
};

struct SbaHardwareStatus
{
    int             m_key;
    BOOL            syncBusMasterEnabled[SYNCBUS_LINE_8 + 1];
    BOOL            syncBusSlaveEnabled [SYNCBUS_LINE_8 + 1];
    SBA_RELAY_STATE calBusRelays        [SBA_RELAY_LO_SENSE_GND + 1];
    SBA_RELAY_STATE ssbaDvmRelays       [SSBA_RELAY_LS_DVM      + 1];
    SBA_RELAY_STATE sbaDvmRelays        [SBA_RELAY_IMEASURE_DVM + 1];
    SBA_RELAY_STATE analogBusRelays     [SBA_RELAY_DUT_ANALOGOUT4 + 1];
    SBA_RELAY_STATE analogMeasureRelays [SBA_RELAY_ANALOG4_IN   + 1];
    SBA_RELAY_STATE pmuCalRelays        [SBA_RELAY_PMU_LO       + 1];
    SBA_RELAY_STATE kelvinRelays        [SBA_KELVIN_LO          + 1];
    double          boardTemperature;
    SyncBusLineState syncbusStatus      [SYNCBUS_LINE_8 + 1];
    UINT            syncBusMasterSet    [SYNCBUS_LINE_8 + 1];
    UINT            syncBusSlaveSet     [SYNCBUS_LINE_8 + 1];
};

struct TesterStatus
{
    int m_key;
    SBA_RELAY_STATE interCageABusConnection [CAGE_3 + 1][ABUS_LINE_4 + 1];
    int interCageId [CAGE_4];
    DVMState dvmStatus;
    SyncBusLineState syncbusStatus      [SYNCBUS_LINE_8 + 1];
    UINT            syncBusMasterSet    [SYNCBUS_LINE_8 + 1];
    UINT            syncBusSlaveSet     [SYNCBUS_LINE_8 + 1];
    AnalogBusLineState analogBusStatus  [CAGE_3 + 1][ABUS_LINE_4 + 1];
    UINT            analogBusSet        [CAGE_3 + 1][ABUS_LINE_4 + 1];
};

struct SequencerStatus
{
    int m_key;
    UINT sequencerFreeMemory;
    SequenceState sequenceState [MAX_SEQUENCES];
};

class INVENTORY_API StiTesterShadow : public CObject
{
    public:                                     
    //-------------------- 'get' or 'set' functions--------------
    StiTesterShadow ();
    StiTesterShadow (const StiTesterShadow&);
    StiTesterShadow& operator = (const StiTesterShadow&);
    virtual ~StiTesterShadow ();

    void SetupHardwareStatus (char* ptr, BOOL initialize);
    void SetDVMInit                 (BOOL init);
    void SetDVMConnection           (SBA_DVM_CONNECTION connection, SINGLE_CAGE cage);
    void SetDVMRange                (SBA_DVM_MODE mode, UINT range);
    void SetDVMRemote               (BOOL remote);
    void SetDVMMeasure              (SBA_DVM_MODE mode, double measure, double range, double resolution);
    void SetInterCageABusConnection (int cage, ABUS_LINE line, SBA_RELAY_STATE command);
    void AddSyncBusConnection       (SYNCBUS_LINE line, SyncBusConnectionState& connection);
    void RemoveSyncBusConnection    (SYNCBUS_LINE line, SyncBusConnectionState& connection);
    void AddAnalogBusConnection     (int cage, ABUS_LINE line, AnalogBusConnectionState& connection);
    void RemoveAnalogBusConnection  (int cage, ABUS_LINE line, AnalogBusConnectionState& connection);
    BOOL HardwareStatusValid (void);
    TesterStatus* GetHs      (void);
    void SetTestState        (TesterStatus* testState);
private:
    TesterStatus* m_hs;        // Shared memory.
    TesterStatus* m_testState;
    TesterStatus m_altHs;
};

class INVENTORY_API StiSequencerShadow : public CObject
{
    public:                                     
    //-------------------- 'get' or 'set' functions--------------
    StiSequencerShadow ();
    StiSequencerShadow (const StiSequencerShadow&);
    StiSequencerShadow& operator = (const StiSequencerShadow&);
    virtual ~StiSequencerShadow ();

    void SetSequence         (UINT index, UINT handle, UINT length, BOOL scratch, const char* name);
    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
    SequencerStatus* GetHs   (void);
private:
    SequenceState*   GetSequencePtr(UINT index);
    SequencerStatus* m_hs;        // Shared memory.
    SequencerStatus  m_altHs;
};

class INVENTORY_API StiSbaShadow : public CObject
{
    public:                                     
    //-------------------- 'get' or 'set' functions--------------
    BOOL   GetMasterEnabled (UINT line) const {return m_hs->syncBusMasterEnabled[line];}
    BOOL   GetSlaveEnabled  (UINT line) const {return m_hs->syncBusSlaveEnabled [line];}
    StiSbaShadow ();
    StiSbaShadow (const StiSbaShadow&);
    StiSbaShadow& operator = (const StiSbaShadow&);
    virtual ~StiSbaShadow ();

    void SetMaster                  (UINT line, BOOL enabled);
    void SetSlave                   (UINT line, BOOL enabled);
    void SetCalBusRelay             (SBA_CAL_RELAY_SET set,            SBA_RELAY_STATE command);
    void SetDVMRelay                (SSBA_DVM_RELAY_SET set,           SBA_RELAY_STATE command);
    void SetDVMRelay                (SBA_DVM_RELAY_SET set,            SBA_RELAY_STATE command);
    void SetAnalogBusRelay          (SBA_ANALOG_RELAY_SET set,         SBA_RELAY_STATE command);
    void SetAnalogBusMeasureRelay   (SBA_ANALOG_MEASURE_RELAY_SET set, SBA_RELAY_STATE command);
    void SetPmuCalRelay             (SBA_PMU_CAL_RELAY_SET set,        SBA_RELAY_STATE command);
    void SetKelvinRelay             (SBA_KELVIN_SET set,               SBA_RELAY_STATE command);
    void SetBoardTemperature        (double temperature);
    void AddSyncBusConnection       (SYNCBUS_LINE line, SyncBusConnectionState& connection);
    void RemoveSyncBusConnection    (SYNCBUS_LINE line, SyncBusConnectionState& connection);
    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
    SbaHardwareStatus* GetHs (void);
    void SetTestState        (SbaHardwareStatus* testState);

private:
    SbaHardwareStatus* m_hs;        // Shared memory.
    SbaHardwareStatus* m_testState; // Property Check
    SbaHardwareStatus m_altHs;
};

class INVENTORY_API StiSbaCalibration : public CObject
{
public:                                     
    //-------------------- 'get' or 'set' functions--------------
    double GetAdcMeasureGain (void) const   {return m_adcMeasure.gain;}
    void SetAdcMeasureGain (double value)   {m_adcMeasure.gain = value;}
    double GetAdcMeasureOffset (void) const {return m_adcMeasure.offset;}
    void SetAdcMeasureOffset (double value) {m_adcMeasure.offset = value;}

    StiSbaCalibration ();
    StiSbaCalibration (const StiSbaCalibration&);
    StiSbaCalibration& operator = (const StiSbaCalibration&);
    virtual ~StiSbaCalibration ();

    // Serialization support items
    void Serialize(CArchive& ar);
private:
    CalFactor m_adcMeasure;
};

class INVENTORY_API StiTesterBoard : public StiTestHeadBoard
{
public:                                     
    //-------------------- 'get' or 'set' functions--------------
    StiTesterBoard ();
    StiTesterBoard (const StiTesterBoard&);
    StiTesterBoard& operator = (const StiTesterBoard&);
    virtual ~StiTesterBoard ();

    // Serialization support items
//  void Serialize(CArchive& ar);

    void ShadowDVMInit  (BOOL init) {m_shadow.SetDVMInit (init);}
    void ShadowDVMConnection(SBA_DVM_CONNECTION connection, SINGLE_CAGE cage) {m_shadow.SetDVMConnection (connection, cage);}
    void ShadowDVMRange (SBA_DVM_MODE mode, UINT range) {m_shadow.SetDVMRange (mode, range);}
    void ShadowDVMRemote(BOOL remote) {m_shadow.SetDVMRemote (remote);}
    void ShadowDVMMeasure (SBA_DVM_MODE mode, double measure, double range, double resolution)
        {m_shadow.SetDVMMeasure (mode, measure, range, resolution);}
    void ShadowInterCageABusConnection (int cage, ABUS_LINE line, SBA_RELAY_STATE command) {m_shadow.SetInterCageABusConnection (cage, line, command);}
    void AddSyncBusConnection       (SYNCBUS_LINE line,  SyncBusConnectionState& connection)        {m_shadow.AddSyncBusConnection      (line, connection);}
    void RemoveSyncBusConnection    (SYNCBUS_LINE line,  SyncBusConnectionState& connection)        {m_shadow.RemoveSyncBusConnection   (line, connection);}
    void AddAnalogBusConnection     (int cage, ABUS_LINE line, AnalogBusConnectionState& connection){m_shadow.AddAnalogBusConnection    (cage, line, connection);}
    void RemoveAnalogBusConnection  (int cage, ABUS_LINE line, AnalogBusConnectionState& connection){m_shadow.RemoveAnalogBusConnection (cage, line, connection);}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
    TesterStatus* GetHs (void) {return m_shadow.GetHs();}
    StiTesterShadow *GetShadowPtr(void) {return &m_shadow;}
private:
    StiTesterShadow m_shadow;
};

class INVENTORY_API StiSequencerBoard : public StiTestHeadBoard
{
public:                                     
    //-------------------- 'get' or 'set' functions--------------
    StiSequencerBoard ();
    StiSequencerBoard (const StiSequencerBoard&);
    StiSequencerBoard& operator = (const StiSequencerBoard&);
    virtual ~StiSequencerBoard ();

    void ShadowSequence (UINT index, UINT handle, UINT length, BOOL scratch, const char* name) 
                        {m_shadow.SetSequence (index, handle, length, scratch, name);}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
    SequencerStatus* GetHs (void) {return m_shadow.GetHs();}
    StiSequencerShadow *GetShadowPtr(void) {return &m_shadow;}
private:
    StiSequencerShadow m_shadow;
};

class INVENTORY_API StiSbaBoard : public StiTestHeadBoard
{
public:                                     
    //-------------------- 'get' or 'set' functions--------------
    StiSbaBoard ();
    StiSbaBoard (const StiSbaBoard&);
    StiSbaBoard& operator = (const StiSbaBoard&);
    virtual ~StiSbaBoard ();

    void ResetRegisterShadow    (void);  
    BOOL IsRegisterIllegal      (UINT address);
    BOOL IsRegisterNoShadow     (UINT address);
    BOOL IsRegisterMustShadow   (UINT address);
    // Serialization support items
    void Serialize(CArchive& ar);
    StiSbaCalibration* GetCalibration (void) {return &m_calibration;}
    void ShadowMaster (UINT line, BOOL enabled) {m_shadow.SetMaster(line, enabled);}
    void ShadowSlave  (UINT line, BOOL enabled) {m_shadow.SetSlave (line, enabled);}
    void ShadowCalRelay               (SBA_CAL_RELAY_SET set,           SBA_RELAY_STATE command) {m_shadow.SetCalBusRelay (set, command);}
    void ShadowDVMRelay               (SSBA_DVM_RELAY_SET set,          SBA_RELAY_STATE command) {m_shadow.SetDVMRelay    (set, command);}
    void ShadowDVMRelay               (SBA_DVM_RELAY_SET set,           SBA_RELAY_STATE command) {m_shadow.SetDVMRelay    (set, command);}
    void ShadowAnalogBusRelay         (SBA_ANALOG_RELAY_SET set,        SBA_RELAY_STATE command) {m_shadow.SetAnalogBusRelay (set, command);}
    void ShadowAnalogBusMeasureRelay  (SBA_ANALOG_MEASURE_RELAY_SET set,SBA_RELAY_STATE command) {m_shadow.SetAnalogBusMeasureRelay (set, command);}
    void ShadowPmuCalRelay            (SBA_PMU_CAL_RELAY_SET set,       SBA_RELAY_STATE command) {m_shadow.SetPmuCalRelay (set, command);}
    void ShadowKelvinRelay            (SBA_KELVIN_SET set,              SBA_RELAY_STATE command) {m_shadow.SetKelvinRelay (set, command);}
    void ShadowBoardTemperature       (double temperature)                                       {m_shadow.SetBoardTemperature (temperature);}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    void AddSyncBusConnection    (SYNCBUS_LINE line, SyncBusConnectionState& connection) {m_shadow.AddSyncBusConnection (line, connection);}
    void RemoveSyncBusConnection (SYNCBUS_LINE line, SyncBusConnectionState& connection) {m_shadow.RemoveSyncBusConnection (line, connection);}
    BOOL HardwareStatusValid  (void) {return m_shadow.HardwareStatusValid();}
    SbaHardwareStatus* GetHs  (void) {return m_shadow.GetHs();}
    StiSbaShadow *GetShadowPtr(void) {return &m_shadow;}
private:
    StiSbaShadow m_shadow;
    StiSbaCalibration m_calibration;
};

class INVENTORY_API StiSsbaBoard : public StiSbaBoard
{
public:                                     
    //-------------------- 'get' or 'set' functions--------------
    UINT GetSsbiFPGARev (void) const {return m_ssbiFPGARev;}
    void SetSsbiFPGARev (UINT in) {m_ssbiFPGARev = in;}

    StiSsbaBoard ();
    StiSsbaBoard (const StiSsbaBoard&);
    StiSsbaBoard& operator = (const StiSsbaBoard&);
    virtual ~StiSsbaBoard ();

    void ResetRegisterShadow    (void);  
    BOOL IsRegisterIllegal      (UINT address);
    BOOL IsRegisterNoShadow     (UINT address);
    BOOL IsRegisterMustShadow   (UINT address);

    BOOL HardwareStatusValid    (void);
    void Serialize(CArchive& ar);

    BOOL IsEXBaseBoardPresent  (void) const {return m_EXBaseBoardPresent;}
    void SetEXBaseBoardPresent (BOOL in)    {m_EXBaseBoardPresent = in;}
          StiFlashHeader& ModEXBaseBoardEEProm (void)       {return m_EXBaseBoardEEProm;}
    const StiFlashHeader& GetEXBaseBoardEEProm (void) const {return m_EXBaseBoardEEProm;}
    void SetEXBaseBoardEEProm (const StiFlashHeader& in) {m_EXBaseBoardEEProm = in;}

          StiFlashHeader& ModSsbiEEProm (void)       {return m_ssbiEEProm;}
    const StiFlashHeader& GetSsbiEEProm (void) const {return m_ssbiEEProm;}
    void SetSsbiEEProm (const StiFlashHeader& in) {m_ssbiEEProm = in;}
private:
    BOOL m_EXBaseBoardPresent;
    StiFlashHeader m_EXBaseBoardEEProm;
    UINT m_ssbiFPGARev;
    StiFlashHeader m_ssbiEEProm;
};

#endif // __cplusplus

#endif
