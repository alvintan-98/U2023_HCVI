/////////////////////////////////////////////////////////////////////////////
//@doc CODFontCompPP
//@module OdFontCompPP.h | Interface of the <c CODFontCompPP> class.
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
#pragma once
#ifndef __ODFONTCOMPPP_H__
#define __ODFONTCOMPPP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@struct ODFONTITEM_PPG | Used within CODFontListBox to track font information for available facename selections.
typedef struct tagODFONTITEM_PPG
{
	DWORD dwFontType; //@field Font type.
	LOGFONT lf;       //@field Logical font information.
} ODFONTITEM_PPG;

//@struct OD_FONTPPDATA | Used for passing data to and from a CODFontCompPP property page.
//@comm   When passing data to the property page, the bSelX members are set to
//          FALSE if their corresponding initialization values are not shared
//          amongst all the components being modified to which the value
//          applies.  When data is passed back from the property page, the
//          bSelX members indicate whether their corresponding values were
//          changed by the user.  If no values have been changed, the bModified
//          field will be set to FALSE and no other values will be passed back
//          (i.e. if bModified is FALSE when data is passed back, the remainder
//          of the data contained in the structure should be ignored).
typedef struct tagOD_FONTPPDATA
{
	BOOL bModify;        //@field When passing data to property page, indicates if component selection is to be enabled.  When retrieving data from property page, indicates if values have been changed (values are invalid in this case if the flag is set to FALSE).

	CString strFaceName; //@field Font facename.
	LONG nPointSz;       //@field Font point size.
	DWORD nStyle;        //@field Font style.
	BOOL bStrikeOut;     //@field Strikeout effect.
	BOOL bUnderline;     //@field Underline effect.
	COLORREF clrText;    //@field Text Color.

	BOOL bSelFaceName;   //@field When passing data to CODFontCompPP, indicates whether font facename is shared amongst components.  When receiving data from CODFontCompPP, indicates whether font facename has been changed by the user.
	BOOL bSelPointSz;    //@field When passing data to CODFontCompPP, indicates whether font point size is shared amongst components.  When receiving data from CODFontCompPP, indicates whether font point size has been changed by the user.
	BOOL bSelStyle;      //@field When passing data to CODFontCompPP, indicates whether font style is shared amongst components.  When receiving data from CODFontCompPP, indicates whether font style has been changed by the user.
	BOOL bSelStrikeOut;  //@field When passing data to CODFontCompPP, indicates whether strikeout effect is shared amongst components.  When receiving data from CODFontCompPP, indicates whether strikeout effect has been changed by the user.
	BOOL bSelUnderline;  //@field When passing data to CODFontCompPP, indicates whether underline effect is shared amongst components.  When receiving data from CODFontCompPP, indicates whether underline effect has been changed by the user.
	BOOL bSelTextColor;  //@field When passing data to CODFontCompPP, indicates whether text color is shared amongst components.  When receiving data from CODFontCompPP, indicates whether text color has been changed by the user.
} OD_FONTPPDATA;

class CODFontCompPP;

//@class Font facenames owner-drawn listbox.
//@base public | CListBox
class CODFontListBox : public CListBox
{
	friend CODFontCompPP;

// Construction
public:

	//@cmember
	/* CODFontListBox constructor */
	CODFontListBox();

	//@cmember
	/* CODFontListBox destructor */
	virtual ~CODFontListBox();

// Operations
public:

	//@cmember
	/* Adds a font to the list box. */
	int AddFont(LOGFONT *, DWORD);

	//@cmember
	/* Retrieves the currently selected font facename. */
	CString GetCurrentName();

	//@cmember
	/* Retrieves a font item for a listbox element 
	   (see alse <t ODFONTITEM_PPG>). */
	ODFONTITEM_PPG* GetFontItem(int sel=-1);

	//@cmember
	/* Retrieves logical font info for a listbox element. */
	LPLOGFONT GetLogFont(int sel=-1);

