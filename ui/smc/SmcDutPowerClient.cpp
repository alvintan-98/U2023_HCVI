// *************************************************************************
//  (c) Copyright 2017 Xcerra Corporation, unpublished work.
//  This computer program includes Confidential, Proprietary Information
//  and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
//  reproduction is prohibited unless authorized in writing by an officer
//  of Ltx-Credence.  All Rights Reserved.
//
//  Module:  SmdDutPowerClient.cpp
//
//  Purpose: Implementation of a CAP interface to querry an X-series tester
//           regarding the state of DUT power.
//
// *************************************************************************

#include "SmcDutPowerClient.h"
#include "SmcMainFrame.h"

using namespace LTXC;
using namespace Cosmos;

using namespace std;

// Constructor implementation
SmcDutPowerClient::SmcDutPowerClient() : 
	dutPowerArea(Cosmos::CapArea::rootArea("utlrt.DCV.DUTPWR"))
{
//cerr<<" Cap created: area = "<< dutPowerArea->getAreaName().c_str()<<endl;
//cerr<<" Help out:"<< dutPowerArea->help("*")<<endl;
}

// Destructor implementation
SmcDutPowerClient::~SmcDutPowerClient()
{
}

SmcDutPowerClient& SmcDutPowerClient::getInstance()
{
    static SmcDutPowerClient pInstance;
    return pInstance;
}

bool SmcDutPowerClient::dutPowerOn()
{
#ifdef DEBUG_SMC_DUTPWRCLNT
    printf("SmcDutPowerClient::dutPowerOn\n");
#endif

    bool tmpBool;
    dutPowerArea->getB("DutPowerState", tmpBool);
    return(tmpBool);
}



//---------------------------------------------------------------
//       SmcCheckDutPowerDlg implementation
//---------------------------------------------------------------

BEGIN_EVENT_TABLE(SmcCheckDutPowerDlg, wxDialog)
//   EVT_BUTTON( SMC::ID_DUT_PWR_DLG_BTN_RETRY,    SmcCheckDutPowerDlg::OnBtnRetry)
//   EVT_BUTTON( SMC::ID_DUT_PWR_DLG_BTN_ABORT,    SmcCheckDutPowerDlg::OnBtnAbort)
//   EVT_BUTTON( SMC::ID_DUT_PWR_DLG_BTN_CONTINUE, SmcCheckDutPowerDlg::OnBtnContinue)
   EVT_BUTTON( wxID_RETRY,    SmcCheckDutPowerDlg::OnBtnRetry)
   EVT_BUTTON( wxID_ABORT,    SmcCheckDutPowerDlg::OnBtnAbort)
   EVT_BUTTON( wxID_IGNORE,   SmcCheckDutPowerDlg::OnBtnContinue)
END_EVENT_TABLE()

SmcCheckDutPowerDlg::SmcCheckDutPowerDlg(wxWindow * parent)
    : wxDialog(parent, SMC::ID_DUT_PWR_DLG, "Check DUT power", wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE | wxSTAY_ON_TOP)
{
	CreateGUI();
}

SmcCheckDutPowerDlg::~SmcCheckDutPowerDlg()
{
}

void SmcCheckDutPowerDlg::OnBtnRetry(wxCommandEvent & event)
{
    EndModal(wxID_RETRY);
}

void SmcCheckDutPowerDlg::OnBtnAbort(wxCommandEvent & event)
{
    EndModal(wxID_ABORT);
}

void SmcCheckDutPowerDlg::OnBtnContinue(wxCommandEvent & event)
{
    EndModal(wxID_IGNORE);
}


void SmcCheckDutPowerDlg::CreateGUI()
{
    wxBoxSizer* bszMain = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bszTextArea = new wxBoxSizer( wxHORIZONTAL );
    wxStaticText* txtMessage = new wxStaticText( this, -1, "DUT power is currently OFF. Please turn it ON", wxDefaultPosition, wxDefaultSize, 0 );
	bszTextArea->Add( txtMessage, 0, +wxALIGN_CENTER|wxALL, 5 );

	bszMain->Add( bszTextArea, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxBoxSizer *bszButtons = new wxBoxSizer( wxHORIZONTAL );

    wxButton* btnRetry = new wxButton( this, wxID_RETRY, wxT("Retry"), wxDefaultPosition, wxDefaultSize, 0 );
    bszButtons->Add( btnRetry, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxButton* btnAbort = new wxButton( this, wxID_ABORT, wxT("Abort session"), wxDefaultPosition, wxDefaultSize, 0 );
    bszButtons->Add( btnAbort, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxButton* btnContinue = new wxButton( this, wxID_IGNORE, wxT("Ignore and continue"), wxDefaultPosition, wxDefaultSize, 0 );
    bszButtons->Add( btnContinue, 0, +wxALIGN_CENTER|wxALL, 5 );

    bszMain->Add( bszButtons, 0, +wxALIGN_CENTER|wxBOTTOM, 5 );

    SetSizer(bszMain);

    bszMain->SetSizeHints(this);
    bszMain->Fit(this);

	btnRetry->SetDefault();
	btnRetry->SetFocus();
}

//========================================================================================

