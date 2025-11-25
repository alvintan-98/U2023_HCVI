//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
//
//  $Revision:      3 $
//  $Date:          19.05.05 20:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The method OnLButtonDown is upgraded.$
//  ---------------------------------------------------------------------------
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
//  $Workfile:      AdvGrid.cpp $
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
//  Description:    Implementation for the CAdvGrid class.
//
//-----------------------------------------------------------------------------

// AdvGrid.cpp : implementation file
//

#include "stdafx.h"
#include "AdvGrid.h"
#include "AdvComboBox.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define IDC_EDIT		1
#define IDC_COMBOBOX	2

#define COMBOLIST_HEIGHT	100

#define	MAX_COL_COUNT		32
#define BOX_IMAGE_SIZE		15

#define BOX_ENABLED		0
#define BOX_DISABLED	1

#define BOX_UNCHECKED	0
#define BOX_CHECKED		1

#define ENABLED_CHECKED_IMG			0
#define ENABLED_UNCHECKED_IMG		1
#define DISABLED_CHECKED_IMG		2
#define DISABLED_UNCHECKED_IMG		3


#define	WHITE				0xFFFF
#define	LTGRAY				0xEEEE
#define	GRAY				0xAAAA
#define	BLACK				0x0000

WORD arrBoxCheckedEnabled[BOX_IMAGE_SIZE * BOX_IMAGE_SIZE] = 
{
	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,
	WHITE,	WHITE,	WHITE,	GRAY,	GRAY,	GRAY,	GRAY,	GRAY,
            GRAY,	GRAY,	GRAY,	GRAY,	GRAY,	GRAY,	WHITE,
	WHITE,	WHITE,	GRAY,	BLACK,	BLACK,	BLACK,	BLACK,	BLACK,
            BLACK,	BLACK,	BLACK,	BLACK,	BLACK,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	BLACK,	BLACK,	WHITE,
            WHITE,	WHITE,	BLACK,	BLACK,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	BLACK,	BLACK,	BLACK,
            WHITE,	BLACK,	BLACK,	BLACK,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	BLACK,	BLACK,
            BLACK,	BLACK,	BLACK,	WHITE,	WHITE,	LTGRAY,	LTGRAY,

	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	BLACK,
            BLACK,	BLACK,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,

	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	BLACK,	BLACK,
            BLACK,	BLACK,	BLACK,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	BLACK,	BLACK,	BLACK,
            WHITE,	BLACK,	BLACK,	BLACK,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	BLACK,	BLACK,	WHITE,
            WHITE,	WHITE,	BLACK,	BLACK,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	WHITE,
	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE
};


WORD arrBoxUncheckedEnabled[BOX_IMAGE_SIZE * BOX_IMAGE_SIZE] = 
{
	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,
	WHITE,	WHITE,	WHITE,	GRAY,	GRAY,	GRAY,	GRAY,	GRAY,
            GRAY,	GRAY,	GRAY,	GRAY,	GRAY,	GRAY,	WHITE,
	WHITE,	WHITE,	GRAY,	BLACK,	BLACK,	BLACK,	BLACK,	BLACK,
            BLACK,	BLACK,	BLACK,	BLACK,	BLACK,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,

	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,

	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	WHITE,
	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE
};


WORD arrBoxCheckedDisabled[BOX_IMAGE_SIZE * BOX_IMAGE_SIZE] = 
{
	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,
	WHITE,	WHITE,	WHITE,	GRAY,	GRAY,	GRAY,	GRAY,	GRAY,
            GRAY,	GRAY,	GRAY,	GRAY,	GRAY,	GRAY,	WHITE,
	WHITE,	WHITE,	GRAY,	BLACK,	BLACK,	BLACK,	BLACK,	BLACK,
            BLACK,	BLACK,	BLACK,	BLACK,	BLACK,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	LTGRAY,	LTGRAY,	WHITE,
            WHITE,	WHITE,	LTGRAY,	LTGRAY,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	LTGRAY,	LTGRAY,	LTGRAY,
            WHITE,	LTGRAY,	LTGRAY,	LTGRAY,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	WHITE,	WHITE,	LTGRAY,	LTGRAY,

	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	LTGRAY,
            LTGRAY,	LTGRAY,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,

	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	LTGRAY,	LTGRAY,	LTGRAY,
            WHITE,	LTGRAY,	LTGRAY,	LTGRAY,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	LTGRAY,	LTGRAY,	WHITE,
            WHITE,	WHITE,	LTGRAY,	LTGRAY,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	WHITE,
	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE
};


