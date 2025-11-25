//-----------------------------------------------------------------------------
//
//  Workfile:       SMLSendRecvDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           30/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    SML messages send and receive dialog
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           30/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "stdwx.h"
#include "SMLSendRecvDlg.h"

DECLARE_EVENT_TYPE(EVT_UPDATE_SENDRECV, -1)

DEFINE_EVENT_TYPE(EVT_UPDATE_SENDRECV)


// the event tables connect the wxWidgets events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
IMPLEMENT_CLASS(SMLSendRecvDlg, wxDialog)
BEGIN_EVENT_TABLE(SMLSendRecvDlg, wxDialog)
    
    //EVT_CLOSE(SMLSendRecvDlg::OnClose)
    EVT_BUTTON(ID_BUTTON_SEND, SMLSendRecvDlg::OnButtonSend)
    EVT_BUTTON(ID_BUTTON_CLEAR, SMLSendRecvDlg::OnButtonClearLog)
    EVT_CHOICE(ID_CHOICE_MSGHEADER, SMLSendRecvDlg::OnMsgSelect)

    EVT_COMMAND(ID_EVT_SEND, EVT_UPDATE_SENDRECV, SMLSendRecvDlg::OnUpdateSendRecv)
END_EVENT_TABLE()


SMLSendRecvDlg::SMLSendRecvDlg(const wxString& title, const wxPoint& pos, 
    const wxSize& size, wxWindow* parent) : wxDialog(parent, -1, title, pos, size, 
    wxDEFAULT_FRAME_STYLE & (wxCAPTION | wxSYSTEM_MENU))
{
    wxPanel* panel = new wxPanel(this);
    
    wxSizer* pSizer = InitView(panel);
    pSizer->SetSizeHints(this);

    initEquipmentsList();


    const char* pszFileName = "hcfg/smlmsg.xml";
	std::string sSMLFile = wxGetApp().getHostApp()->getRuntimePath() + "/" + pszFileName;	
    try
    {
        m_cfg.LoadXML(sSMLFile.c_str());
    }
    catch(SMLCfg::ParseError)
    {
        wxGetApp().getLogger()->add(PrgError, NULL, 
            "Parsing of '%s' failed", sSMLFile.c_str());
    }
    catch(SMLCfg::WrongDocument)
    {
        wxGetApp().getLogger()->add(PrgError, NULL, 
            "'%s' wrong type", sSMLFile.c_str());
    }
    catch(SMLCfg::EmptyDocument)
    {
        wxGetApp().getLogger()->add(PrgError, NULL, 
            "'%s' is empty", sSMLFile.c_str());
    }
    catch(...)
    {
        wxGetApp().getLogger()->add(PrgError, NULL, 
            "Unknown error while loading %s ", sSMLFile.c_str());
    }

    m_cboMsgHeader->Clear();
    uint32 i = 0;
    for (i = 0; i < m_cfg.GetItemsCount(); i++)
    {
        m_cboMsgHeader->Append(m_cfg.GetCfgAt(i)->getSMLHeader());
    }
    if(i)
    {
        m_cboMsgHeader->SetSelection(0);
        m_txtMsgContent->SetValue(m_cfg.GetCfgAt(0)->getSMLContent());
    }
}

SMLSendRecvDlg::~SMLSendRecvDlg()
{
    
}

void SMLSendRecvDlg::OnMsgSelect(wxCommandEvent& event)
{
    int iID = m_cboMsgHeader->GetSelection();  
    m_txtMsgContent->SetValue(m_cfg.GetCfgAt(iID)->getSMLContent());
    m_txtMsgContent->ScrollLines(m_txtMsgContent->GetNumberOfLines());
}

void SMLSendRecvDlg::OnButtonSend(wxCommandEvent& event)
{
    HostCntl* pHostCntl = getCurrentHostCntl();
    
    if(m_txtMsgContent->GetValue().size())
    {
        //Warning, this will be deleted in called thread function
        SMLSendRecvDlg::prmSML* pPrm = new SMLSendRecvDlg::prmSML;
        pPrm->pHostCntl = pHostCntl;
        pPrm->sSMLMsg = m_txtMsgContent->GetValue().Trim();
        pPrm->pDlg = this;

        secsSendSML(pPrm);
        //pHostCntl->runSendAsync(secsSendSML, pPrm);
    }
    else
    {
        wxMessageBox("Nothing to send!");
    }
}

