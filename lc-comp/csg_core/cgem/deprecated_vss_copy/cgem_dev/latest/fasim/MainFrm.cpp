// The method LRESULT	CMainFrame::OnEquipmentDetails(WPARAM wParam, LPARAM lParam)
//  is changed at 15.09.04
// Deleted class CReplyMsgsDlg and dialog, and ReplyMsgsDlg.h, ReplyMsgsDlg.cpp files Dec 29, 2004.
//Deleted 	ON_MESSAGE(UM_CMDSCHANGED, OnCmdListChanged)
// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "fasim.h"

#include "MainFrm.h"

#include "commondefs.h"
#include "ChildFrm.h"
#include <process.h>    /* _beginthread, _endthread */

#include <DIRECT.H>

#include "GemHost.h"

#include "HostCfg.h"
#include "FACmdCollection.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


const int MAX_CL_NAME = 256;
BOOL g_bIsSelectedEdit = FALSE;
BOOL g_bIsSelectedRichEdit = FALSE;
HWND g_hwndEdit;
HWND g_hwndRichEdit;

BOOL CALLBACK EnumChildProc(HWND hwndChild, LPARAM lParam);

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

IMPLEMENT_DYNAMIC(CMainFrame, CMDIFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CMDIFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_COMMAND(ID_VIEW_EQUIPMENTS, OnViewEquipments)
	ON_UPDATE_COMMAND_UI(ID_VIEW_EQUIPMENTS, OnUpdateViewEquipment)
	ON_COMMAND(ID_VIEW_CONSOLE, OnViewConsole)
	ON_WM_CLOSE()
	ON_COMMAND(ID_VIEW_SESSIONLOG, OnViewSessionlog)
	ON_UPDATE_COMMAND_UI(ID_VIEW_SESSIONLOG, OnUpdateViewSessionlog)
	ON_COMMAND(ID_SESSIONLOG_CLEAR, OnSessionlogClear)
	ON_UPDATE_COMMAND_UI(ID_SESSIONLOG_CLEAR, OnUpdateSessionlogClear)
	ON_COMMAND(ID_SESSIONLOG_SAVE, OnSessionlogSave)
	ON_UPDATE_COMMAND_UI(ID_SESSIONLOG_SAVE, OnUpdateSessionlogSave)
	ON_UPDATE_COMMAND_UI(ID_VIEW_CONSOLE, OnUpdateViewConsole)
	ON_COMMAND(ID_VIEW_CURRENT_EQUIPMENT, OnViewCurrentEquipment)
	ON_UPDATE_COMMAND_UI(ID_VIEW_CURRENT_EQUIPMENT, OnUpdateViewCurrentEquipment)
	ON_COMMAND(ID_HELP_USERMANUAL, OnHelpUsermanual)
	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_COMMAND(ID_EDIT_MESSAGEEDITOR, OnEditMessageeditor)
	ON_COMMAND(ID_EDIT_CLEAR_CONTENT, OnEditClearContent)
	ON_COMMAND(ID_EDIT_SELECT_ALL, OnEditSelectAll)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SELECT_ALL, OnUpdateEditSelectAll)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CLEAR_CONTENT, OnUpdateEditClearContent)
	ON_UPDATE_COMMAND_UI(ID_WINDOW_ARRANGE, OnUpdateWindowArrange)
	//}}AFX_MSG_MAP
	ON_MESSAGE(UM_EQUIPMENTDETAILS, OnEquipmentDetails)
    ON_MESSAGE(UM_COMMANDISSELECTED, OnCommandIsSelected)
	ON_MESSAGE(UM_CHILDCLOSED, OnChildClosed)
	ON_MESSAGE(UM_USRINPUT, OnUserInput)	
    ON_MESSAGE(WM_ADD_TEXT_TO_LOG, OnAddTextToLog)
    ON_MESSAGE(WM_ADD_SML_TO_LOG, OnAddSMLToLog)
    
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};


/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{
	m_bCmdChanged = FALSE;
	m_pConsole = new CSmartConsole();
}

CMainFrame::~CMainFrame()
{
	delete m_pConsole;
}

// Command was given in console
void	 OnConsoleInput(CSmartConsole* pConsole,
                        const char* szName,
                        CStringArray* arrParams,
                        void* pParam)
{
	CCommands*	pCommands = (CCommands*)pParam;
	CCommand*	pCmd = pCommands->GetCommand(szName);
	if (pCmd)
	{
		CString str, sPrmName;
		CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
		POSITION	pos = pMainFrame->GetFirstActiveEquipmentPos();
		if (pos)
		{
			str = pCmd->GetMsg();
			for (int i = 0; i < arrParams->GetSize(); i++)
			{
				sPrmName.Format("%%%d", i + 1);
				str.Replace(sPrmName, arrParams->GetAt(i));
			}
			pMainFrame->PostMessage(UM_USRINPUT, 0, 
                (LPARAM)pMainFrame->m_listCommands.AddTail(str));
		}
		else
			pConsole->Print("No equipment selected!", TT_ERROR);
	}
	else
		pConsole->Print("Invalid input!", TT_ERROR);	
}


