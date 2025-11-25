
#ifndef CPLVector_H
#define CPLVector_H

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

#include "CSString.h"
#include "CSList.h"
#include "CSTypes.h"
#include "CPLColor.h"
#include <stdio.h>

class CPLVectorImpl;
class CSTokenizer;

static CSUInt32 CPL_ALL_ELEMENTS = 0xfffffff;

typedef CSUInt32   CPLStyle;
typedef CSUInt32   CPLMark;

typedef enum
{
    CPL_FLOAT32,        // data is Y1, Y2, Y3 ...
    CPL_COMPLEX32,      // data is (r1,i1), (r2,i2) ...
    CPL_XY              // data is X1, Y1, X2, Y2, ...
} CPLDataType;

typedef enum
{
    CPL_NO_MARK = 0,
    CPL_FILLED_CIRCLE,
    CPL_SQUARE,
    CPL_DIAMOND,
    CPL_TRIANGLE_UP,
    CPL_CROSS,
    CPL_X,
    CPL_STAR,
    CPL_TRIANGLE_DOWN,
    CPL_CIRCLE,
    CPL_N_MARKS
} CPLMarkEnum;

typedef enum
{
    CPL_NO_LINE = 0,
    CPL_SOLID_LINE,
    CPL_N_STYLES
} CPLStyleEnum;

typedef CSFloat32 (*RescaleFunction)(CSFloat32);

/*======================================================================*
    Credence Plot Library Vector
 *======================================================================*/

