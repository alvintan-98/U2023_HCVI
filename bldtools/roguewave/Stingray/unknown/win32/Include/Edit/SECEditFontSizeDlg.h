/*************************************************************
** This is a part of the Objective Edit C++ class library.  **
** Copyright (C) 1999, 2002 Rogue Wave Software Inc.        **
** All rights reserved.                                     **
**                                                          **
** This source code is only intended as a supplement to the **
** Objective Edit Class Reference and related               **
** electronic documentation provided with the library.      **
** See these sources for detailed information regarding the **
** Objective Edit class library.                            **
*************************************************************/

#ifndef __SECEDITFONTSIZEDLG_H__
#define __SECEDITFONTSIZEDLG_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

#include "ISECEditLangConfig.h"

#ifndef __SECBTNS_H__
#include /* */ <Foundation\Controls\MFC\secbtns.h>
#endif // __SECBTNS_H__

/////////////////////////////////////////////////////////////////////////////
// SECEditFontSizeDlg dialog

class SECEditFontSizeDlg : public CDialog
{
// Construction
public:
	SECEditFontSizeDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~SECEditFontSizeDlg();

// Dialog Data
	//{{AFX_DATA(SECEditFontSizeDlg)
	enum { IDD = IDD_SECEDIT_SYNTAXPROP };
	CButton	m_ForeColorAutomatic;
	CButton	m_BackColorAutomatic;
	CButton	m_ResetAll;
	CButton	m_FontPreview;
	CListBox	m_ColorGroupList;
	CButton	m_ChooseFontBtn;
	CButton	m_ForeColorBtn;
	CButton	m_BackColorBtn;
	CString	m_sColorGroupList;
	//}}AFX_DATA

	//@cmember
	/* Set the dialog data from a language configuration. */
	void SetFontInfo(ISECEditLangConfig* pILangConfig, LOGFONT* pLogFont);
	//@cmember
	/* Retrieve the dialog data into a language configuration. */
	void GetFontInfo(ISECEditLangConfig* pILangConfig);
	//@cmember
	/* Sets the style flags for the font dialog. */
	void SetFontDlgStyle(const DWORD dwStyle);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECEditFontSizeDlg)
	public:
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	void UpdateColorButtons(BOOL bSaveAndValidate = TRUE);

	//@cmember
	/* Logical font information. */
	LOGFONT m_lf;
	//@cmember
	/* Pointer to language configuration to edit. */
	ISECEditLangConfig* m_pILangConfig;
	//@cmember
	/* Array of font info structures. */
	CArray<SECEditColorInfo*,SECEditColorInfo*> m_arrFontInfo;
	//@cmember
	/* Font dialog flags. */
	DWORD m_dwFontDlgStyle;

	// Well Buttons
	sfl::SECWellButton m_colorBtnFore;
	sfl::SECWellButton m_colorBtnBack;

	// The basis for the defaults, Default Text and Selected Text
	SECEditColorInfo* m_pDefaultText;
	SECEditColorInfo* m_pSelectedText;

	// Caches the colors in the colorwell buttons
	COLORREF m_clrCurrentForeColor;
	COLORREF m_clrCurrentBackColor;

	LONG OnColorChange(UINT wParam, LONG lParam);
	void DrawFontSample();
	void UpdateFontInfo();
	SECEditColorInfo* GetSelectedFontInfo();
	int CalcPointSize() const;

	// Generated message map functions
	//{{AFX_MSG(SECEditFontSizeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnBackcolorAutomatic();
	afx_msg void OnForecolorAutomatic();
	//}}AFX_MSG
	afx_msg void OnColorListSelChange();
	afx_msg void OnResetAll();
	afx_msg void OnChangeFont();
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITFONTSIZEDLG_H__
