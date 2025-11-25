//-----------------------------------------------------------------------------
//
//  Workfile:       PPDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        21/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Process Programs Editor dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           21/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "PPDlg.h"
#include "PPEditDlg.h"
#include "K3PP.h"

using namespace cgem;
using namespace amcl::mt;

IMPLEMENT_DYNAMIC(PPDlg, CDialog)
PPDlg::PPDlg(CWnd* pParent /*=NULL*/)
	: CDialog(PPDlg::IDD, pParent)
    , m_sPPID(_T(""))
    , m_sCurPPID(_T(""))
    , m_thDownloadPP(NULL)
    , m_thUploadPP(NULL)
{   
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    m_pDrv = pMainDlg->getGEM();
}

PPDlg::~PPDlg()
{
}

void PPDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_PP_NAME, m_sPPID);
    DDV_MaxChars(pDX, m_sPPID, 80);
    DDX_LBString(pDX, IDC_LIST_PPID, m_sCurPPID);
}


BEGIN_MESSAGE_MAP(PPDlg, CDialog)
    ON_BN_CLICKED(IDC_BUTTON_PP_DOWNLOAD, OnBnClickedButtonPpDownload)
    ON_BN_CLICKED(IDC_BUTTON_NEW_PP, OnBnClickedButtonNewPp)
    ON_BN_CLICKED(IDC_BUTTON_EDIT_PP, OnBnClickedButtonEditPp)
    ON_BN_CLICKED(IDC_BUTTON_DELETE_PP, OnBnClickedButtonDeletePp)
    ON_BN_CLICKED(IDC_BUTTON_UPLOAD_PP, OnBnClickedButtonUploadPp)
    ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
    ON_BN_CLICKED(IDOK, OnBnClickedOk)
    ON_LBN_DBLCLK(IDC_LIST_PPID, OnLbnDblclkListPpid)
END_MESSAGE_MAP()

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
    m_pDrv->getPPList(lstPPID);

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

void PPDlg::OnBnClickedButtonPpDownload()
{
    UpdateData(TRUE);
    if (!m_sPPID.IsEmpty())
    {
        CString sMsg;
        sMsg.Format("Are you sure you want to download the '%s'"
            " Process Program from the Host?", m_sPPID); 
        if (AfxMessageBox(sMsg, MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2) == IDYES) 
        {
            if(m_thDownloadPP && !m_thDownloadPP->isFinished())
            {
                AfxMessageBox(MSG_TRASACTION_ACTIVE);
            }
            else
            {
                delete m_thDownloadPP;
                m_thDownloadPP = NULL;

                try
                {
                    m_thDownloadPP = new Thread(downloadPPFromHost, this);
                }
                catch(SyncErr& SErr)
                {
                    m_pDrv->onError("PPDLG", SErr.what());
                }   
            }
        }
    }
    else
    {
        AfxMessageBox("Please enter the PPID"
            " you want to download from the Host.");
    }
}

void PPDlg::OnBnClickedButtonNewPp()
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
            K3PP pp("K3PP", "1.0", dlg.m_sProject, dlg.m_sPrg);

            std::string sPPContent;
            pp.getXML(sPPContent);

            std::string sLogMsg;
            bool bRet = m_pDrv->writePPData(dlg.m_sPPID,
                (unsigned char*)sPPContent.c_str(), sPPContent.length());

            if (bRet)
            {
                //send create notification
                m_pDrv->setPPOperationStatus(dlg.m_sPPID, CreatePP);

                format(sLogMsg, "'%s' Process Program has been"
                    " successfully created", dlg.m_sPPID);

                updatePPIDList();
            }
            else
            {
                format(sLogMsg, "'%s' Process Program has been"
                    " created unsuccessfully", dlg.m_sPPID);
            }
            if(m_pDrv->isDiagEnabled())
            {
                m_pDrv->onDiag("PPDLG", sLogMsg.c_str());    
            }
        }
        catch(CGEMErr& E)
        {
            m_pDrv->onError("PPDLG", E.what());
        }
    }
}

