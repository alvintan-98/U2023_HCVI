//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage AwgHs board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#ifndef AwgHsBoard_H
#define AwgHsBoard_H


#include "TestHeadBoard.h"
#include "../../IDrivers/AwgHs/GAwgHs.h"

#define AWGHS_HS_KEY 0xDEADBEEF

#define AWGHS_PINS				2
#define AWGHS_POLES				3
#define AWGHS_RANGES			2
#define AWGHS_FILTERS			3
#define AWGHS_MEM_SIZE_EMUL		1024
#define	AWGHS_REG_SPACE			512
#define	AWGHS_MAX_LISTSTACK		32
// number of waveform names copied into shared memory for status display and GDT.
// primary list is in board class outside of shadow.
#define	AWGHS_MAX_PATTERNS_IN_STATUS 100    // If this is too big, memory overwrite can occur.

#undef	F

#define AWGHS_ZERO_BASED_PIN(p)		(((p>0)&&(p<3))?(p-1):0)
#define PN(p)						((p<AWGHS_PINS)?p:0)
#define PL(p)						((p<AWGHS_POLES)?p:0)
#define R(r)						((r<AWGHS_RANGES)?r:0)
#define	F(f)						((f<AWGHS_FILTERS)?f:0)



#ifdef __cplusplus // Required for compatibility with CVI

#include <list> 


typedef struct
{
	char		name[AWGHS_WAVE_NAME_LENGTH];
	ULONG		address;
	ULONG		numPoints;
} AWGHS_WAVEFORM_TYPE;

typedef std::list<AWGHS_WAVEFORM_TYPE> AwgHsWaveformList;

typedef struct
{
	char		        name[AWGHS_WAVE_NAME_LENGTH];
	ULONG		        loopCount;
	AWGHS_TRIGGER		trigger;
    AWGHS_LIST          listFunction;
} AWGHS_LIST_TYPE;

struct AwgHsState
{
    double			clockFreq;
    AWGHS_CLKSEL	clockSelect;
	STEPREG			ddsDivider;
	STEPREG			adcDivider;
	STEPREG			usrDividerReg;
	double			usrClkFreq;
	AWGHS_CLKSEL	usrClkSelect;
	UINT			boardRev;
	UINT			boardVersion;
	BOOL			syncBusLinesInUse[SYNCBUS_LINE_8+1];

};

typedef enum
{
		DSPHS_STATE_IDLE,
		DSPHS_STATE_RUNNING,
		DSPHS_NUM_STATES

}  DSPHS_RUN_STATE;


struct AwgHsChannelState
{
    AwgHsChannelState(): pinNumber(0) {}

    AWGHS_RANGE			range;
	AWGHS_FILTER		filter;
    AWGHS_TRIGGER		trigger;
    AWGHS_CONN_TYPE		connection; 
	AWGHS_OFFSET_REF	reference;
	BOOL				markerEnabled;
	ULONG				lastStartAddrEntered; 
	ULONG				lastNumPointsEntered;
    float				offset;
    BOOL				master;
    BOOL				running;
	float				gain;
	USHORT				loopCount;

	BOOL				markerSyncLine[ NUM_SYNCBUS_LINES ];
	BOOL				doneFlagSyncLine[ NUM_SYNCBUS_LINES ];
 
	float               dcOutput;

	double				clockFreq;			//	internal clock
    AWGHS_CLKSEL		clockSelect;		//	current clock in use
    AWGHS_INT_CLOCK		intClockSelect;		//	last clock from the set clock command
    AWGHS_REF_CLOCK		refClockSelect;		//	last clock from the set clock reference command

	AWGHS_CLKSEL		usrClkSelect;
	double				usrClkFreq;

	DSPHS_RUN_STATE		runState;

	AWGHS_CLKSEL    	mode;
	double				dutRate;

	AWGHS_RELAY_COMMAND	outputRelays[ AWGHS_NUM_OUTPUTS ];
	AWGHS_RELAY_COMMAND	offsetRelays[ AWGHS_NUM_OFFSETS ];		//	includes AMP INPUT as well

