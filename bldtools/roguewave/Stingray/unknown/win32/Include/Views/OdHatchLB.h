/////////////////////////////////////////////////////////////////////////////
//@doc CODHatchLB
//@module OdHatchLB.h | Interface of the <c CODHatchLB> class.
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
// <nl>Created: 2/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODHATCHLB_H__
#define __ODHATCHLB_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#define OD_HS_NOHATCH  255

/////////////////////////////////////////////////////////////////////////////
// CODHatchLB window

//@class CODHatchLB
//@base public | CListBox
class CODHatchLB : public CListBox
{
// Construction
public:

	//@cmember
	/* Constructor */
	CODHatchLB();

	//@cmember
	/* Destructor */
	virtual ~CODHatchLB();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODHatchLB)
	public:
	//@cmember
	/* Called when an item is to be drawn. */
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	//@cmember
	/* Called when an item's measurements are needed. */
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	//}}AFX_VIRTUAL

// Implementation
public:

	//@cmember
	/* Gets the currently selected hatch style. */
	int GetSelHatch();
	//@cmember
	/* Sets the currently selected hatch style. */
	void SelectHatch(int nHatch);

	//@cmember
	/* Gets hatch background transparency value. */
	void SetTransparent(BOOL bTransparent);
	//@cmember
	/* Sets hatch background transparency value. */
	void GetTransparent(BOOL& bTransparent);
	//@cmember
	/* Gets hatch foreground color. */
	void SetFgColor(COLORREF clr);
	//@cmember
	/* Sets hatch foreground color. */
	void GetFgColor(COLORREF& clr);
	//@cmember
	/* Gets hatch background color. */
	void SetBkColor(COLORREF clr);
	//@cmember
	/* Sets hatch background color. */
	void GetBkColor(COLORREF& clr);

	//@cmember
	/* Initializes the listbox with hatch values. */
	void Init();

	// Generated message map functions
protected:
	//@cmember
	/* Hatch background transparency flag. */
	BOOL m_bTransparent;
	//@cmember
	/* Hatch foreground color. */
	COLORREF m_clrFG;
	//@cmember
	/* Hatch background color. */
	COLORREF m_clrBG;
	//@cmember
	/* Height of char in the current listbox font. */
	LONG m_cyChar;
	//{{AFX_MSG(CODHatchLB)
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

///////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODHATCHLB_H__

///////////////////////////////////////////////////////////////////////////
