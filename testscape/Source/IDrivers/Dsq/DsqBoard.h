//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#ifndef DsqBoard_H
#define DsqBoard_H

#include "TestHeadBoard.h"

#define DD_PINS				16
#define DD_PINS_PER_BOARD	16
#define MAX_TIMING_SETS		16

typedef enum {
	DDP_T0_TRIG,
	DDP_A0_TRIG,
	DDP_A1_TRIG,
	DDP_C0_CLOCK,
	DDP_CHANNEL,
	DDP_CHANNEL_CLOCK,
	DDP_CHANNEL_TRIGG
} DDP_SYNCBUS_MASTER_MODE;

typedef enum {
    DDP_HRAM_FIRST,
    DDP_HRAM_LAST
} DDP_HRAM_STORAGE_MODE;

typedef enum {
    DDP_HRAM_STORE_VECTORS,
    DDP_HRAM_STORE_CYCLES
} DDP_HRAM_DATA_MODE;

typedef enum {
    DDP_HRAM_STORE_ALL,
    DDP_HRAM_STORE_FAIL
} DDP_HRAM_STORE_TYPE;

typedef enum {
    DDP_HRAM_TRIGGER_MRAM,
    DDP_HRAM_TRIGGER_LVM,
    DDP_HRAM_TRIGGER_CYCLE
} DDP_HRAM_TRIGGER_SOURCE;

typedef enum {
    DDP_FIRST_FAIL_CONTINUE,
    DDP_FIRST_KEEP_ALIVE,
    DDP_FIRST_FAIL_HALT
} DDP_FIRST_FAIL_MODE;

typedef enum {
	DDP_BURST_BURSTING,
	DDP_BURST_KA,
    DDP_BURST_IDLE
} DDP_BURST_MODE;

typedef enum {
	DDP_TMU_PATTERN_ARM,
	DDP_TMU_PROG_ARM,
	DDP_TMU_CHANNEL_ARM
} DDP_TMU_ARM_SRC;

typedef enum {
	DDP_TMU_RISING,
	DDP_TMU_FALLING
} DDP_TMU_SLOPE;

typedef enum {
	DDP_TMU_COMP_LOW,
	DDP_TMU_COMP_HIGH
} DDP_TMU_COMP;

typedef enum {
    DDP_TMU_FREQUENCY,
    DDP_TMU_RISING_SLOPE,
    DDP_TMU_FALLING_SLOPE,
    DDP_TMU_PULSE,
    DDP_TMU_DELAY
} DDP_TMU_MODE;

typedef enum {
    DDP_TMU_DIV1,
    DDP_TMU_DIV2,
    DDP_TMU_DIV4,
    DDP_TMU_DIV8,
    DDP_TMU_DIV16,
    DDP_TMU_DIV32,
    DDP_TMU_10MHZ
} DDP_TMU_PRESCALER;

typedef enum {
    DDP_TMU_3P2US,
    DDP_TMU_6P5MS,
    DDP_TMU_100MS,
    DDP_TMU_429S
} DDP_TMU_RANGES;

typedef enum {
    DDP_TMU_NO_RESULTS,
    DDP_TMU_NOT_ARMED,
    DDP_TMU_NOT_STARTED,
    DDP_TMU_NOT_STOPPED,
    DDP_TMU_OVERFLOW,
    DDP_TMU_UNDERFLOW
} DDP_TMU_ERROR;

typedef enum {
    DDP_TMU_CHAN_ARM,
    DDP_TMU_CHAN_START,
    DDP_TMU_CHAN_STOP
} DDP_TMU_CHAN_TYPE;

typedef enum 
{
	DDP_DSQ_INDEPENDENT,
	DDP_DSQ_MASTER,
	DDP_DSQ_SYNC,
	DDP_DSQ_SLAVE
} DDP_DSQ_MODE;

#ifdef __cplusplus // Required for compatibility with Solaris

typedef struct
{
	DDP_TMU_COMP    comparator;
	DDP_TMU_SLOPE   slope;
    int             channelNumber;
	int             pin;    // within pdc slot
    UINT            dpcSlot;
} chanTMU;

typedef struct 
{
	DDP_TMU_MODE        mode;
	DDP_TMU_PRESCALER   preScaler;

	DDP_TMU_RANGES  range;
	unsigned short  mux;
	DDP_TMU_ERROR   errorCode;
	BOOL            holdOffEnable;
	double		    count;
	double		    holdoff;
	double		    expectTime;
	double		    expectFreq;
	double		    timeout;
	double		    result;
	DDP_TMU_ARM_SRC armSource;
	chanTMU         channels[3];
} DsqTmuState;

typedef struct 
{
	BOOL master;
	DDP_SYNCBUS_MASTER_MODE mode;
} DsqSyncMasterState;