WORD arrBoxUncheckedDisabled[BOX_IMAGE_SIZE * BOX_IMAGE_SIZE] = 
{
	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,
	WHITE,	WHITE,	WHITE,	GRAY,	GRAY,	GRAY,	GRAY,	GRAY,
            GRAY,	GRAY,	GRAY,	GRAY,	GRAY,	GRAY,	WHITE,
	WHITE,	WHITE,	GRAY,	BLACK,	BLACK,	BLACK,	BLACK,	BLACK,
            BLACK,	BLACK,	BLACK,	BLACK,	BLACK,	GRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	GRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	GRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	GRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	GRAY,	LTGRAY,

	WHITE,	WHITE,	GRAY,	BLACK,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	GRAY,	LTGRAY,

	WHITE,	WHITE,	GRAY,	BLACK,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	GRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	GRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	GRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	GRAY,	LTGRAY,
	WHITE,	WHITE,	GRAY,	BLACK,	GRAY,	GRAY,	GRAY,	GRAY,
            GRAY,	GRAY,	GRAY,	GRAY,	GRAY,	GRAY,	LTGRAY,
	WHITE,	WHITE,	WHITE,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,
            LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	LTGRAY,	WHITE,
	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,
            WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE,	WHITE
};


/////////////////////////////////////////////////////////////////////////////
// CAdvGrid

CAdvGrid::CAdvGrid()
{
	m_nHorzPos = -1;
	m_pColType = new CUIntArray();
	m_pColType->SetSize(0);
	m_pColDefs = new CStringArray();
	m_pColDefs->SetSize(0);
	m_pImages = new CImageList();
	m_pMsgReceiver = NULL;
	m_pEditBox = NULL;
	m_pComboBox = NULL;
}

CAdvGrid::~CAdvGrid()
{
	if (m_pComboBox)
	{
		if (::IsWindow(m_pComboBox->m_hWnd))
			m_pComboBox->DestroyWindow();
		delete m_pComboBox;
	}

	if (m_pEditBox)
	{
		if (::IsWindow(m_pEditBox->m_hWnd))
			m_pEditBox->DestroyWindow();
		delete m_pEditBox;
	}

	m_pImgCheckedEnabled->DeleteObject();
	m_pImgUncheckedEnabled->DeleteObject();
	m_pImgCheckedDisabled->DeleteObject();
	m_pImgUncheckedDisabled->DeleteObject();

	delete m_pImgCheckedEnabled;
	delete m_pImgUncheckedEnabled;
	delete m_pImgCheckedDisabled;
	delete m_pImgUncheckedDisabled;

	delete m_pImages;
	delete m_pColType;
	delete m_pColDefs;
}


BEGIN_MESSAGE_MAP(CAdvGrid, CListCtrl)
	//{{AFX_MSG_MAP(CAdvGrid)
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_EN_KILLFOCUS(IDC_EDIT, OnKillfocusControl)
	ON_CBN_KILLFOCUS(IDC_COMBOBOX, OnKillfocusControl)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



CBitmap*	CAdvGrid::CreateBmp(int nState, int nEnabled)
{
	CBitmap*	pBmp = new CBitmap();
	WORD*		pBits;

	if (nState == BOX_CHECKED)
	{
		if (nEnabled == BOX_ENABLED)
			pBits = arrBoxCheckedEnabled;
		else
			pBits = arrBoxCheckedDisabled;
	}
	else
	{
		if (nEnabled == BOX_ENABLED)
			pBits = arrBoxUncheckedEnabled;
		else
			pBits = arrBoxUncheckedDisabled;
	}

	pBmp->CreateBitmap(BOX_IMAGE_SIZE, BOX_IMAGE_SIZE,
                       1, 
                       sizeof(WORD) * CHAR_BIT, pBits);
	return pBmp;
}

