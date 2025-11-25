//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#ifndef DpcBoard_H
#define DpcBoard_H

#include "TestHeadBoard.h"

#include "../Dsq/DsqBoard.h"
#define DD_PINS_PER_BOARD 16
#define DPC_REG_PAGES     15
#define DPC_PAGE_SIZE     REGISTER_SIZE/2

typedef enum {
    DDP_I_RANGE_10UA  = 0,
	DDP_I_RANGE_100UA,
	DDP_I_RANGE_1MA,
	DDP_I_RANGE_40MA,
    DDP_I_RANGE_UNDEF
} DDP_PMU_I_RANGE;

typedef enum {
    PPMU_I_RANGE_2UA  = 0,
	PPMU_I_RANGE_20UA,
	PPMU_I_RANGE_200UA,
	PPMU_I_RANGE_2MA,
	PPMU_I_RANGE_25MA,
    PPMU_I_RANGE_UNDEF
} DDP_PPMU_I_RANGE;

#define PMU_RANGE_MAX DDP_I_RANGE_UNDEF + 1

typedef enum {
	DDP_VIH,              // Driver High
	DDP_VIL,              // Driver Low
	DDP_VOH,              // Comparator High
	DDP_VOL,              // Comparator Low
	DDP_IOH,              // Io High
	DDP_IOL,              // Io Low
	DDP_VC,               // V Commutator
    DDP_VS,               // VS (Not Calirated)
	DDP_VTT,
	DDP_CLH,				//dpc2 clam hi
	DDP_CLL,				//dpc2 clam lo
	DDP_PPMU_FV_FI,			//dpc2
	DDP_PPMU_CLH,			//dpc2 ppmu clamp hi
	DDP_PPMU_CLL,			//dpc2 ppmu clamp lo

	DDP_PPMU_TH_MAX,		//dpc2 ppmu
	DDP_PPMU_TH_MIN,		//dpc2 ppmu
	DDP_PPMU_VIOS,			//dpc2 ppmu
    DDP_REFS_PER_PIN2
} DDP_REF;

#define DDP_REFS_MAX DDP_REFS_PER_PIN2
#define DDP_REFS_PER_PIN DDP_VTT




typedef enum 
{
	DDP_DRIVE_START_RISE,
	DDP_DRIVE_START_FALL,
	DDP_DRIVE_END_RISE,
	DDP_DRIVE_END_FALL,
	DDP_DRIVE_ENABLE,
	DDP_DRIVE_DISABLE,
	DDP_COMPARE_START,
    DDP_COMPARE_END,
    DDP_DELAYS_PER_PIN
} DDP_PIN_DELAYS;

typedef enum 
{
	DDP_HI_ARM_DELAY,
	DDP_LO_ARM_DELAY,
	DDP_HI_START_DELAY,
	DDP_LO_START_DELAY,
	DDP_HI_STOP_DELAY,
	DDP_LO_STOP_DELAY,
    DDP_NUM_TMU_DELAYS
} DDP_TMU_DELAYS;

typedef enum
{
    PMU_MODE_VOLTAGE = 0,
    PMU_MODE_CURRENT
} PMU_CHANNEL_MODE;

typedef enum
{
    HVDP_BYPASS = 0,
    HVDP_COMPARE,
	HVDP_IO,
	HVDP_DRIVE
} HVDP_MODE;

