#ifndef PropARAMSSheet_h_included
#define PropARAMSSheet_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       PropARAMSSheet.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS data sheet.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class PropARAMSSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(PropARAMSSheet)

public:
	PropARAMSSheet(UINT nIDCaption, CWnd* pParentWnd = NULL, 
        UINT iSelectPage = 0);
	PropARAMSSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, 
        UINT iSelectPage = 0);
	virtual ~PropARAMSSheet();
    enum {NUM_SHEETS = 4};

protected:
    virtual BOOL OnInitDialog();
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

    CPropertyPage*  m_pPropPage[NUM_SHEETS];
    UINT			m_uiLastActivePage; 
};

#endif // #ifndef PropARAMSSheet_h_included
