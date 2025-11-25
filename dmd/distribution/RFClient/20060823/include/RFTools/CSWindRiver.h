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

#ifndef CSWindRiver_H
#define CSWindRiver_H

/*======================================================================*

    CSWindRiver.h

    Include this when building a Credence project with the WindRiver compiler.

 *======================================================================*/

#if !defined(G4)
#   define G4
#endif

// Linkage definitions
#define CS_EXPORT               
#define CS_IMPORT               
#define CS_EXPORT_TEMPLATE
#define CS_IMPORT_TEMPLATE      

#define CACHE_LINE_SIZE         32
#define BEGIN_OVER_THE_WIRE     #pragma pack(1,8,1)
#define END_OVER_THE_WIRE       #pragma pack(0,0,0)
#define _T(a)                   a

#endif // CSWindRiver_H
