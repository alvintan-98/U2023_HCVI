//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Jack Shafirovich
// Module: EVm_RegSend.cpp
// Created: Sep 26, 2004
// Description:
//
// History:
//    09-26-04  jshafiro  Initial version

#include <string>

#include <FXCapture.h>

static CaptureMemory           capture;
static CaptureMemoryMux2       captureby2;
static CaptureMemoryMux4       captureby4;
static CaptureMemoryHistogram  capturehistogram;
static CaptureMemoryDigRF3G    capturedigrf3g;
    
MSD_STATUS EVm_CaptureDefineParallel (const EV_Pgid pgid, const char * wavename, const unsigned int vectors, int muxmode)
{

  // All waveforms are added to the non-mux capture object
  MSD_STATUS status = capture.DefineParallel(wavename,pgid,vectors, (muxmode > 1));
  capture.SetMuxMode(wavename, muxmode);

  if(MSD_OK != status) {
    return status;
  }

  // Now define the waveform in one of the muxmode objects if mux mode was specified
  // Is quad mux mode defined?
  if(4 == muxmode) {
    return captureby4.DefineParallel(wavename,pgid,vectors);
  }

  // Is dual mux mode defined?
  if(2 == muxmode) {
    return captureby2.DefineParallel(wavename,pgid,vectors);
  }

  return status;
}

MSD_STATUS EVm_CaptureDefineSerial (const EV_Pgid pgid, const char * wavename, const unsigned int vectors,
                                    const unsigned short width, const boolean msb, int muxmode )
{
  // All waveforms are added to the non-mux capture object
  MSD_STATUS status = capture.DefineSerial(wavename,pgid,vectors,width,msb, (muxmode > 1));
  capture.SetMuxMode(wavename, muxmode);

  if(MSD_OK != status) {
    return status;
  }

  // Is quad mux mode defined?
  if(4 == muxmode) return captureby4.DefineSerial(wavename,pgid,vectors,width,msb);

  // Is dual mux mode defined?
  if(2 == muxmode) return captureby2.DefineSerial(wavename,pgid,vectors,width,msb);

  return status;
}

MSD_STATUS EVm_CaptureGetWaveform (const char * wavename, unsigned short &mode, 
                                   EV_Pgid &pgid1, unsigned int &vectors,
                                   unsigned short &width, unsigned int &address )
{
    return capture.GetWaveformData(wavename,mode,pgid1,vectors,width,address);
}

MSD_STATUS EVm_CaptureClear (const char * wavename)
{
  MSD_STATUS tmp_status, status;
  int MuxMode;
  status = capture.GetMuxMode(wavename, MuxMode);

  if(MSD_OK != status) return status;

  if(MSD_OK != (tmp_status = capture.Clear(wavename))) {
    status = tmp_status;
  }

  if(2 == MuxMode) {
    if(MSD_OK != (tmp_status = captureby2.Clear(wavename))) {
      status = tmp_status;
    }
  }

  if(4 == MuxMode) {
    if(MSD_OK != (tmp_status = captureby4.Clear(wavename))) {
      status = tmp_status;
    }
  }

    return status;
}

MSD_STATUS EVm_CaptureClearAll ()
{
  MSD_STATUS tmp_status, status = MSD_OK;
  if(MSD_OK != (tmp_status = capture.ClearAll())) {
    status = tmp_status;
  }
 if(MSD_OK != (tmp_status = captureby2.ClearAll())) {
    status = tmp_status;
  }
 if(MSD_OK != (tmp_status = captureby4.ClearAll())) {
    status = tmp_status;
  }
  return status;
}


MSD_STATUS EVm_CaptureReadDirect ( const char * wavename, const unsigned int offset, const unsigned int length, unsigned32* data, unsigned32* data2, const unsigned int dataLength,
                                   unsigned int* firstWordOffset)
{
  int MuxMode;
  MSD_STATUS status = capture.GetMuxMode(wavename, MuxMode);

  if(MSD_OK != status) return status;

  // Is quad mux mode defined?
  if(4 == MuxMode) return captureby4.Read32 (wavename, offset, length, data, dataLength, firstWordOffset, MuxMode);

  // Is dual mux mode defined?
  if(2 == MuxMode) return captureby2.Read32 (wavename, offset, length, data, dataLength, firstWordOffset, MuxMode);

  // If here, we are non-muxed
  return capture.Read32 (wavename, offset, length, data, dataLength, firstWordOffset, MuxMode);
}

