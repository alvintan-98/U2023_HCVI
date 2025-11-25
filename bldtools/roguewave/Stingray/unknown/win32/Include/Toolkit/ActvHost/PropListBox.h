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


#ifndef _PROP_LIST
#define _PROP_LIST
/////////////////////////////////////////////////////////////////////////////
// SECAPropList window

#include <afxtempl.h>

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

class SECAPropList : public CListBox
{
public:
	SECAPropList();

private:
    CListBox m_wndList;
    CFont m_font, m_font_bold;
    int m_iFontHeight;
    int m_iFontWidth;

	struct ListData
	{
	   CString strLeft;
	   CString strRight;
	   CString strSortName; //usually left ""
	   DWORD   dwData;
	};

	CArray < ListData, ListData& > m_Data;

public:

	void AddString( const CString &strLeft, const CString &strRight, const DWORD &prop_index, const CString *pSortName = NULL );
	void ModifyStringItem( int nIndex, const CString &strLeft, const CString &strRight );
	BOOL GetValue ( int nIndex, CString &strRight );
	int	 GetSelectedPropIndex( int &nSelectedItem );
	int	 GetPropIndexFromLBindex( int nIndex );
	void ResetContent();

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECAPropList)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~SECAPropList();

	// Generated message map functions
protected:
	//{{AFX_MSG(SECAPropList)
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()

	void SortDataArray();
	BOOL m_fNeedsSorting;
	int  m_cachedHeight;
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

/////////////////////////////////////////////////////////////////////////////
#endif
