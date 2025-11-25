// Changed 2005 : 
//              Create
//              InsertEquipment,
//              OnGetdispinfoTree1
//	deleted  HTREEITEM		m_hEquipment;

//*****************************************************************************
//
//  Revision Information:
//
//  $Revision:      1 $
//  $Date:          16.08.03 19:28 $
//  $Author:        Victor Dallakyan $
//
//*****************************************************************************
//
//  $Workfile:      EquipmentDlg.cpp $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           16.08.03
//
//  Author:         Victor Dallakyan 
//
//  Description:    CEquipmentDlg Equipments window class implementation.
//
//-----------------------------------------------------------------------------

// EquipmentDlg.cpp : implementation file
//

#include "stdafx.h"
#include "FASIM.h"
#include "EquipmentDlg.h"
#include "commondefs.h"
#include "commands.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEquipmentDlg dialog

///////////////////////////////////////////////////////////////////////////////
//  CEquipmentDlg::CEquipmentDlg(CWnd* pParent /*=NULL*/)
//	: CDialog(CEquipmentDlg::IDD, pParent)
//  
//  Description:        Standard Constructor of the CEquipmentDlg class.
//
//  Arguments:  IN      CWnd* pParent -
//                      A pointer to parrent window classes.
//
//              OUT     N/A                   
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CEquipmentDlg::CEquipmentDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CEquipmentDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CEquipmentDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_mapActiveEquip.RemoveAll();
    m_listActiveEquip.RemoveAll();
}

