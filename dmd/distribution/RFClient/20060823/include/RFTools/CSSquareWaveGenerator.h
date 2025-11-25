
/*
**   M I S q u a r e W a v e G e n e r a t o r . h
*/

# ifndef CSSquareWaveGenerator_H
# define CSSquareWaveGenerator_H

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
 |  Description: A primitive square wave generator. This will generate        |
 |               multiple samples of a simulated square wave with given       |
 |               frequency, sample rate, amplitude, and mean.                 |
 |                                                                            |
 *============================================================================*/


#include "RFToolsLibrary.h"
#include "CSAbstractWaveGenerator.h"
#include "CSFrequency.h"
#include "CSTypes.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSSquareWaveGenerator : public CSAbstractWaveGenerator
{
public:

//   C o n s t r u c t o r s

/*============================================================================*
 |                                                                            |
 |  Description: The constructor allows you to specify the frequency,         |
 |               sampling rate, amplitude, and mean of the simulated square   |
 |               wave. All parameters to the constructor have default         |
 |               values.                                                      |
 |                                                                            |
 *============================================================================*/

    CSSquareWaveGenerator ( CSFrequency frequency    = 15.0E+6,
                            CSFrequency samplingRate = 60.0E+6,
                            CSFloat32   amplitude    =  1.0f,
                            CSFloat32   mean         =  0.0f,
                            CSFloat32   phase        =  0.0f    ) ;


//   D e s t r u c t o r s

    ~CSSquareWaveGenerator ( ) { }


//   P u b l i c   F u n c t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: This function will return the next value of the simulated    |
 |               square wave. Each time this function is called, the next     |
 |               sample is generated and returned.                            |
 |                                                                            |
 *============================================================================*/

    CSFloat32 GetNextSample ( ) ;


private:

//   P r i v a t e   A t t r i b u t e s

    CSFloat32 m_amplitude       ; // Amplitude of the wave.
    CSFloat32 m_domain          ; // Where we are in the domain.
    CSFloat32 m_domainIncrement ; // Added to domain after each sample.
} ; // class CSSquareWaveGenerator


//   I n l i n e   F u n c t i o n   D e f i n i t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: Increment the domain, make sure the domain is between 0.0    |
 |               and 1.0, compute the range.                                  |
 |                                                                            |
 *============================================================================*/

inline CSFloat32 CSSquareWaveGenerator::GetNextSample ( )
{
    m_domain += m_domainIncrement ;
    if ( m_domain >= 1.0f )
    {
        m_domain -= 1.0f ;
    }

    if ( m_domain < 0.5f )
    {
        return GetMean( ) + m_amplitude ;
    }
    else
    {
        return GetMean( ) - m_amplitude ;
    }
}

# endif // CSSquareWaveGenerator_H