typedef enum {
	DDP_DRIVER_CONNECT,
	DDP_DUT_CONNECT,
	DDP_BUS_CONNECT,
    DDP_PMU_CONNECT,
	DDP_ABUS1_CONNECT,
	DDP_ABUS3_CONNECT,
	DDP_CAL_BUS_HI_CONNECT,
	DDP_CAL_BUS_LO_CONNECT,
	HVDP_CONNECT_DUT_LOAD,
	HVDP_CONNECT_CAL_FORCEL,
	HVDP_CONNECT_CAL_FORCEH,
	HVDP_CONNECT_ABUS4,
	HVDP_CONNECT_ABUS3,
	HVDP_CONNECT_ABUS2,
	HVDP_CONNECT_ABUS1,
	HVDP_CONNECT_DUT,
	HVDP_CONNECT_BUS,
	HVDP_CONNECT_BUFF,
	HVDP_CONNECT_CMP,
	HVDP_CONNECT_BYPASS,
	HVDP_CONNECT_DRIVER,
	HVDP_CONNECT_ATTENUATOR,
	DDP_MEASURE_CONNECT,
	DDP_SYSBUS_CONNECT,
	DDP_PPMU_CONNECT,
	DDP_PE_CONNECT,
	DDP_R20UA_CONNECT,
	DDP_R2UA_CONNECT
} DDP_PIN_RELAY;

typedef enum {
	DDP_PMU_DRIVER_CONNECT,
	DDP_PMU_DUT_CONNECT,
	DDP_PMU_BUS_CONNECT,

	DDP_PPMU_PE_CONNECT,
	DDP_PPMU_MEAS_CONNECT,
	DDP_PPMU_BUS_CONNECT,
	DDP_PPMU_PPMU_CONNECT

} DDP_PMU_CHANNEL_RELAY;

typedef enum {
    DDP_PMU_PMU_CONNECT,
	DDP_PMU_ABUS1_CONNECT,
	DDP_PMU_ABUS3_CONNECT,
	DDP_PMU_CAL_BUS_HI_CONNECT,
	DDP_PMU_CAL_BUS_LO_CONNECT,

	DDP_PPMU_ABUS1_CONNECT,
	DDP_PPMU_ABUS3_CONNECT,
	DDP_PPMU_CAL_BUS_HI_CONNECT,
	DDP_PPMU_CAL_BUS_LO_CONNECT,
	DDP_PPMU_CAL_20UA_CONNECT,
	DDP_PPMU_CAL_2UA_CONNECT

} DDP_PMU_BOARD_RELAY;

/*
typedef enum {
	DDP_PPMU_PE_CONNECT,
	DDP_PPMU_MEAS_CONNECT,
	DDP_PPMU_BUS_CONNECT,
	DDP_PPMU_PPMU_CONNECT
} DDP_PPMU_CHANNEL_RELAY;

typedef enum {
	DDP_PPMU_ABUS1_CONNECT,
	DDP_PPMU_ABUS3_CONNECT,
	DDP_PPMU_CAL_BUS_HI_CONNECT,
	DDP_PPMU_CAL_BUS_LO_CONNECT
	DDP_PPMU_CAL_20UA_CONNECT,
	DDP_PPMU_CAL_2UA_CONNECT
} DDP_PPMU_BOARD_RELAY;
*/
typedef enum {
	DDP_RELAY_OPEN,
	DDP_RELAY_CLOSE
} DDP_RELAY_STATE;

typedef enum {
    DDP_DATA_LOW,	
    DDP_DATA_HIGH,	
    DDP_DRIVER_OFF,	
    DDP_DRIVER_ON,	
    DDP_LOAD_OFF,	
    DDP_LOAD_ON,
	DDP_DRIVER_TERMINATE
} DDP_PIN_VALUE;

typedef enum {
	DDP_DRIVE,
	DDP_COMPARE,
	DDP_HIZ,
	DDP_TERMINATE
} DDP_TIMING_EDGE;

typedef enum {
	DDP_NRZ,
	DDP_RZ,
	DDP_RO,
    DDP_CLK,
    DDP_HI,
    DDP_MANC,
    DDP_CLKE,
    DDP_OFF,
    DDP_NRZC,
    DDP_RZC,
    DDP_ROC,
    DDP_CLKC,
    DDP_LO,
    DDP_MAN,
    DDP_CLKEC,
    DDP_FORMAT_SPARE,
    DDP_NUM_FORMATS
} DDP_FORMAT;

