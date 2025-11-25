#ifndef PropSheet_h_included
#define PropSheet_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       PropSheet.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Application properties sheet.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class PropSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(PropSheet)

public:
	PropSheet(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	PropSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	virtual ~PropSheet();
    enum {NUM_SHEETS = 3};

protected:
    virtual BOOL OnInitDialog();
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

    CPropertyPage*  m_pPropPage[NUM_SHEETS];
    UINT			m_uiLastActivePage; 
};

#endif // #ifndef PropSheet_h_included