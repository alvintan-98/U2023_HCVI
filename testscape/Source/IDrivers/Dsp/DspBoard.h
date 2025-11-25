//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.    
//            All Rights Reserved
//*****************************************************************************

#ifndef DspBoard_H
#define DspBoard_H

#include "TestHeadBoard.h"
#include "GDsp.h"


#define DSP_PINS 2
#define DSP_MEM_SIZE_EMUL		1024
#define	DSP_REG_SPACE			512

#define DSP_NRELAYS				16

typedef enum 
{
	DSP_BOARD = 0,
	DIG_BOARD,
	AWG_BOARD
} DSP_BOARD_TYPE;

struct DspMemory
{
    STEPREG dataIO[DSP_PINS][DSP_MEM_SIZE_EMUL];
    STEPREG marker[DSP_PINS][DSP_MEM_SIZE_EMUL];
};

typedef union
{
    AWG_RANGETYPE a;
    DIG_RANGETYPE d;
}  DSP_RANGETYPE;

typedef union
{
    AWG_FILTERTYPE a;
    DIG_FILTERTYPE d;
}  DSP_FILTERTYPE;

typedef union
{
    AWG_TRIGGERSRC a;
    DIG_TRIGGERSRC d;
}  DSP_TRIGGERSRC;

typedef enum
{
	DSP_GDT_INTERNAL_CLOCK,
	DSP_GDT_CLOCK_SYNC_1, 
	DSP_GDT_CLOCK_SYNC_2,
	DSP_GDT_CLOCK_SYNC_3,
	DSP_GDT_CLOCK_SYNC_4,
	DSP_GDT_CLOCK_SYNC_5,
	DSP_GDT_CLOCK_SYNC_6,
	DSP_GDT_CLOCK_SYNC_7,
	DSP_GDT_CLOCK_SYNC_8,
	DSP_GDT_UNKNOWN_CLOCK

}  DSP_GDT_CLOCK_SELECT;

typedef enum
{
	DSP_GDT_CLOCK_A,
	DSP_GDT_CLOCK_B

}	DSP_GDT_INT_CLOCK;

typedef enum
{
		DSP_STATE_IDLE,
		DSP_STATE_RUNNING,
		DSP_NUM_STATES

}  DSP_RUN_STATE;

#ifdef __cplusplus // Required for compatibility with Solaris
struct DspState
{
    double clockFreqs[DSP_DDS_P + 1];
    DSP_PCLOCKMODE pClockMode;
};

struct DspChannelState
{
    DspChannelState():
        pinNumber(0)
        {}

    DSP_RANGETYPE  		range;
	DSP_FILTERTYPE 		filter;
    DSP_TRIGGERSRC 		trigger;
    DSP_CONNECTIONTYPE 	connection;
	BOOL 				coax1Connect;
	BOOL 				coax2Connect;
	BOOL                CoaxJ12Switch; // Digitizer GDT
	BOOL                CoaxSwitch;    // Digitizer GDT
	BOOL                AnaPosSwitch;  // Digitizer GDT
	BOOL                DutPosSwitch;  // Digitizer GDT
	BOOL                DutNegSwitch;  // Digitizer GDT
	BOOL                AnaNegSwitch;  // Digitizer GDT

	double              timeOut;       // Digitizer GDT, mirrors StiDigBoard::m_timeout[]
	
	DSP_CLOCKSELECT 	clock;
	DSP_MARKERTYPE 		marker;
	DIG_COUPLERTYPE 	coupler;
	DIG_IMPEDTYPE 		imped;
	BOOL 				overRangeWarnDisabled;
	unsigned int 		startAddress; 
	unsigned int 		numPoints;    
    float 				offset;

	/////////////////////////////////////////////
	//	added for GDT
	/////////////////////////////////////////////
	//
	float				gain;

    DSP_CONNECTIONTYPE	gdtConnection;

    DSP_PCLOCKMODE		pClockMode;
	double				pClockFreq;

	DSP_GDT_CLOCK_SELECT gdtClock;
	DSP_GDT_INT_CLOCK	clockAB;			//	which clock is the internal clock now
	double				sampleRate;

	         signed int 		endAddress;			// AWG GDT only.

	unsigned int 		markerStartAddr;	// AWG GDT only.
	         signed int 		markerEndAddr;		// AWG GDT only.
	unsigned int 		markerNumPoints;	// AWG GDT only.
	unsigned short 		loopCount;

	DSP_RUN_STATE		runState;

	DSP_RELAY_COMMAND	relays[ AWG_NUM_RELAYS ];

