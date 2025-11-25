// ChildFrm.cpp : implementation of the CChildFrame class
//

#include "stdafx.h"
#include "fasim2.h"

#include "ChildFrm.h"

#include "fasim2Doc.h"

#include "MainFrm.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#define MAX_DEVICE_COUNT        200
#define MAX_DEVICE_NAME_LEN     10
#define MAX_VID_STR_LEN         1024
#define MAX_VID_NAME_LEN        2048

// definitions for CSplitterWnd
#define	CNSL_WND                 0
#define	SLOG_WND                 1

#define	UM_USRINPUT				WM_USER + 337   /* user input */
												/* LPARAM = POSITION in the m_arrCommands list */

void OnConsoleInput(CSmartConsole* pConsole,
                    const char* szName,
                    CStringArray* arrParams,
                    void* pParam);

void OnConsoleContxtMenu(CSmartConsole* pConsole,
                   std::vector<unsigned int>& vecToolbarItemIDs,
                   CPtrArray& arrayBmpPtr);

extern CFasim2App theApp;

/////////////////////////////////////////////////////////////////////////////
// CChildFrame

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
	//{{AFX_MSG_MAP(CChildFrame)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
    ON_MESSAGE(UM_USRINPUT, OnUserInput)
    ON_MESSAGE(WM_ADD_TO_EQ_LOG, OnAddToLog)
    ON_MESSAGE(WM_CONTROL_EQ_LOG,OnControlLog)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CChildFrame construction/destruction

CChildFrame::CChildFrame()
{
	// TODO: add member initialization code here
    m_pEqCfgData = NULL;
    m_pDrv = NULL;
    m_pHostCfgItem = NULL;
    
//    m_pSimlogger = theApp.getSimLogger();
}

CChildFrame::~CChildFrame()
{
    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
    pMainFrame->RemoveEqCfgData(m_pEqCfgData);

    delete m_pDrv;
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

BOOL CChildFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
	CRect	rect;
	GetClientRect(&rect);

	m_wndSplitter.CreateStatic(this, 2, 1, WS_CHILD | WS_VISIBLE,
        AFX_IDW_PANE_FIRST);

    m_wndSplitter.CreateView(CNSL_WND, 0, RUNTIME_CLASS(CSmartConsoleView),
        CSize(rect.Width(), rect.Height() / 3), pContext);

    m_wndSplitter.CreateView(SLOG_WND, 0, RUNTIME_CLASS(CSessionLogView),
        CSize(rect.Width(), rect.Height() *2 / 3), pContext);

	//
    SetActiveView((CView*)m_wndSplitter.GetPane(SLOG_WND,0));
    return TRUE;
    //
//    return CMDIChildWnd::OnCreateClient(lpcs, pContext);
}