	//@cmember
	/* Retrieves font type for a listbox element. */
	DWORD GetFontType(int sel=-1);

// Implementation
public:

	//@cmember
	/* Draws font listbox items. */
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDIS);

	//@cmember
	/* Deletes an item from the font listbox. */
	virtual void DeleteItem(LPDELETEITEMSTRUCT lpDIS);

	//@cmember
	/* Returns the measurement of a listbox item. */
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);

	//@cmember
	/* Draws a masked bitmap. */
	static void _DrawMaskedBitmap(CDC* pDC, CBitmap* pbmp, CBitmap* pbmpMask,
	                              int x, int y, int cx, int cy);
	//@cmember
	/* Generates a sprite mask given a bitmap. */
	static void _InitMaskFromBitmap(CBitmap* pbmp, CBitmap* pbmpMask);

protected:

	//@cmember
	/* TrueType bitmap (used for listbox item drawing). */
	CBitmap m_bmpTrueType;

	//@cmember
	/* TrueType bitmap sprite mask. */
	CBitmap m_bmpMask;
};

/////////////////////////////////////////////////////////////////////////////
// CODSizeListBox window

//@class Font point size owner-drawn list box.
//@base public | CListBox
class CODSizeListBox : public CListBox
{
// Operations
public:

	//@cmember
	/* Adds a point size to the list box. */
	int AddSize(int PointSize, LONG lfHeight);

	//@cmember
	/* Retrieves the currently selected point size. */
	void GetPointSize(LONG& cy);

	//@cmember
	/* Retrieves the height (in logical units) of the currently 
	   selected point size. */
	LONG GetHeight(int sel=-1);

	//@cmember
	/* Updates the passed font structure based on point size 
	   information for the value at the passed selection index. */
	void UpdateLogFont( LPLOGFONT lpLF, int sel=-1 );
};

/////////////////////////////////////////////////////////////////////////////
// CODFontCompPP dialog

//@class Generates a component font property page.
//@base public | CPropertyPage
class CODFontCompPP : public CPropertyPage
{
	DECLARE_DYNCREATE(CODFontCompPP)

// Construction
public:

	//@cmember
	/* CODFontCompPP Constructor. */
	CODFontCompPP(int nTypes=-1, OD_FONTPPDATA* pInitData=NULL);

	//@cmember
	/* CODFontCompPP Destructor. */
	~CODFontCompPP();

	//@cmember
	/* CODFontCompPP Initialization data. */
	OD_FONTPPDATA* m_pInitData;

// Operations
public:

// Dialog Data

	//@cmember,menum
	/* Property page resource ID. */
	enum {
		IDD = IDD_OD_COMPPROPPAGE_FONT  //@@emem ID of Font properties dialog resource.
	};

	//@cmember
	/* Current font style. */
	int m_nStyleSel;

	//{{AFX_DATA(CODFontCompPP)
	//}}AFX_DATA


// Overrides
protected:

	//@cmember
	/* Performs dialog data exchange. */
	virtual void DoDataExchange(CDataExchange* pDX);	 // DDX/DDV support

	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CODFontCompPP)
	//}}AFX_VIRTUAL