///////////////////////////////////////////////////////////////////////////////
//  void CEquipmentDlg::DoDataExchange(CDataExchange* pDX)
//  
//  Description:        Exchange and validate dialog data of the CEquipmentDlg
//                      class object.
//
//  Arguments:  IN      CDataExchange* pDX -
//                      A pointer to the CDataExchange object which supports
//                      the dialog data exchange (DDX) and dialog data 
//                      validation (DDV) routines used by the MFC.
//
//              OUT     N/A                   
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void CEquipmentDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEquipmentDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEquipmentDlg, CDialog)
	//{{AFX_MSG_MAP(CEquipmentDlg)
	ON_WM_SIZE()
	ON_NOTIFY(NM_DBLCLK, IDC_TREE1, OnDblclkTree1)
	ON_NOTIFY(TVN_GETDISPINFO, IDC_TREE1, OnGetdispinfoTree1)
	ON_NOTIFY(NM_CLICK, IDC_TREE1, OnClickTree1)
	ON_NOTIFY(TVN_KEYDOWN, IDC_TREE1, OnKeydownTree1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

///////////////////////////////////////////////////////////////////////////////
// CEquipmentDlg message handlers

///////////////////////////////////////////////////////////////////////////////
//  BOOL CEquipmentDlg::Create(CWnd* pParentWnd,
//                             CMapPtrToPtr* pMapEquipment)
//
//  Description:        Create Equipment dialog window.
//
//  Arguments:  IN      CWnd* pParentWnd -
//                      A pointer to the parent window.
//
//                      CMapPtrToPtr* pMapEquipment -
//                      A pointer to the map of Equipments.
//
//              OUT     N/A
//
//  Return Value:       BOOL The TRUE if Equipment dialog window is created 
//                      successfully. Otherwise return value is FALSE.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
BOOL CEquipmentDlg::Create(CWnd* pParentWnd,
                           CMapPtrToPtr* pMapEquipment)
{
	if (CDialog::Create(IDD, pParentWnd))
	{
        m_pMapEquipment = pMapEquipment;
		//	initialize targets list
		CTreeCtrl*	pTree = (CTreeCtrl*)GetDlgItem(IDC_TREE1);
		CRect	rect;
		m_ImgList.Create(IDB_OBJ_PROP, 16, 0, RGB(255, 255, 255));
		pTree->SetImageList(&m_ImgList, TVSIL_NORMAL);

        //	fill the equipments
        equip_info_S*	pInfo;
        int nMapEquipmentCount = m_pMapEquipment->GetCount();
        for (HEQUIPMENT	hEquipment = 0; 
             hEquipment < nMapEquipmentCount; hEquipment++)
        {
	        void*	p;
            if (m_pMapEquipment->Lookup((void*)hEquipment, p) && p)
	        {
                pInfo = (equip_info_S*)p;
		        pInfo->m_hPos = 
                    InsertEquipment(pInfo->m_hEquipment, pInfo->m_sName);
            }
        }
		return TRUE;
	}
	return FALSE;
}


///////////////////////////////////////////////////////////////////////////////
//  HTREEITEM CEquipmentDlg::InsertEquipment(HEQUIPMENT	hEquipment,
//  										 const char* name)
//
//  Description:        Insert Equipment in tree view control.
//
//  Arguments:  IN      HEQUIPMENT	hEquipment -
//                      A number of Equipment.
//
//                      const char* name -
//                      The name (IP address and port) of Equipment.
//
//              OUT     N/A
//
//  Return Value:       HTREEITEM: The handle of the new item (Equyipment) 
//                      if it is successful; otherwise, it is NULL.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
HTREEITEM CEquipmentDlg::InsertEquipment(HEQUIPMENT	hEquipment,
										 const char* name)
{
	CTreeCtrl*	pTree = (CTreeCtrl*)GetDlgItem(IDC_TREE1);
	CString szName;
    szName.Format("%s", name);

//    HTREEITEM hItem = pTree->InsertItem(szName,
//                /*2, 3*/I_IMAGECALLBACK, I_IMAGECALLBACK, m_hEquipment);////VV
    HTREEITEM hItem = pTree->InsertItem(szName, I_IMAGECALLBACK, I_IMAGECALLBACK);
    if (hItem != NULL)
    {
        pTree->SetItemData(hItem, hEquipment);
        pTree->SetCheck(hItem, TRUE);
    }

	return hItem;
}


///////////////////////////////////////////////////////////////////////////////
//  BOOL CEquipmentDlg::DestroyWindow() 
//
//  Description:        Destroy Equipment dialog Window.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       BOOL: If the function succeeds, the return value is 
//                      nonzero. If the function fails, the return value is zero.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
BOOL CEquipmentDlg::DestroyWindow() 
{
	return CDialog::DestroyWindow();
}


// Implementation of the protected Generated message map functions


///////////////////////////////////////////////////////////////////////////////
//  void CEquipmentDlg::OnSize(UINT nType, int cx, int cy) 
//
//  Description:        This method is called after the window size has 
//                      changed.
//
//  Arguments:  IN      UINT nType -
//                      Specifies the type of resizing requested.
//
//                      int cx -
//                      Specifies the new width of the client area. 
//
//                      int cy -
//                      Specifies the new height of the client area. 
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void CEquipmentDlg::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	//	resize the equipment list
	CTreeCtrl*	pTree = (CTreeCtrl*)GetDlgItem(IDC_TREE1);	
	if (pTree && ::IsWindow(pTree->m_hWnd))
	{
		CRect	rect;
		GetClientRect(rect);
		rect.DeflateRect(2, 15, 2, 2);
		pTree->MoveWindow(rect);
	}
	
}

////////////////////////////////////////////////////////////////////////////////
//
//  HEQUIPMENT	CEquipmentDlg::GetSelectedEquipment()
//
//  Description:        Get Selected Equipment number.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       HEQUIPMENT The selected equipment number.
//
//  Comments:           N/A
//
////////////////////////////////////////////////////////////////////////////////
HEQUIPMENT	CEquipmentDlg::GetSelectedEquipment()
{
	CTreeCtrl*	pTree = (CTreeCtrl*)GetDlgItem(IDC_TREE1);
	if (pTree)
	{
		HTREEITEM		hItem = pTree->GetSelectedItem();
		//if (hItem && pTree->GetParentItem(hItem) == m_hEquipment)
        if (hItem)
			return (HEQUIPMENT)pTree->GetItemData(hItem);
	}
	return INVALID_HANDLE;
}

////////////////////////////////////////////////////////////////////////////////
//
//  HEQUIPMENT	CEquipmentDlg::GetSelectedEquipment()
//
//  Description:        Get Active Equipments Count.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       HEQUIPMENT: The Active Equipments Count.
//
//  Comments:           N/A
//
////////////////////////////////////////////////////////////////////////////////
HEQUIPMENT	    CEquipmentDlg::GetActiveEquipmentsCount()
{
    return (HEQUIPMENT)m_mapActiveEquip.GetCount();
}

