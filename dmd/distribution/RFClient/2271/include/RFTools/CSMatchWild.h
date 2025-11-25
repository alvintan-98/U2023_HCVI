/*=======================================================*
                                                        |
   Copyright (C) 2000, Modulation Instruments, Inc.     |
   7606 N Union Blvd                                    |
   Colorado Springs, CO 80920                           |
                                                        |
   All rights reserved.                                 |
   The source code contained in this file is a          |
   proprietary trade secret of Modulation Instruments   |
   No part of this program may be copied,               |
   transmitted, or duplicated by any means without      |
   prior written approval of Modulation Instruments     |
                                                        |
 *=======================================================*/

/*==================================================*
 * Synopsis:
 *  compares a wild carded pattern with a string:
 *
 *  a*c matches abc, and axxxc and aaacccc
 *  * matches any substring
 *  this uses a nifty recursive algorithm
 *  to ensure correct matching
 *==================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

int RFTOOLS_LINKSPEC CSMatchWild
(
    const char* wildPattern,    // pattern to find
    const char* target          // string to match against
);