	bool				dummy;				//	short term measure

	//
	/////////////////////////////////////////////

	BOOL isRunning;
    int                 pinNumber; // Envision resource number;
};

#define DSP_HS_KEY 0xF3597BD1

#define AWG_HS_KEY DSP_HS_KEY
#define DIG_HS_KEY DSP_HS_KEY
struct DspHardwareStatus
{
    DspHardwareStatus(): 
        version(0),
        revision(0)
        {}

    int m_key;
	UINT			version;
	UINT			revision;
    DspState        dspStatus;
    DspChannelState channelStatus[DSP_PINS];
    
    bool chanOk(UINT chan) const { return ( chan < DSP_PINS ); }
    DIG_CONNECTIONTYPE  SetConnection( UINT chan, DIG_CONNECTIONTYPE connection );

  private:

  DIG_CONNECTIONTYPE SetSwitches( UINT chan, DIG_CONNECTIONTYPE  connection );

};

class INVENTORY_API StiDspShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    StiDspShadow ();
    StiDspShadow (const StiDspShadow&);
    StiDspShadow& operator = (const StiDspShadow&);
    virtual ~StiDspShadow ();

    void ShadowData (UINT pin, ULONG startAddress, ULONG numPoints, STEPREG* data);
    void SetClockFreq (DSP_DDSTYPE dds, double freq);
    void SetPClockMode(DSP_PCLOCKMODE mode);
    void SetSelectedClock (UINT pin, DSP_CLOCKSELECT marker);
    void SetRange     (UINT pin, DSP_RANGETYPE range);
    void SetConnection(UINT pin, DSP_CONNECTIONTYPE connection);
    void SetFilter    (UINT pin, DSP_FILTERTYPE filter);
    void SetMarker    (UINT pin, ULONG startAddress, ULONG numPoints, DSP_MARKERTYPE marker);
    void SetStart     (UINT pin,ULONG startAddress, ULONG numPoints, DSP_TRIGGERSRC trigger, USHORT loopCount, BOOL chanBUseChanAStart);
    void SetTrigger   (UINT pin,DSP_TRIGGERSRC trigger);
    void SetCoupler   (UINT pin, DIG_COUPLERTYPE coupler);
    void SetImped     (UINT pin, DIG_IMPEDTYPE imped);
    void SetupHardwareStatus (char* ptr, BOOL initialize);
	void SetOverRangeWarning(UINT pin, BOOL disabled);
	void SetRunningState(UINT pin,BOOL state);
	void SetBoardVersion (UINT version);
	void SetBoardRevision (UINT revision);
    void SetPinNumber            (UINT pin, int pinNumber);
    int  GetPinNumber            (UINT pin);

	// useful GET functions
    DSP_RANGETYPE		GetRange		(UINT pin);
	DSP_FILTERTYPE		GetFilter		(UINT pin);
    DSP_CONNECTIONTYPE	GetConnection	(UINT pin);
	UINT				GetBoardVersion (void);
    BOOL HardwareStatusValid (void);
    DspHardwareStatus* GetHs (void);

    const DspChannelState& GetChannelState (UINT pin);
          DspChannelState* GetChannelStatePtr (UINT pin);
    const DspChannelState& GetChannel(UINT pin) const;

private:
    struct	 DspMemory m_memory;

    DspHardwareStatus *m_hs;        // Shared memory.
    DspHardwareStatus m_altHs;
};


