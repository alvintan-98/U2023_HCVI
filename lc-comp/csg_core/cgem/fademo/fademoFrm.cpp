//-----------------------------------------------------------------------------
//
//  Workfile:       fademoFrm.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           27/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Class represents main window frame(app GUI)
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           27/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           12/11/2012
//  Author:         Hakob Nalbandyan
//  Comment:        Made frame resizeable
//
//-----------------------------------------------------------------------------

#include "stdwx.h"
#include <wx/textctrl.h>
#include <wx/statline.h>
#include <wx/filedlg.h>
#include <wx/filename.h>
#include <wx/file.h>

#include "fademoApp.h"
#include "fademoFrm.h"
#include "LogFiltersDlg.h"
#include "SMLSendRecvDlg.h"
#include "NewLotDlg.h"
#include "WxCustomLogger.h"

#include "SECSHelper.h"
#include "SECSHelper2.h"
#include "UserMsg.h"

#if defined(__WXGTK__) || defined(__WXMOTIF__)
	#include "fademo.xpm"
#endif

// IDs for the controls and the menu commands
enum
{
    // menu items
    Minimal_Quit = 1,
    Minimal_About
};

// the event tables connect the wxWidgets events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
IMPLEMENT_CLASS(fademoFrame, wxFrame)
BEGIN_EVENT_TABLE(fademoFrame, wxFrame)
    EVT_CLOSE(fademoFrame::OnClose)
    EVT_IDLE(fademoFrame::OnIdle)

    EVT_MENU(Minimal_Quit,          fademoFrame::OnQuit)
    EVT_MENU(Minimal_About,         fademoFrame::OnAbout)
    EVT_LISTBOX(ID_LISTBOX_EQUIP,   fademoFrame::OnEquipListSelect)
    
    EVT_BUTTON(ID_BUTTON_GETPPLIST, fademoFrame::OnButtonGetPPList)
    EVT_BUTTON(ID_BUTTON_DOWNLOADPP,fademoFrame::OnButtonDownloadPP)
    EVT_BUTTON(ID_BUTTON_UPLOADPP,  fademoFrame::OnButtonUploadPP)
    EVT_BUTTON(ID_BUTTON_DELETEPP,  fademoFrame::OnButtonDeletePP)
    EVT_BUTTON(ID_BUTTON_SENDSML,   fademoFrame::OnButtonSendSML)
    EVT_BUTTON(ID_BUTTON_PURGESPOOL,fademoFrame::OnButtonPurgeSpool)
    
    EVT_BUTTON(ID_BUTTON_STARTEXEC, fademoFrame::OnButtonSTARTEXEC)
    EVT_BUTTON(ID_BUTTON_STOPEXEC,  fademoFrame::OnButtonSTOPEXEC)
    EVT_BUTTON(ID_BUTTON_PPSELECT,  fademoFrame::OnButtonPPSELECT)
    EVT_BUTTON(ID_BUTTON_NEWLOT,    fademoFrame::OnButtonNEWLOT)
    EVT_BUTTON(ID_BUTTON_CLOSELOT,  fademoFrame::OnButtonCLOSELOT)
    EVT_BUTTON(ID_BUTTON_START,     fademoFrame::OnButtonSTART)
    EVT_BUTTON(ID_BUTTON_STOP,      fademoFrame::OnButtonSTOP)
    EVT_BUTTON(ID_BUTTON_ABORT,     fademoFrame::OnButtonABORT)
    EVT_BUTTON(ID_BUTTON_PAUSE,     fademoFrame::OnButtonPAUSE)
    EVT_BUTTON(ID_BUTTON_RESUME,    fademoFrame::OnButtonRESUME)

    EVT_BUTTON(ID_BUTTON_PAUSELOG,  fademoFrame::OnButtonPauseLog)
    EVT_BUTTON(ID_BUTTON_CLEARLOG,  fademoFrame::OnButtonClearLog)
    EVT_BUTTON(ID_BUTTON_LOGFILTERS,fademoFrame::OnButtonLogFilters)
    //EVT_BUTTON(ID_BUTTON_LOGSAVEAS, fademoFrame::OnButtonSaveAs)
END_EVENT_TABLE()

// frame constructor
fademoFrame::fademoFrame(const wxString& title, const wxPoint& pos, 
    const wxSize& size) : wxFrame((wxFrame *)NULL, wxID_ANY, title, pos, size,
    wxDEFAULT_FRAME_STYLE & (wxMINIMIZE_BOX | wxSYSTEM_MENU | wxCAPTION | wxRESIZE_BORDER | wxCLOSE_BOX))
{
    // set the frame icon
	SetIcon(wxICON(fademo));
    
    // create menu bars
    wxMenu *fileMenu = new wxMenu("", wxMENU_TEAROFF);
    wxMenu *helpMenu = new wxMenu("", wxMENU_TEAROFF);

    fileMenu->Append(Minimal_Quit, _("E&xit\tAlt-X"),
        _("Quit this program"));

    helpMenu->Append(Minimal_About, _("&About...\tCtrl-A"), 
        _("Show about dialog"));

    // now append the freshly created menu to the menu bar...
    wxMenuBar *menuBar = new wxMenuBar();
    menuBar->Append(fileMenu, _("&File"));
    menuBar->Append(helpMenu, _("&Help"));

    // ... and attach this menu bar to the frame
    SetMenuBar(menuBar);

    wxPanel* panel = new wxPanel(this);
    
    wxSizer* pSizer = InitView(panel);
    pSizer->SetSizeHints(this);
}

fademoFrame::~fademoFrame()
{
    
}

void fademoFrame::addPendingMsg(WxMsg& msg)
{
    m_mutPendLock.lock();
    
    WxMsg* pMsg = msg.clone();
    m_quePend.push_back(pMsg);
    
    m_mutPendLock.unlock();

    wxWakeUpIdle();
}

void fademoFrame::processPendingMessages()
{
    while (m_quePend.size() != 0)
    {
        m_mutPendLock.lock();
        WxMsg* pMsg = m_quePend.front();
        assert(pMsg);

        m_quePend.pop_front();
        m_mutPendLock.unlock();

        int iID = pMsg->getID();
        if (iID == wxMSG_UPDATE_LOG)
        {
            OnUpdateLog(*pMsg);
        }
        else if (iID == wxMSG_ESTABCOMM)
        {
            OnConnect(*pMsg);
        }
        else if (iID == wxMSG_SENDRECV)
        {
            OnSendRecv(*pMsg);
        }
        else if (iID == wxMSG_EVENTREPORT)
        {
            OnEventReport(*pMsg);
        }
        else if (iID == wxMSG_ALARMREPORT)
        {
            OnAlarmReport(*pMsg);
        }
        else if (iID == wxMSG_TERMMSG)
        {
            OnTerminalMsg(*pMsg);
        }
        else if (iID == wxMSG_S9ERRMSG)
        {
            OnS9Error(*pMsg);
        }
        else if (iID == wxMSG_UPDATE_UI)
        {
            OnUpdateUI(*pMsg);
        }
        delete pMsg;

    }
}

