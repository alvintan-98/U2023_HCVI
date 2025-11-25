
#ifndef CSDefs_H
#define CSDefs_H

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments   |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments     |
 |                                                       |
 *=======================================================*/

#include "CSTypes.h"

/*============================================================*
    Various definitions of constants
    These are NOT project dependant
 *============================================================*/

namespace CSDefs  
{
    static const CSFloat64 LIGHT_SPEED  = 2.99792458e8;
    static const CSFloat64 PI           = 3.14159265358979324;
    static const CSFloat64 TWO_PI       = CSDefs::PI*2.0;
    static const CSFloat64 RAD_TO_DEG   = 180.0/CSDefs::PI;
    static const CSFloat64 DEG_TO_RAD   = CSDefs::PI/180.0;
    static const CSFloat32 INFINITY_32  = 1e20f;
    static const CSFloat64 INFINITY_64  = 1e40;
};

#endif 
