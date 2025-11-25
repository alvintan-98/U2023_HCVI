
/*
**   M I C o m b i n e d W a v e G e n e r a t o r . h
*/

# ifndef CSCombinedWaveGenerator_H
# define CSCombinedWaveGenerator_H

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
 |  Description: A complex wave generator that combines (adds) the results    |
 |               of two other wave generators (primitive and/or complex).     |
 |               This is used to generate a single wave that is made up of    |
 |               two or more waves added together. In the simplest case,      |
 |               this will add two primitive wave generators together. For    |
 |               example, dithering can be accomplished by adding a low       |
 |               frequency sin wave to a higher frequency sin wave. A more    |
 |               complex example is to dither with noise. We start with an    |
 |               CSCombinedWaveGenerator that adds a low frequency sin wave   |
 |               and a high frequency sin wave. This is our dither as         |
 |               described above. A second CSCombinedWaveGenerator is then    |
 |               used to add the first CSCombinedWaveGenerator with a noise   |
 |               [wave] generator.                                            |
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

class RFTOOLS_LINKSPEC CSCombinedWaveGenerator : public CSAbstractWaveGenerator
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

    CSCombinedWaveGenerator ( CSAbstractWaveGenerator & waveGenerator1,
                              CSAbstractWaveGenerator & waveGenerator2  ) ;


//   D e s t r u c t o r

    ~CSCombinedWaveGenerator ( ) { }


//   P u b l i c   F u n c t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: This function will return the next value of the two          |
 |               simulated waves added together. Each time this function is   |
 |               called, the next sample from each of the two simulated       |
 |               waves will be retrieved, added together, and returned.       |
 |                                                                            |
 *============================================================================*/

    CSFloat32 GetNextSample ( ) ;


private:

//   P r i v a t e   A t t r i b u t e s

    CSAbstractWaveGenerator & m_waveGenerator1 ; // References to the two wave
    CSAbstractWaveGenerator & m_waveGenerator2 ; // generators to add.
} ; // class CSCombinedWaveGenerator


//   I n l i n e   F u n c t i o n   D e f i n i t i o n s

inline CSFloat32 CSCombinedWaveGenerator::GetNextSample ( )
{
    return m_waveGenerator1.GetNextSample( )
         + m_waveGenerator2.GetNextSample( ) ;
}

# endif // CSCombinedWaveGenerator_H