typedef enum {
	DDP_T0,
	DDP_C0,
	DDP_CLKS,
	DDP_A0CLK,
	DDP_A1CLK
} DDP_CLOCK_SET;

typedef enum {
	DDP_0,
	DDP_1,
	DDP_L, 
	DDP_H,
	DDP_T,
    DDP_M,
	DDP_V,
    DDP_P,
    DDP_PIN_FAIL,
    DDP_NUM_PIN_DATA_TYPES
} DDP_PIN_DATA;

typedef enum {
	DDP_BUS,
	DDP_DRIVE_SENSE,	
	DDP_IDLE,
	DDP_SENSE_HIZ,
	DDP_DUT_DRV_CLOSE,
	DDP_DUT_ABUS1_CLOSE,
	DDP_DUT_ABUS3_CLOSE,
	DDP_DUT_PMU_CLOSE,
	DDP_DUT_DRV_OPEN,
	DDP_DUT_ABUS1_OPEN,
	DDP_DUT_ABUS3_OPEN,
	DDP_DUT_PMU_OPEN,
	DDP_CAL_BUS_H_CLOSE,
	DDP_CAL_BUS_L_CLOSE,
	DDP_CAL_BUS_H_OPEN,
	DDP_CAL_BUS_L_OPEN,
	DDP_DUT_PMU_CLOSE_NO_BUS,
	DDP_DUT_PPMU_CLOSE
} DDP_PIN_STATE;	

typedef enum {
	DDP_PPMU_WITHIN,
	DDP_PPMU_BELOW,
	DDP_PPMU_ABOVE
} DDP_PPMU_STATE;

typedef enum {
	DCL_LEAK_NORMAL,
	DCL_LEAK_LOW
} DCL_LEAK_MODE;

typedef enum {
	PPMU_MEASURE_CURRENT,
	PPMU_MEASURE_VOLTAGE
} PPMU_MEASURE_MODE;

typedef enum {
	PPMU_FORCE_VOLTAGE,
	PPMU_FORCE_CURRENT
} PPMU_FORCE_MODE;

typedef enum {
	PPMU_INPUT_VIN0,
	PPMU_INPUT_VIN1
} PPMU_FORCE_INPUT;


#ifdef __cplusplus // Required for compatibility with Solaris

typedef struct 
{
    double m_force   ;
    double m_measure ;
    DDP_PMU_I_RANGE m_range;
    DDP_PMU_I_RANGE m_measureRange;
    PMU_CHANNEL_MODE m_mode;
    PMU_CHANNEL_MODE m_measureMode;
    // ????
    BOOL   m_gated   ;
	unsigned short m_channel[DD_PINS_PER_BOARD];	//DDP_PMU_CHANNEL_RELAY
	unsigned short m_board;		
	DDP_PIN_VALUE m_cmp[DD_PINS_PER_BOARD];
	DDP_PIN_VALUE m_drv[DD_PINS_PER_BOARD];
	//DDP_PMU_BOARD_RELAY
//    PMU_CONTROL_MODE m_bandWidth;
//    PMU_RELAY_COMMAND m_relays;
} DpcPmuState;

typedef struct 
{
	DDP_PPMU_I_RANGE	m_range;
	PPMU_MEASURE_MODE	m_mmode;
	PPMU_FORCE_MODE		m_fmode;
	PPMU_FORCE_INPUT	m_inmode;
} DpcPpmuState;

typedef struct {
	double m_VIH;              // Driver High
	double m_VIL;              // Driver Low
	double m_VOH;              // Comparator High
	double m_VOL;              // Comparator Low
	double m_IOH;              // Io High
	double m_IOL;              // Io Low
	double m_VC;               // V Commutator
	double m_VTT;
	double m_CLH;				//dpc2 clam hi
	double m_CLL;				//dpc2 clam lo
	double m_PPMU_FV_FI;		//dpc2
	double m_PPMU_CLH;			//dpc2
	double m_PPMU_CLL;			//dpc2
	double m_PPMU_TH_MAX;		//dpc2 ppmu
	double m_PPMU_TH_MIN;		//dpc2 ppmu
	double m_PPMU_VIOS;			//dpc2 ppmu

	double m_VS;               // VS (Not Calirated)
	double m_REFS_PER_PIN;
} DpcRefState;

