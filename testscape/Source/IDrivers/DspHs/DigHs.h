/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */


#ifndef DIGHS_H
#define DIGHS_H

////////
#include "GDspHs.h"
#include "../GIDrivers.h"
#include "../IDriver.h"

#include "GOemTester.h"
#include "Source/IDrivers/Inventory/InventoryEntry.h"
#include "DspHsBoard.h"

class StiTestHeadBoard;
class StiMessageList;

// High Speed Digitizer Class, Inherits from IDriver Class
class IDRIVERS_API StiDigHS : public StiIDriver
{
public:

#ifdef PINMAP_IAPI	
	STISTATUS ClearMarker	(const char* name, MultiSiteInt startAddress, MultiSiteInt numPoints);
	STISTATUS ClearMarker	(const char* name, ULONG startAddress, ULONG numPoints);
	STISTATUS Connect		(const char* name, DIGHS_CONN_TYPE connect, DIGHS_RANGE range, DIGHS_FILTER filter);
	STISTATUS DisableMarker (const char *name);
	void	  DisableOverRangeWarning(const char *name);
	STISTATUS Disconnect	(const char *name);
	STISTATUS EnableMarker	(const char *name);
	void      EnableOverRangeWarning(const char *name);
	STISTATUS LoadWaveform	(const char* name, ULONG startAddress, ULONG numPoints, MultiSiteArray<float>& waveChan1, MultiSiteArray<float>& waveChan2);
	STISTATUS LoadWaveform	(const char* name, ULONG startAddress, ULONG numPoints, float *waveChan1 = NULL, float  *waveChan2 = NULL);
	STISTATUS MeasureSetup	(const char* name, DIGHS_MEASURE_TYPE measureType = DIGHS_TIME, UINT bin=0, double clockFreq=DIGHS_DEFAULT_CLOCK_FREQ);
	STISTATUS MeasureSetup	(const char* name, DIGHS_MEASURE_TYPE measureType, MultiSiteInt bin, MultiSiteDouble clockFreq);
	STISTATUS ReadBinaryData(const char *name, ULONG startAddress, ULONG numPoints, USHORT *chan1Data = NULL, USHORT *chan2Data = NULL);
    STISTATUS ReadMarker	(const char *name, ULONG startAddress, ULONG numPoints, USHORT *markerArray);
	STISTATUS ReadWaveform	(const char* name, ULONG  startAddress, ULONG  numPoints, MultiSiteArray<float>& waveChan1, MultiSiteArray<float>& waveChan2);
	STISTATUS ReadWaveform	(const char* name, ULONG  startAddress, ULONG  numPoints, float  *waveChan1 = NULL, float  *waveChan2 = NULL);
	STISTATUS SelectClock	(const char* name, DIGHS_CLKSEL clockSelect);
	STISTATUS SetClock		(const char* name, DIGHS_CLKSEL clockSelect,double frequency);
	STISTATUS SetFilter		(const char *name, DIGHS_FILTER filter);
	STISTATUS SetFilter		(const char *name, double filter);
	STISTATUS SetFilter		(const char *name, MultiSiteDouble filter);
	STISTATUS SetOffsetReference (const char *name, DIGHS_OFFSET_TYPE offset);
	STISTATUS SetRange		(const char *name, MultiSiteDouble voltRange);
	STISTATUS SetRange		(const char *name, double voltRange);
	STISTATUS SetRange		(const char *name, DIGHS_RANGE range);
	STISTATUS SetTimeout	(const char *name, float timeout);
	STISTATUS Start			(const char* name, ULONG startAddress, ULONG numPoints, DIGHS_TRIGGER trigger, BOOL chanBUseChanAStart);
	STISTATUS Stop			(const char* name);
	STISTATUS SyncBusMasterDisable (const char *name, SYNCBUS_LINE line, DIGHS_SBUS_MSTR_MODE mode);
	STISTATUS SyncBusMasterEnable  (const char *name, SYNCBUS_LINE line, DIGHS_SBUS_MSTR_MODE mode);
	STISTATUS TmuConnect	(const char *name);
	STISTATUS TmuDisconnect (const char *name);
	STISTATUS Trigger		(const char *name);
	STISTATUS Wait			(const char *name, float time);
#endif	
#ifndef NO_STRAIGHT_IAPI
	static STISTATUS ClearMarker	(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints);// Clear marker bits in memory
	static STISTATUS Connect		(UINT slot, UINT pin, DIGHS_CONN_TYPE connect, DIGHS_RANGE range, DIGHS_FILTER filter);// Establish analog input connection to ADC
	static STISTATUS DisableMarker	(UINT slot, UINT pin);// Disable marker bits
	static void DisableOverRangeWarning (UINT slot, UINT pin);// Disable Over Range Warning message from measurement

// Disconnect channel from external connections.
// Disconnect opens all DUT, Analog, Cal and Range relays
// Filter settings are unaffected
	static STISTATUS Disconnect		(UINT slot, UINT pin);
	static STISTATUS EnableMarker	(UINT slot, UINT pin);// Enable marker bits
	static void	EnableOverRangeWarning(UINT slot, UINT pin);// Enable Over Range Warning message from measurement

// Load waveform data into memory
// Floating point data is converted to ADC data and stored in memory
// Used to fill memory with initial data.
	static STISTATUS LoadWaveform(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, float *waveChan1 = NULL, float *waveChan2 = NULL);

// Set up measurement parameters for ReadWaveform()
// Default parameters:  
//   measureType == DIGHS_TIME
//   bin == 0 
//   clockFreq == DIGHS_DEFAULT_CLOCK_FREQ
//   Clock Select is set to DIGHS_CLKSEL_REF_DDS in this routine
	static STISTATUS MeasureSetup	(UINT slot, UINT pin, DIGHS_MEASURE_TYPE measureType = DIGHS_TIME, UINT bin=0, double clockFreq=DIGHS_DEFAULT_CLOCK_FREQ);
	static STISTATUS ReadBinaryData	(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *chan1Data = NULL, USHORT *chan2Data = NULL);// Read ADC binary data from memory
	static STISTATUS ReadMarker		(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *markerArray);// Read marker bits from channel; pin=={1 or 2} DUAL not supported

// Read waveform from memory
// ADC data is scaled and converted to float
	static STISTATUS ReadWaveform	(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, float *waveChan1 = NULL, float *waveChan2 = NULL);
	static STISTATUS SelectClock	(UINT slot, DIGHS_CLKSEL clockSelect);// Select ADC sampling clock source using shadowed frequency value from SetClock()
	static STISTATUS SetClock		(UINT slot, DIGHS_CLKSEL clockSelect,double frequency);// Set ADC sampling clock source and frequency

// Set Offset Reference for Digitizer Channel Analog Input.
// To be used AFTER a valid connection has been established.
// Performs break before make relay connections.
// Options are:  DIGHS_OFFSET_DUT, DIGHS_OFFSET_GND.
// Automatically selects DUT_A or DUT_B reference relays for A or B DUT site connections
	static STISTATUS SetOffsetReference (UINT slot, UINT pin, DIGHS_OFFSET_TYPE offset);
	static STISTATUS SetTimeout		(UINT slot, UINT pin, float timeout);// Set timeout value for a channels
	static STISTATUS SetFilter		(UINT slot, UINT pin, DIGHS_FILTER filter);// Set Filter value for current and future analog connections
	static STISTATUS SetFilter		(UINT slot, UINT pin, double filter);// Set Filter value for current and future analog connections, autoranging floating point
	static STISTATUS SetRange		(UINT slot, UINT pin, double voltRange=1.0);
	static STISTATUS SetRange		(UINT slot, UINT pin, DIGHS_RANGE range);// Set Range value for current and future analog connections
	static STISTATUS Start			(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, DIGHS_TRIGGER trigger, BOOL chanBUseChanAStart);// Start digitizer sampling based on trigger event
	static STISTATUS Stop			(UINT slot, UINT pin);// Stop measurement in progress

// Disable SyncBus Master mode for a SyncBus Line
// Current mode available:  DIGHS_MEAS_COMPLETE
	static STISTATUS SyncBusMasterDisable (UINT slot, SYNCBUS_LINE line, DIGHS_SBUS_MSTR_MODE mode);

// Enable SyncBus Master mode for a SyncBus Line
// Current mode available:  DIGHS_MEAS_COMPLETE
	static STISTATUS SyncBusMasterEnable  (UINT slot, UINT pin, SYNCBUS_LINE line, DIGHS_SBUS_MSTR_MODE mode);