int CChildFrame::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{

    SetIcon(AfxGetApp()->LoadIcon(IDR_CHILDICON), TRUE);

	if (CMDIChildWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
    
	// TODO: Add your specialized creation code here
    
    CFasim2App* pFasimApp = (CFasim2App*)AfxGetApp();
    m_bIsNewEqDoc = pFasimApp->GetFlagNewEqDoc();
    if (m_bIsNewEqDoc)
    {
        // branch work for new document
        pFasimApp->ResetFlagNewEqDoc();
        {
            
            CFasim2Doc* pDoc = (CFasim2Doc*)GetActiveDocument();
            m_pEqCfgData = pDoc->m_pEqCfgData;

            // Create HostCfgItem object
            m_pHostCfgItem = pDoc->CreateNewHostCfgItem();

            InitDevice();
        }
    }
    //
	return 0;
}


void CChildFrame::ActivateFrame(int nCmdShow) 
{
	// TODO: Add your specialized code here and/or call the base class
    CFasim2App* pFasimApp = (CFasim2App*)AfxGetApp();
    if (!m_bIsNewEqDoc)
    {
        CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
        CFasim2Doc* pDoc = (CFasim2Doc*)GetActiveDocument();

        BOOL bLoaded = pDoc->m_bLoaded;
        if (bLoaded)
        {
            pDoc->m_bLoaded = false;

            m_pEqCfgData  = pDoc->m_pEqCfgData;

            if (pMainFrame->IsExistEq(m_pEqCfgData))
            {
                pFasimApp->m_CloseWnd = this;
            }
            
            if (m_pEqCfgData->m_bCorrect)
            {
                // add Equipment to list to test existing of a new ones.
                pMainFrame->AddEqCfgData(m_pEqCfgData);

                // the Serialization have done and HostCfgItem object is created
                if (pDoc->m_pHostCfgItem)
                    m_pHostCfgItem = pDoc->m_pHostCfgItem;
                else
                {
                    // Create HostCfgItem object by m_pEqCfgData
                    m_pHostCfgItem = pDoc->CreateNewHostCfgItem();
                    //pDoc->m_pHostCfgItem = m_pHostCfgItem;
                }
        
                // Equipment doc is opened
                InitDevice();

                // Add Equipment name to document title
                pDoc->AddToTitle(m_pEqCfgData->GetEqName());
            }
            else
            {
                pFasimApp->m_CloseWnd = this;
            }
        }
        else
        {
            pFasimApp->m_CloseWnd = this;
        }
    }
    //
	CMDIChildWnd::ActivateFrame(nCmdShow);
}


CEqCfgData* CChildFrame::GetEqCfgData()
{
    return m_pEqCfgData;
}


// Init Device 
int CChildFrame::InitDevice()
{
    SetEquipment();

    return SetDevice();
}


//////////////////////////////////////////////////////////////////////////

//  private:    ////////////////////////////////////////////////////////////////
//  int CFasim2Doc::InitDevice(INIT_H_E_DATA_PARAMS* pEqData)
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
//                      Function is called from 
//                      int CChildFrame::OnCreate(LPCREATESTRUCT lpCreateStruct) 
//
////////////////////////////////////////////////////////////////////////////////
int CChildFrame::SetDevice()//CEqCfgData* pEqCfgData)
{
    //we want to receive the following reports 
    //from each host driver.
    fah::HDrvSim::RepStat repStat;
    repStat.m_bDiagReport = true;
    repStat.m_bSECSReport = true;
    repStat.m_bSMLReport  = true;

    //Create HSMS HOST driver.
    m_pDrv  = new fah::HDrvSim(m_pHostCfgItem, repStat, &m_logger);
    //m_pDrv  = new fah::HDrvSim(m_pHostCfgItem, repStat, m_pSimlogger);
    return 0;
}


//public:
//
void		CChildFrame::SetEquipment()
{
    m_pEqCfgData->m_pWnd = this;

    InitLog();

    SetConsole();
}


//  private:
void CChildFrame::InitLog()
{
    m_logger.m_pWnd = this;

    SetLogPrefixFilters();
    SetLogTypeFilters();

    CSessionLogView* pLogView = 
                        (CSessionLogView*)m_wndSplitter.GetPane(SLOG_WND, 0);
    
    //pLogView->SetLoggger((void*)&m_pSimlogger);
    pLogView->SetLoggger((void*)&m_logger);

    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();

    COLORREF crColour = RGB(0,0,0);
    SimLogger& simLogger = m_logger;
    {
    CString szLogText;
    szLogText.Format(_T("Session log of the %s:"), m_pEqCfgData->GetEqName());
    simLogger.add(Info, m_pHostCfgItem->getDesc().c_str(), (LPCTSTR)szLogText);
    }
    {
    CString szLogText;
    szLogText.Format(_T("  Device ID: %s"), m_pEqCfgData->GetIDStr());
    simLogger.add(Info, m_pHostCfgItem->getDesc().c_str(), (LPCTSTR)szLogText);
    }
    {
    CString szLogText;
    szLogText.Format(_T(" IP Address: %s"), m_pEqCfgData->GetNetAddress());
    simLogger.add(Info, m_pHostCfgItem->getDesc().c_str(), (LPCTSTR)szLogText);
    }
    {
    CString szLogText;
    szLogText.Format(_T("TCP/IP Port: %s"), m_pEqCfgData->GetNetPortStr());
    simLogger.add(Info, m_pHostCfgItem->getDesc().c_str(), (LPCTSTR)szLogText);
    }
    {
    CString szLogText;
    szLogText.Format(_T("         T3: %s"), m_pEqCfgData->GetT3ValueStr());
    simLogger.add(Info, m_pHostCfgItem->getDesc().c_str(), (LPCTSTR)szLogText);
    }
    {
    CString szLogText;
    szLogText.Format(_T("         T5: %s"), m_pEqCfgData->GetT5ValueStr());
    simLogger.add(Info, m_pHostCfgItem->getDesc().c_str(), (LPCTSTR)szLogText);
    }
    {
    CString szLogText;
    szLogText.Format(_T("         T6: %s"), m_pEqCfgData->GetT6ValueStr());
    simLogger.add(Info, m_pHostCfgItem->getDesc().c_str(), (LPCTSTR)szLogText);
    }
    {
    CString szLogText;
    szLogText.Format(_T("         CA: %s"), m_pEqCfgData->GetCAValueStr());
    simLogger.add(Info, m_pHostCfgItem->getDesc().c_str(), (LPCTSTR)szLogText);
    }
    {
    CString szLogText;
//    szLogText.Format(_T(""));
    simLogger.add(Info, m_pHostCfgItem->getDesc().c_str(), (LPCTSTR)szLogText);
    }
}

void CChildFrame::SetLogPrefixFilters()
{
    SimLogger& simLogger = m_logger;
    simLogger.EnableLogPrefixFilter(Log_Date, theApp.GetLogPrefixFilter(Log_Date));
    simLogger.EnableLogPrefixFilter(Log_Time, theApp.GetLogPrefixFilter(Log_Time));
    simLogger.EnableLogPrefixFilter(Log_From, theApp.GetLogPrefixFilter(Log_From));
    simLogger.EnableLogPrefixFilter(Log_Type, theApp.GetLogPrefixFilter(Log_Type));
}

void CChildFrame::SetLogTypeFilters()
{
    SimLogger& simLogger = m_logger;
    simLogger.EnableLogTypeFilter(Info, theApp.GetLogTypeFilter(Info));
    simLogger.EnableLogTypeFilter(PrgError, theApp.GetLogTypeFilter(PrgError));
    simLogger.EnableLogTypeFilter(DiagL01, theApp.GetLogTypeFilter(DiagL01));
    simLogger.EnableLogTypeFilter(DiagL03, theApp.GetLogTypeFilter(DiagL03));
    simLogger.EnableLogTypeFilter(DiagL04, theApp.GetLogTypeFilter(DiagL04));
    simLogger.EnableLogTypeFilter(DiagL06, theApp.GetLogTypeFilter(DiagL06));
    simLogger.EnableLogTypeFilter(DiagL07, theApp.GetLogTypeFilter(DiagL07));
    simLogger.EnableLogTypeFilter(DiagL08, theApp.GetLogTypeFilter(DiagL08));
    simLogger.EnableLogTypeFilter(DiagL09, theApp.GetLogTypeFilter(DiagL09));
}


HWND CChildFrame::GetConsoleHWND()
{
    CSmartConsoleView* pSmartConsoleView = 
                        (CSmartConsoleView*)m_wndSplitter.GetPane(CNSL_WND, 0);
    return pSmartConsoleView->GetConsoleHWND();
}

BOOL CChildFrame::GetConsoleSelEditing()
{
    CSmartConsoleView* pSmartConsoleView = 
                        (CSmartConsoleView*)m_wndSplitter.GetPane(CNSL_WND, 0);
    return (pSmartConsoleView->GetConsoleSelEditing());
}



void CChildFrame::SetConsole()
{
    CSmartConsoleView* pSmartConsoleView = 
                        (CSmartConsoleView*)m_wndSplitter.GetPane(CNSL_WND, 0);
    if (pSmartConsoleView)
    {
        //pSmartConsoleView->SetConsole(OnConsoleInput);
        pSmartConsoleView->SetConsole(OnConsoleInput, OnConsoleContxtMenu);
    }

}

void CChildFrame::SaveAsSessionLog()
{
    CSessionLogView* pLogView = 
                        (CSessionLogView*)m_wndSplitter.GetPane(SLOG_WND, 0);
    pLogView->SaveAs();
}

void CChildFrame::SetLogOptions()
{
    CSessionLogView* pLogView = 
                        (CSessionLogView*)m_wndSplitter.GetPane(SLOG_WND, 0);
    pLogView->SetLogOptions();
}


BOOL CChildFrame::SendSMLMsg(CString sCmd)
{
    const std::string sMsgSend(sCmd);
    std::string sMsgRecv;
    fah::eSMStat nSMStat = m_pDrv->sendSMLMsg(sMsgSend, sMsgRecv);

    if(nSMStat != fah::SM_OK)
    {
        CFasim2Doc* pDoc = (CFasim2Doc*)GetActiveDocument();
        fah::HostCfgItem* pCfg = pDoc->m_pHostCfgItem;
        m_logger.add(PrgError, pCfg->getDesc().c_str(), 
                     fah::HDrv::getSendStatusDesc(nSMStat));
    }

    return TRUE;    //bRes;
}

//////////////////////////////////////////////////////////////////////////
//  Process Windows messages

// Process command which was given in console
//    ON_MESSAGE(UM_USRINPUT, OnUserInput)
LRESULT	CChildFrame::OnUserInput(WPARAM wParam, LPARAM lParam)
{
	POSITION	cmdPos = (POSITION)lParam;
	{
        CString	sCmd = m_listCommands.GetAt(cmdPos);
        CString	sEquipment;
        CString	strToLog;		
		{
            BOOL bRes = SendSMLMsg(sCmd);
		}
	}
	m_listCommands.RemoveAt(cmdPos);
	return 0;
}

//    ON_MESSAGE(WM_ADD_TO_EQ_LOG, OnAddToLog)
LRESULT CChildFrame::OnAddToLog(WPARAM wParam, LPARAM lParam)
{
   	COLORREF crColour = (COLORREF)lParam;

    Logger::prm* pPrm = (Logger::prm*)wParam;
    LogType aLogType = pPrm->type;

    CSessionLogView* pLogView = 
                        (CSessionLogView*)m_wndSplitter.GetPane(SLOG_WND, 0);

    pLogView->AddLog((void*)pPrm);

    delete pPrm;
 
	return 0;
}

//ON_MESSAGE(WM_CONTROL_EQ_LOG, OnControlLog)
LRESULT CChildFrame::OnControlLog(WPARAM wParam, LPARAM lParam)
{
    SimLogger* pSimLogger = &m_logger;
    char* pText = "";
    if ((wParam & LOG_COMMON_CFG) == LOG_COMMON_CFG)
    {
        //pText = "Log Common configuration is changed";
        pText = "Log line max size is changed";
        CSessionLogView* pLogView = 
            (CSessionLogView*)m_wndSplitter.GetPane(SLOG_WND, 0);
        
        pLogView->SetLogMazSize();
        pSimLogger->add(Info, m_pHostCfgItem->getDesc().c_str(), pText);
    }
    if ((wParam & LOG_BGCOLOR) == LOG_BGCOLOR)
    {
        pText = "Log background is changed";
        // set log background in the CSessionLogDlg object.
        CSessionLogView* pLogView = 
                        (CSessionLogView*)m_wndSplitter.GetPane(SLOG_WND, 0);
        pLogView->SetLogBgColor();
        pSimLogger->add(Info, m_pHostCfgItem->getDesc().c_str(), pText);
    }
    if ((wParam & LOG_FGCOLOR) == LOG_FGCOLOR)
    {
        pText = "Log foreground is changed";
        // not need to keep in the CSessionLogDlg object.
        pSimLogger->add(Info, m_pHostCfgItem->getDesc().c_str(), pText);
    }
    if ((wParam & LOG_CHARFORMAT) == LOG_CHARFORMAT)
    {
        pText = "Log Font is changed";
        // set log font and keep it in the CSessionLogDlg object.
        CSessionLogView* pLogView = 
                        (CSessionLogView*)m_wndSplitter.GetPane(SLOG_WND, 0);
        pLogView->SetLogFont();
        pSimLogger->add(Info, m_pHostCfgItem->getDesc().c_str(), pText);
    }
    if ((wParam & LOG_FILTER) == LOG_FILTER)
    {
        pText = "Log filter is changed";
        pSimLogger->add(Info, m_pHostCfgItem->getDesc().c_str(), pText);
    }
    if ((wParam & LOG_PREFIX) == LOG_PREFIX)
    {
        pText = "Log prefix is changed";
        pSimLogger->add(Info, m_pHostCfgItem->getDesc().c_str(), pText);
    }
	return 0;
}



// Command was given in console
void OnConsoleInput(CSmartConsole* pConsole,
                    const char* szName,
                    CStringArray* arrParams,
                    void* pParam)
{
	CCommands*	pCommands = (CCommands*)pParam;
	CCommand*	pCmd = pCommands->GetCommand(szName);
    if (pCmd)
    {
        if (pCmd->GetParamsCount() ==  arrParams->GetSize())
	    {
		    CString str, sPrmName;

            // the pParentFrame is pointer to CChildFrame*
            CWnd* pParentFrame = pConsole->GetParentFrame();
		    {
			    str = pCmd->GetMsg();
			    for (int i = 0; i < arrParams->GetSize(); i++)
			    {
				    sPrmName.Format("%%%d", i + 1);
				    str.Replace(sPrmName, arrParams->GetAt(i));
			    }
                pParentFrame->PostMessage(UM_USRINPUT, 0, 
                    (LPARAM)((CChildFrame*)pParentFrame)->m_listCommands.AddTail(str));
		    }
	    }
        else
            pConsole->Print("Invalid input! Parameter count error.", TT_ERROR);
    }
	else
		pConsole->Print("Invalid input!", TT_ERROR);
}




// Right=Click in console
void OnConsoleContxtMenu(CSmartConsole* pConsole,
                   std::vector<unsigned int>& vecToolbarItemIDs,
                   CPtrArray& arrayBmpPtr)
//                    const char* szName,
//                    CStringArray* arrParams,
//                    void* pParam)
{
    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();

    pMainFrame->getToolBarBitmapArray(vecToolbarItemIDs, arrayBmpPtr);
}

//	CCommands*	pCommands = (CCommands*)pParam;
//	CCommand*	pCmd = pCommands->GetCommand(szName);
//    if (pCmd)
//    {
//        if (pCmd->GetParamsCount() ==  arrParams->GetSize())
//	    {
//		    CString str, sPrmName;
//
//            // the pParentFrame is pointer to CChildFrame*
//            CWnd* pParentFrame = pConsole->GetParentFrame();
//		    {
//			    str = pCmd->GetMsg();
//			    for (int i = 0; i < arrParams->GetSize(); i++)
//			    {
//				    sPrmName.Format("%%%d", i + 1);
//				    str.Replace(sPrmName, arrParams->GetAt(i));
//			    }
//                pParentFrame->PostMessage(UM_USRINPUT, 0, 
//                    (LPARAM)((CChildFrame*)pParentFrame)->m_listCommands.AddTail(str));
//		    }
//	    }
//        else
//            pConsole->Print("Invalid input! Parameter count error.", TT_ERROR);
//    }
//	else
//		pConsole->Print("Invalid input!", TT_ERROR);
//}