typedef struct{
//	DDP_TIMING_EDGE m_edgeType;
	double m_startTime;
	double m_stopTime;
} TimeEdge;

typedef struct{
	TimeEdge m_drive;
	TimeEdge m_compare;
	TimeEdge m_hiz;
} TimeSet;

typedef struct {
	TimeSet	m_time[16];
} DpcTimeState;

typedef struct {
	DDP_FORMAT m_format;
} DpcFormatState;

typedef struct {
	int m_dataLow;	
	int m_dataHigh;
	int m_driverOff;
	int m_driverOn;	
	int m_loadOff;	
	int m_loadOn;
} DpcPinState;

typedef struct {
	int m_masked;	
	int m_count;
} DpcPinFailState;

typedef struct {
	DDP_CLOCK_SET m_clock;
} DpcClockState;

typedef struct {
	DDP_PIN_DATA m_data;
} DpcDataState;

typedef struct {
	BOOL m_ka;
} DpcKaState;

typedef struct {
	BOOL m_mx;
} DpcMultiplexState;

typedef struct {
	BOOL m_hv;
} DpcHVDPState;

typedef struct {
	BOOL m_master;
    int m_channel;
    DDP_SYNCBUS_MASTER_MODE m_mode;
} DpcSyncState;

typedef struct {
	unsigned short m_cmpL;
	unsigned short m_cmpH;
} DpcCmpState;

typedef struct {
	unsigned short m_enable;
	unsigned short m_select;
} DpcTMUState;

#define DPC_HS_KEY 0x12569BCF

typedef struct 
{
    int m_key;
    DpcPmuState     pmuStatus;
	DpcPpmuState    ppmuStatus		[DD_PINS_PER_BOARD];
	DpcRefState	    refStatus       [DD_PINS_PER_BOARD];
	DpcTimeState    timeStatus      [DD_PINS_PER_BOARD];
	DpcFormatState  formatStatus    [DD_PINS_PER_BOARD];
	DpcPinState     pinStatus       [DD_PINS_PER_BOARD];
	DpcPinFailState pinFailStatus   [DD_PINS_PER_BOARD];
	DpcClockState	clockStatus     [DD_PINS_PER_BOARD];
	DpcDataState	dataStatus      [DD_PINS_PER_BOARD];
	DpcKaState		kaStatus        [DD_PINS_PER_BOARD];
	DpcMultiplexState mxStatus      [DD_PINS_PER_BOARD];
	DpcHVDPState	hvStatus	    [DD_PINS_PER_BOARD];
	DpcCmpState		cmpStatus;
    DpcSyncState    syncState       [SYNCBUS_LINE_8 + 1];
	DpcTMUState		tmuStatus;
    DDP_RELAY_STATE pinRelays       [DD_PINS_PER_BOARD][DDP_PPMU_PPMU_CONNECT + 1];
    // DD_PINS_PER_BOARD is larger than DDP_PPMU_CAL_2UA_CONNECT + 1, and 
    // DD_PINS_PER_BOARD is used in DpcBoard.cpp to iterate over boardRelays, to size it larger
    // Usages of this array appear to only be through index operations
    // in DpcBoard.cpp and HardwareStatusCtl.cpp
    DDP_RELAY_STATE boardRelays     [DD_PINS_PER_BOARD];
	DpcPinState     patternPinStatus  [DD_PINS_PER_BOARD];
} DpcHardwareStatus;

