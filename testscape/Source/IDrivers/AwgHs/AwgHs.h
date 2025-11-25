/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// AwgHs api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef AwgHs_H
#define AwgHs_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "AwgHsBoard.h"
#include "GOemTester.h"

class IDRIVERS_API StiAwgHs : public StiIDriver
{
    public:
    // Example API functions
#ifdef PINMAP_IAPI

	STISTATUS LoadWaveform			(const char* name, ULONG address, ULONG numPoints, float *waveChan1=NULL, float *waveChan2=NULL);
	STISTATUS LoadWaveform			(const char* name, ULONG address, ULONG numPoints, MultiSiteArray<float>& waveChan1, MultiSiteArray<float>& waveChan2);
	STISTATUS LoadWaveformBinary	(const char* name, ULONG address, ULONG numPoints, USHORT *waveBinary1=NULL, USHORT *waveBinary2=NULL);
	STISTATUS LoadWaveformBinary	(const char* name, ULONG address, ULONG numPoints, MultiSiteArray<USHORT>& waveBinary1, MultiSiteArray<USHORT>& waveBinary2);
	STISTATUS LoadWaveName			(const char* name, const char *waveName, ULONG numPoints, float *waveData1=NULL, float *waveData2=NULL);
	STISTATUS LoadWaveName			(const char* name, const char *waveName, ULONG numPoints, MultiSiteArray<float>& waveData1, MultiSiteArray<float>& waveData2);
	STISTATUS LoadWaveNameBinary	(const char* name, const char *waveName, ULONG numPoints, USHORT *binaryData);
	STISTATUS LoadWaveNameBinary	(const char* name, const char *waveName, ULONG numPoints, MultiSiteArray<USHORT>& binaryData);
	STISTATUS UnloadWaveName		(const char* name, const char *waveName);//Unload waveform by name reference
	STISTATUS UnloadAllWaveNames	(const char* name);//Unload all waveform references from driver memory
	STISTATUS AddToList				(const char* name, const char *waveName, USHORT loopCount, AWGHS_TRIGGER trigger, AWGHS_LIST function);
	STISTATUS ResetList				(const char* name);
	STISTATUS LoadMarker			(const char* name, const char *waveName, USHORT *mrkrArray, ULONG numPoints=0);
	STISTATUS LoadMarker			(const char* name, const char *waveName, MultiSiteArray<USHORT>& mrkrArray, ULONG numPoints=0);
	STISTATUS LoadMarker			(const char* name, ULONG address, ULONG numPoints, USHORT *mrkrArray1=NULL, USHORT *mrkrArray2=NULL);
	STISTATUS LoadMarker			(const char* name, ULONG address, ULONG numPoints, MultiSiteArray<USHORT>& mrkrArray1, MultiSiteArray<USHORT>& mrkrArray2);
	STISTATUS SetMarker				(const char* name, const char *waveName);
	STISTATUS SetMarker				(const char* name, ULONG address, ULONG numPoints);
	STISTATUS ClearMarker			(const char* name, const char *waveName);
	STISTATUS ClearMarker			(const char* name, ULONG address, ULONG numPoints);
	STISTATUS Connect				(const char* name, AWGHS_CONN_TYPE connection, AWGHS_RANGE range, AWGHS_FILTER filter);
	STISTATUS Connect				(const char* name, AWGHS_CONN_TYPE connection);//Set analog connection for current range, filter and offset settings
	STISTATUS SetRange				(const char* name, AWGHS_RANGE range);
	STISTATUS SetRange				(const char* name, double range);
	STISTATUS SetFilter				(const char* name, AWGHS_FILTER filter);
	STISTATUS SetFilter				(const char* name, double filter);
	STISTATUS SetGain				(const char* name, float factor);
	STISTATUS SetOffsetReference	(const char* name, AWGHS_OFFSET_REF offset);
	STISTATUS SetOffset				(const char* name, float voltage);
	STISTATUS SetDcOutput			(const char* name, float voltage);
	STISTATUS Disconnect			(const char* name);
	STISTATUS SetClock				(const char* name, AWGHS_CLKSEL clockSelect, double frequency);
	STISTATUS SelectClock			(const char* name, AWGHS_CLKSEL clockSelect);
	STISTATUS StartWaveName			(const char* name, const char *waveName, USHORT loopCount=0, AWGHS_TRIGGER trigger=AWGHS_TRIGGER_CPU);//Start waveform memory sampling, reference waveform by name, play full memory definition
	STISTATUS StartWaveName			(const char* name, const char *waveName, ULONG offset, ULONG numPoints, USHORT loopCount=0, AWGHS_TRIGGER trigger=AWGHS_TRIGGER_CPU);//Start waveform memory sampling, reference waveform by name, partial waveforms available
	STISTATUS Start					(const char* name, ULONG startAddress, ULONG numPoints, USHORT loopCount=0, AWGHS_TRIGGER trigger=AWGHS_TRIGGER_CPU);//Start waveform memory sampling, reference waveform by address
	STISTATUS Trigger				(const char* name, AWGHS_TRIGGER trigger=AWGHS_TRIGGER_CPU, USHORT listLoopCount = 1, BOOL dualTrigger = false);
	STISTATUS Wait					(const char* name, double timeOut);
	STISTATUS Stop					(const char* name);
	STISTATUS SyncBusMasterEnable	(const char* name, SYNCBUS_LINE line, AWGHS_SBUS_MSTR mode);
    STISTATUS SyncBusMasterDisable	(const char* name, SYNCBUS_LINE line);
	STISTATUS EnableMarker			(const char* name);
	STISTATUS DisableMarker			(const char* name);
	STISTATUS CalAdjustWaveform		(const char* name, float *src, float *dest, signed int  size, float gain, AWGHS_RANGE range, AWGHS_FILTER filter);
#endif
#ifndef NO_STRAIGHT_IAPI

