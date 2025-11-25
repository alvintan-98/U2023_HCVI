#ifndef fademoFrm_h_included
#define fademoFrm_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       fademoFrm.h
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
//  Description:    Class represents main window frame
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           27/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "NoteEstabCommWX.h"
#include "NoteSendRecvWX.h"
#include "NoteEventReportWX.h"
#include "NoteAlarmReportWX.h"
#include "NoteTerminalMsgWX.h"
#include "NoteUpdateUIWX.h"
#include "NoteS9ErrorWX.h"

#include "EquipInfo.h"
#include "WxMsg.h"

#include <string>
#include <deque>

#define ID_TEXT                 10000
#define ID_LISTBOX_EQUIP        10001
#define ID_CHOICE_PP            10002
#define ID_BUTTON_GETPPLIST     10003
#define ID_BUTTON_DOWNLOADPP    10004
#define ID_BUTTON_UPLOADPP      10005
#define ID_BUTTON_DELETEPP      10006
#define ID_BUTTON_SENDSML       10007
#define ID_BUTTON_STARTEXEC     10008
#define ID_BUTTON_PPSELECT      10009
#define ID_BUTTON_CLOSELOT      10010
#define ID_BUTTON_STOP          10011
#define ID_BUTTON_PAUSE         10012
#define ID_BUTTON_STOPEXEC      10013
#define ID_BUTTON_NEWLOT        10014
#define ID_BUTTON_START         10015
#define ID_BUTTON_ABORT         10016
#define ID_BUTTON_RESUME        10017
#define ID_BUTTON_PAUSELOG      10018
#define ID_BUTTON_CLEARLOG      10019
#define ID_BUTTON_LOGFILTERS    10020
#define ID_BUTTON_LOGSAVEAS     10021
#define ID_TEXT_LOG             10022
#define ID_TEXT_LOGERR          10023
#define ID_BUTTON_PURGESPOOL    10024

typedef std::deque<WxMsg*> QueueMsg;

/**
* Represents wxWidgets application main window
*/
class fademoFrame : public wxFrame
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
    fademoFrame(const wxString& title, const wxPoint& pos, 
        const wxSize& size);
    
    /**
    * Destructor
    */
    virtual ~fademoFrame();
    
    /**
    * Application's main window File->Quit menu handler
    *
    * @param    event reference to wxCommandEvent object, represents
    *           an event signaled by wxWidgets framework.
    */
    void OnQuit(wxCommandEvent& event);
    
    /**
    * Application's main window Help->About menu handler
    *
    * @param    event reference to wxCommandEvent object, represents
    *           an event signaled by wxWidgets framework.
    */
    void OnAbout(wxCommandEvent& event);

    /**
    * Application's main window close handler
    *
    * @param    event reference to wxCloseEvent object, represents
    *           the close event signaled by wxWidgets framework.
    */
    void OnClose(wxCloseEvent& event);

    /**
    * Application's main window OnIdle handler
    *
    * @param    event reference to wxIdleEvent object, represents
    *           the idle event signaled by wxWidgets framework.
    */
    void OnIdle(wxIdleEvent& event);
   
    /**
    * Adds a message to application's main window messages queue
    * which should be processed later when idle event is signaled
    * by wxWidgets framework.
    *
    * @param    msg reference to WxMsg object, represents a message
    *           sent to the application's main window
    */
    void addPendingMsg(WxMsg& msg);
    
    /**
    * Adds equipments description to the list box.
    */
    void initEquipmentsList();

    /**
    * Updates equipments list box.
    */
    void updateEquipmentsList();
	

	/**
    * Disables all controls of main frame window
    */
    void disableAllControls();
        
private:
    
    wxSizer* InitView(wxWindow *parent, bool call_fit = TRUE, 
        bool set_sizer = TRUE);

    void OnEquipListSelect(wxCommandEvent& event);

    void processPendingMessages();
    
    void OnButtonGetPPList(wxCommandEvent& event);
    void OnButtonDownloadPP(wxCommandEvent& event);
    void OnButtonUploadPP(wxCommandEvent& event);
    void OnButtonDeletePP(wxCommandEvent& event);

    void OnButtonSendSML(wxCommandEvent& event);
    void OnButtonPurgeSpool(wxCommandEvent& event);

    void OnButtonSTARTEXEC(wxCommandEvent& event);
    void OnButtonSTOPEXEC(wxCommandEvent& event);
    void OnButtonPPSELECT(wxCommandEvent& event);
    void OnButtonNEWLOT(wxCommandEvent& event);
    void OnButtonCLOSELOT(wxCommandEvent& event);
    void OnButtonSTART(wxCommandEvent& event);
    void OnButtonSTOP(wxCommandEvent& event);
    void OnButtonABORT(wxCommandEvent& event);
    void OnButtonPAUSE(wxCommandEvent& event);
    void OnButtonRESUME(wxCommandEvent& event);

    void OnButtonPauseLog(wxCommandEvent& event);
    void OnButtonClearLog(wxCommandEvent& event);
    void OnButtonLogFilters(wxCommandEvent& event);
    //void OnButtonSaveAs(wxCommandEvent& event);

    void OnUpdateLog(WxMsg& msg);
    void OnConnect(WxMsg& msg);
    void OnSendRecv(WxMsg& msg);
    void OnEventReport(WxMsg& msg);
    void OnAlarmReport(WxMsg& msg);
    void OnTerminalMsg(WxMsg& msg);
    
    void OnS9Error(WxMsg& msg);
    void OnUpdateUI(WxMsg& msg);

    HostCntl*  getCurrentHostCntl();
    HostCntl*  getHostCntlAt(int iID);
    EquipInfo* getCurrentInfo();
    EquipInfo* getInfoAt(int iID);

    DECLARE_CLASS(fademoFrame)
    // any class wishing to process wxWidgets 
    // events must use this macro
    
    DECLARE_EVENT_TABLE()

    wxListBox*      m_lstEquipments;

    wxStaticText*   m_lblProcessState;
    wxStaticText*   m_lblControlState;
    wxStaticText*   m_lblLinkState;
    
    wxChoice*       m_cboPP;
    wxButton*       m_btnGetPPList;
    wxButton*       m_btnDownloadPP;
    wxButton*       m_btnUploadPP;
    wxButton*       m_btnDeletePP;

    wxButton*       m_btnSendSML;
    wxButton*       m_btnPurgeSpool;
    
    wxButton*       m_btnStartExec;
    wxButton*       m_btnPPSelect;
    wxButton*       m_btnCloseLot;
    wxButton*       m_btnStop;
    wxButton*       m_btnPause;
    wxButton*       m_btnStopExec;
    wxButton*       m_btnNewLot;
    wxButton*       m_btnStart;
    wxButton*       m_btnAbort;
    wxButton*       m_btnResume;

    wxButton*       m_btnPauseLog;
    wxButton*       m_btnClearLog;
    wxButton*       m_btnLogFilters;
    wxButton*       m_btnLogSaveAs;

    wxListCtrl*     m_lstLog;

    Mutex           m_mutPendLock;
    QueueMsg        m_quePend;
    Mutex           m_logUpdate;
};

#endif // fademoFrame_H