class INVENTORY_API StiDpcShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    StiDpcShadow ();
    StiDpcShadow (const StiDpcShadow&);
    StiDpcShadow& operator = (const StiDpcShadow&);
    virtual ~StiDpcShadow ();

    void SetPmuForce (double force, PMU_CHANNEL_MODE mode, DDP_PMU_I_RANGE range);
    void SetPmuMeasure (double measure);
    double GetPmuForce();
	void SetPmuChannelRelay (const int pinNum, unsigned short state, unsigned short mask);
	void SetPmuBoardRelay (unsigned short state, unsigned short mask);

    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);

	void SetComparators (STEPREG comparatorLo, STEPREG comparatorHi);

	void SetTMUStartEnable (unsigned short mask);
	void SetTMUStartSelect (unsigned short mask);
	
	void SetRefValue(int pin, const DDP_REF ref, const double value);
	DpcHardwareStatus* GetHs (void);

	void GetPinTimingValues (int pin, const int tsetNum,  const DDP_TIMING_EDGE edgeType, 
		double * startTime, double * stopTime);

	void SetPinFormat(int pin, const DDP_FORMAT format);
	void GetPinFormat(int pin, DDP_FORMAT * format);

	void SetPinControl(int pin, const DDP_PIN_VALUE pinValue, const int value);
	void GetPinControl(int pin, DDP_PIN_VALUE pinValue, int *value);


	void SetPinClock(int pin, const DDP_CLOCK_SET clock);
	void GetPinClock(int pin, DDP_CLOCK_SET * clock);

	void SetPinData(int pin, const DDP_PIN_DATA data);

	void SetPinKa(int pin, const BOOL ka);
	void GetPinMx(int pin, BOOL * mx);

	void SetPinHv(int pin, const BOOL hv);

	void SetPinFailMasked(int pin, BOOL masked);
	void SetPinFailCount (int pin, UINT count);

	void GetPpmuFmode (const int pinNum, PPMU_FORCE_MODE *mode);


private:
    DpcHardwareStatus* m_hs;        // Shared memory.
	DpcHardwareStatus m_altHs;
};