	//Load waveform(s) at address, 
	// overwrites named waveforms, supports AWGHS_CHAN_DUAL
	STISTATUS LoadWaveform		(UINT slot, UINT pin, ULONG address, ULONG numPoints, float *waveChan1=NULL, float *waveChan2=NULL);
	STISTATUS LoadWaveformBinary(UINT slot, UINT pin, ULONG address, ULONG numPoints, USHORT *waveBinary1=NULL, USHORT *waveBinary2=NULL);

	//Load waveform by name reference, 
	// performs automatic address allocation.
	STISTATUS LoadWaveName			(UINT slot, UINT pin, const char *waveName, ULONG numPoints, float *waveData1=NULL, float *waveData2=NULL);
	STISTATUS LoadWaveNameBinary	(UINT slot, UINT pin, const char *waveName, ULONG numPoints, USHORT *binaryData);
	STISTATUS UnloadWaveName		(UINT slot, UINT pin, const char *waveName);//Unload waveform by name reference
	STISTATUS UnloadAllWaveNames	(UINT slot, UINT pin);//Unload all waveform references from driver memory

	//Add wavename to sequence list
	STISTATUS AddToList				(UINT slot, UINT pin, const char *waveName, USHORT loopCount, AWGHS_TRIGGER trigger, AWGHS_LIST function);
	STISTATUS ResetList				(UINT slot, UINT pin);

	//Load marker array by name reference
	//Waveform name reference MUST already exist,
	//Marker Array MUST be same length as Waveform referenced by Name
	STISTATUS LoadMarker		(UINT slot, UINT pin, const char *waveName, USHORT *mrkrArray, ULONG numPoints=0);
	//Load marker at address for channel(s)
	STISTATUS LoadMarker		(UINT slot, UINT pin, ULONG address, ULONG numPoints, USHORT *mrkrArray1=NULL, USHORT *mrkrArray2=NULL);

	//Set marker bit high for entire waveform name reference
	STISTATUS SetMarker		(UINT slot, UINT pin, const char *waveName);
	//Set marker bit high for waveform defined by address space and length
	STISTATUS SetMarker		(UINT slot, UINT pin, ULONG address, ULONG numPoints);

	//Set marker bit low for entire waveform name reference
	STISTATUS ClearMarker	(UINT slot, UINT pin, const char *waveName);
	//Set marker bit low for waveform defined by address space and length
	STISTATUS ClearMarker	(UINT slot, UINT pin, ULONG address, ULONG numPoints);

	//Form entire analog output connection, 
	// including range, filter and offset reference path	
	STISTATUS Connect		(UINT slot, UINT pin, AWGHS_CONN_TYPE connection, AWGHS_RANGE range, AWGHS_FILTER filter);
	STISTATUS Connect		(UINT slot, UINT pin, AWGHS_CONN_TYPE connection);//Set analog connection for current range, filter and offset settings

	//Set range path for current connection 
	// overloaded to accept AWGHS_RANGE or autorange on input double = {0.0V .. 1.0V}
	STISTATUS SetRange		(UINT slot, UINT pin, AWGHS_RANGE range);
	STISTATUS SetRange		(UINT slot, UINT pin, double range);

	//Set filter path for current connection
	// overloaded to accept AWGHS_FILTER or autorange on input double {input > 22.0E+6 == NONE}
	STISTATUS SetFilter		(UINT slot, UINT pin, AWGHS_FILTER filter);
	STISTATUS SetFilter		(UINT slot, UINT pin, double filter);
	
