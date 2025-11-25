//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
//
//  $Revision:      2 $
//  $Date:          12.02.05 16:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The sending of the message GM_SETCELLTEXT is added.$
//  ---------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          16.01.03 17:17 $
//  $Author:        Suren Baghdasaryan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      CCommandEditor.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           16/01/03
//
//  Author:         Suren Baghdasaryan
//
//  Description:    Interface for the CAdvGrid class.
//
//-----------------------------------------------------------------------------


#if !defined(AFX_GRID_H__881BE89A_AC4C_11D3_A1ED_0040CA16E82E__INCLUDED_)
#define AFX_GRID_H__881BE89A_AC4C_11D3_A1ED_0040CA16E82E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AdvGrid.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAdvGrid window

#define GM_GETOPTIONS	    WM_USER + 133
#define GM_SELCHANGED	    WM_USER + 134
#define GM_SETCELLTEXT      WM_USER + 135

#define RES_CANCEL	0
#define RES_OK		1

class CAdvComboBox;

struct CAdvGridGetOptData
{
	UINT	        m_nRow;
	UINT            m_nCol;
	CStringArray*   m_pArray;
	UINT            m_nResult;
};

class CAdvGrid : public CListCtrl
{
private:
	int				m_nHorzPos;
	CUIntArray*		m_pColType;
	CStringArray*	m_pColDefs;
	CImageList*		m_pImages;
	CWnd*			m_pMsgReceiver;

	CBitmap*	m_pImgCheckedEnabled;
	CBitmap*	m_pImgUncheckedEnabled;
	CBitmap*	m_pImgCheckedDisabled;
	CBitmap*	m_pImgUncheckedDisabled;

	CEdit*		    m_pEditBox;
	CAdvComboBox*	m_pComboBox;
private:
	CBitmap*	CreateBmp(int nState, int nEnabled);

	BOOL	ShowEditBox(const UINT nRow, const UINT nCol);
	BOOL	ShowComboBox(const UINT nRow, const UINT nCol);
	BOOL	ArrangeColWidth(const UINT nCol);
public:
	enum CColType
	{
		_editbox_,
		_checkbox_,
		_combobox_,
		_comboeditbox_,
	};

public:
	CAdvGrid();

	BOOL	Create(const RECT& rect, CWnd* pParentWnd, UINT nID);
	void	SetMsqReceiver(CWnd* pWnd)
		{ m_pMsgReceiver = pWnd; }
//	column manipulation functions
	BOOL	InsertCol(const UINT nCol,
                      const char* lpszCaption, 
                      const CColType typeCol,
                      const char* lpszDefault);
	BOOL	DeleteCol(const UINT nCol);
	UINT	GetColCount()
		{ return m_pColType->GetSize(); }
	BOOL	ShowCol(const UINT nCol);
	BOOL	HideCol(const UINT nCol);
	BOOL	GetHiddenColList(CStringArray* pArray);
	BOOL	GetColIndex(const char* lpszCaption, UINT* pIndex);
//	row manipulation functions
	BOOL	InsertRow(const UINT nRow);
	BOOL	DeleteRow(const UINT nRow);
	UINT	GetRowCount()
		{ return CListCtrl::GetItemCount(); }
//	cell manipulation functions
	BOOL	SetCellText(const UINT nRow, const UINT nCol, const char* lpszText);
	BOOL	GetCellText(const UINT nRow, const UINT nCol, CString& sText);
	BOOL	SetCellState(const UINT nRow, const UINT nCol, const BOOL bEnable);
	BOOL	IsCellEnabled(const UINT nRow, const UINT nCol);
//	selection manipulation functions
	BOOL	SetCurSel(const UINT nRow, const UINT nCol, const BOOL bToRight = TRUE);
	BOOL	GetCurSel(UINT* pRow, UINT* pCol);
//	control functions
	BOOL	SetEditBox(CEdit* pEditBox);
	BOOL	SetComboBox(CAdvComboBox* pComboBox);

public:
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAdvGrid)
	public:
	virtual BOOL DestroyWindow();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CAdvGrid();
	// Generated message map functions
protected:
	//{{AFX_MSG(CAdvGrid)
	afx_msg void	OnPaint();
	afx_msg void	OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void	OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void	OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void	OnKillfocusControl();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GRID_H__881BE89A_AC4C_11D3_A1ED_0040CA16E82E__INCLUDED_)
