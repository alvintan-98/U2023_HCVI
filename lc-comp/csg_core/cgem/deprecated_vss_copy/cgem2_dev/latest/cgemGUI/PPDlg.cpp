//-----------------------------------------------------------------------------
//
//  Workfile:       PPDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        7/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Process Programs managment dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           7/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "wxprec.h"
#include "PPDlg.h"
#include "PPEditDlg.h"
#include "cgemGUIid.h"
#include "cgemGUIFrm.h"

namespace
{
    const char g_szPPDOWN_STAT[]  = "Process Program download status";
    const char g_szPPUPL_STAT[]   = "Process Program upload status";
    const char g_szPPDEL_STAT[]   = "Process Program delete status";
    const char g_szPPCREATE_STAT[]= "Process Program create status";
    const char g_szPPEDIT_STAT[]  = "Process Program edit status";
};

using namespace cgem;
using namespace amcl::mt;

DEFINE_EVENT_TYPE(wxEVT_UPDATE_PP_LIST)

IMPLEMENT_CLASS(PPDlg, wxDialog)
BEGIN_EVENT_TABLE(PPDlg, wxDialog)
    EVT_CLOSE(PPDlg::onCloseWindow)
    EVT_BUTTON(wxID_CANCEL, PPDlg::onCancel)
    EVT_BUTTON(ID_BUTTON_DOWNLOAD_PP, PPDlg::onButtonDownloadPP)
    EVT_BUTTON(ID_BUTTON_NEW_PP, PPDlg::onButtonNewPP)
    EVT_BUTTON(ID_BUTTON_EDIT_PP, PPDlg::onButtonEditPP)
    EVT_BUTTON(ID_BUTTON_DELETE_PP, PPDlg::onButtonDeletePP)
    EVT_BUTTON(ID_BUTTON_UPLOAD_PP, PPDlg::onButtonUploadPP)

    EVT_COMMAND  (-1, wxEVT_UPDATE_PP_LIST, PPDlg::onUpdatePPList)
END_EVENT_TABLE()

PPDlg::PPDlg(cgemGUIFrm* parent)
	: wxDialog(parent, wxID_ANY, wxString(_T("Process Programs manager")),
           wxDefaultPosition, wxDefaultSize, 
           wxDEFAULT_DIALOG_STYLE)
	, m_pParent(parent)
	, m_pDrv(parent->getGEM())
    , m_thDownloadPP(NULL)
    , m_thUploadPP(NULL)
{
    InitView(this);
	updatePPIDList();
}

PPDlg::~PPDlg()
{
}

void PPDlg::onCloseWindow(wxCloseEvent& event)
{
    if((m_thDownloadPP && !m_thDownloadPP->isFinished()) ||
       (m_thUploadPP && !m_thUploadPP->isFinished()))
    {
        wxMessageBox(MSG_TRASACTION_ACTIVE, g_szAPPNAME, 
            wxICON_EXCLAMATION, this);
    }
    else
    {
        delete m_thDownloadPP;
        m_thDownloadPP = NULL;

        delete m_thUploadPP;
        m_thUploadPP = NULL;

        this->Destroy();
    }
}

void PPDlg::onCancel(wxCommandEvent& event)
{
    Close(TRUE);
}

void PPDlg::updatePPIDList()
{
	std::list<std::string> lstPPID;
	m_pDrv->getPPList(lstPPID);

	m_lstPPID->Clear(); 	

	std::list<std::string>::iterator iter;
	for (iter = lstPPID.begin(); iter != lstPPID.end(); ++iter)
	{
		m_lstPPID->Append((*iter).c_str());
	}
    m_lstPPID->SetSelection(wxNOT_FOUND);
}

void PPDlg::onUpdatePPList(wxCommandEvent& event)
{
    updatePPIDList();
}

