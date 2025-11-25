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


#ifndef __TOOLBOX_H_
#define __TOOLBOX_H_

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

struct SEC_ToolEntry
{
	SEC_ToolEntry & operator= (const SEC_ToolEntry &src);
	CLSID		ClassID;
	CString		strPath;
	WORD		wToolID;
	CString		strInitialObjName;
};

#define SEC_ToolArray CArray < SEC_ToolEntry, SEC_ToolEntry& >

class SECAToolBox : public SEC_TOOLBAR
{
public:
	SECAToolBox();
	virtual BOOL Create(CWnd* pParentWnd, UINT nID = 0, DWORD dwDockStyle = 0);

	virtual void RemoveAllTools();
	virtual void AddTool( SEC_ToolEntry &tool );
	virtual BOOL AddTool( const CString &strToolClassID );
	virtual BOOL CommitChanges();

	virtual BOOL SaveTools( const CString &strFile );
	virtual BOOL LoadTools( const CString &strFile );

	virtual REFCLSID ClassIDfromCommandID   ( UINT nCmdID );
	virtual CString	 ObjectNameFromCommandID( UINT nCmdID );

	virtual void SetColumns(UINT nColumns);
	virtual UINT GetColumns() { return m_nColumns; };
	virtual int OnToolHitTest(CPoint point, TOOLINFO* pTI) const;
public:
	virtual ~SECAToolBox();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	UINT	  	  m_nColumns;
	CBitmap		 *m_pBitmap;
	SEC_ToolArray m_Tools;
protected:
	//{{AFX_MSG(CPaletteBar)
	afx_msg void OnPaletteChange();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRefresh();
	afx_msg void OnCustomize();
	//}}AFX_MSG
	virtual void AddBitmap( int nToolIndex, CDC *pDest, HBITMAP hBitmap, HPALETTE  hPal );
	DECLARE_MESSAGE_MAP()
};
/////////////////////////////////////////////////////////////////////////////

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif	// __TOOLBOX_H_
