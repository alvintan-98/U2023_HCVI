/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// AwgHsb api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef AwgHsb_H
#define AwgHsb_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "AwgHsbBoard.h"
#include "GOemTester.h"
#include "Source/IDrivers/Inventory/InventoryEntry.h"

class IDRIVERS_API StiAwgHsb : public StiIDriver
{
    public:
#ifndef NO_STRAIGHT_IAPI

	//Load waveform(s) at address, 
	// overwrites named waveforms, supports AWGHSB_CHAN_DUAL
	STISTATUS LoadWaveform	        (UINT slot, UINT pin, ULONG address, ULONG numPoints, BOOL complex,float *waveChan1=NULL, float *waveChan2=NULL);

	//Load waveform by name reference, 
	// performs automatic address allocation.
        STISTATUS LoadWaveName		(UINT slot, UINT pin, const char *waveName, ULONG numPoints, BOOL complex, double *waveData1=NULL, double *waveData2=NULL, double sampleRate = 0.0, BOOL scaling = FALSE, int extended = -1, int hold = -1);

/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
//
//	added for Unison work
//
/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
//
    STISTATUS GetWaveformScaled	( UINT slot, UINT pin, const char *waveName, ULONG numPoints, BOOL bcomplex, double *waveData, double sampleRate, 
																void **ptrWave, ULONG &dataSize, UINT &IntpRatioSW, UINT &IntpRatioHW, double &dacClkRate, double &scaleFactor, bool scale, int extended = -1, int hold = -1);
	STISTATUS LoadScaledWaveform( UINT slot, UINT pin, const char *waveName, BOOL bcomplex, 
																double *waveData, ULONG dataSize, UINT IntpRatioSW, UINT IntpRatioHW, double dacClkRate, double scaleFactor );
//
/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////

	STISTATUS UnloadWaveName		(UINT slot, UINT pin, const char *waveName);//Unload waveform by name reference
	STISTATUS UnloadAllWaveNames	(UINT slot, UINT pin);//Unload all waveform references from driver memory
	STISTATUS UnloadAllSequences    (UINT slot, UINT pin);//Unload all sequence references from driver memory

	//Load marker array by name reference
	//Waveform name reference MUST already exist,
	//Marker Array MUST be same length as Waveform referenced by Name
	STISTATUS LoadMarker		(UINT slot, UINT pin, const char *waveName, ULONG markerOffset, BOOL singleShot=0);

	STISTATUS ClearMarker	        (UINT slot, UINT pin, const char *waveName);
        STISTATUS ConnectMarker		(UINT slot, UINT pin, SYNCBUS_LINE line);

        STISTATUS DisconnectMarker	(UINT slot, UINT pin);

	// Form entire analog output connection, 
	// including range, filter and offset reference path	
	STISTATUS Connect		(UINT slot, UINT pin, AWGHSB_CONN_TYPE connection, double range, AWGHSB_FILTER filter, BOOL external_offset = FALSE,BOOL user_coax=FALSE,BOOL sys_coax=FALSE,BOOL cal_coax=FALSE);
        
        STISTATUS ConnectSyncTrigger    (UINT slot, UINT pin, AWGHSB_SYNC_CONNECT syncCon, SYNCBUS_LINE syncLine);
        STISTATUS DisconnectSyncTrigger (UINT slot, UINT pin, AWGHSB_SYNC_CONNECT syncCon);
	//Set range path for current connection 
	// overloaded to accept AWGHSB_RANGE or autorange on input double = {0.0V .. 1.0V}
	//STISTATUS SetRange		(UINT slot, UINT pin, AWGHSB_RANGE range);
	STISTATUS SetRange		(UINT slot, UINT pin, double range);
	STISTATUS SetRangeParallel(RangeInfoPtrList &ranges);

	//Set filter path for current connection
	// overloaded to accept AWGHSB_FILTER or autorange on input double {input > 22.0E+6 == NONE}
	STISTATUS SetFilter		(UINT slot, UINT pin, AWGHSB_FILTER filter);
	//Set gain factor applied to waveform DAC output
	// valid range of values is {0.0 .. 1.0}
	// 1.0 is default for all connections.
	STISTATUS SetGain		(UINT slot, UINT pin, UINT gainCode);

	//Set offset reference path for current connection, 
	// obviates DC offset for non-LOCAL generated values.
	STISTATUS SetOffsetReference	(UINT slot, UINT pin, AWGHSB_OFFSET_TYPE offset, float dacValue);


        //Sets DC voltage at output, halts waveform memory sampling.
        STISTATUS SetDcOutput           (UINT slot, UINT pin, float voltage);
        STISTATUS SetStaticDcOnStop     (UINT slot, UINT pin, float voltage);
        //Disconnect analog path.
	STISTATUS Disconnect	        (UINT slot, UINT pin);

	// Set ADC sampling clock source and frequency
	STISTATUS SetClock		(UINT slot, AWGHSB_CLKSEL clockSelect, double frequency);

        // Set effective sample rate, this includes divider setting
	STISTATUS SetSampleRate		(UINT slot, AWGHSB_CLKSEL clockSelect, double frequency, BOOL complex = FALSE);
	STISTATUS SetUpconverterQ       (UINT slot, UINT pin, BOOL invert);
        STISTATUS SetInterpolationRatio (UINT slot, UINT pin, UINT k);
        STISTATUS SetPatternGain        (UINT slot, UINT pin, float gain);

