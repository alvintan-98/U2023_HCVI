/////////////////////////////////////////////////////////////////////////////
//@doc CODComponentLB
//@module OdComponentLB.h | Interface of the <c CODComponentLB> class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Matthew Mead
// <nl>Created: 3/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODCOMPONENTLB_H__
#define __ODCOMPONENTLB_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODComponentLB window

//@class Component list box, showing component names, types, and a small
//    graphic depicting the component.
//@base public | CListBox
class CODComponentLB : public CListBox
{
// Construction
public:

	//@cmember
	/* Constructor */
	CODComponentLB();

	//@cmember
	/* Destructor */
	virtual ~CODComponentLB();

// Attributes
public:

// Operations
public:

	//@cmember
	/* Add a component to the list box. */
	void AddComponent(CODComponent* pComp);

	//@cmember
	/* Get the selected components. */
	int GetSelComponents(CODComponentSet* pCompSet, BOOL bDeleteItems=FALSE);

// Overrides
protected:

	//@cmember
	/* Draw a listbox item. */
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODComponentLB)
	//}}AFX_VIRTUAL

// Implementation
public:

	// Generated message map functions
protected:
	
	//@cmember
	/* Height of a character in the current listbox font. */
	LONG m_cyChar;

	//@cmember
	/* Get an icon given a component. */
	virtual void GetIcon(const CODComponent* pComp, CBitmap*& pbmpIcon, CBitmap*& pbmpMask);

	//@cmember
	/* Symbol component bitmap. */
	CBitmap m_bmpSymbol;
	//@cmember
	/* Symbol component sprite mask bitmap. */
	CBitmap m_bmpSymbolMask;
	//@cmember
	/* Link component bitmap. */
	CBitmap m_bmpLink;
	//@cmember
	/* Link component sprite mask bitmap. */
	CBitmap m_bmpLinkMask;
	//@cmember
	/* Rectangle component bitmap. */
	CBitmap m_bmpRect;
	//@cmember
	/* Rectangle component sprite mask bitmap. */
	CBitmap m_bmpRectMask;
	//@cmember
	/* Ellipse component bitmap. */
	CBitmap m_bmpEllipse;
	//@cmember
	/* Ellipse component sprite mask bitmap. */
	CBitmap m_bmpEllipseMask;
	//@cmember
	/* Image component bitmap. */
	CBitmap m_bmpImage;
	//@cmember
	/* Image component sprite mask bitmap. */
	CBitmap m_bmpImageMask;
	//@cmember
	/* Text component bitmap. */
	CBitmap m_bmpText;
	//@cmember
	/* Text component sprite mask bitmap. */
	CBitmap m_bmpTextMask;
	//@cmember
	/* Polygon component bitmap. */
	CBitmap m_bmpPolygon;
	//@cmember
	/* Polygon component sprite mask bitmap. */
	CBitmap m_bmpPolygonMask;
	//@cmember
	/* Line component bitmap. */
	CBitmap m_bmpLine;
	//@cmember
	/* Line component sprite mask bitmap. */
	CBitmap m_bmpLineMask;
	//@cmember
	/* Curve component bitmap. */
	CBitmap m_bmpCurve;
	//@cmember
	/* Curve component sprite mask bitmap. */
	CBitmap m_bmpCurveMask;
	//@cmember
	/* Closed curve component bitmap. */
	CBitmap m_bmpClosedCurve;
	//@cmember
	/* Closed curve component sprite mask bitmap. */
	CBitmap m_bmpClosedCurveMask;
	//@cmember
	/* Port component bitmap. */
	CBitmap m_bmpPort;
	//@cmember
	/* Port component sprite mask bitmap. */
	CBitmap m_bmpPortMask;

	//@cmember
	/* Draws an item bitmap given the bitmap and a sprite mask. */
	static void _DrawMaskedBitmap(CDC* pDC, CBitmap* pbmp, CBitmap* pbmpMask,
		int x, int y, int cx, int cy);
	//@cmember
	/* Generates a sprite mask given a bitmap. */
	static void _InitMaskFromBitmap(CBitmap* pbmp, CBitmap* pbmpMask);

   //{{AFX_MSG(CODComponentLB)
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODCOMPONENTLB_H__

///////////////////////////////////////////////////////////////////////////
