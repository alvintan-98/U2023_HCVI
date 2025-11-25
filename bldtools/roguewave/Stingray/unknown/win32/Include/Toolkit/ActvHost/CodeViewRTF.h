///////////////////////////////////////////////////////////////////////////////
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//

// CodeView.h : header file
//

#ifndef __SECACODEVIEWRTF_H_
#define __SECACODEVIEWRTF_H_

#include <afxrich.h>

//
// SEC Extension DLL
// Initialize declaration context
//
#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

/////////////////////////////////////////////////////////////////////////////
// SECACodeViewRTF view

#ifndef sec_charformat
	#if ( _MFC_VER >= 0x0700 )
		#define sec_charformat CHARFORMAT2	
/*		#ifdef _UNICODE
			#define sec_charformat CHARFORMAT2W
		#else //!_UNICODE
			#define sec_charformat CHARFORMAT2A
		#endif //_UNICODE
*/
	#else
		#if ( _MFC_VER < 0x0421 )
			#ifdef _UNICODE
				#define sec_charformat _charformatw
			#else //!_UNICODE
				#define sec_charformat _charformat
			#endif //_UNICODE
		#else  // _MFC_VER >= 0x0421
			#define sec_charformat _charformat
		#endif // _MFC_VER < 0x0421
	#endif //_MFC_VER >= 0x0700
#endif

#define SEC_CHARFORMATSIZE	(sizeof(sec_charformat))

class SECScriptHostDoc;

struct SECACharFormat : public sec_charformat
{
	SECACharFormat() {cbSize = SEC_CHARFORMATSIZE;}
	//BOOL operator==(SECACharFormat& cf);
};

class SECACodeViewRTF : public CRichEditView
{
protected:
	SECACodeViewRTF();
	DECLARE_DYNCREATE(SECACodeViewRTF)

public:

	SECScriptHostDoc* GetDocument() const;

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECACodeViewRTF)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~SECACodeViewRTF();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	//in/out serialization
	void		StreamCode(CArchive& ar, BOOL bSelection);

	//font and color formatting
	void		GetDefaultFont(SECACharFormat& cf);
	void		SetDefaultFont(BOOL bText);

	SECACharFormat m_defCharFormat;
	SECACharFormat m_defTextCharFormat;

	//helpers
	long CurrentLine(long &nThisLineCharIndex);
	void ColorRange (long nStartChar, long nEndChar, COLORREF color );
	afx_msg LRESULT DoColor( WPARAM, LPARAM );

protected:
	//{{AFX_MSG(SECACodeViewRTF)
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// __SECACODEVIEWRTF_H_

/////////////////////////////////////////////////////////////////////////////
