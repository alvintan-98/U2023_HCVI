//***********************************************************************************************************
// Copyright (C) LTX Corporation, San Jose, CA 2007
//               ALL RIGHTS RESERVED
//
// Module      : EVm_MSDI.cpp
// Created     : July 3, 2007
// Description : This module will update the PatSetupCache and Hardware.
//
// History     
//***********************************************************************************************************

#include <PatSetup.hxx>
//#include <EVO_SyncReference.hxx>
#include <EVm_RegSend.h>
#include <EVm_Capture.h>

// **********************************************************************************
// Function to update RegSendCache dirty flag for board resolving.
// It is called when the adapter board is changed from Loadboard::ResolveAndLoad(...)

void EVm_NotifyAdapterBoardChange ()
{
    EVm_SetRegSendBoardCacheDirty ();
    EVm_SetCaptureMemoryBoardCacheDirty ();
    EVm_SetCaptureMemoryMux2BoardCacheDirty ();
    EVm_SetCaptureMemoryMux4BoardCacheDirty ();
    EVm_SetCaptureMemoryHistogramBoardCacheDirty ();
    EVm_SetCaptureMemoryDigRF3GBoardCacheDirty ();


    EVm_SetRegSendWaveCacheDirty ();
    EVm_SetCaptureMemoryWaveCacheDirty ();
    EVm_SetCaptureMemoryMux2WaveCacheDirty ();
    EVm_SetCaptureMemoryMux4WaveCacheDirty ();
    EVm_SetCaptureMemoryHistogramWaveCacheDirty ();
    EVm_SetCaptureMemoryDigRF3GWaveCacheDirty ();
}
