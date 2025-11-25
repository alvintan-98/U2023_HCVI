//-----------------------------------------------------------------------------
//
//  Workfile:       DSDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    DataSet services dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "wxprec.h"
#include "DSDlg.h"
#include "cgemGUIid.h"
#include "cgemGUIFrm.h"

namespace
{
    const char g_szDSDOWN_STAT[]  = "Data Set download status";
    const char g_szDSUPL_STAT[]   = "Data Set upload status";
    const char g_szDSDEL_STAT[]   = "Data Set delete status";
    const char g_szDSRESET_STAT[] = "Data Set reset status";
};

using namespace cgem;
using namespace amcl::mt;

DEFINE_EVENT_TYPE(wxEVT_UPDATE_DS_LIST)

IMPLEMENT_CLASS(DSDlg, wxDialog)
BEGIN_EVENT_TABLE(DSDlg, wxDialog)
    EVT_CLOSE(DSDlg::onCloseWindow)
    EVT_BUTTON(wxID_CANCEL, DSDlg::onCancel)
    EVT_BUTTON(ID_BUTTON_DOWNLOAD_DS, DSDlg::onButtonDownloadDS)
    EVT_BUTTON(ID_BUTTON_RESET_DS, DSDlg::onButtonResetDS)
    EVT_BUTTON(ID_BUTTON_UPDATE_DS_DIR, DSDlg::onButtonUpdateDSDir)
    EVT_BUTTON(ID_BUTTON_DELETE_DS, DSDlg::onButtonDeleteDS)
    EVT_BUTTON(ID_BUTTON_UPLOAD_DS, DSDlg::onButtonUploadDS)

    EVT_COMMAND  (-1, wxEVT_UPDATE_DS_LIST, DSDlg::onUpdateDSList)
END_EVENT_TABLE()

DSDlg::DSDlg(cgemGUIFrm* parent)
    : wxDialog(parent, wxID_ANY, wxString(_T("Data Set transfer")),
           wxDefaultPosition, wxDefaultSize, 
           wxDEFAULT_DIALOG_STYLE)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
    , m_thDownloadDS(NULL)
{
    InitView(this);
    updateDSList();
}

DSDlg::~DSDlg(void)
{
}

void DSDlg::updateDSList()
{
    std::list<std::string> lstDS;
    m_pDrv->getDSList(lstDS);

    m_lstDS->Clear();

    std::list<std::string>::iterator iter;
    for (iter = lstDS.begin(); iter != lstDS.end(); ++iter)
    {
        m_lstDS->Append((*iter).c_str());
    }
    m_lstDS->SetSelection(wxNOT_FOUND);
}

void DSDlg::onUpdateDSList(wxCommandEvent& event)
{
    updateDSList();
}

void DSDlg::onCloseWindow(wxCloseEvent& event)
{
    if(m_thDownloadDS && !m_thDownloadDS->isFinished())
    {
        wxMessageBox(MSG_TRASACTION_ACTIVE, g_szAPPNAME, 
            wxICON_EXCLAMATION, this);
    }
    else
    {
        delete m_thDownloadDS;
        m_thDownloadDS = NULL;

        this->Destroy();
    }
}

void DSDlg::onCancel(wxCommandEvent& event)
{
    Close(TRUE);
}

