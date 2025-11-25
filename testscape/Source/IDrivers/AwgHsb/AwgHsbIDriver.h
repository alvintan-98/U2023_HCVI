/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
#ifndef AwgHsbIDriver_H
#define AwgHsbIDriver_H

#include "AwgHsbBoard.h"
#include "AwgHsbRegisterMap.h"
#include "GIDrivers.h"
//-----------------------------------------------------------------------------
// AwgHsb primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

const ULONG BLOCK_SIZE      = 64*1024*1024/sizeof(double); //64MB
const ULONG MAX_BLOCKS      = 64; //64 * 64MB = 4GB
class AwgHsbArray
{
    public:
        AwgHsbArray();
        ~AwgHsbArray();
        int MemAlloc(ULONG size);
        double &operator[](ULONG index)
        {
            ULONG block = index/BLOCK_SIZE;
            ULONG idx   = index%BLOCK_SIZE;
            return blockPtr[block][idx];
        }
    private:
        ULONG size;
        ULONG memBlocks;
        double *blockPtr[MAX_BLOCKS];
};

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbBoardInit (UINT slot, BOOL initHardware, BOOL initMemory);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbLoadWaveformFloat (UINT slot, UINT pin, ULONG address, ULONG numPoints, BOOL complex, float *waveChan1, float *waveChan2, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbLoadWaveformDouble (UINT slot, UINT pin, ULONG address, ULONG numPoints, BOOL complex, double *waveChan1, double *waveChan2, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbLoadWaveformBinary(UINT slot, UINT pin, ULONG address, ULONG numPoints, BOOL complex, USHORT *wave1, USHORT *wave2, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbLoadWaveNameFloat(UINT slot, UINT pin, const char *waveName, ULONG numPoints, BOOL complex, float *waveData1, float *waveData2, double sampleRate, BOOL scaling, int extended = -1, int hold = -1);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbLoadWaveNameDouble(UINT slot, UINT pin, const char *waveName, ULONG numPoints, BOOL complex, double *waveData1, double *waveData2, double sampleRate, BOOL scaling, int extended = -1, int hold = -1);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbLoadWaveNameBinary (UINT slot, UINT pin, const char *waveName, ULONG numPoints, BOOL complex, USHORT *binaryData);

/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
//
//	added for Unison work
//
/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
//
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbGetWaveformScaled(UINT slot, UINT pin, const char *waveName, ULONG numPoints, BOOL bcomplex, double *waveData, double sampleRate, 
																void **ptrWave, ULONG &dataSize, UINT &IntpRatioSW, UINT &IntpRatioHW, double &dacClkRate, double &scaleFactor, bool scale, int extended = -1, int hold = -1 );
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbLoadScaledWaveform(UINT slot, UINT pin, const char *waveName, BOOL bcomplex, 
																double *waveData, ULONG dataSize, UINT IntpRatioSW, UINT IntpRatioHW, double dacClkRate, double scaleFactor );
//
/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbUnloadWaveName(UINT slot, UINT pin, const char *waveName);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbUnloadAllWaveNames (UINT slot, UINT pin);
	
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbUnloadSequence(UINT slot, UINT pin, const char *waveName);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbUnloadAllSequences(UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbLoadMarker (UINT slot, UINT pin, const char* waveName, ULONG markerOffset, BOOL singleShot);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbConnectMarker (UINT slot, UINT pin, SYNCBUS_LINE line);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbDisconnectMarker (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbClearMarker (UINT slot, UINT pin, const char *waveName);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbClearAllMarkers (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbConnect (UINT slot, UINT pin, AWGHSB_CONN_TYPE connection, double range, AWGHSB_FILTER filter , BOOL external_offset, BOOL user_coax, BOOL sys_coax, BOOL cal_coax);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbConnectSyncTrigger(UINT slot, UINT pin, AWGHSB_SYNC_CONNECT syncCon, SYNCBUS_LINE syncLine);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbDisconnectSyncTrigger(UINT slot, UINT pin, AWGHSB_SYNC_CONNECT syncCon);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbConnectCoaxToCalBus(UINT slot, UINT pin,  AWGHSB_CONN_TYPE conn);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetRange (UINT slot, UINT pin, double range, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetRangeParallel(RangeInfoPtrList &ranges, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetFilter (UINT slot, UINT pin, AWGHSB_FILTER filter, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetGain (UINT slot, UINT pin, UINT gainCode);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetOffsetReference (UINT slot, UINT pin, AWGHSB_OFFSET_TYPE offset, float dacValue = 0.0);
	
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetDcOutput (UINT slot, UINT pin, float voltage);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbDisconnect (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetClock (UINT slot, AWGHSB_CLKSEL clockSelect, double frequency);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetSampleRate (UINT slot, AWGHSB_CLKSEL clockSelect, double frequency, BOOL complex);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetUpconverterQ (UINT slot, UINT pin, BOOL invert);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetLoFrequency(UINT slot, UINT pin, double lo_freq, double dac_rate);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbGenerateSineWave (UINT slot, UINT pin, double freq, double phase );

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbEnableDUC (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbDisableDUC (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetLoTuningWord(UINT slot, UINT pin, unsigned64 tuningWord);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetInterpolationRatio(UINT slot, UINT pin, UINT k);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetPatternGain (UINT slot, UINT pin, float gain);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetPatternGainBinary (UINT slot, UINT pin, USHORT gain);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetDividerVal(UINT slot, UINT pin, UINT k);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbEnablePointClockDivider(UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbDisablePointClockDivider(UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbEnableExtendedMode(UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbDisableExtendedMode(UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSelectClock (UINT slot, AWGHSB_CLKSEL clockSelect);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbPrepareSineWaveform (UINT slot, UINT pin, const char *waveName, double amplitude, double freq, double phase, bool triggered, bool singleStep);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbPrepareSineWaveform2 (UINT slot, UINT pin, 
								const char *waveName1, double amplitude1, double freq1, double phase1, 
								const char *waveName2, double amplitude2, double freq2, double phase2, bool triggered, bool singleStep);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbPrepareWaveform (UINT slot, UINT pin, const char *waveName, ULONG offset, ULONG numPoints, USHORT loopCount, BOOL triggered, BOOL singleStep);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbPrepareWaveform2 (UINT slot, UINT pin, const char *waveName, const char *waveName2, ULONG offset, ULONG numPoints, USHORT loopCount, BOOL triggered, BOOL singleStep);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbPrepareSequence (UINT slot, UINT pin, const char *waveName, ULONG offset, BOOL triggered, BOOL dual);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbStartWaveform (UINT slot, UINT pin, BOOL triggered, BOOL singleStep);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbStartSequence(UINT slot, UINT pin, BOOL dual, BOOL triggered);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbStartByName (UINT slot, UINT pin, const char *waveName, ULONG numPoints, ULONG offset, USHORT loopCount, BOOL triggered, BOOL singlestep);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbStartByAddress(UINT slot, UINT pin, ULONG startAddress,ULONG numPoints,USHORT loopCount, BOOL triggered, BOOL singlestep, UINT markerAddress,BOOL singleShot,BOOL markerEnabled);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetStartOffset(UINT slot, UINT pin, UINT offset);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetStaticDcOnStop (UINT slot, UINT pin, float val);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbWait (UINT slot, UINT pin, float timeOut);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbStop (UINT slot, UINT pin, BOOL triggered, BOOL holdLastVal);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSyncBusMasterEnable (UINT slot, UINT pin, SYNCBUS_LINE line, AWGHSB_SBUS_MSTR mode);
	
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSyncBusMasterDisable (UINT slot, UINT pin, SYNCBUS_LINE line);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbEnableMarker (UINT slot, UINT pin, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbDisableMarker (UINT slot, UINT pin, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetTrigger(UINT slot, UINT pin, BOOL triggered, BOOL singlestep, BOOL syncArmed);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetupSource (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT loopCount, UINT markerAddress,BOOL singleShot,BOOL markerEnabled);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbDefineSequence(UINT slot, UINT pin, const char* name);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbEndDefineSequence(UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbCreateSequenceWavelet(UINT slot, UINT pin, AWGHSB_WAVEFORM_TYPE wavelet);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbStartSequencer(UINT slot, UINT pin, const char *sequence, ULONG offset, BOOL triggered, BOOL dual);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetupDmaOperation(UINT slot, UINT pin, AWGHSB_WAVEFORM_TYPE wave);
C_DRIVER_API STISTATUS AwgHsbCreateSequenceWaveName(UINT slot, UINT pin, const char* name, BOOL addressReset,
                                        USHORT repeat, ULONG stopOffset, BOOL enabledMarker,BOOL singleShot,
                                        USHORT loopCount, const char* loopBackWavelet,
                                        BOOL endTriggered, BOOL immediate, BOOL seqJump, USHORT setFlags,
                                        USHORT rstFlags, const char *asPattern);
C_DRIVER_API STISTATUS AwgHsbInitSequencer(UINT slot, UINT pin);
C_DRIVER_API STISTATUS AwgHsbSetSequencerJumpAddress(UINT slot, UINT pin, const char *wavelet);
C_DRIVER_API STISTATUS AwgHsbSetSequencerFlags(UINT slot, UINT pin, USHORT flags);
C_DRIVER_API STISTATUS AwgHsbSetSequencerFlag(UINT slot, UINT pin, USHORT flag, BOOL val);
C_DRIVER_API STISTATUS AwgHsbReadSequencerFlag(UINT slot, UINT pin, USHORT *val);
C_DRIVER_API STISTATUS AwgHsbWaitForFlag(UINT slot, UINT pin, USHORT flag, BOOL val, double timeOut, BOOL *res);
C_DRIVER_API IDRIVERS_API void AwgHsbSyncBusDirectionControl (UINT slot, SYNCBUS_LINE line, UINT direction);
// Calibration data handling and support routines
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetOffsetDac (UINT slot, UINT pin, float volt);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetOffsetDacBits (UINT slot, UINT pin, STEPREG bits);
C_DRIVER_API IDRIVERS_API void      AwgHsbDdsSetFrequency(UINT slot,AWGHSB_DDS dds, double frequency);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetDDS(UINT slot,AWGHSB_DDS dds,unsigned64 tuningWord);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetClkDividers(UINT slot,UINT vcoDivider,UINT clkDivider);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbLoad16BitData (UINT slot,UINT pin, ULONG startAddress,ULONG numPoints,BOOL complex,USHORT *waveArray,UINT inc, BOOL isDiagnostic);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbLoad32BitData (UINT slot,UINT pin, ULONG startAddress,ULONG numPoints,BOOL complex,ULONG *waveArray,UINT inc);
C_DRIVER_API IDRIVERS_API void      AwgHsbRead16BitBlock (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbRead16BitData (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex);
C_DRIVER_API IDRIVERS_API void      AwgHsbRead16BitBlock (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbRead32BitData (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *wavearray, BOOL complex);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSet10MHzClock(UINT slot,AWGHSB_10MHZ_CLK clk);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetOutputConnect(UINT slot, UINT pin, AWGHSB_CONN_TYPE connect, BOOL external_offset, BOOL user_coax, BOOL sys_coax, BOOL cal_coax);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetAttenuation (UINT slot, UINT pin, AWGHSB_ATTENUATOR_TYPE attenuator, AWGHSB_ATTENUATION_TYPE attenuation);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetCompensationDac (UINT slot, UINT pin, AWGHSB_COMPDAC_TYPE dac, float value);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbGetCompensationDac (UINT slot, UINT pin, AWGHSB_COMPDAC_TYPE dac, float &value);



C_DRIVER_API IDRIVERS_API STISTATUS AwgGetCompDacCalFactors (UINT slot, UINT pin, double range, float &compDacValueP, float &compDacValueN);

C_DRIVER_API IDRIVERS_API STISTATUS AwgSetLoopCount(UINT slot, UINT pin, UINT loopCount);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetCompensationDacBits (UINT slot, UINT pin, AWGHSB_COMPDAC_TYPE dac, STEPREG bits);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbSetForceDacBits (UINT slot, UINT pin,  USHORT dacWord);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbDacRegWrite(UINT slot,UINT pin, USHORT data, AWGHSB_DAC_REG reg);
C_DRIVER_API IDRIVERS_API BOOL      AwgHsbSyncShadow(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbDumpAllRelaysInfo(UINT slot,UINT chan);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbDumpAllSequences(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbCloseRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsbOpenRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits);
C_DRIVER_API IDRIVERS_API BOOL      AwgHsbIsSwgHsb(UINT slot);
C_DRIVER_API              STISTATUS AwgHsbGotoStoredState (UINT slots, UINT channels, const AwgHsbChannelState& storedState);
C_DRIVER_API              STISTATUS AwgHsbTestAndUpdateState (UINT slots, UINT channels, AwgHsbChannelState& storedState);
C_DRIVER_API IDRIVERS_API int       AwgHsbGetVerNum (UINT slot);
#ifdef __cplusplus
extern StiAwgHsbBoard* AwgHsbGetTestHeadBoard (UINT slot);
extern StiAwgHsbShadow* AwgHsbGetShadow(UINT slot);
extern AwgHsbHardwareStatus* AwgHsbGetHs (UINT slot);
void AwgHsbGdtStart (UINT slot, UINT pin, const AwgHsbChannelState& editState);
BOOL      AwgHsbUseOldDacCodes(UINT slot);
void      AwgHsbLoadSwitchCount(UINT slot);
void      AwgHsbReloadSwitchCount();
void      AwgHsbWriteSwitchCount();
std::vector<unsigned> AwgHsbGetSwitchCount (UINT slot);
#endif
#endif
