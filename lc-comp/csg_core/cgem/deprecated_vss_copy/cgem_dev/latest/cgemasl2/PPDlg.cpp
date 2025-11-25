// PPDlg.cpp : implementation file
//

#include "stdafx.h"
#include "cgemasl.h"
#include "cgemaslDlg.h"
#include "PPDlg.h"
#include "PPEditDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// PPDlg dialog


PPDlg::PPDlg(CWnd* pParent /*=NULL*/)
	: CDialog(PPDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(PPDlg)
	m_sPPID = _T("");
	m_sCurPPID = _T("");
	//}}AFX_DATA_INIT

	m_thDownload = NULL;
	m_thUpload = NULL;

    cgemaslDlg* pMainDlg = (cgemaslDlg*)AfxGetApp()->GetMainWnd();
    m_pGem = &(pMainDlg->getGEM());
}

PPDlg::~PPDlg()
{
	if(m_thDownload)
	{
		delete m_thDownload;
		m_thDownload = NULL;
	}

	if(m_thUpload)
	{
		delete m_thUpload;
		m_thUpload = NULL;
	}
}

void PPDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(PPDlg)
	DDX_Text(pDX, IDC_EDIT_PP_NAME, m_sPPID);
	DDV_MaxChars(pDX, m_sPPID, 80);
	DDX_LBString(pDX, IDC_LIST_PPID, m_sCurPPID);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(PPDlg, CDialog)
	//{{AFX_MSG_MAP(PPDlg)
	ON_BN_CLICKED(IDC_BUTTON_PP_DOWNLOAD, OnButtonPPDownload)
	ON_BN_CLICKED(IDC_BUTTON_NEW_PP, OnButtonNewPP)
	ON_BN_CLICKED(IDC_BUTTON_EDIT_PP, OnButtonEditPP)
	ON_BN_CLICKED(IDC_BUTTON_DELETE_PP, OnButtonDeletePP)
	ON_BN_CLICKED(IDC_BUTTON_UPLOAD_PP, OnButtonUploadPP)
	ON_LBN_DBLCLK(IDC_LIST_PPID, OnDblclkListPPPID)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// PPDlg message handlers


BOOL PPDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	updatePPIDList();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void PPDlg::updatePPIDList()
{
    std::list<std::string> lstPPID;
    m_pGem->getRC2()->getPPList(lstPPID);

    CListBox *pPPIDList = (CListBox *)GetDlgItem(IDC_LIST_PPID); 
	
    CWaitCursor	WCursor; 
	pPPIDList->ResetContent(); 	
    
    std::list<std::string>::iterator iter;
	for (iter = lstPPID.begin(); iter != lstPPID.end(); ++iter)
	{
		pPPIDList->AddString((*iter).c_str());
	}
	
	pPPIDList->SetCurSel(0);
	pPPIDList->SetCurSel(-1);
}

void PPDlg::OnButtonPPDownload() 
{
    UpdateData(TRUE);

    if (!m_sPPID.IsEmpty())
    {
        CString sMsg;
        sMsg.Format("Are you sure you want to download '%s' process program from the host?", m_sPPID); 
		if (MessageBox(sMsg, "Download Process Program Confirmation", 
            MB_OKCANCEL|MB_ICONQUESTION ) == IDOK ) 
		{
			if(Thread::isThreadInactive(m_thDownload))
			{
				if(m_thDownload)
				{
					m_thDownload = NULL;
					delete m_thDownload;
				}

				try
				{
					m_thDownload = new Thread(downloadPPFromHost, this);
				}
				catch(SyncError::SyncError)
				{
					m_pGem->getLog()->add(PrgError, "DTDLG", 
						"Unable to create 'downloadPPFromHost' thread");
				}   
			}
			else
			{
				MessageBox(MSG_TRASACTION_ACTIVE);
			}
        }
    }
    else
    {
        MessageBox("Please enter the PPID you want to download from the host", 
            "Download Process Program Confirmation");
    }
}

void PPDlg::OnButtonNewPP() 
{
    UpdateData(TRUE);
    PPEditDlg dlg;
    //set dialog to "new" mode
    dlg.setEditorMode(true);
    
    if (dlg.DoModal() == IDOK)
    {
        CWaitCursor	WCursor; 
        try
        {
            CString sPPContent = dlg.m_sProject + ";" + dlg.m_sPrg;

            std::string sLogMsg;
            bool bRet = m_pGem->getRC2()->writePPData(dlg.m_sPPID,
                (unsigned char*)sPPContent.GetBuffer(sPPContent.GetLength() + 1), 
                sPPContent.GetLength());
            
            if (bRet)
            {
                //send create notification
                m_pGem->getRC2()->setPPOperationStatus(dlg.m_sPPID, CreatePP);

                format(sLogMsg, "'%s' process program has been " \
                    "successfully created", dlg.m_sPPID);

                updatePPIDList();
            }
            else
            {
                format(sLogMsg, "'%s' process program has been " \
                    "created unsuccessfully", dlg.m_sPPID);
            }
            m_pGem->getLog()->add(DiagL03, "PPDLG", sLogMsg.c_str());    
        }
        catch(CGEMErr& E)
        {
            m_pGem->getLog()->add(PrgError, "PPDLG", E.what());
        }
    }
}