///////////////


void CEquipmentDlg::OnGetdispinfoTree1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CTreeCtrl*	pTree = (CTreeCtrl*)GetDlgItem(IDC_TREE1);
	if (pTree)
	{
		TV_DISPINFO* pInfo = (TV_DISPINFO*)pNMHDR;

		if (pInfo->item.mask & TVIF_IMAGE)
		{
			if (IsEquipmentActive((HEQUIPMENT)pInfo->item.lParam))
				pInfo->item.iImage = 16;
			else
				pInfo->item.iImage = 2;
		}
		if (pInfo->item.mask & TVIF_SELECTEDIMAGE)
		{
			if (IsEquipmentActive((HEQUIPMENT)pInfo->item.lParam))
				pInfo->item.iSelectedImage = 17;
			else
				pInfo->item.iSelectedImage = 3;
		}

	}
	
	*pResult = 0;
}


void CEquipmentDlg::OnDblclkTree1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	HEQUIPMENT	hEquipment = GetSelectedEquipment();
	if (hEquipment != INVALID_HANDLE)
	{
		AfxGetMainWnd()->PostMessage(UM_EQUIPMENTDETAILS, 0, hEquipment);
		*pResult = 1;
	}
	else
		*pResult = 0;
}


void CEquipmentDlg::OnClickTree1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CTreeCtrl*	pTree = (CTreeCtrl*)GetDlgItem(IDC_TREE1);
    
	if (pTree)
	{
		POINT	pt;
		UINT	uiFlags;
		GetCursorPos(&pt);
		pTree->ScreenToClient(&pt);

		HTREEITEM hItem = pTree->HitTest(pt, &uiFlags);

		if (hItem && (uiFlags & TVHT_ONITEMICON))
		{
			HEQUIPMENT hEquipment = (HEQUIPMENT)pTree->GetItemData(hItem);
			ActivateEquipment(hEquipment, !IsEquipmentActive(hEquipment));
            pTree->Invalidate();
		}
        
		else if (hItem)
		{
            HEQUIPMENT hEquipment = (HEQUIPMENT)pTree->GetItemData(hItem);
            void*	p;
            if (m_pMapEquipment->Lookup((void*)hEquipment, p) && p)
	        {
                equip_info_S* pInfo = (equip_info_S*)p;
		        if (pInfo->m_pDetailsWnd)
                {
                    AfxGetMainWnd()->PostMessage(UM_EQUIPMENTDETAILS, 0, hEquipment);
                    *pResult = 1;
                }
            }
        }
	}

	*pResult = 0;
}

//**    private:   /////////////////////////////////////////////////////////////
//
//  BOOL	CEquipmentDlg::IsEquipmentActive(HEQUIPMENT hEquipment)
//
//  Description:        This function determines whether the given equipment
//                      is active or not.
//
//  Arguments:  IN      HEQUIPMENT hEquipment - 
//                      The Equipment number.
//
//              OUT     N/A
//
//  Return Value:       BOOL: TRUE if the equipment is active.
//                      Otherwise function returns FALSE.
//
//  Comments:           N/A
//
////////////////////////////////////////////////////////////////////////////////
BOOL	CEquipmentDlg::IsEquipmentActive(HEQUIPMENT hEquipment)
{
	void*	p;
	return m_mapActiveEquip.Lookup((void*)hEquipment, p);
}

