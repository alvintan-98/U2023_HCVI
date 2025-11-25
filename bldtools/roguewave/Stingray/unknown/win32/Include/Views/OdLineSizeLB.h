/////////////////////////////////////////////////////////////////////////////
//@doc CODLineSizeLB
//@module OdLineSizeLB.h | Interface of the <c CODLineSizeLB> class.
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

#ifndef __ODLINESIZELB_H__
#define __ODLINESIZELB_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODLineSizeLB window

//@class CODLineSizeLB
//@base public | CListBox
class CODLineSizeLB : public CListBox
{
// Construction
public:

	//@cmember
	/* Constructor */
	CODLineSizeLB();

	//@cmember
	/* Destructor */
	virtual ~CODLineSizeLB();

// Attributes
public:

// Operations
public:

	//@cmember
	/* Returns the currently selected line size. */
	int GetSelSize();
	//@cmember
	/* Sets the currently selected line size. */
	void SelectSize(int nSize);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODLineSizeLB)
	//@cmember
	/* Called when an item needs to be drawn. */
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	//}}AFX_VIRTUAL

// Implementation
public:
	//@cmember
	/* Sets the displayed line foreground color. */
	void SetFgColor(COLORREF clr);
	//@cmember
	/* Sets the displayed line background color. */
	void GetFgColor(COLORREF& clr);
	//@cmember
	/* Initializes the listbox with available line size values. */
	void Init();


	// Generated message map functions
protected:
	
	//@cmember
	/* The currently selected foreground color. */
	COLORREF m_clrFG;
	//@cmember
	/* The height of a character in the current listbox font. */
	LONG m_cyChar;

   //{{AFX_MSG(CODLineSizeLB)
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

#endif // __ODLINESIZELB_H__

///////////////////////////////////////////////////////////////////////////
