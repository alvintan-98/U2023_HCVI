
#ifndef CSGIFEncode_H
#define CSGIFEncode_H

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

class CSGIFBitStream;

#define STRING_TABLE_SIZE 4096


/*======================================================================*
    An LZW Node is the tree for the compression table
    The code is the array index of the object
 *======================================================================*/
class LZWNode
{
public:
    unsigned short pixel;           // this pixel value
    unsigned short nextPixel;       // more to the string
    unsigned short nextSibling;     // another string with the same prefix
    int parent;
};


/*======================================================================*
    Gif encoder
 *======================================================================*/
class CSGIFEncode
{

public:

    CSGIFEncode();
    ~CSGIFEncode();
    
/*======================================================================*
    Do the encoding
 *======================================================================*/
    void Encode
    (
        const char* filename,       // [in] filename to write
        int width,                  // [in] width of the data (pixels)
        int height,                 // [in] height of the data (pixels)
        const unsigned char* pData  // [in] pointer to data R,G,B, R,G,B ...
    );

private:    

/*======================================================================*
    Add a color to the color map
 *======================================================================*/
    int AddToColorMap
    (
        unsigned char red,
        unsigned char green,
        unsigned char blue
    );
    
/*======================================================================*
    Build the color map based on the input data
 *======================================================================*/
    void BuildColorMap
    (
        int width,
        int height,
        const unsigned char* pData     /* R,G,B, R,G,B ... */
    );

/*======================================================================*
    Find a color in the color map
    Returns: -1 if not found
 *======================================================================*/
    int FindInColorMap
    (
        unsigned char red,
        unsigned char green,
        unsigned char blue
    );
    
    const char* m_filename;
    int         m_width;
    int         m_height;
    const unsigned char* m_pData;     /* R,G,B, R,G,B ... */
    const unsigned char* m_pCurrentPixel; 
    int         m_row;
    int         m_col;
    int         m_nPixels;
    
    int         m_nColors;
    int         m_nColors2;
    int         m_colorBits;

// color map

    unsigned char     m_RGB[256][3];

// string table;

    LZWNode     m_node[STRING_TABLE_SIZE];
    
    unsigned short m_codeSize;
    unsigned short m_nextCode;
    unsigned short m_clearCode;
    unsigned short m_eoi;
    unsigned short m_nRootCodes;
    
    CSGIFBitStream*   m_pBitStream;
    
    void FlushStringTable();
    void InitRoots();
    int IsInTable(long stringIndex, long pixel);
    long AddToStringTable(long stringIndex, long pixel);
    int GetNextPixel();
    void PrintParent
    (
        int index
    );
    void DumpStringTable();

    FILE*   m_fp;
};


#endif