	int 				startPatternNum;
	int					startPatternAddress;
	int					startPatternOffset;
	int					startPatternNumPts;
	int 				markerPatternNum;

	BOOL				sysCoaxConnected;
	BOOL				usrCoaxConnected;    
    BOOL                listPlayed;
    USHORT              stackCount;
    AWGHS_LIST_TYPE     listStack[AWGHS_MAX_LISTSTACK];    
    USHORT              patternCount;
    AWGHS_WAVEFORM_TYPE patternList[AWGHS_MAX_PATTERNS_IN_STATUS];  // Actually waveform names.
    int                 pinNumber; // Envision resource number;
};

struct AwgHsHardwareStatus
{
    int m_key;
    // Hardware Status data goes here.
	struct AwgHsChannelState	channelStatus[AWGHS_PINS];
	struct AwgHsState			awgHsStatus;

};

class INVENTORY_API StiAwgHsShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    StiAwgHsShadow ();
    StiAwgHsShadow (const StiAwgHsShadow&);
    StiAwgHsShadow& operator = (const StiAwgHsShadow&);
    virtual ~StiAwgHsShadow ();
    // Hardware status structure accessors go here.

	// "SET" shadow functions
    void SetClockFreq		     (double freq);
    void SetSelectedClock	     (AWGHS_CLKSEL clkSel);
    void SetRange			     (UINT pin, AWGHS_RANGE range);
    void SetConnection		     (UINT pin, AWGHS_CONN_TYPE connection);
	void SetFilter			     (UINT pin, AWGHS_FILTER filter);
	void SetMarkerState		     (UINT pin, BOOL enabled);
	void SetStartPatternNum		 (UINT pin, int patNum);
	void SetStartPatOffset		 (UINT pin, int patOffset);
	void SetStartPatNumPts		 (UINT pin, int patNumPts);
	void SetMarkerPatternNum	 (UINT pin, int patNum);
	void SetTrigger			     (UINT pin, AWGHS_TRIGGER trigger);
	void SetReference		     (UINT pin, AWGHS_OFFSET_REF reference);
	void SetUsrClkFreq		     (double freq);
	void SetUsrClkSel		     (AWGHS_CLKSEL sel);
	void SetUsrDivReg		     (STEPREG reg);
	void SetUsrDdsPllDiv	     (STEPREG value);
	void SetUsrAdcPllDiv	     (STEPREG value);
	void SetBoardRev		     (UINT rev);
	void SetBoardVersion	     (UINT version);
	void SetGain			     (UINT pin, float gain);
	void SetOffset			     (UINT pin, float offset);
	void SetDcOutput			 (UINT pin, float dcOutput);
	void SetAddress			     (UINT pin, ULONG addr);
	void SetNumPoints		     (UINT pin, ULONG pointCount);
	void SetSyncLineInUse	     (SYNCBUS_LINE thisLine, BOOL inUse); 
	void SetRunningStatus	     (UINT pin, BOOL running);
	void SetLoopCount		     (UINT pin, USHORT loopCount);
	void SetSyncbusMasterState   (UINT pin, BOOL state);
	void SetMarkerSyncLine		 (UINT pin, SYNCBUS_LINE line);
	void ClearMarkerSyncLine	 (UINT pin, SYNCBUS_LINE line);
	void SetDoneFlagSyncLine	 (UINT pin, SYNCBUS_LINE line);
	void ClearDoneFlagSyncLine	 (UINT pin, SYNCBUS_LINE line);
	void SetListPlayed           (UINT pin, BOOL state);
    void AddToListStack          (UINT pin, const char *waveName,USHORT loopCount, AWGHS_TRIGGER trigger,AWGHS_LIST function);
    void SetStackEmpty           (UINT pin);
    void AddToPatternList        (UINT pin, const char *waveName,ULONG address, ULONG numPoints);
    void SetPatternListEmpty     (UINT pin);
    void RemoveFromPatternList   (UINT pin, const char *waveName);
    void SetPinNumber            (UINT pin, int pinNumber);
    int  GetPinNumber            (UINT pin);
  
	// "GET" shadow functions
	AWGHS_RANGE			GetRange (UINT pin);
	AWGHS_CONN_TYPE		GetConnection(UINT pin);
	AWGHS_FILTER		GetFilter(UINT pin);
	double				GetClockFreq(void);
	AWGHS_CLKSEL		GetSelectedClock(void);
	BOOL				GetMarkerState(UINT pin);
	int					GetStartPatternNum(UINT pin);
	int					GetMarkerPatternNum(UINT pin);
	AWGHS_TRIGGER		GetTrigger(UINT pin);
	AWGHS_OFFSET_REF	GetReference(UINT pin);
	double				GetUsrClkFreq(void);
	AWGHS_CLKSEL		GetUsrClkSel(void);
	STEPREG				GetUsrDivReg(void);
	STEPREG				GetUsrDdsPllDiv(void);
	STEPREG				GetUsrAdcPllDiv(void);
	UINT				GetBoardRev(void);
	UINT				GetBoardVersion(void);
	float				GetGain(UINT pin);
	float				GetOffset(UINT pin);
	ULONG				GetAddress(UINT pin);
	ULONG				GetNumPoints(UINT pin);
	BOOL				IsSyncBusLineInUse(SYNCBUS_LINE thisLine);
	BOOL				GetRunningStatus(UINT pin);
	USHORT				GetLoopCount(UINT pin);
	BOOL				GetSyncbusMasterState(UINT pin);
	BOOL				GetListPlayed(UINT pin);
	USHORT				GetStackCount(UINT pin);
    void                GetFromListStack(UINT pin, USHORT stackPtr, char * waveName,ULONG *loopCount, AWGHS_TRIGGER *trigger,AWGHS_LIST *function);
	USHORT				GetPatternCount(UINT pin);
    void                GetFromPatternList(UINT pin, USHORT listPtr, char * waveName,ULONG *address, ULONG *numPoints);

    
    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
    AwgHsHardwareStatus* GetHs (void);

    const AwgHsChannelState& GetChannelState (UINT pin);
          AwgHsChannelState* GetChannelStatePtr (UINT pin);
    const AwgHsChannelState& GetChannel(UINT pin) const;

	void SetTestState (UINT pin, AwgHsChannelState* testState);