	//Set gain factor applied to waveform DAC output
	// valid range of values is {0.0 .. 1.0}
	// 1.0 is default for all connections.
	STISTATUS SetGain		(UINT slot, UINT pin, float factor);

	//Set offset reference path for current connection, 
	// obviates DC offset for non-LOCAL generated values.
	STISTATUS SetOffsetReference	(UINT slot, UINT pin, AWGHS_OFFSET_REF offset);
	
	//Set offset bias for LOCAL offset reference, 
	// selects AWGHS_OFFSET_REF_LOCAL path by default.
	STISTATUS SetOffset		(UINT slot, UINT pin, float voltage);

	//Sets DC voltage at output, halts waveform memory sampling.
	STISTATUS SetDcOutput	(UINT slot, UINT pin, float voltage);

	//Disconnect analog path.
	STISTATUS Disconnect	(UINT slot, UINT pin);

	// Set ADC sampling clock source and frequency
	STISTATUS SetClock		(UINT slot, AWGHS_CLKSEL clockSelect, double frequency);
	// Select ADC sampling clock source using shadowed frequency value from SetClock()
	STISTATUS SelectClock	(UINT slot, AWGHS_CLKSEL clockSelect);


	STISTATUS StartWaveName	(UINT slot, UINT pin, const char *waveName, USHORT loopCount=0, AWGHS_TRIGGER trigger=AWGHS_TRIGGER_CPU);//Start waveform memory sampling, reference waveform by name, play full memory definition
	STISTATUS StartWaveName	(UINT slot, UINT pin, const char *waveName, ULONG offset, ULONG numPoints, USHORT loopCount=0, AWGHS_TRIGGER trigger=AWGHS_TRIGGER_CPU);//Start waveform memory sampling, reference waveform by name, partial waveforms available
	STISTATUS Start			(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT loopCount=0, AWGHS_TRIGGER trigger=AWGHS_TRIGGER_CPU);//Start waveform memory sampling, reference waveform by address

	// Trigger a waveform to be generated
	STISTATUS Trigger		(UINT slot, UINT pin, AWGHS_TRIGGER trigger=AWGHS_TRIGGER_CPU, USHORT listLoopCount = 1, AWGHS_TRIGGER replayTrigger = AWGHS_TRIGGER_LIST, BOOL dualTrigger = false);
	
	//Wait for waveform playback to complete
	STISTATUS Wait			(UINT slot, UINT pin, double timeOut);

	//Halt memory playback of a waveform for this pin
	STISTATUS Stop			(UINT slot, UINT pin);

	// Set AWGHS SyncBus line to be master, to drive the bus for marker bit
	STISTATUS SyncBusMasterEnable  (UINT slot,UINT pin, SYNCBUS_LINE line, AWGHS_SBUS_MSTR mode);
	
	// Disable SyncBus line on AWGHS as master
    STISTATUS SyncBusMasterDisable (UINT slot,UINT pin, SYNCBUS_LINE line);

	STISTATUS SyncBusDrive (UINT slot, unsigned short line); 
	STISTATUS SyncBusDisconnectDrive (UINT slot, unsigned short line);
	STISTATUS SyncBusDisconnectReceive (UINT slot, unsigned short line);
	STISTATUS SyncBusReceive (UINT slot, unsigned short line);

	//Enable marker output for channel(s)
	STISTATUS EnableMarker	(UINT slot, UINT pin);

	//Disable marker output for channel(s)
	STISTATUS DisableMarker	(UINT slot, UINT pin);

	//Adjust waveform data for calibration
	//Works on data 'in-place'.  If *dest is NULL, converted data is placed at *src
	STISTATUS CalAdjustWaveform (UINT slot, UINT pin, float *src, float *dest, signed int  size, float gain, AWGHS_RANGE range, AWGHS_FILTER filter);
	STISTATUS CalAdjustWaveform (UINT slot, UINT pin, float *src, float *dest, signed int  size, float gain, float range, float filter);

#endif
	//Initialize AWGHS board at slot
	STISTATUS BoardInit	(UINT slot);
	STISTATUS BoardInit (UINT slot, BOOL initHardware, BOOL initMemory);

    static BOOL      IsAwgHs (UINT slot);
    StiAwgHs() {};
    ~StiAwgHs() {};
    // Required overrides.

    BOOL IsThis (UINT slot);
    StiAwgHsBoard* GetBoard (UINT slot);
    const char* GetTraceModule (void) {return "AwgHs Driver API";}
    const char* GetTraceId     (void) {return "AwgHs Driver";}
    AwgHsHardwareStatus* GetHs (UINT slot);
	STISTATUS FPGARev (UINT slot, UINT FPGA, char* name, int* rev);
private:
};
 
 
#endif