void PPDlg::OnButtonEditPP() 
{
    CListBox *pCPPIDList = (CListBox *) GetDlgItem(IDC_LIST_PPID); 

    int iCurrent = pCPPIDList->GetCurSel();
	if (iCurrent != LB_ERR) 
	{
		CString PPID;
		pCPPIDList->GetText(iCurrent, PPID);

        PPEditDlg dlg;
        //set dialog to "edit" mode
        dlg.setEditorMode(false);

        //set dlg.m_SPPID to currently selected PPID
        dlg.m_sPPID = PPID;
    
        if (dlg.DoModal() == IDOK)
        {
            CWaitCursor	WCursor; 
            try
            {
                CString sPPContent = dlg.m_sProject + ";" + dlg.m_sPrg;

                std::string sLogMsg;
                bool bRet = m_pGem->getRC2()->writePPData(dlg.m_sPPID,
                    (unsigned char*)sPPContent.GetBuffer(sPPContent.GetLength() + 1), 
                    sPPContent.GetLength());
            
                if (bRet)
                {
                    //send edit notification
                    m_pGem->getRC2()->setPPOperationStatus(dlg.m_sPPID, EditPP);

                    format(sLogMsg, "'%s' process program has been " \
                        "successfully modified", dlg.m_sPPID);
                }
                else
                {
                    format(sLogMsg, "'%s' process program has been " \
                        "modified unsuccessfully", dlg.m_sPPID);
                }
                m_pGem->getLog()->add(DiagL03, "PPDLG", sLogMsg.c_str());    
            }
            catch(CGEMErr& E)
            {
                m_pGem->getLog()->add(PrgError, "PPDLG", E.what());
            }
        }
    }
    else
    {
        MessageBox("Please select a PPID you want to edit.", 
            "Edit Process Program Confirmation");
    }
}

void PPDlg::OnButtonDeletePP() 
{
    CListBox *pPPIDList = (CListBox *)GetDlgItem(IDC_LIST_PPID); 

	int iCurrent = pPPIDList->GetCurSel();
	if (iCurrent != LB_ERR) 
	{
        CString sMsg;
		CString sPPID;
		pPPIDList->GetText(iCurrent, sPPID);
		
		sMsg.Format("Are you sure you want to delete '%s' process program from "\
            "the equipment?", LPCTSTR(sPPID)); 

		if (MessageBox(sMsg, "Delete Process Program Confirmation", 
            MB_OKCANCEL|MB_ICONQUESTION ) == IDOK ) 
		{
            CWaitCursor	WCursor; 
            try
            {
                std::string sLogMsg;
                bool bRet = m_pGem->getRC2()->deletePP(sPPID);
                if (bRet)
                {
                    //send delete notification
                    m_pGem->getRC2()->setPPOperationStatus(sPPID, DeletePP);

                    format(sLogMsg, "'%s' process program has been " \
                        "successfully deleted", sPPID);

                    updatePPIDList();
                }
                else
                {
                    format(sLogMsg, "'%s' process program has been " \
                        "deleted unsuccessfully", sPPID);
                }
                m_pGem->getLog()->add(DiagL03, "PPDLG", sLogMsg.c_str());    
            }
            catch(CGEMErr& E)
            {
                m_pGem->getLog()->add(PrgError, "PPDLG", E.what());
            }
        }
    }
    else
    {
        MessageBox("Please select a PPID you want to delete.", 
            "Delete Process Program Confirmation");
    }
	
}

