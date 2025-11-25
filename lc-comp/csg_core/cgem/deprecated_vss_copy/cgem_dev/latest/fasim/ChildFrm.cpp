// The method void CChildFrame::OnSetFocus(CWnd* pOldWnd) is chaned at 15.09.04


// ChildFrm.cpp : implementation of the CChildFrame class
//

#include "stdafx.h"
#include "fasim.h"

#include "ChildFrm.h"

#include "MainFrm.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CChildFrame

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
	//{{AFX_MSG_MAP(CChildFrame)
		ON_COMMAND(ID_FILE_CLOSE, OnFileClose)
		ON_WM_SETFOCUS()
		ON_WM_CREATE()
	ON_WM_SIZE()
	ON_MESSAGE(WM_CLOSE, OnClose)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
//	ON_MESSAGE(UM_VARVALCHANGED, OnVarValChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CChildFrame construction/destruction

CChildFrame::CChildFrame()
{
	m_pEquipment = NULL;
#ifndef SPLITTER
	m_pLogDlg = NULL;
#endif  // SPLITTER
}

CChildFrame::~CChildFrame()
{
}

BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	if( !CMDIChildWnd::PreCreateWindow(cs) )
		return FALSE;

	cs.dwExStyle &= ~WS_EX_CLIENTEDGE;
	cs.lpszClass = AfxRegisterWndClass(0);

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CChildFrame diagnostics

#ifdef DEBUG
void CChildFrame::AssertValid() const
{
	CMDIChildWnd::AssertValid();
}

void CChildFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CChildFrame message handlers

void CChildFrame::OnFileClose() 
{
	// To close the frame, just send a WM_CLOSE, which is the equivalent
	// choosing close from the system menu.

	SendMessage(WM_CLOSE);
}

void CChildFrame::OnSetFocus(CWnd* pOldWnd) 
{
    equip_info_S* pEquipment = m_pEquipment;
    if (pEquipment)
    {
        HEQUIPMENT hEquipment = pEquipment->m_hEquipment;
        HTREEITEM  hTreePos = pEquipment->m_hPos;

        CMainFrame* pWnd = (CMainFrame*)AfxGetMainWnd();
        CTreeCtrl* pTree = (CTreeCtrl*)pWnd->GetEquipmentDlg()->GetDlgItem(IDC_TREE1);
        pTree->SelectItem(m_pEquipment->m_hPos);
    }
    //
	CMDIChildWnd::OnSetFocus(pOldWnd);
}

BOOL CChildFrame::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) 
{
	// let the view have first crack at the command
//	if (m_wndView.OnCmdMsg(nID, nCode, pExtra, pHandlerInfo))
//		return TRUE;

	// otherwise, do default handling
	return CMDIChildWnd::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}


BOOL CChildFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
#ifdef SPLITTER
	CRect	rect;
	GetClientRect(&rect);

	m_wndSplitter.CreateStatic(this, 2, 1, WS_CHILD | WS_VISIBLE,
        AFX_IDW_PANE_FIRST);

	m_wndSplitter.CreateView(0, 0, RUNTIME_CLASS(CDetailsView),
//      CSize(rect.Width() / 2, rect.Height() / 2), pContext);
        CSize(rect.Width() / 2, 0), pContext);
    
	m_wndSplitter.CreateView(1, 0, RUNTIME_CLASS(CCommandView),
        CSize(rect.Width() / 2, 0), pContext);
#endif  // SPLITTER
    
	return CMDIChildWnd::OnCreateClient(lpcs, pContext);
}


LRESULT CChildFrame::OnClose(WPARAM wParam, LPARAM lParam)
{
    AfxGetMainWnd()->SendMessage(UM_CHILDCLOSED, 
        0, m_pEquipment->m_hEquipment);
    //
	CMDIChildWnd::OnClose();
	return 0;
}


int CChildFrame::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CMDIChildWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
/*
	// create a view to occupy the client area of the frame
	if (!m_pwndView->Create(NULL, NULL, AFX_WS_DEFAULT_VIEW, 
		CRect(0, 0, 0, 0), this, AFX_IDW_PANE_FIRST, NULL))
	{
		TRACE0("Failed to create view window\n");
		return -1;
	}
*/
#ifndef SPLITTER
    m_pLogDlg = new CSessionLogDlg;
    m_pLogDlg->Create(this);
#endif  // SPLITTER

	return 0;
}