        STISTATUS SetLoFrequency        (UINT slot, UINT pin,  double lo_freq, double dac_rate);
        STISTATUS SetLoTuningWord       (UINT slot, UINT pin,  unsigned64 tuningWord);
        STISTATUS EnableDUC             (UINT slot, UINT pin);
        STISTATUS DisableDUC            (UINT slot, UINT pin);

        // Set ADC sampling clock source and frequency
	STISTATUS EnablePointClockDivider(UINT slot, UINT pin); 
 
        STISTATUS DisablePointClockDivider(UINT slot, UINT pin); 

        STISTATUS EnableExtendedMode(UINT slot, UINT pin); 
 
        STISTATUS DisableExtendedMode(UINT slot, UINT pin); 
	// Select ADC sampling clock source using shadowed frequency value from SetClock()
	STISTATUS SelectClock	(UINT slot, AWGHSB_CLKSEL clockSelect);

	STISTATUS Start		(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT loopCount=0, BOOL triggered=FALSE, BOOL singlestep=FALSE, UINT markerAddress = 0,BOOL singleShot=FALSE,BOOL markerEnabled=FALSE);//Start waveform memory sampling, reference waveform by address

	STISTATUS SetLoopCount(UINT slot, UINT pin, UINT loopcount);

	// Prepare for internally generated sine waveform
	STISTATUS Prepare (UINT slot, UINT pin, 
			   const char *waveName1, double amplitude1, double frequency1, double phase1,
			   const char *waveName2, double amplitude2, double frequency2, double phase2, bool triggered, bool singlestep);

	// Prepare and Start for selected waveform
	STISTATUS Prepare (UINT slot, UINT pin, const char *waveName, const char *waveName2, ULONG offset, ULONG numPoints, USHORT loopCount, BOOL triggered, BOOL singlestep); 
	STISTATUS Start		(UINT slot, UINT pin, BOOL triggered, BOOL singleStep);  

	// Prepare and Start for selected sequence
	STISTATUS Prepare (UINT slot, UINT pin, const char *sequenceName, ULONG offset, BOOL triggered, BOOL dual);
	STISTATUS StartSequence		(UINT slot, UINT pin, BOOL dual, BOOL triggered);                        


	//Wait for waveform playback to complete
	STISTATUS Wait			(UINT slot, UINT pin, float timeOut);

	//Halt memory playback of a waveform for this pin
	STISTATUS Stop			(UINT slot, UINT pin, BOOL triggered = FALSE, BOOL holdLastVal = FALSE);


	STISTATUS SyncBusDrive (UINT slot, unsigned short line); 
	STISTATUS SyncBusDisconnectDrive (UINT slot, unsigned short line);
	STISTATUS SyncBusDisconnectReceive (UINT slot, unsigned short line);
	STISTATUS SyncBusReceive (UINT slot, unsigned short line);

	//Enable marker output for channel(s)
	STISTATUS EnableMarker	(UINT slot, UINT pin);

	//Disable marker output for channel(s)
	STISTATUS DisableMarker	(UINT slot, UINT pin);

        BOOL SyncShadow	(UINT slot);
        
		STISTATUS Load16BitData  (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, BOOL complex, USHORT *waveArray, UINT inc, BOOL isDiagnostic = FALSE);
        STISTATUS Load32BitData  (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, BOOL complex, ULONG *waveArray, UINT inc);
        void Read16BitData  (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex);
        void Read32BitData  (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *wavearray, BOOL complex);

        // sequencer
        STISTATUS SetSequencerJumpAddress(UINT slot, UINT pin, const char *wavelet);
        STISTATUS SetSequencerFlag(UINT slot, UINT pin, USHORT flag, BOOL val);
        STISTATUS ReadSequencerFlag(UINT slot, UINT pin, USHORT *val);

        STISTATUS DefineSequence(UINT slot, UINT pin, const char* name);
        STISTATUS CreateSequenceWaveName(UINT slot, UINT pin, const char* name, BOOL addressReset,
                                                USHORT repeat, ULONG stopOffset, BOOL enabledMarker,BOOL singleShot,
                                                USHORT loopCount, const char* loopBackWavelet,
                                                BOOL endTriggered, BOOL immediate, BOOL seqJump, USHORT setFlags,
                                                USHORT rstFlags, const char *asPattern);
        STISTATUS EndDefineSequence(UINT slot, UINT pin);
        STISTATUS WaitForFlag(UINT slot, UINT pin, USHORT flag, BOOL val, double timeOut, BOOL *res);
#endif
	//Initialize AWGHSB board at slot
	STISTATUS BoardInit	(UINT slot);
	STISTATUS BoardInit (UINT slot, BOOL initFirmware, BOOL initMemory);

        static BOOL      IsAwgHsb (UINT slot);

    StiAwgHsb() {};
    ~StiAwgHsb() {};
    // Required overrides.

    BOOL IsThis (UINT slot);
    StiAwgHsbBoard* GetBoard (UINT slot);
    const char* GetTraceModule (void) {return "AwgHsb Driver API";}
    const char* GetTraceId     (void) {return "AwgHsb Driver";}
    STISTATUS FPGARev (UINT slot, UINT FPGA, char* name, int* rev);
    STISTATUS CloseRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits);
    STISTATUS OpenRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits);
    STISTATUS DumpAllRelaysInfo(UINT slot, UINT pin);
    STISTATUS DumpAllSequences(UINT slot, UINT pin);
    void LoadSwitchCount();
    void WriteSwitchCount();
#ifdef UNUSED_CADENCE
    // This is used to test C-APIs that are not called by cadence
    STISTATUS CadenceDebug(UINT slot, UINT pin, UINT debug);
#endif // UNUSED_CADENCE
private:
};
 
 
#endif
