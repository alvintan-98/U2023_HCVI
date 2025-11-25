#ifndef fademoApp_h_included
#define fademoApp_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       fademoApp.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           5/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    wxWidgets application class
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           5/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>
#include <vector>

#include "HostApp.h"
#include "WxCustomLogger.h"
#include "fademoFrm.h"

/**
* Represents wxWidgets application
*/
class fademoApp : public wxApp
{
public:
    
    /**
    * Constructor
    */
    fademoApp();
    
    /**
    * Destructor
    */
    virtual ~fademoApp();
    
    /**
    * Initializes application. This function is called by wxWidgets framework.
    *
    * @return   true initialization passes successfully(continue 
    *           processing), false otherwise(exit application).
    */
    virtual bool OnInit();
    
    /**
    * Called after destroying all application windows and controls.
    *
    * @return   Always 0, called by wxWidgets framework and allows to clean up
    *           internal structures before application exit.
    */
    virtual int OnExit();
    
    /**
    * Gets the pointer to WxCustomLogger class object, which represents
    * application logger. Any object wishing to add some message to the 
    * application log should use this member function.
    *
    * @return   Pointer to WxCustomLogger class object.
    */
    WxCustomLogger* getLogger()
    {
		return (WxCustomLogger*)m_pHostApp->getLogger();
	}
    
    /**
    * Gets pointer to HostApp class object. 
    *
    * @return   Pointer to HostApp class object.
    */
    HostApp* getHostApp()
    {
		return m_pHostApp;
	}
    
    /**
    * Gets application's configuration file full path. 
    *
    * @return   Zero terminated string represents application 
    *           configuration file full path. 
    */
    const char* getConfigFile()
    {
		return m_sConfigFile.c_str();
	}

    /**
    * Gets pointer to application's main window object
    *
    * @return   Pointer to fademoFrame class object
    */
    fademoFrame* getMainWnd()
    {
		return m_frame;
	}

private:
    HostApp* m_pHostApp;
    WxCustomLogger* m_pLog;
    wxString m_sConfigFile;
    fademoFrame* m_frame;
    
    NoteEstabCommWX m_EstabComm;
    NoteSendRecvWX m_SendRecv;
    NoteEventReportWX m_EventReport;
    NoteAlarmReportWX m_AlarmReport;
    NoteTerminalMsgWX m_TerminalMsg;
    NoteS9ErrorWX m_S9Error;
    NoteUpdateUIWX m_UpdateUI;
};

DECLARE_APP(fademoApp)

#endif // #ifndef fademoApp_h_included


