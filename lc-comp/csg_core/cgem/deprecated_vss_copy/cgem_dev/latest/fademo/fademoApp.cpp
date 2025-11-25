//-----------------------------------------------------------------------------
//
//  Workfile:       fademoApp.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           6/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    wxWidgets application class
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           6/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "stdwx.h"
#include "fademoApp.h"
#include <wx/progdlg.h>

IMPLEMENT_APP(fademoApp)

fademoApp::fademoApp()
{
    m_pHostApp = NULL;
    m_pLog = NULL;
    m_frame = NULL;
}

fademoApp::~fademoApp()
{

}

int fademoApp::OnExit()
{
    m_frame = NULL;
    if (m_pHostApp)
    {
        delete m_pHostApp;
    }

    if (m_pLog)
    {
        delete m_pLog;
    }

    if(m_frame)
    {
        delete m_frame;
    }

    return 0;
}

bool fademoApp::OnInit()
{
    bool bRet = false;

	wxString sCurrentDir = wxGetCwd();
    
    m_pHostApp = new HostApp;
    if (m_pHostApp)
    {
        try
        {
            m_pLog = new WxCustomLogger;
        }
        catch(char* pErr)
        {
            wxLogError(pErr);
        }

        if (m_pLog)
        {
            m_pHostApp->setLogger(m_pLog);
            m_sConfigFile = "hcfg/hostcfg.xml";
            
            bRet = true;
        }
        else
        {
            wxLogError("Unable to create logger");
        }
    }
    else
    {
        wxLogError("Unable to create host application object");
    }

    if (bRet)
    {
        m_frame = new fademoFrame(_("FADemo"), 
            wxPoint(-1, -1), wxSize(400, 350));
        m_frame->Show(TRUE);
        SetTopWindow(m_frame);
                
        try
        {
            m_pHostApp->init(sCurrentDir, m_sConfigFile);
            m_frame->initEquipmentsList();
        }
        catch(HostCfg::ParseError)
        {
            m_pLog->add(PrgError, NULL, "Parsing of '%s' failed", 
                m_sConfigFile.c_str());
			bRet = false;
        }
        catch(HostCfg::WrongDocument)
        {
            m_pLog->add(PrgError, NULL, "'%s' wrong type", 
                m_sConfigFile.c_str());
			bRet = false;
        }
        catch(HostCfg::EmptyDocument)
        {
            m_pLog->add(PrgError, NULL, "'%s' is empty", 
                m_sConfigFile.c_str());
			bRet = false;
        }
        catch(...)
        {
            m_pLog->add(PrgError, NULL, "Unknown error while loading %s ", 
                m_sConfigFile.c_str());
			bRet = false;
        }

        if (bRet)
        {
            m_pHostApp->setNoteEstabComm(&m_EstabComm);
            //m_pHostApp->setNoteSendRecv(&m_SendRecv);
            m_pHostApp->setNoteEventReport(&m_EventReport);
            m_pHostApp->setNoteAlarmReport(&m_AlarmReport);
            m_pHostApp->setNoteTerminalMsg(&m_TerminalMsg);
            m_pHostApp->setNoteS9Error(&m_S9Error);
            m_pHostApp->setNoteUpdateUI(&m_UpdateUI);


            //Connection to equipment can take a long time(mostly
            //when the equipment is switched off, or TCP/IP address is not valid)
            wxBusyCursor wait;
                       
            wxProgressDialog* pProgDlg = 
                new wxProgressDialog("FADemo - connecting equipment(s)", 
                "Please wait, this operation can take a few minutes...", 
                0, m_frame);
            
            try
            {
                m_pHostApp->run();
                m_frame->updateEquipmentsList();
                
            }
            catch (SyncError::SyncError)
            {
                HostCntl* pHostCntl = m_pHostApp->getFailedHostCntl();

                m_pLog->add(PrgError, NULL, "%s thread manager creation error",
                    pHostCntl->getDescription());
            }
            catch (CHSMSDevice::CPortListeningException)
            {
                HostCntl* pHostCntl = m_pHostApp->getFailedHostCntl();

                m_pLog->add(PrgError, NULL, 
                    "HSMS driver %s unable to listen on TCP/IP port %u", 
                    pHostCntl->getDescription(), pHostCntl->getHSMSParam().Port);
            }
            catch (CHSMSDevice::CDataInitMemoryAllocException)
            {
                HostCntl* pHostCntl = m_pHostApp->getFailedHostCntl();

                m_pLog->add(PrgError, NULL, "HSMS driver %s memory allocation error", 
                    pHostCntl->getDescription(), pHostCntl->getHSMSParam().Port);
            }
            catch (...)
            {
                HostCntl* pHostCntl = m_pHostApp->getFailedHostCntl();

                m_pLog->add(PrgError, NULL, "HSMS driver %s unknown error", 
                    pHostCntl->getDescription(), pHostCntl->getHSMSParam().Port);
            }

            delete pProgDlg;
        }
		else
		{
			bRet = true;
			m_frame->disableAllControls();	
		}
    }
    
    // wxApp::OnRun() will be called which will enter the main message
    // loop and the application will run. If we returned FALSE here, the
    // application would exit immediately.
    return bRet;
}