void fademoFrame::OnIdle(wxIdleEvent& event)
{
    processPendingMessages();  
}

void fademoFrame::initEquipmentsList()
{
    m_lstEquipments->Clear();

    HostApp* pHostApp = wxGetApp().getHostApp();
    for (int i = 0; i < (int)pHostApp->getHostCntlCount(); i++)
    {
        HostCntl* pHostCntl = pHostApp->getHostCntl(i);
        const char* pszDesc = pHostCntl->getDescription();
        
        m_lstEquipments->Insert(pszDesc, i);

        EquipInfo* pEquipInfo = new EquipInfo;
        pHostCntl->setUserData(pEquipInfo);
    }

    if(m_lstEquipments->GetCount())
    {
        m_lstEquipments->Select(0);
    }   
}

void fademoFrame::updateEquipmentsList()
{
    wxCommandEvent evt;
    OnEquipListSelect(evt);
}

void fademoFrame::disableAllControls()
{
	//disable pp and SML buttons
	m_btnGetPPList->Enable(FALSE);
	m_btnDownloadPP->Enable(FALSE);
	m_btnUploadPP->Enable(FALSE);
	m_btnDeletePP->Enable(FALSE);
	m_btnSendSML->Enable(FALSE);
	
	//disable remote command buttons
    m_btnStartExec->Enable(FALSE);
    m_btnStopExec->Enable(FALSE);
    m_btnPPSelect->Enable(FALSE);
    m_btnNewLot->Enable(FALSE);
    m_btnCloseLot->Enable(FALSE);
    m_btnStart->Enable(FALSE);
    m_btnStop->Enable(FALSE);
    m_btnAbort->Enable(FALSE);
    m_btnPause->Enable(FALSE);
    m_btnResume->Enable(FALSE);	
}

HostCntl*  fademoFrame::getCurrentHostCntl()
{
    int iID = m_lstEquipments->GetSelection();
    return getHostCntlAt(iID);
}

HostCntl*  fademoFrame::getHostCntlAt(int iID)
{
    HostCntl* pHostCntl = NULL;
    
    if (iID >= 0)
    {
        HostApp* pHostApp = wxGetApp().getHostApp();
        pHostCntl = pHostApp->getHostCntl(iID);
    }
    
    return pHostCntl;
}

EquipInfo* fademoFrame::getCurrentInfo()
{
    int iID = m_lstEquipments->GetSelection();
    return getInfoAt(iID);
}

EquipInfo* fademoFrame::getInfoAt(int iID)
{
    EquipInfo* pInfo = NULL;
    
    if (iID >= 0)
    {
        HostCntl* pHostCntl = getHostCntlAt(iID);
        if (pHostCntl)
        {
            pInfo = (EquipInfo*)pHostCntl->getUserData();
        }
    }
    return pInfo;
}

void fademoFrame::OnClose(wxCloseEvent& event)
{
    int ans = wxMessageBox("Are you sure you want to exit application?", 
        _("FAdemo"), wxYES_NO | wxICON_QUESTION, this);

    if (ans == wxYES)
    {
        HostApp* pHostApp = wxGetApp().getHostApp();
        pHostApp->done();

        for (int i = 0; i < (int)pHostApp->getHostCntlCount(); i++)
        {
            HostCntl* pHostCntl = pHostApp->getHostCntl(i);
            EquipInfo* pEquipInfo = (EquipInfo*)pHostCntl->getUserData();
            if (pEquipInfo)
            {
                delete pEquipInfo;
                pHostCntl->setUserData(NULL);
            }
        }

        processPendingMessages();

        this->Destroy();
    }
}

void fademoFrame::OnButtonGetPPList(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();

    if(!pHostCntl->runSendAsync(UserMsg::secsGetPPList, pHostCntl))
    {   
        wxString msg;
        msg.Printf(_("Can not send async 'Get PP list' to equipment"));
    
        wxMessageBox(msg, "FADemo - Get PP error", 
            wxOK | wxICON_ERROR);
    }
}

void fademoFrame::OnButtonDownloadPP(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();

    wxString filename = wxFileSelector("Choose a Process Program to" \
        " download to equipment");

    if (!filename.empty())
    {
        UserMsg::prmPPDown* pPrm = new UserMsg::prmPPDown;
        pPrm->pHostCntl = pHostCntl;

        //assigning file name to PP name (without path, only a name)
        wxFileName nameWOPath(filename);
        
        uint32 uiPPIDLen =  nameWOPath.GetName().Len();
        if (uiPPIDLen > 0 && uiPPIDLen <= MAX_PPID_STR )
        {
            wxFile wxPPFile;
            if (wxPPFile.Open(filename))
            {
                pPrm->uiPPSize = wxPPFile.SeekEnd();
                pPrm->sPPID = nameWOPath.GetName().c_str();
    
                pPrm->pPPBody = new unsigned char[pPrm->uiPPSize + 1];
                pPrm->pPPBody[pPrm->uiPPSize] = '\0';
                
                wxPPFile.Seek(0);
                uint32 uiActualRead = wxPPFile.Read(pPrm->pPPBody, pPrm->uiPPSize);
                
                wxPPFile.Close();

                if (uiActualRead == pPrm->uiPPSize)
                {
                    if(!pHostCntl->runSendAsync(UserMsg::secsDownloadPP, pPrm))
                    {   
                        wxString msg;
                        msg.Printf(_("Can not send async 'Download PP' to equipment"));
                    
                        wxMessageBox(msg, "FADemo - PP download error", 
                            wxOK | wxICON_ERROR);
                    }
                }
                else
                {
                    wxString msg;
                    msg.Printf(_("Can not read from %s"), filename.c_str());
                    
                    wxMessageBox(msg, "FADemo - PP download error", 
                        wxOK | wxICON_ERROR);
                }
            }
            else
            {
                wxString msg;
                msg.Printf(_("Can not open %s for read"), filename.c_str());
                    
                wxMessageBox(msg, "FADemo - PP download error", 
                    wxOK | wxICON_ERROR);
            }
        }
        else
        {
            wxString msg;
            msg.Printf(_("According to GEM standard Process Program\n"\
                "name length can not be more than %d symbols!"), MAX_PPID_STR);
            
            wxMessageBox(msg, "FADemo - PP download error", 
                wxOK | wxICON_ERROR);
        }
    }
}

