/*
 * Copyright (c) 2005 LTX Corp.
 * All Rights Reserved
 */


#ifndef DIGHSB_H
#define DIGHSB_H

////////
#include "../GIDrivers.h"
#include "../IDriver.h"

#include "GOemTester.h"
#include "Source/IDrivers/Inventory/InventoryEntry.h"
#include "DigHsbBoard.h"

class StiTestHeadBoard;
class StiMessageList;

// High Speed Digitizer Class, Inherits from IDriver Class
class IDRIVERS_API StiDigHsb : public StiIDriver
{
public:

#ifdef PINMAP_IAPI    
    STISTATUS ClearMarker               (const char* name, MultiSiteInt startAddress, MultiSiteInt numPoints);
    STISTATUS ClearMarker               (const char* name, ULONG startAddress, ULONG numPoints);
    STISTATUS Connect                   (const char* name, DIGHSB_CONN_TYPE connect, DIGHSB_RANGE range, DIGHSB_FILTER filter, BOOL external_offset= FALSE);
    STISTATUS Connect                   (const char* name, DIGHSB_CONN_TYPE connect, float range, DIGHSB_FILTER filter, BOOL external_offset=FALSE);
    STISTATUS DisableMarker             (const char *name);
    STISTATUS Disconnect                (const char *name);
    STISTATUS EnableMarker              (const char *name);
    void      EnableOverRangeWarning    (const char *name);
    STISTATUS LoadWaveform              (const char* name, ULONG startAddress, ULONG numPoints, BOOL complex, MultiSiteArray<float>& waveChan1, MultiSiteArray<float>& waveChan2);
    STISTATUS LoadWaveform              (const char* name, ULONG startAddress, ULONG numPoints, BOOL complex, float *waveChan1 = NULL, float  *waveChan2 = NULL);
    STISTATUS ReadMarkers               (const char *name, ULONG *markerArray);
    STISTATUS ReadWaveform              (const char* name, const char *waveName, MultiSiteArray<float>& waveChan1, MultiSiteArray<float>& waveChan2, ULONG count = 0, ULONG offset = 0, BOOL sixteenBits = TRUE);
    STISTATUS ReadWaveform              (const char* name, const char *waveName, float  *waveChan1 = NULL, float  *waveChan2 = NULL, ULONG count = 0, ULONG offset = 0, BOOL sixteenBits = TRUE);
    STISTATUS ReadWaveform              (const char* name, const char *waveName, double *waveChan1 = NULL, double *waveChan2 = NULL, ULONG count = 0, ULONG offset = 0, BOOL sixteenBits = TRUE);
    STISTATUS SelectClock               (const char* name, DIGHSB_CLKSEL clockSelect);
    STISTATUS SetClock                  (const char* name, DIGHSB_CLKSEL clockSelect,double frequency);
    STISTATUS SetFilter                 (const char *name, DIGHSB_FILTER filter);
    STISTATUS SetFilter                 (const char *name, double filter);
    STISTATUS SetFilter                 (const char *name, MultiSiteDouble filter);
    STISTATUS SetOffsetReference        (const char *name, DIGHSB_OFFSET_TYPE offset, float dacValue = 0.0);
    STISTATUS SetOffsetVoltage          (const char *name, float offsetValue);
    STISTATUS SetRange                  (const char *name, MultiSiteDouble voltRange);
    STISTATUS SetRange                  (const char *name, double voltRange);
    STISTATUS SetRange                  (const char *name, DIGHSB_RANGE range);
    STISTATUS Start                     (const char* name, const char *waveName, BOOL triggered=FALSE, BOOL singlestep = FALSE, USHORT utpAverage = 1, BOOL dualSync = FALSE );
    STISTATUS Stop                      (const char* name, BOOL triggered = FALSE);
    STISTATUS SyncBusMasterDisable      (const char *name, SYNCBUS_LINE line, DIGHSB_SBUS_MSTR_MODE mode);
    STISTATUS SyncBusMasterEnable       (const char *name, SYNCBUS_LINE line, DIGHSB_SBUS_MSTR_MODE mode);
    STISTATUS TmuConnect                (const char *name);
    STISTATUS TmuDisconnect             (const char *name);
    STISTATUS Wait                      (const char *name, float timeOut);
#endif    
#ifndef NO_STRAIGHT_IAPI
    static STISTATUS ClearMarker        (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints);// Clear marker bits in memory
    static STISTATUS Connect            (UINT slot, UINT pin, DIGHSB_CONN_TYPE connect, DIGHSB_RANGE range, DIGHSB_FILTER filter, BOOL external_offset = FALSE);// Establish analog input connection to ADC
    static STISTATUS ConnectSyncTrigger (UINT slot, UINT pin, DIGHSB_SYNC_CONNECT syncCon, SYNCBUS_LINE syncLine);
    static STISTATUS DisconnectSyncTrigger (UINT slot, UINT pin, DIGHSB_SYNC_CONNECT syncCon);
    static STISTATUS ConnectInternalTrigger (UINT slot, UINT pin, DIGHSB_SYNC_CONNECT syncCon);
    static STISTATUS DisconnectInternalTrigger (UINT slot, UINT pin);
    static STISTATUS GenerateTrigger (UINT slot, UINT pin);
    static STISTATUS DefineWaveform     (UINT slot, UINT pin, const char *waveName, ULONG startAddress, ULONG numPoints, USHORT loops = 1/*, USHORT utpAverage = 1*/,BOOL sixteenBits = TRUE);
    static STISTATUS DisableMarker      (UINT slot, UINT pin);// Disable marker bits

