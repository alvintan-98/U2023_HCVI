//
// Copyright (c) 2002 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage DSPHS board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#ifndef DSPHSBoard_H
#define DSPHSBoard_H

//include "TestHeadBoard.h"
#include "../../IDrivers/DspHs/GDspHs.h"
#include "../Dsp/DspBoard.h"

// WXS:  Waveform (D or S) High Speed;  describes board properties common to 
// Digitizer and Synthesizer 


#define DSPHS_PINS				2
#define DSPHS_POLES				3
#define DSPHS_RANGES			3
#define DSPHS_FILTERS			3
#define DSPHS_MEM_SIZE_EMUL		1024
#define	DSPHS_REG_SPACE			512

typedef enum 
{
	DSPHS_BOARD = 0,
	DIGHS_BOARD,
	AWGHS_BOARD
} DSPHS_BOARD_TYPE;

struct DspHsMemory
{
    STEPREG dataIO[DSPHS_PINS][DSPHS_MEM_SIZE_EMUL];
    STEPREG marker[DSPHS_PINS][DSPHS_MEM_SIZE_EMUL];
};


struct DspHsState
{
    double			clockFreq;    // duplicated in DspHsChannelState for GDT access
    DSPHS_CLKSEL	clockSelect;  // duplicated in DspHsChannelState for GDT access
	STEPREG			ddsDivider;
	STEPREG			adcDivider;
	STEPREG			usrDividerReg;
	double			usrClkFreq;
	DSPHS_CLKSEL	usrClkSelect;
	UINT			boardRev;
};



struct DspHsChannelState 
{
    //DspHsChannelState(): pinNumber(0) {}  // messes up gdt's method of accessing this struct's members

    DSPHS_RANGE			range;
	DSPHS_FILTER		filter;
    DSPHS_TRIGGER		trigger;

    DSPHS_CONN_TYPE		connection; 
    // these gdt display-only switches to be kept in sync with Connection
    BOOL Ana1Switch;
    BOOL DutAPosSwitch;
    BOOL DutBPosSwitch;
    BOOL DutBNegSwitch;
    BOOL DutANegSwitch;
    BOOL Ana3Switch;
    BOOL AdcSwitchPos;
    BOOL AdcSwitchNeg;
    BOOL CoaxSwitch;
    
	DSPHS_OFFSET_REF	reference;
	// these gdt display-only switches to be kept in sync with reference
    BOOL dutARefSwitch;
    BOOL dutBRefSwitch;
    BOOL gndRefSwitch;

	BOOL				markerEnabled;
	BOOL				tmuConnected;
	unsigned int		startAddress; // AWG only.
	unsigned int		numPoints;    // AWG only.
    //float				fullScale;
    float               offset;
    BOOL				master;
    SYNCBUS_LINE		line;
    int                 pinNumber; // Envision resource number;

    double			clockFreq;     // duplicate of DspHsState->clockFreq hack added for GDT access
    DSPHS_CLKSEL	clockSelect;   // duplicate of DspHsState->clockSelect hack added for GDT access 
    
    double timeOut; // duplicate of m_timeout[DSPHS_PINS] in StiDigHsBoard for GDT
    DSP_RUN_STATE running;  
    
    DSPHS_REF_MUX referenceMux; // for gdt use only, value determined by clockSelect
    DSPHS_DIRECT_MUX directMux; // for gdt use only, value determined by clockSelect
    
};

#define DSPHS_HS_KEY 0x0F0F0F0F

#ifdef __cplusplus // Required for compatibility with CVI

struct DspHsHardwareStatus
{
    int m_key;
    // Hardware Status data goes here.
	struct DspHsChannelState	channelStatus[DSPHS_PINS];
	struct DspHsState			dspHsStatus;

  void SetConnectSwitches( UINT pin, DSPHS_CONN_TYPE  connection );
  void SetMuxes( UINT pin, DSPHS_CLKSEL clockSelect );
  void SetReferenceSwitches( UINT pin, DSPHS_OFFSET_REF  reference );
	
};

class INVENTORY_API StiDspHsShadow : public CObject
{
    public:										
    
    //-------------------- 'get' or 'set' functions--------------
    StiDspHsShadow ();
    StiDspHsShadow (const StiDspHsShadow&);
    StiDspHsShadow& operator = (const StiDspHsShadow&);
    virtual ~StiDspHsShadow ();
    // Hardware status structure accessors go here.
    