class RFTOOLS_LINKSPEC CPLVector : public CSLinkT<CPLVector>
{

public:

/*======================================================================*
    Constructor
 *======================================================================*/
    CPLVector
    (
        const CSChar* name = "Unnamed"     // [in] arbitrary name
    );

/*======================================================================*
    Copy Constructor
    This actually shares the two objects.
    (they both point to the same internal implementation)
 *======================================================================*/
    CPLVector
    (
        const CPLVector& source     // [in] vector to copy from
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~CPLVector();

/*======================================================================*
    Assignment operator
    This actually shares the two objects.
    (they both point to the same internal implementation)
 *======================================================================*/
    CPLVector& operator=
    (
        const CPLVector& source     // [in] vector to copy from
    );

/*======================================================================*
    read access operator (this does NOT use the rescale)
 *======================================================================*/
    CSFloat32 operator[]
    (
        CSUInt32 index              // [in] index of element to retrieve
    ) const;

/*======================================================================*
    write access operator
 *======================================================================*/
    CSFloat32& operator[]
    (
        CSUInt32 index              // [in] index of element for assignment
    );

/*======================================================================*
    Add a rescale function to the list of rescale functions
 *======================================================================*/
    static void AddRescaleFunction
    (
        const CSChar* rescaleFuncName,      // [in] name of funtion (for display)
        const CSChar* rescaledUnits,        // [in] new units (simple converters such as log, should leave this blank
        RescaleFunction pRescaleFunction    // [in] pointer to new function, (or 0 to clear)
    );

/*======================================================================*
    append the data (float32*) to the end of the data
    The total number of elements will be existing+new
 *======================================================================*/
    void AppendData
    (
        const CSFloat32* pData,     // [in] pointer to the data (copied)
        CSUInt32 nElements          // [in] number of elements in the array
    );

/*======================================================================*
    Clear elements of the data to the specified value.
    if (nElements > actualSize) the array will not be resized
 *======================================================================*/
    void ClearData
    (
        CSUInt32 startIndex = 0,    // [in] starting index to set
        CSUInt32 nElements = CPL_ALL_ELEMENTS,  // [in] number of elements to set
        CSFloat32 clearValue = 0    // [in] value to set data to
    );

/*======================================================================*
    compute the min/max
    Values are based on the rescale function
 *======================================================================*/
    void ComputeMinMax();

/*======================================================================*
    Get the color
 *======================================================================*/
    CPLColor GetColor() const;

/*======================================================================*
    Get the nth data item (float32)
    This will use the rescaling function
 *======================================================================*/
    CSFloat32 GetData
    (
        CSUInt32 index              // [in] index of element to retrieve
    ) const;

/*======================================================================*
    Get the data type of the vector
        CPL_FLOAT32
        CPL_COMPLEX32
 *======================================================================*/
    CPLDataType GetDataType() const;

/*======================================================================*
    Get the data type string
    (this is a string which represents the display mode)
    This is useful in pulldown menus, etc.
 *======================================================================*/
    static const CSChar* GetDataTypeString
    (
        CPLDataType datatype         // [in] display mode
    );

/*======================================================================*
    Get the line style
 *======================================================================*/
    CPLStyle GetLineStyle() const;

/*======================================================================*
    Get the line style string
    (this is a string which represents the style)
    This is useful in pulldown menus, etc.
 *======================================================================*/
    static const CSChar* GetLineStyleString
    (
        CPLStyle style                // [in] style
    );

/*======================================================================*
    Get the mark
 *======================================================================*/
    CPLMark GetMark() const;

/*======================================================================*
    Get the mark string (this is a string which represents the mark)
    This is useful in pulldown menus, etc.
 *======================================================================*/
    static const CSChar* GetMarkString
    (
        CPLMark mark                // [in] mark
    );

/*======================================================================*
    Get the mean
 *======================================================================*/
    CSFloat32 GetMean() const;

/*======================================================================*
    Get the name
 *======================================================================*/
    const CSChar* GetName() const;

/*======================================================================*
    Get the number of elements
 *======================================================================*/
    CSUInt32 GetNElements() const;

/*======================================================================*
    Get the number of predefined rescale functions
 *======================================================================*/
    static CSUInt32 GetNRescaleFunctions();

/*======================================================================*
    Get the rescale function name
 *======================================================================*/
    const CSChar* GetRescaleFuncName() const;

/*======================================================================*
    Get the index'th predefined rescale function name
 *======================================================================*/
    static const CSChar* GetRescaleFuncName
    (
        CSUInt32 index
    );

/*======================================================================*
    Get the index'th predefined rescale functions
 *======================================================================*/
    RescaleFunction GetRescaleFunction() const;

/*======================================================================*
    Get the index'th predefined rescale functions
 *======================================================================*/
    static RescaleFunction GetRescaleFunction
    (
        CSUInt32 index
    );

/*======================================================================*
    Get the index of the current rescale function (0=none)
 *======================================================================*/
    CSUInt32 GetCurrentRescaleIndex() const;

/*======================================================================*
    Get the index of the current rescale function (0=none)
 *======================================================================*/
    static CSUInt32 GetRescaleIndex
    (
        const CSChar* funcName
    );

/*======================================================================*
    Get the rescale units
 *======================================================================*/
    const CSChar* GetRescaledUnits() const;

/*======================================================================*
    Get the rescale units for the index'th predefined rescale functions
 *======================================================================*/
    static const CSChar* GetRescaledUnits
    (
        CSUInt32 index
    );

/*======================================================================*
    Get the StdDeviation
 *======================================================================*/
    CSFloat32 GetStdDeviation() const;

/*======================================================================*
    Get the units
    (This returns the current units, based on rescale or not rescaled)
 *======================================================================*/
    const CSChar* GetUnits() const;

/*======================================================================*
    Get the unscaled units
 *======================================================================*/
    const CSChar* GetUnscaledUnits() const;

/*======================================================================*
    Get the nth X value
    This takes into account whether the data is real or complex
    (e.g. if you get y values for index 0 and 1 for a CPL_COMPLEX
     [that is the first real and imaginary], then GetX(0) and GetX(1)
     will return the same value. If the data is CPL_FLOAT32, then
    GetX(0), and GetX(1) will return different answers)
 *======================================================================*/
    CSFloat64 GetX
    (
        CSUInt32 index              // [in] index of element to retrieve
    ) const;

/*======================================================================*
    Get the XDelta
 *======================================================================*/
    CSFloat64 GetXDelta() const;

/*======================================================================*
    Get the XMax
 *======================================================================*/
    CSFloat64 GetXMax() const;

/*======================================================================*
    Get the XMin
 *======================================================================*/
    CSFloat64 GetXMin() const;

/*======================================================================*
    Get the nth Y value
    This takes into account whether the data is real or complex
    Rescale is used on these values
 *======================================================================*/
    CSFloat64 GetY
    (
        CSUInt32 index              // [in] index of element to retrieve
    ) const;

/*======================================================================*
    Get the YLabel
    This is based on the name, and the current units
 *======================================================================*/
    const CSChar* GetYLabel() const;

/*======================================================================*
    Get the YMax
 *======================================================================*/
    CSFloat64 GetYMax() const;

/*======================================================================*
    Get the YMin
 *======================================================================*/
    CSFloat64 GetYMin() const;

/*======================================================================*
    Insert the data (float32*) into a subset of the data
    (The new data MUST fit within the existing data)
 *======================================================================*/
    void InsertData
    (
        const CSFloat32* pData,     // [in] pointer to the data (copied)
        CSUInt32 nElements,         // [in] number of elements in the array
        CSUInt32 insertIndex        // [in] starting index of where to insert
    );

/*======================================================================*
    returns true if the two objects share the same data
 *======================================================================*/
    int IsSharedWith
    (
        const CPLVector& vector
    );

/*======================================================================*
    load from a file
 *======================================================================*/
    void Load
    (
        CSTokenizer& tkz
    );

/*======================================================================*
    resize the vector to the specified number of elements
    This does not destroy data inside of nElements
 *======================================================================*/
    void Resize
    (
        CSUInt32 nElements          // [in] new length of the vector
    );

/*======================================================================*
    save to a file
 *======================================================================*/
    void Save
    (
        FILE* fp,                   // [in] file to write to
        CSString indent="",         // [in] indent level
        CSBoolean IsYVector = true
    ) const;

/*======================================================================*
    Set the color
 *======================================================================*/
    void SetColor
    (
        CPLColor color              // [in] color for the vector
    );

/*======================================================================*
    Set the data (float32*)
    The XMin and XDelta define the X axis
    The passed data is the Y data
    For a single vector, X is the spacing of the data
 *======================================================================*/
    void SetData
    (
        const CSFloat32* pData,     // [in] pointer to the data (copied)
        CSUInt32 nElements,         // [in] number of elements in the array
        CSFloat64 XMin = 1,         // [in] first value on X
        CSFloat64 XDelta = 1        // [in] delta (spacing) on X
    );

/*======================================================================*
    Set the data type of the vector
    The vector is interpreted as CPL_FLOAT32 or CPL_COMPLEX32
 *======================================================================*/
    void SetDataType
    (
        CPLDataType dataType        // [in] type of the data
    );

/*======================================================================*
    Set the line style
 *======================================================================*/
    void SetLineStyle
    (
        CPLStyle style              // [in] style for the vector
    );

/*======================================================================*
    Set the mark
 *======================================================================*/
    void SetMark
    (
        CPLMark mark                // [in] mark for the vector
    );

/*======================================================================*
    Set the name
 *======================================================================*/
    void SetName
    (
        const CSChar* name          // [in] arbitrary name
    );

/*======================================================================*
    Set the rescaling function
 *======================================================================*/
    void SetRescaleFunction
    (
        const CSChar* rescaleFuncName,      // [in] name of funtion (for display)
        const CSChar* rescaledUnits,        // [in] new units (simple converters such as log, should leave this blank
        RescaleFunction pRescaleFunction    // [in] pointer to new function, (or 0 to clear)
    );

/*======================================================================*
    Set the rescaling function
    The name must be in the current set of functions,
    else an error is thrown
 *======================================================================*/
    void SetRescaleFunction
    (
        const CSChar* rescaleFuncName       // [in] name of funtion (for display)
    );

/*======================================================================*
    Set the units
 *======================================================================*/
    void SetUnits
    (
        const CSChar* units         // [in] units
    );

/*======================================================================*
    Set the XMin
 *======================================================================*/
    void SetXMin
    (
        CSFloat64 XMin              // [in] minimum (starting X value)
    );

/*======================================================================*
    Set the XDelta
 *======================================================================*/
    void SetXDelta
    (
        CSFloat64 XDelta            // [in] delta between xvalues
    );

private:

    CPLVectorImpl*   m_pImpl;

/*======================================================================*
    Recompute what the Y Label should be
 *======================================================================*/
    void ComputeYLabel();

};

#endif   // ifndef CPLVector_H