void fademoFrame::OnButtonUploadPP(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();
    
    int iID = m_cboPP->GetSelection();
    
    if (iID >= 0)
    {
        wxString sPPID =  m_cboPP->GetStringSelection();

        UserMsg::prmPPID* pPrm = new UserMsg::prmPPID;
        pPrm->pHostCntl = pHostCntl;
        pPrm->sPPID = sPPID.c_str();

        //uploading of process program can take long time
        //so we need to do it asynchronously
        if (!pHostCntl->runSendAsync(UserMsg::secsUploadPP, pPrm))
        {
            wxString msg;
            msg.Printf(_("Can not send async message 'Upload PP' to equipment"));
            wxMessageBox(msg, "FADemo - PP upload error", wxOK | wxICON_ERROR);
        }
    }
    else
    {
        wxString msg;
        msg.Printf(_("Select a process program to upload"));
        wxMessageBox(msg, "FADemo - PP upload error", wxOK | wxICON_ERROR);
    }
}

void fademoFrame::OnButtonDeletePP(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();
    
    int iID = m_cboPP->GetSelection();
    
    if (iID >= 0)
    {
        wxString sPPID =  m_cboPP->GetStringSelection();

        wxString msg;
        msg.Printf(_("Are you sure you want to delete '%s'\nfrom equipment %s ?"), 
            sPPID.c_str(), pHostCntl->getDescription());

        int res = wxMessageBox(msg, "FADemo - PP delete", wxYES_NO | wxICON_QUESTION);

        if(res == wxYES)
        {
            UserMsg::prmPPID* pPrm = new UserMsg::prmPPID;
            pPrm->pHostCntl = pHostCntl;
            pPrm->sPPID = sPPID.c_str();

            if(!pHostCntl->runSendAsync(UserMsg::secsDeletePP, pPrm))
            {   
                wxString msg;
                msg.Printf(_("Can not send async 'Delete PP' to equipment"));

                wxMessageBox(msg, "FADemo - Delete PP error", 
                    wxOK | wxICON_ERROR);
            }
        }
    }
    else
    {
        wxString msg;
        msg.Printf(_("Select a process program to delete"));
        wxMessageBox(msg, "FADemo - PP delete error", wxOK | wxICON_ERROR);
    }
}


void fademoFrame::OnButtonSendSML(wxCommandEvent& event)
{
    static SMLSendRecvDlg dlg(_("SML messages send and receive"), 
        wxPoint(-1, -1), wxSize(400, 350), this);

    // Show/hide SMLSendRecvDlg
    dlg.Show( !dlg.IsShown() );
}

void fademoFrame::OnButtonPurgeSpool(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();
    pHostCntl->runSendAsync(UserMsg::secsPurgeSpool, pHostCntl);
}

void fademoFrame::OnButtonSTARTEXEC(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();

    UserMsg::prmRCMD* pPrm = new UserMsg::prmRCMD;
    pPrm->pHostCntl = pHostCntl;
    pPrm->sRCMDName = "START-EXEC";
    pPrm->sSMLMsg = "S2F41W <L <A \"START-EXEC\"> <L>>.";
    
    pHostCntl->runSendAsync(UserMsg::secsRemoteCommandSML, pPrm);
}

void fademoFrame::OnButtonSTOPEXEC(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();

    UserMsg::prmRCMD* pPrm = new UserMsg::prmRCMD;
    pPrm->pHostCntl = pHostCntl;
    pPrm->sRCMDName = "STOP-EXEC";
    pPrm->sSMLMsg = "S2F41W <L <A \"STOP-EXEC\"> <L>>.";
    
    pHostCntl->runSendAsync(UserMsg::secsRemoteCommandSML, pPrm);
}

void fademoFrame::OnButtonPPSELECT(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();
    
    std::string sPPID = m_cboPP->GetStringSelection().c_str();
    if (sPPID.length())
    {
        UserMsg::prmRCMD* pPrm = new UserMsg::prmRCMD;
        pPrm->pHostCntl = pHostCntl;
        pPrm->sRCMDName = "PP_SELECT";
        pPrm->sSMLMsg = (std::string)"S2F41W <L <A \"PP_SELECT\">" +
            "<L 1 <L 2 <A \"PPID\"> <A \"" + sPPID + "\">>>>.";
    
        pHostCntl->runSendAsync(UserMsg::secsRemoteCommandSML, pPrm);
    }
    else
    {
        wxString msg;
        msg.Printf(_("PP-SELECT needs you select a process program"));
        wxMessageBox(msg, "FADemo - PP-SELECT error", wxOK | wxICON_ERROR);   
    }

}

void fademoFrame::OnButtonNEWLOT(wxCommandEvent& event)
{
    NewLotDlg* dlg = new NewLotDlg (this, _("FADemo NEW-LOT parameters"));
    dlg->CentreOnParent(); 

    if( dlg->ShowModal() == wxID_OK)
    {
        HostCntl* pHostCntl = getCurrentHostCntl();

        UserMsg::prmRCMD* pPrm = new UserMsg::prmRCMD;
        pPrm->pHostCntl = pHostCntl;
        pPrm->sRCMDName = "NEW-LOT";
        
        int iNLType = dlg->getType();

        if(iNLType == 0)
        {
            //NEW-LOT without parameters
            pPrm->sSMLMsg = "S2F41W <L[2] <A \"NEW-LOT\"> <L[0]>>.";
        }
        else if(iNLType == 1)
        {
            //NEW-LOT with LotID
            format(pPrm->sSMLMsg, "S2F41W <L[2] <A \"NEW-LOT\"> " \
                                  "<L[1] " \
                                  "<L[2] <A \"LOTID\">   <A  \"%s\">> " \
                                  ">>.",
                    dlg->getLotID().c_str()
                  );
        }
        else
        {
            //NEW-LOT with LotID, WaferID, WaferCount, Missing Wafers

            wxString sMisWaf = dlg->getMissingWafers();
            if(sMisWaf.Length() == 0)
            {
                sMisWaf = "";
            }

            format(pPrm->sSMLMsg, "S2F41W <L[2] <A \"NEW-LOT\"> " \
                                  "<L[4] " \
                                  "<L[2] <A \"LOTID\">   <A  \"%s\">> " \
                                  "<L[2] <A \"WAFERID\"> <A  \"%s\">> " \
                                  "<L[2] <A \"WAFCNT\">  <U4 %u>> " \
                                  "<L[2] <A \"MISWAF\">  <A[%d]  \"%s\">> " \
                                  ">>.",
                    dlg->getLotID().c_str(), 
                    dlg->getWaferID().c_str(),
                    dlg->getWafersCount(),
                    sMisWaf.length(),
                    sMisWaf.c_str()
                  );
        }
    
        pHostCntl->runSendAsync(UserMsg::secsRemoteCommandSML, pPrm);
    }

    dlg->Destroy();
}