MSD_STATUS EVm_CaptureReadDirectMemSize ( const char * wavename, const unsigned int offset, const unsigned int length, 
                                          unsigned int* memSize, unsigned int* totalBufferSize)
{
  int MuxMode;
  MSD_STATUS status = capture.GetMuxMode(wavename, MuxMode);

  if(MSD_OK != status) return status;

  // Is quad mux mode defined?
  if(4 == MuxMode) return captureby4.ReadMemSize (wavename, offset, length, memSize, totalBufferSize, NULL, NULL);

  // Is dual mux mode defined?
  if(2 == MuxMode) return captureby2.ReadMemSize (wavename, offset, length, memSize, totalBufferSize, NULL, NULL);

  return capture.ReadMemSize (wavename, offset, length, memSize, totalBufferSize, NULL, NULL);
}

MSD_STATUS EVm_CaptureReadDirectStartAddr ( const char * wavename, unsigned int* startAddr)
{
  int MuxMode;
  MSD_STATUS status = capture.GetMuxMode(wavename, MuxMode);

  if(MSD_OK != status) return status;

  // Is quad mux mode defined?
  if(4 == MuxMode) return captureby4.ReadStartAddr (wavename, startAddr);

  // Is dual mux mode defined?
  if(2 == MuxMode) return captureby2.ReadStartAddr (wavename, startAddr);

  return capture.ReadStartAddr (wavename, startAddr);
}

MSD_STATUS EVm_CaptureEnable ( const char * wavename, const unsigned int offset, const unsigned int length)
{
  int MuxMode;
  MSD_STATUS status = capture.GetMuxMode(wavename, MuxMode);

  if(MSD_OK != status) return status;

  // Is quad mux mode defined?
  if(4 == MuxMode) return captureby4.Enable (wavename, offset, length);

  // Is dual mux mode defined?
  if(2 == MuxMode) return captureby2.Enable (wavename, offset, length);

  // If here, we are non-muxed
  return capture.Enable (wavename, offset, length);
}

MSD_STATUS EVm_CaptureWait ( const char * wavename, const double timeout, ev_multi_boolean &stopped)
{
	return capture.Wait (wavename, timeout, stopped);
}


MSD_STATUS EVm_HistogramClearAll(void)
{
  return capturehistogram.ClearAll();
}


// Function to be used to make regsend/cap board cache object  and wave cache object dirty.
void EVm_SetCaptureMemoryBoardCacheDirty ()
{
    capture.SetBoardCacheDirty ();
}
void EVm_SetCaptureMemoryMux2BoardCacheDirty ()
{
    captureby2.SetBoardCacheDirty ();
}
void EVm_SetCaptureMemoryMux4BoardCacheDirty ()
{
    captureby4.SetBoardCacheDirty ();
}
void EVm_SetCaptureMemoryHistogramBoardCacheDirty ()
{
    capturehistogram.SetBoardCacheDirty ();
}

void EVm_SetCaptureMemoryDigRF3GBoardCacheDirty ()
{
    capturedigrf3g.SetBoardCacheDirty ();
}



void EVm_SetCaptureMemoryWaveCacheDirty ()
{
    capture.SetWaveCacheDirty ();
}
void EVm_SetCaptureMemoryMux2WaveCacheDirty ()
{
    captureby2.SetWaveCacheDirty ();
}
void EVm_SetCaptureMemoryMux4WaveCacheDirty ()
{
    captureby4.SetWaveCacheDirty ();
}
void EVm_SetCaptureMemoryHistogramWaveCacheDirty ()
{
    capturehistogram.SetWaveCacheDirty ();
}

void EVm_SetCaptureMemoryDigRF3GWaveCacheDirty ()
{
    capturedigrf3g.SetWaveCacheDirty ();
}
