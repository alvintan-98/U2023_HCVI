
#ifndef CSSinc_H
#define CSSinc_H


/*============================================================================*
 | Copyright (C) 2006, Credence Systems Corporation                           |
 | 7899 Lexington Drive, Suite 104                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence. No part of this program may be       |
 | copied, transmitted, or duplicated by any means without prior written      |
 | approval of Credence.                                                      |
 *============================================================================*/


/*============================================================================*
 | Description: Implementation of sinc. sinc(x) = sin(pi * x) / (pi * x)      |
 *============================================================================*/


/*============================================================================*
 | Revision History:
 |
 | $Log: CSSinc.h $
 | Revision 1.1  2006/10/05 01:09:03Z  pbanta
 | Initial revision
 *============================================================================*/


#include "RFToolsLibrary.h" // Place before all other Credence header files!



/*============================================================================*
   Sinc(x) = sin(pi * x) / (pi * x)
 *============================================================================*/

CSFloat32 Sinc
(
    CSFloat32 x
);



/*============================================================================*
   Sinc(x) = sin(pi * x) / (pi * x)
 *============================================================================*/

CSFloat64 Sinc
(
    CSFloat64 x
);



#endif

