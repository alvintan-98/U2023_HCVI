
#ifndef CPLPlot_H
#define CPLPlot_H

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
#include "CSList.h"
#include <stdio.h>

class CPLPlot;
class CPLPlotImpl;
class CPLStyleSheet;
class CPLVector;
class CSTokenizer;


typedef CSListT<CPLPlot> CPLPlotList;

typedef enum
{
    CPL_MODE_AUTO,      // screen will adjust each time data is drawn
    CPL_MODE_GROW,      // screen will increase monotonically, as data changes
    CPL_MODE_FIXED      // screen is fixed based on the XMin/XMax, etc
} CPLSetMode;

typedef enum 
{
    CPL_PLOT_VECTOR = 0,
    CPL_PLOT_SMITH,
    CPL_PLOT_HISTOGRAM
} CPLPlotType;


/*======================================================================*
    Credence Plot Library (CPL) Plot
    General purpose plotting object
 *======================================================================*/
class RFTOOLS_LINKSPEC CPLPlot : public CSLinkT<CPLPlot>
{

public:

/*======================================================================*
    Constructor
 *======================================================================*/
    CPLPlot
    (
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~CPLPlot();

/*======================================================================*
    Add a vector to the list of Y vectors
 *======================================================================*/
    void AddYVector
    (
        CPLVector* pVector
    );

/*======================================================================*
    set up the YMin/Max XMin/Max
 *======================================================================*/
    void AdjustMinMaxAsNecessary();

/*======================================================================*
    Get the name (this can be a dotted name)
 *======================================================================*/
    const CSChar* GetName() const;

/*======================================================================*
    Get the specified note
    Note numbers are 0 .. CPL_MAX_NOTES-1
 *======================================================================*/
    const CSChar* GetNote
    (
        CSUInt32 noteIndex
    ) const;

/*======================================================================*
    Gets the number of Y vectors
 *======================================================================*/
    CSUInt32 GetNumYVectors() const;

/*======================================================================*
    Get the plot type
        CPL_PLOT_VECTOR
        CPL_PLOT_SMITH
 *======================================================================*/
    CPLPlotType GetPlotType() const;

/*======================================================================*
    Returns true if legend is turned on
 *======================================================================*/
    CSBoolean GetShowLegend() const;

/*======================================================================*
    Get the current style sheet
 *======================================================================*/
    CPLStyleSheet& GetStyleSheet();

/*======================================================================*
    Get the current Title
 *======================================================================*/
    const CSChar* GetTitle() const;

/*======================================================================*
    Get the arbitrary user data
 *======================================================================*/
    CSUInt32 GetUserData() const;

/*======================================================================*
    Get the current XDelta
 *======================================================================*/
    CSFloat64 GetXDelta() const;

/*======================================================================*
    Get the current X Label
 *======================================================================*/
    const CSChar* GetXLabel() const;

/*======================================================================*
    Get the current XStart (first line on the plot)
 *======================================================================*/
    CSFloat64 GetXStart() const;

/*======================================================================*
    Get the current XMax
 *======================================================================*/
    CSFloat64 GetXMax() const;

/*======================================================================*
    Get the current X Vector
    This can return NULL
 *======================================================================*/
    CPLVector* GetXVector() const;
    
/*======================================================================*
    Get the XMax mode
 *======================================================================*/
    CPLSetMode GetXMaxMode() const;

/*======================================================================*
    Get the current XMin
 *======================================================================*/
    CSFloat64 GetXMin() const;

/*======================================================================*
    Get the XMin mode
 *======================================================================*/
    CPLSetMode GetXMinMode() const;

/*======================================================================*
    Get the current YDelta
 *======================================================================*/
    CSFloat64 GetYDelta() const;

/*======================================================================*
    Get the current Y Label
 *======================================================================*/
    const CSChar* GetYLabel() const;

/*======================================================================*
    Get the current YStart (first line on the plot)
 *======================================================================*/
    CSFloat64 GetYStart() const;

/*======================================================================*
    Get the current YMax
 *======================================================================*/
    CSFloat64 GetYMax() const;

/*======================================================================*
    Get the YMax mode
 *======================================================================*/
    CPLSetMode GetYMaxMode() const;

/*======================================================================*
    Get the current YMin
 *======================================================================*/
    CSFloat64 GetYMin() const;

/*======================================================================*
    Get the YMin mode
 *======================================================================*/
    CPLSetMode GetYMinMode() const;

/*======================================================================*
    Get the Y Vector by index.
    This can return NULL
 *======================================================================*/
    CPLVector* GetYVector
    (
        CSUInt32 index          // [in] 0 .. GetNYVectors()
    ) const;

/*======================================================================*
    Get the Y Vector by name.
    This can return NULL
 *======================================================================*/
    CPLVector* GetYVector
    (
        const CSChar*   name    // [in] Name of vector to find
    ) const;

/*======================================================================*
    Get the current Y2Delta
 *======================================================================*/
    CSFloat64 GetY2Delta() const;

/*======================================================================*
    Get the current Y2 Label
 *======================================================================*/
    const CSChar* GetY2Label() const;

/*======================================================================*
    Get the current Y2Start (first line on the plot)
 *======================================================================*/
    CSFloat64 GetY2Start() const;

/*======================================================================*
    Get the current Y2Max
 *======================================================================*/
    CSFloat64 GetY2Max() const;

/*======================================================================*
    Get the Y2Max mode
 *======================================================================*/
    CPLSetMode GetY2MaxMode() const;

/*======================================================================*
    Get the current Y2Min
 *======================================================================*/
    CSFloat64 GetY2Min() const;

/*======================================================================*
    Get the YMin mode
 *======================================================================*/
    CPLSetMode GetY2MinMode() const;

/*======================================================================*
    Get the current X Vector
    This can return NULL
 *======================================================================*/
    CPLVector* GetY2Vector() const;

/*======================================================================*
    Load a file containing zero or more plots
    Store the in the passed in list
 *======================================================================*/
    static void Load
    (
        const CSChar* filename,     // [in] name of file to load
        CPLPlotList& list           // [out] list to load into
    );

/*======================================================================*
    Load a plot
 *======================================================================*/
    void Load
    (
        CSTokenizer& tkz            // [in, out] tokenizer to load from
    );

/*======================================================================*
    Print
 *======================================================================*/
    void Print();

/*======================================================================*
    Remove the one and only X Vector
 *======================================================================*/
    void RemoveXVector();

/*======================================================================*
    Removes a vector from the list of Y vectors.
 *======================================================================*/
    void RemoveYVector
    (
        CPLVector* pVector
    );

/*======================================================================*
    Remove the one and only Y2 Vector
 *======================================================================*/
    void RemoveY2Vector();

/*======================================================================*
    Removes all Y vectors from the list of Y vectors.
 *======================================================================*/
    void RemoveAllYVectors();

/*======================================================================*
    Reset the line colors based on the currect style sheet
 *======================================================================*/
    void ResetColors();

/*======================================================================*
    Reset the XMin/XMax
 *======================================================================*/
    void ResetXMinMax();

/*======================================================================*
    Reset the XMin
 *======================================================================*/
    void ResetXMin();

/*======================================================================*
    Reset the XMax
 *======================================================================*/
    void ResetXMax();

/*======================================================================*
    Reset the YMin/YMax
 *======================================================================*/
    void ResetYMinMax();

/*======================================================================*
    Reset the YMin
 *======================================================================*/
    void ResetYMin();

/*======================================================================*
    Reset the XMax
 *======================================================================*/
    void ResetYMax();

/*======================================================================*
    Reset the Y2Min/YMax
 *======================================================================*/
    void ResetY2MinMax();

/*======================================================================*
    Reset the Y2Min
 *======================================================================*/
    void ResetY2Min();

/*======================================================================*
    Reset the X2Max
 *======================================================================*/
    void ResetY2Max();

/*======================================================================*
    Save a file containing zero or more plots
 *======================================================================*/
    static void Save
    (
        const CSChar* filename,
        CPLPlotList& list
    );

/*======================================================================*
    Save a single plot
 *======================================================================*/
    void Save
    (
        FILE* fp
    );

/*======================================================================*
    Save a file containing one plots
    File is written in AWAV format
 *======================================================================*/
    void SaveAWAV
    (
        const CSChar* filename
    );

/*======================================================================*
    Save a file containing one plots
    File is written in Excel CSV format
 *======================================================================*/
    void SaveCSV
    (
        const CSChar* filename
    );

/*======================================================================*
    Set the name (this can be a dotted name)
 *======================================================================*/
    void SetName
    (
        const CSChar* name
    );

/*======================================================================*
    Set the specified note
    Note numbers are 0 .. CPL_MAX_NOTES-1
 *======================================================================*/
    void SetNote
    (
        CSUInt32 noteIndex,
        const CSChar* note
    );

/*======================================================================*
    Set the plot type
        CPL_PLOT_VECTOR
        CPL_PLOT_SMITH
 *======================================================================*/
    void SetPlotType
    (
        CPLPlotType plotType    // [in] type of plot (see enum)
    );

/*======================================================================*
    Set the specified style sheet
    This COPIES the style sheet, so the caller still owns the original
 *======================================================================*/
    void SetStyleSheet
    (
        const CPLStyleSheet* pStyleSheet     // [in] style sheet to copy from
    );

/*======================================================================*
    Set the plot title
 *======================================================================*/
    virtual void SetTitle
    (
        const CSChar* title     // [in] new title to set
    );

/*======================================================================*
    Set the arbitrary user data
 *======================================================================*/
    void SetUserData
    (
        CSUInt32 data
    );

/*======================================================================*
    Set the X Label
 *======================================================================*/
    void SetXLabel
    (
        const CSChar* xLabel
    );

/*======================================================================*
    Set the XMax
    This is the maximum value which is displayed along the X axis
    This fixes the XMax, so that even if the data changes, the XMax will stay
 *======================================================================*/
    void SetXMax
    (
        CSFloat64 xMax
    );

/*======================================================================*
    Set the XMax mode
    This can be:
        CPL_MODE_AUTO,      // screen will adjust each time data is drawn
        CPL_MODE_GROW,      // screen will increase monotonically, as data changes
        CPL_MODE_FIXED      // screen is fixed based on the XMin/XMax, etc
 *======================================================================*/
    void SetXMaxMode
    (
        CPLSetMode mode         // [in] how XMax is handled
    );

/*======================================================================*
    Set the XMin
    This is the minimum value which is displayed along the x axis
    This fixes the XMin, so that even if the data changes, the XMin will stay
 *======================================================================*/
    void SetXMin
    (
        CSFloat64 xMin
    );

/*======================================================================*
    Set the XMax and min
    If your are going to change the min and the max,
    then you should call this function.
    Changing them separately may lead to bad results
 *======================================================================*/
    void SetXMinMax
    (
        CSFloat64 xMin,
        CSFloat64 xMax
    );

/*======================================================================*
    Set the XMin mode
    This can be:
        CPL_MODE_AUTO,      // screen will adjust each time data is drawn
        CPL_MODE_GROW,      // screen will increase monotonically, as data changes
        CPL_MODE_FIXED      // screen is fixed based on the XMin/XMax, etc
 *======================================================================*/
    void SetXMinMode
    (
        CPLSetMode mode         // [in] how XMin is handled
    );

/*======================================================================*
    Set the XVector (there can be only one)
    Set to NULL to remove
 *======================================================================*/
    void SetXVector
    (
        CPLVector* pVector
    );

/*======================================================================*
    Set the Y2Vector (there can be only one)
    This is on the right hand side
    Set to NULL to remove
 *======================================================================*/
    void SetY2Vector
    (
        CPLVector* pVector
    );

/*======================================================================*
    Set the Y Label
 *======================================================================*/
    void SetYLabel
    (
        const CSChar* xLabel
    );

/*======================================================================*
    Set the YMax
    This is the maximum value which is displayed along the Y axis
    This fixes the YMax, so that even if the data changes, the Ymax will stay
 *======================================================================*/
    void SetYMax
    (
        CSFloat64 YMax
    );

/*======================================================================*
    Set the YMax mode
    This can be:
        CPL_MODE_AUTO,      // screen will adjust each time data is drawn
        CPL_MODE_GROW,      // screen will increase monotonically, as data changes
        CPL_MODE_FIXED      // screen is fixed based on the XMin/XMax, etc
 *======================================================================*/
    void SetYMaxMode
    (
        CPLSetMode mode         // [in] how XMin is handled
    );

/*======================================================================*
    Set the YMin
    This is the minimum value which is displayed along the Y axis
    This fixes the YMin, so that even if the data changes, the YMin will stay
 *======================================================================*/
    void SetYMin
    (
        CSFloat64 YMin
    );

/*======================================================================*
    Set the YMax and min
    If your are going to change the min and the max,
    then you should call this function.
    Changing them separately may lead to bad results
 *======================================================================*/
    void SetYMinMax
    (
        CSFloat64 yMin,
        CSFloat64 yMax
    );

/*======================================================================*
    Set the YMin mode
    This can be:
        CPL_MODE_AUTO,      // screen will adjust each time data is drawn
        CPL_MODE_GROW,      // screen will increase monotonically, as data changes
        CPL_MODE_FIXED      // screen is fixed based on the XMin/XMax, etc
 *======================================================================*/
    void SetYMinMode
    (
        CPLSetMode mode         // [in] how XMin is handled
    );

/*======================================================================*
    Set the Y2 Label
    This is the Y label on the right hand side
 *======================================================================*/
    void SetY2Label
    (
        const CSChar* xLabel
    );

/*======================================================================*
    Set the Y2Max
    This is the maximum value which is displayed along the Y2 axis
    This fixes the Y2Max, so that even if the data changes, the Ymax will stay
 *======================================================================*/
    void SetY2Max
    (
        CSFloat64 Y2Max
    );

/*======================================================================*
    Set the Y2Max mode
    This can be:
        CPL_MODE_AUTO,      // screen will adjust each time data is drawn
        CPL_MODE_GROW,      // screen will increase monotonically, as data changes
        CPL_MODE_FIXED      // screen is fixed based on the XMin/XMax, etc
 *======================================================================*/
    void SetY2MaxMode
    (
        CPLSetMode mode         // [in] how XMin is handled
    );

/*======================================================================*
    Set the Y2Min
    This is the minimum value which is displayed along the Y axis
    This fixes the YMin, so that even if the data changes, the YMin will stay
 *======================================================================*/
    void SetY2Min
    (
        CSFloat64 YMin
    );

/*======================================================================*
    Set the Y2Min mode
    This can be:
        CPL_MODE_AUTO,      // screen will adjust each time data is drawn
        CPL_MODE_GROW,      // screen will increase monotonically, as data changes
        CPL_MODE_FIXED      // screen is fixed based on the XMin/XMax, etc
 *======================================================================*/
    void SetY2MinMode
    (
        CPLSetMode mode         // [in] how XMin is handled
    );

/*======================================================================*
    Turn the legend display on/off
 *======================================================================*/
    void ShowLegend
    (
        CSBoolean showIt = true // [in] true to turn legend on
    );

private:

    CPLPlotImpl*    m_pImpl;

    friend class CPLPlotImpl;

};

#endif   // ifndef CPLPlot_H

