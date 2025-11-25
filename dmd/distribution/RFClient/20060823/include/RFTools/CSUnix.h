/*======================================================================*
 |                                                                      |
 | Copyright (C) 2002, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#ifndef CSUnix_H
#define CSUnix_H

/*======================================================================*

    CSUnix.h

    Include this when building any Credence project targeted for UNIX OS.

 *======================================================================*/

#error The UNIX Operating system is not currently supported for Credence builds!

// OTW definitions
#define CACHE_LINE_SIZE         32
#define BEGIN_OVER_THE_WIRE 
#define END_OVER_THE_WIRE

// Linkage definitions
#define CS_EXPORT               
#define CS_IMPORT               
#define CS_EXPORT_TEMPLATE
#define CS_IMPORT_TEMPLATE      extern

#endif // CSUnix_H