void PPDlg::OnBnClickedButtonEditPp()
{
    CListBox *pCPPIDList = (CListBox *)GetDlgItem(IDC_LIST_PPID); 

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
                K3PP pp("K3PP", "1.0", dlg.m_sProject, dlg.m_sPrg);

                std::string sPPContent;
                pp.getXML(sPPContent);
                
                std::string sLogMsg;
                bool bRet = m_pDrv->writePPData(dlg.m_sPPID,
                    (unsigned char*)sPPContent.c_str(), sPPContent.length());

                if (bRet)
                {
                    //send edit notification
                    m_pDrv->setPPOperationStatus(dlg.m_sPPID, EditPP);

                    format(sLogMsg, "'%s' Process Program has been"
                        " successfully modified", dlg.m_sPPID);
                }
                else
                {
                    format(sLogMsg, "'%s' Process Program has been"
                        " modified unsuccessfully", dlg.m_sPPID);
                }
                if(m_pDrv->isDiagEnabled())
                {
                    m_pDrv->onDiag("PPDLG", sLogMsg.c_str());    
                }
            }
            catch(CGEMErr& E)
            {
                m_pDrv->onError("PPDLG", E.what());
            }
        }
    }
    else
    {
        AfxMessageBox("Please select the PPID you want to edit.");
    }
}

void PPDlg::OnLbnDblclkListPpid()
{
    OnBnClickedButtonEditPp();
}

void PPDlg::OnBnClickedButtonDeletePp()
{
    CListBox *pPPIDList = (CListBox *)GetDlgItem(IDC_LIST_PPID); 

    int iCurrent = pPPIDList->GetCurSel();
    if (iCurrent != LB_ERR) 
    {
        CString sMsg;
        CString sPPID;
        pPPIDList->GetText(iCurrent, sPPID);

        sMsg.Format("Are you sure you want to delete the '%s'"
            " Process Program from the Equipment?",sPPID); 

        if (AfxMessageBox(sMsg, MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2) == IDYES) 
        {
            CWaitCursor	WCursor; 
            try
            {
                std::string sLogMsg;
                bool bRet = m_pDrv->deletePP(sPPID);
                if (bRet)
                {
                    //send delete notification
                    m_pDrv->setPPOperationStatus(sPPID, DeletePP);
                    format(sLogMsg, "'%s' Process Program has been " \
                        "successfully deleted", sPPID);

                    updatePPIDList();
                }
                else
                {
                    format(sLogMsg, "'%s' Process Program has been " \
                        "deleted unsuccessfully", sPPID);
                }
                if(m_pDrv->isDiagEnabled())
                {
                    m_pDrv->onDiag("PPDLG", sLogMsg.c_str());    
                }
            }
            catch(CGEMErr& E)
            {
                m_pDrv->onError("PPDLG", E.what());
            }
        }
    }
    else
    {
        AfxMessageBox("Please select the PPID you want to delete.");
    }
}

void PPDlg::OnBnClickedButtonUploadPp()
{
    UpdateData(TRUE);

    CListBox *pPPIDList = (CListBox *)GetDlgItem(IDC_LIST_PPID); 

    int iCurrent = pPPIDList->GetCurSel();
    if (iCurrent != LB_ERR) 
    {
        CString sMsg;
        CString sPPID;
        pPPIDList->GetText(iCurrent, sPPID);

        sMsg.Format("Are you sure you want to upload the '%s'"
            " Process Program to the Host?", sPPID); 

        if (AfxMessageBox(sMsg, MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2) == IDYES) 
        {

            if(m_thUploadPP && !m_thUploadPP->isFinished())
            {
                AfxMessageBox(MSG_TRASACTION_ACTIVE);
            }
            else
            {
                delete m_thUploadPP;
                m_thUploadPP = NULL;

                try
                {
                    m_thUploadPP = new Thread(uploadPPToHost, this);
                }
                catch(SyncErr& SErr)
                {
                    m_pDrv->onError("PPDLG", SErr.what());
                }   
            }
        }
    }
    else
    {
        AfxMessageBox("Please select the PPID you want to upload to the Host.");
    }
}

