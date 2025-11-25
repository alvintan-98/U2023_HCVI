
/*
**   M I A b s t r a c t W a v e G e n e r a t o r . h
*/

# ifndef CSAbstractWaveGenerator_H
# define CSAbstractWaveGenerator_H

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
 |  Description: An abstract superclass for building simulated wave           |
 |               generators. This class is primarily used to define two       |
 |               function signatures - "GetNextSample" and "GetNSamples".     |
 |               All concrete simulated wave generators must implement        |
 |               "GetNextSample". A default implementation of "GetNSamples"   |
 |               is provided in this class, but may be overridden in          |
 |               subclasses to improve performance.                           |
 |                                                                            |
 |               This is an implementation of the "Composite" design pattern  |
 |               ("Design Patterns ...", Gamma et al, 1995, pg 163-173). It   |
 |               allows primitive wave generators to be built (square wave,   |
 |               sinusoid wave, triangle wave) as well as more complex wave   |
 |               generators that are composed of primitives and/or complex    |
 |               wave generators. See "CSCombinedWaveGenerator" for an        |
 |               example of a complex wave generator built from two other     |
 |               wave generators (either primitive or complex).               |
 |                                                                            |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSAbstractWaveGenerator
{
public:

//   C o n s t r u c t o r s

/*============================================================================*
 |                                                                            |
 |  Description: The constructor wants the mean to be specified. The default  |
 |               value is zero. The mean should cause the wave to be          |
 |               "centered" at the specified value (although this is          |
 |               dependant on the subclass implementation).                   |
 |                                                                            |
 *============================================================================*/

    CSAbstractWaveGenerator ( CSFloat32 mean = 0.0f ) : m_mean( mean ) { }


//   D e s t r u c t o r

    virtual ~CSAbstractWaveGenerator ( ) { }


//   P u b l i c   F u n c t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: This function must be implemented by concrete subclasses.    |
 |               This function will return the next sample of the simulated   |
 |               wave. Each time this function is called, a new sample value  |
 |               will be returned.                                            |
 |                                                                            |
 *============================================================================*/

    virtual CSFloat32 GetNextSample ( ) = 0 ;


/*============================================================================*
 |                                                                            |
 |  Description: This function may be re-implemented by concrete subclasses.  |
 |               This function will fill in multiple samples of the           |
 |               simulated wave. The first parameter is a pointer to          |
 |               multiple locations (an array) where simulated wave samples   |
 |               are to be put. The second parameter specifies how many       |
 |               samples to generate and store into the first parameter.      |
 |                                                                            |
 *============================================================================*/

    virtual void GetNSamples ( CSFloat32* samples, CSUInt32 count ) ;


protected:

//   P r o t e c t e d   F u n c t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: This function returns the mean specified in the              |
 |               constructor. Because it's protected, only subclasses can     |
 |               call it. It is intended to help subclasses implement the     |
 |               "mean" functionality; "centering" the simulated wave at the  |
 |               specified mean.                                              |
 |                                                                            |
 *============================================================================*/

    inline CSFloat32 GetMean ( ) { return m_mean ; }


private:

//   P r i v a t e   A t t r i b u t e s

    CSFloat32 m_mean ; // The mean of the simulated wave.
} ; // class CSAbstractWaveGenerator


//   I n l i n e   F u n c t i o n   D e f i n i t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: The default implementation of "GetNSamples" fills in the     |
 |               "samples" array by repeatedly calling "GetNextSample". It's  |
 |               bullet-proof (as long as "GetNextSample" is implemented      |
 |               correctly in the subclass) but possibly slow. This function  |
 |               can be overridden by subclasses to improve speed.            |
 |                                                                            |
 *============================================================================*/

inline void CSAbstractWaveGenerator::GetNSamples (
    CSFloat32* samples,
    CSUInt32   count
    )
{
    for ( CSUInt32 i = 0 ; i < count ; i++ )
    {
        samples[ i ] = GetNextSample( ) ;
    }
}

# endif // CSAbstractWaveGenerator_H
