#ifndef CSImageTools_H
#define CSImageTools_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2004, Credence Systems Corp.                           |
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

#include "RFToolsLibrary.h"

/*======================================================================*
    Image tools are a set of functions
    which operate on an RGB image
 *======================================================================*/

/*======================================================================*
    WriteGIF
    Vanilla GIF writer
    Your image must have less than 256 colors
 *======================================================================*/
void RFTOOLS_LINKSPEC CSWriteGIF
(
    const char* filename,       // [in] filename to write
    int width,                  // [in] width of the data (pixels)
    int height,                 // [in] height of the data (pixels)
    const unsigned char* pData  // [in] pointer to data R,G,B, R,G,B ...
);


#endif