void fademoFrame::OnButtonCLOSELOT(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();

    UserMsg::prmRCMD* pPrm = new UserMsg::prmRCMD;
    pPrm->pHostCntl = pHostCntl;
    pPrm->sRCMDName = "CLOSE-LOT";
    pPrm->sSMLMsg = "S2F41W <L <A \"CLOSE-LOT\"> <L>>.";
    
    pHostCntl->runSendAsync(UserMsg::secsRemoteCommandSML, pPrm);
}

void fademoFrame::OnButtonSTART(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();

    UserMsg::prmRCMD* pPrm = new UserMsg::prmRCMD;
    pPrm->pHostCntl = pHostCntl;
    pPrm->sRCMDName = "START";
    pPrm->sSMLMsg = "S2F41W <L <A \"START\"> <L>>.";
    
    pHostCntl->runSendAsync(UserMsg::secsRemoteCommandSML, pPrm);
}

void fademoFrame::OnButtonSTOP(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();

    UserMsg::prmRCMD* pPrm = new UserMsg::prmRCMD;
    pPrm->pHostCntl = pHostCntl;
    pPrm->sRCMDName = "UNLOAD";  // "STOP";
    pPrm->sSMLMsg = "S2F41W <L <A \"UNLOAD\"> <L>>.";  // "S2F41W <L <A \"STOP\"> <L>>.";
    
    pHostCntl->runSendAsync(UserMsg::secsRemoteCommandSML, pPrm);
}

void fademoFrame::OnButtonABORT(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();

    UserMsg::prmRCMD* pPrm = new UserMsg::prmRCMD;
    pPrm->pHostCntl = pHostCntl;
    pPrm->sRCMDName = "ABORT";
    pPrm->sSMLMsg = "S2F41W <L <A \"ABORT\"> <L>>.";
    
    pHostCntl->runSendAsync(UserMsg::secsRemoteCommandSML, pPrm);
}

void fademoFrame::OnButtonPAUSE(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();

    UserMsg::prmRCMD* pPrm = new UserMsg::prmRCMD;
    pPrm->pHostCntl = pHostCntl;
    pPrm->sRCMDName = "PAUSE";
    pPrm->sSMLMsg = "S2F41W <L <A \"PAUSE\"> <L>>.";
    
    pHostCntl->runSendAsync(UserMsg::secsRemoteCommandSML, pPrm);
}

void fademoFrame::OnButtonRESUME(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();

    UserMsg::prmRCMD* pPrm = new UserMsg::prmRCMD;
    pPrm->pHostCntl = pHostCntl;
    pPrm->sRCMDName = "RESUME";
    pPrm->sSMLMsg = "S2F41W <L <A \"RESUME\"> <L>>.";
    
    pHostCntl->runSendAsync(UserMsg::secsRemoteCommandSML, pPrm);
}

void fademoFrame::OnButtonPauseLog(wxCommandEvent& event)
{
    wxString sLable = m_btnPauseLog->GetLabel();
    if (sLable == "Pause Log")
    {
        wxGetApp().getLogger()->pauseOutput();

        m_btnPauseLog->SetLabel("Resume Log");
    }
    else
    {   
        wxGetApp().getLogger()->resumeOutput();
        
        m_btnPauseLog->SetLabel("Pause Log");
    }
}

void fademoFrame::OnButtonClearLog(wxCommandEvent& event)
{
    wxString msg;
    msg.Printf(_("Are you sure you want to clear the log?"));

    int res = wxMessageBox(msg, "FADemo - Clear log", wxYES_NO | wxICON_QUESTION);

    if(res == wxYES)
    {
        //m_txtLog->Clear();
        //m_txtLogErr->Clear();
        m_lstLog->DeleteAllItems();
    }
}

void fademoFrame::OnButtonLogFilters(wxCommandEvent& event)
{
    LogFiltersDlg dlg(_("Log filters"), 
        wxPoint(-1, -1), wxSize(400, 350));

    dlg.ShowModal();
}

/*
void fademoFrame::OnButtonSaveAs(wxCommandEvent& event)
{
    wxString sFileName = wxFileSelector("Choose a file to save the log", 
        NULL, NULL, "*.log", wxFileSelectorDefaultWildcardStr, 
        wxSAVE | wxOVERWRITE_PROMPT, this);

    if (!sFileName.empty())
    {
        
        FILE* LogFile = NULL; 
        
        if((LogFile = fopen(sFileName.c_str(), "wb")) != NULL )
        {
            int iSize = fwrite(m_txtLog->GetValue().c_str(), 
                sizeof(unsigned char), m_txtLog->GetValue().size(), LogFile);

            if (!iSize)
            {
                wxString msg;        
                msg.Printf(_("Error while writing to file %s"), sFileName.c_str());
                wxMessageBox(msg);
            }
                
            fclose(LogFile);
        }
        else
        {
            wxString msg;        
            msg.Printf(_("Error while opening file %s"), sFileName.c_str());
            wxMessageBox(msg);
        }
    }
}
*/

void fademoFrame::OnQuit(wxCommandEvent& event)
{
    // TRUE is to force the frame to close
    Close(TRUE);
}

void fademoFrame::OnAbout(wxCommandEvent& event)
{
    // called when help - about is picked from the menu or toolbar
    wxString msg;
    msg.Printf(_(
        "FADemo 2004 - Factory Automation Demo using GEM/SECSII/HSMS standards\n" \
        "(C) Credence Systems Corporation, 2003-2004\n\n"));

    wxMessageBox(msg, _("FADemo"), wxOK | wxICON_INFORMATION, this);
}

void fademoFrame::OnEquipListSelect(wxCommandEvent& event)
{
    //Getting the current selected list item text
    int iID = m_lstEquipments->GetSelection();
    static int nPrevSel = -1;

    if(nPrevSel != iID)
    {
        wxString sEquip = m_lstEquipments->GetString(iID);

        SetLabel((wxString)"FADemo" + " - " + sEquip);
    
        HostCntl* pHostCntl = getCurrentHostCntl();
        pHostCntl->getNoteUpdateUI()->notify(iID);
        
        nPrevSel = iID;
    }
}

void fademoFrame::OnUpdateLog(WxMsg& msg)
{
    Logger::prm* pPrm = (Logger::prm*)msg.getData();

    assert(pPrm);
    
    static uint32 uiMaxLines = 2048;

    if (pPrm)
    {
        // to speed up inserting we hide the control temporarily
        m_lstLog->Hide();

		//this allows to provide ring property of m_Log window
		int nCount = m_lstLog->GetItemCount() % (uiMaxLines + 1);
		if(nCount == (int)uiMaxLines)
		{
			m_lstLog->DeleteItem(0);
			nCount--;
		}

        long tmp = m_lstLog->InsertItem(nCount, pPrm->szDateTime, 0);
        m_lstLog->SetItemData(tmp, nCount);
        m_lstLog->SetItem(nCount, 1, pPrm->sFrom.c_str());
        m_lstLog->SetItem(nCount, 2, Logger::getLogTypeDesc(pPrm->type));
        m_lstLog->SetItem(nCount, 3, pPrm->sMsg.c_str());

        m_lstLog->EnsureVisible(nCount);

        m_lstLog->Show();
    }
    delete pPrm;
}