typedef struct 
{
	int source;     // Should be enum
    UINT A0Divider;
    UINT A1Divider;
	UINT C0Divider[MAX_TIMING_SETS];
	UINT T0Divider[MAX_TIMING_SETS];
	double frequency;
} DsqMasterClock;

typedef struct 
{
	DDP_FIRST_FAIL_MODE firstFailMode;
	BOOL breakTrapEnabled;
	UINT serialDUTMatchPattern;
	UINT serialDUTMatchMask;
    BOOL pendingBreak;
    BOOL s1;
    BOOL s2;
    BOOL c1;
    BOOL c2;
    BOOL pspOverFlow;
    BOOL pspUnderFlow;
    BOOL lspOverFlow;
    BOOL lspUnderFlow;
    BOOL pspNotEmpty;
    BOOL lspNotEmpty;
} DsqFlags;

typedef struct 
{
	int  tSet;
	BOOL enabled;
} DsqKA;

typedef struct 
{
	DDP_HRAM_TRIGGER_SOURCE triggerSource;
	DDP_HRAM_STORAGE_MODE   storageMode;
	DDP_HRAM_DATA_MODE      dataMode;
	DDP_HRAM_STORE_TYPE     storageType;
	int  triggerValue;
    int  count;
    BOOL rollOver;
    BOOL isTriggered;   
} DsqHRAM;

typedef struct 
{
    DDP_BURST_MODE burstMode;
    BOOL anyFail;
    int  failCount;
    int  cycleCount;
    STEPREG readCode;
    STEPREG jsri;
} DsqRunTime;

typedef struct
{
	int waveLength;
	ULONG siteMask;
	char fileName[512];
	char layoutName[512];
} DsqVCDOptions;

#define DSQ_HS_KEY 0x21569BFC
struct DsqHardwareStatus
{
    int m_key;
	DsqTmuState	tmuStatus;
    DsqSyncMasterState syncMasterState[SYNCBUS_LINE_8 + 1];
    SYNCBUS_LINE syncSlaveState[3];
    DsqMasterClock masterClock;
    DsqFlags    flags;
    DsqKA       KA;
    DsqHRAM     hram;
    DsqRunTime  runTime;
	DsqVCDOptions vcdOptions;
	DDP_DSQ_MODE mode;
};

class INVENTORY_API StiDsqShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    StiDsqShadow ();
    StiDsqShadow (const StiDsqShadow&);
    StiDsqShadow& operator = (const StiDsqShadow&);
    virtual ~StiDsqShadow ();

    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
	void SetTMUMode(DDP_TMU_MODE mode, DDP_TMU_PRESCALER prescaler);
	void SetTMURange (DDP_TMU_RANGES range);
	void SetTMUFreqCount (const double count);
	void SetTMUMUXSelect (unsigned short readback);
	void SetTMUHOLDOFF (BOOL enable,  double value);
	void SetTMUError (DDP_TMU_ERROR erroCode);
	void SetC0Divider (int pin, UINT divider);
	void GetC0Divider (int pin, UINT * divider);
	void SetT0Divider (int pin, UINT divider);
	void GetT0Divider (int pin, UINT * divider);
    void SetMasterClock (int src, double frequency);
    void GetMasterClock (int* src, double* frequency);
    void SetA0Clock (UINT divider);
    void SetA1Clock (UINT divider);
    void GetHRamSetup   (DDP_HRAM_STORAGE_MODE *storageType, DDP_HRAM_DATA_MODE *dataType, DDP_HRAM_STORE_TYPE *record);

    void SetHRamStatus  (int count, BOOL rollOver, BOOL isTriggered);
    void SetKA          (int tSet, BOOL enabled);
    void SetRunTime     (DDP_BURST_MODE burstMode, BOOL anyFail, int failCount, int cycleCount);
    void SetSFlags      (BOOL s1, BOOL s2);
    void SetCFlags      (BOOL c1, BOOL c2);
    void SetFlags       (DDP_FIRST_FAIL_MODE firstFailMode, BOOL breakTrapEnabled, UINT serialDUTMatchPattern, UINT serialDUTMatchMask, BOOL pendingBreak);
    void SetReadCode    (STEPREG readCode);
    void SetJsri        (STEPREG jsri);
    void SetStack       (BOOL pspOverFlow, BOOL pspUnderFlow, BOOL lspOverFlow, BOOL lspUnderFlow, BOOL pspNotEmpty, BOOL lspNotEmpty);

    DsqHardwareStatus* GetHs (void);
private:
    DsqHardwareStatus* m_hs;        // Shared memory.
    DsqHardwareStatus m_altHs;
};

class INVENTORY_API StiDsqCalibration : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    StiDsqCalibration ();
    StiDsqCalibration (const StiDsqCalibration&);
    StiDsqCalibration& operator = (const StiDsqCalibration&);
    virtual ~StiDsqCalibration ();

	// Serialization support items
	void Serialize(CArchive& ar);
	void SerializeTextOut(CStdioFile& outFile);
	int SerializeTextIn(CStdioFile& inFile);
