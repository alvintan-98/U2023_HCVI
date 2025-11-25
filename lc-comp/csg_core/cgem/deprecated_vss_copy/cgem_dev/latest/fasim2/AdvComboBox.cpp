//*****************************************************************************
//
//  Revision Information:
//
//  ---------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          16.01.03 17:17 $
//  $Author:        Suren Baghdasaryan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      AdvComboBox.cpp $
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
//  Description:    Implementation for the CAdvComboBox class.
//
//-----------------------------------------------------------------------------

// AdvComboBox.cpp : implementation file
//

#include "stdafx.h"
#include "AdvComboBox.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAdvComboBox

CAdvComboBox::CAdvComboBox()
{
	m_bEditable = TRUE;
	m_sTyped = "";
}

CAdvComboBox::~CAdvComboBox()
{
}

BOOL	CAdvComboBox::Create(const RECT& rect, CWnd* pParentWnd, UINT nID)
{
	if (m_bEditable)
		return CComboBox::Create(WS_CHILD | WS_VISIBLE | WS_BORDER | 
                                 CBS_DROPDOWN | WS_VSCROLL | CBS_AUTOHSCROLL,
                                 rect, pParentWnd, nID);
	return CComboBox::Create(WS_CHILD | WS_VISIBLE | WS_BORDER | 
                             CBS_DROPDOWNLIST | WS_VSCROLL | CBS_AUTOHSCROLL,
                             rect, pParentWnd, nID);
}

void	CAdvComboBox::SetEditable(BOOL bEditable)
{
	if (m_bEditable != bEditable)
	{
		m_bEditable = bEditable;
		if (::IsWindow(m_hWnd))
		{
			DWORD	dwStyle = GetStyle();
			CRect	rect;
			CWnd*	pParentWnd = GetParent();
			UINT	nID = GetDlgCtrlID();
			CFont*	pFont = GetFont();
			CStringArray	arrStrings;
			CPtrArray		arrPointers;
			int		i, j;
			CString	str;

			arrStrings.SetSize(GetCount());
			arrPointers.SetSize(GetCount());

			for (i = 0; i < GetCount(); i++)
			{
				GetLBText(i, str);
				arrStrings.SetAt(i, str);				
				arrPointers.SetAt(i, GetItemDataPtr(i));
			}

			GetDroppedControlRect(rect);
			if (pParentWnd)
				pParentWnd->ScreenToClient(rect);

			GetWindowText(str);

			DestroyWindow();
			if (m_bEditable)
			{
				dwStyle &= ~CBS_DROPDOWNLIST;
				dwStyle |= CBS_DROPDOWN;
				CComboBox::Create(dwStyle, rect, pParentWnd, nID);
				SetWindowText(str);	//	restore text
			}
			else
			{
				dwStyle &= ~CBS_DROPDOWN;
				dwStyle |= CBS_DROPDOWNLIST;
				CComboBox::Create(dwStyle, rect, pParentWnd, nID);
			}
			SetFont(pFont);

			for (j = 0; j < i; j++)
			{			
				AddString(arrStrings.GetAt(j));
				SetItemDataPtr(j, arrPointers.GetAt(j));
			}

			if (!m_bEditable)		// if old text is an item then restore text
			{
				i = FindStringExact(-1, str);
				if (i != LB_ERR)
					SetCurSel(i);
			}
		}
	}
}

void	CAdvComboBox::Sort(BOOL bCaseSensitive)
{
	int	i, j;
	CString	str, sPrev;

	for (i = 1; i < GetCount(); i++)
	{
		GetLBText(i, str);
		j = i - 1;

		while (j > -1)
		{
			GetLBText(j, sPrev);
			if (bCaseSensitive)
			{
				if (str.Compare(sPrev) < 0)
	 				j--;
				else
					break;
			}
			else
			{
				if (str.CompareNoCase(sPrev) < 0)
	 				j--;
				else
					break;
			}
		}
		if (i != j + 1)
		{
			j++;
			DeleteString(i);
			InsertString(j, str);
		}
	}
}

BEGIN_MESSAGE_MAP(CAdvComboBox, CComboBox)
	//{{AFX_MSG_MAP(CAdvComboBox)
	ON_WM_CHAR()
	ON_CONTROL_REFLECT(CBN_DROPDOWN, OnDropdown)
	ON_CONTROL_REFLECT(CBN_CLOSEUP, OnCloseup)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAdvComboBox message handlers

void CAdvComboBox::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (!m_bEditable)
	{
		if (!iscntrl(nChar))
		{
			CString	str;

			str = m_sTyped + (char)nChar;
			int i = FindString(-1, str);
			if (i == LB_ERR)
				BEEP;
			else
			{
				m_sTyped = str;
				SetCurSel(i);
				if (FindString(i, m_sTyped) == i)
				{
					ShowDropDown(FALSE);	//	closeup
					SetCurSel(i);
				}
			}
			return;
		}
	}
	CComboBox::OnChar(nChar, nRepCnt, nFlags);
}

void CAdvComboBox::OnDropdown() 
{
	m_sTyped = "";	
}

void CAdvComboBox::OnCloseup() 
{
	m_sTyped = "";	
}
