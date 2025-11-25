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

// gotext.h : interface of the CGoText class

#ifndef _GOTEXT_H_
#define _GOTEXT_H_

#include "godll.h"
#include "goobject.h"

class CGoTextEdit;  // forward declaration
class CGoView;

// CGoText defaults

/////////////////////////////////////////////////////////////////////////////
// class CGoText
//

//:draws a text string, with in-place editing

class CLASS_DECL_GODLL CGoText : public CGoObject
{
    friend class CGoTextEdit;

    DECLARE_SERIAL_EXTDLL(CGoText)
public:
    CGoText();
    //:Constructor
    CGoText(CPoint location, CSize size, LPCTSTR pString, 
            LPCTSTR pFaceName = DefaultFaceName,
            int nWeight = FW_NORMAL, BOOL bUnderline = FALSE, 
            BOOL bItalic = FALSE, int nAlignment = TextTopLeft, 
            BOOL bMultiLine = FALSE, BOOL bEditable = FALSE);
    //:Constructor
    //!param:location - a CPoint that defines the top left
    //!param:size - a CSize that defines the size
    //!param:pString - the string for the text object 
    //!param:pFaceName - the font facename [default = Arial]
    //!param:nWeight - the font weight [default = FW_NORMAL]
    //!param:bUnderline - underline [default = FALSE]
    //!param:bItalic - italic [default = FALSE] 
    //!param:nAlignment - alignment [default = TextTopLeft] 
    //!param:bMultiLine - multiline [default = FALSE]
    //!param:bEditable - editable in place [default = FALSE]
    //Text defines the bounding box differently than standard GO++ objects.  For single line text items, 
    //the height of the box implies the width, so the size parameter is passed with a size.cx of 0.  
    //For multiline text, the size.cx can either be 0 or non-zero.  If non-zero, this is the wrap width
    // of the text object.  The size.cy is the height of 1 line, whether the text is single line 
    //or multiline.

    virtual ~CGoText();
    //:Destructor

    static CString DefaultFaceName;
    //:Default face name (Arial)
    virtual CGoObject* Copy() const;
    //: create a copy of this

/* Attributes */

public:

/* Implementation */

private:

    CString m_sString;          // (archived) string to draw

// font characteristics

    int     m_nWeight;          // (archived) weight
    int     m_nHeightLine;      // (archived) Height of one line
    int     m_nWidthLine;       // (archived) Width of one line
    int     m_nAlignment;       // (archived) alignment
    WORD    m_wTextFlags;       // Boolean flags (see flags below)
    int     m_nEscapement;
   
enum textFlags              //  flags
{
    flagUnderline          = 0x01,         // (archived) underline text
    flagItalic             = 0x02,         // (archived) italic text
    flagMultiLine          = 0x04,         // (archived) multi-line field
    flagEditable           = 0x08,         // (archived) editable text
    flagIgnoreGeometryChange = 0x10        // (not archived)
}; 

    CString m_sFaceName;        // (archived) facename
    COLORREF m_clrText;         // (archived) default is black
    COLORREF m_clrBack;         // (archived) default is white
    int     m_nBkMode;          // (archived) use the Windows default
    
    CGoTextEdit*    m_pTextEdit;    // (not archived) pointer to dynamically created edit field
    CFont*  m_pFontEditText;    // (not archived) pointer to font for edit field
    LOGFONT m_FontLOGFONT;      // (not archived)
    CGoView* m_pEditView;       // (not archived) pointer to view for edit field
    
	static	int m_nScaleNoDraw;
	static	int m_nScaleFakeDraw;

// Operations
public:

// overrides of CGoObject members

    virtual BOOL DrawObject(CDC* pDC);
    //: Draws the rectangle with the current Pen and Brush settings
    //!param: pDC - pointer to a CDC device context 
    //this method is called by the View to update the screen when needed.

    virtual void GeometryChange(CRect* pRectPrevious);      
    //:Internal method - called when object moved/resized

    virtual void GainedSelection(CGoSelection* pSelection);
    //:Internal method - handles selection events
    virtual void LostSelection(CGoSelection* pSelection);
    //:Internal method - handles selection events
    virtual BOOL DoLButtonDblClk(UINT nFlags, CPoint pointDP, CPoint pointLP, CClientDC* pDC, CGoView* pView);
    //:Double click - starts an edit of an editable text object
    
    virtual BOOL HandleResizing(CClientDC* pDC, CGoView* pView, CRect* pRect, CPoint pPoint, 
        int nHandleHit, int nEvent, 
        int nMinWidth = MIN_OBJECT_ON_RESIZE, int nMinHeight = MIN_OBJECT_ON_RESIZE);   
    //:Internal method - handles resizing events

    virtual void SetSize(CSize size);
    //:sets the size
    //!param: size - CSize with width and height
    //SetSize obeys the text alignment and grows/shrinks the text in the appropriate direction
	virtual void SetSize(int cx, int cy);       // width, height in "int" form
    //:sets the size
    //!param: cx - width
    //!param: cy - height
    //SetSize obeys the text alignment and grows/shrinks the text in the appropriate direction
    
    virtual CPoint GetLocation();
    //:returns the TextTopLeft, TextTopMidle or TextTopRight point
    //return value depends on the text alignment attribute
    virtual void SetLocation(int x, int y);
    //:sets a new position for the TextTopLeft, TextTopMidle or TextTopRight point
    //placement depends on the text alignment attribute

/* CGoText Specific members */