//**    private:   /////////////////////////////////////////////////////////////
//
//  void CEquipmentDlg::ActivateEquipment(HEQUIPMENT hEquipment, BOOL bActivate)
//
//  Description:        Set Equipment as active or reset.
//
//  Arguments:  IN      HEQUIPMENT hEquipment - 
//                      The Equipment number.
//              
//                      BOOL bActivate -
//                      Indicates Equipment as active or not.
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
////////////////////////////////////////////////////////////////////////////////
void	CEquipmentDlg::ActivateEquipment(HEQUIPMENT hEquipment, BOOL bActivate)
{
	if (bActivate)
    {
		m_mapActiveEquip.SetAt((void*)hEquipment, NULL);
        
        POSITION pHead = m_listActiveEquip.GetHeadPosition();;
        POSITION pPosAfter = pHead;
        bool isFind = false;
        if (pHead)
            for (HEQUIPMENT iE = 0; iE < hEquipment; iE++)
            {
                POSITION pNext = m_listActiveEquip.Find((HEQUIPMENT)iE);
                if (pNext)
                {
                    pPosAfter = pNext;
                    isFind = true;
                }
            }
        if (isFind || !pHead)
            m_listActiveEquip.InsertAfter(pPosAfter,hEquipment);
        else if (pHead)
            m_listActiveEquip.InsertBefore(pHead,hEquipment);
    }
	else
    {
		m_mapActiveEquip.RemoveKey((void*)hEquipment);
        POSITION nPos = m_listActiveEquip.Find(hEquipment);
        m_listActiveEquip.RemoveAt(nPos);
    }
}

////////////////////////////////////////////////////////////////////////////////
//  HEQUIPMENT	CEquipmentDlg::GetNextActiveEquipment(POSITION& rPosition)
//
//  Description:        Get Next Active Equipment number.
//
//  Arguments:  IN      POSITION rPosition -
//                      The specification of a reference to a POSITION value 
//                      returned by a previous GetNext method call.
//
//              OUT     N/A
//
//  Return Value:       HEQUIPMENT The Next Active Equipment number.
//
//  Comments:           The equipments order is corresponded to equipment 
//                      (device) order in the Devices.ini config file.
//
////////////////////////////////////////////////////////////////////////////////
HEQUIPMENT	CEquipmentDlg::GetNextActiveEquipment(POSITION&  rPosition)
{
    return (HEQUIPMENT)m_listActiveEquip.GetNext(rPosition);
}

////////////////////////////////////////////////////////////////////////////////
//
//  POSITION    CEquipmentDlg::GetFirstActiveEquipmentPos()
//
//  Description:        Get First Active Equipment Position. .
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       POSITION: First Active Equipment Position.
//
//  Comments:           The equipments order is corresponded to equipment 
//                      (device) order in the Devices.ini config file.
//
////////////////////////////////////////////////////////////////////////////////
POSITION    CEquipmentDlg::GetFirstActiveEquipmentPos()
{ 
    return m_listActiveEquip.GetHeadPosition();
}


////////////////////////////////////////////////////////////////////////////////
// Generated message map functions

void CEquipmentDlg::OnOK() 
{
//	CDialog::OnOK();
}

void CEquipmentDlg::OnCancel() 
{
//	CDialog::OnCancel();
}

void CEquipmentDlg::OnKeydownTree1(NMHDR* pNMHDR, LRESULT* pResult) 
{
    *pResult = 0;

	TV_KEYDOWN* pTVKeyDown = (TV_KEYDOWN*)pNMHDR;

	// TODO: Add your control notification handler code here

    if (pTVKeyDown->wVKey == VK_UP ||
        pTVKeyDown->wVKey == VK_DOWN )
    {
        HEQUIPMENT	hEquipment = GetSelectedEquipment();
	    if (hEquipment != INVALID_HANDLE)
	    {
            equip_info_S* pInfoNext = 
                GetNextEquipment(hEquipment,pTVKeyDown->wVKey);
		    if (pInfoNext && pInfoNext->m_pDetailsWnd)
            {
                AfxGetMainWnd()->PostMessage(UM_EQUIPMENTDETAILS, 0, hEquipment);
		        *pResult = 1;
            }
	    }
    }

}

BOOL CEquipmentDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	switch (pMsg->message)
	{
        case (WM_KEYDOWN):
            {
				if (pMsg->wParam == VK_RETURN)
                {
	                HEQUIPMENT	hEquipment = GetSelectedEquipment();
	                if (hEquipment != INVALID_HANDLE)
	                {
                        if ((GetKeyState(VK_CONTROL) & 0x80) != 0)	//	ctrl is pressed
                        {
			                ActivateEquipment(hEquipment, !IsEquipmentActive(hEquipment));
                            CTreeCtrl*	pTree = (CTreeCtrl*)GetDlgItem(IDC_TREE1);
                            pTree->Invalidate();
                        }
                        else
                        {
                            AfxGetMainWnd()->PostMessage(UM_EQUIPMENTDETAILS, 0, hEquipment);
                        }
	                }
                }
		        
				if (pMsg->wParam == VK_ESCAPE)
                {
	                HEQUIPMENT	hEquipment = GetSelectedEquipment();
	                if (hEquipment != INVALID_HANDLE)
	                {
                        AfxGetMainWnd()->PostMessage(UM_EQUIPMENTDETAILS, 1, hEquipment);
	                }
                }
            }
			break;
    }
	//
    return CDialog::PreTranslateMessage(pMsg);
}