private:

	AwgHsChannelState*      GetChannelPtr(UINT pin);
	AwgHsChannelState*      m_testState;

    AwgHsHardwareStatus* m_hs;        // Shared memory.
    AwgHsHardwareStatus m_altHs;
};

class INVENTORY_API StiAwgHsCalibration : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
	float	GetOffsetDacOffset (UINT pin, UINT pole) const	{return m_offsetDacOffset[PN(pin)][PL(pole)];}
	float	GetOffsetDacGain (UINT pin, UINT pole) const {return m_offsetDacGain[PN(pin)][PL(pole)];}
    float	GetForceDacOffset (UINT pin, UINT pole, UINT range, UINT filter) const    {return m_forceDacOffset[PN(pin)][PL(pole)][R(range)][F(filter)];}
	float	GetGainDacGain (UINT pin, UINT pole, UINT range, UINT filter) const {return m_gainDacGain[PN(pin)][PL(pole)][R(range)][F(filter)];}
	float   GetGainDacFsVolt (UINT pin, UINT pole, UINT range, UINT filter) const {return m_gainDacFsVolt[PN(pin)][PL(pole)][R(range)][F(filter)];}

	void	SetOffsetDacOffset (UINT pin, UINT pole, float value) {m_offsetDacOffset[PN(pin)][PL(pole)] = value;}
	void	SetOffsetDacGain (UINT pin, UINT pole, float value) {m_offsetDacGain[PN(pin)][PL(pole)] = value;}
    void	SetForceDacOffset  (UINT pin, UINT pole, UINT range, UINT filter, float value)  {m_forceDacOffset[PN(pin)][PL(pole)][R(range)][F(filter)] = value;}
    void	SetGainDacGain (UINT pin, UINT pole, UINT range, UINT filter, float value) {m_gainDacGain[PN(pin)][PL(pole)][R(range)][F(filter)] = value;}
	void	SetGainDacFsVolt (UINT pin, UINT pole, UINT range, UINT filter, float value) {m_gainDacFsVolt[PN(pin)][PL(pole)][R(range)][F(filter)] = value;}

    StiAwgHsCalibration ();
    StiAwgHsCalibration (const StiAwgHsCalibration&);
    StiAwgHsCalibration& operator = (const StiAwgHsCalibration&);
    virtual ~StiAwgHsCalibration ();

	// Serialization support items
	void Serialize(CArchive& ar);
	void SerializeTextOut(CStdioFile& outFile);
	int SerializeTextIn(CStdioFile& inFile);