void PPDlg::onButtonDownloadPP(wxCommandEvent& event)
{
    wxString sPPID = m_txtDownloadPP->GetValue();

    if(sPPID.IsEmpty())
    {
        wxMessageBox("Noting to download, please enter the PPID of"
            " Process Program you want to download from the Host.",
            g_szAPPNAME, wxICON_INFORMATION, this);
        return;
    }

    wxString sMsg = wxString::Format("Are you sure you want to download"
        " the '%s' Process Program from the Host?", sPPID.c_str()); 
    if (wxMessageBox(sMsg, g_szAPPNAME, 
        wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
    {
        if(m_thDownloadPP && !m_thDownloadPP->isFinished())
        {
            wxMessageBox(MSG_TRASACTION_ACTIVE, g_szAPPNAME, 
                wxICON_EXCLAMATION, this);
        }
        else
        {
            delete m_thDownloadPP;
            m_thDownloadPP = NULL;

            try
            {
                m_thDownloadPP = new Thread(downloadPPFromHost, this);
            }
            catch(SyncErr& sErr)
            {
                m_pParent->logErrr(sErr.what());
            }   
        }
    }
}

void* PPDlg::downloadPPFromHost(void* pvParam)
{	
    PPDlg* pDlg = static_cast<PPDlg*>(pvParam);
    assert(pDlg);

    try
    {
        wxString sPPID = pDlg->m_txtDownloadPP->GetValue();
        bool bWriteStatus = false;
        eSMStat ret = pDlg->m_pDrv->downloadPPFromHost(sPPID, bWriteStatus);

        wxString sMsg;
        sMsg.Printf("'%s' %s: %s.", sPPID.c_str(), g_szPPDOWN_STAT, 
            CGStatesDesc::getSMStatDesc(ret));

        if(ret == SM_OK)
        {
            if(bWriteStatus)
            {
                logInfo(pDlg->m_pParent, sMsg);
                
                //update the PPID list
                wxCommandEvent event(wxEVT_UPDATE_PP_LIST);
                pDlg->GetEventHandler()->AddPendingEvent(event);
            }
            else
            {
                wxString sMsgACKC10;
                sMsgACKC10.Printf("'%s' %s: %s.", sPPID.c_str(), g_szPPDOWN_STAT, 
                    "request denied");   
                logErrr(pDlg->m_pParent, sMsgACKC10);
            }
        }
        else if (ret == SM_SPOOLED)
        {
            logInfo(pDlg->m_pParent, sMsg, true);
        }
        else 
        {
            logErrr(pDlg->m_pParent, sMsg);
        }
    }
    catch(CGEMErr& gErr)
    {
        logErrr(pDlg->m_pParent, gErr.what());
    }

    return 0;
}

void* PPDlg::uploadPPToHost(void* pvParam)
{	
    PPDlg* pDlg = static_cast<PPDlg*>(pvParam);
    assert(pDlg);

    try
    {
        wxString sPPID = pDlg->m_lstPPID->GetStringSelection();

        SECS_B ACKC7;
        eSMStat ret = pDlg->m_pDrv->uploadPPToHost(sPPID, ACKC7);

        wxString sMsg;
        sMsg.Printf("'%s' %s: %s.", sPPID.c_str(), g_szPPUPL_STAT, 
            CGStatesDesc::getSMStatDesc(ret));

        if(ret == SM_OK)
        {
            wxString sMsgACKC7;
            sMsgACKC7.Printf("'%s' %s: %s.", sPPID.c_str(), g_szPPUPL_STAT,
                CGStatesDesc::getACKC7Desc((eACKC7)ACKC7));   

            if(ACKC7 == S7_OK)
            {
                logInfo(pDlg->m_pParent, sMsgACKC7);
            }
            else
            {
                logErrr(pDlg->m_pParent, sMsgACKC7);
            }
        }
        else if (ret == SM_SPOOLED)
        {
            logInfo(pDlg->m_pParent, sMsg, true);
        }
        else 
        {
            logErrr(pDlg->m_pParent, sMsg);
        }
    }
    catch(CGEMErr& gErr)
    {
        logErrr(pDlg->m_pParent, gErr.what());
    }

    return 0;
}

void PPDlg::onButtonNewPP(wxCommandEvent& event)
{
    //create dialog in "New" mode
    PPEditDlg dlg(m_pParent, true);
    dlg.Centre();
    if (dlg.ShowModal() == wxID_OK)
    {
        try
        {
            bool bRet = m_pDrv->writePPData(dlg.m_sPPID.c_str(),
                (unsigned char*)dlg.m_sPPContent.c_str(), 
                dlg.m_sPPContent.length());

            wxString sMsgPP;
            sMsgPP.Printf("'%s' %s: %s.", dlg.m_sPPID.c_str(), 
                g_szPPCREATE_STAT, bRet ? "successful" : "unsuccessful");

            if (bRet)
            {
                //send create notification
                m_pDrv->setPPOperationStatus(dlg.m_sPPID, CreatePP);
                logInfo(m_pParent, sMsgPP);

                updatePPIDList();
            }
            else
            {
                logErrr(m_pParent, sMsgPP);
            }
        }
        catch(CGEMErr& gErr)
        {
            logErrr(m_pParent, gErr.what());
        }
    }
}

void PPDlg::onButtonEditPP(wxCommandEvent& event)
{
    wxString sPPID = m_lstPPID->GetStringSelection();

    if(sPPID.IsEmpty())
    {
        wxMessageBox("Noting to edit, please select the PPID of"
            " Process Program you want to edit.",
            g_szAPPNAME, wxICON_INFORMATION, this);
        return;
    }

    //create dialog in "Edit" mode
    PPEditDlg dlg(m_pParent, false);
    dlg.m_sPPID = sPPID;
    dlg.Centre();
    if (dlg.ShowModal() == wxID_OK)
    {
        try
        {
            bool bRet = m_pDrv->writePPData(dlg.m_sPPID.c_str(),
                (unsigned char*)dlg.m_sPPContent.c_str(), 
                dlg.m_sPPContent.length());

            wxString sMsgPP;
            sMsgPP.Printf("'%s' %s: %s.", dlg.m_sPPID.c_str(), 
                g_szPPEDIT_STAT, bRet ? "successful" : "unsuccessful");

            if (bRet)
            {
                //send create notification
                m_pDrv->setPPOperationStatus(dlg.m_sPPID, EditPP);
                logInfo(m_pParent, sMsgPP);

                updatePPIDList();
            }
            else
            {
                logErrr(m_pParent, sMsgPP);
            }
        }
        catch(CGEMErr& gErr)
        {
            logErrr(m_pParent, gErr.what());
        }
    }
}

void PPDlg::onButtonDeletePP(wxCommandEvent& event)
{
    wxString sPPID = m_lstPPID->GetStringSelection();

    if(sPPID.IsEmpty())
    {
        wxMessageBox("Noting to delete, please select the PPID of"
            " Process Program you want to delete.",
            g_szAPPNAME, wxICON_INFORMATION, this);
        return;
    }
    
    wxString sMsg = wxString::Format("Are you sure you want to delete"
        " the '%s' Process Program?", sPPID.c_str()); 
    if (wxMessageBox(sMsg, g_szAPPNAME, 
        wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
    {
        try
        {
            bool bRet = m_pDrv->deletePP(sPPID);

            wxString sMsgDelPP;
            sMsgDelPP.Printf("'%s' %s: %s.", sPPID.c_str(), g_szPPDEL_STAT,
                bRet ? "successful" : "unsuccessful");

            if (bRet)
            {
                //send delete notification
                m_pDrv->setPPOperationStatus(sPPID, DeletePP);
                logInfo(m_pParent, sMsgDelPP);
                
                //update the PPID list
                wxCommandEvent event(wxEVT_UPDATE_PP_LIST);
                this->GetEventHandler()->AddPendingEvent(event);
            }
            else
            {
                logErrr(m_pParent, sMsgDelPP);   
            }
        }
        catch(CGEMErr& gErr)
        {
            logErrr(m_pParent, gErr.what());
        }
    }
}

void PPDlg::onButtonUploadPP(wxCommandEvent& event)
{
    wxString sPPID = m_lstPPID->GetStringSelection();

    if(sPPID.IsEmpty())
    {
        wxMessageBox("Noting to upload, please select the PPID of"
            " Process Program you want to upload to the Host.",
            g_szAPPNAME, wxICON_INFORMATION, this);
        return;
    }

    wxString sMsg = wxString::Format("Are you sure you want to upload"
        " the '%s' Process Program to the Host?", sPPID.c_str()); 
    if (wxMessageBox(sMsg, g_szAPPNAME, 
        wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
    {
        if(m_thUploadPP && !m_thUploadPP->isFinished())
        {
            wxMessageBox(MSG_TRASACTION_ACTIVE, g_szAPPNAME, 
                wxICON_EXCLAMATION, this);
        }
        else
        {
            delete m_thUploadPP;
            m_thUploadPP = NULL;

            try
            {
                m_thUploadPP = new Thread(uploadPPToHost, this);
            }
            catch(SyncErr& sErr)
            {
                m_pParent->logErrr(sErr.what());
            }   
        }
    }
}

wxSizer* PPDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxBoxSizer* item1 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item3 = new wxStaticBox(parent, -1, 
        wxT("Process Program Download from Host"));

    wxStaticBoxSizer* item2 = new wxStaticBoxSizer(item3, wxVERTICAL);

    wxFlexGridSizer* item4 = new wxFlexGridSizer(2, 0, 0);
    item4->AddGrowableCol(0);

    m_txtDownloadPP = new wxTextCtrl(parent, ID_TEXT_DOWNLOAD_PP, 
        wxT(""), wxDefaultPosition, wxDefaultSize);
    m_txtDownloadPP->SetMaxLength(80);

    m_txtDownloadPP->SetName(wxT("m_txtDownloadPP"));
    item4->Add(m_txtDownloadPP, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_btnDownloadPP = new wxButton(parent, ID_BUTTON_DOWNLOAD_PP, 
        wxT("&Download"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnDownloadPP->SetName(wxT("m_btnDownloadPP"));
    item4->Add(m_btnDownloadPP, 0, wxALIGN_CENTER|wxALL, 5);

    item2->Add(item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item2, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    item0->Add(item1, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* item7 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item9 = new wxStaticBox(parent, -1, 
        wxT("Equipment's Process Program directory content"));

    wxStaticBoxSizer* item8 = new wxStaticBoxSizer(item9, wxVERTICAL);

    wxFlexGridSizer* item10 = new wxFlexGridSizer(1, 0, 0);
    item10->AddGrowableCol(0);
    item10->AddGrowableRow(0);

    wxString* strs11 = (wxString*) NULL;
    m_lstPPID = new wxListBox(parent, ID_LISTBOX_PPID, 
        wxDefaultPosition, wxSize(-1,150), 0, strs11, wxLB_SINGLE);

    m_lstPPID->SetName(wxT("m_lstPPID"));
    item10->Add(m_lstPPID, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* item12 = new wxFlexGridSizer(4, 0, 0);

    m_btnNewPP = new wxButton(parent, ID_BUTTON_NEW_PP, 
        wxT("&New"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnNewPP->SetName(wxT("m_btnNewPP"));
    item12->Add(m_btnNewPP, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_btnEditPP = new wxButton(parent, ID_BUTTON_EDIT_PP, 
        wxT("&Edit"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnEditPP->SetName(wxT("m_btnEditPP"));
    item12->Add(m_btnEditPP, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_btnDeletePP = new wxButton(parent, ID_BUTTON_DELETE_PP, 
        wxT("Dele&te"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnDeletePP->SetName(wxT("m_btnDeletePP"));
    item12->Add(m_btnDeletePP, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_btnUploadPP = new wxButton(parent, ID_BUTTON_UPLOAD_PP, 
        wxT("&Upload"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnUploadPP->SetName(wxT("m_btnUploadPP"));
    item12->Add(m_btnUploadPP, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item10->Add(item12, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item8->Add(item10, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item7->Add(item8, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    item0->Add(item7, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* item17 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item19 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item18 = new wxStaticBoxSizer(item19, wxVERTICAL);

    wxBoxSizer* item20 = new wxBoxSizer(wxVERTICAL);
   
    wxButton* item21 = new wxButton(parent, wxID_CANCEL, 
        wxT("Close"), wxDefaultPosition, wxDefaultSize, 0);

    item21->SetDefault();

    item20->Add(item21, 0, wxALIGN_CENTER|wxALL, 5);

    item18->Add(item20, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);

    item17->Add(item18, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item0->Add(item17, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}


