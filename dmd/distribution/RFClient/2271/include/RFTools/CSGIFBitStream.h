#ifndef CSGIFBitStream_H
#define CSGIFBitStream_H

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

#include <stdio.h>

/*======================================================================*
    Bit packet for gif files
 *======================================================================*/
class CSGIFBitStream
{

public:

/*======================================================================*
    CSGIFBitStream constructor
 *======================================================================*/
    CSGIFBitStream
    (
        FILE* fp
    );
    
/*======================================================================*
    Add some bits to the stream
 *======================================================================*/
    void AddBits
    (
        long bits,
        long nBits
    );

/*======================================================================*
    Flush the stream
 *======================================================================*/
    void Flush();
    
private:

    FILE*   m_fp;
    unsigned char m_buffer[259];
    long    m_bitOffset;
    long    m_byteOffset;
};


#endif