private:
    float m_offsetDacOffset[AWGHS_PINS][AWGHS_POLES];
	float m_offsetDacGain[AWGHS_PINS][AWGHS_POLES];
    float m_forceDacOffset[AWGHS_PINS][AWGHS_POLES][AWGHS_RANGES][AWGHS_FILTERS];
	float m_gainDacGain[AWGHS_PINS][AWGHS_POLES][AWGHS_RANGES][AWGHS_FILTERS];
	float m_gainDacFsVolt[AWGHS_PINS][AWGHS_POLES][AWGHS_RANGES][AWGHS_FILTERS];
};

class INVENTORY_API StiAwgHsBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------

    const StiAwgHsShadow& GetShadow (void) const {return m_shadow;}
    StiAwgHsShadow 	  	 &ModShadow (void)       {return m_shadow;}

	StiAwgHsShadow	*GetShadowPtr(void) {return &m_shadow;}
    StiAwgHsBoard ();
    StiAwgHsBoard (const StiAwgHsBoard&);
    StiAwgHsBoard& operator = (const StiAwgHsBoard&);
    virtual ~StiAwgHsBoard ();

	// Serialization support items
	void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);
    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    StiAwgHsCalibration* GetCalibration (void) {return &m_calibration;}
    AwgHsHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
    void ShadowPinNumber(UINT pin, int pinNumber) {m_shadow.SetPinNumber (pin + 1, pinNumber);}

	//Waveform reference by name support
	UINT AddWaveform(UINT pin, const char *wave, UINT numPoints);//Add a Waveform to the list
	//
	//	Retrieve a waveform from the list, by name and also returns its index
	//
	BOOL GetWaveform(UINT pin, const char *name, AWGHS_WAVEFORM_TYPE &wave, UINT &idx);
	UINT GetWaveformCount(UINT pin);//Return number of waveforms in the list for this pin
	BOOL GetWaveform(UINT pin, UINT index, AWGHS_WAVEFORM_TYPE &wave);//Retrieve a waveform based on its numeric position in the list
	BOOL DeleteWaveform (UINT pin, const char *wave);//Delete a waveform from the list for this pin
	void DeleteAllWaveforms (UINT pin);//Delete all waveforms from list for this pin

	//channel parameters
	void	SetChanTimeout(UINT pin, double timeout);
	double	GetChanTimeout(UINT pin);

	//Register support
	void ResetRegisterShadow(void);
    BOOL IsRegisterIllegal    (UINT address);
    BOOL IsRegisterNoShadow   (UINT address);
    BOOL IsRegisterMustShadow (UINT address);

private:
    StiAwgHsShadow			m_shadow;
    StiAwgHsCalibration		m_calibration;
	AwgHsWaveformList		m_waveformList[AWGHS_PINS];
	double					m_chanTimeout[AWGHS_PINS];

};

//#undef P
#undef PN
#undef PL
#undef R
#undef F

#endif // __cplusplus

#endif