BOOL CAdvGrid::Create(const RECT& rect, CWnd* pParentWnd, UINT nID)
{
	DWORD	dwStyle = WS_CHILD | WS_VISIBLE | WS_BORDER | 
                LVS_ALIGNTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS;
	
	if (!CListCtrl::Create(dwStyle, rect, pParentWnd, nID))
		return FALSE;

	m_pImgCheckedEnabled = CreateBmp(BOX_CHECKED, BOX_ENABLED);
	m_pImgUncheckedEnabled = CreateBmp(BOX_UNCHECKED, BOX_ENABLED);
	m_pImgCheckedDisabled = CreateBmp(BOX_CHECKED, BOX_DISABLED);
	m_pImgUncheckedDisabled = CreateBmp(BOX_UNCHECKED, BOX_DISABLED);

	m_pImages->Create(BOX_IMAGE_SIZE, BOX_IMAGE_SIZE, ILC_COLOR, 4, 0);
	m_pImages->Add(m_pImgCheckedEnabled, RGB(0, 0, 0));
	m_pImages->Add(m_pImgUncheckedEnabled, RGB(0, 0, 0));
	m_pImages->Add(m_pImgCheckedDisabled, RGB(0, 0, 0));
	m_pImages->Add(m_pImgUncheckedDisabled, RGB(0, 0, 0));
	SetImageList(m_pImages, LVSIL_SMALL);

/*
	m_ImageList.Create(IDB_CHECKBOXIMG, 15, 0, RGB(255, 255, 255));
	m_EditBox.Create(WS_CHILD | WS_BORDER | ES_LEFT | ES_AUTOHSCROLL,
                     CRect(0, 0, 0, 0), this, IDC_EDIT);
	m_ComboBox.Create(WS_CHILD | WS_BORDER | CBS_DROPDOWN | WS_VSCROLL,
                      CRect(0, 0, 0, 0), this, IDC_COMBOBOX);
	m_EditBox.SetFont(GetFont(), FALSE);
	m_ComboBox.SetFont(GetFont(), FALSE);
*/
	SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_SUBITEMIMAGES | 
                     LVS_EX_FULLROWSELECT);

	return TRUE;
}

BOOL CAdvGrid::DestroyWindow() 
{
	m_pImages->DeleteImageList();
	return CListCtrl::DestroyWindow();
}

//	column manipulation functions
BOOL	CAdvGrid::InsertCol(const UINT nCol,
                            const char* lpszCaption,
                            const CColType typeCol,
                            const char* lpszDefault)
{
	if (GetColCount() == MAX_COL_COUNT)
		return FALSE;

	if (CListCtrl::InsertColumn(nCol, lpszCaption) == -1)
		return FALSE;

	CListCtrl::SetColumnWidth(nCol,
                              CListCtrl::GetStringWidth(lpszCaption) +
                                                        BOX_IMAGE_SIZE);

	m_pColType->InsertAt(nCol, (int)typeCol);
	m_pColDefs->InsertAt(nCol, lpszDefault);

	int i = GetRowCount()  - 1;
	while (i > -1 && SetCellText(i, nCol, lpszDefault))
		i--;
	if (i > -1)
	{
		DeleteCol(nCol);
		return FALSE;
	}
	
	return TRUE;
}

BOOL	CAdvGrid::DeleteCol(const UINT nCol)
{
	UINT nCurRow, nCurCol;

	GetCurSel(&nCurRow, &nCurCol);
	if (nCurCol == nCol)
	{
		if (nCurCol == GetColCount() - 1)	//	last column
			SetCurSel(nCurRow, nCurCol - 1);
	}
	if (!CListCtrl::DeleteColumn(nCol))
		return FALSE;
	m_pColType->RemoveAt(nCol);
	m_pColDefs->RemoveAt(nCol);

	return TRUE;
}

BOOL	CAdvGrid::ShowCol(const UINT nCol)
{
	if (nCol < GetColCount())
	{
		ArrangeColWidth(nCol);
		return TRUE;
	}
	return FALSE;
}

BOOL	CAdvGrid::HideCol(const UINT nCol)
{
	if (nCol < GetColCount())
	{
		UINT	nCurRow, nCurCol;

		SetColumnWidth(nCol, 0);
		GetCurSel(&nCurRow, &nCurCol);
		if (nCurCol == nCol)
		{
			if (!SetCurSel(nCurRow, nCurCol + 1))
			{
				if (nCurCol > 0)
					SetCurSel(nCurRow, nCurCol - 1);
			}
		}
		Invalidate();
		return TRUE;
	}
	return FALSE;
}

BOOL	CAdvGrid::GetHiddenColList(CStringArray* pArray)
{
	if (!pArray)
		return FALSE;

	LVCOLUMN	col;

	col.mask = LVCF_TEXT;
	col.pszText = new char[STRING_WIDTH];
	col.cchTextMax = STRING_WIDTH;

	for (UINT nCol = 0; nCol < GetColCount(); nCol++)
	{
		if (GetColumnWidth(nCol) == 0)
		{
			GetColumn(nCol, &col);
			pArray->Add(col.pszText);
		}
	}
	delete col.pszText;

	return TRUE;
}

