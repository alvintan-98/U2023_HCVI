#include "DebugSettings.h"
#include "DebugSettings_wdr.h"
#include <wx/spinbutt.h>
#include <wx/listctrl.h>
#include <wx/image.h>
#include <wx/statline.h>
#include <wx/treectrl.h>
#include <wx/wx.h>
#include <wx/grid.h>
#include <wx/spinctrl.h>
#include <wx/notebook.h>
#include <wx/splitter.h>
#include "SpinCtrl.h"

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCDebugSettings, wxDialog)
  EVT_BUTTON( ID_BUTTON_OK, CSCDebugSettings::OnOK)
  EVT_BUTTON( ID_BUTTON_CANCEL, CSCDebugSettings::OnCancel)
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCDebugSettings::CSCDebugSettings(wxWindow * pParent, int iRep, bool bDPin, bool bDpin96BurstRW, bool bCheckRunFromCursor, bool bStopOnFail, bool bDpin96RawAddrValid, bool bCheckBreakpoints, const wxString sTitle):

wxDialog(pParent, -1, sTitle),
m_iRep(iRep),
m_bDPin128(bDPin),
m_bDpin96BurstRW(bDpin96BurstRW),
m_bCheckRunFromCursor(bCheckRunFromCursor),
m_bStopOnFail(bStopOnFail),
m_bDpin96RawAddrValid(bDpin96RawAddrValid),
m_bCheckBreakpoints(bCheckBreakpoints)
{
    m_iRep = iRep;

    SetDialogItems(this, 1, 1);

    SetInitialSettings();

    SetTitle(sTitle);
}

CSCDebugSettings::~CSCDebugSettings()
{

}

void
CSCDebugSettings::SetInitialSettings()
{
    m_pSpinRep = (CSCSpinCtrl *) FindWindow(ID_SPINCTRL_REP);

    m_pCheckDPin = (wxCheckBox *) FindWindow(ID_CHECKBOX_DPIN128);
    m_pCheckDpin96Brw = (wxCheckBox *) FindWindow(ID_CHECKBOX_BURST_RW);
    m_pCheckRunFromCursor =
        (wxCheckBox *) FindWindow(ID_CHECKBOX_FROM_CURSOR);
    m_pCheckStopOnFail = (wxCheckBox *) FindWindow(ID_CHECKBOX_STOP_ON_FAIL);
    m_pCheckDpin96RawAddrValid =
        (wxCheckBox *) FindWindow(ID_CHECKBOX_DPIN96_RAW_ADDR_VALID);
    m_pCheckBreakpoints = (wxCheckBox *) FindWindow(ID_CHECKBOX_BREAKPOINTS);


    m_pSpinRep->SetValue(m_iRep);

    m_pCheckDPin->SetValue(m_bDPin128);
    m_pCheckDpin96Brw->SetValue(m_bDpin96BurstRW);
    m_pCheckRunFromCursor->SetValue(m_bCheckRunFromCursor);
    m_pCheckStopOnFail->SetValue(m_bStopOnFail);
    m_pCheckDpin96RawAddrValid->SetValue(m_bDpin96RawAddrValid);
    m_pCheckBreakpoints->SetValue(m_bCheckBreakpoints);
}

void
CSCDebugSettings::OnOK(wxCommandEvent & event)
{
    int iRep = m_pSpinRep->GetValue();

    if (iRep < m_pSpinRep->GetMin() || iRep > m_pSpinRep->GetMax()) {
        //wxMessageBox("Please enter valid numbers", "Dialog Settings");
        return;
    } else {
        m_iRep = iRep;
        m_bDPin128 = m_pCheckDPin->GetValue();
        m_bDpin96BurstRW = m_pCheckDpin96Brw->GetValue();
        m_bCheckRunFromCursor = m_pCheckRunFromCursor->GetValue();
        m_bStopOnFail = m_pCheckStopOnFail->GetValue();
        m_bDpin96RawAddrValid = m_pCheckDpin96RawAddrValid->GetValue();
        m_bCheckBreakpoints = m_pCheckBreakpoints->GetValue();
    }

#ifndef BU_WXWIN_2_8
    wxDialog::OnOK(event);
#else
    EndModal(wxID_OK);
#endif
}

void
CSCDebugSettings::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
    wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}