void fademoFrame::OnConnect(WxMsg& msg)
{
    NoteEstabComm::prm* pPrm = (NoteEstabComm::prm* )msg.getData();
    
    int iHandle= pPrm->iHandle;
    bool bIsConnected = pPrm->bIsConnected;

    HostCntl* pHostCntl = getHostCntlAt(iHandle);
    const char* pszMDLN = pPrm->pszMDLN;
    const char* pszSoftRev = pPrm->pszSoftRev;
    
    const char* pszDesc = pHostCntl->getDescription();
    
    if (bIsConnected)
    {
        wxGetApp().getLogger()->add(DiagL05, pszDesc, 
            "%s %s is connected", pszMDLN, pszSoftRev);   
    }
    else
    {
        wxGetApp().getLogger()->add(DiagL05, pszDesc, 
            "%s %s is disconnected", pszMDLN, pszSoftRev);    
    }
    
    EquipInfo* pEquipInfo = getInfoAt(iHandle);
    if (pEquipInfo)
    {
        pEquipInfo->setLinkState(bIsConnected);

        if(bIsConnected)
        {
		    pHostCntl->runSendAsync(UserMsg::secsInitialProcess, pHostCntl);
        }
        else
        {
            pEquipInfo->setControlState("N/A");
            pEquipInfo->setProcessState("N/A");
            pEquipInfo->setControlState("N/A");

            StringVec* pVec = pEquipInfo->getPPVector();
            pVec->erase(pVec->begin(), pVec->end());
        }
    }
    pHostCntl->getNoteUpdateUI()->notify(pHostCntl->getHandle());
    
    delete pPrm;
}

void fademoFrame::OnSendRecv(WxMsg& msg)
{
    NoteSendRecv::prm* pPrm = (NoteSendRecv::prm*)msg.getData();
    
    int iHandle= pPrm->iHandle;
    bool bIsSend = pPrm->bIsSend;
    char* pszMsg = pPrm->pszSMLMessage;
    
    HostCntl* pHostCntl = getHostCntlAt(iHandle);
   
    const char* pszDesc = pHostCntl->getDescription();

    if (!bIsSend)
    {
        wxGetApp().getLogger()->add(DiagL03, pszDesc, 
            "Received:\n%s", pszMsg);
    }
    else
    {
        wxGetApp().getLogger()->add(DiagL03, pszDesc, 
            "Sent:\n%s", pszMsg);
    }

    delete[] pszMsg;
    delete pPrm;
}

void fademoFrame::OnEventReport(WxMsg& msg)
{
    NoteEventReportWX::prm* pPrm = (NoteEventReportWX::prm*)msg.getData();
    
    int iHandle= pPrm->iHandle;
    bool bIsAnnotated = pPrm->bIsAnnotated;
    SECS_U4 CEID = pPrm->CEID;
    SECS_U4 DATAID = pPrm->DATAID;
    CDataItem* pRpt = pPrm->pRpt;

    HostCntl* pHostCntl = getHostCntlAt(iHandle);
    
    const char* pszDesc = pHostCntl->getDescription();

    
    if (!bIsAnnotated)
    {
        wxGetApp().getLogger()->add(DiagL05, pszDesc, 
            "Event report %u with data id %u", CEID, DATAID);
    }
    else
    {
        wxGetApp().getLogger()->add(DiagL05, pszDesc, 
            "Annotated event report %u with data id %u", CEID, DATAID);
    }
    
    const HostCfgItem* pCfg = pHostCntl->getConfig();

    if (CEID == pCfg->getControlStateLocal() || 
        CEID == pCfg->getControlStateRemote() ||
        CEID == pCfg->getProcessStateChange())
    {
        if(!pHostCntl->runSendAsync(UserMsg::secsGetStates, pHostCntl))
        {   
            wxGetApp().getLogger()->add(PrgError, pszDesc, 
                "Unable to send 'Get States'");
        }
    }
    else if (CEID == pCfg->getPPChange())
    {
        if(!pHostCntl->runSendAsync(UserMsg::secsGetPPList, pHostCntl))
        {   
            wxGetApp().getLogger()->add(PrgError, pszDesc, 
                "Unable to send 'Get PP list'");
        }
    }
    
    delete pRpt;
    delete pPrm;
}

void fademoFrame::OnAlarmReport(WxMsg& msg)
{
    NoteAlarmReportWX::prm* pPrm = (NoteAlarmReportWX::prm*)msg.getData();
    
    int iHandle= pPrm->iHandle;
    bool bIsSet = pPrm->bIsSet;
    std::string ALTX = pPrm->ALTX;
    
    HostCntl* pHostCntl = getHostCntlAt(iHandle);
    
    const char* pszDesc = pHostCntl->getDescription();


    if (bIsSet)
    {
        wxGetApp().getLogger()->add(DiagL05, pszDesc, 
            "Received alarm report. Alarm %s set", ALTX.c_str());
    }
    else
    {
        wxGetApp().getLogger()->add(DiagL05, pszDesc, 
            "Received alarm report. Alarm %s clear", ALTX.c_str());
    }
    
    delete pPrm;
}

void fademoFrame::OnTerminalMsg(WxMsg& msg)
{
    NoteTerminalMsgWX::prm* pPrm = (NoteTerminalMsgWX::prm*)msg.getData();
    
    int iHandle= pPrm->iHandle;
    char* pszMessage = pPrm->pszMessage;
   
    HostCntl* pHostCntl = getHostCntlAt(iHandle);
    
    const char* pszDesc = pHostCntl->getDescription();

    wxGetApp().getLogger()->add(DiagL05, pszDesc, 
        "Received terminal msg\n%s", pszMessage);
    
    delete[] pszMessage;
    delete pPrm;
}

void fademoFrame::OnS9Error(WxMsg& msg)
{
    NoteS9ErrorWX::prm* pPrm = (NoteS9ErrorWX::prm*)msg.getData();
    
    int iHandle= pPrm->iHandle;
    S9ErrType errType = pPrm->errType;
       
    HostCntl* pHostCntl = getHostCntlAt(iHandle);
    
    const char* pszDesc = pHostCntl->getDescription();

    wxGetApp().getLogger()->add(DiagL05, pszDesc, 
        "S9 error: %s", getS9ErrDesc(errType));
    
    delete pPrm;
}

