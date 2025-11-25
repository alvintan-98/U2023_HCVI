// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: HSIO_SendWaveform.cxx
//
// Created: May, 2010
//
// Function: define functions for HSIO_SendWaveform class
//	
//
//
// History:
//    5/17/10   KGong  Initial version
//
//

#include <HSIO_SendWaveform.hxx>

#ifndef TEST_PROG_STAGE3_HXX
#include <TestProg_Stage3.hxx>
#endif

#ifndef HSIO_MEMORYMANAGER_HXX
#endif

// ***************************************************************************************
//     HSIO_SendWaveform class
// ***************************************************************************************

HSIO_SendWaveform::HSIO_SendWaveform(const char *name,
				     const EV_Pgid &pins,
				     unsigned int symbolCount):
    HSIO_Waveform(name, pins, symbolCount),
    _waveformDataPatId(-1),
    _waveformDataAddr(-1)
{ 
}

HSIO_SendWaveform::~HSIO_SendWaveform()
{
    EV_HsioMemoryManager *HsioMemoryManagerPtr = GetHsioMemoryManagerPtr ();
    if (HsioMemoryManagerPtr != NULL) {
	if (_waveformDataPatId > 0) {
	    HsioMemoryManagerPtr -> DeletePattern (EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER, _waveformDataPatId);
	    _waveformDataPatId = -1;
	    _waveformDataAddr = -1;
	} // if (_waveformDataPatId > 0)
    } // if (HsioMemoryManagerPtr != NULL)
}

void HSIO_SendWaveform::debugDump(FILE *fp, int /* indent */) const
{
    fprintf(fp, "Start of HSIO_SendWaveform::debugDump ()\n");
    fprintf(fp, "	This = %p\n", this);
    fprintf(fp, "End of HSIO_SendWaveform::debugDump ()\n");
}

