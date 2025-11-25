
/*
**   M I S i n u s o i d W a v e G e n e r a t o r . h
*/

# ifndef CSSinusoidWaveGenerator_H
# define CSSinusoidWaveGenerator_H

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

//       1         2         3         4         5         6         7         8
//345678901234567890123456789012345678901234567890123456789012345678901234567890

/*============================================================================*
 |                                                                            |
 |  Copyright (C) 2001, Modulation Instruments, Inc.                          |
 |  7606 N Union Blvd                                                         |
 |  Colorado Springs, CO 80920                                                |
 |                                                                            |
 |  All rights reserved. The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments. No part of this       |
 |  program may be copied, transmitted, or duplicated by any means without    |
 |  prior written approval of Modulation Instruments.                         |
 |                                                                            |
 *============================================================================*/

/*============================================================================*
 |                                                                            |
 |  Description: A primitive sinusoidal wave generator. This will generate    |
 |               samples of a simulated sinusoid with given frequency,        |
 |               sample rate, amplitude, mean, and phase.                     |
 |                                                                            |
 *============================================================================*/


#include "RFToolsLibrary.h"
#include "CSAbstractWaveGenerator.h"
#include "CSDefs.h"
#include "CSFrequency.h"
#include "CSTypes.h"


#include <math.h>




INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSSinusoidWaveGenerator : public CSAbstractWaveGenerator
{
public:

//   C o n s t r u c t o r s

/*============================================================================*
 |                                                                            |
 |  Description: The constructor allows you to specify the frequency,         |
 |               sampling rate, amplitude, mean, and phase of the simulated   |
 |               sin wave. The only tricky part is that the phase is in       |
 |               radians, not degrees. All parameters to the constructor      |
 |               have default values.                                         |
 |                                                                            |
 *============================================================================*/

    CSSinusoidWaveGenerator ( CSFrequency frequency    = 15.0E+6,
                              CSFrequency samplingRate = 60.0E+6,
                              CSFloat32   amplitude    =  1.0f,
                              CSFloat32   mean         =  0.0f,
                              CSFloat32   phase        =  0.0f    ) ;


//   D e s t r u c t o r

    ~CSSinusoidWaveGenerator ( ) { }


//   P u b l i c   F u n c t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: This function will return the next value of the simulated    |
 |               sin wave. Each time this function is called, the next        |
 |               sample is generated and returned.                            |
 |                                                                            |
 *============================================================================*/

    CSFloat32 GetNextSample ( ) ;


private:

//   P r i v a t e   A t t r i b u t e s

    CSFloat32 m_amplitude       ; // Amplitude of the wave.
    CSFloat32 m_domain          ; // Where we are in the domain.
    CSFloat32 m_domainIncrement ; // Increment domain by this for each sample.
} ; // class CSSinusoidWaveGenerator


//   I n l i n e   F u n c t i o n   D e f i n i t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: Increment the domain, make sure the domain is between 0.0    |
 |               and 2Pi, compute the range.                                  |
 |                                                                            |
 *============================================================================*/

inline CSFloat32 CSSinusoidWaveGenerator::GetNextSample ( )
{
    m_domain += m_domainIncrement ;
    if ( m_domain >= CSDefs::TWO_PI )
    {
        m_domain -= ( CSFloat32 ) CSDefs::TWO_PI ;
    }
    return ( CSFloat32 ) sin( m_domain ) * m_amplitude + GetMean( ) ;
}

# endif // CSSinusoidWaveGenerator_H