void fademoFrame::OnUpdateUI(WxMsg& msg)
{
    NoteUpdateUIWX::prm* pPrm = (NoteUpdateUIWX::prm*)msg.getData();
   
    EquipInfo* pInfo = getCurrentInfo();

    if (pInfo)
    {
        //update states
        m_lblLinkState->SetLabel((pInfo->getLinkState()) ? "Enabled" : "Disabled");
        m_lblControlState->SetLabel(pInfo->getControlState());
        m_lblProcessState->SetLabel(pInfo->getProcessState());

        wxString sCurPP;
        if(m_cboPP->GetCount() > 0)
        {
            sCurPP = m_cboPP->GetString(m_cboPP->GetSelection());
        }
        
        //update pp
        m_cboPP->Clear();
        
        StringVec* pVec = pInfo->getPPVector();
        
        pInfo->lockUpdate();
        
        int iNewSel = 0;

        bool bPrevFound = false;

        StringVec::iterator iter;
        for (iter = pVec->begin(); iter != pVec->end(); ++iter)
        {
            if(!bPrevFound)
            {
                if(sCurPP == (*iter).c_str())
                {
                    bPrevFound =  true;
                }
                else
                {
                    ++iNewSel;
                }
            }
            m_cboPP->Append((*iter).c_str());
        }
        pInfo->unlockUpdate();
    
        if(m_cboPP->GetCount() > 0)
        {
            if(!bPrevFound)
            {
                iNewSel = 0;   
            }
            m_cboPP->SetSelection(iNewSel);
        }


        //update buttons
        if (strcmp (pInfo->getControlState(),"Remote") == 0 &&
            pInfo->getLinkState())
        {
            //enable remote command buttons
            m_btnStartExec->Enable(TRUE);
            m_btnStopExec->Enable(TRUE);
            m_btnPPSelect->Enable(TRUE);
            m_btnNewLot->Enable(TRUE);
            m_btnCloseLot->Enable(TRUE);
            m_btnStart->Enable(TRUE);
            m_btnStop->Enable(TRUE);
            m_btnAbort->Enable(TRUE);
            m_btnPause->Enable(TRUE);
            m_btnResume->Enable(TRUE);
        }
        else
        {
            //disable remote command buttons
            m_btnStartExec->Enable(FALSE);
            m_btnStopExec->Enable(FALSE);
            m_btnPPSelect->Enable(FALSE);
            m_btnNewLot->Enable(FALSE);
            m_btnCloseLot->Enable(FALSE);
            m_btnStart->Enable(FALSE);
            m_btnStop->Enable(FALSE);
            m_btnAbort->Enable(FALSE);
            m_btnPause->Enable(FALSE);
            m_btnResume->Enable(FALSE);
        }

        if (pInfo->getLinkState())
        {
            //enable other SECS sender buttons
            m_btnGetPPList->Enable(TRUE);
            m_btnDownloadPP->Enable(TRUE);
            m_btnUploadPP->Enable(TRUE);
            m_btnDeletePP->Enable(TRUE);
            m_btnSendSML->Enable(TRUE);
            m_btnPurgeSpool->Enable(TRUE);
        }
        else
        {
            //disable other SECS sender buttons
            m_btnGetPPList->Enable(FALSE);
            m_btnDownloadPP->Enable(FALSE);
            m_btnUploadPP->Enable(FALSE);
            m_btnDeletePP->Enable(FALSE);
            m_btnSendSML->Enable(FALSE);
            m_btnPurgeSpool->Enable(FALSE);
        }
    }

    delete pPrm;
}


wxSizer* fademoFrame::InitView(wxWindow *parent, bool call_fit, bool set_sizer)
{
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item2 = new wxStaticText( parent, ID_TEXT, wxT("Credence FADemo 2004"), 
        wxDefaultPosition, wxDefaultSize, wxALIGN_RIGHT );

    item2->SetForegroundColour( *wxWHITE );
    item2->SetBackgroundColour( parent->GetBackgroundColour() );
    item2->SetFont( wxFont( 16, wxSWISS, wxNORMAL, wxBOLD ) );
#if defined(__WXMSW__) && !(wxCHECK_VERSION(2,3,0))
    item2->SetSize( item2->GetBestSize() );
#endif
    item1->Add( item2, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL, 5 );

    item0->Add( item1, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item3 = new wxBoxSizer( wxHORIZONTAL );

    wxStaticBox *item5 = new wxStaticBox( parent, -1, wxT("Equipment List ( IP : PORT )") );
    item5->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxBOLD ) );
    wxStaticBoxSizer *item4 = new wxStaticBoxSizer( item5, wxHORIZONTAL );

    wxString *strs6 = (wxString*) NULL;
    m_lstEquipments = new wxListBox( parent, ID_LISTBOX_EQUIP, 
        wxDefaultPosition, wxSize(200,-1), 0, strs6, wxLB_SINGLE );

    m_lstEquipments->SetName( "m_lstEquipments" );
    item4->Add( m_lstEquipments, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );

    item3->Add( item4, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_HORIZONTAL|wxRIGHT, 5 );

    wxBoxSizer *item7 = new wxBoxSizer( wxVERTICAL );

    wxStaticBox *item9 = new wxStaticBox( parent, -1, wxT("Selected equipment states") );
    item9->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxBOLD ) );
    wxStaticBoxSizer *item8 = new wxStaticBoxSizer( item9, wxHORIZONTAL );

    wxBoxSizer *item10 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item11 = new wxBoxSizer( wxHORIZONTAL );

    wxStaticText *item12 = new wxStaticText( parent, ID_TEXT, 
        wxT("Process State:       "), wxDefaultPosition, wxDefaultSize, 0 );

    item12->SetFont( wxFont( 9, wxTELETYPE, wxNORMAL, wxNORMAL ) );
#if defined(__WXMSW__) && !(wxCHECK_VERSION(2,3,0))
    item12->SetSize( item12->GetBestSize() );
