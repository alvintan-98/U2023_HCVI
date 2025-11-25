// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: HSIO_Waveform.cxx
//
// Created: May, 2010
//
// Function: manages the defined  waveforms
//	
//
//
// History:
//    5/17/10   KGong  Initial version
//
//
#include "string"
#include "map"
#include "HSIO_Waveform.hxx"
#include "include/etic/EVe_Validate.hxx"
#ifndef TEST_PROG_STAGE3_HXX
#endif

#ifndef HSIO_MEMORYMANAGER_HXX
#endif

extern void SerdesTraceError (const char *filename, int line_num, const char *fmt, ...);

// ***************************************************************************************
//     HSIO_WaveformMgr class
// ***************************************************************************************

HSIO_WaveformMgr * HSIO_WaveformMgr::_instance = 0;    // static singleton pointer

HSIO_WaveformMgr::HSIO_WaveformMgr()
{
}

HSIO_WaveformMgr::~HSIO_WaveformMgr()
{
    removeAllWaveforms();
}

// get pointer to singleton
HSIO_WaveformMgr * HSIO_WaveformMgr::getInstance()
{
#if defined(PHASE_EXEC_LIB)
    if (_instance == NULL) {
        _instance = new HSIO_WaveformMgr();
    }
#endif // #if defined(PHASE_EXEC_LIB)
    if (_instance == NULL) {
	// Give error to the user about incorrect usage and/or process
    }
    return _instance;
}


HSIO_Waveform * HSIO_WaveformMgr::findWaveform(const char *name) const
{
    HSIO_WaveformMap::const_iterator itr= _waveforms.find(name);
    if (itr!= _waveforms.end())
    {
        return itr->second;
    }
    return NULL;
}


bool  HSIO_WaveformMgr::removeAllWaveforms()
{ 
    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Enter HSIO_WaveformMgr::removeAllWaveforms ()");
    bool status = true;
    for ( HSIO_WaveformMap::iterator itr = _waveforms.begin(); 
	  itr != _waveforms.end(); ++itr )
    {
	HSIO_Waveform *wf = itr->second; 
	TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_WaveformMgr::removeAllWaveforms (), wf = 0x%08x", wf);
	delete wf;
    }
    _waveforms.clear();
 
    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Exit HSIO_WaveformMgr::removeAllWaveforms () = %d", (int)status);
    return (status);
}

// ***************************************************************************************
//     HSIO_Waveform class
// ***************************************************************************************

HSIO_Waveform::HSIO_Waveform(const char *name, 
			     const EV_Pgid &pins,  
			     unsigned int symbolCount):
    _name(name), 
    _symbolCount(symbolCount)
{
    _pins.Allocate();
    _pins.Copy(pins); 
#if defined(PHASE_EXEC_LIB)
    EVe_VerifyPinGroup(_pins);
#endif
}

HSIO_Waveform::~HSIO_Waveform()
{
    ev_PG_Deallocate(_pins);
}
