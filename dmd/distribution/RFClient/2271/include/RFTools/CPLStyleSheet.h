
#ifndef CPLStyleSheet_H
#define CPLStyleSheet_H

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
#include "CPLSpec.h"
#include "CPLColor.h"
#include "CSString.h"
#include "CSList.h"

#include <stdio.h>

typedef enum 
{
    CPL_USE_LEGEND = 1,
    CPL_USE_Y2 = 2,
    CPL_FOR_SMITH = 4
} CSSDefaultFlags;

static const CSUInt32 CPL_MAX_COLORS = 8;
static const CSUInt32 CPL_MAX_NOTES = 3;

class CSTokenizer;

/*======================================================================*
    Defines a style sheet.
    This manages information for setting up plot relationships
 *======================================================================*/

class RFTOOLS_LINKSPEC CPLStyleSheet : public CSLinkT<CPLStyleSheet>
{

public:

/*======================================================================*
    Constructor
 *======================================================================*/
    CPLStyleSheet
    (
        const CSChar* name="Default"
    );

/*======================================================================*
    Copy Constructor
 *======================================================================*/
    CPLStyleSheet
    (
        const CPLStyleSheet& style      // [in] sheet to copy from
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~CPLStyleSheet();

/*======================================================================*
    assignment operator
 *======================================================================*/
    CPLStyleSheet& operator=
    (
        const CPLStyleSheet& style      // [in] sheet to copy from
    );

/*======================================================================*
    Add a style sheet to the list of sheets
 *======================================================================*/
    static void AddToList
    (
        CPLStyleSheet* pSheet
    );

/*======================================================================*
    Find a style by name
    returns NULL if not found
 *======================================================================*/
    static CPLStyleSheet* Find
    (
        const CSChar* name
    );
    
/*======================================================================*
    Gets the ith color
    Wraps automatically
 *======================================================================*/
    CPLColor GetColor
    (
        int index
    );

/*======================================================================*
    Get the first style sheet from the list of sheets
 *======================================================================*/
    static CPLStyleSheet* GetFirstStyleSheet();
    
/*======================================================================*
    Get the  preferred style sheet
 *======================================================================*/
    static CPLStyleSheet* GetPreferredSheet();

/*======================================================================*
    Get the name of the preferred style sheet
 *======================================================================*/
    static const CSChar* GetPreferredSheetName();

/*======================================================================*
    load all sheets from a file
 *======================================================================*/
    static void LoadAll
    (
        const CSChar* filename          // [in] file to load from
    );

/*======================================================================*
    load from a file
    only loads the first style sheet in the file
 *======================================================================*/
    void Load
    (
        const CSChar* filename          // [in] file to load from
    );

/*======================================================================*
    load from a file
 *======================================================================*/
    void Load
    (
        CSTokenizer& tkz                // [in] tokenizer to load from
    );

/*======================================================================*
    save all style sheets to a the home directorry
 *======================================================================*/
    static void SaveAll();

/*======================================================================*
    save all style sheets to a file
 *======================================================================*/
    static void SaveAll
    (
        const CSChar* filename          // [in] name of file to save to
    );

/*======================================================================*
    save to a file
 *======================================================================*/
    void Save
    (
        const CSChar* filename          // [in] name of file to save to
    ) const;

/*======================================================================*
    save to a file
 *======================================================================*/
    void Save
    (
        FILE* fp,                       // [in,out] file to write to
        CSString indent                 // [in] indentation string
    ) const;

/*======================================================================*
    Setup the defaults
 *======================================================================*/
    void SetupDefaults
    (
        CSUInt32 flags                  // [in] see CSSDefaultFlags
    );

/*======================================================================*
    Set the name of the preferred style sheet
 *======================================================================*/
    static void SetPreferredSheetName
    (
        const CSChar* preferredName
    );

    CSString        m_name;

    CPLSpec         m_titleSpec;
    CPLSpec         m_plotSpec;

    CPLSpec         m_XNumberSpec;
    CPLSpec         m_XLabelSpec;

    CPLSpec         m_YNumberSpec;
    CPLSpec         m_YLabelSpec;

    CPLSpec         m_Y2NumberSpec;
    CPLSpec         m_Y2LabelSpec;

    CPLSpec         m_noteSpec[CPL_MAX_NOTES];
    
    CPLSpec         m_legendSpec;
    CSBoolean       m_legendVertical;
    CSBoolean       m_useLegendFrame;

    CPLSpec         m_crossHairSpec;

    CSFloat32       m_offset;           // pad around plot data [0..1]

    CSBoolean       m_useMajorXGrid;
    CSBoolean       m_useMajorYGrid;

    CSBoolean       m_useMinorXGrid;
    CSBoolean       m_useMinorYGrid;

    CPLColor        m_frameColor;

    CPLColor        m_lineColor[CPL_MAX_COLORS];

// printing info

    CSString        m_units;            // valid values are inch, cm, point
    CSFloat32       m_scaleToPoints;

    CSFloat32       m_pageWidth;        // unrotated
    CSFloat32       m_pageHeight;       // unrotated

    CSFloat32       m_leftOffset;
    CSFloat32       m_rightOffset;
    CSFloat32       m_topOffset;
    CSFloat32       m_bottomOffset;

    CSBoolean       m_useLandscape;
    CSBoolean       m_useColor;

};

#endif   // ifndef CPLStyleSheet_H