////////////////////////////////////////////////////////////////////////////////
//  POSITION CEquipmentDlg::GetNextActiveEquipment(HEQUIPMENT& hEquipment)

//
//  Description:        Get Next Active Equipment position.
//
//  Arguments:  IN      POSITION rPosition -
//                      The specification of a reference to a POSITION value 
//                      returned by a previous GetNext method call.
//
//              OUT     N/A
//
//  Return Value:       HEQUIPMENT The Next Active Equipment number.
//
//  Comments:           The equipments order is corresponded to equipment 
//                      (device) order in the Devices.ini config file.
//
////////////////////////////////////////////////////////////////////////////////
POSITION CEquipmentDlg::GetNextActiveEquipment(HEQUIPMENT& hEquipment)
{
    POSITION pHead = m_listActiveEquip.GetHeadPosition();;
    POSITION pNext = NULL;
    bool isFind = false;
    HEQUIPMENT iE = 0;
    if (pHead)
        for (HEQUIPMENT iE = hEquipment + 1;
                iE < m_listActiveEquip.GetCount(); iE++)
        {
            pNext = m_listActiveEquip.Find((HEQUIPMENT)iE);
            if (pNext)
            {
                isFind = true;
                break;
            }
        }
    if (isFind)
        hEquipment = iE;
    return pNext;
}

////////////////////////////////////////////////////////////////////////////////
//  equip_info_S* CEquipmentDlg::GetNextEquipment(HEQUIPMENT& hEquipment,
//                                                UINT hDirection);  
//
//  Description:        Get information structure.of the next active Equipment.
//
//  Arguments:  IN      UINT hDirection -
//                      The direction indicator:
//                          VK_DOWN the search is performed by number increase,
//                          VK_UP the search is performed by number decrease.
//
//              OUT     HEQUIPMENT& hEquipment -
//                      The reference to current Equipment number, which will 
//                      be replaced by the next Equipment number.
//
//  Return Value:       equip_info_S* The pointer to the information structure
//                      of the next active Equipment.
//
//  Comments:           The equipments order is corresponded to equipment 
//                      (device) order in the Devices.ini config file.
//
////////////////////////////////////////////////////////////////////////////////
equip_info_S* CEquipmentDlg::GetNextEquipment(HEQUIPMENT& hEquipment,
                                              UINT hDirection)
{
    equip_info_S*	pInfo = NULL;
    if (hEquipment == INVALID_HANDLE)
        return pInfo;
    
    int nMapEquipmentCount = m_pMapEquipment->GetCount();
    bool bIsFound = FALSE;
    
    HEQUIPMENT	iE = 0;
    void* p = NULL;
    if (hDirection == VK_DOWN)
    {
        for (iE = hEquipment + 1; iE < nMapEquipmentCount; iE++)
        {
            if (m_pMapEquipment->Lookup((void*)iE, p) && p)
	        {
                bIsFound = true;
                break;
            }
        }
    }
    if (hDirection == VK_UP && hEquipment > 0)
        for (iE = hEquipment - 1; iE >= 0; iE--)
        {
            if (m_pMapEquipment->Lookup((void*)iE, p) && p)
	        {
                bIsFound = true;
                break;
            }
        }

    if (bIsFound)
    {
        bIsFound = true;
        hEquipment = iE;
        pInfo = (equip_info_S*)p;
    }
    else
    {
        if (m_pMapEquipment->Lookup((void*)hEquipment, p) && p)
        {
            pInfo = (equip_info_S*)p;
        }
        else
            hEquipment = INVALID_HANDLE;
            
    }

    return pInfo;
}