class INVENTORY_API StiDpcCalibration : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    double GetReferenceGain   (int pin, DDP_REF ref) const {return m_channelReferences[pin][ref].gain;}
    void   SetReferenceGain   (int pin, DDP_REF ref, double value) {m_channelReferences[pin][ref].gain = value;}
    double GetReferenceOffset (int pin, DDP_REF ref) const {return m_channelReferences[pin][ref].offset;}
    void   SetReferenceOffset (int pin, DDP_REF ref, double value) {m_channelReferences[pin][ref].offset = value;}

    double GetPmuForceGain    (DDP_PMU_I_RANGE range) const {return m_pmuForce[range].gain;}
    void   SetPmuForceGain    (DDP_PMU_I_RANGE range, double value){m_pmuForce[range].gain = value;}
    double GetPmuForceOffset  (DDP_PMU_I_RANGE range) const {return m_pmuForce[range].offset;}
    void   SetPmuForceOffset  (DDP_PMU_I_RANGE range, double value){m_pmuForce[range].offset = value;}

    double GetPmuMeasureGain  (DDP_PMU_I_RANGE range) const {return m_pmuMeasure[range].gain;}
    void   SetPmuMeasureGain  (DDP_PMU_I_RANGE range, double value){m_pmuMeasure[range].gain = value;}
    double GetPmuMeasureOffset(DDP_PMU_I_RANGE range) const {return m_pmuMeasure[range].offset;}
    void   SetPmuMeasureOffset(DDP_PMU_I_RANGE range, double value){m_pmuMeasure[range].offset = value;}

    double GetPmuMeasureCMGain  (DDP_PMU_I_RANGE range) const {return m_pmuMeasureCM[range].gain;}
    void   SetPmuMeasureCMGain  (DDP_PMU_I_RANGE range, double value){m_pmuMeasureCM[range].gain = value;}
    double GetPmuMeasureCMOffset(DDP_PMU_I_RANGE range) const {return m_pmuMeasureCM[range].offset;}
    void   SetPmuMeasureCMOffset(DDP_PMU_I_RANGE range, double value){m_pmuMeasureCM[range].offset = value;}

    double GetPinDelay        (int pin, DDP_PIN_DELAYS delay) const {return m_pinDelays[pin][delay];}
    void   SetPinDelay        (int pin, DDP_PIN_DELAYS delay, double value) {m_pinDelays[pin][delay] = value;}
    double GetMultiplexedPinDelay (int pin, DDP_PIN_DELAYS delay) const {return m_multiplexedPinDelays[pin][delay];}
    void   SetMultiplexedPinDelay (int pin, DDP_PIN_DELAYS delay, double value) {m_multiplexedPinDelays[pin][delay] = value;}
    double GetTmuDelay        (int pin, DDP_TMU_DELAYS delay) const {return m_tmuDelays[pin][delay];}
    void   SetTmuDelay        (int pin, DDP_TMU_DELAYS delay, double value) {m_tmuDelays[pin][delay] = value;}
    double GetTmuBaseDelay    (DDP_TMU_DELAYS delay) const {return m_tmuBaseDelays[delay];}
    void   SetTmuBaseDelay    (DDP_TMU_DELAYS delay, double value) {m_tmuBaseDelays[delay] = value;}


    UINT   GetDsqSlot         (void) const {return m_dsqSlot;}
    void   SetDsqSlot         (UINT slot) {m_dsqSlot = slot;}
	const char*  GetDsqSerialNumber (void) const {return m_dsqSerialNumber;}
	const char*  GetSbbSerialNumber (void) const {return m_sbbSerialNumber;}
	void   SetDsqSerialNumber (const char* in) {memcpy (m_dsqSerialNumber, in, STRINGSIZE);}
	void   SetSbbSerialNumber (const char* in) {memcpy (m_dsqSerialNumber, in, STRINGSIZE);}

    StiDpcCalibration ();
    StiDpcCalibration (const StiDpcCalibration&);
    StiDpcCalibration& operator = (const StiDpcCalibration&);
    virtual ~StiDpcCalibration ();

	// Serialization support items
	void Serialize(CArchive& ar);
	void SerializeTextOut(CStdioFile& outFile);
	int SerializeTextIn(CStdioFile& inFile);
private:
    UINT        m_dsqSlot;      // Someday there might be multiple DSQs.
	char		m_dsqSerialNumber[STRINGSIZE];
	char		m_sbbSerialNumber[STRINGSIZE];
    CalFactor   m_channelReferences [DD_PINS_PER_BOARD][DDP_REFS_MAX];
    CalFactor   m_pmuForce  [PMU_RANGE_MAX];
    CalFactor   m_pmuMeasure[PMU_RANGE_MAX];
	CalFactor   m_pmuMeasureCM[PMU_RANGE_MAX];
    double      m_pinDelays [DD_PINS_PER_BOARD][DDP_DELAYS_PER_PIN];
    double      m_tmuDelays [DD_PINS_PER_BOARD][DDP_NUM_TMU_DELAYS];
    double      m_tmuBaseDelays [DDP_NUM_TMU_DELAYS];
    double      m_multiplexedPinDelays [DD_PINS_PER_BOARD/2][DDP_DELAYS_PER_PIN];
};