void SMLSendRecvDlg::OnButtonClearLog(wxCommandEvent& event)
{
    m_txtSendRecv->Clear();    
}

void SMLSendRecvDlg::OnUpdateSendRecv(wxCommandEvent& event)
{
    wxString sMsg = event.GetString();
    m_mutSendRecvLock.lock();
    m_txtSendRecv->AppendText(sMsg.c_str());
    m_txtSendRecv->AppendText("\n");
#ifdef __WXMSW__
	m_txtSendRecv->ScrollLines(m_txtSendRecv->GetNumberOfLines());
#endif
    m_mutSendRecvLock.unlock();
}

void SMLSendRecvDlg::initEquipmentsList()
{
    HostApp* pHostApp = wxGetApp().getHostApp();
    for (int i = 0; i < (int)pHostApp->getHostCntlCount(); i++)
    {
        HostCntl* pHostCntl = pHostApp->getHostCntl(i);
        const char* pszDesc = pHostCntl->getDescription();
        
        m_lstEquipments->Insert(pszDesc, i);
    }

    if(m_lstEquipments->GetCount())
    {
        m_lstEquipments->Select(0);
    }   
}

HostCntl*  SMLSendRecvDlg::getCurrentHostCntl()
{
    int iID = m_lstEquipments->GetSelection();
    return getHostCntlAt(iID);
}

HostCntl*  SMLSendRecvDlg::getHostCntlAt(int iID)
{
    HostCntl* pHostCntl = NULL;
    
    if (iID >= 0)
    {
        HostApp* pHostApp = wxGetApp().getHostApp();
        pHostCntl = pHostApp->getHostCntl(iID);
    }
    
    return pHostCntl;
}

int SMLSendRecvDlg::secsSendSML(void* pvParam, Event* pEvent)
{
    SMLSendRecvDlg::prmSML* pPrm = (SMLSendRecvDlg::prmSML*)pvParam;
    assert(pPrm != NULL);

    HostCntl* pHostCntl = pPrm->pHostCntl;
    const char* pszSMLMsg = pPrm->sSMLMsg.c_str();
    SMLSendRecvDlg* pDlg = pPrm->pDlg;

    wxCommandEvent evt(EVT_UPDATE_SENDRECV);
    evt.SetString(pszSMLMsg);
	pDlg->OnUpdateSendRecv(evt);
    //wxPostEvent(pDlg, evt);
	//bool bRet = pDlg->GetEventHandler()->ProcessEvent(evt);


    std::string sRecvMsg;
    
    smError err = pHostCntl->sendSMLMsg(pszSMLMsg, sRecvMsg);
    
    if (err == SendOk)
    {
        evt.SetString(sRecvMsg.c_str());
    }
    else
    {
        evt.SetString(HostDrvMgr::getSendErrorDesc(err));
    }

    try
    {
        //NEED2REVIEW
        //it is possible that the dialog will not exist at the time
        //when we want to post event to it because secsSendSML function
        //is called in separate thread
        //wxPostEvent(pDlg, evt);
		pDlg->OnUpdateSendRecv(evt);
    }
    catch (...) 
    {
        ;
    }

    delete pPrm;

    return 0;
}

