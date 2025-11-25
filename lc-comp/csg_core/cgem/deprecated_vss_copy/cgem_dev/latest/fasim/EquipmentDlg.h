//*****************************************************************************
//
//  Revision Information:
//
//  $Revision:      1 $
//  $Date:          16.02.04 17:17 $
//  $Author:        Victor Dallakyan $
//
//*****************************************************************************
//
//  $Workfile:      EquipmentDlg.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2004
//
//  Version:        0.0.0.1
//
//  Date:           16/02/04
//
//  Author:         Victor Dallakyan
//
//  Description:    CEquipmentDlg dialog base class declaration.
//                  Interface for the CEquipmentDlg class.
//
//-----------------------------------------------------------------------------

#if !defined(AFX_EQUIPMENTDLG_H__57A27C27_6C8F_4DD3_875D_9196850A5541__INCLUDED_)
#define AFX_EQUIPMENTDLG_H__57A27C27_6C8F_4DD3_875D_9196850A5541__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CEquipmentDlg.h : header file
//

#include "commondefs.h"

/////////////////////////////////////////////////////////////////////////////
// CEquipmentDlg dialog

class CEquipmentDlg : public CDialog
{
private:
/**
    Image list for graphical denote the equipments.
*/
	CImageList	    m_ImgList;

/**
* Specifies the handle of the item in CTreeCtrl of equipments.
*/
//	HTREEITEM		m_hEquipment;

protected:
/**
* Active Equipments map. Map HEQUIPMENT to equip_info*
*/
	CMapPtrToPtr	m_mapActiveEquip;
    
/**
* List of Active Equipment numbers.
*/
    CList<HEQUIPMENT, HEQUIPMENT>	m_listActiveEquip;

/**
* All Equipments map. map HEQUIPMENT to equip_info*
*/
	CMapPtrToPtr*	m_pMapEquipment;

protected:

// Construction
public:
/**
* Standard constructor.
*
* @param pParent A pointer to the parent window.
*/	
	CEquipmentDlg(CWnd* pParent = NULL);

private:
    
/**     private:
* Insert Equipment in tree view control.
*
* @param hEquipment The number of Equipment.
*
* @param name The name (IP address and port) of Equipment.
*
* @return The handle of the new item (Equipment) if it is successful;
* otherwise, it is NULL.
*/
	HTREEITEM		InsertEquipment(HEQUIPMENT	hEquipment,
                                    const char* name);

/**     private:
* This function determines whether the given equipment is active or not.
*
* @param hEquipment The number of Equipment.
*
* @return TRUE if the equipment is active.
* Otherwise function returns FALSE.
*/
	BOOL			IsEquipmentActive(HEQUIPMENT hEquipment);

/**     private:
* Set Equipment as active or reset.
*
* @param hEquipment The number of Equipment.
*
* @param bActivate The indicator of the Equipment activation (TRUE) or 
* deactivation (FALSE).
*/
	void			ActivateEquipment(HEQUIPMENT hEquipment, BOOL bActivate);


/** 
* Get information structure.of the next active Equipment.
*
* @param hEquipment The reference to current Equipment number, which will 
* be replaced by the next Equipment number.
*
* @param hDirection The direction indicator:
* VK_DOWN the search is performed by number increase,
* VK_UP the search is performed by number decrease.
*
* @return The pointer to the information structure of the next 
* active Equipment. The equipments order is corresponded to equipment 
* (device) order in the Devices.ini config file.
*/
equip_info_S* GetNextEquipment(HEQUIPMENT& hEquipment,
                               UINT hDirection);

public:
/**
* Get Selected Equipment.
*
* @return The selected equipment number.
*/
	HEQUIPMENT	    GetSelectedEquipment();

/**
* This method retrieves the position of the head element 
* of the active Equipments list.
* The equipments order is corresponded to equipment (device) order 
* in the Devices.ini config file.
*
* @return The first active Equipment position in the list 
* of the active Equipments.
*/
    POSITION		GetFirstActiveEquipmentPos();

/**
* Get the nextaActive Equipment number. 
* The equipments order is corresponded to equipment (device) order 
* in the Devices.ini config file.
*
* @param rPosition The specification of a reference to a POSITION value 
* returned by a previous GetNext method call.
*
* @return The next Active Equipment number.
*/
	HEQUIPMENT	    GetNextActiveEquipment(POSITION& rPosition);

/**
* Get the next active Equipment position by its number. 
* The equipments order is corresponded to equipment (device) order 
* in the Devices.ini config file.
*
* @param hEquipment A reference to a Equipment order number.
*
* @return The next active Equipment position in the list 
* of the active Equipments.
*/
    POSITION        GetNextActiveEquipment(HEQUIPMENT& hEquipment);

/**
* Get number of the active Equipments.
*
* @return The number of active Equipments.
*/
    HEQUIPMENT	    GetActiveEquipmentsCount();

// Dialog Data
	//{{AFX_DATA(CEquipmentDlg)
	enum { IDD = IDD_EQUIPMENT };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEquipmentDlg)
	public:
    virtual BOOL Create(CWnd* pParentWnd, CMapPtrToPtr* pMapEquipment);
	virtual BOOL DestroyWindow();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CEquipmentDlg)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDblclkTree1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnGetdispinfoTree1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnClickTree1(NMHDR* pNMHDR, LRESULT* pResult);
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnKeydownTree1(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EQUIPMENTDLG_H__57A27C27_6C8F_4DD3_875D_9196850A5541__INCLUDED_)