class INVENTORY_API StiDspBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    StiDspBoard ();
    StiDspBoard (const StiDspBoard&);
    StiDspBoard& operator = (const StiDspBoard&);
    virtual ~StiDspBoard ();

	const StiDspShadow &GetShadow (void) const {return m_shadow;}
    StiDspShadow 	   &ModShadow (void)       {return m_shadow;}

	// Serialization support items
	virtual void Serialize      (CArchive& ar);     // Persistent configuration.

    void ResetRegisterShadow (void);  
    void ShadowData     (UINT pin, ULONG startAddress, ULONG numPoints, STEPREG* data) 
		{m_shadow.ShadowData (pin, startAddress, numPoints, data);}
    void ShadowClockFreq (DSP_DDSTYPE dds, double freq) {m_shadow.SetClockFreq(dds, freq);}    
    void ShadowPClockMode (DSP_PCLOCKMODE mode) {m_shadow.SetPClockMode(mode);}    
    void ShadowRange  (UINT pin, DSP_RANGETYPE range) {m_shadow.SetRange(pin, range);}
    void ShadowConnection (UINT pin, AWG_CONNECTIONTYPE connection) {m_shadow.SetConnection(pin, connection);}
    void ShadowFilter (UINT pin, DSP_FILTERTYPE filter) {m_shadow.SetFilter(pin, filter);}
    void ShadowSelectedClock (UINT pin, DSP_CLOCKSELECT clock) {m_shadow.SetSelectedClock (pin, clock);}
    void ShadowMarker (UINT pin, ULONG startAddress, ULONG numPoints, DSP_MARKERTYPE markerType)
                      {m_shadow.SetMarker (pin, startAddress, numPoints, markerType);}
    void ShadowStart  (UINT pin,ULONG startAddress, ULONG numPoints, DSP_TRIGGERSRC trigger, USHORT loopCount, BOOL chanBUseChanAStart)
                      {m_shadow.SetStart (pin, startAddress, numPoints, trigger, loopCount, chanBUseChanAStart);}
    void ShadowTrigger(UINT pin, DSP_TRIGGERSRC trigger)
                      {m_shadow.SetTrigger (pin, trigger);}
    void ShadowCoupler  (UINT pin, DIG_COUPLERTYPE coupler) {m_shadow.SetCoupler (pin, coupler);}
    void ShadowImped    (UINT pin, DIG_IMPEDTYPE imped) {m_shadow.SetImped (pin, imped);}
    void ShadowPinNumber(UINT pin, int pinNumber) {m_shadow.SetPinNumber (pin, pinNumber);}
    DspHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
	void ShadowORWarnDisable(UINT pin, BOOL disabled)
						{m_shadow.SetOverRangeWarning(pin,disabled);}
	void ShadowRunningState(UINT pin, BOOL state)
						{m_shadow.SetRunningState(pin,state);}

	void ShadowVersion(UINT version) {m_shadow.SetBoardVersion(version);}
	void ShadowRevision(UINT revision) {m_shadow.SetBoardRevision(revision);}

	UINT GetVersionShadow(void) {return m_shadow.GetBoardVersion();}
	DSP_CONNECTIONTYPE GetConnectionShadow (UINT pin) 	{return m_shadow.GetConnection(pin);}
	DSP_RANGETYPE      GetRangeShadow(UINT pin) 		{return m_shadow.GetRange(pin);}
	DSP_FILTERTYPE     GetFilterShadow(UINT pin) 		{return m_shadow.GetFilter(pin);}
    int  				GetPinNumber(UINT pin) 			{return m_shadow.GetPinNumber(pin);}

    BOOL IsRegisterIllegal      (UINT address);
    BOOL IsRegisterNoShadow     (UINT address);
    BOOL IsRegisterMustShadow   (UINT address);

protected:
    StiDspShadow m_shadow;
};


///////////////////////////////////////////////////////////////////////////////
// AWG Board 
///////////////////////////////////////////////////////////////////////////////

#define AWG_PINS		2
#define AWG_POLES		2  // single ended + & - are calibrated poles

class INVENTORY_API StiAwgCalibration : public CObject
{
public:	
    //-------------------- 'get' or 'set' functions--------------
    void SetOffsetGain (int pin, int polarity, int range, int filter, double value) 
		{m_offset[pin][polarity][range][filter].gain = value;}

    double GetOffsetGain (int pin, int polarity, int range, int filter) 
		const {return m_offset[pin][polarity][range][filter].gain;}

    void SetOffsetOffset (int pin, int polarity, int range, int filter, double value)
		{m_offset[pin][polarity][range][filter].offset = value;}

    double GetOffsetOffset (int pin, int polarity, int range, int filter) 
		const {return m_offset[pin][polarity][range][filter].offset;}

    void SetFsGain (int pin, int polarity, int range, int filter, double value) 
		{m_fs[pin][polarity][range][filter].gain = value;}

    double GetFsGain (int pin, int polarity, int range, int filter) 
		const {return m_fs[pin][polarity][range][filter].gain;}

    void SetFsOffset (int pin, int polarity, int range, int filter, double value) 
		{m_fs[pin][polarity][range][filter].offset = value;}

    double GetFsOffset (int pin, int polarity, int range, int filter) 
		const {return m_fs[pin][polarity][range][filter].offset;}

	void SetForceGain(int pin, int polarity, int range, int filter, double value)
		{m_force[pin][polarity][range][filter].gain=value;}

    double GetForceGain (int pin, int polarity, int range, int filter) 
		const {return m_force[pin][polarity][range][filter].gain;}

	void SetForceOffset(int pin, int polarity, int range, int filter, double value)
		{m_force[pin][polarity][range][filter].offset=value;}