    virtual int SetLineHeight(int nHeight);
    //:set the height of one line of text
    //!param: nHeight - the height (in logical coordinates, not font points)
    virtual int GetLineHeight() {return m_nHeightLine;}
    //:get the height of one line of text

    virtual int SetLineWidth(int nWidth);
    //:set the width of one line of text in a multiline text object
    //!param: nWidth - the height (in logical coordinates)
    virtual int GetLineWidth() {return m_nWidthLine;}
    //:get the width of one line of text in a multiline text object
    
    virtual void SetWeight(int nWeight);
    //:set the font width (Windows FW_ constants)
    //!param:nWeight - the font weight [default = FW_NORMAL]
    virtual int GetWeight() {return m_nWeight;}
    //:return the font width (Windows FW_ constants)

    virtual void SetAlignment(int nAlignment) {m_nAlignment = nAlignment;}
    //:set the text alignment (TextTopLeft, TextTopMiddle, or TextTopRight from go.h)
    virtual int GetAlignment() {return m_nAlignment;}
    //:get the text alignment (TextTopLeft, TextTopMiddle, or TextTopRight from go.h) 

    void SetUnderline(BOOL bFlag);
    //:set the underline attribute
    //!param:bFlag - underline flag
    const BOOL IsUnderline() const {return ((m_wTextFlags & flagUnderline) != 0);}
    //:get the current underline flag
 
    void SetItalic(BOOL bFlag);
    //:set the italic attribute
     //!param:bFlag - italic flag 
   const BOOL IsItalic() const {return ((m_wTextFlags & flagItalic) != 0);}
    //:get the current italic flag

    // Can not change Multiline attribute
    const BOOL IsMultiLine() const {return ((m_wTextFlags & flagMultiLine) != 0);}
    //:get the current multiline flag

    void SetEditable(BOOL bFlag);
    //:get the editable flag
    //!param:bEditable - editable in place [default = FALSE]
    const BOOL IsEditable() const {return ((m_wTextFlags & flagEditable) != 0);}
    //:get the current editable flag
    
    virtual void SetFaceName(const CString& pName);
    //:set the current font facename
    //!param:pName - the font facename 
    virtual const CString& GetFaceName() {return m_sFaceName; }
    //:get the current font facename

    virtual void SetString(const CString& pString);
    //:set the text string to display
    //!param:pString - the string for the text object 
    virtual const CString& GetString() {return m_sString; }
    //:set the current text string

    void SetBkMode(int nBkMode);
    //:set the background mode (transparent or opaque)
    //!param:nBkMode - OPAQUE or TRANSPARENT
    int GetBkMode() {return m_nBkMode;}
    //:get the background mode
    
    void SetTextColor(COLORREF color);
    //:set the foreground color of the text
    //!param: color - e.g. RGB(255,255,255)
    COLORREF GetTextColor() {return m_clrText;}
    //:returns the current foreground color
    void SetBkColor(COLORREF color);
    //:set the background color of the text
    //!param: color - e.g. RGB(255,255,255)
    COLORREF GetBkColor() {return m_clrBack;}
    //:returns the current background color

    void SetEscapement(int nEscapement);
    //:NOT SUPPORTED rotate TrueType fonts at any angle
    //!param:nEscapement - Specifies the angle, in tenths of degrees 
    //support for escapement is started, but not done.  In particular, the bounding box
    // of the rotated text is not computed correctly.
    int GetEscapement() {return m_nEscapement;}
    //:returns the text angle, in tenths of degrees

    virtual void DoStartEdit(CGoView* pView, CPoint ptCursorSP);
    //:call this method to put the text object into edit in place mode
    virtual void DoEndEdit(CGoView* pView = NULL);
    //:call this method to end edit in place mode

#ifdef _DEBUG
    virtual void AssertValid() const;
    //:Debug method
    virtual void Dump(CDumpContext& dc) const;
    //:Debug method
#endif

/* Helper functions */

protected:
    virtual void PrepareLogfont(LOGFONT& lf);       
    //: allows overriding of LOGFONT setup
    //!param: lf - a LOGFONT structure
    BOOL Measure(CDC* pDC);                         // Calculate size
    //:Internal method - computes the bounding rectangle of the text
    BOOL Measure();                                 // Calculate size
    //:Internal method - computes the bounding rectangle of the text
    void MeasureAndUpdateHandles();                 // Call Measure and reset Selection Handles
    //:Internal method - computes the bounding rectangle of the text

    void SetMultiLine(BOOL bFlag);
    //:NOT SUPPORTED

private:
    void Init (LPCTSTR pString, LPCTSTR pFaceName, int nWeight, BOOL bUnderline, 
        BOOL bItalic, int nAlignment, BOOL bMultiLine, BOOL bEditable);
    void SetIgnoreGeometryChange(BOOL bFlag);
    const BOOL IsIgnoreGeometryChange() const {return ((m_wTextFlags & flagIgnoreGeometryChange) != 0);}
                    
public:
    virtual void Serialize(CArchive& ar);
    //:Serialization support
    //!param: ar - the CArchive pointer
};

#endif //  _GOTEXT_H_