BOOL	CAdvGrid::GetColIndex(const char* lpszCaption, UINT* pIndex)
{
	if (!lpszCaption)
		return FALSE;

	LVCOLUMN	col;

	col.mask = LVCF_TEXT;
	col.pszText = new char[STRING_WIDTH];
	col.cchTextMax = STRING_WIDTH;

	UINT nCol = 0;
	while (nCol < GetColCount())
	{
		GetColumn(nCol, &col);
		if (!stricmp(col.pszText, lpszCaption))
			break;
		nCol++;
	}
	delete col.pszText;

	if (nCol < GetColCount())
	{
		if (pIndex)
			*pIndex = nCol;
		return TRUE;
	}
	return FALSE;
}

BOOL	CAdvGrid::ArrangeColWidth(const UINT nCol)
{
	if (nCol < GetColCount())
	{
		int			nHdrWidth, nTextWidth;
		LVCOLUMN	col;

		SetColumnWidth(nCol, -1);
		nTextWidth = GetColumnWidth(nCol);

		col.mask = LVCF_TEXT;
		col.pszText = new char[STRING_WIDTH];
		col.cchTextMax = STRING_WIDTH;
		GetColumn(nCol, &col);

		if (nCol == 0)
			nHdrWidth = GetStringWidth(col.pszText) + 4 * BOX_IMAGE_SIZE;
		else
			nHdrWidth = GetStringWidth(col.pszText) + BOX_IMAGE_SIZE;

		if (nTextWidth < nHdrWidth)
			SetColumnWidth(nCol, nHdrWidth);
		delete col.pszText;
		Invalidate();
		return TRUE;
	}
	return FALSE;
}

//	row manipulation functions
BOOL	CAdvGrid::InsertRow(const UINT nRow)
{
	if (CListCtrl::InsertItem(nRow, "") == -1)
		return FALSE;
	LockWindowUpdate();
	for (int nCol = GetColCount() - 1; nCol > -1; nCol--)
		SetCellText(nRow, nCol, m_pColDefs->GetAt(nCol));
	UnlockWindowUpdate();

	return TRUE;
}

BOOL	CAdvGrid::DeleteRow(const UINT nRow)
{
	return CListCtrl::DeleteItem(nRow);
}

//	cell manipulation functions
BOOL	CAdvGrid::SetCellText(const UINT nRow,
                              const UINT nCol,
                              const char* lpszText)
{
	if (nRow >= GetRowCount() || nCol >= GetColCount())
		return FALSE;

	switch ((CColType)(m_pColType->GetAt(nCol)))
	{
	case (_editbox_):
	case (_comboeditbox_):
		{
			CListCtrl::SetItem(nRow, nCol, LVIF_IMAGE | LVIF_TEXT,
                               lpszText, -1, 0, 0, 0);
			ArrangeColWidth(nCol);
            if (m_pMsgReceiver)
            {
	            m_pMsgReceiver->SendMessage(GM_SETCELLTEXT, (WPARAM)nRow, (LPARAM)nCol);
            }
		}
		break;
	case (_checkbox_):
		if (!stricmp(lpszText, "true") || 
            !stricmp(lpszText, "1") || 
            !stricmp(lpszText, "yes"))
		{
			if (IsCellEnabled(nRow, nCol))
				CListCtrl::SetItem(nRow, nCol, LVIF_IMAGE, "", 
                                   ENABLED_CHECKED_IMG, 0, 0, 0);
			else
				CListCtrl::SetItem(nRow, nCol, LVIF_IMAGE, "", 
                                   DISABLED_CHECKED_IMG, 0, 0, 0);
		}
		else
		{
			if (IsCellEnabled(nRow, nCol))
				CListCtrl::SetItem(nRow, nCol, LVIF_IMAGE, "", 
                                   ENABLED_UNCHECKED_IMG, 0, 0, 0);
			else
				CListCtrl::SetItem(nRow, nCol, LVIF_IMAGE, "",
                                   DISABLED_UNCHECKED_IMG, 0, 0, 0);
		}
		break;
	case (_combobox_):
		{
			if (m_pMsgReceiver)
			{
				CAdvGridGetOptData	data;

				data.m_nRow = nRow;
				data.m_nCol = nCol;
				data.m_pArray = NULL;
				data.m_nResult = RES_OK;

				m_pMsgReceiver->SendMessage(GM_GETOPTIONS, 0, (LPARAM)&data);

				if (data.m_nResult == RES_OK && data.m_pArray)
				{
					int	i = 0;
					while (i < data.m_pArray->GetSize() && 
                           stricmp(lpszText, data.m_pArray->GetAt(i)))
						i++;

					if (i < data.m_pArray->GetSize())
					{
						CListCtrl::SetItem(nRow, nCol, LVIF_IMAGE | LVIF_TEXT,
                                           lpszText, -1, 0, 0, 0);
						ArrangeColWidth(nCol);
						return TRUE;
					}
				}
			}
			CListCtrl::SetItem(nRow, nCol, LVIF_IMAGE | LVIF_TEXT,
                               "", -1, 0, 0, 0);
			return FALSE;
		}
		break;
	default:
		return FALSE;
	}
	return TRUE;
}