    static STISTATUS Load16BitData      (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, BOOL complex, USHORT *waveArray, UINT inc);
    static STISTATUS Load32BitData      (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, BOOL complex, ULONG *waveArray, UINT inc);
// Load waveform data into memory
// Floating point data is converted to ADC data and stored in memory
// Used to fill memory with initial data.
    static STISTATUS LoadWaveform (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, BOOL complex, float *waveChan1 = NULL, float *waveChan2 = NULL);

    static STISTATUS DisconnectOffsetDacABus (UINT slot, UINT pin);
    static STISTATUS ConnectOffsetDacABus    (UINT slot, UINT pin);

// Disconnect channel from external connections.
// Disconnect opens all DUT, Analog, Cal and Range relays
// Filter settings are unaffected
    static STISTATUS Disconnect         (UINT slot, UINT pin, BOOL keepOffsetMode = FALSE );
    static STISTATUS EnableMarker       (UINT slot, UINT pin);// Enable marker bits
    static void EnableOverRangeWarning  (UINT slot, UINT pin);// Enable Over Range Warning message from measurement


// Set up measurement parameters for ReadWaveform()
// Default parameters:  
//   measureType == DIGHSB_TIME
//   bin == 0 
//   clockFreq == DIGHSB_DEFAULT_CLOCK_FREQ
//   Clock Select is set to DIGHSB_CLKSEL_REF_DDS in this routine
    
    static STISTATUS ReadBinary16BitData (UINT slot, UINT pin, const char *waveName, USHORT *chan1Data = NULL, USHORT *chan2Data = NULL, ULONG pointCount=0, ULONG offset=0);// Read ADC binary data from memory
    static STISTATUS ReadBinary16BitDataByAddress (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex = FALSE);

    static STISTATUS ReadBinary32BitDataByAddress (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *wavearray, BOOL complex = FALSE);
    static STISTATUS ReadMarkerCount(UINT slot, UINT pin, USHORT *markerCount);
    static STISTATUS ReadMarkers     (UINT slot, UINT pin, ULONG *markerArray);// Read marker bits from channel; pin=={1 or 2} DUAL not supported
// Read waveform from memory
// ADC data is scaled and converted to float
    static STISTATUS ReadWaveform   (UINT slot, UINT pin, const char *waveName, float  *waveChan1 = NULL, float  *waveChan2 = NULL, ULONG count=0, ULONG offset=0, BOOL sixteenBits = TRUE);
    static STISTATUS ReadWaveform   (UINT slot, UINT pin, const char *waveName, double *waveChan1 = NULL, double *waveChan2 = NULL, ULONG count=0, ULONG offset=0, BOOL sixteenBits = TRUE);
    static STISTATUS SelectClock    (UINT slot, DIGHSB_CLKSEL clockSelect);// Select ADC sampling clock source using shadowed frequency value from SetClock()
    static STISTATUS SetClock       (UINT slot, DIGHSB_CLKSEL clockSelect,double frequency);// Set ADC sampling clock source and frequency
// Set effective sample rate, this includes divider setting
    static STISTATUS SetSampleRate  (UINT slot, DIGHSB_CLKSEL clockSelect, double frequency);
    static STISTATUS SetLoFrequency (UINT slot, UINT pin,  double lo_freq, double adc_rate);
    static STISTATUS EnableDDC (UINT slot, UINT pin);
    static STISTATUS DisableDDC (UINT slot, UINT pin);
    static STISTATUS EnableSynchronizeDDC_LO(UINT slot);
    static STISTATUS ResetDDC_LO(UINT slot);
    static STISTATUS ClockPerUTPSync (UINT slot, UINT channel, unsigned int delayCount);
    static STISTATUS DisableUTPSync (UINT slot, UINT channel);
    static STISTATUS EnableBurstRead (UINT slot, UINT pin);
    static STISTATUS DisableBurstRead (UINT slot, UINT pin);
    static STISTATUS EnableUTPTestMode (UINT slot, UINT pin);
    static STISTATUS DisableUTPTestMode (UINT slot, UINT pin);
    static STISTATUS SetDecimationRatio(UINT slot, UINT pin, ULONG k);