	// "SET" shadow functions
    //void ShadowData (UINT pin, ULONG startAddress, ULONG numPoints, STEPREG* data);
    void SetClockFreq (double freq);
    void SetSelectedClock (DSPHS_CLKSEL clkSel);
    void SetDirectMux (UINT pin, DSPHS_DIRECT_MUX directMux);
    void SetReferenceMux (UINT pin, DSPHS_REF_MUX referenceMux);
    void SetRunning  (UINT pin, DSP_RUN_STATE running);
    void SetRange  (UINT pin, DSPHS_RANGE range);
    void SetConnection (UINT pin, DSPHS_CONN_TYPE connection);
	void SetFilter(UINT pin, DSPHS_FILTER filter);
	void SetTmuConnectState(UINT pin, BOOL connected);
    void SetStartAddress  (UINT pin, unsigned int startAddress);
    void SetNumPoints  (UINT pin, unsigned int numPoints);
    void SetMaster  (UINT pin, BOOL master );
    void SetLine  (UINT pin, SYNCBUS_LINE line );
	void SetMarkerState(UINT pin, BOOL enabled);
	void SetTrigger(UINT pin, DSPHS_TRIGGER trigger);
	void SetReference(UINT pin, DSPHS_OFFSET_REF reference);
	void SetUsrClkFreq(double freq);
	void SetUsrClkSel(DSPHS_CLKSEL sel);
	void SetUsrDivReg(STEPREG reg);
	void SetUsrDdsPllDiv(STEPREG value);
	void SetUsrAdcPllDiv(STEPREG value);
	void SetBoardRev(UINT rev);
	void SetOverRangeFlag(UINT pin, BOOL state);
	void SetTimeOutFlag(UINT pin, BOOL state);
    void SetPinNumber            (UINT pin, int pinNumber);
    int  GetPinNumber            (UINT pin);
    void SetTimeOut ( UINT pin, double timeOut );  

    void SetTestState (UINT pin, DspHsChannelState* testState );  

	// "GET" shadow functions
    DSP_RUN_STATE       GetRunning  (UINT pin);
    DSPHS_RANGE			GetRange (UINT pin);
	DSPHS_CONN_TYPE		GetConnection(UINT pin);
	DSPHS_FILTER		GetFilter(UINT pin);
	BOOL				GetTmuConnectState(UINT pin);
    unsigned int       GetStartAddress(UINT pin);
    unsigned int       GetNumPoints(UINT pin);
    BOOL                GetMaster (UINT pin);
    SYNCBUS_LINE        GetLine (UINT pin);
    double		        GetClockFreq(void);
	DSPHS_CLKSEL		GetSelectedClock(void);
    DSPHS_DIRECT_MUX    GetDirectMux (UINT pin);
    DSPHS_REF_MUX       GetReferenceMux (UINT pinx);
	BOOL				GetMarkerState(UINT pin);
	DSPHS_TRIGGER		GetTrigger(UINT pin);
	DSPHS_OFFSET_REF	GetReference(UINT pin);
	double				GetUsrClkFreq(void);
	DSPHS_CLKSEL		GetUsrClkSel(void);
	STEPREG				GetUsrDivReg(void);
	STEPREG				GetUsrDdsPllDiv(void);
	STEPREG				GetUsrAdcPllDiv(void);
	UINT				GetBoardRev(void);
	BOOL                GetOverRangeFlag(UINT pin);
	BOOL                GetTimeOutFlag(UINT pin);
    double              GetTimeOut (UINT pin);


    //void SetStart  (UINT pin,ULONG startAddress, ULONG numPoints, DSP_TRIGGERSRC trigger, BOOL chanBUseChanAStart);
    //void SetSyncMaster (UINT pin, BOOL master, SYNCBUS_LINE line, AWG_SYNCBUS_TRIGGER trigger);
	//void SetOverRangeWarning(UINT pin, BOOL disabled);
	//BOOL OverRangeWarningDisabled(UINT pin);

    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
    DspHsHardwareStatus* GetHs (void);

private:
    DspHsHardwareStatus* m_hs;        // Shared memory.
    DspHsHardwareStatus m_altHs;
    DspHsChannelState* m_testState;
    UINT testPin;
};



class INVENTORY_API StiDspHsBoard : public StiTestHeadBoard
{
public:										

    //-------------------- 'get' or 'set' functions--------------
    const StiDspHsShadow& GetShadow (void) const {return m_shadow;}
    StiDspHsBoard ();
    StiDspHsBoard (const StiDspHsBoard&);
    StiDspHsBoard& operator = (const StiDspHsBoard&);
    virtual ~StiDspHsBoard ();