BOOL	CAdvGrid::GetCellText(const UINT nRow,
                              const UINT nCol,
                              CString& sText)
{
	if (nRow >= GetRowCount() || nCol >= GetColCount())
		return FALSE;

	switch ((CColType)(m_pColType->GetAt(nCol)))
	{
	case (_editbox_):
	case (_comboeditbox_):
	case (_combobox_):
		sText = CListCtrl::GetItemText(nRow, nCol);
		break;
	case (_checkbox_):
		{
			LVITEM	item;

			item.mask = LVIF_IMAGE;
			item.iItem = nRow;
			item.iSubItem = nCol;
			CListCtrl::GetItem(&item);
			if (item.iImage == ENABLED_CHECKED_IMG ||
                item.iImage == DISABLED_CHECKED_IMG)
				sText = "TRUE";
			else
				sText = "FALSE";
		}
		break;
	default:
		return FALSE;
	}
	return TRUE;
}

BOOL	CAdvGrid::SetCellState(const UINT nRow,
                               const UINT nCol,
                               const BOOL bEnable)
{
	if (nRow >= GetRowCount())
		return FALSE;

	DWORD	dwMask = CListCtrl::GetItemData(nRow);

	if (bEnable)
		dwMask &= ~(1 << nCol);
	else
		dwMask |= (1 << nCol);

	CListCtrl::SetItemData(nRow, dwMask);	

	if ((CColType)(m_pColType->GetAt(nCol)) == _checkbox_)
	{
		CString	str;
		GetCellText(nRow, nCol, str);
		SetCellText(nRow, nCol, str);
	}

	return TRUE;
}


BOOL	CAdvGrid::IsCellEnabled(const UINT nRow, const UINT nCol)
{
	DWORD	dwMask = CListCtrl::GetItemData(nRow);
	return (dwMask & (1 << nCol)) == 0;
}

//	selection manipulation functions
BOOL	CAdvGrid::SetCurSel(const UINT nRow,
                            const UINT nCol,
                            const BOOL bToRight)
{
	if (nRow >= GetRowCount() || nCol >= GetColCount())
		return FALSE;
	
	UINT nNewCol = nCol;

	if (GetColumnWidth(nCol) == 0)
	{
		if (bToRight)
		{
			nNewCol++;

			while (nNewCol < GetColCount() && GetColumnWidth(nNewCol) == 0)
				nNewCol++;
			if (nNewCol >= GetColCount())
			{
				nNewCol = nCol - 1;

				while ((int)nNewCol > -1 && GetColumnWidth(nNewCol) == 0)
					nNewCol--;
				if ((int)nNewCol < 0)
					return FALSE;
			}
		}
		else
		{
			nNewCol--;

			while ((int)nNewCol > -1 && GetColumnWidth(nNewCol) == 0)
				nNewCol--;
			if ((int)nNewCol < 0)
			{
				nNewCol = nCol + 1;

				while (nNewCol < GetColCount() && GetColumnWidth(nNewCol) == 0)
					nNewCol++;

				if (nNewCol >= GetColCount())
					return FALSE;
			}
		}
	}

	CAdvGridGetOptData	data;
	data.m_nRow = nRow;
	data.m_nCol = nNewCol;
	data.m_nResult = RES_OK;

	if (m_pMsgReceiver)
	{
		m_pMsgReceiver->SendMessage(GM_SELCHANGED, 0, (LPARAM)&data);
		if (data.m_nResult == RES_CANCEL)
			return FALSE;
	}

	m_nHorzPos = nNewCol;
	int nOldRow = SetSelectionMark(nRow);
	SetItem(nOldRow, 0, LVIF_STATE , NULL, 0, 0, 
            LVIS_SELECTED | LVIS_FOCUSED, 0);
	SetItem(nRow, 0, LVIF_STATE , NULL, 0, LVIS_SELECTED | LVIS_FOCUSED, 
            LVIS_SELECTED | LVIS_FOCUSED, 0);

	return TRUE;
}