    double GetForceOffset (int pin, int polarity, int range, int filter) 
		const {return m_force[pin][polarity][range][filter].offset;}

    StiAwgCalibration ();
    StiAwgCalibration (const StiAwgCalibration&);
    StiAwgCalibration& operator = (const StiAwgCalibration&);
    virtual ~StiAwgCalibration ();

	// Serialization support items
	void Serialize			(CArchive& ar);
	void SerializeV1OldCal  (CArchive& ar);
	void SerializeVer0      (CArchive& ar);

	void SerializeTextOut(CStdioFile& outFile);
	int  SerializeTextIn(CStdioFile& inFile);
private:
	// AWG board has two DACs calibrated over Pins, Polarity Outputs, Ranges and filters
    CalFactor m_offset[AWG_PINS][AWG_POLES][AWG_NRANGES][AWG_NFILTERS];
    CalFactor m_fs[AWG_PINS][AWG_POLES][AWG_NRANGES][AWG_NFILTERS];
	CalFactor m_force[AWG_PINS][AWG_POLES][AWG_NRANGES][AWG_NFILTERS];
};

class INVENTORY_API StiAwgBoard : public StiDspBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    StiAwgBoard ();
    StiAwgBoard (const StiAwgBoard&);
    StiAwgBoard& operator = (const StiAwgBoard&);
    virtual ~StiAwgBoard ();

	// Serialization support items
	void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);

    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    StiAwgCalibration* GetCalibration (void) {return &m_calibration;}
	void SetChanTimeout (int chan, double val) {m_timeout[chan] = val;}
	double GetChanTimeout (int chan) {return m_timeout[chan];}
private:
    StiAwgCalibration m_calibration;
	double m_timeout[AWG_PINS];
};

///////////////////////////////////////////////////////////////////////////////////
//	DIG Board 
///////////////////////////////////////////////////////////////////////////////////

#define DIG_PINS		2
#define DIG_POLES		3

class INVENTORY_API StiDigCalibration : public CObject
{
public:										
    double GetMeasureGain (int pin, int pole, int range, int filter) 
		const {return m_wf[pin][pole][range][filter].gain;}
    void SetMeasureGain (int pin, int pole, int range, int filter, double value)
		{m_wf[pin][pole][range][filter].gain = value;}
    double GetMeasureOffset (int pin, int pole, int range, int filter) 
		const {return m_wf[pin][pole][range][filter].offset;}
    void SetMeasureOffset (int pin, int pole, int range, int filter, double value)
		{m_wf[pin][pole][range][filter].offset = value;}

    //-------------------- 'get' or 'set' functions--------------

    StiDigCalibration ();
    StiDigCalibration (const StiDigCalibration&);
    StiDigCalibration& operator = (const StiDigCalibration&);
    virtual ~StiDigCalibration ();

	// Serialization support items
	void Serialize      (CArchive& ar);
	void SerializeVer0	(CArchive& ar);
	void SerializeTextOut(CStdioFile& outFile);
	int  SerializeTextIn(CStdioFile& inFile);
private:
    CalFactor m_wf[DIG_PINS][DIG_POLES][DIG_NRANGES][DIG_NFILTERS];
};


class INVENTORY_API StiDigBoard : public StiDspBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    StiDigBoard ();
    StiDigBoard (const StiDigBoard&);
    StiDigBoard& operator = (const StiDigBoard&);
    virtual ~StiDigBoard ();

	// Serialization support items
	void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);

    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    StiDigCalibration* GetCalibration (void) {return &m_calibration;}
	void SetChanTimeout (int chan, double val) 
	{
	    m_timeout[chan] = val; 
	    if ( 0<= chan && chan < DSP_PINS )
    	    m_shadow.GetHs()->channelStatus[chan].timeOut = val; 
    }
	double GetChanTimeout (int chan) {return m_timeout[chan];}
	void SetChanMeasureType (int chan, DIG_MEASURE_TYPE measType) {m_measureType[chan] = measType;}
	DIG_MEASURE_TYPE GetChanMeasureType (int chan) {return m_measureType[chan];}
	void SetChanMeasureBin (int chan, UINT bin) {m_measureBin[chan] = bin;}
	UINT GetChanMeasureBin (int chan) {return m_measureBin[chan];}

private:
    StiDigCalibration m_calibration;
	double m_timeout[DIG_PINS];
	DIG_MEASURE_TYPE m_measureType[DIG_PINS];
	UINT m_measureBin[DIG_PINS];
};



#endif // __cplusplus

#endif
