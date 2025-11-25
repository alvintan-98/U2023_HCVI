#ifndef SMLSendRecvDlg_h_included
#define SMLSendRecvDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SMLSendRecvDlg.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "stdwx.h"
#include "fademoApp.h"

#include "SMLCfg.h"


#define ID_LISTBOX_EQUIP_SML    10000
#define ID_CHOICE_MSGHEADER     10001
#define ID_TEXTCTRL_MSGCONTENT  10003
#define ID_BUTTON_SEND          10004
#define ID_BUTTON_CLEAR         10005
#define ID_TEXTCTRL_SENDRECV    10006
#define ID_EVT_SEND				10007

/**
* Class represents SML messages send and receive dialog
*/
class SMLSendRecvDlg : public wxDialog
{
public:
    
    /**
    * Constructor
    *
    * @param    title reference to const wxString object contains
    *           application's main window title string.
    *
    * @param    pos reference to const wxPoint object, contains
    *           application's main window left top coordinate.
    *
    * @param    size reference to const wxSize object, contains
    *           application's main window height and width.
    */
	SMLSendRecvDlg(const wxString& title, const wxPoint& pos, 
        const wxSize& size, wxWindow* parent = NULL);

    /**
    * Destructor
    */
	virtual ~SMLSendRecvDlg();

private:

    struct prmSML
    {
        SMLSendRecvDlg* pDlg;
        HostCntl* pHostCntl;
        std::string sSMLMsg;
    };

    void initEquipmentsList();
    HostCntl* getCurrentHostCntl();
    HostCntl*  getHostCntlAt(int iID);

    static int secsSendSML(void* pvParam, Event* pEvent = NULL);

    wxSizer* InitView(wxWindow *parent, bool call_fit = TRUE, 
        bool set_sizer = TRUE);

    void OnButtonSend(wxCommandEvent& event);
    void OnButtonClearLog(wxCommandEvent& event);
    void OnMsgSelect(wxCommandEvent& event);
    void OnUpdateSendRecv(wxCommandEvent& event);

    DECLARE_CLASS(SMLSendRecvDlg)
    // any class wishing to process wxWidgets 
    // events must use this macro
    
    DECLARE_EVENT_TABLE()

    wxListBox* m_lstEquipments;
    wxChoice* m_cboMsgHeader;
    wxTextCtrl* m_txtMsgContent;
    wxButton* m_btnSend;
    wxButton* m_btnClearLog;
    wxTextCtrl* m_txtSendRecv;

    Mutex m_mutSendRecvLock;

    Semaphore m_semClose;

    SMLCfg m_cfg;
};

#endif // #ifndef SMLSendRecvDlg_h_included