BOOL	CAdvGrid::GetCurSel(UINT* pRow, UINT* pCol)
{
	if (m_nHorzPos == -1 || GetSelectionMark() == -1)
		return FALSE;

	if (pRow)
		*pRow = GetSelectionMark();
	if (pCol)
		*pCol = m_nHorzPos;
	return TRUE;
}

//	control functions
BOOL	CAdvGrid::SetEditBox(CEdit* pEditBox)
{
	if (!pEditBox)
		pEditBox = new CEdit();

	if (m_pEditBox)
	{
		if (::IsWindow(m_pEditBox->m_hWnd))
			m_pEditBox->DestroyWindow();
		delete m_pEditBox;
	}

	m_pEditBox = pEditBox;
	if (::IsWindow(m_pEditBox->m_hWnd))
	{
		if (m_pEditBox->IsWindowVisible())
			m_pEditBox->ShowWindow(SW_HIDE);
		m_pEditBox->SetDlgCtrlID(IDC_EDIT);
		m_pEditBox->SetParent(this);
	}
	else
	{	
		m_pEditBox->Create(WS_CHILD | WS_BORDER | ES_LEFT | ES_AUTOHSCROLL,
                           CRect(0, 0, 0, 0), this, IDC_EDIT);
		m_pEditBox->SetFont(GetFont());
	}

	return TRUE;
}

BOOL	CAdvGrid::SetComboBox(CAdvComboBox* pComboBox)
{
	if (!pComboBox)
		pComboBox = new CAdvComboBox();

	if (m_pComboBox)
	{
		if (::IsWindow(m_pComboBox->m_hWnd))
			m_pComboBox->DestroyWindow();
		delete m_pComboBox;
	}

	m_pComboBox = pComboBox;
	if (::IsWindow(m_pComboBox->m_hWnd))
	{
		if (m_pComboBox->IsWindowVisible())
			m_pComboBox->ShowWindow(SW_HIDE);
		m_pComboBox->SetDlgCtrlID(IDC_EDIT);
		m_pComboBox->SetParent(this);
	}
	else
	{
		m_pComboBox->Create(CRect(0, 0, 0, 0), this, IDC_COMBOBOX);
		m_pComboBox->SetFont(GetFont());
	}

	return TRUE;
}


BOOL	CAdvGrid::ShowEditBox(const UINT nRow, const UINT nCol)
{
	if (nRow >= GetRowCount() || nCol >= GetColCount())
		return FALSE;

	CRect rect;
	if (nCol > 0)
		GetSubItemRect(nRow, nCol, LVIR_BOUNDS, rect);
	else
	{
		CRect	rect1;

		GetSubItemRect(nRow, 0, LVIR_BOUNDS, rect);
		GetSubItemRect(nRow, 1, LVIR_BOUNDS, rect1);
		rect.right = rect1.left;
	}
	if (!m_pEditBox)
		SetEditBox(m_pEditBox);

	m_pEditBox->MoveWindow(rect);
	
	CString	str;
	GetCellText(nRow, nCol, str);
	m_pEditBox->SetWindowText(str);
	m_pEditBox->ShowWindow(SW_SHOW);
	m_pEditBox->SetFocus();

	return TRUE;
}

BOOL	CAdvGrid::ShowComboBox(const UINT nRow, const UINT nCol)
{
	if (nRow >= GetRowCount() || nCol >= GetColCount())
		return FALSE;

	CRect rect;
	if (nCol > 0)
		GetSubItemRect(nRow, nCol, LVIR_BOUNDS, rect);
	else
	{
		CRect	rect1;

		GetSubItemRect(nRow, 0, LVIR_BOUNDS, rect);
		GetSubItemRect(nRow, 1, LVIR_BOUNDS, rect1);
		rect.right = rect1.left;
	}
	if (!m_pComboBox)
		SetComboBox(m_pComboBox);

	rect.bottom += COMBOLIST_HEIGHT;
	m_pComboBox->MoveWindow(rect);

	m_pComboBox->ResetContent();
	if (m_pMsgReceiver)
	{
		CAdvGridGetOptData	data;

		data.m_nRow = nRow;
		data.m_nCol = nCol;
		data.m_pArray = NULL;
		data.m_nResult = RES_OK;

		m_pMsgReceiver->SendMessage(GM_GETOPTIONS, 0, (LPARAM)&data);

		if (data.m_nResult == RES_OK && data.m_pArray)
		{
			for (int i = 0; i < data.m_pArray->GetSize(); i++)
				m_pComboBox->AddString(data.m_pArray->GetAt(i));
			m_pComboBox->Sort(FALSE);
		}
	}

	CString	str;
	GetCellText(nRow, nCol, str);
	m_pComboBox->SetWindowText(str);

	m_pComboBox->SetEditable(
                        (CColType)(m_pColType->GetAt(nCol)) == _comboeditbox_);

	m_pComboBox->ShowWindow(SW_SHOW);
	m_pComboBox->SetFocus();

//m_pComboBox->SetCurSel(0);

	return TRUE;
}

