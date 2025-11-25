/////////////////////////////////////////////////////////////////////////////
// Name:        cgemGUIApp.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     
// RCS-ID:      
// Copyright:   (C)2005 
// Licence:     wxWindows
// Generated with wxWinWizard by KoanSoftware.com
/////////////////////////////////////////////////////////////////////////////

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------
#include "wxprec.h"



#include "cgemGUIApp.h"
#include "cgemGUIFrm.h"
#include "resource.h"
#include "CGEMErr.h"

using namespace cgem;

// Create a new application object: this macro will allow wxWindows to create
// the application object during program execution (it's better than using a
// static object for many reasons) and also declares the accessor function
// wxGetApp() which will return the reference of the right type (i.e. cgemGUIApp and
// not wxApp)
IMPLEMENT_APP(cgemGUIApp)

// ============================================================================
// implementation
// ============================================================================

// ----------------------------------------------------------------------------
// the application class
// ----------------------------------------------------------------------------

cgemGUIApp::cgemGUIApp()
{
}

cgemGUIApp::~cgemGUIApp()
{
}

// 'Main program' equivalent: the program execution "starts" here
bool cgemGUIApp::OnInit()
{
    if (this->argc == 2)
    {
        if(!wxSetEnv(g_szCGEM_GUI_PATH, argv[1]))
        {
            wxString sMsg = wxString::Format("Unable to set the '%s'"
                " environment variable value!", g_szCGEM_GUI_PATH);
                wxMessageBox (sMsg, g_szAPPNAME, wxICON_ERROR);
            return false;
        }
    }
    
    // create the main application window
    cgemGUIFrm *pFrame = new cgemGUIFrm(_(g_szAPPNAME),
                                wxPoint(-1, -1), wxSize(-1, -1), 
                                wxDEFAULT_FRAME_STYLE & ~(wxRESIZE_BORDER |wxMAXIMIZE_BOX));
								//wxDEFAULT_FRAME_STYLE);
    // and show it (the frames, unlike simple controls, are not shown when
    // created initially)
    // pFrame->Maximize(true) ;
    pFrame->Show(true);
    SetTopWindow(pFrame);
    
    

    

    // success: wxApp::OnRun() will be called which will enter the main message
    // loop and the application will run. If we returned FALSE here, the
    // application would exit immediately.
    return true;
}

