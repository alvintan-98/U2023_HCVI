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

// GoRuler.h : interface of the CGoRuler class

#ifndef _GORULER_H_
#define _GORULER_H_

#include "godll.h"
#include "gorect.h"

/////////////////////////////////////////////////////////////////////////////
// class CGoRuler
//

class CLASS_DECL_GODLL CGoRuler : public CGoRectangle
{
    DECLARE_SERIAL_EXTDLL(CGoRuler)
public:
    CGoRuler();
    CGoRuler(CRect* pRect);
    CGoRuler(CPoint location, CSize size);
    virtual ~CGoRuler();
    virtual BOOL DoLButtonDblClk(UINT nFlags, CPoint pointDP, CPoint pointLP, CClientDC* pDC, CGoView* pView);

protected:
    virtual CGoObject* Copy() const;    // create a copy of this
    void Init();

// Attributes

public:

    void    SetFont(const CString& sFont);
    CString GetFont() {return m_sFont;}
    void    SetScale(int nScale);
    int     GetScale() {return m_nScale;}
    void    SetRulerColor(COLORREF rgb);
    COLORREF GetRulerColor() {return m_rgbBrush;}
    void    SetPenColor(COLORREF rgb);
    COLORREF GetPenColor() {return m_rgbPen;}
    void    SetAdvertisement(const CString& sAdvert);
    CString GetAdvertisement() {return m_sAdvert;}

// Implementation

protected:

   CString      m_sFont;
   CString      m_sAdvert;
   int          m_nScale;   // 0 (mm) 1 (cm) 2 (inches)
   COLORREF     m_rgbBrush;
   COLORREF     m_rgbPen;

// Operations

public:
    virtual BOOL DrawObject(CDC* pDC);
        
// Helper functions

protected:
    
public:
    virtual void Serialize(CArchive& ar);
};

#endif //  _GORULER_H_