//	message handlers
void	CAdvGrid::OnPaint() 
{
	CListCtrl::OnPaint();

	UINT	nRow;
	UINT	nCol;
	if (GetColCount() && GetRowCount() && 
        GetCurSel(&nRow, &nCol) && GetColumnWidth(nCol) > 0 &&
	    (!m_pEditBox || !m_pEditBox->IsWindowVisible()) && 
        (!m_pComboBox || !m_pComboBox->IsWindowVisible()))
	{
		CRect	rect;

		if (nCol > 0)
			GetSubItemRect(nRow, nCol, LVIR_BOUNDS, rect);
		else
		{
			CRect	rect1;

			if ((CColType)(m_pColType->GetAt(nCol)) == _checkbox_)
				GetSubItemRect(nRow, 0, LVIR_ICON, rect);
			else
				GetSubItemRect(nRow, 0, LVIR_LABEL, rect);
			GetSubItemRect(nRow, 1, LVIR_LABEL, rect1);
			rect.right = rect1.left;
		}
		if ((CColType)(m_pColType->GetAt(nCol)) == _checkbox_)
			rect.left += BOX_IMAGE_SIZE + 1;
		rect.DeflateRect(1, 1);

		CDC*	pDC = GetDC();
		CBrush	brush;

		if (IsCellEnabled(nRow, nCol))
			brush.CreateSolidBrush(RGB(255, 255, 0));
		else
			brush.CreateSolidBrush(RGB(200, 200, 255));
		
		pDC->FrameRect(rect, &brush);
		brush.DeleteObject();
	
		ReleaseDC(pDC);
	}
}

void CAdvGrid::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	UINT	nRow, nCol;
	SHORT	vKey;
	CRect	rect;
	CRect	rClient;

	if (GetCurSel(&nRow, &nCol))
	{
		switch (nChar)
		{
		case (VK_LEFT):
			if (nCol > 0)
			{
				if (SetCurSel(nRow, nCol - 1, FALSE))
				{
					GetCurSel(&nRow, &nCol);
					GetSubItemRect(nRow, nCol, LVIR_BOUNDS, rect);
					if (rect.left < 0)
					{
						Scroll(CSize(rect.left, 0));
					}
					else
					{
						GetClientRect(rClient);
						if (rect.right > rClient.Width())
							Scroll(CSize(rect.right - rClient.Width(), 0));
					}

				}
			}
			return;
		case (VK_RIGHT):
			if (nCol < GetColCount() - 1)
				if (SetCurSel(nRow, nCol + 1, TRUE))
				{
					GetCurSel(&nRow, &nCol);
					GetSubItemRect(nRow, nCol, LVIR_BOUNDS, rect);
					GetClientRect(rClient);
					if (rect.right > rClient.Width())
						Scroll(CSize(rect.right - rClient.Width(), 0));
					else
					if (rect.left < 0)
						Scroll(CSize(rect.left, 0));
				}
			return;
		case (VK_PRIOR):
			vKey = GetAsyncKeyState(VK_CONTROL);
			if (vKey & 0x8000)
			{
				EnsureVisible(0, FALSE);
				SetCurSel(0, nCol);
				return;
			}
			break;
		case (VK_NEXT):
			vKey = GetAsyncKeyState(VK_CONTROL);
			if (vKey & 0x8000)
			{
				EnsureVisible(GetRowCount() - 1, FALSE);
				SetCurSel(GetRowCount() - 1, nCol);
				return;
			}
			break;
		case (VK_HOME):
			GetSubItemRect(nRow, 0, LVIR_BOUNDS, rect);
			if (rect.left < 0)
				Scroll(CSize(rect.left, 0));
			SetCurSel(nRow, 0);
			return;
		case (VK_END):
			GetSubItemRect(nRow, GetColCount() - 1, LVIR_BOUNDS, rect);
			GetClientRect(rClient);
			if (rect.right > rClient.Width())
				Scroll(CSize(rect.right - rClient.Width(), 0));
			SetCurSel(nRow, GetColCount() - 1);
			return;
		}
	}

	CListCtrl::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CAdvGrid::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CListCtrl::OnLButtonDown(nFlags, point);

	LVHITTESTINFO info;

	info.pt = point; 
	if (SubItemHitTest(&info) != -1)
	{
		UINT	nRow, nCol;

		nRow = info.iItem;
		nCol = info.iSubItem;

		if ((CColType)(m_pColType->GetAt(nCol)) == _checkbox_)
		{
			if (IsCellEnabled(nRow, nCol))
			{
				CRect rect;
				
				GetSubItemRect(nRow, nCol, LVIR_ICON, rect);
				if (rect.PtInRect(point))
				{
					CString	sText;

					GetCellText(nRow, nCol, sText);
					if (!sText.CompareNoCase("true"))
						SetCellText(nRow, nCol, "false");
					else
						SetCellText(nRow, nCol, "true");
				}
			}
		}
		SetCurSel(nRow, nCol);
	}
    else
    {
        SetSelectionMark(-1);
    }
	Invalidate();
}

