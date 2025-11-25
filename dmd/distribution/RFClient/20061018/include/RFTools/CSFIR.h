
#ifndef CSFIR_H
#define CSFIR_H

/*============================================================================*
 |                                                                            |
 | Copyright (C) 2001, Credence Systems Corporation                           |
 | 7899 Lexington Drive, Suite 201                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence. No part of this program may be       |
 | copied, transmitted, or duplicated by any means without prior written      |
 | approval of Credence.                                                      |
 |                                                                            |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSStatus.h"
#include "CSString.h"
#include "CSWindow.h"

typedef enum {
		INVALID_FILTER = 0,
        LOWPASS_FILTER,
        BANDPASS_FILTER,
        BANDSTOP_FILTER,
        HIGHPASS_FILTER,

    // Highest value

        NUMBER_OF_FILTER_TYPES

} CSFilterType;

typedef enum {
    FIR_INVALID_SETUP = 1
} CSFIRErrorCode;

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSFIR
{

public:

/*============================================================*
    Constructor
 *============================================================*/
    CSFIR(
    	CSFilterType  filterType,     // (Input) window type
	    CSInt32     numTaps,        // (Input) number of taps in filter
        CSFloat32   cutoffFreq,     // (Input) cutoff frequency (Hz)
        CSFloat32   centerFreq,     // (Input) center frequency (Hz)
        CSFloat32   bandwidth,      // (Input) bandwidth (Hz)   
        CSFloat32   sampleRate,     // (Input) data sample (DAC) rate  
        CSStatus& status            // (Status)
    );
    
/*============================================================*
    Destructor
 *============================================================*/
	~CSFIR();

/*============================================================*
    WindowFilter() - window the FIR filter    
 *============================================================*/
    void WindowFilter(
        CSFloat32* pWindow,  // (Input) array of window values to apply
        CSStatus& status    // (Status)
    );

/*============================================================*
    ApplyFIRFilter() - apply the FIR filter to given data    
 *============================================================*/
    void ApplyFIRFilter(
        CSFloat32* pInput,          // (Input) pointer to array of input values
        CSFloat32* pOutput,         // (Input) pointer to array of output values
        CSInt32    numDataPoints,   // (Input) number of input data points
        CSStatus& status            // (Status)
    );
 
/*============================================================*
    Get pointer to FIR filter array
*============================================================*/
	CSFloat32* GetFilter() const {return m_pfilterCoeffs;}

private:

	CSFilterType  m_filterType;
	CSInt32     m_numTaps;
	CSInt32     m_numPoints;
    CSFloat32   m_cutoffFreq;
    CSFloat32   m_centerFreq;
    CSFloat32   m_bandwidth;
    CSFloat32   m_sampleRate;
    CSFloat32*  m_pfilterCoeffs;


};

#endif
