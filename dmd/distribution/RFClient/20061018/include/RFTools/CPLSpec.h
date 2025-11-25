
#ifndef CPLSpec_H
#define CPLSpec_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2003, Credence Systems Corp.                           |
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
#include "CPLColor.h"
#include "CSString.h"
#include <stdio.h>

class CSTokenizer;

/*======================================================================*
    CPLPosition represents justification of text elements
 *======================================================================*/
typedef enum 
{
    CPL_LEFT,
    CPL_CENTER,
    CPL_RIGHT,
    CPL_TOP,
    CPL_BOTTOM,
    CPL_POS_MAX
} CPLPosition;


/*======================================================================*
    Specification of an onscreen object
 *======================================================================*/

class RFTOOLS_LINKSPEC CPLSpec
{

public:

/*======================================================================*
    Default Constructor
 *======================================================================*/
    CPLSpec();

/*======================================================================*
    Destructor
 *======================================================================*/
   ~CPLSpec();

/*======================================================================*
    Assignment operator
 *======================================================================*/
    CPLSpec& operator=
    (
        const CPLSpec& source        // (Input) source to copy from
    );

/*======================================================================*
    save to a file
 *======================================================================*/
    void Save
    (
        FILE* fp,                   // [in] file to write to
        CSString indent             // [in] indent level
    ) const;

/*======================================================================*
    load from a file
 *======================================================================*/
    void Load
    (
        CSTokenizer& tkz            // [in] tokenizer to load from
    );

    CSString        m_name;
    CSFloat32       m_x;
    CSFloat32       m_y;
    CSFloat32       m_width;
    CSFloat32       m_height;
    CPLPosition     m_horizontalJustify;
    CPLPosition     m_verticalJustify;
    CPLColor        m_foreground;
    CPLColor        m_background;
    CSFloat32       m_rotation;     // degrees about z
    CSString        m_fontFace;     // name only, no size info
    CSFloat32       m_fontWeight;   // 0=thin, 1.0 = black
};


/*======================================================================*
    convert from string to CPLPosition
 *======================================================================*/
extern RFTOOLS_LINKSPEC CPLPosition GetCPLPosition
(
    const CSChar* positionString        // [in] a string representing one of the 
                                        //      CPLPosition enumerations
);

/*======================================================================*
    convert from CPLPosition to string
 *======================================================================*/
extern RFTOOLS_LINKSPEC const CSChar* GetCPLPositionString
(
    CPLPosition position
);


#endif   // ifndef CPLSpec_H