void CChildFrame::OnSize(UINT nType, int cx, int cy) 
{
	CMDIChildWnd::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here
    if (nType == SIZE_MAXIMIZED)
    {
        // Window has been maximized. 
        CString szMFTitle;
        szMFTitle.LoadString(IDR_MAINFRAME);
        ((CMainFrame*)AfxGetMainWnd())->SetWindowText(szMFTitle);
    }

#ifndef SPLITTER
    LPARAM size = MAKELONG(cx,cy);

    CRect rect;
    GetClientRect(&rect);
    rect.bottom = cy;
    rect.right = cx;
    //this->MoveWindow(rect);

	ArrangeControls();
#endif  // SPLITTER
}

void CChildFrame::OnDestroy() 
{
	CMDIChildWnd::OnDestroy();
	
	// TODO: Add your message handler code here
#ifndef SPLITTER
    m_pLogDlg->DestroyWindow();
    delete m_pLogDlg;
#endif  // SPLITTER
}



//////////////////////////////////////////////////////////////////////////
//  Operations

//  public  ///////////////////////////////////////////////////////////////////
//  equip_info_S*   CChildFrame::GetEquipment()
//
//  Description         Get pointer to the  Equipment information structure.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A                   
//
//  Return Value:       equip_info_S*: The pointer to the  Equipment information structure.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
equip_info_S*   CChildFrame::GetEquipment()
{
    return m_pEquipment;
}

//public:
//
void		CChildFrame::SetEquipment(equip_info_S* pEquipment)
{ 
	m_pEquipment = pEquipment; 

	if (m_pEquipment)
	{
#ifdef SPLITTER
//		CCommandView* pCmdView = (CCommandView*)m_wndSplitter.GetPane(1, 0);
//		if (pCmdView)
//			pCmdView->SetLog(&(m_pEquipment->m_logBuf));
        CDetailsView* pDetailsView = 
                                (CDetailsView*)m_wndSplitter.GetPane(0, 0);
		if (pDetailsView)
			pDetailsView->SetEquipment(m_pEquipment);
#endif  // SPLITTER
        SetLog(&(m_pEquipment->m_logBuf));
	}
}


//  private:
void CChildFrame::SetLog(CLogBuf* pLog)
{
#ifdef SPLITTER
		CCommandView* pCmdView = (CCommandView*)m_wndSplitter.GetPane(1, 0);
		if (pCmdView)
			pCmdView->SetLog(pLog);
#else
	POSITION	pos = pLog->GetFirstItemPos();
    while (pos)
	{
		CLogItem*	pItem = pLog->GetNextItem(pos);

        // Colour determination
        COLORREF crColour = RGB(0,0,0);
        if ( pItem->GetSuccess() )
        {
            switch( pItem->GetType() )
            {
            case CLogItem::log_in_p:    crColour = COLOR_IN_P;      break;
            case CLogItem::log_in_s:    crColour = COLOR_IN_S;      break;
            case CLogItem::log_out_p:   crColour = COLOR_OUT_P;     break;
            case CLogItem::log_out_s:   crColour = COLOR_OUT_S;     break;
            case CLogItem::log_diagnos: crColour = COLOR_DIAGNOSTIC;break;
            }
        }
        else
        {
            crColour = COLOR_UNSUCCESS;
        }
        
        // Add to Equipment Detail window Log
        m_pLogDlg->AddLog(pItem->GetText(), crColour);
	}
#endif  // SPLITTER
}

//  public  ///////////////////////////////////////////////////////////////////
//  void		CChildFrame::AddLog(POSITION pos,   COLORREF crColour)
//
//  Description         Add Equipment log text to Equipment window.
//
//  Arguments:  IN      POSITION pos - 
//                      A text position in the Equipment log buffer.
//
//                      COLORREF crColour - 
//                      Specifies the COLORREF value for text colour.	
//
//              OUT     N/A                   
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////

void		CChildFrame::AddLog(POSITION pos,   COLORREF crColour)
{
#ifdef SPLITTER
	CCommandView* pView = (CCommandView*)m_wndSplitter.GetPane(1, 0);
    pView->AddLog(&(m_pEquipment->m_logBuf), pos, crColour);
#else
	CLogItem* pItem = m_pEquipment->m_logBuf.GetAt(pos);
    m_pLogDlg->AddLog(pItem->GetText(), crColour);
#endif  // SPLITTER
}




//  private:
void	CChildFrame::ArrangeControls()
{
#ifdef SPLITTER
    return;
#else
	//	resize controls
	if (::IsWindow(m_pLogDlg->m_hWnd))
	{
		CRect		rect;
		GetClientRect(rect);
		m_pLogDlg->MoveWindow(rect);
		//	repaint after resizing
		Invalidate();
		UpdateWindow();
	}
#endif  // SPLITTER

}