	// shadow member functions
	// Set Shadow
	void ShadowRunning(UINT pin, DSP_RUN_STATE running) {m_shadow.SetRunning(pin, running);}
	void ShadowRange(UINT pin, DSPHS_RANGE range) {m_shadow.SetRange(pin, range);}
	void ShadowConnection(UINT pin, DSPHS_CONN_TYPE connection) {m_shadow.SetConnection(pin, connection);}
	void ShadowFilter(UINT pin, DSPHS_FILTER filter) {m_shadow.SetFilter(pin, filter);}
	void ShadowTmuConnection(UINT pin, BOOL connected) {m_shadow.SetTmuConnectState(pin, connected);}
	void ShadowStartAddress(UINT pin, unsigned int startAddress) {m_shadow.SetStartAddress(pin, startAddress);}
	void ShadowNumPoints(UINT pin, unsigned int numPoints) {m_shadow.SetNumPoints(pin, numPoints);}
	void ShadowMaster(UINT pin, BOOL master) {m_shadow.SetMaster(pin, master);}
	void ShadowLine(UINT pin, SYNCBUS_LINE line) {m_shadow.SetLine(pin, line);}
	void ShadowClockSelect(DSPHS_CLKSEL clkSel) {m_shadow.SetSelectedClock(clkSel);}
	void ShadowClockFreq(double freq) {m_shadow.SetClockFreq(freq);}
	void ShadowDirectMux(UINT pin, DSPHS_DIRECT_MUX directMux) {m_shadow.SetDirectMux(pin, directMux);}
	void ShadowReferenceMux(UINT pin, DSPHS_REF_MUX referenceMux) {m_shadow.SetReferenceMux(pin, referenceMux);}
	void ShadowMarkerState(UINT pin, BOOL enabled) {m_shadow.SetMarkerState(pin, enabled);}
	void ShadowTrigger(UINT pin, DSPHS_TRIGGER trigger) {m_shadow.SetTrigger(pin, trigger);}
	void ShadowReference(UINT pin, DSPHS_OFFSET_REF reference) {m_shadow.SetReference(pin, reference);}
	void ShadowUsrClkFreq(double freq){m_shadow.SetUsrClkFreq(freq);}
	void ShadowUsrClkSel(DSPHS_CLKSEL sel){m_shadow.SetUsrClkSel(sel);}
	void ShadowUsrDivReg(STEPREG reg){m_shadow.SetUsrDivReg(reg);}
	void ShadowUsrDdsPllDiv(STEPREG value){m_shadow.SetUsrDdsPllDiv(value);}
	void ShadowUsrAdcPllDiv(STEPREG value){m_shadow.SetUsrAdcPllDiv(value);}
	void ShadowBoardRev(UINT rev){m_shadow.SetBoardRev(rev);}
    void ShadowPinNumber(UINT pin, int pinNumber) {m_shadow.SetPinNumber (pin, pinNumber);}
    void ShadowTimeOut(UINT pin, double timeOut) {m_shadow.SetTimeOut (pin, timeOut);}

	// Get Shadow
	DSP_RUN_STATE       GetRunningShadow(UINT pin)      {return m_shadow.GetRunning(pin);}
	DSPHS_RANGE			GetRangeShadow(UINT pin)        {return m_shadow.GetRange(pin);}
	DSPHS_CONN_TYPE		GetConnectionShadow(UINT pin)   {return m_shadow.GetConnection(pin);}
	DSPHS_FILTER		GetFilterShadow(UINT pin)       {return m_shadow.GetFilter(pin);}
	BOOL				GetTmuConnectShadow(UINT pin)   {return m_shadow.GetTmuConnectState(pin);}
	unsigned int       GetStartAddressShadow(UINT pin) {return m_shadow.GetStartAddress(pin);}
	unsigned int       GetNumPointsShadow(UINT pin)    {return m_shadow.GetNumPoints(pin);}
	BOOL                GetMasterShadow(UINT pin)       {return m_shadow.GetMaster(pin);}
	SYNCBUS_LINE        GetLineShadow(UINT pin)         {return m_shadow.GetLine(pin);}
	DSPHS_CLKSEL		GetSelectedClockShadow(void)    {return m_shadow.GetSelectedClock();}
	double				GetClockFreqShadow(void)        {return m_shadow.GetClockFreq();}
	DSPHS_DIRECT_MUX	GetDirectMuxShadow(UINT pin)    {return m_shadow.GetDirectMux(pin);}
	DSPHS_REF_MUX	    GetReferenceMuxShadow(UINT pin) {return m_shadow.GetReferenceMux(pin);}
	BOOL				GetMarkerShadow(UINT pin)       {return m_shadow.GetMarkerState(pin);}
	DSPHS_TRIGGER		GetTriggerShadow(UINT pin)      {return m_shadow.GetTrigger(pin);}
	DSPHS_OFFSET_REF	GetReferenceShadow(UINT pin)    {return m_shadow.GetReference(pin);}
	double				GetUsrClkFreqShadow(void)       {return m_shadow.GetUsrClkFreq();}
	DSPHS_CLKSEL		GetUsrClkSelShadow(void)        {return m_shadow.GetUsrClkSel();}
	STEPREG				GetUsrDivRegShadow(void)        {return m_shadow.GetUsrDivReg();}
	STEPREG				GetUsrDdsPllDivShadow(void)     {return m_shadow.GetUsrDdsPllDiv();}
	STEPREG				GetUsrAdcPllDivShadow(void)     {return m_shadow.GetUsrAdcPllDiv();}
	UINT				GetBoardRevShadow(void)         {return m_shadow.GetBoardRev();}
	int 				GetPinNumber(UINT pin)          {return m_shadow.GetPinNumber(pin);}