void DSDlg::onButtonDownloadDS(wxCommandEvent& event)
{
    wxString sDSName = m_txtDownloadDS->GetValue();

    if(sDSName.IsEmpty())
    {
        wxMessageBox("Noting to download, please enter the name of"
            " Data Set you want to download from the Host.",
            g_szAPPNAME, wxICON_INFORMATION, this);
        return;
    }

    wxString sMsg = wxString::Format("Are you sure you want to download"
        " the '%s' Data Set from the Host?", sDSName.c_str()); 
    if (wxMessageBox(sMsg, g_szAPPNAME, 
        wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
    {
        if(m_thDownloadDS && !m_thDownloadDS->isFinished())
        {
            wxMessageBox(MSG_TRASACTION_ACTIVE, g_szAPPNAME, 
                wxICON_EXCLAMATION, this);
        }
        else
        {
            delete m_thDownloadDS;
            m_thDownloadDS = NULL;

            try
            {
                m_thDownloadDS = new Thread(downloadDSFromHost, this);
            }
            catch(SyncErr& sErr)
            {
                m_pParent->logErrr(sErr.what());
            }   
        }
    }
}

void DSDlg::onButtonResetDS(wxCommandEvent& event)
{
    wxString sMsg = wxString::Format("Are you sure you want to close"
        " all opened Data Sets?"); 
    if (wxMessageBox(sMsg, g_szAPPNAME, 
        wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
    {
        try
        {
            eSMStat ret = m_pDrv->resetDS();

            wxString sResetStat;
            sResetStat.Printf("%s: %s.", g_szDSRESET_STAT,
                CGStatesDesc::getSMStatDesc(ret));

            if (ret == SM_OK)
            {
                logInfo(m_pParent, sResetStat);
            }
            else if(ret == SM_SPOOLED)
            {   
                logInfo(m_pParent, sResetStat, true);
            }
            else 
            {
                logErrr(m_pParent, sResetStat);
            }

            updateDSList();
        }
        catch(CGEMErr& gErr)
        {
            logErrr(m_pParent, gErr.what());
        }
    } 
}

void DSDlg::onButtonUpdateDSDir(wxCommandEvent& event)
{
    updateDSList();
}

void DSDlg::onButtonDeleteDS(wxCommandEvent& event)
{
    wxString sDSName = m_lstDS->GetStringSelection();

    if(sDSName.IsEmpty())
    {
        wxMessageBox("Noting to delete, please select the name of"
            " Data Set you want to delete.",
            g_szAPPNAME, wxICON_INFORMATION, this);
        return;
    }

    wxString sMsg = wxString::Format("Are you sure you want to delete"
        " the '%s' Data Set?", sDSName.c_str()); 
    if (wxMessageBox(sMsg, g_szAPPNAME, 
        wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
    {
        try
        {
            bool bRet = m_pDrv->deleteDS(sDSName);

            wxString sMsgDelDS;
            sMsgDelDS.Printf("'%s' %s: %s.", sDSName.c_str(), g_szDSDEL_STAT,
                bRet ? "successful" : "unsuccessful");

            if (bRet)
            {
                //send delete notification
                logInfo(m_pParent, sMsgDelDS);
                updateDSList();
            }
            else
            {
                logErrr(m_pParent, sMsgDelDS);   
            }
        }
        catch(CGEMErr& gErr)
        {
            logErrr(m_pParent, gErr.what());
        }
    }
}

void DSDlg::onButtonUploadDS(wxCommandEvent& event)
{
    wxString sDSName = m_lstDS->GetStringSelection();

    if(sDSName.IsEmpty())
    {
        wxMessageBox("Noting to upload, please select the name of"
            " Data Set you want to upload to the Host.",
            g_szAPPNAME, wxICON_INFORMATION, this);
        return;
    }

    wxString sMsg = wxString::Format("Are you sure you want to upload"
        " the '%s' Data Set to the Host?", sDSName.c_str()); 
    if (wxMessageBox(sMsg, g_szAPPNAME, 
        wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
    {
        try
        {
            SECS_B ACKC13;
            eSMStat ret = m_pDrv->setDSSend(sDSName, ACKC13);
            
            wxString sUploadStat;
            sUploadStat.Printf("%s: %s.", g_szDSUPL_STAT,
                CGStatesDesc::getSMStatDesc(ret));

            if (ret == SM_OK)
            {
                wxString sMsgACKC13;
                sMsgACKC13.Printf("'%s' %s: %s.", sDSName.c_str(), 
                    g_szDSUPL_STAT, 
                    CGStatesDesc::getACKC13Desc((eACKC13)ACKC13));   

                if(ACKC13 == S13_OK)
                {
                    logInfo(m_pParent, sMsgACKC13);
                }
                else
                {
                    logErrr(m_pParent, sMsgACKC13);
                }
            }
            else if (ret == SM_SPOOLED)
            {
                logInfo(m_pParent, sUploadStat, true);
            }
            else 
            {
                logErrr(m_pParent, sUploadStat);
            }
        }
        catch(CGEMErr& gErr)
        {
            logErrr(m_pParent, gErr.what());
        }
    }
}

void* DSDlg::downloadDSFromHost(void* pvParam)
{	
    DSDlg* pDlg = static_cast<DSDlg*>(pvParam);
    assert(pDlg);

    try
    {
        wxString sDSName = pDlg->m_txtDownloadDS->GetValue();

        eSMStat ret = pDlg->m_pDrv->downloadDSFromHost(sDSName);

        wxString sDownloadStat;
        sDownloadStat.Printf("%s: %s.", g_szDSDOWN_STAT,
            CGStatesDesc::getSMStatDesc(ret));

        if (ret == SM_OK)
        {
            logInfo(pDlg->m_pParent, sDownloadStat);
        }
        else if (ret == SM_SPOOLED)
        {
            logInfo(pDlg->m_pParent, sDownloadStat, true);
        }
        else 
        {
            logErrr(pDlg->m_pParent, sDownloadStat);
        }

        //update the DS list
        wxCommandEvent event(wxEVT_UPDATE_DS_LIST);
        pDlg->GetEventHandler()->AddPendingEvent(event);
    }
    catch(CGEMErr& gErr)
    {
        logErrr(pDlg->m_pParent, gErr.what());
    }

    return 0;
}

wxSizer* DSDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxBoxSizer* item1 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item3 = new wxStaticBox(parent, -1, 
        wxT("Data Set Download from Host"));

    wxStaticBoxSizer* item2 = new wxStaticBoxSizer(item3, wxVERTICAL);

    wxFlexGridSizer* item4 = new wxFlexGridSizer(1, 0, 0);
    item4->AddGrowableCol(0);

    m_txtDownloadDS = new wxTextCtrl(parent, ID_TEXT_DOWNLOAD_DS, 
        wxT(""), wxDefaultPosition, wxDefaultSize);

    m_txtDownloadDS->SetName(wxT("m_txtDownloadDS"));
    item4->Add(m_txtDownloadDS, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* item6 = new wxFlexGridSizer(2, 0, 0);

    m_btnDownloadDS = new wxButton(parent, ID_BUTTON_DOWNLOAD_DS, 
        wxT("&Download"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnDownloadDS->SetName(wxT("m_btnDownloadDS"));
    item6->Add(m_btnDownloadDS, 0, wxALIGN_CENTER|wxALL, 5);

    m_btnResetDS = new wxButton(parent, ID_BUTTON_RESET_DS, 
        wxT("&Reset"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnResetDS->SetName(wxT("m_btnResetDS"));
    item6->Add(m_btnResetDS, 0, wxALIGN_CENTER|wxALL, 5);

    item4->Add(item6, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);

    item2->Add(item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item2, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    item0->Add(item1, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* item9 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item11 = new wxStaticBox(parent, -1, 
        wxT("Equipment's Data Set directory content"));

    wxStaticBoxSizer* item10 = new wxStaticBoxSizer(item11, wxVERTICAL);

    wxFlexGridSizer* item12 = new wxFlexGridSizer(1, 0, 0);
    item12->AddGrowableCol(0);
    item12->AddGrowableRow(0);

    wxString* strs13 = (wxString*) NULL;
    m_lstDS = new wxListBox(parent, ID_LISTBOX_DS, 
        wxDefaultPosition, wxSize(320,150), 0, strs13, wxLB_SINGLE);

    m_lstDS->SetName(wxT("m_lstDS"));
    item12->Add(m_lstDS, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* item14 = new wxFlexGridSizer(4, 0, 0);

    m_btnUpdateDSDir = new wxButton(parent, ID_BUTTON_UPDATE_DS_DIR, 
        wxT("U&pdate"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnUpdateDSDir->SetName(wxT("m_btnUpdateDSDir"));
    item14->Add(m_btnUpdateDSDir, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_btnDeleteDS = new wxButton(parent, ID_BUTTON_DELETE_DS, 
        wxT("Dele&te"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnDeleteDS->SetName(wxT("m_btnDeleteDS"));
    item14->Add(m_btnDeleteDS, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_btnUploadDS = new wxButton(parent, ID_BUTTON_UPLOAD_DS, 
        wxT("&Upload"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnUploadDS->SetName(wxT("m_btnUploadDS"));
    item14->Add(m_btnUploadDS, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item12->Add(item14, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);

    item10->Add(item12, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item9->Add(item10, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    item0->Add(item9, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* item18 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item20 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item19 = new wxStaticBoxSizer(item20, wxVERTICAL);

    wxBoxSizer* item21 = new wxBoxSizer(wxVERTICAL);

    wxButton* item22 = new wxButton(parent, wxID_CANCEL, 
        wxT("Close"), wxDefaultPosition, wxDefaultSize, 0);

    item22->SetDefault();
    item21->Add(item22, 0, wxALIGN_CENTER|wxALL, 5);

    item19->Add(item21, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);

    item18->Add(item19, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item0->Add(item18, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}
