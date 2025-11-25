/*
 * Copyright (c) 2000-2002 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// AwgHsb api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (const char *).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#include "AwgHsb.h"
#include "AwgHsbIDriver.h"


//
// macros and constants
//



// API functions
// ========================================================================= 
// 
STISTATUS StiAwgHsb::LoadWaveName (UINT   slot, UINT   pin, const char *waveName, ULONG numPoints, BOOL complex, double *waveData1, double *waveData2, double sampleRate, BOOL scaling, int extended, int hold)
{
	return AwgHsbLoadWaveNameDouble(slot, pin, waveName, numPoints, complex, waveData1, waveData2, sampleRate, scaling, extended, hold);
}

/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
//
//	added for Unison work
//
/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
//
STISTATUS StiAwgHsb::GetWaveformScaled (UINT   slot, UINT   pin, const char *waveName, ULONG numPoints, BOOL bcomplex, double *waveData, double sampleRate, 
																void **ptrWave, ULONG &dataSize, UINT &IntpRatioSW, UINT &IntpRatioHW, double &dacClkRate, double &scaleFactor, bool scale, int extended, int hold)
{
	return AwgHsbGetWaveformScaled( slot, pin, waveName, numPoints, bcomplex, waveData, sampleRate, ptrWave, dataSize, IntpRatioSW, IntpRatioHW, dacClkRate, scaleFactor, scale, extended, hold );
}
STISTATUS StiAwgHsb::LoadScaledWaveform( UINT slot, UINT pin, const char *waveName, BOOL bcomplex, double *waveData, ULONG dataSize, UINT IntpRatioSW, UINT IntpRatioHW, double dacClkRate, double scaleFactor )
{
	return AwgHsbLoadScaledWaveform( slot, pin, waveName, bcomplex, waveData, dataSize, IntpRatioSW, IntpRatioHW, dacClkRate, scaleFactor );
}
//
/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////

STISTATUS StiAwgHsb::UnloadWaveName (UINT slot, UINT pin, const char *waveName)
{
	return  AwgHsbUnloadWaveName(slot,pin,waveName);
}


// Required base class overrides.
STISTATUS StiAwgHsb::BoardInit (UINT slot)
{
    STISTATUS status = AwgHsbBoardInit(slot,TRUE,FALSE);
    return status;
}

BOOL StiAwgHsb::IsAwgHsb (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (AwgHsbGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}

BOOL StiAwgHsb::IsThis (UINT slot)
{
    return IsAwgHsb(slot);
}

StiAwgHsbBoard* StiAwgHsb::GetBoard (UINT slot)
{
    return AwgHsbGetTestHeadBoard (slot);
}



STISTATUS StiAwgHsb::BoardInit (UINT slot, BOOL initFirmware, BOOL initMemory)
{
	return AwgHsbBoardInit(slot,initFirmware,initMemory);
}


STISTATUS StiAwgHsb::LoadWaveform (UINT slot, UINT pin, ULONG address, ULONG numPoints, BOOL complex, float *waveChan1, float *waveChan2)
{
	return AwgHsbLoadWaveformFloat(slot,pin,address,numPoints,complex, waveChan1,waveChan2,FALSE);
}

STISTATUS StiAwgHsb::UnloadAllWaveNames (UINT slot, UINT pin)
{
	return AwgHsbUnloadAllWaveNames(slot,pin);
}

STISTATUS StiAwgHsb::UnloadAllSequences (UINT slot, UINT pin)
{
	return AwgHsbUnloadAllSequences(slot,pin);
}

STISTATUS StiAwgHsb::LoadMarker (UINT slot, UINT pin, const char *waveName, ULONG markerOffset, BOOL singleShot)
{
	return AwgHsbLoadMarker(slot,pin,waveName,markerOffset,singleShot);
}

STISTATUS StiAwgHsb::ClearMarker	(UINT slot, UINT pin, const char *waveName)
{
	return AwgHsbClearMarker(slot,pin,waveName);
}

STISTATUS StiAwgHsb::ConnectMarker (UINT slot, UINT pin, SYNCBUS_LINE line)
{
	return AwgHsbConnectMarker(slot,pin,line);
}
STISTATUS StiAwgHsb::DisconnectMarker (UINT slot, UINT pin)
{
	return AwgHsbDisconnectMarker(slot,pin);
}

STISTATUS StiAwgHsb::Connect (UINT slot, UINT pin, AWGHSB_CONN_TYPE connection, double range, AWGHSB_FILTER filter, BOOL external_offset,BOOL user_coax,BOOL sys_coax,BOOL cal_coax)
{
	return AwgHsbConnect(slot,pin,connection,range,filter, external_offset, user_coax, sys_coax, cal_coax);
}
// ConnectSyncTrigger() 
STISTATUS StiAwgHsb::ConnectSyncTrigger(UINT slot, UINT pin, AWGHSB_SYNC_CONNECT syncCon, SYNCBUS_LINE syncLine)
{
    return AwgHsbConnectSyncTrigger(slot,pin,syncCon,syncLine);
}
// ConnectSyncTrigger() 
STISTATUS StiAwgHsb::DisconnectSyncTrigger(UINT slot, UINT pin, AWGHSB_SYNC_CONNECT syncCon)
{
    return AwgHsbDisconnectSyncTrigger(slot,pin,syncCon);
}

STISTATUS StiAwgHsb::SetRange (UINT slot, UINT pin, double range)
{
	return AwgHsbSetRange(slot,pin,range,FALSE);
}
STISTATUS StiAwgHsb::SetRangeParallel(RangeInfoPtrList &ranges)
{
	return AwgHsbSetRangeParallel(ranges, FALSE);
}

STISTATUS StiAwgHsb::SetFilter (UINT slot, UINT pin, AWGHSB_FILTER filter)
{
	return AwgHsbSetFilter(slot,pin,filter,FALSE);
}
STISTATUS StiAwgHsb::SetOffsetReference (UINT slot, UINT pin, AWGHSB_OFFSET_TYPE offset, float dacValue)
{
	return AwgHsbSetOffsetReference(slot,pin,offset,dacValue);
}




STISTATUS StiAwgHsb::SetDcOutput (UINT slot, UINT pin, float voltage)
{
    return AwgHsbSetDcOutput(slot,pin,voltage);
}
STISTATUS StiAwgHsb::SetStaticDcOnStop(UINT slot, UINT pin, float voltage)
{
    return AwgHsbSetStaticDcOnStop(slot,pin,voltage);
}


STISTATUS StiAwgHsb::Disconnect (UINT slot, UINT pin)
{
	return AwgHsbDisconnect(slot,pin);
}


STISTATUS StiAwgHsb::SetClock (UINT slot, AWGHSB_CLKSEL clockSelect, double frequency)
{
	return AwgHsbSetClock(slot,clockSelect,frequency);
}

STISTATUS StiAwgHsb::SetSampleRate (UINT slot, AWGHSB_CLKSEL clockSelect, double frequency, BOOL complex)
{
	return AwgHsbSetSampleRate(slot,clockSelect,frequency,complex);
}
STISTATUS StiAwgHsb::SetLoFrequency (UINT slot, UINT pin, double lo_freq, double dac_rate)
{
	return AwgHsbSetLoFrequency(slot,pin, lo_freq, dac_rate);
}
STISTATUS StiAwgHsb::SetUpconverterQ (UINT slot, UINT pin, BOOL invert)
{
	return AwgHsbSetUpconverterQ(slot,pin, invert);
}
STISTATUS StiAwgHsb::SetLoTuningWord (UINT slot, UINT pin, unsigned64 tuningWord)
{
	return AwgHsbSetLoTuningWord(slot,pin,tuningWord);
}
STISTATUS StiAwgHsb::EnableDUC (UINT slot, UINT pin)
{
        return AwgHsbEnableDUC (slot, pin);
}
STISTATUS StiAwgHsb::DisableDUC (UINT slot, UINT pin)
{
        return AwgHsbDisableDUC (slot, pin);
}
STISTATUS StiAwgHsb::SetInterpolationRatio(UINT slot, UINT pin, UINT k)
{
        return AwgHsbSetInterpolationRatio(slot, pin, k);
}
STISTATUS StiAwgHsb::SetPatternGain(UINT slot, UINT pin, float gain)
{
        return AwgHsbSetPatternGain(slot, pin, gain);
}
STISTATUS StiAwgHsb::EnablePointClockDivider(UINT slot, UINT pin)
{
        return AwgHsbEnablePointClockDivider(slot, pin);
}
STISTATUS StiAwgHsb::DisablePointClockDivider(UINT slot, UINT pin)
{
        return AwgHsbDisablePointClockDivider(slot, pin);
}
STISTATUS StiAwgHsb::EnableExtendedMode(UINT slot, UINT pin)
{
        return AwgHsbEnableExtendedMode(slot, pin);
}
STISTATUS StiAwgHsb::DisableExtendedMode(UINT slot, UINT pin)
{
        return AwgHsbDisableExtendedMode(slot, pin);
}

STISTATUS StiAwgHsb::SelectClock (UINT slot, AWGHSB_CLKSEL clockSelect)
{
	return AwgHsbSelectClock(slot,clockSelect);
}


STISTATUS StiAwgHsb::Prepare (UINT slot, UINT pin, const char *waveName, const char *waveName2, ULONG offset, ULONG numPoints, USHORT loopCount, BOOL triggered, BOOL singlestep)
{
	// sets up hardware for specified waveform playback (UNISON)
        return AwgHsbPrepareWaveform2(slot,pin,waveName,waveName2,numPoints,offset,loopCount,triggered,singlestep);
}


STISTATUS StiAwgHsb::Prepare (UINT slot, UINT pin, 
			      const char *waveName1, double amplitude1, double frequency1, double phase1,
			      const char *waveName2, double amplitude2, double frequency2, double phase2, bool triggered, bool singlestep)
{
	// sets up hardware for specified internally generated waveform playback (UNISON)
        return AwgHsbPrepareSineWaveform2(slot, pin, 
					  waveName1, amplitude1, frequency1, phase1,
					  waveName2, amplitude2, frequency2, phase2, triggered, singlestep);
}


STISTATUS StiAwgHsb::Prepare (UINT slot, UINT pin, const char *sequenceName, ULONG offset, BOOL triggered, BOOL dual)
{
	// sets up hardware for specified sequence playback (UNISON)
	return AwgHsbPrepareSequence(slot,pin,sequenceName,offset,triggered,dual);
}




STISTATUS StiAwgHsb::Start (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT loopCount, BOOL triggered, BOOL singlestep,UINT markerAddress,BOOL singleShot,BOOL markerEnabled)
{
	return AwgHsbStartByAddress(slot,pin,startAddress,numPoints,loopCount,triggered,singlestep,markerAddress,singleShot,markerEnabled);
}

STISTATUS StiAwgHsb::SetLoopCount(UINT slot, UINT pin, UINT loopcount)
{
    return AwgSetLoopCount(slot, pin, loopcount);
}


STISTATUS StiAwgHsb::Start (UINT slot, UINT pin, BOOL triggered, BOOL singleStep)
{
        // used for waveform start (UNISON)
        return AwgHsbStartWaveform(slot, pin, triggered, singleStep);
}

STISTATUS StiAwgHsb::StartSequence (UINT slot, UINT pin, BOOL dual, BOOL triggered)
{
        // used for waveform start (UNISON)
        return AwgHsbStartSequence(slot, pin, dual, triggered);
}


STISTATUS StiAwgHsb::Wait (UINT slot, UINT pin, float timeOut)
{
	return AwgHsbWait(slot,pin,timeOut);
}

STISTATUS StiAwgHsb::Stop (UINT slot, UINT pin, BOOL triggered, BOOL holdLastVal)
{
	return AwgHsbStop(slot,pin,triggered,holdLastVal);
}

STISTATUS StiAwgHsb::SyncBusDrive (UINT slot, unsigned short line)
{
	SyncBusDisconnectAllDrivers (slot, line);
	AwgHsbSyncBusDirectionControl(slot, (SYNCBUS_LINE)line, AWGHSB_SYNC_DRIVE);
	return STISTATUS_OK;	
}
STISTATUS StiAwgHsb::SyncBusDisconnectDrive (UINT slot, unsigned short line)
{
	AwgHsbSyncBusDirectionControl(slot, (SYNCBUS_LINE)line, AWGHSB_SYNC_RECEIVE);
	return STISTATUS_OK;	
}

STISTATUS StiAwgHsb::SyncBusDisconnectReceive (UINT slot, unsigned short line)
{
	//We can't disconnect the receiver without enabling the driver so we'll do nothing
	return STISTATUS_OK;
}

STISTATUS StiAwgHsb::SyncBusReceive (UINT slot, unsigned short line)
{
	AwgHsbSyncBusDirectionControl(slot, (SYNCBUS_LINE)line, AWGHSB_SYNC_RECEIVE);
	return STISTATUS_OK;	
}

STISTATUS StiAwgHsb::EnableMarker (UINT slot, UINT pin)
{
	return AwgHsbEnableMarker(slot,pin,FALSE);
}

STISTATUS StiAwgHsb::DisableMarker (UINT slot, UINT pin)
{
	return AwgHsbDisableMarker(slot,pin,FALSE);
}

STISTATUS StiAwgHsb::FPGARev (UINT slot, UINT FPGA, char* name, int* rev)
{
    STISTATUS status = STISTATUS_ERROR;
    *name = '\0';
    *rev = -1;
    STEPREG reg;
    USHORT offset = 0;
    if(FPGA == 0)
        status = StiIDriver::FPGARev(slot, 0, name, rev);
    else if(FPGA == 1 || FPGA == 2)
    {
        status = StiIDriver::FPGARev(slot, 0, name, rev);
        if(status == STISTATUS_OK)
        {        
            if(*rev >= 40)
                offset = AWGHSB_CPLD_NEW_FW_OFFSET; 
            if (FPGA == 1)
            {
                strcpy (name, "CPLD1");
                ReadRegister (slot, AWGHSB_CPLD1_FW_VER + offset, &reg);
            }
            else if (FPGA == 2)
            {
                strcpy (name, "CPLD2");
                ReadRegister (slot, AWGHSB_CPLD2_FW_VER + offset, &reg);
            }
            *rev = reg;
        }
    }
    return status;
}


STISTATUS StiAwgHsb::CloseRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits)
{
    return AwgHsbCloseRelay(slot,pin,rlyControlReg,relayBits);
}

STISTATUS StiAwgHsb::OpenRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits)
{
    return AwgHsbOpenRelay(slot,pin,rlyControlReg,relayBits);
}

STISTATUS StiAwgHsb::DumpAllRelaysInfo(UINT slot, UINT pin)
{
    return AwgHsbDumpAllRelaysInfo(slot,pin);
}
STISTATUS StiAwgHsb::DumpAllSequences(UINT slot, UINT pin)
{
    return AwgHsbDumpAllSequences(slot, pin);
}

BOOL StiAwgHsb::SyncShadow(UINT slot)
{
    return AwgHsbSyncShadow(slot);
}

STISTATUS StiAwgHsb::Load16BitData(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, BOOL complex, USHORT *waveArray, UINT inc, BOOL isDiagnostic)
{
	    return AwgHsbLoad16BitData(slot, pin, startAddress, numPoints, complex, waveArray, inc, isDiagnostic);
}

STISTATUS StiAwgHsb::Load32BitData(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, BOOL complex, ULONG *waveArray, UINT inc)
{
    return AwgHsbLoad32BitData(slot, pin, startAddress, numPoints, complex, waveArray, inc);
}

void StiAwgHsb::Read16BitData(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex)
{
    AwgHsbRead16BitData(slot, pin, startAddress, numPoints, waveArray, complex);
}

void StiAwgHsb::Read32BitData (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *waveArray, BOOL complex)
{
    AwgHsbRead32BitData(slot, pin, startAddress, numPoints, waveArray, complex);
}

#ifdef UNUSED_CADENCE
// This is used to test C-APIs that are not called by cadence
STISTATUS StiAwgHsb::CadenceDebug(UINT slot, UINT pin, UINT debug)
{
    STISTATUS status = STISTATUS_ERROR;
    if(debug == 1)
    {
        status = AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS);
        printf("AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS);\n");
    }
    else if(debug == 2)
    {
        status = AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_USER);
        printf("AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_USER);\n");
    }
    else if(debug == 3)
    {
        status = AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_NONE);
        printf("AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_NONE);\n");
    }
    return status;
}
#endif // UNUSED_CADENCE

STISTATUS StiAwgHsb::SetSequencerJumpAddress(UINT slot, UINT pin, const char *wavelet)
{
    return  AwgHsbSetSequencerJumpAddress(slot, pin, wavelet);
}

STISTATUS StiAwgHsb::SetSequencerFlag(UINT slot, UINT pin, USHORT flag, BOOL val)
{
    return AwgHsbSetSequencerFlag(slot, pin, flag, val);  
}
STISTATUS StiAwgHsb::ReadSequencerFlag(UINT slot, UINT pin, USHORT *val)
{
    return AwgHsbReadSequencerFlag(slot, pin, val);
}

STISTATUS StiAwgHsb::CreateSequenceWaveName(UINT slot, UINT pin, const char* name, BOOL addressReset,
                                            USHORT repeat, ULONG stopOffset, BOOL enabledMarker,BOOL singleShot,
                                            USHORT loopCount, const char* loopBackWavelet,
                                            BOOL endTriggered, BOOL immediate, BOOL seqJump, USHORT setFlags,
                                            USHORT rstFlags, const char *asPattern)
{
    return AwgHsbCreateSequenceWaveName(slot, pin, name, addressReset, repeat, stopOffset, enabledMarker,
                                        singleShot, loopCount, loopBackWavelet, endTriggered, immediate, 
                                        seqJump, setFlags, rstFlags, asPattern);
}
STISTATUS StiAwgHsb::DefineSequence(UINT slot, UINT pin, const char *name)
{
    return AwgHsbDefineSequence(slot, pin, name);
}
STISTATUS StiAwgHsb::EndDefineSequence(UINT slot, UINT pin)
{
    STISTATUS retVal = STISTATUS_OK;

    retVal = AwgHsbEndDefineSequence(slot, pin);

#if 0
    (StiAwgHsb::GetBoard(slot))->DumpAllSequences(pin);
#endif

    return retVal; 
}
STISTATUS StiAwgHsb::WaitForFlag(UINT slot, UINT pin, USHORT flag, BOOL val, double timeOut, BOOL *res)
{
    return AwgHsbWaitForFlag(slot, pin, flag, val, timeOut, res);
}

void StiAwgHsb::LoadSwitchCount()
{
    AwgHsbReloadSwitchCount();
}

void StiAwgHsb::WriteSwitchCount()
{
    AwgHsbWriteSwitchCount();
}