    // Set the divider value
    static STISTATUS EnablePointClockDivider   (UINT slot, UINT pin); 
    static STISTATUS DisablePointClockDivider  (UINT slot, UINT pin); 

// Set Offset Reference for Digitizer Channel Analog Input.
// To be used AFTER a valid connection has been established.
// Performs break before make relay connections.
// Options are:  DIGHSB_OFFSET_DUT, DIGHSB_OFFSET_GND.
// Automatically selects DUT_A or DUT_B reference relays for A or B DUT site connections
    static STISTATUS SetOffsetReference (UINT slot, UINT pin, DIGHSB_OFFSET_TYPE offset, float dacValue = 0.0);
    static STISTATUS SetOffsetVoltage   (UINT slot, UINT pin, float offsetValue);
    static STISTATUS SetFilter          (UINT slot, UINT pin, DIGHSB_FILTER filter);// Set Filter value for current and future analog connections
    static STISTATUS SetRange           (UINT slot, UINT pin, double voltRange=1.0);
    static double    GetActualRange     (double voltRange);
    static STISTATUS SetRange           (UINT slot, UINT pin, DIGHSB_RANGE range);// Set Range value for current and future analog connections
    static STISTATUS Start              (UINT slot, UINT pin, const char *waveName, BOOL triggered=FALSE, BOOL singlestep=FALSE, USHORT utpAverage = 1, BOOL dualSync = FALSE );// Start digitizer sampling based on trigger event
    static STISTATUS Start              (UINT slot, UINT pin, const char *waveName1, USHORT utpAverage1, const char *waveName2, USHORT utpAverage2, BOOL triggered=FALSE, BOOL singlestep=FALSE, BOOL dualSync = FALSE );// Start digitizer sampling based on trigger event
    static STISTATUS Stop               (UINT slot, UINT pin, BOOL triggered = FALSE);// Stop measurement in progress


	virtual STISTATUS SyncBusDisconnectDrive (UINT slot, unsigned short line); 
	virtual STISTATUS SyncBusDisconnectReceive (UINT /*slot*/, unsigned short /*line*/) {return STISTATUS_OK;}

// Wait for a waveform measurement to complete 
// Wait() is used in ReadWaveform()
    static STISTATUS Wait       (UINT slot, UINT pin, float timeOut);
// Get Timeout flag state
    static BOOL GetTimeOutFlag  (UINT slot, UINT pin);
// Get Overrange flag state
    static BOOL GetOverRangeFlag(UINT slot, UINT pin);
// Set the nominal flag 
    static void SetCalType(UINT slot, UINT pin, DIGHSB_CAL_TYPE calType);

#endif



#ifndef NO_STRAIGHT_IAPI
// Open or Not Open (close) Relays on DIGHSB board
// Warning:  This function will obviate the current
// shadowed connection state of the board;  its intended
// use is for Checker applications and diagnostics.
// Also note that 'relay' correlates to the K number defined
// for the relay in the 912-0226-00 schematic.  Updates
// to the relay K numbers in the schematic will change relay
// numeric meaning.
    static STISTATUS Relay(UINT slot, BOOL open, UINT relay);


#endif
// Test if board in "slot" is a DIGHSB
    static BOOL      IsDigHsb (UINT slot);

// Board Init WITH memory initialization option
    STISTATUS BoardInit (UINT slot, BOOL initFirmware);

// Board Init WITHOUT memory initialization
    STISTATUS BoardInit (UINT slot);

    BOOL      IsBusy     (UINT slot, UINT pin);

    BOOL SyncShadow	(UINT slot);
    BOOL IsThis (UINT slot);
    StiDigHsbBoard* GetBoard (UINT slot);
    const char* GetTraceModule (void) {return "DIGHSB Driver API";}
    const char* GetTraceId     (void) {return "DIGHSB Driver";}
    STISTATUS FPGARev (UINT slot, UINT FPGA, char* name, int* rev);
    STISTATUS CloseRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits);
    STISTATUS OpenRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits);
    STISTATUS DumpAllRelaysInfo(UINT slot, UINT pin);
    STISTATUS DumpCal(UINT slot, const char *fileName, BOOL nominal);
    STISTATUS CpuTrigger(UINT slot, UINT pin);

protected:
};
 

///////////




#endif