class INVENTORY_API StiDpcBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    UINT   GetDsqSlot         (void) const {return m_calibration.GetDsqSlot();}
    void   SetDsqSlot         (UINT slot) {m_calibration.SetDsqSlot(slot);}

    const StiDpcShadow& GetShadow (void) const {return m_shadow;}
    StiDpcBoard ();
    StiDpcBoard (const StiDpcBoard&);
    StiDpcBoard& operator = (const StiDpcBoard&);
    virtual ~StiDpcBoard ();

	// Serialization support items
	void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);
    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    void ResetRegisterShadow (void);  
    void ShadowPmuForce  (double force, PMU_CHANNEL_MODE mode, DDP_PMU_I_RANGE range) 
                {m_shadow.SetPmuForce(force, mode, range);}
    void ShadowPmuMeasure(double force) {m_shadow.SetPmuMeasure(force);}

    double GetShadowPmuForce() {return m_shadow.GetPmuForce();}

	void ShadowPmuChannelRelay(const int pinNum, unsigned short state, unsigned short mask)
				{m_shadow.SetPmuChannelRelay(pinNum, state, mask);}

	void ShadowPmuBoardRelay(unsigned short state, unsigned short mask)
				{m_shadow.SetPmuBoardRelay(state, mask);}

	void ShadowComparators (STEPREG comparatorLo, STEPREG comparatorHi)
				{m_shadow.SetComparators(comparatorLo, comparatorHi);}

	void ShadowTMUStartEnable (unsigned short mask)
				{m_shadow.SetTMUStartEnable(mask);}
	void ShadowTMUStartSelect (unsigned short mask)
				{m_shadow.SetTMUStartSelect(mask);}
	
	void ShadowRefValue(int pin, const DDP_REF ref, const double value)
			{m_shadow.SetRefValue(pin, ref, value);}

	void GetShadowPinTimingValues (int pin, const int tsetNum,  const DDP_TIMING_EDGE edgeType, 
		double * startTime, double * stopTime)
			{m_shadow.GetPinTimingValues(pin, tsetNum, edgeType, startTime, stopTime);}

	void ShadowPinFormat(int pin, const DDP_FORMAT format)
			{m_shadow.SetPinFormat(pin, format);}
	void GetShadowPinFormat(int pin, DDP_FORMAT * format)
			{m_shadow.GetPinFormat(pin, format);}

	void ShadowPinControl(int pin, const DDP_PIN_VALUE pinValue, const int value)
			{m_shadow.SetPinControl(pin, pinValue, value);}
	void GetShadowPinControl(int pin, const DDP_PIN_VALUE pinValue, int *value)
			{m_shadow.GetPinControl(pin, pinValue, value);}


	void ShadowPinClock(int pin, const DDP_CLOCK_SET clock)
			{m_shadow.SetPinClock(pin, clock);}
	void GetShadowPinClock(int pin, DDP_CLOCK_SET * clock)
			{m_shadow.GetPinClock(pin, clock);}

	void ShadowPinData(int pin, const DDP_PIN_DATA data)
			{m_shadow.SetPinData(pin, data);}

	void ShadowPinKa(int pin, const BOOL ka)
			{m_shadow.SetPinKa(pin, ka);}
	void GetShadowPinMx(int pin, BOOL * mx)
			{m_shadow.GetPinMx(pin, mx);}

	void ShadowPinHv(int pin, const BOOL hv)
			{m_shadow.SetPinHv(pin, hv);}

	void ShadowPinFailMasked(int pin, BOOL masked)
			{m_shadow.SetPinFailMasked(pin, masked);}
	void ShadowPinFailCount(int pin, UINT count)
			{m_shadow.SetPinFailCount(pin, count);}

	void GetShadowPpmuFmode (const int pinNum, PPMU_FORCE_MODE *mode)
			{m_shadow.GetPpmuFmode(pinNum, mode);}


    void ShadowRegister (UINT pinAddress, STEPREG data);
    STEPREG GetShadowedRegister (UINT pin);
    void SetRegisterShadowAddress (char* in, BOOL initialize);                               
    BOOL SetupSequenceRegisterShadow (void);                               
    
	StiDpcCalibration* GetCalibration (void) {return &m_calibration;}
    DpcHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
    BOOL IsRegisterIllegal    (UINT address);
    BOOL IsRegisterNoShadow   (UINT address);
    BOOL IsRegisterMustShadow (UINT address);
    UINT GetPageNumber        (void);            
private:
    StiDpcShadow m_shadow;
    StiDpcCalibration m_calibration;
    STEPREG m_registerPages [DPC_REG_PAGES][DPC_PAGE_SIZE];
};

#endif //__cplusplus

#endif	//DpcBoard_H
