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

#ifndef EVM_CAPTURE_H
#define EVM_CAPTURE_H

#include "EVm_Include.h"
#include "Multi_Boolean.hxx"
#include "Pgid.hxx"

MSD_FX1_ETIC_API(MSD_STATUS EVm_CaptureDefineParallel (const EV_Pgid pgid, const char * wavename, const unsigned int vectors, int muxmode = 1));
MSD_FX1_ETIC_API(MSD_STATUS EVm_CaptureDefineSerial (const EV_Pgid pgid, const char * wavename, const unsigned int vectors,const unsigned short width,const boolean msb, int muxmode = 1));
MSD_FX1_ETIC_API(MSD_STATUS EVm_CaptureGetWaveform (const char * wavename,unsigned short &mode,EV_Pgid &pgid1,unsigned int &vectors,unsigned short &width,unsigned int &address));
MSD_FX1_ETIC_API(MSD_STATUS EVm_CaptureClear (const char * wavename));
MSD_FX1_ETIC_API(MSD_STATUS EVm_CaptureClearAll ());

MSD_FX1_ETIC_API(MSD_STATUS EVm_CaptureEnable ( const char * wavename, const unsigned int offset, const unsigned int length));
MSD_FX1_ETIC_API(MSD_STATUS EVm_CaptureWait   ( const char * wavename, const double timeout, ev_multi_boolean &stopped));

MSD_FX1_ETIC_API(MSD_STATUS EVm_CaptureReadDirect   ( const char * wavename, const unsigned int offset, const unsigned int length, unsigned32* data, unsigned32* data2, const unsigned int dataLength,
                                                      unsigned int* firstWordOffset));
MSD_FX1_ETIC_API(MSD_STATUS EVm_CaptureReadDirectMemSize ( const char * wavename, const unsigned int offset, const unsigned int length, 
                                unsigned int* memSize, unsigned int* totalBufferSize));
MSD_FX1_ETIC_API(MSD_STATUS EVm_CaptureReadDirectStartAddr ( const char * wavename, unsigned int* startAddr));

MSD_FX1_ETIC_API(MSD_STATUS EVm_HistogramClearAll       (void));


void EVm_SetCaptureMemoryBoardCacheDirty ();
void EVm_SetCaptureMemoryMux2BoardCacheDirty ();
void EVm_SetCaptureMemoryMux4BoardCacheDirty ();
void EVm_SetCaptureMemoryHistogramBoardCacheDirty ();
void EVm_SetCaptureMemoryDigRF3GBoardCacheDirty ();

void EVm_SetCaptureMemoryWaveCacheDirty ();
void EVm_SetCaptureMemoryMux2WaveCacheDirty ();
void EVm_SetCaptureMemoryMux4WaveCacheDirty ();
void EVm_SetCaptureMemoryHistogramWaveCacheDirty ();
void EVm_SetCaptureMemoryDigRF3GWaveCacheDirty ();

#endif // EVM_CAPTURE_H












