
#ifndef CSRandom_H
#define CSRandom_H

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments.  |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments.    |
 |                                                       |
 *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSRandom
{

public:

    static CSUInt32 seed;			// function seed
    static CSUInt32 modulo;		    // modulo for for rollover
    static CSUInt32 multiplier;		// multiplier

/*============================================================*
    Get a uniform random number in the range of [0..1]
    Returns: number uniformly distributed [min...max]
 *============================================================*/

    static CSFloat64 GetUniform(
        double min = 0.0, 
        double max = 1.0
    );

/*==================================================*
    get normal random
    Returns: number with specified mean and variance
 *==================================================*/

    static double GetNormal(
        double mean, 
        double variance
    );
};

#endif   // ifndef CSRandom_H