// Implementation
protected:

	//@cmember
	/* CODFontCompPP exit data (saved here after dialog window is closed). */
	OD_FONTPPDATA* m_pExitData;

	//@cmember
	/* Index of currently selected font point size. */
	int m_nSizeSel;

	//@cmember
	/* Index of currently selected font facename. */
	int m_nNameSel;

	//@cmember
	/* Currently selected text color. */
	COLORREF m_clrText;

	//@cmember
	/* Adds size to size listbox. */
	void AddSize(int nHeight);

	//@cmember
	/* Called on dialog initialization. */
	virtual BOOL OnInitDialog();

	//@cmember
	/* Called when user selects a new font name. */
	afx_msg void OnSelChangeFontnames();

	//@cmember
	/* Called when user selects a new font style. */
	afx_msg void OnSelChangeFontstyles();

	//@cmember
	/* Called when user selects a new font point size. */
	afx_msg void OnSelChangeFontsizes();

	//@cmember
	/* Called when the user selects/deselects strikeout effect. */
	afx_msg void OnStrikeout();

	//@cmember
	/* Called when the user selects/deselects underline effect. */
	afx_msg void OnUnderline();

	//@cmember
	/* Called on window paint message. */
	afx_msg void OnPaint();

	//@cmember
	/* Called on window destroy. */
	afx_msg void OnDestroy();

	// Generated message map functions
	//{{AFX_MSG(CODFontCompPP)
	//}}AFX_MSG

	//@cmember
	/* Called when user selects new text color. */
	afx_msg LRESULT OnColorChange(WPARAM /*wParam*/, LPARAM lParam);

	//@cmember
	/* Filter used to determine which fonts are to be included in 
	   listbox (e.g. TRUETYPE_FONTTYPE). */
	int m_nFilterTypes;

	//@cmember
	/* Font facename listbox. */
	CODFontListBox m_wndFontLB;

	//@cmember
	/* Font point size listbox. */
	CODSizeListBox m_wndSizeLB;

	//@cmember
	/* Font color well button. */
	sfl::SECWellButton m_wndColor;

	//@cmember
	/* Sample font. */
	CFont SampleFont;

	//@cmember
	/* Currently shown style. */
	DWORD m_nCurrentStyle;

	//@cmember
	/* Actual (selected) font style. */
	DWORD m_nActualStyle;

	//@cmember
	/* Available font styles. */
	DWORD m_nStyles;

	//@cmember
	/* Strikeout effect selection. */
	BOOL m_bStrikeOut;

	//@cmember
	/* Underline effect selection. */
	BOOL m_bUnderline;

	//@cmember
	/* Selected font size (current selection). */
	CString m_strFontSize;

	//@cmember
	/* Indicates if current font facename has been changed by user. */
	BOOL m_bFaceNameChanged;

	//@cmember
	/* Indicates if current font style has been changed by user. */
	BOOL m_bStyleChanged;

	//@cmember
	/* Indicates if current font point size has been changed by user. */
	BOOL m_bPtSzChanged;

	//@cmember
	/* Indicates if strikeout effect has been changed by user. */
	BOOL m_bStrikeOutChanged;

	//@cmember
	/* Indicates if underline effect has been changed by user. */
	BOOL m_bUnderlineChanged;

	//@cmember
	/* Indicates if text color has been changed by user. */
	BOOL m_bColorChanged;

	//@cmember
	/* Updates shown sample font. */
	void UpdateSampleFont();

	//@cmember
	/* Fills the facename list with valid (available) font facenames. */
	void FillFacenameList();

	//@cmember
	/* Fills the font point size list with valid point sizes for the selected font facename. */
	void FillSizeList();

	//@cmember
	/* First callback for retrieving font information from system 
	  via EnumFontFamilies(). */
	static int CALLBACK EnumFontFamiliesCallBack(ENUMLOGFONT* lpelf, NEWTEXTMETRIC* lpntm, int FontType, LPARAM lParam);

	//@cmember
	/* Second callback for retrieving font information from system
	   via EnumFontFamilies(). */
	static int CALLBACK EnumFontFamiliesCallBack2(ENUMLOGFONT* lpelf, NEWTEXTMETRIC* lpntm, int FontType, LPARAM lParam);

public:

	//@cmember
	/* Initializes property page with values passed in 
	   <t OD_FONTPPDATA> structure. */
	void InitializePP(OD_FONTPPDATA* pData);

	//@cmember
	/* Retrieves user selections in passed <t OD_FONTPPDATA> structure. */
	void GetData(OD_FONTPPDATA& changes);

	//@cmember
	/* Resets all property-changed flags. */
	void ResetChgFlags();

	DECLARE_MESSAGE_MAP()

};

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODFONTCOMPPP_H__