void PPDlg::OnButtonUploadPP() 
{
	UpdateData(TRUE);

	CListBox *pPPIDList = (CListBox *)GetDlgItem(IDC_LIST_PPID); 

	int iCurrent = pPPIDList->GetCurSel();
	if (iCurrent != LB_ERR) 
	{
        CString sMsg;
		CString sPPID;
		pPPIDList->GetText(iCurrent, sPPID);
		
		sMsg.Format("Are you sure you want to upload '%s' process program to the host?", 
            LPCTSTR(sPPID)); 

		if (MessageBox(sMsg, "Upload Process Program Confirmation", 
            MB_OKCANCEL|MB_ICONQUESTION ) == IDOK ) 
		{
            
			if(Thread::isThreadInactive(m_thUpload))
			{
				if(m_thUpload)
				{
					m_thUpload = NULL;
					delete m_thUpload;
				}

				try
				{
					m_thUpload = new Thread(uploadPPToHost, this);
				}
				catch(SyncError::SyncError)
				{
					m_pGem->getLog()->add(PrgError, "DTDLG", 
						"Unable to create 'uploadPPToHost' thread");
				}   
			}
			else
			{
				MessageBox(MSG_TRASACTION_ACTIVE);
			}
            
        }
    }
    else
    {
        MessageBox("Please select a PPID you want to upload to the host.", 
            "Upload Process Program Confirmation");
    }
}

void PPDlg::OnDblclkListPPPID() 
{
	OnButtonEditPP();
}

int PPDlg::downloadPPFromHost(void* pvParam, Event* pEvent)
{	

	PPDlg* pDlg = (PPDlg*)pvParam;
	assert(pDlg);

    try
    {
        bool bWriteStatus = false;
		
		int iRet = pDlg->m_pGem->downloadPPFromHost(pDlg->m_sPPID, bWriteStatus);
        if (iRet == MSG_SEND_OK)
        {
			std::string sLogMsg;

			if(bWriteStatus)
			{
				format(sLogMsg, "'%s' process program has been "\
					"successfully downloaded", pDlg->m_sPPID);

				pDlg->updatePPIDList();
			}
			else
			{
				format(sLogMsg, "'%s' process program has been " \
                "downloaded unsuccessfully", pDlg->m_sPPID);
			}
			pDlg->m_pGem->getLog()->add(DiagL03, "PPDLG", sLogMsg.c_str());
        }
        else if(iRet == MSG_SEND_NOT_ALLOWED)
		{
			pDlg->m_pGem->getLog()->add(DiagL03, "PPDLG", 
				"Process Program download message send is not allowed");
		}
		else if(iRet == MSG_SEND_SPOOLED)
		{
			pDlg->m_pGem->getLog()->add(DiagL03, "PPDLG", 
				"Process Program download message send is spooled");
		}
		else
		{
			pDlg->m_pGem->getLog()->add(PrgError, "PPDLG", 
				"Process Program download message send error");
		}
        
    }
    catch(CGEMErr& E)
    {
        pDlg->m_pGem->getLog()->add(PrgError, "PPDLG", E.what());
    }

	return 0;
}

int PPDlg::uploadPPToHost(void* pvParam, Event* pEvent)
{	

	PPDlg* pDlg = (PPDlg*)pvParam;
	assert(pDlg);

	try
    {
        std::string sLogMsg;

        SECS_B ACKC7;
		int iRet = pDlg->m_pGem->uploadPPToHost(pDlg->m_sCurPPID, ACKC7);

		if(iRet == MSG_SEND_OK)
		{
			if (ACKC7 == 0)
			{
				format(sLogMsg, "'%s' process program has been " \
					"successfully uploaded", pDlg->m_sCurPPID);
			}
			else
			{
				format(sLogMsg, "'%s' process program upload error %s",
					SECSHelper::getACKC7Desc(ACKC7), pDlg->m_sCurPPID);
			}
			pDlg->m_pGem->getLog()->add(DiagL03, "PPDLG", sLogMsg.c_str());
		}
		else if(iRet == MSG_SEND_NOT_ALLOWED)
		{
			pDlg->m_pGem->getLog()->add(DiagL03, "PPDLG", 
				"Process Program upload message send is not allowed");
		}
		else if(iRet == MSG_SEND_SPOOLED)
		{
			pDlg->m_pGem->getLog()->add(DiagL03, "PPDLG", 
				"Process Program upload message send is spooled");
		}
		else
		{
			pDlg->m_pGem->getLog()->add(PrgError, "PPDLG", 
				"Process Program upload message send error");
		}
    }
    catch(CGEMErr& E)
    {
        pDlg->m_pGem->getLog()->add(PrgError, "PPDLG", E.what());
    }

	return 0;

}

void PPDlg::OnCancel() 
{
	if(Thread::isThreadInactive(m_thDownload) && 
	   Thread::isThreadInactive(m_thUpload))
	{
		CDialog::OnCancel();	
	}
	else
	{
		MessageBox(MSG_TRASACTION_ACTIVE);
	}
	
}

void PPDlg::OnOK() 
{
	//do nothing, just prevent closing the dialog when user presses "ENTER'	
}