void PPDlg::OnBnClickedOk()
{

}

void PPDlg::OnBnClickedCancel()
{
    if((m_thDownloadPP && !m_thDownloadPP->isFinished())&&
       (m_thUploadPP && !m_thUploadPP->isFinished()))
    {
        AfxMessageBox(MSG_TRASACTION_ACTIVE);
    }
    else
    {
        delete m_thDownloadPP;
        m_thDownloadPP = NULL;

        delete m_thUploadPP;
        m_thUploadPP = NULL;

        CDialog::OnCancel();
    }
}

void* PPDlg::downloadPPFromHost(void* pvParam)
{	
    PPDlg* pDlg = static_cast<PPDlg*>(pvParam);
    assert(pDlg);

    try
    {
        bool bWriteStatus = false;
        eSMStat ret = pDlg->m_pDrv->downloadPPFromHost(pDlg->m_sPPID, 
            bWriteStatus);

        if(ret == SM_OK)
        {
            std::string sMsg;
            if(bWriteStatus)
            {
                format(sMsg, "'%s' Process Program has been"
                    " successfully downloaded", pDlg->m_sPPID);
                pDlg->updatePPIDList();
            }
            else
            {
                format(sMsg, "'%s' Process Program has been"
                    " downloaded unsuccessfully", pDlg->m_sPPID);
            }
            if(pDlg->m_pDrv->isDiagEnabled())
            {
                pDlg->m_pDrv->onDiag("PPDLG", sMsg.c_str());
            }
        }
        else if (ret == SM_SPOOLED)
        {
            if(pDlg->m_pDrv->isDiagEnabled())
            {
                pDlg->m_pDrv->onDiag("PPDLG", 
                    "Process Program download message send is spooled");
            }
        }
        else 
        {
            std::string sErrDesc;
            format(sErrDesc, "Process Program download request error: %s", 
                CGStatesDesc::getSMStatDesc(ret));
            pDlg->m_pDrv->onError("PPDLG", sErrDesc.c_str());
        }
    }
    catch(CGEMErr& GErr)
    {
        pDlg->m_pDrv->onError("PPDLG", GErr.what());
    }

    return 0;
}

void* PPDlg::uploadPPToHost(void* pvParam)
{	
    PPDlg* pDlg = static_cast<PPDlg*>(pvParam);
    assert(pDlg);

    try
    {
        SECS_B ACKC7;
        eSMStat ret = pDlg->m_pDrv->uploadPPToHost(pDlg->m_sCurPPID, ACKC7);

        if(ret == SM_OK)
        {
            if(pDlg->m_pDrv->isDiagEnabled())
            {
                std::string sMsg;
                if(ACKC7 == 0)
                {
                    format(sMsg, "'%s' Process Program has been"
                        " successfully uploaded", pDlg->m_sCurPPID);
                }
                else
                {
                    format(sMsg, "'%s' Process Program has been"
                        " uploaded unsuccessfully", pDlg->m_sCurPPID);
                }
                pDlg->m_pDrv->onDiag("PPDLG", sMsg.c_str());
            }
        }
        else if (ret == SM_SPOOLED)
        {
            if(pDlg->m_pDrv->isDiagEnabled())
            {
                pDlg->m_pDrv->onDiag("PPDLG", 
                    "Process Program upload message send is spooled");
            }
        }
        else 
        {
            std::string sErrDesc;
            format(sErrDesc, "Process Program upload request error: %s", 
                CGStatesDesc::getSMStatDesc(ret));
            pDlg->m_pDrv->onError("PPDLG", sErrDesc.c_str());
        }
    }
    catch(CGEMErr& GErr)
    {
        pDlg->m_pDrv->onError("PPDLG", GErr.what());
    }

    return 0;
}
