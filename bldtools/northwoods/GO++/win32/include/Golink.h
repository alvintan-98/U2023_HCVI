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

// golink.h : interface of the CGoLink class

#ifndef _GOLINK_H_
#define _GOLINK_H_

#include "godll.h"
#include "goobject.h" 
#include "gostroke.h"

class CStroke;
class CGoPort;

/////////////////////////////////////////////////////////////////////////////
// class CGoLink
//

//: links two CGoPort objects
//The constructor is called with two ports that define the endpoints of 
//the stroke that is created. Deleting either of these ports will cause 
//the Link to be deleted. The constructor calls AddLink on both Ports so 
//that the Ports know that this Link is now attached to them.
//<p>The "resize" behavior of a link is to disconnect the link 
//and go back into link creation mode.

class CLASS_DECL_GODLL CGoLink : public CGoStroke
{
    DECLARE_SERIAL_EXTDLL(CGoLink)
public:
    CGoLink();
    //:Constructor
    CGoLink(CGoPort* pFrom, CGoPort* pTo);
    //:Constructor
    virtual ~CGoLink();
    //:Destructor
    virtual BOOL DrawObject(CDC* pDC);
    //:Draws the link with the current Pen and Highlight settings
    
    void SetArrowHeads (BOOL bFrom, BOOL bTo);
    //: Enables Arrowheads on either end of link
    BOOL GetArrowHeadFrom() {return m_bArrowFrom;}
    //:returns state of Arrowhead on from port
    BOOL GetArrowHeadTo()   {return m_bArrowTo;}
    //:returns state of Arrowhead on to port
    virtual CPoint GetArrowToEndPt();
    //:defines tip of arrowhead on the "to" port
	virtual CPoint GetArrowToAnchorPt();
    //:defines point along the line of arrowhead on the "to" port
	virtual CPoint GetArrowFromEndPt();
    //:defines tip of arrowhead on the "from" port
	virtual CPoint GetArrowFromAnchorPt();
    //:defines point along the line of arrowhead on the "from" port
	virtual void DrawArrowHead(CDC* pDC, CPoint prevPt, CPoint endPt);
    //:overridable to draw the arrowhead
    CGoPort* GetFromPort() {return m_pFrom;}
    //:returns the "From" port
    CGoPort* GetToPort() {return m_pTo;}
    //:returns the "To" port

/* Attributes */

public:

    static int MinLinkSegment;  
    //: minimum length of initial/final link segment
    static int MaxLinkSegment;  
    //: maximum length of initial/final link segment
    static int CalcLinkSegment; 
    //: divisor to calculate initial/final link segment
	static int ArrowheadSize;	
	//  size of arrowhead

/* Implementation */

protected:
    CGoPort*    m_pFrom;            // Link from this object...
    CGoPort*    m_pTo;              // to this object
private:
    BOOL        m_bArrowFrom;       // arrowhead on from port
    BOOL        m_bArrowTo;         // arrowhead on to port
    
/* Operations */
public:

    virtual void GainedSelection(CGoSelection* pSelection);
    //:gained selection override
    virtual void LostSelection(CGoSelection* pSelection);
    //:lost selection override
    virtual BOOL HandleResizing(CClientDC* pDC, CGoView* pView, CRect* pRect, CPoint pPoint, 
        int nHandleHit, int nEvent, 
        int nMinWidth = MIN_OBJECT_ON_RESIZE, int nMinHeight = MIN_OBJECT_ON_RESIZE);  
    //:handle resizing override
                                                          
    virtual void AutoStroke();
    //:defines the path of the stroke from Port to Port. 
    //AutoStroke can be overridden to replace the default link appearance algorithm.
    virtual void FinishStroke();
    //:completes the path of the stroke
    
/* communication with Port events*/

    virtual void PortChange();      
    //:called by the port when the port object has been moved or resized. 
    //The default implementation simply calls AutoStroke.
    virtual void PortMarkedDelete();
    //:called when either Port is deleted
    
/* Helper functions */
protected:

    void CalculateFilledArrowhead(int x0, int y0, int x1, int y1, int t, LPPOINT head);
    //:helper routine to compute arrowhead points
    float Distance(int x1,int y1, int x2, int y2);
    //:helper routine to compute arrowhead points
    int Round(double x);
    //:helper routine to compute arrowhead points
    virtual int GetFirstPickPoint();
    //:override to change pickable segments
    virtual int GetLastPickPoint();
    //:override to change pickable segments
    virtual void Unlink();
    //:Called when link is "Unlinked" during a "resize" operation.

public:
    virtual void Serialize(CArchive& ar);
    //:Serialization support

private:
	static BOOL intersect(CPoint pt1, CPoint pt2, CPoint& ptX, int x1,int y1, int x2,int y2);

public:
	static int GetArrowheadSize() {return ArrowheadSize;}
	static void SetArrowheadSize(int nSize) {ArrowheadSize = nSize;}

};


/////////////////////////////////////////////////////////////////////////// 

#endif //  _GOLINK_H_
