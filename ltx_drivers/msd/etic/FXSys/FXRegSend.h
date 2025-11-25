//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Jack Shafirovich
// Module: WaveformMem.h
// Created: Sep 30, 2004
// Description:
//
// History:
//    09-30-04  jshafiro  Initial version

#ifndef FX_REGSEND_H
#define FX_REGSEND_H

#include "FXWaveMem.h"

#define REGSEND_SIZE (4*1024)

class RegSendMemory : public FxWaveformMemory
{
public:
    RegSendMemory ();

	MSD_STATUS DefineParallel ( const char * wavename,
								const EV_Pgid&, const unsigned int );
	MSD_STATUS DefineSerial   ( const char * wavename,
								const EV_Pgid&, const unsigned int,
								const unsigned short, const boolean );

    MSD_STATUS Clear ( const char * wavename );

    MSD_STATUS Load   ( const char * wavename, const unsigned int offset, const unsigned int length, const ev_multi_int32 *, const bool = false, const boolean = FALSE );
    MSD_STATUS Enable ( const char * wavename, const unsigned int offset, const unsigned int length, const unsigned short trigger);

protected:
    MSD_STATUS LoadDirect ( const EV_Pgid&, const unsigned int,
                            const unsigned int, const unsigned short *  );
    MSD_STATUS ReadDirect ( const EV_Pgid&, const unsigned int,
                            const unsigned int, int32 * );

    MSD_STATUS Arm        ( FxWaveform *wave, const EV_Pgid&, const EV_Pgid&, const unsigned int,
                            const unsigned int, const unsigned int,
                            const unsigned int, const unsigned short,
                            const unsigned short, const unsigned short);
    // Only Used in Digital Capture
    MSD_STATUS Arm        ( const EV_Pgid& pins, FxWaveform * wave, int site)            { return MSD_ERROR; }
    MSD_STATUS Arm        (EnhancedCaptureSetup * encapptr, 
			   const int bidx, 
			   const unsigned int address, 
			   const unsigned int size,
			   const unsigned short width)                                   { return MSD_ERROR; }
    MSD_STATUS Arm        (FxWaveform * wave)                                            { return MSD_ERROR; }

	const unsigned int MemoryMask () const;
	const unsigned int MemoryDepth () const;
};

#endif
