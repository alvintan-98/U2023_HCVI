// *************************************************************************
//  (c) Copyright 2017 Xcerra Corporation, unpublished work.
//  This computer program includes Confidential, Proprietary Information
//  and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
//  reproduction is prohibited unless authorized in writing by an officer
//  of Ltx-Credence.  All Rights Reserved.
//
//  Module:  SmdDutPowerClient.h
//
//  Purpose: Definition of a CAP interface to querry an X-series tester
//           regarding the state of DUT power.
//
//  01.23.2017   Added here SmcCheckDutPowerDlg, since they are always going
//               to be used together. /aararaty/
//
// *************************************************************************

#pragma once

#include "cap/area/CapCommunicator.h"

class SmcDutPowerClient 
{
 public:
    static SmcDutPowerClient& getInstance();

    bool dutPowerOn();


 private:
    LTXC::Cosmos::CapArea::Pointer dutPowerArea;

    // Constructor
    SmcDutPowerClient();

    // Destructor
    virtual ~SmcDutPowerClient();

    // Copy constructor
    SmcDutPowerClient(const SmcDutPowerClient& src);

    // Assignment operator
    SmcDutPowerClient& operator=(const SmcDutPowerClient& src);
};



//---------------------------------------------------------------
//       SmcCheckDutPowerDlg
//---------------------------------------------------------------
#include <wx/dialog.h>

class SmcCheckDutPowerDlg    : public wxDialog 
{
public:
	SmcCheckDutPowerDlg(wxWindow * pParent);

	virtual ~SmcCheckDutPowerDlg();


    enum ANSWER
    {
        RETRY = wxID_RETRY,
        ABORT = wxID_ABORT,
        CONTINUE_NO_CHECK = wxID_IGNORE
    };

//event handlers
	void OnBtnRetry(wxCommandEvent & event);
	void OnBtnAbort(wxCommandEvent & event);
    void OnBtnContinue(wxCommandEvent & event);

private:
	void CreateGUI();

private:
	DECLARE_EVENT_TABLE()
};

