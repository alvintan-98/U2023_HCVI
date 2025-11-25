
/*
**   M I M u l t i p l y W a v e G e n e r a t o r . h
*/

# ifndef CSMultiplyWaveGenerator_H
# define CSMultiplyWaveGenerator_H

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
 |  Description: A complex wave generator that multiplies the results of two  |
 |               other wave generators (primitive and/or complex). This is    |
 |               used to generate a single wave that is made by multiplying   |
 |               two or more waves together. This is very similar to the      |
 |               "CSCombinedWaveGenerator" class, except that it multiplies   |
 |               the two waves together instead of adds them.                 |
 |                                                                            |
 |               This is an implementation of the "Composite" design pattern  |
 |               ("Design Patterns ...", Gamma et al, 1995, pg 163-173). It   |
 |               allows primitive wave generators to be built (square wave,   |
 |               sinusoid wave, triangle wave) as well as more complex wave   |
 |               generators that are composed of primitives and/or complex    |
 |               wave generators.                                             |
 |                                                                            |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSAbstractWaveGenerator.h"
#include "CSTypes.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSMultiplyWaveGenerator : public CSAbstractWaveGenerator
{
public:

//   C o n s t r u c t o r s

/*============================================================================*
 |                                                                            |
 |  Description: The constructor requires references to two abstract wave     |
 |               generators. In reality neither wave generator will be an     |
 |               CSAbstractWaveGenerator, but will be concrete subclasses.    |
 |               This guarantees that the two concrete subclasses will have   |
 |               the functions "GetNextSample" and "GetNSamples" defined.     |
 |                                                                            |
 *============================================================================*/

    CSMultiplyWaveGenerator ( CSAbstractWaveGenerator & waveGenerator1,
                              CSAbstractWaveGenerator & waveGenerator2  ) ;


//   D e s t r u c t o r

    ~CSMultiplyWaveGenerator ( ) { }


//   P u b l i c   F u n c t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: This function will return the next value of the two          |
 |               simulated waves multiplied together. Each time this          |
 |               function is called, the next sample from each of the two     |
 |               simulated waves will be retrieved, multiplied together, and  |
 |               returned.                                                    |
 |                                                                            |
 *============================================================================*/

    CSFloat32 GetNextSample ( ) ;


private:

//   P r i v a t e   A t t r i b u t e s

    CSAbstractWaveGenerator & m_waveGenerator1 ; // References to the two wave
    CSAbstractWaveGenerator & m_waveGenerator2 ; // generators to multiply.
} ; // class CSMultiplyWaveGenerator


//   I n l i n e   F u n c t i o n   D e f i n i t i o n s

inline CSFloat32 CSMultiplyWaveGenerator::GetNextSample ( )
{
    return m_waveGenerator1.GetNextSample( )
         * m_waveGenerator2.GetNextSample( ) ;
}

# endif // CSMultiplyWaveGenerator_H