wxSizer* SMLSendRecvDlg::InitView( wxWindow *parent, bool call_fit, bool set_sizer )
{
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxHORIZONTAL );

    wxStaticBox *item3 = new wxStaticBox( parent, -1, wxT("Equipment list ( IP : PORT )") );
    item3->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxBOLD ) );
    wxStaticBoxSizer *item2 = new wxStaticBoxSizer( item3, wxHORIZONTAL );

    wxString *strs4 = (wxString*) NULL;
    m_lstEquipments = new wxListBox( parent, ID_LISTBOX_EQUIP_SML, wxDefaultPosition, wxSize(150,100), 0, strs4, wxLB_SINGLE );
    m_lstEquipments->SetName( "m_lstEquipments" );
    item2->Add( m_lstEquipments, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );

    item1->Add( item2, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );

    wxBoxSizer *item5 = new wxBoxSizer( wxVERTICAL );

    wxStaticBox *item7 = new wxStaticBox( parent, -1, wxT("SML messages") );
    item7->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxBOLD ) );
    wxStaticBoxSizer *item6 = new wxStaticBoxSizer( item7, wxVERTICAL );

    wxString *strs8 = (wxString*) NULL;
    m_cboMsgHeader = new wxChoice( parent, ID_CHOICE_MSGHEADER, wxDefaultPosition, wxSize(450,-1), 0, strs8, 0 );
    m_cboMsgHeader->SetName( "m_cboMsgHeader" );
    item6->Add( m_cboMsgHeader, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxStaticText *item9 = new wxStaticText( parent, ID_TEXT, wxT("Message content"), wxDefaultPosition, wxDefaultSize, 0 );
    item9->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxBOLD ) );
#if defined(__WXMSW__) && !(wxCHECK_VERSION(2,3,0))
    item9->SetSize( item9->GetBestSize() );
#endif
    item6->Add( item9, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    m_txtMsgContent = new wxTextCtrl( parent, ID_TEXTCTRL_MSGCONTENT, wxT(""), wxDefaultPosition, wxSize(80,100), wxTE_MULTILINE|wxTE_RICH2|wxVSCROLL|wxHSCROLL );
    m_txtMsgContent->SetFont( wxFont( 8, wxTELETYPE, wxNORMAL, wxNORMAL ) );
    m_txtMsgContent->SetName( "m_txtMsgContent" );
    item6->Add( m_txtMsgContent, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5 );

    wxStaticBox *item12 = new wxStaticBox( parent, -1, wxT("Commands") );
    item12->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxBOLD ) );
    wxStaticBoxSizer *item11 = new wxStaticBoxSizer( item12, wxHORIZONTAL );

    m_btnSend = new wxButton( parent, ID_BUTTON_SEND, wxT("Send"), wxDefaultPosition, wxDefaultSize, 0 );
    // m_btnSend->SetDefault();
    m_btnSend->SetName( "m_btnSend" );
    item11->Add( m_btnSend, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnClearLog = new wxButton( parent, ID_BUTTON_CLEAR, wxT("Clear log"), wxDefaultPosition, wxDefaultSize, 0 );
    m_btnClearLog->SetName( "m_btnClearLog" );
    item11->Add( m_btnClearLog, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item6->Add( item11, 0, static_cast<int>(wxALIGN_CENTER_VERTICAL)|wxLEFT|wxBOTTOM, 5 );

    item5->Add( item6, 0, static_cast<int>(wxALIGN_CENTER_VERTICAL)|wxALL, 0 );

    item1->Add( item5, 0, static_cast<int>(wxALIGN_CENTER_HORIZONTAL)|wxALL, 5 );

    item0->Add( item1, 0, static_cast<int>(wxALIGN_CENTER)|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxStaticBox *item16 = new wxStaticBox( parent, -1, wxT("Send and Receive") );
    item16->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxBOLD ) );
    wxStaticBoxSizer *item15 = new wxStaticBoxSizer( item16, wxVERTICAL );

    m_txtSendRecv = new wxTextCtrl( parent, ID_TEXTCTRL_SENDRECV, wxT(""), wxDefaultPosition, wxSize(80,200), wxTE_MULTILINE|wxTE_RICH2|wxTE_READONLY|wxVSCROLL|wxHSCROLL );
    m_txtSendRecv->SetFont( wxFont( 8, wxTELETYPE, wxNORMAL, wxNORMAL ) );
    m_txtSendRecv->SetName( "m_txtSendRecv;m_txtSendRecv->SetBackgroundColour( parent->GetBackgroundColour());" );
    m_txtSendRecv->SetBackgroundColour( parent->GetBackgroundColour());
    item15->Add( m_txtSendRecv, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item0->Add( item15, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 10 );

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

