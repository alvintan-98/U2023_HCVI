/////////////////////////////////////////////////////////////////////////////
//@doc CODTextCompPP
//@module OdTextCompPP.h | Interface of the <c CODTextCompPP> class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Jeff Boenig
// <nl>Created: 7/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODTEXTCOMPPP_H__
#define __ODTEXTCOMPPP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif //_OVDLL

//@struct OD_TEXTPPDATA | Used for passing data to and from a CODTextCompPP property page.
//@comm   When passing data to the property page, the bSelX members are set to
//          FALSE if their corresponding initialization values are not shared
//          amongst all the components being modified to which the value
//          applies.  When data is passed back from the property page, the
//          bSelX members indicate whether their corresponding values were
//          changed by the user.  If no values have been changed, the bModified
//          field will be set to FALSE and no other values will be passed back
//          (i.e. if bModified is FALSE when data is passed back, the remainder
//          of the data contained in the structure should be ignored).
typedef struct tagOD_TEXTPPDATA
{
	BOOL bModify;           //@field When passing data to property page, indicates if component selection is to be enabled.  When retrieving data from property page, indicates if values have been changed (values are invalid in this case if the flag is set to FALSE).

	CString strText;        //@field Text value.
	BOOL bMultiLine;        //@field Multi-line flag.
	BOOL bWordBreak;        //@field Word break flag.
	int nHorzAlign;         //@field Horizontal alignment.
	int nVertAlign;         //@field Vertical alignment.

	BOOL bSelText;          //@field When passing data to CODTextCompPP, indicates whether the text field is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the allow-property-change field has been changed by the user.
	BOOL bSelMultiLine;     //@field When passing data to CODTextCompPP, indicates whether the multi-line flag is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the read-only field has been changed by the user.
	BOOL bSelWordBreak;     //@field When passing data to CODTextCompPP, indicates whether the word break flag is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the allow-move field has been changed by the user.
	BOOL bSelHorzAlign;     //@field When passing data to CODTextCompPP, indicates whether the horizontal alignment field is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the allow-move field has been changed by the user.
	BOOL bSelVertAlign;     //@field When passing data to CODTextCompPP, indicates whether the vertical alignment field is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the allow-move field has been changed by the user.
} OD_TEXTPPDATA;

/////////////////////////////////////////////////////////////////////////////
// CODTextCompPP dialog

//@class Component name/type property page
//@base public | CPropertyPage
class CODTextCompPP : public CPropertyPage
{
	DECLARE_DYNCREATE(CODTextCompPP)

// Construction
public:

	//@cmember
	/* CODTextCompPP Constructor. */
	CODTextCompPP();

	//@cmember
	/* CODTextCompPP Destructor. */
	~CODTextCompPP();

	//@cmember
	/* CODTextCompPP Initialization data. */
	OD_TEXTPPDATA* m_pInitData;

	//@cmember,menum
	/* Property page resource ID. */
	enum
	{
		IDD = IDD_OD_COMPPROPPAGE_TEXT	//@@emem ID of Name properties dialog resource.
	};

// Attributes
protected:

	//{{AFX_DATA(CODTextCompPP)
	//@cmember
	/* Text value. */
	CString m_strText;
	//@cmember
	/* Multi-line text flag. */
	BOOL m_bMultiLine;
	//@cmember
	/* Word break flag. */
	BOOL m_bWordBreak;
	//@cmember
	/* Horizontal left alignment flag. */
	BOOL m_bHorzLeft;
	//@cmember
	/* Horizontal center alignment flag. */
	BOOL m_bHorzCenter;
	//@cmember
	/* Horizontal right alignment flag. */
	BOOL m_bHorzRight;
	//@cmember
	/* Vertical top alignment flag. */
	BOOL m_bVertTop;
	//@cmember
	/* Vertical center alignment flag. */
	BOOL m_bVertCenter;
	//@cmember
	/* Vertical bottom alignment flag. */
	BOOL m_bVertBottom;
	//}}AFX_DATA

	BOOL m_bTextChanged;
	BOOL m_bMultiLineChanged;
	BOOL m_bWordBreakChanged;
	BOOL m_bHorzAlignChanged;
	BOOL m_bVertAlignChanged;

	//@cmember
	/* CODTextCompPP exit data (saved here after dialog window is closed). */
	OD_TEXTPPDATA* m_pExitData;

// Operations
public:
	//@cmember
	/* Initializes property page with values passed in 
	   <t OD_FONTPPDATA> structure. */
	void InitializePP(OD_TEXTPPDATA* pData);

	//@cmember
	/* Retrieves user selections in passed <t OD_TEXTPPDATA> structure. */
	void GetData(OD_TEXTPPDATA& changes);

	//@cmember
	/* Resets all property-changed flags. */
	void ResetChgFlags();

// Overrides
protected:

	//@cmember
	/* Performs dialog data exchange. */
	virtual void DoDataExchange(CDataExchange* pDX);	 // DDX/DDV support

	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CODTextCompPP)
	//}}AFX_VIRTUAL

	//@cmember
	/* Called on dialog initialization. */
	virtual BOOL OnInitDialog();

// Implementation
protected:

	//@cmember
	/* Enable or disable controls based on current data values. */
	void EnableControls();

	// Generated message map functions
	//{{AFX_MSG(CODTextCompPP)
	//@cmember
	/* Called on WM_DESTROY message. */
	afx_msg void OnDestroy();
	//@cmember
	/* Called on WM_KILLFOCUS message. */
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//@cmember
	/* Called when the text edit is changed. */
	afx_msg void OnTextChange();
	//@cmember
	/* Called when the multi-line flag is changed. */
	afx_msg void OnMultiLineChanged();
	//@cmember
	/* Called when the word break flag is changed. */
	afx_msg void OnWordBreakChanged();
	//@cmember
	/* Called when horizontal alignment buttons are clicked. */
	afx_msg void OnHorzAlignClick();
	//@cmember
	/* Called when vertical alignment buttons are clicked. */
	afx_msg void OnVertAlignClick();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODTEXTCOMPPP_H__