private:
};

class INVENTORY_API StiDsqBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    BOOL IsTmuPresent  (void) const {return m_tmuPresent;}
    void SetTmuPresent (BOOL in) {m_tmuPresent = in;}
          StiFlashHeader& ModTmuEEProm (void)       {return m_tmuEEProm;}
    const StiFlashHeader& GetTmuEEProm (void) const {return m_tmuEEProm;}
    void SetTmuEEProm (const StiFlashHeader& in) {m_tmuEEProm = in;}

    const StiDsqShadow& GetShadow (void) const {return m_shadow;}
    StiDsqBoard ();
    StiDsqBoard (const StiDsqBoard&);
    StiDsqBoard& operator = (const StiDsqBoard&);
    virtual ~StiDsqBoard ();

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
    StiDsqCalibration* GetCalibration (void) {return &m_calibration;}
    DsqHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
	// TMU
	void ShadowTMUMode(DDP_TMU_MODE mode,DDP_TMU_PRESCALER prescaler)
			{m_shadow.SetTMUMode(mode, prescaler);}
	void ShadowTMURange (DDP_TMU_RANGES range)
			{m_shadow.SetTMURange(range);}
	void ShadowTMUFreqCount (double count)
			{m_shadow.SetTMUFreqCount(count);}
	void ShadowTMUMUXSelect (unsigned short readback)
			{m_shadow.SetTMUMUXSelect (readback);}
	void ShadowTMUHOLDOFF (BOOL set_def, double value)
			{m_shadow.SetTMUHOLDOFF(set_def, value);}
	void ShadowTMUError(DDP_TMU_ERROR errorCode)
			{m_shadow.SetTMUError(errorCode);}
    void ShadowC0 (int pin, UINT val)
			{m_shadow.SetC0Divider(pin, val);}
    void GetShadowC0 (int pin, UINT * val)
			{m_shadow.GetC0Divider(pin, val);}
    void ShadowT0 (int pin, UINT val)
			{m_shadow.SetT0Divider(pin, val);}
    void GetShadowT0 (int pin, UINT * val)
			{m_shadow.GetT0Divider(pin, val);}
    void ShadowMasterClock (int src, double frequency)
			{m_shadow.SetMasterClock(src, frequency);}
    void GetShadowMasterClock (int* src, double* frequency)
			{m_shadow.GetMasterClock(src, frequency);}
    void ShadowA0Clock (int divider)
			{m_shadow.SetA0Clock(divider);}
    void ShadowA1Clock (int divider)
			{m_shadow.SetA1Clock(divider);}
    void GetShadowHRamSetup   (DDP_HRAM_STORAGE_MODE *storageMode, DDP_HRAM_DATA_MODE *dataMode, DDP_HRAM_STORE_TYPE *storageType)
            {m_shadow.GetHRamSetup (storageMode, dataMode, storageType);}

    void ShadowHRamStatus  (int count, BOOL rollOver, BOOL isTriggered)
            {m_shadow.SetHRamStatus (count, rollOver, isTriggered);}

    void ShadowKA          (int tSet, BOOL enabled)
            {m_shadow.SetKA (tSet, enabled);}
    void ShadowRunTime     (DDP_BURST_MODE burstMode, BOOL anyFail, int failCount, int cycleCount)
            {m_shadow.SetRunTime (burstMode, anyFail, failCount, cycleCount);}
    void ShadowSFlags      (BOOL s1, BOOL s2)
            {m_shadow.SetSFlags (s1, s2);}
    void ShadowCFlags      (BOOL c1, BOOL c2)
            {m_shadow.SetCFlags (c1, c2);}
    void ShadowFlags       (DDP_FIRST_FAIL_MODE firstFailMode, BOOL breakTrapEnabled, UINT serialDUTMatchPattern, UINT serialDUTMatchMask, BOOL pendingBreak)
            {m_shadow.SetFlags (firstFailMode, breakTrapEnabled, serialDUTMatchPattern, serialDUTMatchMask, pendingBreak);}
    void ShadowReadCode (STEPREG readCode)
            {m_shadow.SetReadCode (readCode);}
    void ShadowJsri   (STEPREG jsri)  
            {m_shadow.SetJsri   (jsri);}
    void ShadowStack  (BOOL pspOverFlow, BOOL pspUnderFlow, BOOL lspOverFlow, BOOL lspUnderFlow, BOOL pspNotEmpty, BOOL lspNotEmpty)
            {m_shadow.SetStack  (pspOverFlow, pspUnderFlow, lspOverFlow, lspUnderFlow, pspNotEmpty, lspNotEmpty);}


private:
    StiDsqShadow m_shadow;
    StiDsqCalibration m_calibration;
    BOOL m_tmuPresent;
    StiFlashHeader m_tmuEEProm;
};

#endif // __cplusplus

#endif
