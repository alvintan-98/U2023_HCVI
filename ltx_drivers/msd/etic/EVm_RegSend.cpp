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

#include <FXRegSend.h>

static RegSendMemory Send;
    
MSD_STATUS EVm_RegSendDefineParallel (const EV_Pgid pgid, const char * wavename, const unsigned int vectors)
{
    return Send.DefineParallel(wavename,pgid,vectors);
}

MSD_STATUS EVm_RegSendDefineSerial (const EV_Pgid pgid, const char * wavename, const unsigned int vectors,
                                    const unsigned short width, const boolean msb )
{
    return Send.DefineSerial(wavename,pgid,vectors,width,msb);
}


MSD_STATUS EVm_RegSendClear (const char * wavename)
{
    return Send.Clear(wavename);
}

MSD_STATUS EVm_RegSendClearAll ()
{
    return Send.ClearAll();
}

MSD_STATUS EVm_RegSendLoad ( const char * wavename, const unsigned int offset, const unsigned int length, const ev_multi_int32 * data1, const bool longword, const boolean emulate)
{
    return Send.Load (wavename, offset, length, data1, longword, emulate);
}

MSD_STATUS EVm_RegSendEnable ( const char * wavename, const unsigned int offset, const unsigned int length, const unsigned short trigger)
{
	return Send.Enable (wavename, offset, length, trigger);
}

// Function to be used to make regsend/cap board cache object dirty.
void EVm_SetRegSendBoardCacheDirty ()
{
    Send.SetBoardCacheDirty ();
}
void EVm_SetRegSendWaveCacheDirty ()
{
    Send.SetWaveCacheDirty ();
}