#endif
    item11->Add( item12, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    m_lblProcessState = new wxStaticText( parent, ID_TEXT, wxT("N/A"), 
        wxDefaultPosition, wxDefaultSize, 0 );

    m_lblProcessState->SetFont( wxFont( 9, wxTELETYPE, wxNORMAL, wxNORMAL ) );
#if defined(__WXMSW__) && !(wxCHECK_VERSION(2,3,0))
    m_lblProcessState->SetSize( item13->GetBestSize() );
#endif
    m_lblProcessState->SetName( "m_lblProcessState" );
    item11->Add( m_lblProcessState, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item10->Add( item11, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item14 = new wxBoxSizer( wxHORIZONTAL );

    wxStaticText *item15 = new wxStaticText( parent, ID_TEXT, 
        wxT("Control State:       "), wxDefaultPosition, wxDefaultSize, 0 );

    item15->SetFont( wxFont( 9, wxTELETYPE, wxNORMAL, wxNORMAL ) );
#if defined(__WXMSW__) && !(wxCHECK_VERSION(2,3,0))
    item15->SetSize( item15->GetBestSize() );
#endif
    item14->Add( item15, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    m_lblControlState = new wxStaticText( parent, ID_TEXT, 
        wxT("N/A"), wxDefaultPosition, wxDefaultSize, 0 );

    m_lblControlState->SetFont( wxFont( 9, wxTELETYPE, wxNORMAL, wxNORMAL ) );
#if defined(__WXMSW__) && !(wxCHECK_VERSION(2,3,0))
    m_lblControlState->SetSize( m_lblControlState->GetBestSize() );
#endif
    m_lblControlState->SetName( "m_lblControlState" );
    item14->Add( m_lblControlState, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item10->Add( item14, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item17 = new wxBoxSizer( wxHORIZONTAL );

    wxStaticText *item18 = new wxStaticText( parent, ID_TEXT, 
        wxT("Communication State: "), wxDefaultPosition, wxDefaultSize, 0 );

    item18->SetFont( wxFont( 9, wxTELETYPE, wxNORMAL, wxNORMAL ) );
#if defined(__WXMSW__) && !(wxCHECK_VERSION(2,3,0))
    item18->SetSize( item18->GetBestSize() );
#endif
    item17->Add( item18, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    m_lblLinkState = new wxStaticText( parent, ID_TEXT, 
        wxT("N/A"), wxDefaultPosition, wxDefaultSize, 0 );

    m_lblLinkState->SetFont( wxFont( 9, wxTELETYPE, wxNORMAL, wxNORMAL ) );
#if defined(__WXMSW__) && !(wxCHECK_VERSION(2,3,0))
    m_lblLinkState->SetSize( m_lblLinkState->GetBestSize() );
#endif
    m_lblLinkState->SetName( "m_lblLinkState" );
    item17->Add( m_lblLinkState, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item10->Add( item17, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL, 5 );

    item8->Add( item10, 0, wxALIGN_CENTER, 5 );

    item7->Add( item8, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxLEFT, 5 );

    wxStaticBox *item21 = new wxStaticBox( parent, -1, 
        wxT("Selected equipment process programs") );

    item21->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxBOLD ) );
    wxStaticBoxSizer *item20 = new wxStaticBoxSizer( item21, wxHORIZONTAL );

    wxBoxSizer *item22 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item23 = new wxBoxSizer( wxVERTICAL );

    wxString *strs24 = (wxString*) NULL;
    m_cboPP = new wxChoice( parent, ID_CHOICE_PP, 
        wxDefaultPosition, wxDefaultSize, 0, strs24, 0 );

    m_cboPP->SetName( "m_cboPP" );
    item23->Add( m_cboPP, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL, 5 );

    item22->Add( item23, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxBoxSizer *item25 = new wxBoxSizer( wxHORIZONTAL );

    m_btnGetPPList = new wxButton( parent, ID_BUTTON_GETPPLIST, 
        wxT("Get list"), wxDefaultPosition, wxSize(80,-1), 0 );

    m_btnGetPPList->SetName( "m_btnGetPPList" );
    item25->Add( m_btnGetPPList, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnDownloadPP = new wxButton( parent, ID_BUTTON_DOWNLOADPP, 
        wxT("Download"), wxDefaultPosition, wxSize(85,-1), 0 );

    m_btnDownloadPP->SetName( "m_btnDownloadPP" );
    item25->Add( m_btnDownloadPP, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnUploadPP = new wxButton( parent, ID_BUTTON_UPLOADPP, 
        wxT("Upload"), wxDefaultPosition, wxSize(80,-1), 0 );

    m_btnUploadPP->SetName( "m_btnUploadPP" );
    item25->Add( m_btnUploadPP, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnDeletePP = new wxButton( parent, ID_BUTTON_DELETEPP, 
        wxT("Delete"), wxDefaultPosition, wxSize(85,-1), 0 );

    m_btnDeletePP->SetName( "m_btnDeletePP" );
    item25->Add( m_btnDeletePP, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item22->Add( item25, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL, 5 );

    item20->Add( item22, 0, wxALIGN_CENTER, 5 );

    item7->Add( item20, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxLEFT, 5 );

    wxStaticBox *item31 = new wxStaticBox( parent, -1, 
        wxT("Additional") );

    item31->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxBOLD ) );
    wxStaticBoxSizer *item30 = new wxStaticBoxSizer( item31, wxVERTICAL );

    wxBoxSizer *item32 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item33 = new wxBoxSizer( wxHORIZONTAL );

    m_btnSendSML = new wxButton( parent, ID_BUTTON_SENDSML, 
        wxT("Send SML"), wxDefaultPosition, wxDefaultSize, 0 );

    m_btnSendSML->SetName( "m_btnSendSML" );
    item33->Add( m_btnSendSML, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );
    
    m_btnPurgeSpool = new wxButton( parent, ID_BUTTON_PURGESPOOL, 
        wxT("Purge Spool"), wxDefaultPosition, wxDefaultSize, 0 );

    m_btnPurgeSpool->SetName( "m_btnPurgeSpool" );
    item33->Add( m_btnPurgeSpool, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item32->Add( item33, 0, wxALIGN_CENTER, 5 );

    item30->Add( item32, 0, static_cast<int>(wxALIGN_CENTER_VERTICAL)|wxALL, 5 );

    item7->Add( item30, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxLEFT, 5 );

    item3->Add( item7, 0, wxALIGN_CENTER_HORIZONTAL, 5 );

    item0->Add( item3, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxBoxSizer *item35 = new wxBoxSizer( wxVERTICAL );

    wxStaticBox *item37 = new wxStaticBox( parent, -1, 
        wxT("Selected equipment control panel") );

    item37->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxBOLD ) );
    wxStaticBoxSizer *item36 = new wxStaticBoxSizer( item37, wxVERTICAL );

    wxBoxSizer *item38 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item39 = new wxBoxSizer( wxHORIZONTAL );

    m_btnStartExec = new wxButton( parent, ID_BUTTON_STARTEXEC, 
        wxT("START-EXEC"), wxDefaultPosition, wxSize(110,25), 0 );

    m_btnStartExec->SetFont( wxFont( 7, wxSWISS, wxNORMAL, wxNORMAL ) );
    m_btnStartExec->SetName( "m_btnStartExec" );
    item39->Add( m_btnStartExec, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnPPSelect = new wxButton( parent, ID_BUTTON_PPSELECT, 
        wxT("PP-SELECT"), wxDefaultPosition, wxSize(110,25), 0 );

    m_btnPPSelect->SetFont( wxFont( 7, wxSWISS, wxNORMAL, wxNORMAL ) );
    m_btnPPSelect->SetName( "m_btnPPSelect" );
    item39->Add( m_btnPPSelect, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnCloseLot = new wxButton( parent, ID_BUTTON_CLOSELOT, 
        wxT("CLOSE-LOT"), wxDefaultPosition, wxSize(110,25), 0 );

    m_btnCloseLot->SetFont( wxFont( 7, wxSWISS, wxNORMAL, wxNORMAL ) );
    m_btnCloseLot->SetName( "m_btnCloseLot" );
    item39->Add( m_btnCloseLot, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnStop = new wxButton( parent, ID_BUTTON_STOP, 
        wxT("STOP"), wxDefaultPosition, wxSize(110,25), 0 );

    m_btnStop->SetFont( wxFont( 7, wxSWISS, wxNORMAL, wxNORMAL ) );
    m_btnStop->SetName( "m_btnStop" );
    item39->Add( m_btnStop, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnPause = new wxButton( parent, ID_BUTTON_PAUSE, 
        wxT("PAUSE"), wxDefaultPosition, wxSize(110,25), 0 );

    m_btnPause->SetFont( wxFont( 7, wxSWISS, wxNORMAL, wxNORMAL ) );
    m_btnPause->SetName( "m_btnPause" );
    item39->Add( m_btnPause, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item38->Add( item39, 0, wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item45 = new wxBoxSizer( wxHORIZONTAL );

    m_btnStopExec = new wxButton( parent, ID_BUTTON_STOPEXEC, 
        wxT("STOP-EXEC"), wxDefaultPosition, wxSize(110,25), 0 );

    m_btnStopExec->SetFont( wxFont( 7, wxSWISS, wxNORMAL, wxNORMAL ) );
    m_btnStopExec->SetName( "m_btnStopExec" );
    item45->Add( m_btnStopExec, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnNewLot = new wxButton( parent, ID_BUTTON_NEWLOT, 
        wxT("NEW-LOT"), wxDefaultPosition, wxSize(110,25), 0 );

    m_btnNewLot->SetFont( wxFont( 7, wxSWISS, wxNORMAL, wxNORMAL ) );
    m_btnNewLot->SetName( "m_btnNewLot" );
    item45->Add( m_btnNewLot, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnStart = new wxButton( parent, ID_BUTTON_START, 
        wxT("START"), wxDefaultPosition, wxSize(110,25), 0 );

    m_btnStart->SetFont( wxFont( 7, wxSWISS, wxNORMAL, wxNORMAL ) );
    m_btnStart->SetName( "m_btnStart" );
    item45->Add( m_btnStart, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnAbort = new wxButton( parent, ID_BUTTON_ABORT, 
        wxT("ABORT"), wxDefaultPosition, wxSize(110,25), 0 );

    m_btnAbort->SetFont( wxFont( 7, wxSWISS, wxNORMAL, wxNORMAL ) );
    m_btnAbort->SetName( "m_btnAbort" );
    item45->Add( m_btnAbort, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnResume = new wxButton( parent, ID_BUTTON_RESUME, 
        wxT("RESUME"), wxDefaultPosition, wxSize(110,25), 0 );
    
    m_btnResume->SetFont( wxFont( 7, wxSWISS, wxNORMAL, wxNORMAL ) );
    m_btnResume->SetName( "m_btnResume" );
    item45->Add( m_btnResume, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item38->Add( item45, 0, wxALIGN_CENTER_VERTICAL, 5 );

    item36->Add( item38, 0, wxALIGN_CENTER_VERTICAL, 5 );

    item35->Add( item36, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5 );

    item0->Add( item35, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item51 = new wxBoxSizer( wxVERTICAL );

    wxStaticBox *item53 = new wxStaticBox( parent, -1, wxT("Activity log") );
    item53->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxBOLD ) );
    wxStaticBoxSizer *item52 = new wxStaticBoxSizer( item53, wxVERTICAL );

    wxBoxSizer *item54 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item55 = new wxBoxSizer( wxHORIZONTAL );

    m_btnPauseLog = new wxButton( parent, ID_BUTTON_PAUSELOG, 
        wxT("Pause Log"), wxDefaultPosition, wxSize(104,-1), 0 );

    m_btnPauseLog->SetName( "m_btnPauseLog" );
    item55->Add( m_btnPauseLog, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnClearLog = new wxButton( parent, ID_BUTTON_CLEARLOG, 
        wxT("Clear Log"), wxDefaultPosition, wxSize(104,-1), 0 );

    m_btnClearLog->SetName( "m_btnClearLog" );
    item55->Add( m_btnClearLog, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnLogFilters = new wxButton( parent, ID_BUTTON_LOGFILTERS, 
        wxT("Log Filters"), wxDefaultPosition, wxSize(104,-1), 0 );

    m_btnLogFilters->SetName( "m_btnLogFilters" );
    item55->Add( m_btnLogFilters, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    /*
    m_btnLogSaveAs = new wxButton( parent, ID_BUTTON_LOGSAVEAS, 
        wxT("Save As"), wxDefaultPosition, wxSize(104,-1), 0 );

    m_btnLogSaveAs->SetName( "m_btnLogSaveAs" );
    item55->Add( m_btnLogSaveAs, 0, wxALIGN_CENTER|wxALL, 5 );
    */

    item54->Add( item55, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item60 = new wxBoxSizer( wxVERTICAL );
   
    m_lstLog = new wxListCtrl( parent, ID_TEXT_LOG, wxDefaultPosition, wxSize(-1,170), static_cast<int>(wxLC_REPORT)|wxLC_SINGLE_SEL|wxSUNKEN_BORDER );

    //m_lstLog->SetFont( wxFont( 8, wxTELETYPE, wxNORMAL, wxNORMAL ) );
    m_lstLog->SetName( "m_txtLog;SetBackgroundColour( parent->GetBackgroundColour());" );
    m_lstLog->SetBackgroundColour( parent->GetBackgroundColour());

    wxListItem itemCol;
    itemCol.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_IMAGE | wxLIST_MASK_WIDTH;
    itemCol.m_text = _T("Date/Time");
    itemCol.m_image = -1;
    itemCol.m_width = 120;
    m_lstLog->InsertColumn(0, itemCol);
    itemCol.m_text = _T("From");
    itemCol.m_width = 100;
    m_lstLog->InsertColumn(1, itemCol);
    itemCol.m_text = _T("Type");
    itemCol.m_width = 50;
    m_lstLog->InsertColumn(2, itemCol);
    itemCol.m_text = _T("Message");
    itemCol.m_width = 280;
    m_lstLog->InsertColumn(3, itemCol);

    item60->Add( m_lstLog, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL, 5 );

    item54->Add( item60, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item52->Add( item54, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL, 5 );

    item51->Add( item52, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL, 5 );

    item0->Add( item51, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5 );

    if (set_sizer)
    {
        parent->SetAutoLayout( TRUE );
        parent->SetSizer( item0 );
        if (call_fit)
        {
            item0->Fit( parent );
            item0->SetSizeHints( parent );
        }
    }
    
    return item0;
}

