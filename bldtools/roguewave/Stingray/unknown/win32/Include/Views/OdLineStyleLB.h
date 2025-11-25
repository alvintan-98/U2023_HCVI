/////////////////////////////////////////////////////////////////////////////
//@doc CODLineStyleLB
//@module OdLineStyleLB.h | Interface of the <c CODLineStyleLB> class.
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

#ifndef __ODLINESTYLELB_H__
#define __ODLINESTYLELB_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODLineStyleLB window

//@class CODLineStyleLB
//@base public | CListBox
class CODLineStyleLB : public CListBox
{
// Construction
public:

	//@cmember
	/* Constructor */
	CODLineStyleLB();
	//@cmember
	/* Destructor */
	virtual ~CODLineStyleLB();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODLineStyleLB)
	//@cmember
	/* Called when an item need to be drawn. */
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	//}}AFX_VIRTUAL

// Implementation
public:
	//@cmember
	/* Sets the displayed line foreground color. */
	void SetFgColor(COLORREF clr);
	//@cmember
	/* Gets the displayed line foreground color. */
	void GetFgColor(COLORREF& clr);

	//@cmember
	/* Gets the selected line style. */
	int GetSelStyle();
	//@cmember
	/* Sets the selected line style. */
	void SelectStyle(int nStyle);

	//@cmember
	/* Initializes the listbox with valid line style values. */
	void Init();

	// Generated message map functions
protected:
	
	//@cmember
	/* Foreground color of the line. */
	COLORREF m_clrFG;
	//@cmember
	/* Height of a character in the current listbox font. */
	LONG m_cyChar;

	//{{AFX_MSG(CODLineStyleLB)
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

#endif // __ODLINESTYLELB_H__

///////////////////////////////////////////////////////////////////////////