	// Serialization support items
    DspHsHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
    void SetTestState (UINT pin, DspHsChannelState* testState );    

private:
    StiDspHsShadow m_shadow;
};


class INVENTORY_API StiDigHsCalibration : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    float GetMeasureGain (UINT pin, UINT pole, UINT range, UINT filter) const {return m_gain[pin][pole][range][filter];}
    void SetMeasureGain   (UINT pin, UINT pole, UINT range, UINT filter, float value)  {m_gain[pin][pole][range][filter] = value;}
    float GetMeasureOffset (UINT pin, UINT pole, UINT range, UINT filter) const  {return m_offset[pin][pole][range][filter];}
    void SetMeasureOffset (UINT pin, UINT pole, UINT range, UINT filter, float value)  {m_offset[pin][pole][range][filter] = value;}

    StiDigHsCalibration ();
    StiDigHsCalibration (const StiDigHsCalibration&);
    StiDigHsCalibration& operator = (const StiDigHsCalibration&);
    virtual ~StiDigHsCalibration ();

	// Serialization support items
	void Serialize(CArchive& ar);
	void SerializeTextOut(CStdioFile& outFile);
	int SerializeTextIn(CStdioFile& inFile);
private:
    float m_gain[DSPHS_PINS][DSPHS_POLES][DSPHS_RANGES][DSPHS_FILTERS];
    float m_offset[DSPHS_PINS][DSPHS_POLES][DSPHS_RANGES][DSPHS_FILTERS];
};


class INVENTORY_API StiDigHsBoard : public StiDspHsBoard
{
public:
    StiDigHsBoard ();
    StiDigHsBoard (const StiDigHsBoard&);
    StiDigHsBoard& operator = (const StiDigHsBoard&);
    virtual ~StiDigHsBoard ();


    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    StiDigHsCalibration* GetCalibration (void) {return &m_calibration;}

	void SetChanTimeout (int chan, double val) {
	    m_timeout[chan] = val;
	    ShadowTimeOut( chan, m_timeout[chan] );
	}
	double GetChanTimeout (int chan) {return m_timeout[chan];}
	void SetChanMeasureType (int chan, DIGHS_MEASURE_TYPE measType) {m_measureType[chan] = measType;}
	DIGHS_MEASURE_TYPE GetChanMeasureType (int chan) {return m_measureType[chan];}
	void SetChanMeasureBin (int chan, UINT bin) {m_measureBin[chan] = bin;}
	UINT GetChanMeasureBin (int chan) {return m_measureBin[chan];}
	BOOL OverRangeWarnDisabled(int chan) {return m_overRangeWarnFlag[chan];}
	void SetOverRangeWarnFlag(int chan, BOOL disabled) {m_overRangeWarnFlag[chan]=disabled;}

	BOOL GetOverRangeFlag(UINT pin);
	void SetOverRangeFlag(UINT pin, BOOL state);
	BOOL GetTimeOutFlag(UINT pin);
	void SetTimeOutFlag(UINT pin, BOOL state);

	void Serialize		(CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);

	//Register support
	void ResetRegisterShadow(void);
    BOOL IsRegisterIllegal    (UINT address);
    BOOL IsRegisterNoShadow   (UINT address);
    BOOL IsRegisterMustShadow (UINT address);

private:
   StiDigHsCalibration m_calibration;
   double m_timeout[DSPHS_PINS];
   DIGHS_MEASURE_TYPE m_measureType[DSPHS_PINS];
   UINT m_measureBin[DSPHS_PINS];
   BOOL m_overRangeWarnFlag[DSPHS_PINS];
   BOOL m_overRangeFlag[DSPHS_PINS];
   BOOL m_timeOutFlag[DSPHS_PINS];
};

#endif // __cplusplus

#endif