	STISTATUS SyncBusDisconnectDrive (UINT slot, unsigned short line);

// Connect buffered analog channel to TMU Bus
// pin=={1 or 2}, Dual not supported
	static STISTATUS TmuConnect		(UINT slot, UINT pin);
	static STISTATUS TmuDisconnect	(UINT slot);// Disconnect currently connected buffered analog channel from TMU Bus
	static STISTATUS Trigger		(UINT slot, UINT pin);// Send a software trigger to start an measurement

// Wait for a waveform measurement to complete 
// Wait() is used in ReadWaveform()
	static STISTATUS Wait(UINT slot, UINT pin, float time);

// Get Timeout flag state
	static BOOL GetTimeOutFlag(UINT slot, UINT pin);
// Get Overrange flag state
	static BOOL GetOverRangeFlag(UINT slot, UINT pin);
#endif


// Set External System Clock Exclusively
static	STISTATUS SetExternalClock (UINT slot);


#ifndef NO_STRAIGHT_IAPI
									

// Open or Not Open (close) Relays on DIGHS board
// Warning:  This function will obviate the current
// shadowed connection state of the board;  its intended
// use is for Checker applications and diagnostics.
// Also note that 'relay' correlates to the K number defined
// for the relay in the 912-0226-00 schematic.  Updates
// to the relay K numbers in the schematic will change relay
// numeric meaning.
    static STISTATUS Relay(UINT slot, BOOL open, UINT relay);

// Connect or disconnect CAL Force Low to GND relay (Used for Cal/Verify)
	static STISTATUS CalForceLowToGnd(UINT slot, BOOL connect);



// Set Fixed ADC clock source divider for 400MHz SAW Oscillator
// Valid range of values for divisor = {4 .. 32}
	static STISTATUS SetFixedClkDivider(UINT slot, UINT divisor);

#endif
// Test if board in "slot" is a DIGHS
    static BOOL      IsDigHs (UINT slot);

// Board Init WITH memory initialization option
    STISTATUS BoardInit (UINT slot, BOOL initMemory);

// Board Init WITHOUT memory initialization
	STISTATUS BoardInit (UINT slot);

    BOOL IsThis (UINT slot);
    StiTestHeadBoard* GetBoard (UINT slot);
    const char* GetTraceModule (void) {return "DIGHS Driver API";}
    const char* GetTraceId     (void) {return "DIGHS Driver";}
	STISTATUS FPGARev (UINT slot, UINT FPGA, char* name, int* rev);

protected:
};
 

///////////




#endif
