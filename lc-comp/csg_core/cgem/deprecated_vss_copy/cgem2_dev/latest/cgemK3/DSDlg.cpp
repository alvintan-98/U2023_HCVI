//-----------------------------------------------------------------------------
//
//  Workfile:       DSDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Dataset transfer services dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           17/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "DSDlg.h"


using namespace cgem;
using namespace amcl::mt;

IMPLEMENT_DYNAMIC(DSDlg, CDialog)
DSDlg::DSDlg(CWnd* pParent /*=NULL*/)
	: CDialog(DSDlg::IDD, pParent)
    , m_sDSName(_T(""))
    , m_thDownloadDS(NULL)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    m_pDrv = pMainDlg->getGEM();
}

DSDlg::~DSDlg()
{
}

void DSDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_DS_NAME, m_sDSName);
	DDV_MaxChars(pDX, m_sDSName, 200);
}


BEGIN_MESSAGE_MAP(DSDlg, CDialog)
    ON_BN_CLICKED(IDC_BUTTON_UPLOAD_DS, OnBnClickedButtonUploadDs)
    ON_BN_CLICKED(IDC_BUTTON_RESET_DS, OnBnClickedButtonResetDs)
    ON_BN_CLICKED(IDC_BUTTON_UPDATE_CONTENT, OnBnClickedButtonUpdateContent)
    ON_BN_CLICKED(IDC_BUTTON_SHOW_FOLDER, OnBnClickedButtonShowFolder)
    ON_BN_CLICKED(IDC_BUTTON_DS_DOWNLOAD, OnBnClickedButtonDsDownload)
    ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
END_MESSAGE_MAP()

BOOL DSDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    updateDSList();

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void DSDlg::updateDSList()
{
    std::list<std::string> lstDS;
    m_pDrv->getDSList(lstDS);

    CListBox *pDSList = (CListBox*)GetDlgItem(IDC_LIST_DS); 

    CWaitCursor	WCursor; 
    pDSList->ResetContent(); 	

    std::list<std::string>::iterator iter;
    for (iter = lstDS.begin(); iter != lstDS.end(); ++iter)
    {
        pDSList->AddString((*iter).c_str());
    }
    pDSList->SetCurSel(0);
    pDSList->SetCurSel(-1);
}


void DSDlg::OnBnClickedButtonUploadDs()
{
    UpdateData(TRUE);

    CListBox *pDSList = (CListBox *)GetDlgItem(IDC_LIST_DS); 

    int iCurrent = pDSList->GetCurSel();
    if (iCurrent != LB_ERR) 
    {
        CString sMsg;
        CString sDS;
        pDSList->GetText(iCurrent, sDS);

        sMsg.Format("Are you sure you want to upload the '%s'"
            " Data Set to the Host?", sDS); 

        if (AfxMessageBox(sMsg, MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2) == IDYES) 
        {
            try
            {
                SECS_B ACKC13;
                eSMStat ret = m_pDrv->setDSSend(sDS, ACKC13);
                if (ret == SM_OK)
                {
                    if(m_pDrv->isDiagEnabled())
                    {
                        std::string sMsg;
                        format(sMsg, "DSSend status = %u", ACKC13);
                        m_pDrv->onDiag("DSDLG", sMsg.c_str());
                    }
                }
                else if (ret == SM_SPOOLED)
                {
                    if(m_pDrv->isDiagEnabled())
                    {
                        m_pDrv->onDiag("DSDLG", 
                            "DDSend request is spooled");
                    }
                }
                else 
                {
                    std::string sErrDesc;
                    format(sErrDesc, "%s: %s", "DSSend request error",
                        CGStatesDesc::getSMStatDesc(ret));
                    m_pDrv->onError("DSDLG", sErrDesc.c_str());
                }
            }
            catch(CGEMErr& GErr)
            {
                m_pDrv->onError("DSDLG", GErr.what());
            }
        }
    }
    else
    {
        AfxMessageBox("Please select the Data Set"
            " you want to upload to the Host.");
    }
}


void DSDlg::OnBnClickedButtonResetDs()
{
    if (AfxMessageBox("Are you sure you want to close all opened Data Sets?", 
        MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2) == IDYES ) 
    {
        eSMStat ret = m_pDrv->resetDS();
        if (ret == SM_OK)
        {
            if(m_pDrv->isDiagEnabled())
            {
                m_pDrv->onDiag("DSDLG", 
                    "DSReset has been done successfully");
            }
        }
        else if(ret == SM_SPOOLED)
        {   
            if(m_pDrv->isDiagEnabled())
            {
                m_pDrv->onDiag("DSDLG", 
                    "DSReset request is spooled");
            }
        }
        else 
        {
            std::string sErrDesc;
            format(sErrDesc, "%s: %s", "DSReset request error",
                CGStatesDesc::getSMStatDesc(ret));
            m_pDrv->onError("DSDLG", sErrDesc.c_str());
        }
    } 
}

void DSDlg::OnBnClickedButtonUpdateContent()
{
    updateDSList();
}

void DSDlg::OnBnClickedButtonShowFolder()
{
    int hInst = (int)ShellExecute(NULL, "open",  "explorer", 
        m_pDrv->getDSDir(), "", SW_SHOWNORMAL);
}

void DSDlg::OnBnClickedButtonDsDownload()
{
    UpdateData(TRUE);
    if (!m_sDSName.IsEmpty())
    {
        CString sMsg;
        sMsg.Format("Are you sure you want to download the '%s'"
            " Data Set from the Host?", m_sDSName); 
        if (AfxMessageBox(sMsg, MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2) == IDYES) 
        {
            SECS_B ACKC13 = m_pDrv->onDSSend(m_sDSName);
            if(ACKC13)
            {
                AfxMessageBox(MSG_TRASACTION_ACTIVE);
            }

            /*
            if(m_thDownloadDS && !m_thDownloadDS->isFinished())
            {
                AfxMessageBox(MSG_TRASACTION_ACTIVE);
            }
            else
            {
                delete m_thDownloadDS;
                m_thDownloadDS = NULL;

                try
                {
                    m_thDownloadDS = new Thread(downloadDSFromHost, this);
                }
                catch(SyncErr& TErr)
                {
                    m_pDrv->onError("DSDLG", TErr.what());
                }   
            }
            */
        }
    }
    else
    {
        AfxMessageBox("Please enter the Data Set name you want"
            " to download from the Host.");
    }
}

void DSDlg::OnBnClickedCancel()
{
    /*
    if((m_thDownloadDS && !m_thDownloadDS->isFinished()))
    {
        AfxMessageBox(MSG_TRASACTION_ACTIVE);
    }
    else
    {
        delete m_thDownloadDS;
        m_thDownloadDS = NULL;

        CDialog::OnCancel();
    }
    */
    CDialog::OnCancel();
}

void* DSDlg::downloadDSFromHost(void* pvParam)
{	
    DSDlg* pDlg = static_cast<DSDlg*>(pvParam);
    assert(pDlg);

    try
    {
        pDlg->m_pDrv->downloadDSFromHost(pDlg->m_sDSName);
    }
    catch(CGEMErr& GErr)
    {
        pDlg->m_pDrv->onError("DSDLG", GErr.what());
    }

    return 0;
}