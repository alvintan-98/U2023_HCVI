// DateTimeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "cgemasl.h"
#include "cgemaslDlg.h"
#include "DateTimeDlg.h"

#include <assert.h>

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DateTimeDlg dialog


DateTimeDlg::DateTimeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(DateTimeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(DateTimeDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_thRequestTime = NULL;

	cgemaslDlg* pMainDlg = (cgemaslDlg*)AfxGetApp()->GetMainWnd();
    m_pGem = &(pMainDlg->getGEM());
}

DateTimeDlg::~DateTimeDlg()
{
    if(m_thRequestTime)
    {
        delete m_thRequestTime;
	    m_thRequestTime = NULL;
    }
}

void DateTimeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DateTimeDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DateTimeDlg, CDialog)
	//{{AFX_MSG_MAP(DateTimeDlg)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_GETTIME, OnButtonGettime)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DateTimeDlg message handlers

BOOL DateTimeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
    getDateTime();

    SetTimer(2, 10, NULL);
    SetTimer(2, 1000, NULL);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DateTimeDlg::OnTimer(UINT nIDEvent) 
{
	if (nIDEvent == 2)
	{
	    getDateTime();	
    }
	
	CDialog::OnTimer(nIDEvent);
}

void DateTimeDlg::getDateTime()
{
    CTime t = CTime::GetCurrentTime();
	CString strEquipDate = t.Format("%m.%d.%Y");
	CString strEquipTime = t.Format( "%H:%M:%S" );

	SetDlgItemText (IDC_STATIC_EQUIPMENTDATE, LPCTSTR(strEquipDate)); 
	SetDlgItemText (IDC_STATIC_EQUIPMENTTIME, LPCTSTR(strEquipTime)); 

    char szGEMDateTime[17];
    try
    {
        SECS_COUNT nCount = m_pGem->getVarValue("GemDateTime", 
            szGEMDateTime);

        szGEMDateTime[nCount] = '\0';

        SetDlgItemText (IDC_STATIC_GEMDATETIME, LPCTSTR(szGEMDateTime)); 
        
    }
    catch(CGEMErr& E)
    {
        m_pGem->getLog()->add(PrgError, "DTDLG", E.what());
    }
}

void DateTimeDlg::OnButtonGettime() 
{
	if(m_thRequestTime)
	{
		m_thRequestTime = NULL;
		delete m_thRequestTime;
	}
	
	try
	{
		m_thRequestTime = new Thread(requestTimeFromHost, this);
	}
	catch(SyncError::SyncError)
	{
		m_pGem->getLog()->add(PrgError, "DTDLG", 
			"Unable to create 'requestTimeFromHost' thread");
	}
}

int DateTimeDlg::requestTimeFromHost(void* pvParam, Event* pEvent)
{	

	DateTimeDlg* pDlg = (DateTimeDlg*)pvParam;
	assert(pDlg);

	try
    {
        std::string sHostDateTime;
        int iRet = pDlg->m_pGem->requestTimeFromHost(sHostDateTime);

		if(iRet == MSG_SEND_OK)
		{
			pDlg->m_pGem->getLog()->add(DiagL03, "DTDLG", 
				"Date/Time is successfully set");
		}
		else if(iRet == MSG_SEND_NOT_ALLOWED)
		{
			pDlg->m_pGem->getLog()->add(DiagL03, "DTDLG", 
				"Date/Time request message send is not allowed");
		}
		else if(iRet == MSG_SEND_SPOOLED)
		{
			pDlg->m_pGem->getLog()->add(DiagL03, "DTDLG", 
				"Date/Time request message is spooled");
		}
		else
		{
			pDlg->m_pGem->getLog()->add(PrgError, "DTDLG", 
				"Date/Time request message send error");
		}
    }
    catch(CGEMErr& E)
    {
        pDlg->m_pGem->getLog()->add(PrgError, "DTDLG", E.what());
    }

	return 0;
}

void DateTimeDlg::OnCancel() 
{
	if(Thread::isThreadInactive(m_thRequestTime))
	{
		CDialog::OnCancel();	
	}
	else
	{
		MessageBox(MSG_TRASACTION_ACTIVE);
	}
}