void CAdvGrid::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	LVHITTESTINFO info;

	info.pt = point; 
	if (SubItemHitTest(&info) != -1)
	{
		switch ((CColType)(m_pColType->GetAt(info.iSubItem)))
		{
		case (_editbox_):
			{
			if (IsCellEnabled(info.iItem, info.iSubItem))
				ShowEditBox(info.iItem, info.iSubItem);
			}
			break;
		case (_combobox_):
		case (_comboeditbox_):
			{
			if (IsCellEnabled(info.iItem, info.iSubItem))
				ShowComboBox(info.iItem, info.iSubItem);
			}
			break;
		default:
			CListCtrl::OnLButtonDblClk(nFlags, point);
		}
	}	
}

void CAdvGrid::OnKillfocusControl() 
{
	CRect	rect;
	LVHITTESTINFO info;
	CString	str;

	CWnd*	pCtrl;

	if (m_pEditBox && m_pEditBox->IsWindowVisible())
		pCtrl = m_pEditBox;
	else
		pCtrl = m_pComboBox;

	if (pCtrl)
	{
		pCtrl->ShowWindow(SW_HIDE);
		pCtrl->GetWindowRect(rect);	
		ScreenToClient(rect);
		info.pt = rect.CenterPoint();
		SubItemHitTest(&info);

		pCtrl->GetWindowText(str);
		SetCellText(info.iItem, info.iSubItem, str);	
	}
}

BOOL CAdvGrid::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		UINT	nRow, nCol;

		if (GetCurSel(&nRow, &nCol))
		{
			if (pMsg->wParam == 13)
			{
				
				switch ((CColType)(m_pColType->GetAt(nCol)))
				{
				case (_editbox_):
					if (m_pEditBox && m_pEditBox->IsWindowVisible())
                    //	Enter when editing EditBox
					{
						if (pMsg->hwnd == m_pEditBox->m_hWnd)
							SetFocus();
					}
					else	//	Enter when standing on EditBox cell
					{
						if (IsCellEnabled(nRow, nCol))
							ShowEditBox(nRow, nCol);
						else
							BEEP;
					}
					return TRUE;
				case (_combobox_):
				case (_comboeditbox_):
					if (m_pComboBox && m_pComboBox->IsWindowVisible())
                    //	Enter when editing combobox
						SetFocus();
					else	//	Enter when standing on ComboBox cell
					{
						if (IsCellEnabled(nRow, nCol))
							ShowComboBox(nRow, nCol);
						else
							BEEP;
					}
					return TRUE;
				}
			}
			else
			if ((CColType)(m_pColType->GetAt(nCol)) == _checkbox_ 
                 && pMsg->wParam == ' ')
            //	Space when standing on CheckBox
			{
				if (IsCellEnabled(nRow, nCol))
				{
					CString	sText;

					GetCellText(nRow, nCol, sText);
					if (!sText.CompareNoCase("true"))
						SetCellText(nRow, nCol, "false");
					else
						SetCellText(nRow, nCol, "true");
				}
				return TRUE;
			}
		}
	}
	
	return CListCtrl::PreTranslateMessage(pMsg);
}
