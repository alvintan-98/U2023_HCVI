
/*
**   M I W h i t e N o i s e G e n e r a t o r . h
*/

# ifndef CSWhiteNoiseGenerator_H
# define CSWhiteNoiseGenerator_H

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
 |  Description: A primitive white noise generator. This will generate        |
 |               multiple samples of simulated white noise with given mean    |
 |               and standard deviation.                                      |
 |                                                                            |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!


#include <math.h>
#include <stdlib.h>

#include "CSAbstractWaveGenerator.h"
#include "CSDefs.h"
#include "CSTypes.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSWhiteNoiseGenerator : public CSAbstractWaveGenerator
{
public:

//   C o n s t r u c t o r s

/*============================================================================*
 |                                                                            |
 |  Description: The constructor allows you to specify the mean, standard     |
 |               deviation, and an initial random seed. All parameters to     |
 |               the constructor have default values.                         |
 |                                                                            |
 *============================================================================*/

    CSWhiteNoiseGenerator ( CSFloat32 mean              = 0.0f,
                            CSFloat32 standardDeviation = 1.0f,
                            CSInt32   seed              = 0     ) ;


//   D e s t r u c t o r

    ~CSWhiteNoiseGenerator ( ) { }


//   P u b l i c   F u n c t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: This function will return the next value of simulated white  |
 |               noise. Each time this function is called, a new sample is    |
 |               generated and returned.                                      |
 |                                                                            |
 *============================================================================*/

    CSFloat32 GetNextSample ( ) ;


private:

//   P r i v a t e   A t t r i b u t e s

    CSFloat32 m_standardDeviation ; // The standard deviation of the noise.
} ; // class CSWhiteNoiseGenerator


//   I n l i n e   F u n c t i o n   D e f i n i t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: This implementation comes from "The Scientist And            |
 |               Engineer's Guide To Digital Signal Processing" by Steven W.  |
 |               Smith, 1997, pg. 30.                                         |
 |                                                                            |
 *============================================================================*/

inline CSFloat32 CSWhiteNoiseGenerator::GetNextSample ( )
{
    CSFloat32 rand1 = ( CSFloat32 ) rand( ) / RAND_MAX ;
    CSFloat32 rand2 = ( CSFloat32 ) rand( ) / RAND_MAX ;

// Can't take log( 0.0 ).

    while ( rand1 == 0.0f )
    {
        rand1 = ( CSFloat32 ) rand( ) / RAND_MAX ;
    }

    return ( CSFloat32 ) (   sqrt( log( rand1 ) * -2.0 )
                           * cos( CSDefs::TWO_PI * rand2 ) )
                           * m_standardDeviation
                           + GetMean( ) ;
}

# endif // CSWhiteNoiseGenerator_H
