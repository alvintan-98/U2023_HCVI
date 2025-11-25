// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: HSIO_CaptureWaveform.cxx
//
// Created: May, 2010
//
// Function: define functions for HSIO_CaptureWaveform class
//	
//
//
// History:
//    5/17/10   KGong  Initial version
//
//

#include <HSIO_CaptureWaveform.hxx>

// ***************************************************************************************
//     HSIO_CaptureWaveform class
// ***************************************************************************************

HSIO_CaptureWaveform::HSIO_CaptureWaveform(const char *name,
				     const EV_Pgid &pins,
				     unsigned int symbolCount):
    HSIO_Waveform(name, pins, symbolCount)
{ 
}

HSIO_CaptureWaveform::~HSIO_CaptureWaveform()
{
}

void HSIO_CaptureWaveform::debugDump(FILE *fp, int /* indent */) const
{
    fprintf(fp, "Start of HSIO_CaptureWaveform::debugDump ()\n");
    fprintf(fp, "	This = %p\n", this); // 32_to_64_porting
    fprintf(fp, "End of HSIO_CaptureWaveform::debugDump ()\n");
}

