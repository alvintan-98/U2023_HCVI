/*
 *  Copyright © Northwoods Software Corporation, 1995-2002. All Rights
 *  Reserved.
 *
 *  Restricted Rights: Use, duplication, or disclosure by the U.S.
 *  Government is subject to restrictions as set forth in subparagraph
 *  (c) (1) (ii) of DFARS 252.227-7013, or in FAR 52.227-19, or in FAR
 *  52.227-14 Alt. III, as applicable.
 *
 *  This software is proprietary to and embodies the confidential
 *  technology of Northwoods Software Corporation. Possession, use, or
 *  copying of this software and media is authorized only pursuant to a
 *  valid written license from Northwoods or an authorized sublicensor.
 */

// goppline.h : interface of the CGoPolyPolyline class

#ifndef _GOPPLINE_H_
#define _GOPPLINE_H_

#include "godll.h"
#include "goobject.h" 
#include "gostroke.h"

/////////////////////////////////////////////////////////////////////////////
// class CGoPolyPolyline
//

//:draw multiple polyline segments
//This class is derived from CGoStroke and CGoDrawable, so it supports 
//the Stroke's management of points and Drawable's Pen and Brushes. 
//<p>CGoPolyPolyline allows high performance drawing of multiple disjoint 
//line segments.  The StartStroke and FinishStroke of CGoStroke are extended 
//by the addition of MoveTo and LineTo methods.  The drawing of the segments 
//is done with a single call to CDC::PolyPolyline.  (MoveTo and LineTo replace 
//the use of CGoStroke::AddPoint.)

class CLASS_DECL_GODLL CGoPolyPolyline : public CGoStroke
{
    DECLARE_SERIAL_EXTDLL(CGoPolyPolyline)
public:
    CGoPolyPolyline();
    //:Null Constructor
    CGoPolyPolyline(UINT nPenWidth);
    //:Constructor with Pen width
    //!param: nPenWidth - width of Pen
    //!param: nStockBrush - Stock Brush to use use for fill
    virtual ~CGoPolyPolyline();
    //:Destructor
    
/* Implementation */

private:
    BOOL                m_bMoveTo;
    CDWordArray         m_dwSegments;   // array of points in each segment
    BOOL                m_dbgTrace;

/* Operations */

public:
    virtual BOOL DrawObject(CDC* pDC);
    //:Draws the Polygon
    //!param: pDC - the device context to draw to
    virtual CGoObject* Copy() const;
    //:Copy this object


    virtual BOOL PtInObject(CClientDC* pDC, CPoint ptToCheckLP, CPoint ptToCheckDP);
    //:Called from Pick code to determine if point is inside shape.
    //!param: pDC - pointer to a CDC device context 
    //!param: ptToCheckLP - CPoint to check (logical)
    //!param: ptToCheckDP - CPoint to check (pixels)
    virtual void StartStroke();
    //:defines the start of a new set of strokes
    //If  a previous set of lines have been defined, they are deleted.
    virtual void FinishStroke();
    //:tell GO++ that all the points have been added.
    //FinishStroke tells the stroke to compute the bounding rectangle for the strokes
    void MoveTo(CPoint pt);
    //:Pen up motion (no drawing)
    //!param:pt - the x,y location to move Pen to
    void LineTo(CPoint pt);
    //:Pen down motion (draw to point)
    //!param:pt - the x,y location to draw a line to
        
public:
    virtual void Serialize(CArchive& ar);
    //:Serialization support
};

/////////////////////////////////////////////////////////////////////////// 

#endif //  _GOPPLINE_H_