int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	// TODO: Delete these three lines if you don't want the toolbar to
	//  be dockable
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndToolBar);

    //	get equipment info
    int nEquipments = InitDevices();
    if (nEquipments == -1)
        return -1;
    if (nEquipments == 0)
    {
        CString szMsg;
        szMsg.Format(_T("\"%s\" file not found or no equipment defined."), 
                        DVC_FILE_NAME);
        AfxMessageBox(szMsg, MB_OK | MB_ICONSTOP);
        return -1;
    }

    // Init Equipment information
    InitEquipmentMap();

//    m_plistEquipments = &m_listEquipments;
    m_pMapEquipment = &m_mapEquipment;

    //	equipment bar creation
	m_wndEquipmentBar.Create(this, 0, NULL, "Equipments", CFrameBar::btClose);
	m_wndEquipmentBar.EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndEquipmentBar, AFX_IDW_DOCKBAR_LEFT);
	ShowControlBar(&m_wndEquipmentBar, TRUE, FALSE);	
	m_EquipmentDlg.Create(&m_wndEquipmentBar, m_pMapEquipment);
	m_wndEquipmentBar.AttachChild(&m_EquipmentDlg, TRUE);

    //	console bar creation
	m_wndConsole.Create(this, 0, this, "Console", CFrameBar::btClose);
	m_wndConsole.EnableDocking(CBRS_ALIGN_ANY );
	DockControlBar(&m_wndConsole, AFX_IDW_DOCKBAR_BOTTOM);
    ShowControlBar(&m_wndConsole, TRUE, FALSE);	
    m_pConsole->Create(WS_CHILD | WS_VISIBLE, 
                       CRect(0, 0, 0, 0), &m_wndConsole, 0);
	m_pConsole->SetCommands(((CFASimApp*)AfxGetApp())->m_pCmdCollection);
	m_pConsole->SetInputCallback(OnConsoleInput);
	m_pConsole->SetInputCallbackParam(&((CFASimApp*)AfxGetApp())->m_commands);
	m_wndConsole.AttachChild(m_pConsole, TRUE);

    //	log bar creation
//AfxInitRichEdit();
	m_wndLog.Create(this, 0, this, "Session Log", CFrameBar::btClose);
	m_wndLog.EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndLog, AFX_IDW_DOCKBAR_BOTTOM);
    ShowControlBar(&m_wndLog, TRUE, FALSE);
	m_LogDlg.Create(&m_wndLog);
	m_wndLog.AttachChild(&m_LogDlg, TRUE);

    
TRACE("*** End of OnCreate CMainFrame\n");

	return 0;
}

void CMainFrame::OnDestroy() 
{
TRACE("*** Start  OnDestroy\n");
	m_EquipmentDlg.DestroyWindow();
//TRACE("*** End  m_EquipmentDlg.DestroyWindow\n");
	m_pConsole->DestroyWindow();
//TRACE("*** End  m_pConsole->DestroyWindow\n");
	m_LogDlg.DestroyWindow();
//TRACE("*** End  m_LogDlg.DestroyWindow\n");
	CMDIFrameWnd::OnDestroy();
TRACE("*** End  CMDIFrameWnd::OnDestroy();\n");
}


BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CMDIFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	cs.style = WS_OVERLAPPED | WS_CAPTION | FWS_ADDTOTITLE
		| WS_THICKFRAME | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_MAXIMIZE;

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef DEBUG
void CMainFrame::AssertValid() const
{
	CMDIFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CMDIFrameWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers

LRESULT	CMainFrame::OnEquipmentDetails(WPARAM wParam, LPARAM lParam)
{
	HEQUIPMENT hEquipment = (HEQUIPMENT)lParam;
	void*	p;
    if (hEquipment != INVALID_HANDLE && 
        m_pMapEquipment->Lookup((void*)hEquipment, p) && p)
	{
		void*	p;
		if (m_pMapEquipment->Lookup((void*)hEquipment, p) && p)
		{
			if (((equip_info_S*)p)->m_pDetailsWnd)
			{
				if (wParam == 1)
                {
                    // Close window
					((equip_info_S*)p)->m_pDetailsWnd->SendMessage(WM_CLOSE);
                    // Activate next opened Equipment (Session Log) DetailWnd window
                    POSITION	pos = GetFirstEquipmentPos();
                    for (HEQUIPMENT	iE = 0; 
                         iE < m_pMapEquipment->GetCount(); iE++)
                    {
                        equip_info_S* pEquipment = GetNextEquipment(pos);
                        if (pEquipment->m_hEquipment != hEquipment)
                        {
                            if (pEquipment->m_pDetailsWnd)
                            {
                                MDIActivate(pEquipment->m_pDetailsWnd);
                                break;
                            }
                        }
                    }
                    ///////////////////
                }
				else    //(wParam == 0)
                {
                    CWnd* pDetailsWnd = ((equip_info_S*)p)->m_pDetailsWnd;
					MDIActivate(pDetailsWnd);
                    if ( pDetailsWnd->IsZoomed())
                    {
                        CString szMFTitle; 
                        szMFTitle.LoadString(IDR_MAINFRAME);
                        SetWindowText(szMFTitle);//str);
                    }
                }
			}
			else
			{
				{
					CString	str;
					
					CWnd* pWnd = CreateNewChild(
                                    RUNTIME_CLASS(CChildFrame),
                                    IDR_FASIMTYPE /*???*/, 
                                    ((CFASimApp*)AfxGetApp())->m_hMDIMenu,
                                    ((CFASimApp*)AfxGetApp())->m_hMDIAccel);

                    // Creation Title
                    pWnd->SetIcon(AfxGetApp()->LoadIcon(IDR_CHILDICON), TRUE);
                    
					equip_info_S*	pInfo = (equip_info_S*)p;
                    CString szTitle;
                    szTitle.Format("Equipment %s", pInfo->m_sName);
                    ((CChildFrame*)pWnd)->SetTitle(szTitle);
                    pWnd->SetWindowText(szTitle);
                    //

					((CChildFrame*)pWnd)->SetEquipment(pInfo);
					((equip_info_S*)p)->m_pDetailsWnd = pWnd;

					Invalidate();
					UpdateWindow();

                    CString szMFTitle; 
                    szMFTitle.LoadString(IDR_MAINFRAME);
					//str.Format("Factory Automation Host Simulator - %s", szTitle);//pInfo->m_sName);
                    str.Format(_T("%s - %s"), szMFTitle, szTitle);
					SetWindowText(str);
				}
			}
		}
	}
    
    m_EquipmentDlg.SetFocus();

	return 0;
}

// Process UM_COMMANDISSELECTED message
LRESULT	CMainFrame::OnCommandIsSelected(WPARAM wParam, LPARAM lParam)
{
	CCommand* pCmd = (CCommand*)lParam;

    CICmd* pFACmd = new CFACmd(pCmd);

    m_pConsole->InsertCommand(pFACmd);

	return 0;
}
///////////////////////VV

LRESULT	CMainFrame::OnChildClosed(WPARAM wParam, LPARAM lParam)
{
    TRACE("*** OnChildClosedrted\n");
	void*	p;
	if (m_pMapEquipment->Lookup((void*)lParam, p) && p)
	{
		((equip_info_S*)p)->m_pDetailsWnd = NULL;
	}
	return 0;
}


void CMainFrame::OnViewCurrentEquipment() 
{
    TRACE("*** OnViewDetails\n");
	PostMessage(UM_EQUIPMENTDETAILS, 1, m_EquipmentDlg.GetSelectedEquipment());
}

void CMainFrame::OnUpdateViewCurrentEquipment(CCmdUI* pCmdUI) 
{
//	TRACE("*** OnUpdateViewDetails\n");
	HEQUIPMENT	hEquipment = m_EquipmentDlg.GetSelectedEquipment();
	if (m_wndEquipmentBar.IsVisible() && hEquipment != INVALID_HANDLE)
	{
		pCmdUI->Enable(TRUE);
		void*	p;
		if (m_pMapEquipment->Lookup((void*)hEquipment, p) && 
            p && 
            ((equip_info_S*)p)->m_pDetailsWnd)
        {
			pCmdUI->SetCheck(1);
        }
		else
        {
			pCmdUI->SetCheck(0);
        }
	}
	else
		pCmdUI->Enable(FALSE);
}

void CMainFrame::OnViewEquipments() 
{
	ShowControlBar(&m_wndEquipmentBar, !m_wndEquipmentBar.IsWindowVisible(), FALSE);	
}

void CMainFrame::OnUpdateViewEquipment(CCmdUI* pCmdUI) 
{
	if (m_wndEquipmentBar.IsWindowVisible())
		pCmdUI->SetCheck(1);
	else
		pCmdUI->SetCheck(0);	
}

void CMainFrame::OnViewConsole() 
{
	ShowControlBar(&m_wndConsole, !m_wndConsole.IsWindowVisible(), FALSE);
}

void CMainFrame::OnUpdateViewConsole(CCmdUI* pCmdUI) 
{
	if (m_wndConsole.IsWindowVisible())
		pCmdUI->SetCheck(1);
	else
		pCmdUI->SetCheck(0);	
}


void CMainFrame::OnClose() 
{
TRACE("*** Start  CMainFrame::OnClose\n");

    //Clean up procedure for created CGemHost objects
    for (int i = 0; i < m_gemObjects.size(); i++)
    {
        delete m_gemObjects[i];
    }

    //Clean up m_mapEquipment (see InitEquipmentMap).
    POSITION pos = m_mapEquipment.GetStartPosition();
    void	*key, *p;
    while (pos)
    {
	    m_mapEquipment.GetNextAssoc(pos, key, p);
	    if (p)
        {
            delete ((equip_info_S*)p)->m_pInfo;
		    delete (equip_info_S*)p;
        }
    }
    m_mapEquipment.RemoveAll();

	CMDIFrameWnd::OnClose();
}


void CMainFrame::OnEditCut() 
{
    if (g_bIsSelectedEdit)
    {
        ((CEdit*)FromHandle(g_hwndEdit))->Cut();
    }

    if (g_bIsSelectedRichEdit)
    {
        ((CRichEditCtrl*)FromHandle(g_hwndRichEdit))->Cut();
    }
}

void CMainFrame::OnEditCopy() 
{
    if (g_bIsSelectedEdit)
    {
        ((CEdit*)FromHandle(g_hwndEdit))->Copy();
    }

    if (g_bIsSelectedRichEdit)
    {
        ((CRichEditCtrl*)FromHandle(g_hwndRichEdit))->Copy();
    }

}

void CMainFrame::OnEditPaste() 
{
    if (g_bIsSelectedEdit)
    {
        ((CEdit*)FromHandle(g_hwndEdit))->Paste();
    }

    if (g_bIsSelectedRichEdit)
    {
        ((CRichEditCtrl*)FromHandle(g_hwndRichEdit))->Paste();
    }
}



void CMainFrame::OnEditClearContent() 
{

    if (g_bIsSelectedEdit)
    {
        CEdit* pEdit = (CEdit*)FromHandle(g_hwndEdit);
        pEdit->SetSel(0, -1);
        pEdit->ReplaceSel("");
    }

    if (g_bIsSelectedRichEdit)
    {
        if (g_hwndRichEdit == m_pConsole->GetSafeHwnd())
        {
            m_pConsole->Clear();
            return;
        }
        else
        {
            if (AfxMessageBox("Do you want to clear the session log?", 
                    MB_YESNO) == IDYES)
            {
                CRichEditCtrl* pEdit = (CRichEditCtrl*)FromHandle(g_hwndRichEdit);
                pEdit->SetSel(0, -1);
                pEdit->ReplaceSel("");
            }
        }
    }
}

void CMainFrame::OnEditSelectAll() 
{
    if (g_bIsSelectedEdit)
    {
        ((CEdit*)FromHandle(g_hwndEdit))->SetSel(0, -1);
    }

    if (g_bIsSelectedRichEdit)
    {
        ((CRichEditCtrl*)FromHandle(g_hwndRichEdit))->SetSel(0, -1);
    }

}


void CMainFrame::OnEditMessageeditor() 
{
	CCommandEditor	dlg;
	dlg.DoModal();	
}


void CMainFrame::OnViewSessionlog() 
{
	ShowControlBar(&m_wndLog, !m_wndLog.IsWindowVisible(), FALSE);	
}

void CMainFrame::OnUpdateViewSessionlog(CCmdUI* pCmdUI) 
{
	if (m_wndLog.IsWindowVisible())
		pCmdUI->SetCheck(1);
	else
		pCmdUI->SetCheck(0);	
}



void CMainFrame::AddLog(const char* szText, COLORREF dwColour)
{
	m_LogDlg.AddLog(szText, dwColour);
}

POSITION		CMainFrame::GetFirstActiveEquipmentPos()
{
	return m_EquipmentDlg.GetFirstActiveEquipmentPos();
}


HEQUIPMENT	CMainFrame::GetNextActiveEquipment(POSITION& pos)
{
	return m_EquipmentDlg.GetNextActiveEquipment(pos);
}


POSITION    CMainFrame::GetNextActiveEquipment(HEQUIPMENT& nEquipment)
{
	return m_EquipmentDlg.GetNextActiveEquipment(nEquipment);
}


POSITION		CMainFrame::GetFirstEquipmentPos()
{
    return m_pMapEquipment->GetStartPosition();
}

equip_info_S*	CMainFrame::GetNextEquipment(POSITION& pos)
{
	void	*key, *value;
	m_pMapEquipment->GetNextAssoc(pos, key, value);
	return (equip_info_S*)value;
}

equip_info_S*	CMainFrame::GetEquipment(HEQUIPMENT hEquipment)
{
	void*	p;
	if (m_pMapEquipment->Lookup((void*)hEquipment, p))
		return (equip_info_S*)p;
	return NULL;
}


CWnd*	CMainFrame::GetEquipmentDlg()
{
    return (CWnd*)(&m_EquipmentDlg);
}


// Process command which was given in console
LRESULT	CMainFrame::OnUserInput(WPARAM wParam, LPARAM lParam)
{
	POSITION	cmdPos = (POSITION)lParam;
	POSITION	pos = GetFirstActiveEquipmentPos();
	if (pos)
	{
        CString	sCmd = m_listCommands.GetAt(cmdPos);
    //	CLogItem*	item;
        HEQUIPMENT	hEquipment;
        CString	sEquipment;
        CString	strToLog;		
        equip_info_S*	pInfo;
		while (pos)
		{
			hEquipment = GetNextActiveEquipment(pos);
			UINT uiTicket = 0;
			BOOL bRes = SendSMLMsg(hEquipment, sCmd, &uiTicket);//, true);

            pInfo = GetEquipment(hEquipment);
            if (pInfo)
	            sEquipment.Format("%s ", pInfo->m_sName);
            else
	            sEquipment.Format("%d ", hEquipment);
            sEquipment.GetLength();

            if (bRes)
            {
                strToLog.Format(_T("Message has been sent to %s!"), sEquipment);
                m_pConsole->Print((LPCTSTR)strToLog, TT_INFO);
            }
            else
            {
                strToLog.Format(_T("Message has not been sent to %s!"), sEquipment);
                m_pConsole->Print((LPCTSTR)strToLog, TT_ERROR);
            }
		}
	}
	m_listCommands.RemoveAt(cmdPos);
	return 0;
}


void CMainFrame::OnSessionlogClear() 
{
    m_LogDlg.Clear();	
}

void CMainFrame::OnUpdateSessionlogClear(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(TRUE);	
}

void CMainFrame::OnSessionlogSave() 
{
    m_LogDlg.SaveAs();
}

void CMainFrame::OnUpdateSessionlogSave(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(TRUE);	
}



BOOL CMainFrame::GetEquipmentInfo(UINT uiEquipmentNo, EquipmentInfo*& pEquipment)
{
    equip_info* pEquip_Info = m_gemObjects[uiEquipmentNo]->GetEquipInfo();

    pEquipment->Id = uiEquipmentNo;
    pEquipment->iEquipmentOrderNumber = uiEquipmentNo;
    strcpy(pEquipment->szAddr, pEquip_Info->m_IP.c_str());
    pEquipment->uiPort = pEquip_Info->m_Port;
    return TRUE;
}


BOOL CMainFrame::SendSMLMsg(HEQUIPMENT	hEquipment, 
                            CString sCmd, 
                            UINT* pTicket)//,             bool bIsRequest)
{
    int nMinBufLength = sCmd.GetLength();
    char* pSML = sCmd.GetBuffer(nMinBufLength);

    bool bRes = m_gemObjects[hEquipment]->SendSMLMsg(pSML, pTicket);

    sCmd.ReleaseBuffer(nMinBufLength);

   return bRes;
}


///////////////////////////////////////////////////////////////////////////////
//  LRESULT CMainFrame::OnAddTextToLog(WPARAM wParam, LPARAM lParam)
//
//  Description:        Function implements the processing of the received 
//                      User Windows Message WM_ADD_TEXT_TO_LOG and adds the 
//                      text to Session log.
//
//  Arguments:  IN      WPARAM wParam -
//                      Contains the address of the adding text
//
//                      LPARAM lParam -
//                      Contains the index of text colour. The value 0 is 
//                      corresponded to Red colour RGB(255,0,0). 
//                      Otherwise the text is added with Blue colour 
//                      RGB(0,0,255).
//
//              OUT     N/A                   
//
//  Return Value:       LRESULT	: The identifier of message processing.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
LRESULT CMainFrame::OnAddTextToLog(WPARAM wParam, LPARAM lParam)
{
    COLORREF dwColour  = (COLORREF)wParam;
    CTXTMsgInfo* pCTXTMsgInfo = (CTXTMsgInfo*)lParam;
	HEQUIPMENT hEquipment = pCTXTMsgInfo->m_hEquipment;

    equip_info_S*	pEquip_Info_S = GetEquipment(hEquipment);

	if (pEquip_Info_S)
	{
		CWnd* pDetailsWnd = pEquip_Info_S->m_pDetailsWnd;
        
		char* pszText2 = pCTXTMsgInfo->m_pszText;

        if ( !pszText2 )
		{
			return 0;
		}

        CLogItem::log_type eLogType = CLogItem::log_diagnos;
        CGemHost::Text_Type text_type = 
            (CGemHost::Text_Type)pCTXTMsgInfo->m_uchType;
        switch(text_type)
        {
        case CGemHost::text_in_p:
            eLogType = CLogItem::log_in_p;
            break;
        case CGemHost::text_in_s:
            eLogType = CLogItem::log_in_s;
            break;
        case CGemHost::text_out_p:
            eLogType = CLogItem::log_out_p;
            break;
        case CGemHost::text_out_s:
            eLogType = CLogItem::log_out_s;
            break;
        case CGemHost::text_diagnos:
            eLogType = CLogItem::log_diagnos;
            break;
        }

        CString		str(pszText2);
        // Adds text to Equipment Detail window log
        CLogItem*	item = new CLogItem(eLogType, str);
        if (!pCTXTMsgInfo->m_success)
        {
            item->SetSuccess(false);
        }

        POSITION posItem = pEquip_Info_S->m_logBuf.AddLog(item);		
        if (pEquip_Info_S->m_pDetailsWnd)
			((CChildFrame*)(pEquip_Info_S->m_pDetailsWnd))->
                                AddLog(posItem,dwColour);
        
        // Adds text to common (Session) log window
		AddLog(str, dwColour);
	    }

    m_gemObjects[hEquipment]->deleteCTXTMsgInfo(pCTXTMsgInfo);
    return 0;
}

///////////////////////////////////////////////////////////////////////////////
//  LRESULT CMainFrame::OnAddSMLToLog(WPARAM wParam, LPARAM lParam)
//
//  Description:        Function implements the processing of the received 
//                      User Windows Message WM_ADD_SML_TO_LOG and adds the 
//                      SML Message text to Session and Equipment log.
//
//  Arguments:  IN      WPARAM wParam -
//                      Contains the address of the CSMLMsgInfo structure which
//                      contains the adding SML Message information.
//
//                      LPARAM lParam -
//                      Contains the index of text colour. The value 0 is 
//                      corresponded to Red colour RGB(255,0,0). 
//                      Otherwise the text is added with Blue colour 
//                      RGB(0,0,255).
//
//              OUT     N/A                   
//
//  Return Value:       LRESULT	: The identifier of message processing.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
LRESULT CMainFrame::OnAddSMLToLog(WPARAM wParam, LPARAM lParam)
{
    COLORREF crColour = (COLORREF)wParam;
	CSMLMsgInfo*	pCSMLMsgInfo = (CSMLMsgInfo*)lParam;

	HEQUIPMENT hEquipment = pCSMLMsgInfo->m_hEquipment;
    
    DWORD dwTicket = pCSMLMsgInfo->m_dwTicket;
	
	equip_info_S*	pEquip_Info_S = GetEquipment(hEquipment);

	if (pEquip_Info_S)
	{
		CWnd* pDetailsWnd = pEquip_Info_S->m_pDetailsWnd;
        
		char* szText2 = pCSMLMsgInfo->m_pszSMLText;

		if ( !szText2 )
		{
			return 0;
		}

		// Prepares the parameters to add text to 
        //  Equipment Session Log window log and common (Session) log window
        char* pDirection = NULL;
        CLogItem::log_type eLogType;
        CString		str(szText2);
		str += "\r\n";
        CGemHost::Msg_Direction msg_type = 
                    (CGemHost::Msg_Direction)pCSMLMsgInfo->m_bDirection;
        switch( msg_type )
        {
        case CGemHost::Primary_in:
            eLogType = CLogItem::log_in_p;
            pDirection = "<- Primary Message received from ";
            break;
        case CGemHost::Secondary_in:
            eLogType = CLogItem::log_in_s;
            pDirection = "<- Secondary Message received from ";
            break;
        case CGemHost::Primary_out:
            eLogType = CLogItem::log_out_p;
            pDirection = "-> Primary Message sent to ";
            break;
        case CGemHost::Secondary_out:
            eLogType = CLogItem::log_out_s;
            pDirection = "-> Secondary Message sent to ";
            break;
        }

        char* pszSuccess = "";
        if (!pCSMLMsgInfo->m_success)
        {
            pszSuccess = "unsuccessfully";
        }

        // prepare text to add to Log.
        str.Format("%s %s, ticket (%d) %s:\r\n%s\r\n", 
                    pDirection, pEquip_Info_S->m_sName, dwTicket,  pszSuccess,
                    szText2);

        // Adds text to Equipment Detail window log
        CLogItem*	item = new CLogItem(eLogType, str);
        if (!pCSMLMsgInfo->m_success)
        {
            item->SetSuccess(false);
        }
        
        POSITION posItem = pEquip_Info_S->m_logBuf.AddLog(item);
		if (pEquip_Info_S->m_pDetailsWnd)
			((CChildFrame*)(pEquip_Info_S->m_pDetailsWnd))->
                                AddLog(posItem,  crColour);

        // Adds text to common (Session) log window
		AddLog(str, crColour);
	}

    m_gemObjects[hEquipment]->deleteCSMLMsgInfo(pCSMLMsgInfo);
	return 0;     
}

///////////////////////////////////////////////////////////////////////////////
//  void CMainFrame::OnHelpUsermanual()
//
//  Description:        Function displays fasim help information.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A                   
//
//  Return Value:       N/A
//
//  Comments:           The help information is placed in separate file.
//
///////////////////////////////////////////////////////////////////////////////
void CMainFrame::OnHelpUsermanual() 
{
    //Getting the current working directory
    char buffer[MAX_PATH + 1];
    _getcwd(buffer, MAX_PATH);
    
    CString szCurDir;
    szCurDir.Format(_T("%s//%s"),
                buffer, CONFIG_FOLDER_NAME);

    HINSTANCE hInstance = 
		ShellExecute(this->m_hWnd, "open", HELP_FILE_NAME,
					NULL, szCurDir, SW_MAXIMIZE);

    if ((long)hInstance <= 32)
	{
        CString szMsg(_T("Help not available."));
        AfxMessageBox(szMsg, MB_ICONINFORMATION);
	}
}


//////////////////////////////////////////////////////////////////////////


//  private:    ////////////////////////////////////////////////////////////////
//  int CMainFrame::InitDevices()
//
//  Description:        Parser main function, which determines the appropriate 
//                      structures in configuration file and adds an appropriate
//                      object to list of Equipment and creates CGemHost object.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       int: The number of defined Equipments (Devices).
//
//  Comments:           Function can throw a number of exceptions if parsing 
//                      error is detected
//
////////////////////////////////////////////////////////////////////////////////
int CMainFrame::InitDevices()
{
    //prepare to read configuration data from appropriate ini file
    //Getting the current working directory
    char buffer[MAX_PATH + 1];
    _getcwd(buffer, MAX_PATH);
    CString szCurDir;

    szCurDir.Format(_T("%s//%s\\%s"),
                buffer, CONFIG_FOLDER_NAME, DVC_FILE_NAME);

    int nLen = szCurDir.GetLength();
    const char* pszConf = szCurDir.GetBuffer(nLen);

    char* sections = new char[MAX_DEVICE_COUNT * MAX_DEVICE_NAME_LEN];
    DWORD dwGet = 
    GetPrivateProfileSectionNames(sections,
                    (MAX_DEVICE_COUNT * MAX_DEVICE_NAME_LEN) - 1, pszConf);
    
    m_listEquipments.RemoveAll();    
    char* psect = sections;
    
    int nEquipNum = 0;
    while (*psect != '\0')
    {
        //Reading data under current section
        CHSMSDevice::INIT_DATA_PARAMS idp;
        idp.device_type = CHSMSDevice::DEVICE_HOST;

        //HSMS driver settings
        idp.ID    = GetPrivateProfileInt(psect, "ID", 0, pszConf);
                    GetPrivateProfileString(psect, "netaddr", "127.0.0.1", 
                                idp.host_data.szServerAddr, 256, pszConf);
        idp.Port  = GetPrivateProfileInt(psect, "Port", 0, pszConf);
        
        idp.init_data_buf_size      = 
                    GetPrivateProfileInt(psect, "buf_size", 0, pszConf);
        idp.init_data_vector_size   = 
                    GetPrivateProfileInt(psect, "vector_size", 0, pszConf);

        idp.T3              = GetPrivateProfileInt(psect, "T3", 0, pszConf);
        idp.host_data.T5    = GetPrivateProfileInt(psect, "T5", 0, pszConf);
        idp.host_data.T6    = GetPrivateProfileInt(psect, "T6", 0, pszConf);
        idp.host_data.CA    = GetPrivateProfileInt(psect, "CA", 0, pszConf);
        
#ifdef HSMS_LINUX
        //use data as is
#else
        //timeouts are represented in seconds
        idp.T3                      *= 1000;
        idp.host_data.T5            *= 1000;
        idp.host_data.T6            *= 1000;
        idp.host_data.CA            *= 1000;
#endif
    
        //create a new CGemHost object
        CGemHost* pGemHost = NULL;
        try
        {
            //pGemHost = new CGemHost(strCurDir.c_str(), idp);  
            pGemHost = new CGemHost(szCurDir, idp);  
        }
        catch(GemHostError::hsmsdriver_error)
        {
            CString szMsg;
            szMsg.Format(_T("Equipment #%d : %s (%d) definition error."
                            "\n\n Do you wish to continue?"), 
                            nEquipNum + 1,
                            idp.host_data.szServerAddr, idp.Port );

            int nPress = AfxMessageBox(szMsg, MB_YESNO | MB_ICONEXCLAMATION);
            if (nPress == IDNO)
            {
                nEquipNum = -1;
                break;
            }
            else
            {
                //go to next section
                psect += strlen(psect) + 1; 
                continue;
            }
            
        }
       
        equip_info* pInfo = pGemHost->GetEquipInfo();
        pInfo->m_IP = idp.host_data.szServerAddr;
        pInfo->m_Port = idp.Port;

        //store the CGemHost object gemObjects vector for later access and delete
        m_gemObjects.push_back(pGemHost);

        char szDev[256];
        //add the description string to the list
        sprintf(szDev, "%s:%d", idp.host_data.szServerAddr, idp.Port);
        m_listEquipments.AddTail(szDev);

        //go to next section
        psect += strlen(psect) + 1; 

        nEquipNum ++;
    }
    if (sections)
    {
        delete sections;
    }
    return nEquipNum;
}


//  private:    ////////////////////////////////////////////////////////////////
//  void CMainFrame::InitEquipmentMap()
//
//  Description:        Equipment map initialization
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Function can throw a number of exceptions if parsing 
//                      error is detected
//
////////////////////////////////////////////////////////////////////////////////
void CMainFrame::InitEquipmentMap()
{
    int nEquipCount = m_listEquipments.GetCount();
	equip_info_S*	pEquip_Info_S;

    int i = 0;
	for (i = 0; i < nEquipCount; i++)
	{
		pEquip_Info_S = new equip_info_S;
        pEquip_Info_S->m_pInfo = new EquipmentInfo;

        GetEquipmentInfo(i, pEquip_Info_S->m_pInfo);
		
        pEquip_Info_S->m_hEquipment = pEquip_Info_S->m_pInfo->Id;
		pEquip_Info_S->m_sName.Format("%s (%d)",
            pEquip_Info_S->m_pInfo->szAddr, pEquip_Info_S->m_pInfo->uiPort);

        pEquip_Info_S->m_hPos = NULL;
		pEquip_Info_S->m_pDetailsWnd = NULL;
		m_mapEquipment.SetAt((void*)pEquip_Info_S->m_hEquipment, pEquip_Info_S);
	}
}



void CMainFrame::OnUpdateEditCut(CCmdUI* pCmdUI) 
{
    BOOL bEnableCut = FALSE;
    CWnd* pWndFocus = GetFocus();
    HWND hWndFocus = pWndFocus->GetSafeHwnd();
    LONG nlWindowLong = GetWindowLong(hWndFocus, GWL_STYLE);

    RECT rcClient;
    g_bIsSelectedEdit = FALSE;
    g_bIsSelectedRichEdit = FALSE; 

    EnumChildWindows(AfxGetApp()->GetMainWnd()->m_hWnd, EnumChildProc, (LPARAM) &rcClient); 

    bEnableCut = !(nlWindowLong & ES_READONLY);
    bEnableCut &= g_bIsSelectedEdit || g_bIsSelectedRichEdit;

    if (bEnableCut && (hWndFocus == m_pConsole->m_hWnd))
    {
        bEnableCut = m_pConsole->GetSelEditing();
    }

    pCmdUI->Enable(bEnableCut);
}

void CMainFrame::OnUpdateEditCopy(CCmdUI* pCmdUI) 
{
    RECT rcClient;
    g_bIsSelectedEdit = FALSE;
    g_bIsSelectedRichEdit = FALSE; 

    EnumChildWindows(AfxGetApp()->GetMainWnd()->m_hWnd, EnumChildProc, (LPARAM) &rcClient); 

    pCmdUI->Enable(g_bIsSelectedEdit || g_bIsSelectedRichEdit);
}

void CMainFrame::OnUpdateEditPaste(CCmdUI* pCmdUI) 
{
    BOOL bEnablePaste = FALSE;

    CWnd* pWndFocus = GetFocus();
    HWND hWndFocus = pWndFocus->GetSafeHwnd();

    char szClassName[MAX_CL_NAME];
    int iRes = GetClassName(hWndFocus, szClassName, MAX_CL_NAME);

    LONG nlWindowLong = GetWindowLong(hWndFocus, GWL_STYLE);
    if ( strcmp(szClassName, "Edit") == 0)
    {
        bEnablePaste = !(nlWindowLong & ES_READONLY);
        g_bIsSelectedEdit = TRUE;
        g_hwndEdit = hWndFocus;
    }
    else if (strcmp(szClassName, "RICHEDIT") == 0)
    {
        bEnablePaste = !(nlWindowLong & ES_READONLY);
        g_bIsSelectedRichEdit = TRUE;
        g_hwndRichEdit = hWndFocus;
    }
    
    if (bEnablePaste && (hWndFocus == m_pConsole->m_hWnd))
    {
        bEnablePaste = m_pConsole->GetSelEditing();
    }

    if (bEnablePaste)
    {
        bEnablePaste = FALSE;
        if (::OpenClipboard(NULL))
	    {
            BOOL bIsClipboardFormatAvailable = IsClipboardFormatAvailable(CF_TEXT);
		    if (IsClipboardFormatAvailable(CF_TEXT))
		    {
                bEnablePaste = TRUE;
            }
            CloseClipboard();
        }
    }
    
    pCmdUI->Enable(bEnablePaste);
}

void CMainFrame::OnUpdateEditClearContent(CCmdUI* pCmdUI) 
{
    BOOL bEnableClearContent = FALSE;

    CWnd* pWndFocus = GetFocus();
    HWND hWndFocus = pWndFocus->GetSafeHwnd();

    char szClassName[MAX_CL_NAME];
    int iRes = GetClassName(hWndFocus, szClassName, MAX_CL_NAME);

    if( strcmp(szClassName, "Edit") == 0 )
    {
        bEnableClearContent = TRUE;
        g_bIsSelectedEdit = TRUE;
        g_hwndEdit = hWndFocus;
    }
    else if (strcmp(szClassName, "RICHEDIT") == 0)
    {
        bEnableClearContent = TRUE;
        g_bIsSelectedRichEdit = TRUE;
        g_hwndRichEdit = hWndFocus;
    }
    
    pCmdUI->Enable(bEnableClearContent);
}


void CMainFrame::OnUpdateEditSelectAll(CCmdUI* pCmdUI) 
{
    BOOL bEnableSelectAll = FALSE;

    CWnd* pWndFocus = GetFocus();
    HWND hWndFocus = pWndFocus->GetSafeHwnd();

    char szClassName[MAX_CL_NAME];
    int iRes = GetClassName(hWndFocus, szClassName, MAX_CL_NAME);

    if( strcmp(szClassName, "Edit") == 0 )
    {
        bEnableSelectAll = TRUE;
        g_bIsSelectedEdit = TRUE;
        g_hwndEdit = hWndFocus;
    }
    else if (strcmp(szClassName, "RICHEDIT") == 0)
    {
        bEnableSelectAll = TRUE;
        g_bIsSelectedRichEdit = TRUE;
        g_hwndRichEdit = hWndFocus;
    }
    
    pCmdUI->Enable(bEnableSelectAll);
}

void CMainFrame::OnUpdateWindowArrange(CCmdUI* pCmdUI) 
{
    bool bFoundIconicChild = false;    
    equip_info_S*	pInfo;
int nMapEquipmentCount = m_pMapEquipment->GetCount();
    for (HEQUIPMENT	hEquipment = 0; 
         hEquipment < nMapEquipmentCount; hEquipment++)
    {
	    void*	p;
        if (m_pMapEquipment->Lookup((void*)hEquipment, p) && p)
	    {
            pInfo = (equip_info_S*)p;
            if (pInfo->m_pDetailsWnd && pInfo->m_pDetailsWnd->IsIconic())
            {
                bFoundIconicChild = true;
                break;
            }

        }
    }

     if (bFoundIconicChild)
         pCmdUI->Enable(TRUE);
     else 
         pCmdUI->Enable(FALSE);
}


//  Checks: Is there a selected text in an Edit or RichEdit boxes.
//  The correspondence global variable
//      g_bIsSelectedEdit or g_bIsSelectedRichEdit takes on a TRUE value
//      
BOOL CALLBACK EnumChildProc(HWND hwndChild, LPARAM lParam) 
{ 
    char szClassName[MAX_CL_NAME];
    
    int iRes = GetClassName(hwndChild, szClassName, MAX_CL_NAME);

    if(strcmp(szClassName, "Edit") == 0)
    {
        int iChild = GetWindowLong(hwndChild, GWL_ID); 

        CEdit* pEdit = (CEdit*)CWnd::FromHandle(hwndChild);

        int iSelBegin = 0;
        int iSelEnd = 0;
        
        pEdit->GetSel(iSelBegin, iSelEnd);
                
        //if there is a selection and the focus is in current window
        if(iSelBegin != iSelEnd && (GetFocus() == hwndChild))
        {                
            g_bIsSelectedEdit |= TRUE;
            g_hwndEdit = hwndChild;
        }
    }
    else if(strcmp(szClassName, "RICHEDIT") == 0)
    {
        int iChild = GetWindowLong(hwndChild, GWL_ID); 

        CRichEditCtrl* pRichEdit = (CRichEditCtrl*)CWnd::FromHandle(hwndChild);

        CHARRANGE cr;
        pRichEdit->GetSel(cr);
                
        //if there is a selection and the focus is in current window
        if(cr.cpMin != cr.cpMax && (GetFocus() == hwndChild))
        {                
           g_bIsSelectedRichEdit |= TRUE;
           g_hwndRichEdit = hwndChild;
        }
    }
        
    return TRUE; 
} 

////    END     //////////////////////////////////////////////////////////////////////

